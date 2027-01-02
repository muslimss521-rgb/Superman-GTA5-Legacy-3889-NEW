#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
using Word = unsigned long long;
using Time = unsigned;
using Text = const char*;
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
__declspec(dllimport) void scriptWait(unsigned long);
#else
using HMODULE = void*;
using DWORD = unsigned;
extern "C" void scriptWait(unsigned);
extern "C" {
unsigned GetModuleFileNameA(HMODULE,char*,unsigned);
short GetAsyncKeyState(int);
unsigned GetTickCount();
unsigned GetCurrentProcessId();
void* GetForegroundWindow();
unsigned GetWindowThreadProcessId(void*,unsigned*);
unsigned mciSendStringA(Text,char*,unsigned,void*);
}
#endif
namespace BW {
struct V {
    float x,y,z;
    V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
    V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
    V operator*(float s)const{return {x*s,y*s,z*s};}
    float dot(V v)const{return x*v.x+y*v.y+z*v.z;}
    float length()const{return float(sqrt(double(dot(*this))));}
    V normal()const{float l=length();return l>.0001f?*this*(1/l):V{};}
};
constexpr V up{0,0,1};
constexpr float rad=.01745329252f;
float clamp(float x,float low,float high){return x<low?low:x>high?high:x;}
float sine(float a){return float(sin(double(a)));}
float cosine(float a){return float(cos(double(a)));}
bool is(Text a,Text b){return strcmp(a,b)==0;}
template<size_t N> void save(char (&out)[N],Text s){
    size_t i=0;
    while(i+1<N&&s[i]){out[i]=s[i];++i;}
    out[i]=0;
}
char directory[512],ini[98304];
HMODULE module;
char* trim(char* p){
    while(*p==' '||*p=='\t'||*p=='\r')++p;
    size_t n=strlen(p);
    while(n&&strchr(" \r\t",p[n-1]))p[--n]=0;
    return p;
}
struct Setting {Text section,key,data;};
Setting fields[768];
int count;
bool parse(char* p){
    count=0;Text section="";
    while(*p){
        char* end=strchr(p,'\n');
        if(end)*end++=0;
        char* comment=strchr(p,';');
        if(comment)*comment=0;
        char* line=trim(p);
        if(*line=='['){
            char* close=strchr(line,']');
            if(!close)return false;
            *close=0;section=line+1;
        }else if(char* equals=strchr(line,'=')){
            *equals=0;
            if(count>=768)return false;
            fields[count++]={section,trim(line),trim(equals+1)};
        }
        if(!end)break;
        p=end;
    }
    return true;
}
bool complete;
Text get(Text group,Text key){
    for(int i=count-1;i>=0;--i)
        if(is(fields[i].key,key)&&is(fields[i].section,group))return fields[i].data;
    complete=false;
    return "";
}
void read(Text s,Text k,bool& x){
    Text v=get(s,k);
    x=is(v,"true")||is(v,"1")||is(v,"TRUE")||is(v,"True");
    if(!x&&!is(v,"false")&&!is(v,"0")&&!is(v,"FALSE")&&!is(v,"False"))complete=false;
}
void read(Text s,Text k,int& x){Text v=get(s,k);char* end=nullptr;
    x=int(strtol(v,&end,0));if(end==v||*end)complete=false;}
void read(Text s,Text k,float& x){Text v=get(s,k);bool dot=false,digit=false;
    for(Text p=v+(*v=='-'||*v=='+');*p;++p){
        if(*p=='.'&&!dot)dot=true;
        else if(*p>='0'&&*p<='9')digit=true;
        else complete=false;
    }
    x=float(atof(v));if(!digit||!(x>=-1e8f&&x<=1e8f))complete=false;}
template<size_t N> void read(Text s,Text k,char (&x)[N]){save(x,get(s,k));}
template<class T> void optional(Text section,Text key,T& value,T fallback){
    value=fallback;
    for(int i=count-1;i>=0;--i)if(is(fields[i].section,section)&&is(fields[i].key,key)){
        read(section,key,value);return;
    }
}
#include "options.hpp"
Profile cfg,candidate;
int keys[Actions],pads[Actions];
void logLine(Text note,Text detail=""){
#ifndef BW_TEST
    char logPath[600];
    sprintf(logPath,"%sBlackWhite.log",directory);
    FILE* log=fopen(logPath,"ab");
    if(log){
        fprintf(log,"%s %s\r\n",note,detail);fclose(log);
    }
#else
    (void)note;(void)detail;
#endif
}
struct Settings {bool hidden,unlimited;int interval;} settings,staged;
bool prepare(Text path){
    FILE* file=fopen(path,"rb");
    if(!file)return false;
    size_t n=fread(ini,1,sizeof(ini)-1,file);fclose(file);ini[n]=0;
    complete=true;
    if(n==sizeof(ini)-1||!parse(ini))return false;
    candidate.load();
    // Upgrade the unmodified BW60/61 speed defaults in memory only. Explicit
    // values in the new profile and custom values in old profiles win.
    bool legacy=true,legacyCamera=true,legacyWater=true,legacyRise=true,legacyBoost=true;
    bool legacyWake=true;
    for(int i=0;i<count;++i){
        if(is(fields[i].section,"Boost")&&is(fields[i].key,"Toggle"))legacyBoost=false;
        if(is(fields[i].section,"Hover")){
            if(is(fields[i].key,"TakeoffHeight"))legacy=false;
            if(is(fields[i].key,"TakeoffHoldMs"))legacyRise=false;
        }
        if(is(fields[i].section,"Effects")){
            if(is(fields[i].key,"WaterEdgeStrength"))legacyWater=false;
            if(is(fields[i].key,"WaterDepression"))legacyWake=false;
        }
        if(is(fields[i].section,"Camera")&&(is(fields[i].key,"FastFrameSide")||
                                           is(fields[i].key,"FastFrameDrop")))legacyCamera=false;
    }
    // Migrate only the previous defaults. The user's INI stays untouched.
    if(legacyRise){
        if(candidate.Hover.TakeoffSeconds==1.15f)candidate.Hover.TakeoffSeconds=.75f;
        if(candidate.Keys.TapHoldMs!=250)candidate.Hover.TakeoffHoldMs=candidate.Keys.TapHoldMs;
    }
    auto& fx=candidate.Effects;
    if(legacyWater&&fx.WaterMinSpeed==55.f)fx.WaterMinSpeed=12.f;
    // BW65/66 and BW67/68 shipped different height limits. Match stock pairs
    // only, so custom profiles (including disabled water) keep their settings.
    if(legacyWake&&(legacyWater||fx.WaterEdgeStrength==.5f)&&
       (fx.WaterMaxHeight==3.f||(legacyBoost&&fx.WaterMaxHeight==1.f))){
        fx.WaterMaxHeight=5.f;
        fx.WaterEdgeStrength=.10f;
    }
    if(legacyBoost){
        if(candidate.Effects.HandTrailAlpha==0)candidate.Effects.HandTrailAlpha=.68f;
        if(candidate.AnimationBlending.GroundTakeOff==200)candidate.AnimationBlending.GroundTakeOff=360;
    }
    // Upgrade the stock BW63 distance curve together. Keep custom ranges intact.
    auto& camera=candidate.Camera;
    if(legacyCamera&&camera.BoostRange==4.8f&&camera.SuperBoostRange==5.3f&&camera.SpeedRangeGain==1.f){
        camera.BoostRange=camera.SuperBoostRange=6.3f;
        camera.SpeedRangeGain=.4f;
    }
    if(legacy){
        auto& h=candidate.Hover;
        if(candidate.Flight.CruiseSpeed==53.333333f)candidate.Flight.CruiseSpeed=26.666667f;
        if(h.Speed==53.333333f)h.Speed=10.666667f;
        if(h.BackwardMps==50.f)h.BackwardMps=14.f;
        if(h.SideMps==100.f)h.SideMps=12.f;
        if(h.UpMps==200.f)h.UpMps=10.f;
    }
    auto& r=candidate.AnimationRecovery;
    if(r.MaxAttempts<0||r.MaxAttempts>10||r.RetryMs<80||r.LoadTimeoutMs<200||
       r.StallMs<200||r.ConfirmMs<30||r.StableMs<200||candidate.Animation.StartGraceMs<50||
       candidate.Animation.EndPhase<.5f||candidate.Animation.EndPhase>1||
       candidate.Landing.ApproachTimeoutMs<500||candidate.Landing.ApproachSpeed<1||candidate.Landing.ContactHeight<=0||candidate.Landing.PrepareHeight<=candidate.Landing.ContactHeight||
       candidate.Hover.Speed<=0||candidate.FlightRotation.YawRate<=0||
       candidate.Animation.DirectionHoldMs<0||candidate.Animation.TimeoutMs<100){
        logLine("Invalid animation or flight settings",path);return false;
    }
    staged={true,false,100};
    for(int i=0;i<count;++i)if(is(fields[i].section,"BlackWhite")){
        Text k=fields[i].key;
        if(is(k,"HiddenShots"))read("BlackWhite",k,staged.hidden);
        if(is(k,"UnlimitedEyes"))read("BlackWhite",k,staged.unlimited);
        if(is(k,"ShotIntervalMs"))read("BlackWhite",k,staged.interval);
    }
    if(!complete||staged.interval<16||staged.interval>5000||candidate.Keys.TapHoldMs<1){
        logLine("Missing field, invalid number/boolean, or timer out of range",path);return false;
    }
    for(auto& beam:candidate.laser)if(beam.Range<=0||beam.Mode<0||beam.Mode>2){
        logLine("Invalid laser range or mode",beam.Name);return false;
    }
    return true;
}
void commitSettings(){
    settings=staged;
    cfg=candidate;
    bindings(cfg,keys,pads);
}
bool configure(Text path){
    if(!prepare(path))return false;
    commitSettings();
    return true;
}
#ifndef BW_TEST
struct Bridge {
    void (*begin)(Word);
    void (*push)(Word);
    Word* (*finish)();
    void (*subscribe)(HMODULE,void(*)());
    void (*remove)(HMODULE);
    int (*peds)(int*,int);
    int (*cars)(int*,int);
    int (*objects)(int*,int);
} api;
#endif
// ScriptHookV returns vectors with one 64-bit slot per component.
struct Slots {float x;int a;float y;int b;float z;int c;
    V xyz()const{return {x,y,z};}
};
#include "hashes.hpp"
#ifdef BW_TEST
void begin(Word);
void push(Word);
Word* finish();
#else
void begin(Word h){api.begin(h);}
void push(Word w){api.push(w);}
Word* finish(){return api.finish();}
#endif
template<class T> void arg(T v){Word slot=0;static_assert(sizeof(v)<=8);memcpy(&slot,&v,sizeof(v));push(slot);}
void arg(V v){arg(v.x);arg(v.y);arg(v.z);}
template<class... A> Word* request(Word id,A... a){begin(id);(arg(a),...);return finish();}
template<class... A> int call(Word id,A... a){return int(*request(id,a...));}
template<class... A> float real(Word id,A... a){float x;memcpy(&x,request(id,a...),4);return x;}
template<class... A> V vector(Word id,A... a){Slots s;memcpy(&s,request(id,a...),sizeof(s));return s.xyz();}
}
