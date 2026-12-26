#pragma once
#include "types.h"
#include "flight/flight_controller.h"

namespace superman {
class FlightEffectsController {
public:
    void initialize(bool enabled) noexcept { enabled_=enabled; }
    void update(Ped player, FlightState state, float speed);
    void onSonicBoom(Ped player);
    void onTakeoff(Ped player);
    void onLanding(Ped player);
    void shutdown() noexcept;
private:
    bool enabled_=true;
    FlightState previousState_=FlightState::Grounded;
    bool ptfxRequested_=false;
    int airTrailFx_=-1;
};
}
