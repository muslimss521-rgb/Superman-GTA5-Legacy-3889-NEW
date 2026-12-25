// Пять лазеров из глаз (Numpad 1–5, Numpad 0 — следующий), держать R.
// Луч бьёт в прицел камеры и останавливается на препятствии.

#include "common.h"

int  g_laserIndex  = 0;
bool g_laserFiring = false;

struct TargetState
{
    float heatMs = 0;       // сколько луч держали на цели
    DWORD lastHit = 0;
    bool  ignited = false;
    bool  charred = false;
    bool  dying = false;    // распадается в пепел
    bool  microExploded = false;
    DWORD dieStart = 0;
};

static std::map<Entity, TargetState> g_targets;
static std::vector<Ped> g_chain;           // цели цепной молнии
static DWORD g_lastTick = 0, g_lastPtfx = 0, g_lastFire = 0, g_lastPulse = 0, g_lastExplosion = 0;
static DWORD g_pulseFlashUntil = 0, g_lastEmp = 0, g_lastSmoke = 0;
static std::string g_activePostFx;
static bool  g_animOn = false;

// ---------------------------------------------------------------------------
// Рисование луча
// ---------------------------------------------------------------------------

static void DrawBeam(const LaserCfg& L, const V3& from, const V3& to, float flicker)
{
    V3 axis = Norm(to - from);
    V3 up = fabsf(axis.z) < 0.9f ? V3{ 0, 0, 1 } : V3{ 1, 0, 0 };
    V3 a = Norm(Cross(axis, up));
    V3 b = Cross(axis, a);

    int layers = (std::max)(1, L.layers);
    int spokes = (std::max)(3, L.spokes);
    for (int l = 1; l <= layers; ++l)
    {
        float rad = L.spread * flicker * (float)l / layers;
        int alpha = 230 - l * (150 / layers);
        // внешние слои — цвет лазера, внутренние светлее
        float hot = 1.0f - (float)l / (layers + 1);
        int r = (int)(L.r + (255 - L.r) * hot * 0.6f);
        int g = (int)(L.g + (255 - L.g) * hot * 0.6f);
        int bb = (int)(L.b + (255 - L.b) * hot * 0.6f);
        for (int s = 0; s < spokes; ++s)
        {
            float ang = (s + l * 0.5f) * 6.2831853f / spokes;
            V3 off = (a * cosf(ang) + b * sinf(ang)) * rad;
            GRAPHICS::DRAW_LINE(from.x + off.x * 0.4f, from.y + off.y * 0.4f, from.z + off.z * 0.4f,
                                to.x + off.x, to.y + off.y, to.z + off.z, r, g, bb, alpha);
        }
    }
    // Объёмная оболочка: поперечные кольца соединяют продольные
    // энергетические нити в читаемый 3D-трубчатый луч.
    // Это процедурная геометрия без внешних моделей и без игровых снарядов.
    const int ringCount = 10;
    const int ringSides = 12;
    const float tubeRadius = (std::max)(L.spread * flicker, L.coreWidth * 2.5f);
    for (int ring = 1; ring < ringCount; ++ring)
    {
        float t = (float)ring / ringCount;
        V3 center = from + (to - from) * t;
        V3 prev = center + (a * cosf(0.0f) + b * sinf(0.0f)) * tubeRadius;
        for (int side = 1; side <= ringSides; ++side)
        {
            float ang = 6.2831853f * side / ringSides;
            V3 next = center + (a * cosf(ang) + b * sinf(ang)) * tubeRadius;
            GRAPHICS::DRAW_LINE(prev.x, prev.y, prev.z, next.x, next.y, next.z,
                                L.r, L.g, L.b, 72);
            prev = next;
        }
    }

    // Белое горячее ядро
    for (int s = 0; s < 4; ++s)
    {
        float ang = s * 1.5707963f;
        V3 off = (a * cosf(ang) + b * sinf(ang)) * L.coreWidth;
        GRAPHICS::DRAW_LINE(from.x + off.x, from.y + off.y, from.z + off.z, to.x + off.x, to.y + off.y, to.z + off.z, 255, 250, 240, 255);
    }
    GRAPHICS::DRAW_LINE(from.x, from.y, from.z, to.x, to.y, to.z, 255, 255, 255, 255);

    // Мягкое свечение вдоль луча (не больше 80 шаров, чтобы не тормозило)
    if (L.glow && L.glowScale > 0)
    {
        float len = Len(to - from);
        float step = (std::max)(L.glowStep, len / 80.0f);
        for (float d = 0.3f; d < len; d += step)
            DrawGlowSphere(from + axis * d, L.glowScale * flicker, L.r, L.g, L.b, L.glowAlpha);
    }
}

// Зигзаг-молния между двумя точками
static void DrawArc(const V3& from, const V3& to, int r, int g, int b)
{
    V3 prev = from;
    const int segs = 7;
    for (int i = 1; i <= segs; ++i)
    {
        float t = (float)i / segs;
        V3 p = from + (to - from) * t;
        if (i < segs) p = p + V3{ (Rand01() - 0.5f) * 0.6f, (Rand01() - 0.5f) * 0.6f, (Rand01() - 0.5f) * 0.6f };
        GRAPHICS::DRAW_LINE(prev.x, prev.y, prev.z, p.x, p.y, p.z, r, g, b, 255);
        GRAPHICS::DRAW_LINE(prev.x, prev.y, prev.z + 0.02f, p.x, p.y, p.z + 0.02f, 255, 255, 255, 200);
        prev = p;
    }
}

static Ped FindPedOnBeam(Ped self, const V3& start, const V3& direction, float maxDistance);

// Отдельный raycast из каждой точки глаз. Попадание ограничивается первой преградой.
struct BeamTrace
{
    V3 start{}, end{};
    Entity entity = 0;
    bool hit = false;
};

static BeamTrace TraceEyeBeam(Ped self, const V3& start, const V3& direction, float range)
{
    BeamTrace out;
    out.start = start;
    V3 dir = Norm(direction);
    V3 maxEnd = start + dir * range;
    int ray = WORLDPROBE::_CAST_RAY_POINT_TO_POINT(
        start.x, start.y, start.z, maxEnd.x, maxEnd.y, maxEnd.z, -1, self, 7);
    BOOL didHit = FALSE;
    Vector3 pos, normal;
    Entity ent = 0;
    WORLDPROBE::_GET_RAYCAST_RESULT(ray, &didHit, &pos, &normal, &ent);
    out.hit = didHit != FALSE;
    out.end = out.hit ? ToV3(pos) : maxEnd;
    out.entity = out.hit ? ent : 0;

    float limit = Len(out.end - start);
    Ped pedOnBeam = FindPedOnBeam(self, start, dir, limit);
    if (pedOnBeam)
    {
        out.entity = pedOnBeam;
        out.end = EntityPos(pedOnBeam);
        out.hit = true;
    }
    return out;
}

// ---------------------------------------------------------------------------
// Поиск педа непосредственно на траектории луча.
// Raycast иногда возвращает ближайший объект окружения вместо педа;
// проверяем капсулу луча до первой преграды, чтобы все 5 лазеров
// одинаково попадали в NPC и игроков.
// ---------------------------------------------------------------------------
static Ped FindPedOnBeam(Ped self, const V3& start, const V3& direction, float maxDistance)
{
    int n = GetPeds(g_entBuf2, 1024);
    Ped best = 0;
    float bestAlong = maxDistance + 1.0f;
    const V3 ray = Norm(direction);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf2[i];
        if (p == self || !ENTITY::DOES_ENTITY_EXIST(p) || ENTITY::IS_ENTITY_DEAD(p)) continue;
        V3 delta = EntityPos(p) - start;
        float along = Dot(delta, ray);
        if (along < 0.0f || along > maxDistance || along >= bestAlong) continue;
        V3 closest = start + ray * along;
        float radius = Len(EntityPos(p) - closest);
        if (radius <= 1.15f)
        {
            best = p;
            bestAlong = along;
        }
    }
    return best;
}

// ---------------------------------------------------------------------------
// Урон
// ---------------------------------------------------------------------------

static void Disintegrate(Ped p)
{
    // Убиваем обычным игровым уроном, но не запускаем визуальное исчезновение
    // и не удаляем NPC из мира.
    if (ENTITY::DOES_ENTITY_EXIST(p) && !ENTITY::IS_ENTITY_DEAD(p))
        ENTITY::SET_ENTITY_HEALTH(p, 0);
}

static void UpdateDisintegration()
{
    for (auto it = g_targets.begin(); it != g_targets.end();)
    {
        Entity e = it->first;
        TargetState& t = it->second;
        bool remove = false;
        if (!ENTITY::DOES_ENTITY_EXIST(e)) remove = true;
        else if (t.dying)
        {
            float k = (Now() - t.dieStart) / 900.0f;
            if (Now() - g_lastSmoke > 120)
            {
                Ptfx("core", "ent_amb_smoke_foundry", EntityPos(e), 0.6f, 0.2f, 0.2f, 0.2f);
                g_lastSmoke = Now();
            }
            if (k >= 1.0f)
            {
                if (!ENTITY::IS_ENTITY_A_MISSION_ENTITY(e) && !PED::IS_PED_A_PLAYER(e))
                {
                    Ped p = e;
                    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(p, TRUE, TRUE);
                    PED::DELETE_PED(&p);
                }
                remove = true;
            }
            else
            {
                ENTITY::SET_ENTITY_ALPHA(e, (int)(255 * (1.0f - k)), FALSE);
            }
        }
        else if (Now() - t.lastHit > 1500) remove = true; // луч ушёл — остывает
        if (remove) it = g_targets.erase(it); else ++it;
    }
}

static void DamageVehicle(const LaserCfg& L, Vehicle v, const V3& impact, float dtMs, TargetState& t)
{
    // DPS берётся непосредственно из настроек конкретного лазера.
    // Нулевой VehicleDamagePerSecond означает отсутствие урона машине (например, Cryo/Pulse).
    // Минимум сохраняет урон у всех пяти режимов, включая Pulse и Cryo.
    const float vehicleDps = (std::max)(1800.0f, L.vehDps);
    float dmg = vehicleDps * L.vehDamageMult * dtMs / 1000.0f;
    float body = VEHICLE::GET_VEHICLE_BODY_HEALTH(v) - dmg;
    float eng  = VEHICLE::GET_VEHICLE_ENGINE_HEALTH(v) - dmg * 0.5f;

    if (L.vehDeform && dmg > 0)
    {
        V3 off = ToV3(ENTITY::GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(v, impact.x, impact.y, impact.z));
        VEHICLE::SET_VEHICLE_DAMAGE(v, off.x, off.y, off.z, 60.0f * L.vehDamageMult, 0.6f, TRUE);
    }

    {
        // Кузов и двигатель получают накопительный урон. Не восстанавливаем бак
        // и не удерживаем двигатель выше нуля: GTA сама включает пожар при критическом уроне.
        float frac = t.heatMs / (std::max)(300, L.meltTimeMs * 2);
        if (L.structuralOnly)
        {
            int stage = (int)(frac * 10);
            if (stage >= 1) VEHICLE::SMASH_VEHICLE_WINDOW(v, rand() % 8);
            if (stage >= 2) VEHICLE::SET_VEHICLE_TYRE_BURST(v, rand() % 8, TRUE, 1000.0f);
            if (stage >= 4) VEHICLE::SET_VEHICLE_DOOR_BROKEN(v, rand() % 6, FALSE);
            if (stage >= 6) VEHICLE::SET_VEHICLE_UNDRIVEABLE(v, TRUE);
        }
        if (eng < -4000.0f) eng = -4000.0f;
        if (body < 0.0f) body = 0.0f;
    }
    VEHICLE::SET_VEHICLE_BODY_HEALTH(v, body);
    VEHICLE::SET_VEHICLE_ENGINE_HEALTH(v, eng);

    // Небольшой невидимый микровзрыв только один раз при критическом повреждении машины.
    if (L.vehExplode && !t.microExploded && (body <= 0.0f || eng <= -1000.0f))
    {
        FIRE::ADD_EXPLOSION(impact.x, impact.y, impact.z, 18, 0.35f, FALSE, TRUE, 0.0f);
        t.microExploded = true;
    }
}

static void EmpBurst(const V3& at, float radius, int durationMs)
{
    int n = GetVehicles(g_entBuf2, 1024);
    for (int i = 0; i < n; ++i)
        if (Len(EntityPos(g_entBuf2[i]) - at) < radius)
            EmpVehicle(g_entBuf2[i], durationMs);
    Ptfx("core", "ent_brk_sparking_wires", at, 2.0f);
}

// Урон наносится напрямую нативами GTA V: никаких игровых пуль, трассеров,
// muzzle flash или звука оружейного выстрела. Raycast уже определил точную цель.
static DWORD g_lastWeaponBeamShot = 0;

// DamageMode=1 reproduces the ASI's documented real-bullet path.
// The projectile is deliberately inaudible and invisible; only the weapon's
// native hit/damage response is retained. A shared throttle prevents the two
// eye traces from doubling the fire rate on the same frame.
static void FireWeaponBeamDamage(Ped self, const LaserCfg& L, const V3& impact, const V3& dir)
{
    if (L.damageMode != 1 || L.mode == 2) return;
    const DWORD now = Now();
    const DWORD interval = (L.mode == 1 && L.pulseMs > 0) ? (DWORD)L.pulseMs : 100u;
    if (now - g_lastWeaponBeamShot < interval) return;

    V3 start = ToV3(PED::GET_PED_BONE_COORDS(self, 31086, L.eyeForward, 0.0f, 0.0f));
    V3 end = impact;
    if (Len(end - start) < 0.25f) end = start + Norm(dir) * L.range;
    Hash weaponHash = GAMEPLAY::GET_HASH_KEY(S(L.weapon));
    GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(
        start.x, start.y, start.z, end.x, end.y, end.z,
        L.bulletDamage, TRUE, weaponHash, self, FALSE, FALSE, 1000.0f);
    g_lastWeaponBeamShot = now;
}

static void ApplyLaserPedDamage(Entity target, const LaserCfg& L, float dtMs)
{
    if (!target || !ENTITY::DOES_ENTITY_EXIST(target) || ENTITY::GET_ENTITY_TYPE(target) != 1) return;
    const float dps = (std::max)(800.0f, L.pedDps);
    const int damage = (std::max)(1, (int)ceilf(dps * dtMs / 1000.0f));
    PED::APPLY_DAMAGE_TO_PED((Ped)target, damage, FALSE);
}

static void HitTick(Ped self, const LaserCfg& L, Entity ent, const V3& impact, const V3& dir, float dtMs)
{
    int type = ent ? ENTITY::GET_ENTITY_TYPE(ent) : 0; // 1 человек, 2 машина, 3 объект
    const std::string& fx = L.effect;
    bool cryo = (L.mode == 2) || fx == "freeze";

    // Взрывные эффекты берутся из ExplosionType/ExplosionIntervalMs.
    // -1 отключает взрыв; общий таймер не даёт двум глазным лучам удваивать частоту.
    if (L.explosionType >= 0 && (L.explosionIntervalMs <= 0 || Now() - g_lastExplosion >= (DWORD)L.explosionIntervalMs))
    {
        FIRE::ADD_EXPLOSION(impact.x, impact.y, impact.z, L.explosionType, 1.0f, FALSE, FALSE, 0.35f);
        g_lastExplosion = Now();
    }

    // Человек под лучом мог упасть — ищем ближайшего к точке попадания
    if (type != 1 && type != 2)
    {
        int n = GetPeds(g_entBuf2, 1024);
        for (int i = 0; i < n; ++i)
        {
            Ped p = g_entBuf2[i];
            if (p != self && Len(EntityPos(p) - impact) < 0.9f) { ent = p; type = 1; break; }
        }
    }

    // ASI supports two damage paths: script damage (0) and native weapon
    // bullets (1). In bullet mode the round itself is silent/invisible.
    if (L.damageMode == 1 && ent && ent != self)
        FireWeaponBeamDamage(self, L, impact, dir);
    else if (type == 1 && ent != self)
        ApplyLaserPedDamage(ent, L, dtMs);

    TargetState* t = nullptr;
    if (ent && type != 3) { t = &g_targets[ent]; t->heatMs += dtMs; t->lastHit = Now(); }

    // Тепловые лазеры поджигают цель сразу; урон остаётся непрерывным,
    // без физических пуль и взрывных снарядов. Cryo сохраняет заморозку.
    if (type == 1 && ent != self)
    {
        if (!cryo && t && !t->ignited)
        {
            FIRE::START_ENTITY_FIRE(ent);
            PED::APPLY_PED_DAMAGE_PACK(ent, S("Burnt_Ped_0"), 1.0f, 1.0f);
            t->ignited = true;
            t->charred = true;
        }
        // Урон уже применён напрямую; здесь остаются огонь, плавление и другие эффекты.
    }
    else if (type == 2)
    {
        // Все пять режимов повреждают кузов и двигатель. Тепловые лучи
        // поджигают автомобиль после короткого прогрева; Cryo не поджигает цель.
        if (t)
        {
            DamageVehicle(L, ent, impact, dtMs, *t);
            if (!cryo && !t->ignited && t->heatMs >= 250.0f)
            {
                FIRE::START_ENTITY_FIRE(ent);
                t->ignited = true;
            }
        }
    }

    if (L.knockback > 0)
    {
        if (type == 1) PushPed(ent, Norm(dir + V3{ 0, 0, 0.2f }), L.knockback);
        if (type == 2) PushVehicle(ent, dir, L.knockback * 0.05f);
    }

    if (L.startFires && Now() - g_lastFire >= (DWORD)(std::max)(300, L.fireIntervalMs))
    {
        FIRE::START_SCRIPT_FIRE(impact.x, impact.y, impact.z, 2, FALSE);
        g_lastFire = Now();
    }

    // Особые эффекты
    if (cryo)
    {
        if (type == 1) FreezePed(ent, cfg.fbDurationMs, L.freezePermanent, L.freezeLimbs ? &impact : nullptr);
        if (type == 2) EmpVehicle(ent, cfg.fbDurationMs);
        FIRE::STOP_FIRE_IN_RANGE(impact.x, impact.y, impact.z, 2.0f);
    }
    else if (fx == "melt" && t)
    {
        DrawGlowSphere(impact, L.emberScale, 255, 120, 20, 160);
        if (L.targetFire && !t->ignited && L.igniteAfterMs > 0 && t->heatMs > L.igniteAfterMs)
        {
            FIRE::START_ENTITY_FIRE(ent);
            t->ignited = true;
        }
        if (type == 1)
        {
            if (!t->charred && t->heatMs > L.meltTimeMs * 0.5f)
            {
                PED::APPLY_PED_DAMAGE_PACK(ent, S("Burnt_Ped_0"), 1.0f, 1.0f);
                t->charred = true;
            }
            if (t->heatMs > L.meltTimeMs)
            {
                if (L.disintegrate) Disintegrate(ent);
                else ENTITY::SET_ENTITY_HEALTH(ent, 0);
            }
        }
    }
    else if (fx == "incinerate")
    {
        if (ent && type != 3 && t && !t->ignited) { FIRE::START_ENTITY_FIRE(ent); t->ignited = true; }
        if (Now() - g_lastFire > 800) { FIRE::START_SCRIPT_FIRE(impact.x, impact.y, impact.z, 3, FALSE); g_lastFire = Now(); }
    }
    else if (fx == "disintegrate" || fx == "emp")
    {
        if (type == 1)
        {
            // Урон уже нанесён невидимой пулей; сохраняем отбрасывание.
            PushPed(ent, Norm(dir + V3{ 0, 0, 0.4f }), 40.0f);
            if (ENTITY::IS_ENTITY_DEAD(ent) && L.disintegrate) Disintegrate(ent);
        }
        if (fx == "emp" && L.empRadius > 0 && Now() - g_lastEmp > 1000)
        {
            EmpBurst(impact, L.empRadius, L.empDurationMs);
            g_lastEmp = Now();
        }
    }
    else if (fx == "chain")
    {
        g_chain.clear();
        int n = GetPeds(g_entBuf2, 1024);
        for (int i = 0; i < n && (int)g_chain.size() < L.chainTargets; ++i)
        {
            Ped p = g_entBuf2[i];
            if (p == self || p == ent || ENTITY::IS_ENTITY_DEAD(p)) continue;
            if (Len(EntityPos(p) - impact) > L.chainRange) continue;
            g_chain.push_back(p);
            PED::APPLY_DAMAGE_TO_PED(p, (int)((std::max)(L.pedDps, 100.0f) * 0.5f * dtMs / 1000.0f), FALSE);
            PED::SET_PED_TO_RAGDOLL(p, 800, 800, 0, FALSE, FALSE, FALSE);
        }
        if (type == 2) EmpVehicle(ent, 4000);
    }
}

// ---------------------------------------------------------------------------
// Главная функция лазеров
// ---------------------------------------------------------------------------

static void StartFiring(Ped ped, const LaserCfg& L)
{
    g_laserFiring = true;
    g_activePostFx = L.postFx;
    PostFxStart(g_activePostFx);
    if (L.cameraShake > 0) CamShake("HAND_SHAKE", L.cameraShake);
    if (FlightMode() == 0 && !IsCarrying())
    {
        PowerAnim a = ParsePowerAnim(cfg.anHeat);
        PlayPowerAnim(ped, a, 1 | 16 | 32); // цикл, только верх тела, можно двигаться
        g_animOn = true;
    }
}

void LasersStop()
{
    if (!g_laserFiring) return;
    g_laserFiring = false;
    PostFxStop(g_activePostFx);
    CAM::STOP_GAMEPLAY_CAM_SHAKING(FALSE);
    g_chain.clear();
    if (g_animOn)
    {
        PowerAnim a = ParsePowerAnim(cfg.anHeat);
        AI::STOP_ANIM_TASK(PLAYER::PLAYER_PED_ID(), S(a.dict), S(a.anim), -4.0f);
        g_animOn = false;
    }
}

void LasersTick(Ped ped)
{
    // Выбор лазера
    int prev = g_laserIndex;
    if (InputPressed(cfg.laserCycle)) g_laserIndex = (g_laserIndex + 1) % 5;
    for (int i = 0; i < 5; ++i) if (KeyPressed(cfg.laserKeys[i])) g_laserIndex = i;
    if (prev != g_laserIndex)
    {
        LasersStop();
        Notify("Лазер: ~y~" + cfg.lasers[g_laserIndex].name);
    }

    UpdateDisintegration();

    const LaserCfg& L = cfg.lasers[g_laserIndex];
    float dtMs = FrameTime() * 1000.0f;

    bool want = InputDown(cfg.heatVision) && !IsCarrying();
    // Перегрев лазеров отключается отдельно от перегрева дыхания.
    // При выключенной настройке лазеры можно использовать непрерывно.
    bool ok = true;
    if (cfg.ohLaserEnabled)
    {
        if (want) ok = OverheatUse(g_laserHeat, (float)cfg.ohLaserMax, (float)cfg.ohLaserCool, dtMs);
        else OverheatCool(g_laserHeat, dtMs, (float)cfg.ohLaserMax);
    }
    else
    {
        g_laserHeat.heatMs = 0.0f;
        g_laserHeat.lockedUntil = 0;
    }
    // Луч, урон и анимация активны только пока клавиша лазера удерживается.
    // Отпускание клавиши немедленно останавливает стрельбу и визуальные эффекты.
    if (!want || !ok)
    {
        LasersStop();
        return;
    }
    if (!g_laserFiring) StartFiring(ped, L);

    V3 dir = CamForward(), right = CamRight();
    if (FlightMode() == 0) ENTITY::SET_ENTITY_HEADING(ped, CamRot().z);

    V3 head = ToV3(PED::GET_PED_BONE_COORDS(ped, 31086, 0.0f, 0.0f, 0.0f));
    head.z += 0.06f;
    float half = L.eyeSeparation * 0.5f;
    V3 eyeL = head + right * -half + dir * L.eyeForward;
    V3 eyeR = head + right *  half + dir * L.eyeForward;

    // Два независимых попадания: каждый луч стартует непосредственно из глаза.
    // Практически неограниченная дальность лучей; попадание всё равно останавливается первой преградой.
    constexpr float kUnlimitedLaserRange = 1000000.0f;
    BeamTrace leftHit = TraceEyeBeam(ped, eyeL, dir, kUnlimitedLaserRange);
    BeamTrace rightHit = TraceEyeBeam(ped, eyeR, dir, kUnlimitedLaserRange);
    float flicker = 0.85f + 0.15f * Rand01();

    // Импульсный режим: вспышка визуальная, урон остаётся непрерывным.
    bool drawBeam = true, doHit = true;
    if (L.mode == 1)
    {
        DWORD period = (DWORD)(std::max)(60, L.pulseMs);
        if (Now() - g_lastPulse >= period)
        {
            g_lastPulse = Now();
            g_pulseFlashUntil = Now() + 110;
        }
        drawBeam = Now() < g_pulseFlashUntil;
    }

    DrawGlowSphere(eyeL, 0.03f, L.r, L.g, L.b, 230);
    DrawGlowSphere(eyeR, 0.03f, L.r, L.g, L.b, 230);
    if (L.muzzleGlowScale > 0)
    {
        DrawGlowSphere(eyeL, L.muzzleGlowScale, 255, 255, 255, 120);
        DrawGlowSphere(eyeR, L.muzzleGlowScale, 255, 255, 255, 120);
    }
    GRAPHICS::DRAW_LIGHT_WITH_RANGE(head.x + dir.x * 0.25f, head.y + dir.y * 0.25f,
                                    head.z + dir.z * 0.25f, L.r, L.g, L.b, 2.5f, 8.0f);

    if (drawBeam)
    {
        DrawBeam(L, leftHit.start, leftHit.end, flicker);
        DrawBeam(L, rightHit.start, rightHit.end, flicker);
    }

    if (drawBeam)
    {
        if (leftHit.hit)
        {
            DrawGlowSphere(leftHit.end, L.impactGlowScale * flicker, L.r, L.g, L.b, 190);
            GRAPHICS::DRAW_LIGHT_WITH_RANGE(leftHit.end.x, leftHit.end.y, leftHit.end.z,
                                            L.r, L.g, L.b, 4.0f, 12.0f);
        }
        if (rightHit.hit)
        {
            DrawGlowSphere(rightHit.end, L.impactGlowScale * flicker, L.r, L.g, L.b, 190);
            GRAPHICS::DRAW_LIGHT_WITH_RANGE(rightHit.end.x, rightHit.end.y, rightHit.end.z,
                                            L.r, L.g, L.b, 4.0f, 12.0f);
        }
        if ((leftHit.hit || rightHit.hit) && Now() - g_lastPtfx > 90)
        {
            const V3& fxPos = leftHit.hit ? leftHit.end : rightHit.end;
            Ptfx(L.ptfxAsset, L.ptfxName, fxPos, L.ptfxScale);
            g_lastPtfx = Now();
        }
    }

    // Урон по уникальным сущностям: попадание двух глаз в одну цель не удваивает DPS.
    if (doHit && Now() - g_lastTick >= 100)
    {
        float tickMs = (float)(std::min)(250UL, Now() - g_lastTick);
        g_lastTick = Now();
        Entity processed[2] = { 0, 0 };
        int processedCount = 0;
        BeamTrace* traces[2] = { &leftHit, &rightHit };
        for (BeamTrace* trace : traces)
        {
            if (!trace->hit || !trace->entity) continue;
            bool duplicate = false;
            for (int i = 0; i < processedCount; ++i)
                if (processed[i] == trace->entity) duplicate = true;
            if (duplicate) continue;
            processed[processedCount++] = trace->entity;
            HitTick(ped, L, trace->entity, trace->end, dir, tickMs);
        }
    }

    // Цепные дуги начинаются от конца одного из двух реальных глазных лучей.
    V3 chainOrigin = leftHit.hit ? leftHit.end : rightHit.end;
    for (Ped p : g_chain)
        if (ENTITY::DOES_ENTITY_EXIST(p))
            DrawArc(chainOrigin, EntityPos(p), L.r, L.g, L.b);
}
