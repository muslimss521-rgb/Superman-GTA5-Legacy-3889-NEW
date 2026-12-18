// Силы: ледяное и супердыхание, подъём и бросок, удар о землю, громовой хлопок,
// торнадо, солнечная вспышка, суперудар. Плюс системы заморозки и ЭМИ.

#include "common.h"

// ---------------------------------------------------------------------------
// Заморозка людей
// ---------------------------------------------------------------------------

enum FreezeKind { FZ_FULL, FZ_LEGS, FZ_ARMS };
struct Frozen { DWORD until; bool permanent; int kind; DWORD lastFx; DWORD lastRagdoll; };
static std::map<Ped, Frozen> g_frozen;

static int LimbFromHit(Ped p, const V3& hit)
{
    // Ищем ближайшую к точке попадания кость
    struct B { int id; int kind; };
    static const B bones[] = {
        { 58271, FZ_LEGS }, { 63931, FZ_LEGS }, { 14201, FZ_LEGS }, { 51826, FZ_LEGS }, { 36864, FZ_LEGS }, { 52301, FZ_LEGS },
        { 45509, FZ_ARMS }, { 61163, FZ_ARMS }, { 18905, FZ_ARMS }, { 40269, FZ_ARMS }, { 28252, FZ_ARMS }, { 57005, FZ_ARMS },
        { 24818, FZ_FULL }, { 11816, FZ_FULL }, { 31086, FZ_FULL } };
    float best = 1e9f; int kind = FZ_FULL;
    for (const B& b : bones)
    {
        float d = Len(ToV3(PED::GET_PED_BONE_COORDS(p, b.id, 0, 0, 0)) - hit);
        if (d < best) { best = d; kind = b.kind; }
    }
    return kind;
}

void FreezePed(Ped p, int durationMs, bool permanent, const V3* hitPos)
{
    if (!ENTITY::DOES_ENTITY_EXIST(p) || PED::IS_PED_A_PLAYER(p)) return;
    auto it = g_frozen.find(p);
    if (it != g_frozen.end()) { it->second.until = Now() + durationMs; return; }

    int kind = hitPos ? LimbFromHit(p, *hitPos) : FZ_FULL;
    if (kind == FZ_FULL)
    {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(p);
        ENTITY::FREEZE_ENTITY_POSITION(p, TRUE);
    }
    else if (kind == FZ_LEGS)
    {
        PED::SET_PED_TO_RAGDOLL(p, 5000, 5000, 0, FALSE, FALSE, FALSE); // ноги не держат
    }
    else
    {
        WEAPON::SET_PED_DROPS_WEAPON(p);
        WEAPON::REMOVE_ALL_PED_WEAPONS(p, TRUE);
    }
    g_frozen[p] = { Now() + durationMs, permanent, kind, 0, Now() };
    Ptfx(cfg.fbAsset, cfg.fbName, EntityPos(p), 0.8f, cfg.fbTintR, cfg.fbTintG, cfg.fbTintB);
}

static void Thaw(Ped p, const Frozen& f)
{
    if (!ENTITY::DOES_ENTITY_EXIST(p)) return;
    if (f.kind == FZ_FULL) ENTITY::FREEZE_ENTITY_POSITION(p, FALSE);
}

void FrozenTick()
{
    for (auto it = g_frozen.begin(); it != g_frozen.end();)
    {
        Ped p = it->first;
        Frozen& f = it->second;
        bool dead = !ENTITY::DOES_ENTITY_EXIST(p) || ENTITY::IS_ENTITY_DEAD(p);
        if (dead || (!f.permanent && Now() > f.until))
        {
            Thaw(p, f);
            it = g_frozen.erase(it);
            continue;
        }
        V3 pos = EntityPos(p);
        if (Now() - f.lastFx > 1500)
        {
            Ptfx(cfg.fbAsset, cfg.fbName, pos, 0.4f, cfg.fbTintR, cfg.fbTintG, cfg.fbTintB);
            f.lastFx = Now();
        }
        if (f.kind == FZ_LEGS && Now() - f.lastRagdoll > 4000)
        {
            PED::SET_PED_TO_RAGDOLL(p, 5000, 5000, 0, FALSE, FALSE, FALSE);
            f.lastRagdoll = Now();
        }
        DrawGlowSphere(pos, 0.9f, cfg.fbR, cfg.fbG, cfg.fbB, 40); // ледяная дымка вокруг
        ++it;
    }
}

// ---------------------------------------------------------------------------
// ЭМИ для машин
// ---------------------------------------------------------------------------

static std::map<Vehicle, DWORD> g_emp;

void EmpVehicle(Vehicle v, int durationMs)
{
    if (!ENTITY::DOES_ENTITY_EXIST(v)) return;
    g_emp[v] = Now() + durationMs;
}

static void EmpTick()
{
    for (auto it = g_emp.begin(); it != g_emp.end();)
    {
        Vehicle v = it->first;
        if (!ENTITY::DOES_ENTITY_EXIST(v)) { it = g_emp.erase(it); continue; }
        if (Now() > it->second)
        {
            VEHICLE::SET_VEHICLE_UNDRIVEABLE(v, FALSE);
            VEHICLE::SET_VEHICLE_LIGHTS(v, 0);
            AUDIO::SET_VEHICLE_RADIO_ENABLED(v, TRUE);
            it = g_emp.erase(it);
            continue;
        }
        VEHICLE::SET_VEHICLE_ENGINE_ON(v, FALSE, TRUE, TRUE);
        VEHICLE::SET_VEHICLE_UNDRIVEABLE(v, TRUE);
        VEHICLE::SET_VEHICLE_LIGHTS(v, 1);
        VEHICLE::SET_VEHICLE_SIREN(v, FALSE);
        AUDIO::SET_VEHICLE_RADIO_ENABLED(v, FALSE);
        ++it;
    }
}

// ---------------------------------------------------------------------------
// Конус перед лицом (для дыханий)
// ---------------------------------------------------------------------------

static bool InCone(const V3& origin, const V3& dir, const V3& p, float range, float coneDeg)
{
    V3 d = p - origin;
    float dist = Len(d);
    if (dist > range || dist < 0.3f) return false;
    return Dot(Norm(d), dir) > cosf(Rad(coneDeg * 0.5f));
}

static V3 MouthPos(Ped ped)
{
    return ToV3(PED::GET_PED_BONE_COORDS(ped, 31086, 0.12f, 0.0f, -0.05f)) + CamForward() * 0.25f;
}

static void BreathVisuals(const V3& mouth, const V3& dir, float range, float cone, bool frost)
{
    static DWORD lastPuff = 0;
    float tan = tanf(Rad(cone * 0.5f));
    if (frost && cfg.fbDrawCone)
    {
        for (int i = 1; i <= cfg.fbConeDensity; ++i)
        {
            float d = range * i / cfg.fbConeDensity;
            DrawGlowSphere(mouth + dir * d, cfg.fbPuffScale + d * tan, cfg.fbR, cfg.fbG, cfg.fbB, cfg.fbConeAlpha);
        }
    }
    int interval = frost ? cfg.fbSmokeIntervalMs : 60;
    if (Now() - lastPuff < (DWORD)interval) return;
    lastPuff = Now();
    V3 up = { 0, 0, 1 };
    V3 a = Norm(Cross(dir, up)), b = Cross(a, dir);
    for (int i = 0; i < cfg.fbSmokePuffs; ++i)
    {
        // Точки разбросаны по объёму конуса, а не по плоскому диску
        float d = range * (0.1f + 0.85f * Rand01());
        float r = d * tan * Rand01();
        float ang = Rand01() * 6.2831853f;
        V3 p = mouth + dir * d + (a * cosf(ang) + b * sinf(ang)) * r;
        if (frost) Ptfx(cfg.fbAsset, cfg.fbName, p, 0.6f + d / range, cfg.fbTintR, cfg.fbTintG, cfg.fbTintB);
        else       Ptfx(cfg.fbAsset, cfg.fbName, p, 0.5f + d / range, 1.0f, 1.0f, 1.0f);
    }
}

static bool g_breathAnim = false;

static void BreathAnim(Ped ped, bool on)
{
    PowerAnim a = ParsePowerAnim(cfg.anBreath);
    if (on && !g_breathAnim && !g_flying) { PlayPowerAnim(ped, a, 1 | 16 | 32); g_breathAnim = true; }
    if (!on && g_breathAnim) { AI::STOP_ANIM_TASK(ped, S(a.dict), S(a.anim), -4.0f); g_breathAnim = false; }
}

static void FreezeBreath(Ped ped)
{
    V3 dir = CamForward(), mouth = MouthPos(ped);
    if (!g_flying) ENTITY::SET_ENTITY_HEADING(ped, CamRot().z);
    BreathVisuals(mouth, dir, cfg.fbRange, cfg.fbCone, true);

    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == ped) continue;
        if (InCone(mouth, dir, EntityPos(p), cfg.fbRange, cfg.fbCone))
        {
            FreezePed(p, cfg.fbDurationMs, false, nullptr);
            if (cfg.fbExtinguish && FIRE::IS_ENTITY_ON_FIRE(p)) { FIRE::STOP_ENTITY_FIRE(p); Sfx("freeze_breath", 0.4f); }
        }
    }
    if (cfg.fbExtinguish)
    {
        n = GetVehicles(g_entBuf, 1024);
        for (int i = 0; i < n; ++i)
            if (InCone(mouth, dir, EntityPos(g_entBuf[i]), cfg.fbRange, cfg.fbCone))
            {
                FIRE::STOP_ENTITY_FIRE(g_entBuf[i]);
                if (VEHICLE::GET_VEHICLE_ENGINE_HEALTH(g_entBuf[i]) < 100.0f) VEHICLE::SET_VEHICLE_ENGINE_HEALTH(g_entBuf[i], 100.0f);
            }
        for (int i = 1; i <= 6; ++i)
        {
            V3 p = mouth + dir * (cfg.fbRange * i / 6.0f);
            FIRE::STOP_FIRE_IN_RANGE(p.x, p.y, p.z, 1.0f + cfg.fbRange * i / 6.0f * tanf(Rad(cfg.fbCone * 0.5f)));
        }
    }
}

static void SuperBreath(Ped ped)
{
    V3 dir = CamForward(), mouth = MouthPos(ped);
    if (!g_flying) ENTITY::SET_ENTITY_HEADING(ped, CamRot().z);
    BreathVisuals(mouth, dir, cfg.sbRange, cfg.sbCone, false);

    float dt = FrameTime();
    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == ped) continue;
        V3 pp = EntityPos(p);
        if (InCone(mouth, dir, pp, cfg.sbRange, cfg.sbCone))
        {
            float fall = 1.0f - Len(pp - mouth) / cfg.sbRange;
            PushPed(p, Norm(dir + V3{ 0, 0, 0.25f }), cfg.sbPedForce * fall * dt * 10.0f);
        }
    }
    n = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        V3 vp = EntityPos(g_entBuf[i]);
        if (InCone(mouth, dir, vp, cfg.sbRange, cfg.sbCone))
        {
            float fall = 1.0f - Len(vp - mouth) / cfg.sbRange;
            PushVehicle(g_entBuf[i], Norm(dir + V3{ 0, 0, 0.15f }), cfg.sbVehForce * fall * dt * 0.5f);
        }
    }
    // Тушит огонь тоже
    V3 c = mouth + dir * (cfg.sbRange * 0.5f);
    FIRE::STOP_FIRE_IN_RANGE(c.x, c.y, c.z, cfg.sbRange * 0.5f);
}

// ---------------------------------------------------------------------------
// Торнадо
// ---------------------------------------------------------------------------

static void Tornado(Ped ped)
{
    float dt = FrameTime();
    float heading = ENTITY::GET_ENTITY_HEADING(ped) + cfg.tnSpin * dt * 60.0f;
    ENTITY::SET_ENTITY_HEADING(ped, heading);
    V3 c = EntityPos(ped);

    static DWORD lastFx = 0;
    if (Now() - lastFx > 120)
    {
        for (int i = 0; i < 3; ++i)
        {
            float ang = Rand01() * 6.2831853f, r = cfg.tnRadius * (0.3f + 0.6f * Rand01());
            Ptfx("core", "ent_amb_smoke_foundry", c + V3{ cosf(ang) * r, sinf(ang) * r, Rand01() * 4.0f }, 1.2f, 0.8f, 0.75f, 0.65f);
        }
        lastFx = Now();
    }

    auto swirl = [&](Entity e, float force, bool isPed)
    {
        V3 d = EntityPos(e) - c;
        float dist = Len(V3{ d.x, d.y, 0 });
        if (dist > cfg.tnRadius || dist < 0.5f) return;
        V3 radial = Norm(V3{ d.x, d.y, 0 });
        V3 tangent = { -radial.y, radial.x, 0 };
        float fall = 1.0f - dist / cfg.tnRadius;
        V3 f = tangent * 1.0f - radial * 0.35f + V3{ 0, 0, cfg.tnLift / (std::max)(1.0f, cfg.tnForce) };
        if (isPed) PushPed(e, Norm(f), force * fall * dt * 6.0f);
        else       PushVehicle(e, Norm(f), force * fall * dt * 0.6f);
    };
    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i) if (g_entBuf[i] != ped && !PED::IS_PED_IN_ANY_VEHICLE(g_entBuf[i], FALSE)) swirl(g_entBuf[i], cfg.tnForce, true);
    n = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i) swirl(g_entBuf[i], cfg.tnForce, false);
}

// ---------------------------------------------------------------------------
// Подъём и бросок
// ---------------------------------------------------------------------------

static Entity g_carried = 0;
static DWORD  g_liftAt = 0;
static int    g_carryAnimState = -1;
bool IsCarrying() { return g_carried != 0; }

static void DropCarried(Ped ped, bool thrown)
{
    if (!g_carried) return;
    if (ENTITY::DOES_ENTITY_EXIST(g_carried))
    {
        ENTITY::DETACH_ENTITY(g_carried, TRUE, TRUE);
        ENTITY::SET_ENTITY_COLLISION(g_carried, TRUE, TRUE);
        if (thrown)
        {
            V3 v = Norm(CamForward() + V3{ 0, 0, 0.15f }) * cfg.throwSpeed;
            ENTITY::SET_ENTITY_VELOCITY(g_carried, v.x, v.y, v.z);
        }
    }
    g_carried = 0;
    g_carryAnimState = -1;
    AI::CLEAR_PED_SECONDARY_TASK(ped);
    AI::CLEAR_PED_TASKS(ped);
}

static Entity FindLiftTarget(Ped ped)
{
    // Сначала то, на что смотрит прицел (до 15 м), потом ближайшее рядом
    V3 hit; Entity ent = 0;
    if (RaycastFromCamera(ped, 15.0f, hit, ent) && ent)
    {
        int t = ENTITY::GET_ENTITY_TYPE(ent);
        if ((t == 2 || t == 3) && Len(EntityPos(ent) - EntityPos(ped)) < 15.0f) return ent;
    }
    V3 me = EntityPos(ped);
    Entity best = 0; float bestD = cfg.liftRange;
    int n = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        float d = Len(EntityPos(g_entBuf[i]) - me);
        if (d < bestD) { bestD = d; best = g_entBuf[i]; }
    }
    if (!best)
    {
        n = GetObjects(g_entBuf, 1024);
        for (int i = 0; i < n; ++i)
        {
            float d = Len(EntityPos(g_entBuf[i]) - me);
            if (d < bestD && !ENTITY::IS_ENTITY_ATTACHED(g_entBuf[i])) { bestD = d; best = g_entBuf[i]; }
        }
    }
    return best;
}

static void LiftThrowTick(Ped ped)
{
    if (InputPressed(cfg.liftThrow) && !PED::IS_PED_IN_ANY_VEHICLE(ped, FALSE))
    {
        if (g_carried)
        {
            PlayPowerAnim(ped, ParsePowerAnim(cfg.anThrow), 0, 900);
            Sfx("super_punch", 0.6f);
            DropCarried(ped, true);
            return;
        }
        Entity t = FindLiftTarget(ped);
        if (!t) { Notify("Рядом нечего поднять"); return; }
        // Выгоняем водителя
        if (ENTITY::GET_ENTITY_TYPE(t) == 2)
        {
            Ped drv = VEHICLE::GET_PED_IN_VEHICLE_SEAT(t, -1);
            if (drv && !PED::IS_PED_A_PLAYER(drv)) AI::CLEAR_PED_TASKS_IMMEDIATELY(drv);
        }
        PlayPowerAnim(ped, ParsePowerAnim(cfg.anLift), 0, 1200);
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(t, TRUE, TRUE);
        ENTITY::ATTACH_ENTITY_TO_ENTITY(t, ped, PED::GET_PED_BONE_INDEX(ped, 0), cfg.carryX, cfg.carryY, cfg.carryZ,
                                        0, 0, 0, FALSE, FALSE, FALSE, FALSE, 2, TRUE);
        g_carried = t;
        g_liftAt = Now();
        g_carryAnimState = -1;
    }

    if (!g_carried) return;
    if (!ENTITY::DOES_ENTITY_EXIST(g_carried)) { g_carried = 0; return; }
    if (Now() - g_liftAt < 1000) return; // идёт анимация подъёма

    // Анимация переноски по скорости
    float sp = ENTITY::GET_ENTITY_SPEED(ped);
    int state = g_flying ? 0 : (sp > 4.0f ? 2 : (sp > 0.6f ? 1 : 0));
    if (state != g_carryAnimState)
    {
        const std::string& s = state == 2 ? cfg.anCarryRun : (state == 1 ? cfg.anCarryWalk : cfg.anCarryIdle);
        PlayPowerAnim(ped, ParsePowerAnim(s), 1 | 16 | 32);
        g_carryAnimState = state;
    }
}

// ---------------------------------------------------------------------------
// Удар о землю, хлопок, солнечная вспышка
// ---------------------------------------------------------------------------

struct Pending { DWORD at; int what; };
static std::vector<Pending> g_pending;
enum { P_POUND, P_THUNDER };

static void DoGroundPound(Ped ped)
{
    V3 p = EntityPos(ped);
    bool falling = ENTITY::IS_ENTITY_IN_AIR(ped);
    float strength = falling ? 2.0f : 1.2f;
    Explosion(p - V3{ 0, 0, 1.0f }, cfg.shockExplosionType, 0.0f, true, false, cfg.shockCameraShake * strength);
    PushAround(ped, p, cfg.shockRadius * strength * 0.8f, cfg.shockForce * strength, { 0, 0, 0 }, 0.5f, 1.0f);
    CamShake("LARGE_EXPLOSION_SHAKE", 0.4f * strength);
    Sfx("ground_pound");
}

static void DoThunderClap(Ped ped)
{
    V3 p = EntityPos(ped) + CamForward() * 1.0f;
    Explosion(p, 19, 0.0f, true, false, 1.0f); // ударная волна без урона
    float lift = cfg.tcForce > 0 ? cfg.tcLift / cfg.tcForce : 0.5f;
    PushAround(ped, p, cfg.tcRadius, cfg.tcForce, { 0, 0, 0 }, lift, 1.0f);
    // Бьёт стёкла
    int n = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
        if (Len(EntityPos(g_entBuf[i]) - p) < cfg.tcRadius)
            for (int w = 0; w < 4; ++w) VEHICLE::SMASH_VEHICLE_WINDOW(g_entBuf[i], w);
    CamShake("LARGE_EXPLOSION_SHAKE", 0.8f);
    Sfx("thunder_clap");
}

static void DoSolarFlare(Ped ped)
{
    V3 c = EntityPos(ped);
    Explosion(c, cfg.sfExplosionType, 0.0f, true, false, cfg.sfCameraShake);
    PostFxStart("Rampage");
    CamShake("LARGE_EXPLOSION_SHAKE", cfg.sfCameraShake);
    Sfx("solar_flare_emp");

    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == ped) continue;
        V3 pp = EntityPos(p);
        float d = Len(pp - c);
        if (d > cfg.sfRadius) continue;
        if (cfg.sfKillPeds) PED::APPLY_DAMAGE_TO_PED(p, cfg.sfPedDamage, FALSE);
        PushPed(p, Norm(Norm(pp - c) + V3{ 0, 0, 0.5f }), cfg.sfPedForce * (1.0f - d / cfg.sfRadius * 0.5f));
        if (cfg.sfIgnite && Rand01() < 0.3f) FIRE::START_ENTITY_FIRE(p);
    }
    n = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Vehicle v = g_entBuf[i];
        if (Len(EntityPos(v) - c) > cfg.sfRadius) continue;
        EmpVehicle(v, cfg.sfEmpMs);
        if (cfg.sfDestroyVehicles)
        {
            VEHICLE::SET_VEHICLE_BODY_HEALTH(v, VEHICLE::GET_VEHICLE_BODY_HEALTH(v) - cfg.sfVehicleDamage);
            VEHICLE::SET_VEHICLE_ENGINE_HEALTH(v, -4000.0f);
            if (Rand01() < 0.5f) VEHICLE::EXPLODE_VEHICLE(v, TRUE, FALSE);
        }
    }
    if (cfg.sfIgnite)
        for (int i = 0; i < 10; ++i)
        {
            float ang = Rand01() * 6.2831853f, r = cfg.sfRadius * (0.2f + 0.7f * Rand01());
            FIRE::START_SCRIPT_FIRE(c.x + cosf(ang) * r, c.y + sinf(ang) * r, c.z, 5, FALSE);
        }
}

// ---------------------------------------------------------------------------
// Суперудар
// ---------------------------------------------------------------------------

static void PunchTick(Ped ped)
{
    V3 me = EntityPos(ped);
    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == ped) continue;
        V3 d = EntityPos(p) - me;
        if (Len(d) > 3.0f) continue;
        if (ENTITY::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(p, ped, TRUE))
        {
            float lift = cfg.punchForce > 0 ? cfg.punchLift / cfg.punchForce : 0.3f;
            PushPed(p, Norm(Norm(d) + V3{ 0, 0, lift }), cfg.punchForce);
            ENTITY::CLEAR_ENTITY_LAST_DAMAGE_ENTITY(p);
            Sfx("super_punch", 0.8f);
        }
    }
    n = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Vehicle v = g_entBuf[i];
        V3 d = EntityPos(v) - me;
        if (Len(d) > 4.5f) continue;
        if (ENTITY::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(v, ped, TRUE))
        {
            PushVehicle(v, Norm(Norm(d) + V3{ 0, 0, 0.3f }), cfg.vehiclePunchForce * 0.3f);
            ENTITY::CLEAR_ENTITY_LAST_DAMAGE_ENTITY(v);
            Sfx("super_punch");
        }
    }
}

// ---------------------------------------------------------------------------

void PowersTick(Ped ped, Player pl)
{
    (void)pl;
    float dtMs = FrameTime() * 1000.0f;
    FrozenTick();
    EmpTick();
    PunchTick(ped);
    LiftThrowTick(ped);

    // В режиме замедления G и H управляют пулями (vision.cpp)
    bool bulletKeys = g_bulletTime && cfg.btShowBullets;

    // Дыхания и торнадо — общий перегрев
    bool fb = !bulletKeys && InputDown(cfg.freezeBreath) && !IsCarrying();
    bool sb = !bulletKeys && InputDown(cfg.superBreath) && !IsCarrying() && !fb;
    bool tn = InputDown(cfg.tornado) && !g_flying && !IsCarrying();
    bool any = fb || sb || tn;
    bool ok = any && OverheatUse(g_breathHeat, (float)cfg.ohBreathMax, (float)cfg.ohBreathCool, dtMs);
    if (!any) OverheatCool(g_breathHeat, dtMs, (float)cfg.ohBreathMax);

    if (ok && fb) FreezeBreath(ped);
    if (ok && sb) SuperBreath(ped);
    if (ok && tn) Tornado(ped);
    SfxLoop("freeze_breath", ok && fb, cfg.sndBeam);
    SfxLoop("super_breath", ok && sb, cfg.sndBeam);
    SfxLoop("tornado_spin", ok && tn, cfg.sndBeam);
    BreathAnim(ped, ok && (fb || sb));

    static bool tornadoAnim = false;
    PowerAnim ta = ParsePowerAnim(cfg.anTornado);
    if (ok && tn && !tornadoAnim) { PlayPowerAnim(ped, ta, 1); tornadoAnim = true; }
    if (!(ok && tn) && tornadoAnim) { AI::STOP_ANIM_TASK(ped, S(ta.dict), S(ta.anim), -4.0f); tornadoAnim = false; }

    // Удар о землю (в полёте — пике, обрабатывается в flight.cpp)
    if (!g_flying && InputPressed(cfg.groundPound) && CooldownReady(CD_POUND))
    {
        PowerAnim a = ParsePowerAnim(cfg.anPound);
        PlayPowerAnim(ped, a, 0, 1200);
        g_pending.push_back({ Now() + (DWORD)a.impactMs, P_POUND });
        CooldownStart(CD_POUND);
    }
    if (InputPressed(cfg.thunderClap) && CooldownReady(CD_THUNDER))
    {
        PowerAnim a = ParsePowerAnim(cfg.anThunder);
        if (!g_flying) PlayPowerAnim(ped, a, 0, 1500);
        g_pending.push_back({ Now() + (DWORD)(g_flying ? 0 : a.impactMs), P_THUNDER });
        CooldownStart(CD_THUNDER);
    }
    static DWORD flareFxUntil = 0;
    if (InputPressed(cfg.solarFlare) && CooldownReady(CD_FLARE))
    {
        DoSolarFlare(ped);
        CooldownStart(CD_FLARE);
        flareFxUntil = Now() + 1500;
    }
    if (flareFxUntil && Now() > flareFxUntil && !g_laserFiring)
    {
        PostFxStop("Rampage");
        flareFxUntil = 0;
    }

    for (auto it = g_pending.begin(); it != g_pending.end();)
    {
        if (Now() >= it->at)
        {
            if (it->what == P_POUND)   DoGroundPound(ped);
            if (it->what == P_THUNDER) DoThunderClap(ped);
            it = g_pending.erase(it);
        }
        else ++it;
    }
}

void PowersStop(Ped ped)
{
    DropCarried(ped, false);
    for (auto& kv : g_frozen) Thaw(kv.first, kv.second);
    g_frozen.clear();
    g_emp.clear();
    BreathAnim(ped, false);
    g_pending.clear();
    PostFxStop("Rampage");
}
