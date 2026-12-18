#pragma once
// Общие типы, утилиты и состояние мода SuperHero V.

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "main.h"
#include "natives.h"
#include "types.h"
#include "config.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

#define SHV_VERSION "v10"

// ---------------------------------------------------------------------------
// Математика
// ---------------------------------------------------------------------------

struct V3
{
    float x, y, z;
    V3 operator+(const V3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    V3 operator-(const V3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    V3 operator*(float k)     const { return { x * k, y * k, z * k }; }
};

inline V3    ToV3(const Vector3& v) { return { v.x, v.y, v.z }; }
inline float Len(const V3& v)       { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline float Dot(const V3& a, const V3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3    Cross(const V3& a, const V3& b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
inline V3 Norm(const V3& v)
{
    float l = Len(v);
    return l > 0.0001f ? v * (1.0f / l) : V3{ 0, 0, 0 };
}
inline float Clamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float Rad(float deg) { return deg * 0.01745329252f; }
inline float Rand01() { return (float)(rand() % 10000) / 10000.0f; }

// Нативы SDK принимают char*, а не const char*
inline char* S(const char* s)        { return const_cast<char*>(s); }
inline char* S(const std::string& s) { return const_cast<char*>(s.c_str()); }

// ---------------------------------------------------------------------------
// Утилиты (util.cpp)
// ---------------------------------------------------------------------------

void  Notify(const std::string& text);
V3    EntityPos(Entity e);
DWORD Now();
float FrameTime();       // реальное время кадра (не зависит от замедления)

// Ввод: клавиша + кнопка геймпада (индекс контрола GTA, -1 — нет)
void  PollKeys();
bool  KeyDown(int vk);
bool  KeyPressed(int vk);
bool  KeyReleased(int vk);
bool  UsingPad();
bool  InputDown(const Bind& b);
bool  InputPressed(const Bind& b);

// Камера
V3    CamRot();
V3    CamPos();
V3    CamForward();
V3    CamRight();

// Луч из камеры
bool  RaycastFromCamera(Ped ignore, float range, V3& hitPos, Entity& hitEnt);

// Мир
int   GetPeds(int* buf, int max);
int   GetVehicles(int* buf, int max);
int   GetObjects(int* buf, int max);
extern int g_entBuf[1024];
extern int g_entBuf2[1024];

// Физика
void  PushPed(Ped target, const V3& dir, float force);
void  PushVehicle(Vehicle veh, const V3& dir, float speed);
void  PushAround(Ped self, const V3& center, float radius, float force, const V3& bias, float lift, float vehMult = 0.6f);

// Эффекты
bool  EnsureAnimDict(const std::string& dict);
bool  EnsurePtfx(const std::string& asset);
void  Ptfx(const std::string& asset, const std::string& name, const V3& p, float scale, float r = -1, float g = -1, float b = -1);
void  Explosion(const V3& p, int type, float damage, bool audible, bool invisible, float shake);
void  CamShake(const char* name, float amp);
void  PostFxStart(const std::string& name);
void  PostFxStop(const std::string& name);
void  DrawGlowSphere(const V3& p, float size, int r, int g, int b, int a);
bool  WorldToScreen(const V3& p, float& sx, float& sy);
void  DrawText2D(const std::string& text, float x, float y, float scale, int r, int g, int b, int a, bool center = false);

// Анимации сил "dict|anim|impact_ms"
struct PowerAnim { std::string dict, anim; int impactMs = 0; };
PowerAnim ParsePowerAnim(const std::string& s);
void  PlayPowerAnim(Ped ped, const PowerAnim& a, int flags = 0, int durationMs = -1);

// ---------------------------------------------------------------------------
// Звук (sound.cpp): WAV из папки рядом с .asi
// ---------------------------------------------------------------------------

void  SoundInit(HMODULE module);
void  Sfx(const char* name, float volume = 1.0f);           // разовый
void  SfxLoop(const char* name, bool on, float volume = 1.0f); // зацикленный
void  SoundStopAll();

// ---------------------------------------------------------------------------
// HUD, кулдауны, перегрев (hud.cpp)
// ---------------------------------------------------------------------------

enum CooldownId { CD_THUNDER, CD_POUND, CD_PILEDRIVE, CD_FLARE, CD_TAKEDOWN, CD_UPPERCUT, CD_BULLETTIME, CD_JUMP, CD_COUNT };
bool  CooldownReady(CooldownId id);
void  CooldownStart(CooldownId id);

struct Overheat
{
    float heatMs = 0;      // сколько уже держали
    DWORD lockedUntil = 0; // перегрет до
    bool  Locked() const { return Now() < lockedUntil; }
};
extern Overheat g_laserHeat, g_breathHeat;
bool  OverheatUse(Overheat& o, float maxMs, float cooldownMs, float dtMs); // false — перегрелось
void  OverheatCool(Overheat& o, float dtMs, float maxMs);

void  DrawHud(Ped ped);
void  DrawReticle();

// ---------------------------------------------------------------------------
// Общее состояние
// ---------------------------------------------------------------------------

extern bool g_enabled;
extern bool g_flying;
extern bool g_supersonic;
extern bool g_xray;
extern bool g_hearing;
extern bool g_bulletTime;
extern int  g_laserIndex;   // 0..4
extern bool g_laserFiring;
extern bool g_debug;

static const Hash PARACHUTE_HASH = 0xFBAB5776; // GADGET_PARACHUTE

// flight.cpp
void  FlightTick(Ped ped, Player pl);
void  StopFlight(Ped ped);
bool  AnchorActive(Ped ped);
float FlightSpeed();
void  ApplyPassive(Ped ped, Player pl);
void  RemovePassive(Ped ped, Player pl);
void  LandingShockwave(Ped ped, float strength);
float TimeComp();   // множитель скорости игрока при замедлении времени

// lasers.cpp
void  LasersTick(Ped ped);
void  LasersStop();

// powers.cpp
void  PowersTick(Ped ped, Player pl);
void  PowersStop(Ped ped);
void  FreezePed(Ped p, int durationMs, bool permanent, const V3* hitPos);
void  EmpVehicle(Vehicle v, int durationMs);
void  FrozenTick();
bool  IsCarrying();

// vision.cpp
void  VisionTick(Ped ped, Player pl);
void  VisionStop();
