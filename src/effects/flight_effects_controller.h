#pragma once
#include "types.h"
#include "flight/flight_controller.h"

namespace superman {
class FlightEffectsController {
public:
    void initialize(bool cameraShake, bool landingShockwave, bool sonicBoom) noexcept { enabled_=true; cameraShakeEnabled_=cameraShake; landingShockwaveEnabled_=landingShockwave; sonicBoomEnabled_=sonicBoom; }
    void update(Ped player, FlightState state, float speed);
    void onSonicBoom(Ped player);
    void onTakeoff(Ped player);
    void onLanding(Ped player);
    void shutdown() noexcept;
private:
    bool enabled_=true;
    bool cameraShakeEnabled_=true;
    bool landingShockwaveEnabled_=true;
    bool sonicBoomEnabled_=true;
    FlightState previousState_=FlightState::Grounded;
    bool ptfxRequested_=false;
    int airTrailFx_=-1;
    bool takeoffDustPending_=false;
    bool sonicFlashPending_=false;
    bool landingDustPending_=false;
    Vector3 pendingTakeoffPosition_{};
    Vector3 pendingSonicPosition_{};
    Vector3 pendingLandingPosition_{};
};
}
