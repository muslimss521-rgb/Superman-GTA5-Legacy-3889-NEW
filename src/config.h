#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <string>

struct Config
{
    // General
    bool enabledOnStart = true;
    int  keyToggleMod   = VK_F7;
    int  keyDebug       = VK_F8;

    // Keys
    int keyFly         = 'H';
    int keyAscend      = VK_SPACE;
    int keyDescend     = VK_LCONTROL;
    int keyBoost       = VK_LSHIFT;
    int keyHeatVision  = 'J';
    int keyGroundPound = 'K';
    int keyThrow       = 'L';

    // Flight
    float flySpeed     = 25.0f;
    float boostSpeed   = 90.0f;
    float verticalSpeed= 15.0f;
    float acceleration = 3.5f;
    float diveSpeed    = 70.0f;

    // Powers
    bool  superRun        = true;
    float superRunSpeed   = 28.0f;
    bool  superJump       = true;
    float meleeMultiplier = 50.0f;
    float punchForce      = 60.0f;
    float throwSpeed      = 60.0f;
    float shockwaveRadius = 15.0f;
    float shockwaveForce  = 40.0f;
    float ramForce        = 30.0f;

    // Heat vision
    std::string heatWeapon   = "VEHICLE_WEAPON_PLAYER_LASER";
    int         heatDamage   = 200;
    float       heatRange    = 120.0f;
    int         heatInterval = 90; // мс между выстрелами

    // Animations
    std::string animDict  = "gtaxdevanim_2";        // файл gtaxdevanim_2.ycd
    std::string flyAnim   = "flying_forward";       // обычный полёт
    std::string boostAnim = "flying_forward_super"; // полёт с ускорением и пике
    std::string hoverAnim = "levitate_idle";        // зависание
    std::string dropAnim  = "levitate_idle";        // падение (вместо скайдайва/парашюта)

    bool disableParachute = true;
    int  animFlags        = 1 | 8 | 2048;
    bool animLock         = true;
    bool headFix          = true; // поворачивать голову вперёд в полёте
};

extern Config cfg;

void SetModuleHandleForConfig(HMODULE module);
void LoadConfig();
