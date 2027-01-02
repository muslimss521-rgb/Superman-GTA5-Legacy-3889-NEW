// Merge this example into the existing ScriptMain. Do not register a second script.
// The host supplies these two functions. Keep the existing ASI registration.
#include <Windows.h>
#include "main.h"
#include "WaterWake.hpp"

extern bool ScriptShouldStop();          // Set before the host unregisters the script.
extern bool UpdateFlightAndGetFlying();  // Update controller and return its flight flag.

static void OnTick(WaterWake& wake) {
    const bool flying = UpdateFlightAndGetFlying();
    wake.OnTick(PLAYER::PLAYER_PED_ID(), flying);
}

void ScriptMain() {
    WaterWake wake; // .\Superman.ini, read once on the script thread
    bool previous = false;
    while (!ScriptShouldStop()) {
        const bool reload = (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
                            (GetAsyncKeyState(VK_F10) & 0x8000);
        if (reload && !previous) wake.Reload();
        previous = reload;

        OnTick(wake);  // Keep ticking on the ground for cleanup.
        scriptWait(0);
    }
    wake.Shutdown();   // Before unregistering. Never call GTA natives from DllMain.
}
