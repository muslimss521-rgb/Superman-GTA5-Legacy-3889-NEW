#pragma once
#include <strings.h>
// Linux equivalents for the four WinAPI profile operations in WaterWake.
// No game hooks here. Calls to the GTA natives go through simulation.cpp.
namespace BW::Wake {
using ULONGLONG=unsigned long long;
inline ULONGLONG GetTickCount64(){return now;}
inline int _stricmp(Text a,Text b){return strcasecmp(a,b);}
inline int profileReads=0;
inline DWORD GetFullPathNameA(Text p,DWORD capacity,char* dst,void*){
    DWORD n=DWORD(strlen(p));
    if(n>=capacity)return n+1;
    memcpy(dst,p,n+1);
    return n;
}
inline DWORD GetPrivateProfileStringA(Text group,Text key,Text fallback,char* out,DWORD cap,Text file){
    ++profileReads;
    snprintf(out,cap,"%s",fallback);
    FILE* f=fopen(file,"rb");
    if(!f)return DWORD(strlen(out));
    char line[256]{};
    bool section=false;
    while(fgets(line,sizeof line,f)){
        line[strcspn(line,";\r\n")]=0;
        char* start=trim(line);
        if(*start=='['){
            start[strcspn(start,"]")]=0;
            section=is(start+1,group);
        }else if(section){
            char* eq=strchr(start,'=');
            if(!eq)continue;
            *eq++=0;
            if(!key||is(trim(start),key)){
                snprintf(out,cap,"%s",key?trim(eq):start);
                break;
            }
        }
    }
    fclose(f);
    return DWORD(strlen(out));
}
inline unsigned GetPrivateProfileIntA(Text group,Text key,int fallback,Text file){
    char value[24]{};
    if(!GetPrivateProfileStringA(group,key,"",value,sizeof value,file))return unsigned(fallback);
    return unsigned(atoi(value));
}
}
