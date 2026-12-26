#include "core/runtime.h"

#include <Windows.h>
#include <cstring>
#include <string>

#include "natives.h"

namespace superman {
namespace {
std::string getIniPath() {
    char modulePath[MAX_PATH]{};
    HMODULE module=nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCSTR>(&getIniPath),&module);
    if (!module || GetModuleFileNameA(module,modulePath,MAX_PATH)==0)
        return ".\\Superman.ini";
    char* slash1=strrchr(modulePath,'\\');
    char* slash2=strrchr(modulePath,'/');
    char* slash=slash1;
    if (!slash || (slash2 && slash2>slash)) slash=slash2;
    if (slash) modulePath[static_cast<std::size_t>(slash-modulePath)+1] = 0;
    return std::string(modulePath)+"Superman.ini";
}
}
void Runtime::initialize() {
    if (initialized_) return;
    flightConfig_=FlightConfig::load(getIniPath());
    flightController_.initialize(flightConfig_);
    animationController_.initialize(flightConfig_.superboostFreezeSeconds);
    flightEffects_.initialize(flightConfig_.cameraShakeEnabled, flightConfig_.landingShockwaveEnabled, flightConfig_.sonicBoomEnabled);
    initialized_=true;
}
void Runtime::update() {
    if (!initialized_) return;
    flightController_.update(GAMEPLAY::GET_FRAME_TIME());
    const Ped player=PLAYER::PLAYER_PED_ID();
    animationController_.update(player,flightController_.state(),flightController_.isActive());
    flightEffects_.update(player,flightController_.state(),flightController_.speed());
    if (flightController_.consumeSonicBoom()) flightEffects_.onSonicBoom(player);
    if (flightController_.consumeLandingImpact()) flightEffects_.onLanding(player);
}
void Runtime::shutdown() {
    if (!initialized_) return;
    animationController_.shutdown();
    flightEffects_.shutdown();
    flightController_.shutdown();
    initialized_=false;
}
}
