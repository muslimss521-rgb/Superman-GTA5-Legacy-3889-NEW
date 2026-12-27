using BOOL=int;using HMODULE=void*;using LPVOID=void*;using DWORD=unsigned;
#define APIENTRY
#define TRUE 1
#define DLL_PROCESS_ATTACH 1
#define DLL_PROCESS_DETACH 0
extern "C" {
void nativeInit(unsigned long long);
void nativePush64(unsigned long long);
unsigned long long* nativeCall();
void scriptWait(unsigned);
void scriptRegister(void*, void(*)());
void scriptUnregister(void*);
}
