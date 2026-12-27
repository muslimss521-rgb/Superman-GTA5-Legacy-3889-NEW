#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <cmath>
#include "full/pose.cpp"
static Word hash, args[5], result;
static int count, writes;
static bool playing;
static float duration;
void nativeInit(Word h) { hash=h; count=0; }
void nativePush64(Word x) { assert(count<5); args[count++]=x; }
Word* nativeCall() {
    result=0;
    if(hash==0xD80958FC74E988A6ULL) { result=77; return &result; }
    assert(args[0]==77);
    assert(!strcmp((char*)args[1],"gtaxdev@superboost_anim"));
    assert(!strcmp((char*)args[2],"superboost_anim"));
    switch(hash) {
        case 0x1F0B79228E461EC9ULL: result=playing; break;
        case 0x50BD2730B191E360ULL: result=bits(duration); break;
        case 0x4487C259F0F70977ULL: assert(asFloat(args[3])==.5f); ++writes; break;
        case 0x28D1A16553C51776ULL: assert(!args[3]); ++writes; break;
        default: assert(false);
    }
    return &result;
}
void scriptWait(unsigned) {}
void scriptRegister(void*, void(*)()) {}
void scriptUnregister(void*) {}
int main() {
    updatePose(); assert(!writes);
    playing=true; updatePose(); assert(!writes);
    duration=2; updatePose(); assert(writes==2);
    playing=false; updatePose(); assert(writes==2);
    assert(superman::posePhase(1,.4f)==.999f);
    assert(!superman::posePhase(1,NAN));
}
