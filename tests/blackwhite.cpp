#ifdef NDEBUG
#undef NDEBUG
#endif
#define BW_HOST
#include "../src/blackwhite/blackwhite.cpp"
#include <cassert>
#include <initializer_list>
using namespace bw;
static U64 hashId,params[48],result[4];
static int argcN,counts[5],rays,freezeCalls,lines,clips,empCalls,damageCalls;
static int target=44;
static float height=35;
static char observed[64][80];static int distinct;
static void checkClip(Str expected){
    assert(eq(motion::active,expected));
}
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
    case GET_ENTITY_HEIGHT_ABOVE_GROUND:case GET_GAMEPLAY_CAM_FOV:{float value=hashId==GET_GAMEPLAY_CAM_FOV?35:height;memcpy(result,&value,4);break;}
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
        if(!strncmp((Str)params[1],"gtaxdev@",8)){
            assert(eq((Str)params[1],"gtaxdev@flight"));
            ++clips;int i=0;
            while(i<distinct&&!eq(observed[i],(Str)params[2]))++i;
            if(i==distinct){assert(i<64);copy(observed[distinct++],(Str)params[2],80);}
        }
        assert(!strstr((Str)params[1],"skydive"));break;
    }
    return result;
}
}
static bool start;
static void frame(unsigned ms=16){now+=ms;dt=ms*.001f;tick(start);}
int main(){
    now=100;settings();heldKeys[121]=1;frame();heldKeys[121]=0;frame();
    assert(enabled&&Reticle.Enabled&&eq(Reticle.Style,"arrow")&&eq(parse(Animations.Landing).name,"land"));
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
    heldKeys[97]=heldKeys['R']=0;
    auto wait=[](int ms){while(ms>=16){frame();ms-=16;}if(ms)frame(ms);};
    heldKeys[32]=1;frame();checkClip("charge");
    heldKeys[32]=0;frame();checkClip("launch");wait(900);
    auto rise=[&](){
        heldKeys[32]=1;frame();wait(260);checkClip("takeoff");
        heldKeys[32]=0;wait(1500);checkClip("hover");assert(air&&clips>0);
    };
    rise();
    for(auto k:"ASD"){
        if(!k)break;
        heldKeys[int(k)]=1;frame();checkClip(k=='A'?"hover_left":k=='D'?"hover_right":"hover_back");heldKeys[int(k)]=0;
    }
    heldKeys[32]=1;frame();checkClip("hover_up");heldKeys[32]=0;
    heldKeys[162]=1;frame();checkClip("hover_down");heldKeys[162]=0;
    heldKeys['W']=1;frame();checkClip("hover_forward");wait(300);checkClip("hover_to_flight");
    wait(850);checkClip("flight");assert(pose==2);
    auto steer=[](){
        for(int k: {65,68,32,162}){heldKeys[k]=1;frame();heldKeys[k]=0;}
        frame();
    };
    steer();
    heldKeys[160]=1;frame();checkClip("boost_in");wait(610);checkClip("boost");assert(!sonic&&pose==3);
    steer();heldKeys[160]=0;frame();checkClip("boost_out");wait(700);
    auto fast=[&](){heldKeys[160]=1;frame();wait(1210);checkClip("superboost_in");wait(630);checkClip("superboost");assert(sonic&&pose==4);};
    fast();steer();heldKeys[160]=0;frame();checkClip("superboost_out");wait(680);
    heldKeys['W']=0;frame();checkClip("flight_brake");wait(990);checkClip("hover");
    heldKeys[160]=1;frame();wait(680);heldKeys[160]=0;frame();checkClip("boost_brake");wait(990);
    fast();heldKeys[160]=0;frame();checkClip("superboost_brake");wait(990);
    height=1;heldKeys[162]=1;frame();checkClip("land");assert(!air);
    heldKeys[162]=0;height=35;wait(1110);
    rise();fast();height=1;heldKeys[162]=1;frame();checkClip("superboost_to_land");assert(!air);
    heldKeys[162]=heldKeys[160]=0;height=35;wait(1380);checkClip("impact");wait(610);checkClip("recover");
    assert(distinct==37);
    puts("PASS: all 37 gtaxdev@flight clips dispatched by gameplay state");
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
