// HUD, прицел, кулдауны и перегрев.

#include "common.h"

// ---------------------------------------------------------------------------
// Кулдауны
// ---------------------------------------------------------------------------

static DWORD g_cdUntil[CD_COUNT] = {};
static const char* g_cdNames[CD_COUNT] = { "Хлопок", "Удар о землю", "Пайлдрайвер", "Солнечная вспышка",
                                           "Добивание", "Апперкот", "Замедление", "Суперпрыжок" };

bool CooldownReady(CooldownId id)
{
    if (!cfg.cdEnabled) return true;
    return Now() >= g_cdUntil[id];
}

void CooldownStart(CooldownId id)
{
    if (!cfg.cdEnabled || cfg.cdMs[id] <= 0) return;
    g_cdUntil[id] = Now() + cfg.cdMs[id];
}

// ---------------------------------------------------------------------------
// Перегрев
// ---------------------------------------------------------------------------

Overheat g_laserHeat, g_breathHeat;

bool OverheatUse(Overheat& o, float maxMs, float cooldownMs, float dtMs)
{
    if (!cfg.ohEnabled) return true;
    if (o.Locked()) return false;
    o.heatMs += dtMs;
    if (o.heatMs >= maxMs)
    {
        o.heatMs = 0;
        o.lockedUntil = Now() + (DWORD)cooldownMs;
        Notify("~r~Перегрев!~s~ Нужно остыть");
        return false;
    }
    return true;
}

void OverheatCool(Overheat& o, float dtMs, float maxMs)
{
    // Остывает вдвое быстрее, чем нагревается
    o.heatMs = (std::max)(0.0f, o.heatMs - dtMs * 2.0f);
    (void)maxMs;
}

// ---------------------------------------------------------------------------
// HUD
// ---------------------------------------------------------------------------

static void Bar(float x, float y, float w, float h, float frac, int r, int g, int b)
{
    frac = Clamp(frac, 0.0f, 1.0f);
    GRAPHICS::DRAW_RECT(x + w * 0.5f, y + h * 0.5f, w, h, 0, 0, 0, 140);
    if (frac > 0)
        GRAPHICS::DRAW_RECT(x + w * frac * 0.5f, y + h * 0.5f, w * frac, h, r, g, b, 220);
}

static void HeatBar(const char* label, const Overheat& o, float maxMs, float cooldownMs, float x, float& y)
{
    if (!cfg.ohEnabled) return;
    float frac; int r = 255, g = 140, b = 0;
    if (o.Locked())
    {
        frac = (o.lockedUntil - Now()) / cooldownMs;
        r = 255; g = 40; b = 40;
    }
    else
    {
        frac = o.heatMs / maxMs;
        if (frac <= 0.01f) return;
    }
    DrawText2D(label, x, y, cfg.hudScale * 0.8f, 255, 255, 255, 220);
    Bar(x + 0.06f, y + 0.008f, 0.08f, 0.008f, frac, r, g, b);
    y += 0.022f;
}

void DrawHud(Ped ped)
{
    if (!cfg.showHud || !g_enabled) return;
    float x = cfg.hudX, y = cfg.hudY;
    float s = cfg.hudScale;

    std::string line = "~b~SUPERMAN~s~";
    if (FlightMode() > 0) line += FlightMode() == 3 ? "  ~r~СВЕРХЗВУК~s~" : (FlightMode() == 2 ? "  ~y~УСКОРЕНИЕ~s~" : "  ПОЛЁТ");
    line += "  ~y~" + cfg.lasers[g_laserIndex].name + "~s~";
    if (g_xray)       line += "  ~g~РЕНТГЕН~s~";
    if (g_hearing)    line += "  ~g~СЛУХ~s~";
    if (g_bulletTime) line += "  ~p~ЗАМЕДЛЕНИЕ~s~";
    if (IsCarrying()) line += "  ~o~НЕСУ~s~";
    DrawText2D(line, x, y, s, 255, 255, 255, 230);
    y += 0.03f;

    if (FlightMode() > 0)
    {
        char buf[48];
        snprintf(buf, sizeof(buf), "%.0f км/ч", FlightSpeed() * 3.6f);
        DrawText2D(buf, x, y, s * 0.8f, 200, 200, 200, 200);
        y += 0.022f;
    }

    if (cfg.ohLaserEnabled) HeatBar("Лазер", g_laserHeat, (float)cfg.ohLaserMax, (float)cfg.ohLaserCool, x, y);
    HeatBar("Дыхание", g_breathHeat, (float)cfg.ohBreathMax, (float)cfg.ohBreathCool, x, y);

    if (cfg.cdEnabled && cfg.cdShowHud)
    {
        DWORD n = Now();
        for (int i = 0; i < CD_COUNT; ++i)
        {
            if (n >= g_cdUntil[i]) continue;
            char buf[64];
            snprintf(buf, sizeof(buf), "%s: %.1f с", g_cdNames[i], (g_cdUntil[i] - n) / 1000.0f);
            DrawText2D(buf, x, y, s * 0.75f, 255, 120, 120, 210);
            y += 0.02f;
        }
    }
    (void)ped;
}

// ---------------------------------------------------------------------------
// Прицел. Ромб рисуем точками, потому что прямоугольники нельзя повернуть.
// ---------------------------------------------------------------------------

static void Diamond(float cx, float cy, float size, int r, int g, int b, int a, float thick)
{
    int rx = 0, ry = 0;
    GRAPHICS::GET_SCREEN_RESOLUTION(&rx, &ry);
    float aspect = (rx > 0 && ry > 0) ? (float)ry / (float)rx : 9.0f / 16.0f;
    float sx = size * aspect, sy = size;
    const int steps = 10;
    for (int side = 0; side < 4; ++side)
    {
        float x0 = (side == 0 || side == 3) ? 0 : 0, y0 = 0;
        float ax, ay, bx, by;
        switch (side)
        {
        case 0: ax = 0;   ay = -sy; bx = sx;  by = 0;   break;
        case 1: ax = sx;  ay = 0;   bx = 0;   by = sy;  break;
        case 2: ax = 0;   ay = sy;  bx = -sx; by = 0;   break;
        default: ax = -sx; ay = 0;  bx = 0;   by = -sy; break;
        }
        (void)x0; (void)y0;
        for (int i = 0; i <= steps; ++i)
        {
            float t = (float)i / steps;
            GRAPHICS::DRAW_RECT(cx + ax + (bx - ax) * t, cy + ay + (by - ay) * t, thick * aspect, thick, r, g, b, a);
        }
    }
}

void DrawReticle()
{
    if (!cfg.reticle || !g_enabled) return;
    float cx = 0.5f, cy = 0.5f;
    float sz = cfg.reticleSize * 2.2f;
    int r = cfg.reticleR, g = cfg.reticleG, b = cfg.reticleB;

    if (cfg.reticleStyle == "cross")
    {
        float l = sz * 1.6f, t = 0.0015f;
        GRAPHICS::DRAW_RECT(cx - l, cy, l, t, r, g, b, 220);
        GRAPHICS::DRAW_RECT(cx + l, cy, l, t, r, g, b, 220);
        GRAPHICS::DRAW_RECT(cx, cy - l * 1.7f, t * 0.6f, l * 1.7f, r, g, b, 220);
        GRAPHICS::DRAW_RECT(cx, cy + l * 1.7f, t * 0.6f, l * 1.7f, r, g, b, 220);
    }
    else if (cfg.reticleStyle == "diamond")
    {
        Diamond(cx, cy, sz * 2.0f, r, g, b, 220, 0.0018f);
    }
    else // shield: красный контур и золотой ромб внутри
    {
        Diamond(cx, cy, sz * 2.4f, 220, 20, 30, 230, 0.0022f);
        Diamond(cx, cy, sz * 1.3f, 255, 200, 40, 230, 0.0016f);
        GRAPHICS::DRAW_RECT(cx, cy, 0.0012f, 0.002f, r, g, b, 255);
    }
}
