// Рентген, телескоп, суперслух и замедление времени с видимыми пулями.

#include "common.h"

bool g_xray = false;
bool g_hearing = false;
bool g_bulletTime = false;

// Рамка вокруг человека на экране — видна сквозь стены
static void ScreenBracket(const V3& world, float dist, int r, int g, int b)
{
    float sx, sy;
    if (!WorldToScreen(world, sx, sy)) return;
    float s = Clamp(0.6f / (std::max)(dist, 1.0f), 0.004f, 0.03f);
    float t = 0.0015f;
    GRAPHICS::DRAW_RECT(sx, sy - s, s * 0.9f, t, r, g, b, 200);
    GRAPHICS::DRAW_RECT(sx, sy + s, s * 0.9f, t, r, g, b, 200);
    GRAPHICS::DRAW_RECT(sx - s * 0.45f, sy, t * 0.6f, s * 2.0f, r, g, b, 200);
    GRAPHICS::DRAW_RECT(sx + s * 0.45f, sy, t * 0.6f, s * 2.0f, r, g, b, 200);
}

static void HighlightPeds(Ped self, float range, bool vehicles)
{
    V3 me = EntityPos(self);
    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == self || ENTITY::IS_ENTITY_DEAD(p)) continue;
        V3 pp = EntityPos(p);
        float d = Len(pp - me);
        if (d > range) continue;
        bool hostile = PED::IS_PED_IN_COMBAT(p, self);
        bool animal = !PED::IS_PED_HUMAN(p);
        if (hostile)      ScreenBracket(pp, d, 255, 50, 50);
        else if (animal)  ScreenBracket(pp, d, 120, 255, 120);
        else              ScreenBracket(pp, d, 255, 255, 255);
    }
    if (!vehicles) return;
    n = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        V3 vp = EntityPos(g_entBuf[i]);
        float d = Len(vp - me);
        if (d < range) ScreenBracket(vp, d * 0.5f, 90, 170, 255);
    }
}

// ---------------------------------------------------------------------------
// Телескоп — своя камера поверх игровой, FOV уменьшается, пока держишь O
// ---------------------------------------------------------------------------

static Cam   g_tsCam = 0;
static float g_tsFov = 50.0f;

static void TelescopeTick()
{
    bool hold = InputDown(cfg.telescope);
    if (hold)
    {
        if (!g_tsCam)
        {
            V3 p = CamPos(), r = CamRot();
            g_tsFov = cfg.tsStartFov;
            g_tsCam = CAM::CREATE_CAM_WITH_PARAMS(S("DEFAULT_SCRIPTED_CAMERA"), p.x, p.y, p.z, r.x, r.y, r.z, g_tsFov, TRUE, 2);
            CAM::RENDER_SCRIPT_CAMS(TRUE, FALSE, 0, TRUE, FALSE);
        }
        g_tsFov = (std::max)(cfg.tsMinFov, g_tsFov - cfg.tsZoomSpeed * FrameTime());
        V3 p = CamPos(), r = CamRot();
        CAM::SET_CAM_COORD(g_tsCam, p.x, p.y, p.z);
        CAM::SET_CAM_ROT(g_tsCam, r.x, r.y, r.z, 2);
        CAM::SET_CAM_FOV(g_tsCam, g_tsFov);
        GRAPHICS::DRAW_RECT(0.5f, 0.5f, 0.002f, 0.004f, 255, 255, 255, 200);
    }
    else if (g_tsCam)
    {
        CAM::RENDER_SCRIPT_CAMS(FALSE, FALSE, 0, TRUE, FALSE);
        CAM::DESTROY_CAM(g_tsCam, FALSE);
        g_tsCam = 0;
    }
}

// ---------------------------------------------------------------------------
// Замедление времени и видимые пули
// ---------------------------------------------------------------------------

struct Tracer { V3 pos, vel; bool frozen; bool deflected; DWORD born; };
static std::vector<Tracer> g_tracers;
static std::map<Ped, DWORD> g_lastShotBy;
static DWORD g_lastSnipe = 0;

static void SpawnTracers(Ped self)
{
    V3 me = EntityPos(self);
    V3 chest = ToV3(PED::GET_PED_BONE_COORDS(self, 24818, 0, 0, 0));
    int n = GetPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == self || !PED::IS_PED_SHOOTING(p)) continue;
        V3 pp = EntityPos(p);
        if (Len(pp - me) > cfg.btTrackRadius) continue;
        DWORD& last = g_lastShotBy[p];
        if (Now() - last < 150) continue; // одна «пуля» на выстрел
        last = Now();
        V3 muzzle = ToV3(PED::GET_PED_BONE_COORDS(p, 57005, 0.3f, 0, 0)); // правая рука
        V3 aim = chest + V3{ (Rand01() - 0.5f) * 1.2f, (Rand01() - 0.5f) * 1.2f, (Rand01() - 0.5f) * 0.8f };
        g_tracers.push_back({ muzzle, Norm(aim - muzzle) * cfg.btBulletSpeed, false, false, Now() });
    }
}

static void TracersTick(Ped self)
{
    float dt = FrameTime(); // реальное время — пули летят с заданной скоростью на экране
    V3 chest = ToV3(PED::GET_PED_BONE_COORDS(self, 24818, 0, 0, 0));
    bool freezeKey = InputDown(cfg.freezeBreath);
    bool blowKey = InputPressed(cfg.superBreath);
    bool snipeKey = InputDown(cfg.heatVision);
    int snipeGap = 1000 / (std::max)(1, cfg.btSnipePerSecond);

    for (auto it = g_tracers.begin(); it != g_tracers.end();)
    {
        Tracer& t = *it;
        if (freezeKey) t.frozen = true;
        if (blowKey)
        {
            t.frozen = false;
            t.vel = Norm(t.pos - chest + V3{ 0, 0, 0.3f }) * cfg.btBlowAwaySpeed;
            t.deflected = true;
        }
        if (!t.frozen) t.pos = t.pos + t.vel * dt;

        // Отскок от груди
        if (cfg.btDeflect && !t.deflected && Len(t.pos - chest) < cfg.btDeflectRadius)
        {
            Ptfx(cfg.sparkAsset, cfg.sparkName, t.pos, cfg.sparkScale);
            Sfx("bullet_deflect", 0.6f);
            V3 n = Norm(t.pos - chest);
            t.vel = Norm(t.vel - n * (2.0f * Dot(t.vel, n))) * Len(t.vel);
            t.deflected = true;
        }

        // Снайпер лазером
        bool killed = false;
        if (snipeKey && Now() - g_lastSnipe > (DWORD)snipeGap && Len(t.pos - chest) < cfg.btSnipeRange)
        {
            V3 eye = ToV3(PED::GET_PED_BONE_COORDS(self, 31086, 0, 0, 0));
            const LaserCfg& L = cfg.lasers[g_laserIndex];
            GRAPHICS::DRAW_LINE(eye.x, eye.y, eye.z, t.pos.x, t.pos.y, t.pos.z, L.r, L.g, L.b, 255);
            Ptfx(cfg.sparkAsset, cfg.sparkName, t.pos, 0.5f);
            g_lastSnipe = Now();
            killed = true;
        }

        // Рисуем пулю и светящийся след
        V3 tail = t.pos - Norm(t.vel) * cfg.btTrailLength;
        if (!t.frozen)
            GRAPHICS::DRAW_LINE(tail.x, tail.y, tail.z, t.pos.x, t.pos.y, t.pos.z, cfg.btTrailR, cfg.btTrailG, cfg.btTrailB, 200);
        DrawGlowSphere(t.pos, cfg.btBulletSize, cfg.btTrailR, cfg.btTrailG, cfg.btTrailB, 255);

        bool old = Now() - t.born > 8000 || Len(t.pos - chest) > cfg.btTrackRadius * 1.5f;
        if (killed || (!t.frozen && old)) it = g_tracers.erase(it); else ++it;
    }
}

static void BulletTimeTick(Ped ped)
{
    if (InputPressed(cfg.bulletTime))
    {
        if (!g_bulletTime && CooldownReady(CD_BULLETTIME))
        {
            g_bulletTime = true;
            PostFxStart(cfg.btPostFx);
            Sfx("bullet_time");
        }
        else if (g_bulletTime)
        {
            g_bulletTime = false;
            GAMEPLAY::SET_TIME_SCALE(1.0f);
            PostFxStop(cfg.btPostFx);
            CooldownStart(CD_BULLETTIME);
            // Замороженные пули разлетаются осколками
            for (auto& t : g_tracers) if (t.frozen) Ptfx(cfg.sparkAsset, cfg.sparkName, t.pos, 0.6f);
            g_tracers.clear();
        }
    }
    if (!g_bulletTime) return;
    GAMEPLAY::SET_TIME_SCALE(Clamp(cfg.btScale, 0.05f, 1.0f));
    if (cfg.btShowBullets)
    {
        SpawnTracers(ped);
        TracersTick(ped);
    }
}

// ---------------------------------------------------------------------------

void VisionTick(Ped ped, Player pl)
{
    (void)pl;
    if (InputPressed(cfg.xray))
    {
        g_xray = !g_xray;
        if (g_xray) PostFxStart(cfg.xrayPostFx); else PostFxStop(cfg.xrayPostFx);
    }
    if (g_xray && cfg.xrayMarkers) HighlightPeds(ped, cfg.xrayRange, true);

    if (InputPressed(cfg.hearing))
    {
        g_hearing = !g_hearing;
        if (!g_hearing) UI::SET_RADAR_ZOOM(0);
    }
    if (g_hearing)
    {
        UI::SET_RADAR_ZOOM(cfg.hrRadarZoom > 0 ? cfg.hrRadarZoom : 1400);
        if (cfg.hrThroughWalls) HighlightPeds(ped, cfg.hrRadius, false);
    }

    TelescopeTick();
    BulletTimeTick(ped);
}

void VisionStop()
{
    if (g_xray) PostFxStop(cfg.xrayPostFx);
    g_xray = false;
    if (g_hearing) UI::SET_RADAR_ZOOM(0);
    g_hearing = false;
    if (g_bulletTime)
    {
        GAMEPLAY::SET_TIME_SCALE(1.0f);
        PostFxStop(cfg.btPostFx);
    }
    g_bulletTime = false;
    g_tracers.clear();
    if (g_tsCam)
    {
        CAM::RENDER_SCRIPT_CAMS(FALSE, FALSE, 0, TRUE, FALSE);
        CAM::DESTROY_CAM(g_tsCam, FALSE);
        g_tsCam = 0;
    }
}
