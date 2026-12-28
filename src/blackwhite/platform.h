// ABI declarations for portable tests and freestanding Win64 build.
using HMODULE=void*;
using DWORD=unsigned;
using BOOL=int;
using LPVOID=void*;
#define APIENTRY
extern "C" {
unsigned GetModuleFileNameA(void*,char*,unsigned);
unsigned GetPrivateProfileStringA(const char*,const char*,const char*,char*,unsigned,const char*);
unsigned GetFileAttributesA(const char*);
unsigned GetTickCount();
unsigned GetCurrentProcessId();
void* GetForegroundWindow();
unsigned GetWindowThreadProcessId(void*,unsigned*);
short GetAsyncKeyState(int);
unsigned mciSendStringA(const char*,char*,unsigned,void*);
void scriptRegister(void*,void(*)());
void scriptUnregister(void*);
void scriptWait(unsigned);
void nativeInit(unsigned long long);
void nativePush64(unsigned long long);
unsigned long long* nativeCall();
int worldGetAllPeds(int*,int);
int worldGetAllVehicles(int*,int);
int worldGetAllObjects(int*,int);
}
