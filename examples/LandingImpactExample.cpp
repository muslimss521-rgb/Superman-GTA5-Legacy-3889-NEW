// Merge this example into the existing ScriptMain. Register only one script.
#include "LandingImpact.hpp"

// The host provides these two hooks. Update flight input before returning the flag.
extern bool UpdateFlightAndGetFlying();
extern bool ScriptShouldStop();

static void OnTick(LandingImpact& landing) {
    const bool isFlying = UpdateFlightAndGetFlying();
    landing.Update(PLAYER::PLAYER_PED_ID(), isFlying);
}

void ScriptMain() {
    LandingImpact landing;
    bool previous = false;
    while (!ScriptShouldStop()) {
        const bool reload = (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
                            (GetAsyncKeyState(VK_F10) & 0x8000);
        if (reload && !previous) landing.Reload();
        previous = reload;
        OnTick(landing);
        scriptWait(0);
    }
    landing.Shutdown(); // on the script thread before unloading, never from DllMain
}
