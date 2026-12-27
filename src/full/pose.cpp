// Alternate project entry point. The full powers ASI owns input, physical
// motion and task transitions. Only pin our own active Superboost clip.
#include "animation/flight_clips.h"
#include <main.h>
#include <string.h>

namespace {
using Word = unsigned long long;
Word bits(float value) {
    unsigned result;
    memcpy(&result, &value, sizeof result);
    return result;
}
float asFloat(Word value) {
    float result;
    memcpy(&result, &value, sizeof result);
    return result;
}
template<class... Args> Word call(Word hash, Args... args) {
    nativeInit(hash);
    (nativePush64(Word(args)), ...);
    auto result = nativeCall();
    return result ? *result : 0;
}
void updatePose() {
    const auto& clip = superman::kClips[2];
    const unsigned ped = unsigned(call(0xD80958FC74E988A6ULL));
    if (!ped || !unsigned(call(0x1F0B79228E461EC9ULL, ped, clip.dict, clip.name, 3))) return;
    const float duration = asFloat(call(0x50BD2730B191E360ULL, ped, clip.dict, clip.name));
    if (!(duration > .0001f)) return;
    call(0x4487C259F0F70977ULL, ped, clip.dict, clip.name, bits(superman::posePhase(1.f, duration)));
    call(0x28D1A16553C51776ULL, ped, clip.dict, clip.name, bits(0.f));
}
void script() {
    for (;;) {
        updatePose();
        scriptWait(0);
    }
}
}
extern "C" BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(module, script);
    if (reason == DLL_PROCESS_DETACH) scriptUnregister(module);
    return TRUE;
}
