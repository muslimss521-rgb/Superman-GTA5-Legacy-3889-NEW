#include "core/runtime.h"
#include "config/ini.h"
#include "lasers/heat_natives.h"
#include <utility>
#include <array>
#include <algorithm>
#include <cmath>
#include "natives.h"

namespace superman {
namespace {
using Proofs = std::array<BOOL,8>;
bool readProofs(Ped ped, Proofs& p) {
    // GET_ENTITY_PROOFS отсутствует в заголовке SDK 2016 года.
    return invoke<BOOL>(0xBE8CD9BE829BBEBFULL,ped,&p[0],&p[1],&p[2],&p[3],
                        &p[4],&p[5],&p[6],&p[7]) != FALSE;
}
void writeProofs(Ped ped, const Proofs& p) {
    ENTITY::SET_ENTITY_PROOFS(ped,p[0],p[1],p[2],p[3],p[4],p[5],p[6],p[7]);
}
}

void Runtime::releaseProtection() noexcept {
    Proofs p{};
    const bool same = protectedPed_ && ENTITY::DOES_ENTITY_EXIST(protectedPed_) &&
        ENTITY::GET_ENTITY_MODEL(protectedPed_) == protectedModel_;
    if (same && changedBlast_) PED::SET_PED_CONFIG_FLAG(protectedPed_,108,FALSE);
    changedBlast_ = false;
    if (same && added_ && readProofs(protectedPed_,p)) {
        for (unsigned i=0; i<4; ++i) if (added_ & (1u<<i)) p[i] = FALSE;
        writeProofs(protectedPed_,p);
    }
    protectedPed_ = 0;
    remaining_ = 0;
    added_ = 0;
}

void Runtime::updateProtection(bool active, float dt) {
    if ((!protectionMask_ && !suppressBlast_) || (!active && !protectedPed_)) return;
    const Ped ped = PLAYER::PLAYER_PED_ID();
    if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped) || ENTITY::IS_ENTITY_DEAD(ped) ||
        CUTSCENE::IS_CUTSCENE_ACTIVE() || STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS() ||
        PED::IS_PED_IN_ANY_VEHICLE(ped,TRUE)) {
        releaseProtection();
        return;
    }
    const Hash model = ENTITY::GET_ENTITY_MODEL(ped);
    if (protectedPed_ && (protectedPed_ != ped || protectedModel_ != model)) releaseProtection();
    if (active) remaining_ = grace_;
    else {
        remaining_ -= dt;
        if (!protectedPed_ || remaining_ <= 0.f) { releaseProtection(); return; }
    }
    protectedPed_ = ped;
    protectedModel_ = model;
    // 108 блокирует реакцию ragdoll именно на взрыв, включая атаку пешком.
    if (suppressBlast_ && !PED::GET_PED_CONFIG_FLAG(ped,108,TRUE)) {
        PED::SET_PED_CONFIG_FLAG(ped,108,TRUE);
        changedBlast_ = true;
    }
    Proofs p{};
    if (!protectionMask_ || !readProofs(ped,p)) return; // Не затираем неизвестные флаги.
    bool changed = false;
    for (unsigned i=0; i<4; ++i) if ((protectionMask_ & (1u<<i)) && !p[i]) {
        p[i] = TRUE;
        added_ |= 1u<<i;
        changed = true;
    }
    if (changed) writeProofs(ped,p);
}

void Runtime::initialize(HMODULE module) {
    if (module_) return;
    module_ = module;
    lastPower_ = FlightController::powerDown();
}

void Runtime::activate() {
    const auto module = module_;
    const auto path = ini::iniPath(module);
    if (!path.empty() && !ini::Section(path, L"General").flag(L"Enabled", true)) return;
    const auto config = FlightConfig::load(module);
    auto vision = heat::Config::load(path, config);
    if (!config.enabled && !vision.enabled) return;
#ifdef SUPERMAN_HEAT_TRACE
    if (vision.enabled && ini::Section(path,L"HeatVision").flag(L"TraceNatives",true))
        heat::trace::openLog(path);
#endif
    const ini::Section protection(path,L"Protection");
    const bool protect = protection.flag(L"Enabled",true);
    suppressBlast_ = protect && protection.flag(L"ExplosionRagdoll",true);
    protectionMask_ = protect ?
        (protection.flag(L"Bullets",false) ? 1u : 0u) |
        (protection.flag(L"Fire",true) ? 2u : 0u) |
        (protection.flag(L"Explosion",true) ? 4u : 0u) |
        (protection.flag(L"Collision",true) ? 8u : 0u) : 0u;
    grace_ = protection.number(L"GraceSeconds",2.f,0.f,10.f);
    flight_.initialize(config);
    animation_.initialize(config);
    effects_.initialize(config,module);
    initialized_ = true;
    heat_.initialize(std::move(vision), config.enabled);
}

void Runtime::update() {
    if (!module_) return;
    // До F10 не загружаем ресурсы и не перехватываем действия GTA.
    const bool down = FlightController::powerDown();
    const bool toggle = down && !lastPower_;
    lastPower_ = down;
    if (toggle) {
        DWORD process = 0;
        GetWindowThreadProcessId(GetForegroundWindow(), &process);
        if (process == GetCurrentProcessId() && !UI::IS_PAUSE_MENU_ACTIVE()) {
            const bool wasActive = initialized_;
            if (wasActive) deactivate();
            else activate();
            if (wasActive != initialized_) {
                UI::_SET_NOTIFICATION_TEXT_ENTRY(const_cast<char*>("STRING"));
                UI::_ADD_TEXT_COMPONENT_STRING(const_cast<char*>(
                    initialized_ ? "Superman ~g~ON" : "Superman ~r~OFF"));
                UI::_DRAW_NOTIFICATION(FALSE, FALSE);
            }
            return;
        }
    }
    if (!initialized_) return;
    // Только контроллер полёта меняет автомат. Все потребители видят один и тот же
    // кадр, включая результаты коллизий, Landing и одноразовый переход на сверхзвук.
    const float elapsed = GAMEPLAY::GET_FRAME_TIME();
    const float dt = std::isfinite(elapsed) ? std::clamp(elapsed,0.f,.1f) : 0.f;
    FlightFrame frame = flight_.update(dt, heat_.aiming());
    // Включаем до обработки попаданий и ударной волны, в том числе для Blast.
    updateProtection(frame.active() || frame.state == FlightState::Landing ||
                     heat_.aiming() || heat_.phase() == heat::Phase::Burst, dt);
    if (frame.command > .5f) frame.afterProtection = flight_.readHorizontal();
    animation_.update(frame);
    if (frame.command > .5f) frame.afterPose = flight_.readHorizontal();
    effects_.update(frame);
    heat_.update(frame);
    flight_.finishMotion(frame);
#ifdef SUPERMAN_HEAT_TRACE
    heat::trace::flight(frame);
#endif
}

void Runtime::shutdown() noexcept {
    deactivate();
    module_ = nullptr;
}

void Runtime::deactivate() noexcept {
    if (!initialized_) return;
    releaseProtection();
    heat_.shutdown();
    effects_.shutdown();
    animation_.shutdown();
    flight_.shutdown();
#ifdef SUPERMAN_HEAT_TRACE
    heat::trace::closeLog();
#endif
    initialized_ = false;
}
} // namespace superman
