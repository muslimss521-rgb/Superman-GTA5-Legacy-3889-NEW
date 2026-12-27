#include <windows.h>
#include "main.h"
#include "core/runtime.h"

namespace {
HMODULE g_module = nullptr;
superman::Runtime g_runtime;

void ScriptMain() {
    // Только фибра ScriptHookV имеет корректный контекст для вызова нативов.
    // При повторном запуске скрипта освобождаем ресурсы прежней сессии.
    g_runtime.shutdown();
    try {
        g_runtime.initialize(g_module);
        for (;;) {
            g_runtime.update();
            WAIT(0);
        }
    } catch (...) {
        g_runtime.shutdown();
        OutputDebugStringW(L"Superman.asi: остановка после исключения C++.\n");
    }
}
} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    // Под блокировкой загрузчика нельзя выполнять RAGE-нативы, ввод-вывод и WAIT.
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        keyboardHandlerRegister(superman::FlightController::keyboard);
        scriptRegister(module, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        keyboardHandlerUnregister(superman::FlightController::keyboard);
        scriptUnregister(module);
    }
    return TRUE;
}
