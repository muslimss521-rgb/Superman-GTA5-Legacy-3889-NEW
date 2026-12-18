#include "common.h"

int g_entBuf[1024];
int g_entBuf2[1024];

void Notify(const std::string& text)
{
    if (!cfg.notifications) return;
    UI::_SET_NOTIFICATION_TEXT_ENTRY(S("STRING"));
    UI::_ADD_TEXT_COMPONENT_STRING(S(text));
    UI::_DRAW_NOTIFICATION(FALSE, FALSE);
}

V3    EntityPos(Entity e) { return ToV3(ENTITY::GET_ENTITY_COORDS(e, TRUE)); }
DWORD Now() { return GetTickCount(); }

// Реальное время кадра в секундах. GET_FRAME_TIME при замедлении времени
// тоже замедляется, а нам нужно «настоящее» время для своих таймеров.
float FrameTime()
{
    static DWORD last = 0;
    static float dt = 0.016f;
    static int   frame = -1;
    int f = GAMEPLAY::GET_FRAME_COUNT();
    if (f != frame)
    {
        DWORD n = GetTickCount();
        if (last) dt = Clamp((n - last) / 1000.0f, 0.001f, 0.1f);
        last = n;
        frame = f;
    }
    return dt;
}

// ---------------------------------------------------------------------------
// Ввод
// ---------------------------------------------------------------------------

static bool g_keyCur[256], g_keyPrev[256];
static bool g_padCur[360], g_padPrev[360];

static bool GameFocused()
{
    static HWND gameWnd = nullptr;
    if (!gameWnd) gameWnd = FindWindowA("grcWindow", nullptr);
    return gameWnd == nullptr || GetForegroundWindow() == gameWnd;
}

bool UsingPad() { return !CONTROLS::_GET_LAST_INPUT_METHOD(2); }

void PollKeys()
{
    bool focused = GameFocused();
    for (int i = 0; i < 256; ++i)
    {
        g_keyPrev[i] = g_keyCur[i];
        g_keyCur[i]  = focused && (GetAsyncKeyState(i) & 0x8000) != 0;
    }
    bool pad = UsingPad();
    for (int i = 0; i < 360; ++i)
    {
        g_padPrev[i] = g_padCur[i];
        g_padCur[i]  = false;
    }
    if (!pad) return;
    // Опрашиваем только используемые контролы
    const Bind* binds[] = { &cfg.fly, &cfg.descend, &cfg.land, &cfg.supersonic, &cfg.heatVision, &cfg.freezeBreath,
                            &cfg.liftThrow, &cfg.groundPound, &cfg.xray, &cfg.thunderClap, &cfg.tornado, &cfg.superBreath,
                            &cfg.bulletTime, &cfg.uppercut, &cfg.takedown, &cfg.lockTarget, &cfg.laserCycle, &cfg.telescope,
                            &cfg.hearing, &cfg.piledrive, &cfg.solarFlare, &cfg.combatMode, &cfg.toggle };
    for (const Bind* b : binds)
        if (b->pad >= 0 && b->pad < 360)
            g_padCur[b->pad] = CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, b->pad) != 0;
}

bool KeyDown(int vk)     { return vk > 0 && vk < 256 && g_keyCur[vk]; }
bool KeyPressed(int vk)  { return vk > 0 && vk < 256 && g_keyCur[vk] && !g_keyPrev[vk]; }
bool KeyReleased(int vk) { return vk > 0 && vk < 256 && !g_keyCur[vk] && g_keyPrev[vk]; }

bool InputDown(const Bind& b)
{
    if (KeyDown(b.key)) return true;
    return b.pad >= 0 && b.pad < 360 && g_padCur[b.pad];
}
bool InputPressed(const Bind& b)
{
    if (KeyPressed(b.key)) return true;
    return b.pad >= 0 && b.pad < 360 && g_padCur[b.pad] && !g_padPrev[b.pad];
}

// ---------------------------------------------------------------------------
// Камера и луч
// ---------------------------------------------------------------------------

V3 CamRot() { return ToV3(CAM::GET_GAMEPLAY_CAM_ROT(2)); }
V3 CamPos() { return ToV3(CAM::GET_GAMEPLAY_CAM_COORD()); }
V3 CamForward()
{
    V3 r = CamRot();
    float p = Rad(r.x), y = Rad(r.z);
    return { -sinf(y) * cosf(p), cosf(y) * cosf(p), sinf(p) };
}
V3 CamRight()
{
    float y = Rad(CamRot().z);
    return { cosf(y), sinf(y), 0.0f };
}

bool RaycastFromCamera(Ped ignore, float range, V3& hitPos, Entity& hitEnt)
{
    V3 cam = CamPos();
    V3 end = cam + CamForward() * range;
    int ray = WORLDPROBE::_CAST_RAY_POINT_TO_POINT(cam.x, cam.y, cam.z, end.x, end.y, end.z, -1, ignore, 7);
    BOOL hit = FALSE; Vector3 pos, normal; Entity ent = 0;
    WORLDPROBE::_GET_RAYCAST_RESULT(ray, &hit, &pos, &normal, &ent);
    if (hit)
    {
        hitPos = ToV3(pos);
        hitEnt = ent;
        return true;
    }
    hitPos = end;
    hitEnt = 0;
    return false;
}

// ---------------------------------------------------------------------------
// Мир и физика
// ---------------------------------------------------------------------------

int GetPeds(int* buf, int max)     { return worldGetAllPeds(buf, max); }
int GetVehicles(int* buf, int max) { return worldGetAllVehicles(buf, max); }
int GetObjects(int* buf, int max)  { return worldGetAllObjects(buf, max); }

void PushPed(Ped target, const V3& dir, float force)
{
    PED::SET_PED_TO_RAGDOLL(target, 4000, 4000, 0, FALSE, FALSE, FALSE);
    ENTITY::APPLY_FORCE_TO_ENTITY(target, 1, dir.x * force, dir.y * force, dir.z * force,
                                  0.0f, 0.0f, 0.0f, 0, FALSE, TRUE, TRUE, FALSE, TRUE);
}

void PushVehicle(Vehicle veh, const V3& dir, float speed)
{
    V3 cur = ToV3(ENTITY::GET_ENTITY_VELOCITY(veh));
    V3 nv  = cur + dir * speed;
    ENTITY::SET_ENTITY_VELOCITY(veh, nv.x, nv.y, nv.z);
}

void PushAround(Ped self, const V3& center, float radius, float force, const V3& bias, float lift, float vehMult)
{
    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == self || PED::IS_PED_IN_ANY_VEHICLE(p, FALSE)) continue;
        V3 d = EntityPos(p) - center;
        float dist = Len(d);
        if (dist > radius) continue;
        V3 dir = Norm(Norm(d) + bias);
        dir.z += lift;
        PushPed(p, Norm(dir), force * (1.0f - dist / radius * 0.6f));
    }

    n = GetVehicles(g_entBuf, 1024);
    Vehicle own = PED::GET_VEHICLE_PED_IS_IN(self, TRUE);
    for (int i = 0; i < n; ++i)
    {
        Vehicle v = g_entBuf[i];
        if (v == own && PED::IS_PED_IN_VEHICLE(self, v, FALSE)) continue;
        V3 d = EntityPos(v) - center;
        float dist = Len(d);
        if (dist > radius) continue;
        V3 dir = Norm(Norm(d) + bias);
        dir.z += lift;
        PushVehicle(v, Norm(dir), force * vehMult * (1.0f - dist / radius * 0.6f));
    }
}

// ---------------------------------------------------------------------------
// Эффекты
// ---------------------------------------------------------------------------

bool EnsureAnimDict(const std::string& dict)
{
    if (dict.empty()) return false;
    if (STREAMING::HAS_ANIM_DICT_LOADED(S(dict))) return true;
    STREAMING::REQUEST_ANIM_DICT(S(dict));
    return false;
}

bool EnsurePtfx(const std::string& asset)
{
    if (asset.empty()) return false;
    if (STREAMING::HAS_NAMED_PTFX_ASSET_LOADED(S(asset))) return true;
    STREAMING::REQUEST_NAMED_PTFX_ASSET(S(asset));
    return false;
}

void Ptfx(const std::string& asset, const std::string& name, const V3& p, float scale, float r, float g, float b)
{
    if (name.empty() || !EnsurePtfx(asset)) return;
    GRAPHICS::_SET_PTFX_ASSET_NEXT_CALL(S(asset));
    if (r >= 0) GRAPHICS::SET_PARTICLE_FX_NON_LOOPED_COLOUR(r, g, b);
    GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(S(name), p.x, p.y, p.z, 0, 0, 0, scale, FALSE, FALSE, FALSE);
}

void Explosion(const V3& p, int type, float damage, bool audible, bool invisible, float shake)
{
    if (type < 0) return;
    FIRE::ADD_EXPLOSION(p.x, p.y, p.z, type, damage, audible, invisible, shake);
}

void CamShake(const char* name, float amp)
{
    if (amp <= 0) return;
    CAM::SHAKE_GAMEPLAY_CAM(S(name), amp);
}

void PostFxStart(const std::string& name) { if (!name.empty()) GRAPHICS::_START_SCREEN_EFFECT(S(name), 0, TRUE); }
void PostFxStop(const std::string& name)  { if (!name.empty()) GRAPHICS::_STOP_SCREEN_EFFECT(S(name)); }

void DrawGlowSphere(const V3& p, float size, int r, int g, int b, int a)
{
    if (size <= 0) return;
    GRAPHICS::DRAW_MARKER(28, p.x, p.y, p.z, 0, 0, 0, 0, 0, 0, size, size, size,
                          r, g, b, a, FALSE, FALSE, 2, FALSE, nullptr, nullptr, FALSE);
}

bool WorldToScreen(const V3& p, float& sx, float& sy)
{
    return GRAPHICS::_WORLD3D_TO_SCREEN2D(p.x, p.y, p.z, &sx, &sy) != 0;
}

void DrawText2D(const std::string& text, float x, float y, float scale, int r, int g, int b, int a, bool center)
{
    UI::SET_TEXT_FONT(4);
    UI::SET_TEXT_SCALE(0.0f, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_OUTLINE();
    if (center) UI::SET_TEXT_CENTRE(TRUE);
    UI::_SET_TEXT_ENTRY(S("STRING"));
    UI::_ADD_TEXT_COMPONENT_STRING(S(text));
    UI::_DRAW_TEXT(x, y);
}

PowerAnim ParsePowerAnim(const std::string& s)
{
    PowerAnim a;
    size_t p1 = s.find('|');
    if (p1 == std::string::npos) { a.dict = s; return a; }
    a.dict = s.substr(0, p1);
    size_t p2 = s.find('|', p1 + 1);
    a.anim = s.substr(p1 + 1, p2 == std::string::npos ? std::string::npos : p2 - p1 - 1);
    if (p2 != std::string::npos) a.impactMs = atoi(s.c_str() + p2 + 1);
    return a;
}

void PlayPowerAnim(Ped ped, const PowerAnim& a, int flags, int durationMs)
{
    if (a.anim.empty() || !EnsureAnimDict(a.dict)) return;
    AI::TASK_PLAY_ANIM(ped, S(a.dict), S(a.anim), 8.0f, -8.0f, durationMs, flags, 0.0f, FALSE, FALSE, FALSE);
}
