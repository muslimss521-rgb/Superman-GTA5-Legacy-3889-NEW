#pragma once

// Только для автономного теста. Настоящие types.h, nativeCaller.h и natives.h
// остаются в цепочке вызова. Тестовая цель не линкуется с ScriptHookV.dll.
#include <cstdint>
#include <cwchar>
#include <string>

#ifndef _MSC_VER
#define __declspec(x)
#endif
#define APIENTRY
#define TRUE 1
#define FALSE 0
#define MAXDWORD 0xffffffffu
#define DLL_PROCESS_ATTACH 1
#define DLL_PROCESS_DETACH 0

using DWORD = std::uint32_t;
using UINT64 = std::uint64_t;
using PUINT64 = UINT64*;
using BOOL = int;
using WORD = std::uint16_t;
using BYTE = unsigned char;
using LPVOID = void*;
using HMODULE = void*;
using HWND = void*;

enum { VK_SHIFT = 16, VK_LSHIFT = 160, VK_RSHIFT = 161, VK_CONTROL = 17,
       VK_MENU = 18, VK_SPACE = 32, VK_LEFT = 37, VK_UP = 38,
       VK_RIGHT = 39, VK_DOWN = 40, VK_F1 = 112 };

DWORD GetModuleFileNameW(HMODULE, wchar_t*, DWORD);
DWORD GetPrivateProfileStringW(const wchar_t*, const wchar_t*, const wchar_t*,
                              wchar_t*, DWORD, const wchar_t*);
short GetAsyncKeyState(int);
HWND GetForegroundWindow();
DWORD GetWindowThreadProcessId(HWND, DWORD*);
DWORD GetCurrentProcessId();
void OutputDebugStringW(const wchar_t*);
DWORD GetPrivateProfileSectionNamesW(wchar_t*, DWORD, const wchar_t*);
