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
void read(Text s,Text k,bool& x){Text v=get(s,k);x=is(v,"true")||is(v,"1")||is(v,"TRUE");}
void read(Text s,Text k,int& x){x=int(strtol(get(s,k),nullptr,0));}
void read(Text s,Text k,float& x){x=float(atof(get(s,k)));}
template<size_t N> void read(Text s,Text k,char (&x)[N]){save(x,get(s,k));}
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
bool configure(Text path){
    FILE* file=fopen(path,"rb");
    if(!file)return false;
    size_t n=fread(ini,1,sizeof(ini)-1,file);fclose(file);ini[n]=0;
    complete=true;
    if(n==sizeof(ini)-1||!parse(ini))return false;
    candidate.load();
    if(!complete)return false;
    cfg=candidate;
    bindings(cfg,keys,pads);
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
