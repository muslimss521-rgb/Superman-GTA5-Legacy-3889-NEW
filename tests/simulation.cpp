#include <initializer_list>
#define BW_TEST
#include "../src/BlackWhite.cpp"
#include <cassert>
using namespace BW;
V simPos;
int corrections;
bool movingSim,blocked,cameraDrop;
int createdCameras,idleSamples;
int landingSounds,vehicleWaves,sonicSounds;
int roadMade,roadLive,roadCleared;
bool roadHandle[13];
float roadWidth,roadSeconds;
V roadCentre;
bool held[256];
extern "C" {
unsigned GetCurrentProcessId(){return 100;}
void* GetForegroundWindow(){return nullptr;}
unsigned GetWindowThreadProcessId(void*,unsigned* n){*n=100;return 0;}
short GetAsyncKeyState(int k){return held[k]?-32768:0;}
unsigned mciSendStringA(Text cmd,char*,unsigned,void*){if(strstr(cmd,"landing_shockwave.wav"))++landingSounds;if(strstr(cmd,"sonic_boom_v2.wav"))++sonicSounds;return 0;}
}
namespace BW {
Word code,args[40],response[4];
int argc,current=12,bullets,explosions,frozen,lights,damaged,lines,shotsByMode[5],invincible,gravity=1;
int eyeColor=4,softHits;
bool touchingTarget;
int impactTarget,impulses,ragdolls;
V impulse,lever,dent,pedVelocity,targetVelocity;
float dentPower,probeDistance;
char lastText[128],speedText[128],trailStatus[128],trailDetail[128];int meters;V measured;
V commandedVelocity;float runHeading,simLimit=150,fixedCap;bool applySimLimit;
float altitude=15,carBody=1000,carEngine=1000;
int heatSparks,heatFlames,hitMarkers;
int particles,triangles,peakOpacity;
int starts[3],stops[3],footStarts,footStops,soilHits,offsetCalls;
char selectedAsset[90];
float ankleWidth=.16f,ringScale,boneLag;bool isFlightTest;int mistStarts,mistStops;float chaseBlur,chaseFov;
bool packReady=false,packAccept=true,allowWorld=false;
int worldFxLoops,worldFxUpdates,worldFxEnds;
int powerLoops,powerEnds,groundBreaks,shockwaves,cloudStarts,cloudStops,customDust;
float trailOpacity[24],footScale[2],innerScale[2];int screenRects;
bool attached[23],duplicateLeftFoot;
int expiredLoop;
bool rejectPed=false;int pedCalls,entityCalls,whiteTrails;
int packStarts[4],packStops[4],packFeet;
Time waveStart[4];
V wavePosition[4];
float waveScale[4];
int rejectWave=-1;
bool fxWater,fxGrass,assets=true,particleOK=true;
struct WakeMock {
    bool loaded,slot,finished,stopped,bank,denySlot,denyWave;
    int allocated,released,splashes,bankRequests,created,removed,updates;
    V pos[2];float yaw[2],scale[2],volume,speed;
    bool live[2];
} boatFx;
int surfaceStatus=2,supportObject=0;unsigned surfaceMaterial=1001;
int waterEdits,crackStarts;
float lastWaterHeight,lastWaterRadius,waveOffset,highestFace;
V rayStart;float waterLevel=-.5f;
struct SimMark {
    int model,opacity;
    V pos;
    bool fixed,noCollision;
    float q[4];
} props[4];
int groundRequests,propCreates,propDeletes;
bool groundInstalled=true,groundLoaded=true,missingEdge,simulateHand;
V rightHand,leftHand,lastGround,lastWave;
bool staticFloor,shortLoss,shortProbe,verticalProbe,blockMark;
float grade;
bool markId(Word id){return id>=401&&id<405;}
int liveProps(){int n=0;for(auto& p:props)if(p.model)++n;return n;}
char lastParticle[90];
int shakes;bool simulateDamage,collided;
bool hitWorld=true,weaponReady=true;
int pedLoss,objectLoss,bodyHits,engineHits;
int removed,requests,arcs,shotsLeft,shotsRight,owned,carDents,screenLights;
float value(Word w){float f;memcpy(&f,&w,4);return f;}
struct Timing {Text name;int ms;};
constexpr Timing timings[]={
#include "durations.inc"
};
int clipMs(Text name){
    for(auto t:timings)if(is(t.name,name))return t.ms;
    return 0;
}
int heroHp=200,heroCap=200;
int model,player=1,plays,resumes;Time started;
float cameraPitch,cameraYaw,surfaceNormal=1,phaseOffset,lookX,lookY;
bool legPose;V knees[2],ankles[2];float appliedYaw,appliedPitch;
bool dead,interrupted,falling,stall;
int guardMask,forcedStarts;
bool v4Ready=false,missingFist=false;
bool v4Used[sizeof(timings)/sizeof(timings[0])];
bool loadedDict=true,missingClip=false;int probes,wallProbe;
char lastWeapon[80],lastAnim[100];
int enumerate(int type,int* out,int count){
    if(Impact::current&&type==0&&count==1024){
        int ids[]={player,12,13,14,15,16};
        memcpy(out,ids,sizeof ids);return 6;
    }
    if(type==0){out[0]=12;out[1]=13;return 2;}
    if(type==1){out[0]=22;return 1;}
    return 0;
}
void begin(Word h){code=h;argc=0;}
void push(Word v){assert(argc<40);args[argc++]=v;}
void fp(float v,int i=0){memcpy(response+i,&v,4);}
#include "impact_calls.hpp"
Word* finish(){
    memset(response,0,sizeof(response));
    if(Impact::current&&impactCall())return response;
    switch(code){
    #include "wake_audio.inc"
    case HAS_ENTITY_COLLIDED_WITH_ANYTHING:response[0]=collided;break;
    case Fx::drawPoly:
        assert(argc==13&&args[12]<=255);
        for(int i=0;i<9;i+=3){
            float height=value(args[i+2])+altitude-grade*value(args[i]);
            if(height>highestFace)highestFace=height;
        }
        if(int(args[12])>peakOpacity)peakOpacity=int(args[12]);
        ++triangles;break;
    case Fx::materialResult:
        assert(argc==6);
        *reinterpret_cast<int*>(args[1])=!(missingEdge&&rayStart.x>1);
        reinterpret_cast<Slots*>(args[2])->x=rayStart.x;
        reinterpret_cast<Slots*>(args[2])->y=rayStart.y;
        reinterpret_cast<Slots*>(args[2])->z=-altitude+grade*rayStart.x;
        reinterpret_cast<Slots*>(args[3])->x=-grade;
        reinterpret_cast<Slots*>(args[3])->z=surfaceNormal;
        *reinterpret_cast<int*>(args[5])=supportObject;
        *reinterpret_cast<unsigned*>(args[4])=surfaceMaterial;
        response[0]=shortLoss&&shortProbe?1:surfaceStatus;break;
    case Fx::GroundBreaks::addDecal:{
        assert(argc==20&&(args[0]==4310||args[0]==5000||args[0]==5001));
        roadCentre={value(args[1]),value(args[2]),value(args[3])};
        V dir={value(args[4]),value(args[5]),value(args[6])};
        V side={value(args[7]),value(args[8]),value(args[9])};
        assert(dir.z<0&&fabs(dir.length()-1)<.001f&&fabs(side.length()-1)<.001f);
        assert(fabs(dir.dot(side))<.001f&&!args[17]&&!args[18]&&!args[19]);
        roadWidth=value(args[10]);roadSeconds=value(args[16]);
        assert(roadWidth==value(args[11])&&roadWidth>=2&&roadWidth<=5.01f);
        for(int i=1;i<=12;i++)if(!roadHandle[i]){
            response[0]=i;roadHandle[i]=true;++roadLive;++roadMade;break;
        }
        assert(response[0]>0);break;
    }
    case Fx::GroundBreaks::decalAlive:
        assert(argc==1&&args[0]>0&&args[0]<=12);response[0]=roadHandle[args[0]];break;
    case Fx::GroundBreaks::removeDecal:
        assert(args[0]>0&&args[0]<=12&&roadHandle[args[0]]);
        roadHandle[args[0]]=false;--roadLive;++roadCleared;break;
    case SELECT_PARTICLE:save(selectedAsset,Text(args[0]));break;
    case SET_CAM_ROT:appliedPitch=value(args[1]);appliedYaw=value(args[3]);break;
    case SET_CAM_FOV:chaseFov=value(args[1]);break;
    case 0x6F0F77FBA9A8F2E6ULL:chaseBlur=value(args[1]);break;
    case Fx::loopEntity:{
        assert(argc==12&&args[1]==Word(frame.hero)&&value(args[8])>0);
        {
            assert(is(selectedAsset,Fx::pack));
            Text name=Text(args[0]);
            if(is(name,"bw_cloud")){
                if(packAccept){++cloudStarts;response[0]=23;}
                break;
            }
            assert(!is(name,"bw_trail"));
            int index=is(name,"bw_ring")?0:is(name,"bw_lens_fast")?1:3;
            assert(index!=3||is(name,"bw_lens_slow"));
            if(packAccept&&rejectWave!=index){
                ++packStarts[index];response[0]=15+index;
                waveStart[index]=now;
                wavePosition[index]={value(args[2]),value(args[3]),value(args[4])};
                waveScale[index]=value(args[8]);
            }
        }
        break;
    }
    case Fx::loopAt:{
        if(is(selectedAsset,"core")&&(is(Text(args[0]),"water_boat_wash")||is(Text(args[0]),"water_boat_bow"))){
            int i=is(Text(args[0]),"water_boat_bow");
            assert(argc==12&&assets&&!boatFx.live[i]&&!value(args[4])&&!value(args[5]));
            assert(fabs(value(args[3])-waterLevel-waveOffset)<.0001f);
            boatFx.live[i]=true;response[0]=24+i;++boatFx.created;
            selectedAsset[0]=0;break;
        }
        if(is(selectedAsset,"core")&&is(Text(args[0]),"ent_amb_steam")){
            assert(argc==12&&assets&&value(args[7])>0);
            response[0]=100+mistStarts++;break;
        }
        if(is(selectedAsset,Fx::pack)){
            Text name=Text(args[0]);
            if(allowWorld){
                assert(!packAccept&&argc==12&&value(args[7])>0);
                assert(is(name,"bw_trail")||is(name,"bw_ring")||is(name,"bw_lens_fast")||is(name,"bw_lens_slow"));
                response[0]=200+worldFxLoops++;break;
            }
            if(is(name,"bw_wind")||is(name,"bw_frost")||is(name,"bw_heat")){
                response[0]=30+powerLoops++%60;break;
            }
            int index=is(name,"bw_ring")?0:is(name,"bw_lens_fast")?1:is(name,"bw_lens_slow")?3:2;
            assert(argc==12&&value(args[7])>0&&(index!=2||is(name,"bw_wake")));
            if(packAccept&&index!=rejectWave){++packStarts[index];response[0]=15+index;}
            break;
        }
        int mode=vision.index;assert((mode==0||mode==2)&&argc==12);
        assert(is(selectedAsset,"core")&&is(Text(args[0]),mode?"proj_flare_fuse":"proj_flare_trail"));
        ++starts[mode];response[0]=10+mode;break;
    }
    case DRAW_RECT:++screenRects;break;
    case Fx::loopAlpha:
        if(args[0]<=23)trailOpacity[args[0]]=value(args[1]);
        break;
    case Fx::loopOffsets:
        assert(argc==7);++offsetCalls;
        if(args[0]==24||args[0]==25){
            int i=int(args[0]-24);
            assert(boatFx.live[i]&&!value(args[4])&&!value(args[5]));
            boatFx.pos[i]={value(args[1]),value(args[2]),value(args[3])};
            boatFx.yaw[i]=value(args[6]);++boatFx.updates;break;
        }
        if(args[0]>=200&&allowWorld){
            V offset={value(args[1]),value(args[2]),value(args[3])};
            if(args[0]<204)assert(fabs(offset.y-frame.pos.y+.8f)<.005f);
            else assert((offset-Fx::fx.sonic.origin).length()<.005f);
            ++worldFxUpdates;break;
        }
        assert(args[0]!=13&&args[0]!=14&&args[0]!=21&&args[0]!=22);
        if(args[0]>=15&&args[0]<=18)
            wavePosition[args[0]-15]={value(args[1]),value(args[2]),value(args[3])};
        break;
    case GET_PED_BONE_INDEX:response[0]=args[1];break;
    case Fx::loopColour:
        assert(argc==5&&value(args[1])==1&&value(args[2])==1&&value(args[3])==1);
        ++whiteTrails;break;
    case Fx::loopPedBone:
    case Fx::loopBone:{
        assert(argc==13);
        if(code==Fx::loopPedBone){++pedCalls;if(rejectPed)break;}
        else ++entityCalls;
        if(is(selectedAsset,Fx::pack)){
            assert(is(Text(args[0]),"bw_trail"));
            if(!packAccept)break;
        }else assert(false);
        assert(args[8]==14201||args[8]==52301||args[8]==18905||args[8]==57005);
        int id=args[8]==14201?13:args[8]==52301?14:args[8]==18905?19:20;
        assert(value(args[2])==0&&value(args[3])==0&&value(args[9])>0);
        assert(value(args[4])==(id<=14?-.055f:0.f));
        if(id<=14&&attached[id]){
            if(id==13&&duplicateLeftFoot){response[0]=id;break;}
            id+=8;
        }
        assert(!attached[id]);
        attached[id]=true;++packFeet;++footStarts;response[0]=id;break;
    }
    case Fx::loopScale:
        if(args[0]==24||args[0]==25)boatFx.scale[args[0]-24]=value(args[1]);
        if(args[0]==13||args[0]==14)footScale[args[0]-13]=value(args[1]);
        if(args[0]==21||args[0]==22)innerScale[args[0]-21]=value(args[1]);
        if(args[0]>=15&&args[0]<=18)waveScale[args[0]-15]=value(args[1]);
        if(args[0]==15)ringScale=value(args[1]);
        assert(argc==2&&value(args[1])>0);break;
    case Fx::loopStop:
        if(args[0]==24||args[0]==25){
            assert(argc==2&&!args[1]&&boatFx.live[args[0]-24]);
            boatFx.live[args[0]-24]=false;++boatFx.removed;break;
        }
        if(args[0]>=200&&allowWorld){++worldFxEnds;break;}
        if(args[0]==23){++cloudStops;break;}
        if(args[0]>=30&&args[0]<90){++powerEnds;break;}
        if(args[0]>=100){++mistStops;break;}
        if(args[0]>=15&&args[0]<=18){++packStops[args[0]-15];break;}
        if(args[0]==13||args[0]==14||(args[0]>=19&&args[0]<=22)){
            assert(attached[args[0]]);attached[args[0]]=false;++footStops;break;
        }
        assert(args[0]>=10&&args[0]<=12);++stops[args[0]-10];break;
    case Fx::loopAlive:
        if(args[0]==24||args[0]==25){response[0]=boatFx.live[args[0]-24];break;}
        if(expiredLoop&&int(args[0])==expiredLoop){
            if(expiredLoop==23)++cloudStops;
            else if(expiredLoop>=15&&expiredLoop<=18)++packStops[expiredLoop-15];
            else{assert(attached[expiredLoop]);attached[expiredLoop]=false;++footStops;}
            expiredLoop=0;
        }else response[0]=1;
        break;
    case Fx::modifyWater:
        assert(argc==4&&fxWater&&value(args[3])>0&&value(args[3])<=(Wake::current()?6.5f:3.3f));
        ++waterEdits;lastWaterHeight=value(args[2]);lastWaterRadius=value(args[3]);break;
    case Fx::waveHeight:
        if(boatFx.denyWave)break;
        [[fallthrough]];
    case Fx::waterHeight:
        if(fxWater){*reinterpret_cast<float*>(args[3])=waterLevel+(code==Fx::waveHeight?waveOffset:0);response[0]=1;}
        break;
    case DRAW_MARKER:
        if(vision.active&&vision.index==0&&args[0]==28&&
           (V{value(args[1]),value(args[2]),value(args[3])}-vision.impact.point).length()<.24f)++hitMarkers;
        break;
    case START_PARTICLE_FX_NON_LOOPED_AT_COORD:
        if(is(Text(args[0]),"bw_crack")){
            assert(is(selectedAsset,Fx::pack)&&packReady&&value(args[7])>0);
            ++crackStarts;
        }
        if(is(Text(args[0]),"bw_dust")){assert(is(selectedAsset,Fx::pack));++customDust;}
        if(is(selectedAsset,Fx::pack)&&is(Text(args[0]),"bw_debris")){
            ++groundBreaks;lastGround={value(args[1]),value(args[2]),value(args[3])};
        }
        if(is(selectedAsset,Fx::pack)&&is(Text(args[0]),"bw_pressure")){
            ++shockwaves;lastWave={value(args[1]),value(args[2]),value(args[3])};
        }
        if(vision.active&&vision.index==0){
            if(is(Text(args[0]),"sp_foundry_sparks"))++heatSparks;
            if(is(Text(args[0]),"ent_sht_flame"))++heatFlames;
        }
        if(is(Text(args[0]),"scr_burial_dirt")){assert(is(selectedAsset,"scr_reburials"));++soilHits;}
        response[0]=particleOK;++particles;save(lastParticle,Text(args[0]));
        if(vision.active&&is(Text(args[0]),"bul_carmetal"))assert(vision.index==1);
        break;
    case START_SCRIPT_FIRE:assert(!vision.active||vision.index!=0);break;
    case START_ENTITY_FIRE:assert(!vision.active||vision.index!=0);if(simulateDamage)assert(args[0]!=22);break;
    case GET_ENTITY_MODEL:
        if(args[0]==Word(player))response[0]=model;
        if(markId(args[0]))response[0]=props[args[0]-401].model;
        break;
    case IS_MODEL_IN_CDIMAGE:response[0]=groundInstalled&&args[0]>=701&&args[0]<705;break;
    case REQUEST_MODEL:
        assert(groundInstalled&&args[0]>=701&&args[0]<705);++groundRequests;break;
    case SET_MODEL_AS_NO_LONGER_NEEDED:
        assert(groundRequests>0&&args[0]>=701&&args[0]<705);--groundRequests;break;
    case HAS_MODEL_LOADED:
        assert(groundRequests&&groundInstalled);response[0]=groundLoaded;break;
    case CREATE_OBJECT_NO_OFFSET:{
        assert(argc==7&&groundLoaded&&groundRequests&&args[0]>=701&&args[0]<705);
        assert(!args[4]&&!args[5]&&!args[6]);
        for(int i=0;i<4;i++)if(!props[i].model){
            auto& m=props[i];m.model=int(args[0]);m.opacity=255;
            m.pos={value(args[1]),value(args[2]),value(args[3])};
            response[0]=401+i;++propCreates;break;
        }
        assert(response[0]);break;
    }
    case SET_ENTITY_COLLISION:
        if(markId(args[0])){assert(!args[1]&&!args[2]);props[args[0]-401].noCollision=true;}
        break;
    case SET_ENTITY_ALPHA:
        if(markId(args[0])){
            auto& m=props[args[0]-401];
            assert(!args[2]&&int(args[1])<=m.opacity);m.opacity=int(args[1]);
        }
        break;
    case DELETE_OBJECT:{
        int& id=*reinterpret_cast<int*>(args[0]);
        assert(markId(id)&&props[id-401].model);
        props[id-401]={};id=0;++propDeletes;break;
    }
    case IS_ENTITY_DEAD:response[0]=args[0]==Word(player)&&dead;break;
    case GET_GAMEPLAY_CAM_COORD:
        if(movingSim){fp(simPos.x);fp(simPos.y-(cameraDrop?0:4),1);fp(simPos.z+.4f,2);}
        break;
    case GET_GAMEPLAY_CAM_ROT:fp(cameraPitch);fp(cameraYaw,2);break;
    case GET_CONTROL_NORMAL:case GET_DISABLED_CONTROL_NORMAL:
        if(args[1]==1)fp(lookX);
        if(args[1]==2)fp(lookY);
        break;
    case SET_PED_RESET_FLAG:
        assert(args[0]==Word(player)&&args[2]==1);
        guardMask|=args[1]==217?1:args[1]==135?2:args[1]==186?4:args[1]==150?32:0;
        break;
    case DISABLE_CONTROL_ACTION:
        if(args[0]==0&&args[2]==1)guardMask|=args[1]==144?8:args[1]==145?16:0;
        break;
    case IS_PED_IN_PARACHUTE_FREE_FALL:response[0]=falling;break;
    case IS_ENTITY_PLAYING_ANIM:response[0]=!interrupted;break;
    case GET_ENTITY_ANIM_CURRENT_TIME:{
        float phase=stall?.3f:float(now-started)/animations.main.length+phaseOffset;
        fp(animations.main.loop?phase-int(phase):clamp(phase,0,1));break;
    }
    case SET_ENTITY_ANIM_CURRENT_TIME:
        phaseOffset=value(args[3]);
        if(phaseOffset==0){
            assert(is(Text(args[2]),"hover")&&(flight.current==State::HoverIdle||flight.current==State::TakeOff));
            ++idleSamples;
        }else ++resumes;
        break;
    case SET_ENTITY_QUATERNION:{
        float q=0;
        for(int k=1;k<=4;k++)q+=value(args[k])*value(args[k]);
        assert(fabs(q-1)<.0001f);
        if(markId(args[0]))for(int j=0;j<4;j++)props[args[0]-401].q[j]=value(args[j+1]);
        break;
    }
    case GET_HASH_KEY:
        for(int i=0;i<Fx::GroundBreaks::Count;i++)if(is(Text(args[0]),Fx::GroundBreaks::names[i])){
            response[0]=701+i;return response;
        }
        if(is(Text(args[0]),"concrete")){response[0]=1002;break;}
        if(is(Text(args[0]),"soil")){response[0]=1003;break;}
        if(is(Text(args[0]),"sand_loose")){response[0]=1004;break;}
        if(is(Text(args[0]),"metal_solid_large")){response[0]=1005;break;}
        if(is(Text(args[0]),fxGrass?"grass":"tarmac")){response[0]=1001;break;}
        save(lastWeapon,Text(args[0]));response[0]=124+vision.index;break;
    case DELETE_ENTITY:assert(*reinterpret_cast<int*>(args[0])==12);++removed;break;
    case GET_WEAPON_DAMAGE:assert(false);break;
    case REQUEST_WEAPON_ASSET:assert(args[1]==31&&args[2]==0);requests++;break;
    case HAS_WEAPON_ASSET_LOADED:response[0]=weaponReady;break;
    case DRAW_LIGHT_WITH_RANGE:++screenLights;break;
    case TEXT_ADD:
        if(strstr(Text(args[0]),"Trails "))save(trailStatus,Text(args[0]));
        if(strstr(Text(args[0]),"Outer "))save(trailDetail,Text(args[0]));
        if(is(Text(args[0]),"KM/H")){save(speedText,lastText);++meters;}
        save(lastText,Text(args[0]));break;
    case GET_ENTITY_VELOCITY:
        if(args[0]==Word(player)){fp(measured.x);fp(measured.y,1);fp(measured.z,2);}
        if(args[0]==Word(impactTarget)){fp(targetVelocity.x);fp(targetVelocity.y,1);fp(targetVelocity.z,2);}
        break;
    case GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS:
        if(args[0]==Word(frame.hero)){
            fp(value(args[1])-frame.pos.x);fp(value(args[2])-frame.pos.y,1);fp(value(args[3])-frame.pos.z,2);
            break;
        }
        if(impactTarget){assert(value(args[1])==7&&value(args[2])==8);fp(-.92f);fp(1.3f,1);fp(.24f,2);}
        break;
    case Fx::RedEyes::getColor:response[0]=eyeColor;break;
    case Fx::RedEyes::setColor:eyeColor=int(args[1]);break;
    case BodyImpacts::touching:response[0]=touchingTarget;break;
    case BodyImpacts::applyForce:
        if(args[11]){
            ++softHits;impulse={value(args[2]),value(args[3]),value(args[4])};break;
        }
        assert(argc==14&&args[0]==22&&args[1]==1&&!args[9]&&args[10]&&!args[11]);
        impulse={value(args[2]),value(args[3]),value(args[4])};
        lever={value(args[5]),value(args[6]),value(args[7])};++impulses;break;
    case SET_PED_TO_RAGDOLL:++ragdolls;break;
    case SET_VEHICLE_DAMAGE:
        dent={value(args[1]),value(args[2]),value(args[3])};dentPower=value(args[4]);++carDents;break;
    case GET_PED_BONE_COORDS:
        if(legPose&&(args[1]==63931||args[1]==36864||args[1]==14201||args[1]==52301)){
            int side=(args[1]==36864||args[1]==52301)?1:0;
            V p=(args[1]==63931||args[1]==36864)?knees[side]:ankles[side];
            fp(p.x);fp(p.y-boneLag,1);fp(p.z,2);break;
        }
        if(simulateHand&&(args[1]==57005||args[1]==18905)){
            V p=args[1]==57005?rightHand:leftHand;
            fp(p.x);fp(p.y,1);fp(p.z,2);break;
        }
        if(args[0]==Word(frame.hero)&&isFlightTest){
            fp(frame.pos.x+(args[1]==14201?-ankleWidth:ankleWidth));fp(frame.pos.y-.8f-boneLag,1);fp(frame.pos.z,2);break;
        }
        if(args[1]==14201||args[1]==52301)fp(args[1]==14201?-.16f:.16f);
        if(args[0]!=1)fp(5,1);
        break;
    case GET_PLAYER_INVINCIBLE:response[0]=invincible;break;
    case SET_PLAYER_INVINCIBLE:invincible=int(args[1]);break;
    case SET_ENTITY_HEADING:if(args[0]==Word(player))runHeading=value(args[1]);break;
    case SET_ENTITY_MAX_SPEED:
        assert(argc==2);simLimit=value(args[1]);break;
    case SET_ENTITY_VELOCITY:
        if(args[0]==22)++vehicleWaves;
        if(args[0]==12)pedVelocity={value(args[1]),value(args[2]),value(args[3])};
        if(args[0]==Word(player)){
            commandedVelocity={value(args[1]),value(args[2]),value(args[3])};
            if(applySimLimit){
                float speed=commandedVelocity.length();
                float cap=fixedCap>0?fixedCap:simLimit;
                measured=speed>cap?commandedVelocity.normal()*cap:commandedVelocity;
            }
        }
        break;
    case SET_ENTITY_HAS_GRAVITY:gravity=int(args[1]);break;
    case GET_ENTITY_HEIGHT_ABOVE_GROUND:fp(altitude);break;
    case GET_ENTITY_COORDS:
        if(movingSim&&args[0]==Word(player)){fp(simPos.x);fp(simPos.y,1);fp(simPos.z,2);}
        else if(args[0]!=1)fp(2,1);
        break;
    case SET_ENTITY_COORDS_NO_OFFSET:
        if(markId(args[0])){
            assert(argc==7&&!args[4]&&!args[5]&&!args[6]);
            props[args[0]-401].pos={value(args[1]),value(args[2]),value(args[3])};break;
        }
        assert(movingSim&&argc==7&&args[0]==Word(player)&&args[4]&&args[5]&&!args[6]);
        assert(!blocked&&(!flight.air||animations.main.playing));
        simPos={value(args[1]),value(args[2]),value(args[3])};
        ++corrections;break;
    case GET_ASPECT_RATIO:fp(1.7f);break;
    case GET_GAMEPLAY_CAM_FOV:fp(55);break;
    case HeroHealth::getMax:response[0]=heroCap;break;
    case HeroHealth::setMax:heroCap=int(args[1]);break;
    case GET_ENTITY_HEALTH:response[0]=args[0]==Word(player)?heroHp:1000;break;
    case 0x1218E6886D3D8327ULL:response[0]=staticFloor&&args[0]==33;break;
    case IS_ENTITY_AN_OBJECT:response[0]=args[0]==33;break;
    case SET_ENTITY_HEALTH:if(args[0]==Word(player))heroHp=int(args[1]);if(args[0]==33)objectLoss+=1000-int(args[1]);break;
    case SET_VEHICLE_BODY_HEALTH:assert(args[0]==22&&value(args[1])<1000);if(simulateDamage)carBody=value(args[1]);++bodyHits;break;
    case SET_VEHICLE_ENGINE_HEALTH:assert(args[0]==22&&value(args[1])<1000);if(simulateDamage)carEngine=value(args[1]);++engineHits;break;
    case SHAKE_GAMEPLAY_CAM:++shakes;break;
    case EXPLODE_VEHICLE:assert(args[0]==22);++explosions;break;
    case GET_VEHICLE_BODY_HEALTH:fp(carBody);break;
    case GET_VEHICLE_ENGINE_HEALTH:fp(carEngine);break;
    case CREATE_CAM:++createdCameras;response[0]=27;break;
    case PLAYER_PED_ID:response[0]=player;break;
    case KEYBOARD:
    case DOES_ENTITY_EXIST:case HAS_ENTITY_CLEAR_LOS_TO_ENTITY:case CAN_PED_RAGDOLL:response[0]=1;break;
    case HAS_NAMED_PTFX_ASSET_LOADED:response[0]=is(Text(args[0]),Fx::pack)?packReady:assets;break;
    case GET_ANIM_DURATION:
        if(missingFist&&is(Text(args[0]),v4Dict)&&is(Text(args[1]),"Landing_Fist")){fp(0.f);break;}
        fp((is(Text(args[0]),originalDict)||is(Text(args[0]),v4Dict))?(missingClip?0.f:clipMs(Text(args[1]))*.001f):1.f);break;
    case DOES_ANIM_DICT_EXIST:response[0]=v4Ready;break;
    case HAS_ANIM_DICT_LOADED:response[0]=loadedDict&&(!is(Text(args[0]),v4Dict)||v4Ready);break;
    case IS_ENTITY_A_PED:response[0]=args[0]!=22&&args[0]!=33;break;
    case IS_ENTITY_A_VEHICLE:response[0]=args[0]==22;break;
    case PROBE:
        if(movingSim&&args[6]==(511 & ~128)){response[0]=202;break;}
        if(args[6]==BodyImpacts::mask){
            response[0]=201;probeDistance=value(args[4])-value(args[1]);break;
        }
        if(args[6]==19){
            rayStart={value(args[0]),value(args[1]),value(args[2])};
            verticalProbe=rayStart.x==value(args[3])&&rayStart.y==value(args[4]);
            shortProbe=rayStart.z-value(args[5])<.50f;
            response[0]=199;break;
        }
        ++probes;assert(argc==9);response[0]=99;break;
    case _GET_RAYCAST_RESULT:
        if(args[0]==202){*reinterpret_cast<int*>(args[1])=0;response[0]=2;break;}
        if(args[0]==201){
            *reinterpret_cast<int*>(args[1])=movingSim?blocked:1;
            auto p=reinterpret_cast<Slots*>(args[2]);p->x=7;p->y=8;
            reinterpret_cast<Slots*>(args[3])->y=-1;
            *reinterpret_cast<int*>(args[4])=impactTarget;response[0]=2;break;
        }
        if(args[0]==199){
            auto p=reinterpret_cast<Slots*>(args[2]);
            auto n=reinterpret_cast<Slots*>(args[3]);
            *reinterpret_cast<int*>(args[1])=!(verticalProbe&&missingEdge&&rayStart.x>1);
            if(verticalProbe){
                p->x=rayStart.x;p->y=rayStart.y;n->x=-grade;
                *reinterpret_cast<int*>(args[4])=supportObject;
            }else if(blockMark)p->y=rayStart.y*.7f;
            p->z=-altitude+grade*p->x;n->z=surfaceNormal;
            response[0]=2;break;
        }
        *reinterpret_cast<int*>(args[1])=hitWorld;reinterpret_cast<Slots*>(args[2])->y=2;
        *reinterpret_cast<int*>(args[4])=probes==wallProbe?0:current;response[0]=2;break;
    case 0x867654CBC7606F2CULL:assert(false);break;
    case 0xE3A7742E0B7A2F8BULL:
        assert(argc==15&&args[7]==1&&args[9]==1&&args[10]==!settings.hidden&&args[11]==settings.hidden);
        assert(value(args[12])==1000&&args[13]==1&&!args[14]);
        assert(int(args[6])==(vision.index==0?120:-1));
        assert(value(args[3])==0&&value(args[4])==2&&value(args[5])==0);
        assert(fabs(fabs(value(args[0]))-.065f)<.00001f);
        if(value(args[0])<0)++shotsLeft;else ++shotsRight;
        ++bullets;++shotsByMode[vision.index];break;
    case ADD_OWNED_EXPLOSION:assert(args[0]==1&&args[4]==5);++owned;++explosions;break;
    case ADD_EXPLOSION:++explosions;break;
    case FREEZE_ENTITY_POSITION:
        if(markId(args[0])){props[args[0]-401].fixed=args[1]!=0;break;}
        frozen+=args[1]?1:-1;break;
    case SET_VEHICLE_LIGHTS:lights=args[1];break;
    case APPLY_DAMAGE_TO_PED:if(args[0]==12)pedLoss+=int(args[1]);++damaged;break;
    case DRAW_LINE:++lines;
        if(args[6]==40&&args[7]==210&&args[8]==255&&args[9]==220)arcs++;
        break;
    case TASK_PLAY_ANIM:
        if(is(Text(args[1]),v4Dict)){
            Text name=Text(args[2]);
            assert(v4Ready&&clipMs(name)>0&&!strstr(name,"Jump")&&!is(name,"Levitate_Entrance"));
            for(unsigned i=0;i<sizeof(v4Used);++i)if(is(timings[i].name,name))v4Used[i]=true;
            bool ground=is(name,"Landing_Fist")||is(name,"Kneeling_Tired")||is(name,"custom_anim");
            if(is(name,"Landing_Fist"))assert(args[6]==2&&!missingFist&&flight.air);
            assert(bool(args[6]&8)==!ground);
            if(strstr(name,"_Turn_Back")||strstr(name,"_Turn_Forward"))assert(!(args[6]&1));
            ++plays;started=now;phaseOffset=0;save(lastAnim,name);break;
        }
        if(args[6]&131072)++forcedStarts;
        if(is(Text(args[1]),"gtaxdev@flight")&&!(args[6]&48)){
            Text name=Text(args[2]);
            bool ground=is(name,"charge")||is(name,"launch")||is(name,"land")||
                        is(name,"superboost_to_land")||is(name,"recover");
            if(!is(name,"recover"))assert(bool(args[6]&8)==!ground);
        }else assert(!(args[6]&8));
        assert(argc==11&&value(args[3])<=12&&value(args[3])>0&&value(args[4])<0);
        if(is(Text(args[1]),"gtaxdev@flight")){plays++;started=now;phaseOffset=0;}
        if(missingClip)save(lastAnim,Text(args[2]));else assert(!strstr(Text(args[1]),"skydive"));
        if(is(Text(args[1]),"gtaxdev@flight"))save(lastAnim,Text(args[2]));
        break;
    case SCREEN_POS:*reinterpret_cast<float*>(args[3])=*reinterpret_cast<float*>(args[4])=.5f;response[0]=1;break;
    }
    return response;
}
}
void step(int ms=16){
    if(movingSim)simPos=simPos+measured*(ms*.001f);
    guardMask=0;now+=ms;dt=clamp(ms*.001f,.001f,.1f);tick(false);
    assert(guardMask==(enabled&&flight.air?63:0));
}
void press(int key){held[key]=1;step();held[key]=0;step();}
int main(){
    assert(configure("BlackWhite-Reference.ini")&&!settings.hidden);
    assert(cfg.Effects.RoadDecalMs==20000&&cfg.Effects.CloudAlpha==.48f);
    assert(cfg.Camera.SpeedFovGain==25&&cfg.Camera.MaxFlightFov==80);
    assert(cfg.Speedometer.Enabled&&cfg.Effects.Hover&&cfg.Effects.CrackMs==4500);
    assert(!configure("README.md")&&!settings.hidden);
    save(path,"BlackWhite.ini");assert(configure(path));assert(count==734&&cfg.Effects.SonicBoomFXAlpha==1.f);
    assert(settings.hidden&&settings.unlimited&&settings.interval==100);
    assert(is(cfg.Reticle.Style,"shield")&&cfg.Overheat.LaserMaxMs==5000&&cfg.Overheat.LaserCooldownMs==4000);
    press(121);assert(enabled&&invincible);
    assert(heroCap==6000&&heroHp==6000);
    heroHp-=20;step(100);assert(heroHp==5990);
    step(100);assert(heroHp==6000);
    press(121);assert(heroCap==200&&heroHp==200);
    press(121);puts("PASS hero health, regeneration and original health restoration");
    held[117]=true;step();step();assert(!shield&&!invincible);
    held[117]=false;step();press(117);assert(shield&&invincible);
    press(121);assert(!invincible);
    invincible=1;press(121);press(117);assert(!invincible);
    press(121);assert(invincible);invincible=0;press(121);
    puts("PASS F6 edge toggle and restoration of external invincibility");
    cfg.Overheat.Enabled=false;
    for(int mode=0;mode<5;mode++){
        press(97+mode);
        assert(cfg.laser[mode].DamageMode==0);
        int ped=pedLoss,obj=objectLoss,body=bodyHits,engine=engineHits;
        for(int id=12;id<=33;id+=id==12?10:11){
            current=id;held['R']=true;step(16);held['R']=false;step(340);
        }
        assert(!bullets&&!requests&&!explosions&&!lights);
        assert((pedLoss>ped)==(mode<4)&&(objectLoss>obj)==(mode<4));
        assert(bodyHits-body==(mode<4)&&engineHits-engine==(mode<4));
        if(mode==3)assert(pedLoss-ped==750);
    }
    puts("PASS shipped profile: direct ped, prop, body and engine damage, no shots/explosions, cryo safe");
    assert(!heatSparks&&!heatFlames&&!hitMarkers);
    auto& firstBeam=cfg.laser[0];
    assert(is(firstBeam.PtfxName,"proj_flare_trail")&&!firstBeam.TargetFire);
    assert(is(cfg.laser[2].PtfxName,"proj_flare_fuse"));
    assert(starts[0]==3&&starts[2]==3&&stops[0]==3&&stops[2]==3);
    save(firstBeam.PtfxName,"ent_sht_flame");firstBeam.ImpactGlowScale=.22f;firstBeam.EmberScale=.35f;
    firstBeam.TargetFire=firstBeam.StartFires=true;firstBeam.FireIntervalMs=1;
    press(97);current=33;int sparksBefore=heatSparks,lightBefore=screenLights;
    held['R']=true;step(100);step(100);held['R']=false;step();
    assert(heatSparks==sparksBefore&&!heatFlames&&!hitMarkers&&lightBefore+3==screenLights&&vision.afterglow.busy());
    assert(offsetCalls&&starts[0]==4&&stops[0]==4);
    held['R']=true;step();hitWorld=false;step();assert(stops[0]==5);
    hitWorld=true;held['R']=false;step();
    held['R']=true;step();assert(vision.flare.effect.id==10);
    press(99);assert(vision.flare.effect.id==12&&starts[0]==stops[0]);
    held['R']=false;step();assert(starts[2]==stops[2]);press(97);
    puts("PASS contact trail/fuse, moving point, miss/switch cleanup, legacy flame suppression");
    current=12;held['R']=true;step(100);step(100);held['R']=false;step();
    firstBeam.TargetFire=firstBeam.StartFires=false;firstBeam.FireIntervalMs=0;
    simulateDamage=true;current=22;
    for(int mode=0;mode<5;mode++){
        press(121);press(121);press(97+mode);
        carBody=carEngine=1000;int before=explosions;
        assert(!*cfg.laser[mode].PostFx&&cfg.laser[mode].CameraShake==0);
        held['R']=true;
        for(int i=0;i<150;i++){
            step(100);assert(vision.active);
            if(i==0)assert(explosions==before);
            if(i==19)assert(explosions==before+(mode<4));
        }
        assert(explosions==before+(mode<4)&&!shakes&&!bullets&&!owned);
        held['R']=false;step();
    }
    puts("PASS 15 seconds per beam, no shake or cooldown, single vehicle detonation for 1-4 only");
    press(121);press(121);press(97);
    carBody=1000;carEngine=15;
    int beforeHeat=explosions,dents=carDents;
    held['R']=true;step(100);
    assert(carDents>dents&&carEngine==0&&carBody==900&&explosions==beforeHeat);
    for(int i=0;i<8;i++)step(100);
    assert(carBody==100&&explosions==beforeHeat);
    step(100);assert(carBody==0&&explosions==beforeHeat+1);
    held['R']=false;step();
    carBody=carEngine=1000;simulateDamage=false;
    current=12;press(121);press(121);cfg.Overheat.Enabled=false;
    // Keep regression coverage for optional weapon mode.
    for(int i=0;i<4;i++)cfg.laser[i].DamageMode=1;
    for(int fps=30;fps<=144;fps=fps==30?60:fps==60?144:200){
        press(100);held['R']=true;int old=bullets;
        int previous=0;
        for(int i=0;i<fps*3;i++){
            int t=i*1000/fps;
            step(i?t-previous:16);previous=t;
        }
        assert(bullets-old==10);held['R']=false;step(650);
    }
    shotsByMode[3]=0;puts("PASS pulse cadence at 30, 60 and 144 FPS");
    int rgb[5][3]={{255,40,20},{40,210,255},{255,200,50},{200,70,255},{190,235,255}};
    Text weapons[]={"WEAPON_HEAVYSNIPER","WEAPON_RAILGUN","WEAPON_FIREWORK","WEAPON_GRENADELAUNCHER","WEAPON_SNOWBALL"};
    for(int i=0;i<5;i++){
        auto& b=cfg.laser[i];assert(is(b.Weapon,weapons[i]));
        assert(b.ColorR==rgb[i][0]&&b.ColorG==rgb[i][1]&&b.ColorB==rgb[i][2]);
        shotsLeft=shotsRight=0;
        press(97+i);assert(vision.index==i);held['R']=true;int before=explosions;
        for(int j=0;j<100;j++)step();
        if(i<4)assert(is(lastWeapon,weapons[i]));
        if(i<3)assert(shotsLeft==8&&shotsRight==8&&explosions==before);
        if(i==3)assert(shotsLeft==5&&shotsRight==0);
        if(i==1)assert(damaged>0&&arcs>0);
        assert(!lights);
        if(i==3)assert(explosions-before==0);
        if(i==4)assert(frozen==2);
        held['R']=false;step();assert(!vision.active);
    }
    assert(shotsByMode[0]==16&&shotsByMode[1]==16&&shotsByMode[2]==16&&shotsByMode[3]==5&&shotsByMode[4]==0&&lines);
    assert(screenLights&&requests&&owned==0&&removed==1);
    // A locked ped is targeted at head height. A closer vehicle intercepts the ray.
    wallProbe=probes+2;auto wall=vision.aim(12);
    assert(wall.hit&&!wall.object&&probes==wallProbe);
    current=22;auto blocked=vision.aim(12);
    assert(blocked.hit&&blocked.object==22);
    hitWorld=false;auto direct=vision.aim(12);
    assert(!direct.hit&&!direct.object);hitWorld=true;current=12;
    press(97);int prior=bullets;held['R']=true;hitWorld=false;step();assert(bullets==prior);
    hitWorld=true;weaponReady=false;step();assert(bullets==prior);
    weaponReady=true;current=22;step();assert(carDents&&bullets==prior+1);
    current=12;held['R']=false;step();
    puts("PASS reference weapons, RGB, two eye origins, pulse, chain, solar, freeze, vehicle, misses");
    settings.unlimited=false;cfg.Overheat.Enabled=true;held['R']=true;
    for(int j=0;j<20;++j)step(50);
    held['R']=false;step(100);assert(fabs(vision.heat.ms-840)<.1f);
    held['R']=true;
    for(int j=0;j<83;++j)step(50);
    assert(vision.active);step(10);assert(!vision.active);
    step(3999);assert(!vision.active);step(1);assert(vision.active);
    held['R']=false;step();
    puts("PASS 734 options, heat carryover, 5 s limit, 4 s cooldown");
    held[32]=true;step();assert(is(lastAnim,"charge"));held[32]=false;step(249);
    assert(!flight.air&&is(lastAnim,"launch"));step(700);
    // Retain full regression coverage for the optional hold controls.
    assert(cfg.Boost.Toggle);cfg.Boost.Toggle=false;
    #include "flight.inc"
    #include "landing_fx.inc"
    #include "ground_break.inc"
    applySimLimit=true;
    cfg.Boost.Toggle=false;
    #include "flight_v4.inc"
    #include "flight_control.inc"
    #include "boost_toggle.inc"
    applySimLimit=false;measured={};assert(simLimit==150.f);
    puts("PASS simulated 150 m/s cap: measured boost, superboost and landing reset");
    current=22;press('F');assert(carry.id==22);press('F');step(520);assert(!carry.id);
    current=12;press('F');assert(carry.id==12);press('F');step(520);
    assert(!carry.id&&carry.projectile==12);int thrownPrior=pedLoss;
    collided=true;step();step();collided=false;
    assert(!carry.projectile&&pedLoss-thrownPrior==300);
    puts("PASS targeted NPC throw and one contact per projectile");
    press('N');press('P');press('Y');assert(senses.xray&&senses.hearing&&slow);
    press('Y');assert(!slow);press('V');step(600);assert(cooldown[ThunderClap].busy());
    press(2);assert(combat.target);press('L');assert(combat.phase==CombatState::Rise);
    step(1450);assert(combat.phase==CombatState::Idle&&gravity);
    press(121);assert(!enabled&&!invincible&&!frozen&&!lights&&!senses.xray&&!senses.hearing);
    now=0xfffffff0;Timer t{};t.set(32);now+=30;assert(t.busy());now+=2;assert(!t.busy());
    press(121);assert(enabled);
    held['O']=true;step();assert(senses.camera==27);
    held['O']=false;step();assert(!senses.camera);
    held['G']=true;step();assert(powers.mode==1&&frozen>0);
    step(6000);assert(!powers.mode);
    held['G']=false;step(3500);
    held['H']=true;step();assert(powers.mode==2);
    held['H']=false;held['T']=true;step();assert(powers.mode==3);
    held['T']=false;step();assert(!powers.mode);
    press('B');step(410);assert(cooldown[GroundPound].busy());
    press(119);assert(cooldown[SolarFlare].busy());
    press(2);int old=damaged;press('Z');step(350);assert(damaged>old);
    press('U');step(350);assert(cooldown[UppercutLaunch].busy());
    press(121);assert(!frozen&&!lights);
    press(121);press(99);
    held[162]=true;press(121);held[162]=false;step();
    assert(enabled&&vision.index==2);
    settings.unlimited=true;
    held['R']=true;int startShots=bullets;
    for(int i=0;i<150;++i){step(100);assert(vision.active);}
    assert(bullets==startShots);
    held['R']=false;step();held['G']=true;step();step(6000);assert(!powers.mode);
    held['G']=false;step();

    press(121);
    for(int fps=30;fps<=120;fps*=2){
        float v=0;
        for(int i=0;i<fps;i++)v+=(45-v)*smoothGain(.06f,1.f/fps);
        assert(fabs(v-45*(1-pow(.94,60)))<.001);
        for(int i=0;i<fps;i++)v-=v*smoothGain(.12f,1.f/fps);
        assert(fabs(v-45*(1-pow(.94,60))*pow(.88,60))<.001);
        press(121);settings.unlimited=true;press(98);held['R']=true;
        int previous=0,start=pedLoss;
        for(int i=0;i<3*fps;i++){
            int t=i*1000/fps;step(i?t-previous:16);previous=t;
        }
        assert(pedLoss-start>=1290&&pedLoss-start<=1305);
        held['R']=false;step();press(121);
    }
    puts("PASS reload, 249/250 ms, single landing wave, fallback, 15 s eyes, 30/60/120 FPS");
    puts("PASS telescope, breath heat, wind, tornado, pound, burst, takedown, uppercut");
    puts("PASS carry, sight, hearing, time, clap, lock, piledrive, cleanup and timer rollover");
    #include "effects.inc"
    #include "flight_visuals.inc"
    #include "water_wake.inc"
    #include "landing_cracks.inc"
    packReady=true;hitWorld=true;current=12;
    for(int i=0;i<4;i++){
        vision.index=i;vision.tick(true,0,false);
        assert(powerLoops-powerEnds==1);
        vision.stop();assert(powerLoops==powerEnds);
    }
    for(int action:{int(FreezeBreath),int(SuperBreath),int(TornadoSpin)}){
        powers.breath={};input.down[action]=true;powers.tick(true);
        assert(powerLoops-powerEnds==1);
        input.down[action]=false;powers.tick(true);assert(powerLoops==powerEnds);
    }
    packReady=false;vision.index=0;
    puts("PASS single bounded laser renderer, impact haze, freeze, wind and tornado handles released");
    #include "impacts.inc"
    flight={};frame.hero=player;meters=0;
    drawHud();assert(!meters);
    flight.air=true;flight.velocity={0,500,0};
    auto checkMeter=[](V actual,Text expected){
        int before=meters;measured=actual;frame.update();drawHud();
        assert(meters==before+1&&is(speedText,expected));
    };
    checkMeter({},"0");checkMeter({3,4,0},"18");
    checkMeter({0,800.f/3.6f,0},"800");checkMeter({0,0,-500},"1800");
    flight.landed=true;drawHud();flight.landed=false;
    cfg.Speedometer.Enabled=false;drawHud();cfg.Speedometer.Enabled=true;
    cfg.General.ShowHud=false;drawHud();assert(meters==4);
    puts("PASS measured flight speed, hover, boost, vertical dive, touchdown and HUD switches");
}
