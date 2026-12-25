#include "script.h"
#include "config.h"

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID /*reserved*/)
{
    switch (reason)
    {
    case DLL_PROCESS_ATTACH:
        SetModuleHandleForConfig(hInstance);
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
