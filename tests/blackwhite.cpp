#ifdef NDEBUG
#undef NDEBUG
#endif
#define BW_HOST
#include "../src/blackwhite/blackwhite.cpp"
#include <cassert>
using namespace bw;
static U64 hashId,params[48],result[4];
static int argcN,counts[5],rays,freezeCalls,lines,clips,empCalls,damageCalls;
static int target=44;
static unsigned char heldKeys[256];
extern "C" {
unsigned GetModuleFileNameA(void*,char*,unsigned){return 0;}
unsigned GetPrivateProfileStringA(Str,Str,Str d,char* o,unsigned cap,Str){copy(o,d,cap);return unsigned(strlen(o));}
unsigned GetFileAttributesA(Str){return ~0u;}
unsigned GetTickCount(){return now;}
unsigned GetCurrentProcessId(){return 1;}
void* GetForegroundWindow(){return nullptr;}
unsigned GetWindowThreadProcessId(void*,unsigned* out){*out=1;return 0;}
short GetAsyncKeyState(int k){return heldKeys[k]?short(0x8000):0;}
unsigned mciSendStringA(Str,char*,unsigned,void*){return 0;}
void scriptRegister(void*,void(*)()){}
void scriptUnregister(void*){}
void scriptWait(unsigned){}
int worldGetAllPeds(int* p,int){p[0]=44;p[1]=45;return 2;}
int worldGetAllVehicles(int*p,int){p[0]=55;return 1;}
int worldGetAllObjects(int*,int){return 0;}
void nativeInit(U64 h){hashId=h;argcN=0;}
void nativePush64(U64 a){assert(argcN<48);params[argcN++]=a;}
U64* nativeCall(){
    memset(result,0,sizeof(result));
    switch(hashId){
    case CREATE_CAM:result[0]=8;break;
    case PLAYER_PED_ID: result[0]=1;break;
    case DOES_ENTITY_EXIST:case KEYBOARD_MODE:case HAS_ANIM_DICT_LOADED:case HAS_WEAPON_ASSET_LOADED:
    case CAN_PED_RAGDOLL:case HAS_ENTITY_CLEAR_LOS_TO_ENTITY:result[0]=1;break;
    case IS_ENTITY_A_PED:result[0]=params[0]!=55;break;
    case IS_ENTITY_A_VEHICLE:result[0]=params[0]==55;break;
    case GET_ENTITY_MODEL:result[0]=params[0]+300;break;
    case GET_PED_PARACHUTE_STATE:result[0]=~0u;break;
    case GET_ENTITY_HEIGHT_ABOVE_GROUND:case GET_GAMEPLAY_CAM_FOV:{float value=35;memcpy(result,&value,4);break;}
    case GET_ENTITY_COORDS:if(params[0]!=1){float y=4;memcpy(result+1,&y,4);}break;
    case SYNC_PROBE:assert(argcN==9);result[0]=7;++rays;break;
    case _GET_RAYCAST_RESULT:
        *(int*)params[1]=1;((NV*)params[2])->y=4;*(int*)params[4]=target;result[0]=2;break;
    case BEAM_SHOT:assert(argcN==15&&params[10]==0&&params[11]==1);counts[selected]++;break;
    case DRAW_LINE:++lines;break;
    case FREEZE_ENTITY_POSITION:freezeCalls+=params[1]?1:-1;break;
    case SET_VEHICLE_LIGHTS:empCalls+=params[1]?1:-1;break;
    case SET_VEHICLE_DAMAGE:++damageCalls;break;
    case TASK_PLAY_ANIM:
        if(!strncmp((Str)params[1],"gtaxdev@",8))clips++;
        assert(!strstr((Str)params[1],"skydive"));break;
    }
    return result;
}
}
static bool start;
static void frame(unsigned ms=16){now+=ms;dt=ms*.001f;tick(start);}
int main(){
    now=100;settings();heldKeys[121]=1;frame();heldKeys[121]=0;frame();
    assert(enabled&&Reticle.Enabled&&eq(Reticle.Style,"arrow")&&!*parse(Animations.Landing).dict);
    assert(!Overheat.LaserMaxMs&&!Overheat.LaserCooldownMs);
    for(int i=0;i<5;i++){
        heldKeys[97+i]=heldKeys['R']=1;int oldRays=rays;
        for(int j=0;j<800;j++){
            frame();heldKeys[97+i]=0;
            assert(beamOn&&selected==i);
            if(j==720)oldRays=rays;
        }
        assert(rays>oldRays&&lines>0);
        if(i<3)assert(counts[i]>300);
        if(i==3)assert(counts[3]==40);
        if(i==4)assert(counts[4]==0&&freezeCalls>0);
        heldKeys['R']=0;oldRays=rays;frame();assert(!beamOn&&rays==oldRays);
    }
    target=55;heldKeys[97]=heldKeys['R']=1;frame();assert(damageCalls>0);
    heldKeys[97]=heldKeys['R']=0;heldKeys[32]=1;
    for(int i=0;i<50;i++)frame();
    assert(air&&clips>0);
    heldKeys[32]=0;heldKeys['W']=1;frame();assert(pose==2);
    heldKeys[160]=1;frame();assert(sonic&&pose==3);
    heldKeys[160]=0;heldKeys['W']=0;frame();assert(!sonic&&pose==1);
    heldKeys['Y']=1;frame();assert(slow);
    heldKeys[121]=1;frame();
    assert(!enabled&&!air&&!slow&&!beamOn&&freezeCalls==0&&empCalls==0);
    memset(heldKeys,0,sizeof(heldKeys));frame();
    auto press=[](int k){heldKeys[k]=1;frame();heldKeys[k]=0;frame();};
    press(121);assert(enabled);
    press('K');assert(!combat);press('K');assert(combat);
    press('N');assert(xray);press('P');assert(hearing);
    heldKeys['O']=1;frame();assert(camera==8);heldKeys['O']=0;frame();assert(!camera);
    press('V');assert(pending==1);for(int i=0;i<36;i++)frame();assert(!pending);
    press('B');assert(pending==2);for(int i=0;i<30;i++)frame();assert(!pending);
    press('F');assert(pending==3);for(int i=0;i<48;i++)frame();assert(carried==55);
    press('F');for(int i=0;i<33;i++)frame();assert(!carried);
    press(119);assert(empCalls==1);
    heldKeys['G']=1;for(int i=0;i<390;i++)frame();assert(!breath&&!due(breathUntil));
    heldKeys['G']=0;heldKeys['R']=1;frame();assert(beamOn);
    heldKeys['R']=0;for(int i=0;i<225;i++)frame();
    heldKeys['H']=1;frame();assert(breath==2);heldKeys['H']=0;
    heldKeys['T']=1;frame();assert(breath==3);heldKeys['T']=0;frame();
    press('U');assert(attack.type==2);cancelAttack();
    press('Z');assert(attack.type==3);cancelAttack();
    press('L');assert(attack.stage==3);for(int i=0;i<95;i++)frame();assert(attack.stage==4);
    press(121);assert(!enabled&&!attack.type&&!xray&&!hearing&&!camera&&empCalls==0);
    puts("PASS: sight modes, carry/throw, combat, specials, breath-only overheat, piledrive cleanup");
    LaserClock pulseClock{};
    assert(pulseClock.tick(1,320,0xffffff80u));assert(!pulseClock.tick(1,320,30));assert(pulseClock.tick(1,320,192));
    puts("PASS: five 12.8 s holds, release, mode switching, 40 pulses, ice, EMP, vehicle damage, three flight poses, shutdown, timer wrap");
}
