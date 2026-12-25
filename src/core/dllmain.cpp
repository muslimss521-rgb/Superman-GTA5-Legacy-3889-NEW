#include <Windows.h>
#include "main.h"
#include "core/runtime.h"

namespace {
superman::Runtime g_runtime;
void ScriptMain() {
    g_runtime.initialize();
    for (;;) {
        g_runtime.update();
        WAIT(0);
    }
}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        scriptRegister(module, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        g_runtime.shutdown();
        scriptUnregister(module);
    }
    return TRUE;
}
