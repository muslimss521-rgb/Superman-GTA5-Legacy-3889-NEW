
# RVA 00aea0  loadConfig()
loadConfig_aea0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x168
    movups XMMWORD PTR [rsp+0x140],xmm6
    movups XMMWORD PTR [rsp+0x150],xmm7
    lea    rsi,[rip+0x11aab6]  # g_iniPath
    mov    rdx,rsi
    lea    rbp,[rsp+0xa0]
    lea    rax,[rsp+0xa8]
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    rcx,rbp
    mov    QWORD PTR [rsp+0xb8],rax
    mov    QWORD PTR [rsp+0xb0],0x0
    mov    QWORD PTR [rsp+0xc0],rax
    mov    QWORD PTR [rsp+0xc8],0x0
    call start_of_game+260688  # Ini::load
    test   al,al
    jne Laf64
    mov    rcx,QWORD PTR [rip+0x11aa5d]  # g_iniPath
    lea    rdx,[rip+0xdd659]  # __data_end__+0x583
    call start_of_game+248984  # fopen
    mov    rbx,rax
    test   rax,rax
    je Laf59
    mov    r9,rax
    mov    r8d,0x7d6f
    mov    edx,0x1
    lea    rcx,[rip+0xdd63c]  # __data_end__+0x588
    call start_of_game+249032  # fwrite
    mov    rcx,rbx
    call start_of_game+248968  # fclose
Laf59:
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+260688  # Ini::load
Laf64:
    lea    rbx,[rsp+0xd0]
    lea    rdx,[rip+0xe5385]  # __data_end__+0x82f8
    mov    QWORD PTR [rsp+0x60],rbp
    mov    rcx,rbx
    call L1e90
    lea    rsi,[rsp+0x80]
    lea    r13,[rip+0xe5370]  # __data_end__+0x82ff
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x79
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a9e9],eax  # C
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe5339]  # __data_end__+0x8304
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x20
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a9a9],eax  # C+0x4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe52f9]  # __data_end__+0x8308
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xa2
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a969],eax  # C+0x8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe52bd]  # __data_end__+0x8310
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xa2
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a941],eax  # C+0x24
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe527e]  # __data_end__+0x8315
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xa0
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a8e5],eax  # C+0xc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe5245]  # __data_end__+0x8320
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x52
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a8a5],eax  # C+0x10
    lea    r14,[rip+0xe5219]  # __data_end__+0x832b
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,r14
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x47
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a862],eax  # C+0x14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe51d2]  # __data_end__+0x8338
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x46
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a822],eax  # C+0x18
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe5198]  # __data_end__+0x8342
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x42
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a7e2],eax  # C+0x1c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe5160]  # __data_end__+0x834e
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x4e
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a7a2],eax  # C+0x20
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe5127]  # __data_end__+0x8359
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xfa
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a802],eax  # C+0xc4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe50ed]  # __data_end__+0x8363
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x56
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a722],eax  # C+0x28
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe50b5]  # __data_end__+0x836f
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x54
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a6e2],eax  # C+0x2c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe507d]  # __data_end__+0x837b
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x48
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a6a2],eax  # C+0x30
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe5045]  # __data_end__+0x8387
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x59
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a662],eax  # C+0x34
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe500c]  # __data_end__+0x8392
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x55
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a622],eax  # C+0x38
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4fd7]  # __data_end__+0x83a1
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x5a
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a5e2],eax  # C+0x3c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4f9c]  # __data_end__+0x83aa
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x4
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a5a2],eax  # C+0x40
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4f63]  # __data_end__+0x83b5
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x60
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a576],eax  # C+0x58
    mov    edi,0x1
    lea    r15,[rsp+0x90]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    lea    r12,[rsp+0xe0]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rax,[rsp+0x70]
    mov    QWORD PTR [rsp+0x30],rax
    xchg   ax,ax
Lb4b0:
    mov    rcx,QWORD PTR [rsp+0x30]
    mov    r9d,edi
    mov    edx,0x10
    lea    r8,[rip+0xe4efc]  # __data_end__+0x83c0
    call snprintf_1390
    mov    rdx,QWORD PTR [rsp+0x30]
    lea    eax,[rdi+0x60]
    mov    rcx,rbx
    mov    DWORD PTR [rsp+0x38],eax
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    lea    r9d,[rdi+0x60]
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    lea    rdx,[rip+0x11a4d7]  # C+0x40
    mov    DWORD PTR [rdx+rdi*4],eax
    cmp    rcx,r15
    je Lb522
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lb522:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lb540
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lb540:
    add    rdi,0x1
    cmp    rdi,0x6
    jne Lb4b0
    lea    rdx,[rip+0xe4e73]  # __data_end__+0x83c8
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x4f
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a477],eax  # C+0x5c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4e39]  # __data_end__+0x83d2
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x50
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a437],eax  # C+0x60
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4e02]  # __data_end__+0x83df
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x4c
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a3f7],eax  # C+0x64
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4dc8]  # __data_end__+0x83e9
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x77
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a3b7],eax  # C+0x68
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4d8f]  # __data_end__+0x83f4
    mov    rcx,rbx
    call L1e90
    mov    rdx,r13
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x4b
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a377],eax  # C+0x6c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4c5b]  # __data_end__+0x8304
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe4d47]  # __data_end__+0x83ff
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    mov    r9d,0x16
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a330],eax  # C+0x70
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4c14]  # __data_end__+0x8308
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2c
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a2f0],eax  # C+0x74
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4bdd]  # __data_end__+0x8315
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x15
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a2b0],eax  # C+0x78
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4ba4]  # __data_end__+0x8320
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a270],eax  # C+0x7c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,r14
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x25
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a234],eax  # C+0x80
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4b38]  # __data_end__+0x8338
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x17
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a1f4],eax  # C+0x84
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4afe]  # __data_end__+0x8342
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1a
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a1b4],eax  # C+0x88
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4ac6]  # __data_end__+0x834e
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1b
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a174],eax  # C+0x8c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4a97]  # __data_end__+0x8363
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a134],eax  # C+0x90
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4a5f]  # __data_end__+0x836f
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a0f4],eax  # C+0x94
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4a27]  # __data_end__+0x837b
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a0b4],eax  # C+0x98
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe49ef]  # __data_end__+0x8387
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a074],eax  # C+0x9c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe49b6]  # __data_end__+0x8392
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11a034],eax  # C+0xa0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4981]  # __data_end__+0x83a1
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2c
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119ff4],eax  # C+0xa4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4946]  # __data_end__+0x83aa
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x19
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119fb4],eax  # C+0xa8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe490d]  # __data_end__+0x83b5
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1b
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119f74],eax  # C+0xac
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe48dc]  # __data_end__+0x83c8
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119f34],eax  # C+0xb0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe48a2]  # __data_end__+0x83d2
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119ef4],eax  # C+0xb4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe486b]  # __data_end__+0x83df
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119eb4],eax  # C+0xb8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4831]  # __data_end__+0x83e9
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119e74],eax  # C+0xbc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe47f8]  # __data_end__+0x83f4
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xffffffff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119e34],eax  # C+0xc0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe47ca]  # __data_end__+0x840a
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe47c8]  # __data_end__+0x8417
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119df4],al  # C+0xc8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4797]  # __data_end__+0x841f
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119db1],al  # C+0xc9
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe475e]  # __data_end__+0x842a
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119d6e],al  # C+0xca
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4724]  # __data_end__+0x8434
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119d2e],al  # C+0xcb
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe46f1]  # __data_end__+0x8442
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119ceb],al  # C+0xcc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe46bd]  # __data_end__+0x8452
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119ca8],al  # C+0xcd
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4681]  # __data_end__+0x845a
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119c65],al  # C+0xce
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe464b]  # __data_end__+0x8468
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe6340]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119c1f],xmm0  # C+0xd0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4608]  # __data_end__+0x846d
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe63ac]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119bdb],xmm0  # C+0xd4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe45c5]  # __data_end__+0x8472
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe6374]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119b97],xmm0  # C+0xd8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4586]  # __data_end__+0x847b
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe4583]  # __data_end__+0x8487
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe6329]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119b4c],xmm0  # C+0xdc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe454a]  # __data_end__+0x848e
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe6261]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119b08],xmm0  # C+0xe0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4512]  # __data_end__+0x849e
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe629d]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119ac4],xmm0  # C+0xe4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe44d8]  # __data_end__+0x84ac
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe6179]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119a80],xmm0  # C+0xe8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe449d]  # __data_end__+0x84b9
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe61c1]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119a3c],xmm0  # C+0xec
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe445f]  # __data_end__+0x84c3
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe61c9]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1199f8],xmm0  # C+0xf0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4421]  # __data_end__+0x84cd
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5fe5]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1199b4],xmm0  # C+0xf4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe43e4]  # __data_end__+0x84d8
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119974],al  # C+0xf8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe43aa]  # __data_end__+0x84e2
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119931],al  # C+0xf9
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4377]  # __data_end__+0x84f3
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1198ee],al  # C+0xfa
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4344]  # __data_end__+0x8504
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1198ab],al  # C+0xfb
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4312]  # __data_end__+0x8516
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe6009]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119864],xmm0  # C+0xfc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe42dc]  # __data_end__+0x8528
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5fe5]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119820],xmm0  # C+0x100
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,rdi
    mov    rdx,rbp
    mov    rcx,rbx
    lea    rax,[rip+0xe42a9]  # __data_end__+0x8546
    lea    r9,[rip+0xe4298]  # __data_end__+0x853c
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x1197f0]  # C+0x108
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,rdi
    mov    rdx,rbp
    mov    rcx,rbx
    lea    rax,[rip+0xe428e]  # __data_end__+0x8563
    lea    r9,[rip+0xe427d]  # __data_end__+0x8559
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x1197d8]  # C+0x128
    lea    r13,[rip+0xe427f]  # __data_end__+0x8576
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],r13
    mov    r8,rdi
    mov    rdx,rbp
    lea    r9,[rip+0xe4258]  # __data_end__+0x856e
    mov    rcx,rbx
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x1197c0]  # C+0x148
    lea    rdi,[rip+0xe4260]  # __data_end__+0x858f
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],rdi
    mov    rdx,rbp
    mov    rcx,rbx
    lea    r9,[rip+0xe4239]  # __data_end__+0x8587
    lea    r8,[rip+0xe4132]  # __data_end__+0x8487
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x1197a4]  # C+0x168
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],r13
    mov    rdx,rbp
    mov    rcx,rbx
    lea    r9,[rip+0xe4219]  # __data_end__+0x859c
    lea    r8,[rip+0xe40fd]  # __data_end__+0x8487
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x11978f]  # C+0x188
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],rdi
    mov    rdx,rbp
    mov    rcx,rbx
    lea    r9,[rip+0xe41f3]  # __data_end__+0x85ab
    lea    r8,[rip+0xe40c8]  # __data_end__+0x8487
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x11977a]  # C+0x1a8
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rax,[rip+0xe41e9]  # __data_end__+0x85cb
    mov    rdx,rbp
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe41c6]  # __data_end__+0x85ba
    lea    r8,[rip+0xe408c]  # __data_end__+0x8487
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x11975e]  # C+0x1c8
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe41b7]  # __data_end__+0x85d5
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe41ba]  # __data_end__+0x85e7
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5e10]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11972f],xmm0  # C+0x1e8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4182]  # __data_end__+0x85ef
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5dcc]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1196eb],xmm0  # C+0x1ec
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4146]  # __data_end__+0x85fb
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5d88]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1196a7],xmm0  # C+0x1f0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4109]  # __data_end__+0x8606
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5d44]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119663],xmm0  # C+0x1f4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe40cb]  # __data_end__+0x8610
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x5
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119623],eax  # C+0x1f8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe409a]  # __data_end__+0x8623
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5b08]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1195df],xmm0  # C+0x1fc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4063]  # __data_end__+0x8634
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe405e]  # __data_end__+0x863e
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5c6d]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119594],xmm0  # C+0x200
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe4023]  # __data_end__+0x8643
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5b29]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119550],xmm0  # C+0x204
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3fe7]  # __data_end__+0x864f
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe3fe9]  # __data_end__+0x8660
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5bda]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119505],xmm0  # C+0x208
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3fb4]  # __data_end__+0x866b
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5b96]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1194c1],xmm0  # C+0x20c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3f77]  # __data_end__+0x8676
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5b52]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11947d],xmm0  # C+0x210
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3f35]  # __data_end__+0x867c
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5b0e]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119439],xmm0  # C+0x214
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3ef7]  # __data_end__+0x8686
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2ee0
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1193f9],eax  # C+0x218
    lea    r13,[rip+0xe3edb]  # __data_end__+0x86a1
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],r13
    mov    rdx,rbp
    mov    rcx,rbx
    lea    r9,[rip+0xe3eb2]  # __data_end__+0x8697
    lea    r8,[rip+0xe3b3f]  # __data_end__+0x832b
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x1193c5]  # C+0x220
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rax,[rip+0xe3ea0]  # __data_end__+0x86af
    mov    rdx,rbp
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe3e85]  # __data_end__+0x86a6
    lea    r8,[rip+0xe3b03]  # __data_end__+0x832b
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x1193a9]  # C+0x240
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3e79]  # __data_end__+0x86c4
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe586e]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119381],xmm0  # C+0x260
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3e37]  # __data_end__+0x86ca
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe58d6]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11933d],xmm0  # C+0x264
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3df5]  # __data_end__+0x86d0
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe57b6]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1192f9],xmm0  # C+0x268
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3db3]  # __data_end__+0x86d6
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1192b9],al  # C+0x26c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3d78]  # __data_end__+0x86df
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5752]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119275],xmm0  # C+0x270
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3d3a]  # __data_end__+0x86e9
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe58aa]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119231],xmm0  # C+0x274
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3cfc]  # __data_end__+0x86f3
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xe
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1191f1],eax  # C+0x278
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3cc4]  # __data_end__+0x86ff
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xaa
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1191b1],eax  # C+0x27c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3c87]  # __data_end__+0x8706
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xe1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119171],eax  # C+0x280
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3c4a]  # __data_end__+0x870d
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x119131],eax  # C+0x284
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3c0d]  # __data_end__+0x8714
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x7
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1190f1],eax  # C+0x288
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3bd4]  # __data_end__+0x871f
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1190b1],eax  # C+0x28c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3ba0]  # __data_end__+0x872f
    mov    rcx,rbx
    call L1e90
    mov    rdx,r14
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x119071],al  # C+0x290
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3b6c]  # __data_end__+0x873f
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe3b68]  # __data_end__+0x874a
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5683]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x119026],xmm0  # C+0x294
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3b31]  # __data_end__+0x8753
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe563f]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118fe2],xmm0  # C+0x298
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3af3]  # __data_end__+0x875d
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe55fb]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118f9e],xmm0  # C+0x29c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3abd]  # __data_end__+0x876f
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe55b7]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118f5a],xmm0  # C+0x2a0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3a7f]  # __data_end__+0x8779
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5573]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118f16],xmm0  # C+0x2a4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3a42]  # __data_end__+0x8784
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    pxor   xmm3,xmm3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118ed6],xmm0  # C+0x2a8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3a0b]  # __data_end__+0x8791
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe541b]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118e92],xmm0  # C+0x2ac
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe39d0]  # __data_end__+0x879e
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe54a3]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118e4e],xmm0  # C+0x2b0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r14,QWORD PTR [rsp+0x60]
    mov    r8,rdi
    mov    rcx,rbx
    lea    rax,[rip+0xe3994]  # __data_end__+0x87b5
    lea    r9,[rip+0xe3983]  # __data_end__+0x87ab
    mov    QWORD PTR [rsp+0x20],rax
    mov    rdx,r14
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x118e19]  # C+0x2b8
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,rdi
    mov    rdx,r14
    mov    rcx,rbx
    lea    rax,[rip+0xe397a]  # __data_end__+0x87d6
    lea    r9,[rip+0xe3969]  # __data_end__+0x87cc
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x118e01]  # C+0x2d8
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe37eb]  # __data_end__+0x8676
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe3941]  # __data_end__+0x87db
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe53d3]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118dd2],xmm0  # C+0x2f8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,rdi
    mov    rdx,r14
    mov    rcx,rbx
    lea    rax,[rip+0xe3904]  # __data_end__+0x87e7
    lea    r9,[rip+0xe38f6]  # __data_end__+0x87e0
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x118da2]  # C+0x300
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe38e0]  # __data_end__+0x87f2
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x118d7e],al  # C+0x320
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe38a4]  # __data_end__+0x87fa
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe38a2]  # __data_end__+0x8807
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x118d34],al  # C+0x321
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],r13
    mov    r8,rdi
    mov    rdx,r14
    lea    r9,[rip+0xe3866]  # __data_end__+0x8812
    mov    rcx,rbx
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x118d0a]  # C+0x328
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,rdi
    mov    rdx,r14
    mov    rcx,rbx
    lea    rax,[rip+0xe384c]  # __data_end__+0x8827
    lea    r9,[rip+0xe383b]  # __data_end__+0x881d
    mov    QWORD PTR [rsp+0x38],r14
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x118ced]  # C+0x348
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3825]  # __data_end__+0x8834
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5102]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118cc5],xmm0  # C+0x368
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe37e8]  # __data_end__+0x883f
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe32fd]  # __data_end__+0x8363
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe51da]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118c7d],xmm0  # C+0x36c
    lea    r13,[rip+0xe37b0]  # __data_end__+0x8846
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,r13
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe32ae]  # __data_end__+0x8363
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe501f]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118c32],xmm0  # C+0x370
    lea    r14,[rip+0xe3767]  # __data_end__+0x884c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,r14
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe325f]  # __data_end__+0x8363
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5134]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118be7],xmm0  # C+0x374
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe36fe]  # __data_end__+0x883f
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe3701]  # __data_end__+0x8851
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe50f1]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118b9c],xmm0  # C+0x378
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,r13
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe50a1]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118b5c],xmm0  # C+0x37c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,r14
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5061]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118b1c],xmm0  # C+0x380
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3641]  # __data_end__+0x8859
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe505d]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118ad8],xmm0  # C+0x384
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3416]  # __data_end__+0x8676
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe310c]  # __data_end__+0x837b
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe5011]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118a90],xmm0  # C+0x388
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe33d0]  # __data_end__+0x867c
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe30c0]  # __data_end__+0x837b
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4f59]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118a48],xmm0  # C+0x38c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe356a]  # __data_end__+0x8862
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe3074]  # __data_end__+0x837b
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4f7d]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118a00],xmm0  # C+0x390
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3527]  # __data_end__+0x886b
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe3028]  # __data_end__+0x837b
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4f35]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1189b8],xmm0  # C+0x394
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe34e8]  # __data_end__+0x8878
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2fe8]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4ddd]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118978],xmm0  # C+0x3a0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rax,[rip+0xe34a6]  # __data_end__+0x8882
    mov    rcx,rbx
    mov    rdi,QWORD PTR [rsp+0x38]
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe33f0]  # __data_end__+0x87e0
    lea    r8,[rip+0xe2f90]  # __data_end__+0x8387
    mov    rdx,rdi
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x11893f]  # C+0x3a8
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3474]  # __data_end__+0x8891
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2f5b]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x118917],al  # C+0x3c8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3438]  # __data_end__+0x889d
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2f13]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1188d0],al  # C+0x3c9
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3404]  # __data_end__+0x88b1
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2ecb]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4d94]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118887],xmm0  # C+0x3cc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe33c4]  # __data_end__+0x88bd
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2e7f]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4d84]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11883f],xmm0  # C+0x3d0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3384]  # __data_end__+0x88c9
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2e33]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4c00]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1187f7],xmm0  # C+0x3d4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3344]  # __data_end__+0x88d5
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2de7]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4cf0]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1187af],xmm0  # C+0x3d8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3303]  # __data_end__+0x88e0
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2d9b]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11876b],eax  # C+0x3dc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe32c2]  # __data_end__+0x88e7
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2d53]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xc8
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x118727],eax  # C+0x3e0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3281]  # __data_end__+0x88ee
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2d0b]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x5a
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1186e3],eax  # C+0x3e4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3240]  # __data_end__+0x88f5
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2cc3]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe49d8]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11869b],xmm0  # C+0x3e8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3204]  # __data_end__+0x8905
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2c77]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x118657],al  # C+0x3ec
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe31cd]  # __data_end__+0x8916
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2c2f]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4a50]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11860f],xmm0  # C+0x3f0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe318f]  # __data_end__+0x8924
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2be3]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4af0]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1185c7],xmm0  # C+0x3f4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3151]  # __data_end__+0x8932
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2b97]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4a40]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11857f],xmm0  # C+0x3f8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3115]  # __data_end__+0x8942
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2b4b]  # __data_end__+0x8387
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x8
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x11853b],eax  # C+0x3fc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe30e1]  # __data_end__+0x8956
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe30d9]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1184f7],al  # C+0x400
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe30a7]  # __data_end__+0x8964
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe3091]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1184b0],al  # C+0x401
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe3070]  # __data_end__+0x8975
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe3049]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x11846c],al  # C+0x402
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe303b]  # __data_end__+0x8985
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe3004]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe48eb]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118422],xmm0  # C+0x404
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2ff9]  # __data_end__+0x898f
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2fb8]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe48f3]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1183da],xmm0  # C+0x408
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2fb6]  # __data_end__+0x8998
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2f6c]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4823]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118392],xmm0  # C+0x40c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2f75]  # __data_end__+0x89a3
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2f20]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe485f]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11834a],xmm0  # C+0x410
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2f37]  # __data_end__+0x89b1
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2ed4]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x708
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x118306],eax  # C+0x414
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2efd]  # __data_end__+0x89bf
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2e8c]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe47cf]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1182be],xmm0  # C+0x418
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2ec0]  # __data_end__+0x89ce
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2e40]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe466b]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x118276],xmm0  # C+0x41c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2e82]  # __data_end__+0x89dc
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2df4]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe472f]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1181a6],xmm0  # C+0x398
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2e44]  # __data_end__+0x89ea
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2da8]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x64
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x118162],eax  # C+0x39c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2e0b]  # __data_end__+0x89f9
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2d60]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4553]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11819a],xmm0  # C+0x420
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rax,[rsp+0x5f]
    mov    rdx,rdi
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x68],rax
    lea    rax,[rip+0xe2dce]  # __data_end__+0x8a18
    lea    r9,[rip+0xe2db6]  # __data_end__+0x8a07
    mov    QWORD PTR [rsp+0x20],rax
    lea    r8,[rip+0xe2d00]  # __data_end__+0x895d
    call loadConfig_55a0
    mov    rdx,rbx
    mov    rcx,rsi
    call loadConfig_a710
    mov    r14,QWORD PTR [rip+0x11815c]  # C+0x430
    mov    rax,QWORD PTR [rip+0x118165]  # C+0x440
    pxor   xmm0,xmm0
    movdqu xmm1,XMMWORD PTR [rsp+0x80]
    mov    rdx,QWORD PTR [rsp+0x90]
    movups XMMWORD PTR [rsp+0x80],xmm0
    mov    rdi,QWORD PTR [rip+0x118139]  # C+0x438
    mov    QWORD PTR [rsp+0x40],rax
    mov    r13,r14
    mov    QWORD PTR [rip+0x118132],rdx  # C+0x440
    mov    QWORD PTR [rsp+0x90],0x0
    movups XMMWORD PTR [rip+0x11810f],xmm1  # C+0x430
    cmp    r14,rdi
    je Ldd27
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
Ldcd0:
    mov    rcx,QWORD PTR [r13+0x40]
    lea    rax,[r13+0x50]
    cmp    rcx,rax
    je Ldcea
    mov    rax,QWORD PTR [r13+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Ldcea:
    mov    rcx,QWORD PTR [r13+0x20]
    lea    rax,[r13+0x30]
    cmp    rcx,rax
    je Ldd04
    mov    rax,QWORD PTR [r13+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Ldd04:
    mov    rcx,QWORD PTR [r13+0x0]
    lea    rax,[r13+0x10]
    cmp    rcx,rax
    je Ldd1e
    mov    rax,QWORD PTR [r13+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Ldd1e:
    add    r13,0x68
    cmp    rdi,r13
    jne Ldcd0
Ldd27:
    test   r14,r14
    je Ldd3c
    mov    rdx,QWORD PTR [rsp+0x40]
    mov    rcx,r14
    sub    rdx,r14
    call start_of_game+927136  # operator delete
Ldd3c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rax,[rip+0xe2d3d]  # __data_end__+0x8a88
    mov    rcx,rbx
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe2d15]  # __data_end__+0x8a74
    lea    r8,[rip+0xe2bf7]  # __data_end__+0x895d
    call loadConfig_55a0
    mov    rdx,rbx
    mov    rcx,rsi
    call loadConfig_a710
    mov    r14,QWORD PTR [rip+0x11806b]  # C+0x448
    mov    rax,QWORD PTR [rip+0x118074]  # C+0x458
    pxor   xmm0,xmm0
    movdqu xmm2,XMMWORD PTR [rsp+0x80]
    mov    rdx,QWORD PTR [rsp+0x90]
    movups XMMWORD PTR [rsp+0x80],xmm0
    mov    rdi,QWORD PTR [rip+0x118048]  # C+0x450
    mov    QWORD PTR [rsp+0x40],rax
    mov    r13,r14
    mov    QWORD PTR [rip+0x118041],rdx  # C+0x458
    mov    QWORD PTR [rsp+0x90],0x0
    movups XMMWORD PTR [rip+0x11801e],xmm2  # C+0x448
    cmp    r14,rdi
    je Lde27
    nop
Lddd0:
    mov    rcx,QWORD PTR [r13+0x40]
    lea    rax,[r13+0x50]
    cmp    rcx,rax
    je Lddea
    mov    rax,QWORD PTR [r13+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lddea:
    mov    rcx,QWORD PTR [r13+0x20]
    lea    rax,[r13+0x30]
    cmp    rcx,rax
    je Lde04
    mov    rax,QWORD PTR [r13+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lde04:
    mov    rcx,QWORD PTR [r13+0x0]
    lea    rax,[r13+0x10]
    cmp    rcx,rax
    je Lde1e
    mov    rax,QWORD PTR [r13+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lde1e:
    add    r13,0x68
    cmp    rdi,r13
    jne Lddd0
Lde27:
    test   r14,r14
    je Lde3c
    mov    rdx,QWORD PTR [rsp+0x40]
    mov    rcx,r14
    sub    rdx,r14
    call start_of_game+927136  # operator delete
Lde3c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rax,QWORD PTR [rip+0x117f8d]  # C+0x438
    cmp    QWORD PTR [rip+0x117f7e],rax  # C+0x430
    je L1136e
Lde58:
    mov    rax,QWORD PTR [rip+0x117f91]  # C+0x450
    cmp    QWORD PTR [rip+0x117f82],rax  # C+0x448
    je L11342
Lde6c:
    lea    rax,[rip+0xe2ce5]  # __data_end__+0x8b58
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    rcx,rbx
    lea    r9,[rip+0xe2cc5]  # __data_end__+0x8b47
    mov    QWORD PTR [rsp+0x20],rax
    lea    r8,[rip+0xe2acf]  # __data_end__+0x895d
    call loadConfig_55a0
    mov    rdx,rbx
    mov    rcx,rsi
    call loadConfig_a710
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r13,QWORD PTR [rsp+0x80]
    mov    rdi,QWORD PTR [rsp+0x88]
    lea    rcx,[rip+0x117f5b]  # C+0x478
    cmp    r13,rdi
    mov    r14,r13
    cmove  r14,QWORD PTR [rip+0x117f05]  # C+0x430
    mov    rdx,r14
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[r14+0x20]
    lea    rcx,[rip+0x117f5a]  # C+0x498
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[r14+0x40]
    lea    rcx,[rip+0x117f6a]  # C+0x4b8
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movzx  eax,BYTE PTR [r14+0x60]
    mov    r14,r13
    mov    BYTE PTR [rip+0x117f77],al  # C+0x4d8
    cmp    r13,rdi
    je Ldf66
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
Ldf10:
    mov    rcx,QWORD PTR [r14+0x40]
    lea    rax,[r14+0x50]
    cmp    rcx,rax
    je Ldf2a
    mov    rax,QWORD PTR [r14+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Ldf2a:
    mov    rcx,QWORD PTR [r14+0x20]
    lea    rax,[r14+0x30]
    cmp    rcx,rax
    je Ldf44
    mov    rax,QWORD PTR [r14+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Ldf44:
    mov    rcx,QWORD PTR [r14]
    lea    rax,[r14+0x10]
    cmp    rcx,rax
    je Ldf5d
    mov    rax,QWORD PTR [r14+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Ldf5d:
    add    r14,0x68
    cmp    rdi,r14
    jne Ldf10
Ldf66:
    test   r13,r13
    je Ldf7e
    mov    rdx,QWORD PTR [rsp+0x90]
    mov    rcx,r13
    sub    rdx,r13
    call start_of_game+927136  # operator delete
Ldf7e:
    lea    rdx,[rip+0xe2c2f]  # __data_end__+0x8bb4
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe29c9]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x117ec7],al  # C+0x4e0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rax,[rip+0xe2bfb]  # __data_end__+0x8bc8
    mov    rcx,rbx
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe2bde]  # __data_end__+0x8bbf
    lea    r8,[rip+0xe2975]  # __data_end__+0x895d
    call loadConfig_55a0
    mov    rdx,rbx
    mov    rcx,rsi
    call loadConfig_a710
    mov    r14,QWORD PTR [rip+0x117e01]  # C+0x460
    mov    rax,QWORD PTR [rip+0x117e0a]  # C+0x470
    pxor   xmm0,xmm0
    movdqu xmm4,XMMWORD PTR [rsp+0x80]
    mov    rdx,QWORD PTR [rsp+0x90]
    movups XMMWORD PTR [rsp+0x80],xmm0
    mov    rdi,QWORD PTR [rip+0x117dde]  # C+0x468
    mov    QWORD PTR [rsp+0x40],rax
    mov    r13,r14
    mov    QWORD PTR [rip+0x117dd7],rdx  # C+0x470
    mov    QWORD PTR [rsp+0x90],0x0
    movups XMMWORD PTR [rip+0x117db4],xmm4  # C+0x460
    cmp    r14,rdi
    je Le0af
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
Le058:
    mov    rcx,QWORD PTR [r13+0x40]
    lea    rax,[r13+0x50]
    cmp    rcx,rax
    je Le072
    mov    rax,QWORD PTR [r13+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le072:
    mov    rcx,QWORD PTR [r13+0x20]
    lea    rax,[r13+0x30]
    cmp    rcx,rax
    je Le08c
    mov    rax,QWORD PTR [r13+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le08c:
    mov    rcx,QWORD PTR [r13+0x0]
    lea    rax,[r13+0x10]
    cmp    rcx,rax
    je Le0a6
    mov    rax,QWORD PTR [r13+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le0a6:
    add    r13,0x68
    cmp    rdi,r13
    jne Le058
Le0af:
    test   r14,r14
    je Le0c4
    mov    rdx,QWORD PTR [rsp+0x40]
    mov    rcx,r14
    sub    rdx,r14
    call start_of_game+927136  # operator delete
Le0c4:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rax,QWORD PTR [rip+0x117d35]  # C+0x468
    cmp    QWORD PTR [rip+0x117d26],rax  # C+0x460
    je L11336
Le0e0:
    lea    rdx,[rip+0xe2be5]  # __data_end__+0x8ccc
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2867]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2bc
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x117d69],eax  # C+0x4e4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2ba7]  # __data_end__+0x8cd6
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe281f]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x140
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x117d25],eax  # C+0x4e8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2b6b]  # __data_end__+0x8ce2
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe27d7]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x50
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x117ce1],eax  # C+0x4ec
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2b2d]  # __data_end__+0x8cec
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe278f]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe40d6]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x117c99],xmm0  # C+0x4f0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2aef]  # __data_end__+0x8cfa
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2743]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe4016]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x117c51],xmm0  # C+0x4f4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2ab1]  # __data_end__+0x8d08
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe26f7]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe3fb2]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x117c09],xmm0  # C+0x4f8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2a76]  # __data_end__+0x8d19
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe26ab]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1b58
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x117bc5],eax  # C+0x4fc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2a40]  # __data_end__+0x8d2b
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe2663]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    pxor   xmm3,xmm3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x117b81],xmm0  # C+0x500
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2a08]  # __data_end__+0x8d3b
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe2a01]  # __data_end__+0x8d43
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x117b3a],al  # C+0x504
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe29cd]  # __data_end__+0x8d4b
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe3e6b]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x117af6],xmm0  # C+0x508
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe298a]  # __data_end__+0x8d50
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe3ebf]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x117ab2],xmm0  # C+0x50c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe22f1]  # __data_end__+0x86ff
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x117a72],eax  # C+0x510
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe22b4]  # __data_end__+0x8706
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x117a32],eax  # C+0x514
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2277]  # __data_end__+0x870d
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1179f2],eax  # C+0x518
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    r8,rdi
    mov    rcx,rbx
    lea    rax,[rip+0xe287c]  # __data_end__+0x8d61
    lea    r9,[rip+0xe286f]  # __data_end__+0x8d5b
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    mov    r13,QWORD PTR [rsp+0xd0]
    mov    r14,QWORD PTR [rsp+0xd8]
    mov    rdx,QWORD PTR [rip+0x11d173]  # __imp_tolower
    add    r14,r13
    cmp    r13,r14
    je Le546
    mov    QWORD PTR [rsp+0x38],rbx
    mov    rbx,r13
    mov    r13,rdx
Le520:
    movsx  ecx,BYTE PTR [rbx]
    add    rbx,0x1
    call   r13
    mov    BYTE PTR [rbx-0x1],al
    cmp    rbx,r14
    jne Le520
    cmp    QWORD PTR [rsp+0xd8],0x5
    mov    rbx,QWORD PTR [rsp+0x38]
    je L11311
Le546:
    lea    rdx,[rip+0xe281b]  # __data_end__+0x8d68
    mov    rcx,rbx
    call start_of_game+916176  # bool std::operator==<char, std::char_traits<char>, std::allocato
    movzx  eax,al
    add    eax,0x1
Le55b:
    mov    rcx,rbx
    mov    DWORD PTR [rip+0x117958],eax  # C+0x51c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2806]  # __data_end__+0x8d76
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x117920],al  # C+0x520
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe27cb]  # __data_end__+0x8d7f
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1178e0],al  # C+0x521
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2796]  # __data_end__+0x8d8b
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe3a9c]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11789b],xmm0  # C+0x524
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2759]  # __data_end__+0x8d96
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x117855],al  # C+0x522
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe2728]  # __data_end__+0x8da9
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x43
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x117817],eax  # C+0x528
    lea    rdi,[rip+0x117930]  # C+0x648
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movss  xmm7,DWORD PTR [rip+0xe3beb]  # loadConfig
    mov    QWORD PTR [rsp+0x40],0x0
    movss  xmm6,DWORD PTR [rip+0xe3bde]  # loadConfig
    xchg   ax,ax
Le6e0:
    mov    r14,QWORD PTR [rsp+0x40]
    mov    r13,QWORD PTR [rsp+0x30]
    mov    edx,0x10
    lea    r8,[rip+0xe1cca]  # __data_end__+0x83c0
    lea    r9d,[r14+0x1]
    mov    rcx,r13
    call snprintf_1390
    lea    rax,[rip+0xe3977]  # loadConfig
    mov    rdx,QWORD PTR [rsp+0x60]
    mov    r8,r13
    mov    rcx,rbx
    mov    rax,QWORD PTR [rax+r14*8]
    lea    r9,[rip+0xe2696]  # __data_end__+0x8db5
    mov    QWORD PTR [rsp+0x38],rdx
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    lea    rcx,[rdi-0x118]
    mov    rdx,rbx
    call L1c70
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Le75b
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le75b:
    mov    rax,QWORD PTR [rsp+0x40]
    mov    r13d,0x1
    cmp    rax,0x3
    je Le779
    xor    r13d,r13d
    cmp    eax,0x4
    sete   r13b
    add    r13d,r13d
Le779:
    lea    rdx,[rip+0xe263a]  # __data_end__+0x8dba
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,r13d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xf8],eax
    cmp    rcx,r15
    je Le7ca
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le7ca:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Le7e8
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le7e8:
    lea    rdx,[rip+0xe1f10]  # __data_end__+0x86ff
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xff
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xf4],eax
    cmp    rcx,r15
    je Le83c
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le83c:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Le85a
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le85a:
    lea    rdx,[rip+0xe1ea5]  # __data_end__+0x8706
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x28
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xf0],eax
    cmp    rcx,r15
    je Le8ae
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le8ae:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Le8cc
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le8cc:
    lea    rdx,[rip+0xe1e3a]  # __data_end__+0x870d
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x14
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xec],eax
    cmp    rcx,r15
    je Le920
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le920:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Le93e
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le93e:
    lea    rdx,[rip+0xe247a]  # __data_end__+0x8dbf
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xe8],eax
    cmp    rcx,r15
    je Le992
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le992:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Le9b0
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Le9b0:
    lea    rdx,[rip+0xe240f]  # __data_end__+0x8dc6
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movups xmm3,xmm7
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi-0xe4],xmm0
    cmp    rcx,r15
    je Lea03
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lea03:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lea21
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lea21:
    lea    rdx,[rip+0xe1c4e]  # __data_end__+0x8676
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movups xmm3,xmm6
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi-0xe0],xmm0
    cmp    rcx,r15
    je Lea74
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lea74:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lea92
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lea92:
    lea    rdx,[rip+0xe2334]  # __data_end__+0x8dcd
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movups xmm3,xmm6
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi-0xdc],xmm0
    cmp    rcx,r15
    je Leae5
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Leae5:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Leb03
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Leb03:
    lea    rdx,[rip+0xe22d6]  # __data_end__+0x8de0
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe3799]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi-0xd8],xmm0
    cmp    rcx,r15
    je Leb5b
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Leb5b:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Leb79
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Leb79:
    lea    rdx,[rip+0xe2277]  # __data_end__+0x8df7
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    pxor   xmm3,xmm3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi-0xd4],xmm0
    cmp    rcx,r15
    je Lebcd
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lebcd:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lebeb
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lebeb:
    lea    rdx,[rip+0xe220f]  # __data_end__+0x8e01
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xc
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xd0],eax
    cmp    rcx,r15
    je Lec3f
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lec3f:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lec5d
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lec5d:
    lea    rdx,[rip+0xe21ab]  # __data_end__+0x8e0f
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x15e
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xcc],eax
    cmp    rcx,r15
    je Lecb1
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lecb1:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Leccf
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Leccf:
    lea    rdx,[rip+0xe214d]  # __data_end__+0x8e23
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x140
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xc8],eax
    cmp    rcx,r15
    je Led23
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Led23:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Led41
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Led41:
    lea    rdx,[rip+0xe20e3]  # __data_end__+0x8e2b
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi-0xc4],al
    cmp    rcx,r15
    je Led92
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Led92:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Ledb0
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Ledb0:
    lea    rdx,[rip+0xe207f]  # __data_end__+0x8e36
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2bc
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0xc0],eax
    cmp    rcx,r15
    je Lee04
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lee04:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lee22
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lee22:
    lea    rax,[rip+0xe1878]  # __data_end__+0x86a1
    mov    r8,QWORD PTR [rsp+0x30]
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe1855]  # __data_end__+0x8697
    call loadConfig_55a0
    lea    rcx,[rdi-0xb8]
    mov    rdx,rbx
    call L1c70
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lee74
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lee74:
    lea    rax,[rip+0xe1fca]  # __data_end__+0x8e45
    mov    r8,QWORD PTR [rsp+0x30]
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe1812]  # __data_end__+0x86a6
    call loadConfig_55a0
    lea    rcx,[rdi-0x98]
    mov    rdx,rbx
    call L1c70
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Leec6
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Leec6:
    lea    rdx,[rip+0xe1f86]  # __data_end__+0x8e53
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe33da]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi-0x78],xmm0
    cmp    rcx,r15
    je Lef1b
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lef1b:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lef39
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lef39:
    lea    r13,[rip+0xd9642]  # __data_end__+0x582
    mov    r8,QWORD PTR [rsp+0x30]
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x20],r13
    lea    r9,[rip+0xe1887]  # __data_end__+0x87e0
    call loadConfig_55a0
    lea    rcx,[rdi-0x70]
    mov    rdx,rbx
    call L1c70
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lef88
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lef88:
    lea    rdx,[rip+0xe1ece]  # __data_end__+0x8e5d
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe31fc]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi-0x50],xmm0
    cmp    rcx,r15
    je Lefdd
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lefdd:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Leffb
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Leffb:
    lea    rdx,[rip+0xe1e67]  # __data_end__+0x8e69
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0x4c],eax
    cmp    rcx,r15
    je Lf049
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf049:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf067
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf067:
    lea    rax,[rip+0xe1e0d]  # __data_end__+0x8e7b
    mov    r8,QWORD PTR [rsp+0x30]
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe1ded]  # __data_end__+0x8e74
    call loadConfig_55a0
    lea    rcx,[rdi-0x48]
    mov    rdx,rbx
    call L1c70
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf0b6
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf0b6:
    movabs rcx,0xd24d37cc275948cc
    mov    r14,QWORD PTR [rdi-0x48]
    call   QWORD PTR [rip+0x117b36]  # nativeInit
    mov    rcx,r14
    call   QWORD PTR [rip+0x117b25]  # nativePush64
    call   QWORD PTR [rip+0x117b17]  # nativeCall
    mov    eax,DWORD PTR [rax]
    lea    rdx,[rip+0xe1dac]  # __data_end__+0x8e8e
    mov    rcx,rbx
    mov    DWORD PTR [rdi-0x28],eax
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi-0x24],eax
    cmp    rcx,r15
    je Lf12c
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf12c:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf14a
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf14a:
    mov    QWORD PTR [rsp+0x20],r13
    mov    r8,QWORD PTR [rsp+0x30]
    mov    rcx,rbx
    lea    r9,[rip+0xe1d3d]  # __data_end__+0x8e9b
    mov    rdx,QWORD PTR [rsp+0x38]
    call loadConfig_55a0
    lea    rcx,[rdi-0x20]
    mov    rdx,rbx
    call L1c70
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf192
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf192:
    mov    QWORD PTR [rsp+0x20],r13
    mov    r8,QWORD PTR [rsp+0x30]
    mov    rcx,rbx
    lea    r9,[rip+0xe1cff]  # __data_end__+0x8ea5
    mov    rdx,QWORD PTR [rsp+0x38]
    call loadConfig_55a0
    mov    rcx,rdi
    mov    rdx,rbx
    call L1c70
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf1d9
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf1d9:
    xor    eax,eax
    cmp    QWORD PTR [rdi-0x18],0x0
    jne L11258
Lf1e6:
    cmp    QWORD PTR [rdi+0x8],0x0
    mov    DWORD PTR [rdi+0x20],eax
    je L11210
    movabs rcx,0xd24d37cc275948cc
    mov    r13,QWORD PTR [rdi]
    call   QWORD PTR [rip+0x1179f9]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x1179e8]  # nativePush64
    call   QWORD PTR [rip+0x1179da]  # nativeCall
    mov    eax,DWORD PTR [rax]
Lf218:
    mov    DWORD PTR [rdi+0x24],eax
    lea    rdx,[rip+0xe1c8e]  # __data_end__+0x8eb0
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2ea5]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x28],xmm0
    cmp    rcx,r15
    je Lf270
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf270:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf28e
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf28e:
    lea    rdx,[rip+0xe1c26]  # __data_end__+0x8ebb
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2e7e]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x2c],xmm0
    cmp    rcx,r15
    je Lf2e3
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf2e3:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf301
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf301:
    lea    rdx,[rip+0xe1bbe]  # __data_end__+0x8ec6
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xc
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi+0x30],eax
    cmp    rcx,r15
    je Lf352
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf352:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf370
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf370:
    mov    eax,DWORD PTR [rdi+0x30]
    cmp    eax,0x2
    jg L111f8
    mov    DWORD PTR [rdi+0x30],0x3
Lf383:
    lea    rdx,[rip+0xe1b43]  # __data_end__+0x8ecd
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2d39]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x48],xmm0
    cmp    rcx,r15
    je Lf3d8
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf3d8:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf3f6
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf3f6:
    lea    rdx,[rip+0xe1ada]  # __data_end__+0x8ed7
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x34],al
    cmp    rcx,r15
    je Lf447
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf447:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf465
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf465:
    lea    rdx,[rip+0xe1a70]  # __data_end__+0x8edc
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2da3]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x38],xmm0
    cmp    rcx,r15
    je Lf4ba
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf4ba:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf4d8
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf4d8:
    movss  xmm0,DWORD PTR [rip+0xe2dd0]  # loadConfig
    comiss xmm0,DWORD PTR [rdi+0x38]
    jbe Lf4eb
    movss  DWORD PTR [rdi+0x38],xmm0
Lf4eb:
    lea    rdx,[rip+0xe19f3]  # __data_end__+0x8ee5
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2db9]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x3c],xmm0
    cmp    rcx,r15
    je Lf540
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf540:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf55e
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf55e:
    lea    rdx,[rip+0xe198a]  # __data_end__+0x8eef
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi+0x40],eax
    cmp    rcx,r15
    je Lf5af
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf5af:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf5cd
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf5cd:
    lea    rdx,[rip+0xe1925]  # __data_end__+0x8ef9
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2cdb]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x4c],xmm0
    cmp    rcx,r15
    je Lf622
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf622:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf640
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf640:
    lea    rdx,[rip+0xe18c0]  # __data_end__+0x8f07
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2c6c]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x50],xmm0
    cmp    rcx,r15
    je Lf695
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf695:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf6b3
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf6b3:
    lea    rdx,[rip+0xe1858]  # __data_end__+0x8f12
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x54],al
    cmp    rcx,r15
    je Lf704
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf704:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf722
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf722:
    lea    rdx,[rip+0xe17f2]  # __data_end__+0x8f1b
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    pxor   xmm3,xmm3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x58],xmm0
    cmp    rcx,r15
    je Lf773
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf773:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf791
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf791:
    lea    rdx,[rip+0xe1794]  # __data_end__+0x8f2c
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe29cb]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x5c],xmm0
    cmp    rcx,r15
    je Lf7e6
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf7e6:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf804
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf804:
    lea    rdx,[rip+0xe1731]  # __data_end__+0x8f3c
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    pxor   xmm3,xmm3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x60],xmm0
    cmp    rcx,r15
    je Lf855
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf855:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf873
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf873:
    lea    rax,[rip+0xe16d9]  # __data_end__+0x8f53
    mov    r8,QWORD PTR [rsp+0x30]
    mov    rdx,QWORD PTR [rsp+0x38]
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0x20],rax
    lea    r9,[rip+0xe16b9]  # __data_end__+0x8f4c
    call loadConfig_55a0
    mov    r13,QWORD PTR [rsp+0xd0]
    mov    r14,QWORD PTR [rsp+0xd8]
    add    r14,r13
    cmp    r13,r14
    je Lf920
    mov    rdx,QWORD PTR [rip+0x11bdc9]  # __imp_tolower
    mov    QWORD PTR [rsp+0x48],rbx
    mov    rbx,r13
    mov    r13,rdx
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
Lf8c8:
    movsx  ecx,BYTE PTR [rbx]
    add    rbx,0x1
    call   r13
    mov    BYTE PTR [rbx-0x1],al
    cmp    r14,rbx
    jne Lf8c8
    mov    rax,QWORD PTR [rsp+0xd8]
    mov    rbx,QWORD PTR [rsp+0x48]
    mov    r14,QWORD PTR [rsp+0xd0]
    cmp    rax,0x5
    je L11230
    cmp    rax,0xa
    jne L11288
    movabs rax,0x6172656e69636e69
    cmp    QWORD PTR [r14],rax
    je L11357
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
Lf920:
    lea    rdx,[rip+0xe164c]  # __data_end__+0x8f73
    mov    rcx,rbx
    call start_of_game+916176  # bool std::operator==<char, std::char_traits<char>, std::allocato
    mov    edx,eax
    mov    eax,0x4
    test   dl,dl
    je L112ba
Lf93e:
    mov    DWORD PTR [rdi+0x64],eax
    cmp    r14,r12
    je Lf95a
    mov    rax,QWORD PTR [rsp+0xe0]
    mov    rcx,r14
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf95a:
    lea    rdx,[rip+0xe162f]  # __data_end__+0x8f90
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe2836]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x68],xmm0
    cmp    rcx,r15
    je Lf9af
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf9af:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lf9cd
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lf9cd:
    lea    rdx,[rip+0xe15c7]  # __data_end__+0x8f9b
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi+0x6c],eax
    cmp    rcx,r15
    je Lfa1e
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfa1e:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfa3c
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfa3c:
    lea    rdx,[rip+0xe1565]  # __data_end__+0x8fa8
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe264c]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x70],xmm0
    cmp    rcx,r15
    je Lfa91
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfa91:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfaaf
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfaaf:
    lea    rdx,[rip+0xe1504]  # __data_end__+0x8fba
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x74],al
    cmp    rcx,r15
    je Lfb00
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfb00:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfb1e
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfb1e:
    lea    rdx,[rip+0xe14a3]  # __data_end__+0x8fc8
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x75],al
    cmp    rcx,r15
    je Lfb6f
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfb6f:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfb8d
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfb8d:
    lea    rdx,[rip+0xe1443]  # __data_end__+0x8fd7
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x76],al
    cmp    rcx,r15
    je Lfbdb
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfbdb:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfbf9
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfbf9:
    lea    rdx,[rip+0xe13e6]  # __data_end__+0x8fe6
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    pxor   xmm3,xmm3
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x78],xmm0
    cmp    rcx,r15
    je Lfc4a
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfc4a:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfc68
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfc68:
    lea    r13,[rip+0xe1381]  # __data_end__+0x8ff0
    mov    rcx,rbx
    mov    rdx,r13
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x3a98
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi+0x7c],eax
    cmp    rcx,r15
    je Lfcbc
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfcbc:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfcda
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfcda:
    lea    rdx,[rip+0xe131d]  # __data_end__+0x8ffe
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x80],al
    cmp    rcx,r15
    je Lfd2b
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfd2b:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfd49
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfd49:
    lea    rdx,[rip+0xe12be]  # __data_end__+0x900e
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x81],al
    cmp    rcx,r15
    je Lfd9a
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfd9a:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfdb8
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfdb8:
    lea    rdx,[rip+0xe125b]  # __data_end__+0x901a
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x5dc
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi+0x84],eax
    cmp    rcx,r15
    je Lfe0c
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfe0c:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfe2a
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfe2a:
    lea    rdx,[rip+0xe11f4]  # __data_end__+0x9025
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2bc
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    DWORD PTR [rdi+0x88],eax
    cmp    rcx,r15
    je Lfe7e
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfe7e:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfe9c
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfe9c:
    lea    rdx,[rip+0xe1190]  # __data_end__+0x9033
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x8c],al
    cmp    rcx,r15
    je Lfef0
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfef0:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lff0e
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lff0e:
    lea    rdx,[rip+0xe112b]  # __data_end__+0x9040
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe21fe]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,QWORD PTR [rsp+0x80]
    movss  DWORD PTR [rdi+0x90],xmm0
    cmp    rcx,r15
    je Lff66
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lff66:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lff84
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lff84:
    lea    rdx,[rip+0xe10c0]  # __data_end__+0x904b
    mov    rcx,rbx
    call L1e90
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    BYTE PTR [rdi+0x94],al
    cmp    rcx,r15
    je Lffd5
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lffd5:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lfff3
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
Lfff3:
    mov    eax,DWORD PTR [rdi-0xe8]
    test   eax,eax
    jle L11220
    cmp    eax,0x18
    jle L10010
    mov    DWORD PTR [rdi-0xe8],0x18
L10010:
    add    QWORD PTR [rsp+0x40],0x1
    mov    rax,QWORD PTR [rsp+0x40]
    add    rdi,0x1b0
    cmp    rax,0x5
    jne Le6e0
    lea    rdx,[rip+0xe1023]  # __data_end__+0x9056
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe101c]  # __data_end__+0x905e
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    sub    eax,0x1
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1166d6],eax  # C+0xda0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    DWORD PTR [rip+0x1166c2],0x4  # C+0xda0
    jbe L1008a
    mov    DWORD PTR [rip+0x1166b6],0x0  # C+0xda0
L1008a:
    lea    rax,[rip+0xe0fe0]  # __data_end__+0x9071
    mov    r15,QWORD PTR [rsp+0x38]
    mov    rcx,rbx
    lea    r9,[rip+0xe0fc5]  # __data_end__+0x9065
    mov    QWORD PTR [rsp+0x20],rax
    lea    r8,[rip+0xe0fb2]  # __data_end__+0x905e
    mov    rdx,r15
    call loadConfig_55a0
    mov    rdx,rbx
    lea    rcx,[rip+0x11668a]  # C+0xda8
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0fac]  # __data_end__+0x907e
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe02e7]  # __data_end__+0x83c8
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe21a3]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11665e],xmm0  # C+0xdc8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0f69]  # __data_end__+0x9087
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe029b]  # __data_end__+0x83c8
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe20fb]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x116616],xmm0  # C+0xdcc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0f24]  # __data_end__+0x908e
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe024f]  # __data_end__+0x83c8
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe211b]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1165ce],xmm0  # C+0xdd0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0689]  # __data_end__+0x883f
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe020d]  # __data_end__+0x83d2
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe20ff]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x116586],xmm0  # C+0xdd4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0e96]  # __data_end__+0x9098
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe01c1]  # __data_end__+0x83d2
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x116545],eax  # C+0xdd8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0e5b]  # __data_end__+0x90a2
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe017c]  # __data_end__+0x83d2
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x116501],al  # C+0xddc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0e29]  # __data_end__+0x90b8
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe0141]  # __data_end__+0x83df
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x578
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1164bd],eax  # C+0xde0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0de8]  # __data_end__+0x90bf
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe00f9]  # __data_end__+0x83df
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1f82]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x116475],xmm0  # C+0xde4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0da6]  # __data_end__+0x90c9
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe00ad]  # __data_end__+0x83df
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1f32]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11642d],xmm0  # C+0xde8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0d64]  # __data_end__+0x90d3
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe0061]  # __data_end__+0x83df
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1eb6]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1163e5],xmm0  # C+0xdec
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0d25]  # __data_end__+0x90e0
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xe0015]  # __data_end__+0x83df
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1eca]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x11639d],xmm0  # C+0xdf0
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0ce5]  # __data_end__+0x90ec
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdffc9]  # __data_end__+0x83df
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x3e8
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x116359],eax  # C+0xdf4
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0ca4]  # __data_end__+0x90f3
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdff81]  # __data_end__+0x83df
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1db2]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x116311],xmm0  # C+0xdf8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe03a4]  # __data_end__+0x883f
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdff3f]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1c2a]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1162c9],xmm0  # C+0xdfc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe037b]  # __data_end__+0x8862
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfef3]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1d1e]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x116281],xmm0  # C+0xe00
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,r13
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfeab]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x4e20
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x116241],eax  # C+0xe04
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe088a]  # __data_end__+0x8e01
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfe63]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x13
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1161fd],eax  # C+0xe08
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe089e]  # __data_end__+0x8e5d
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfe1b]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1b4e]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x1161b5],xmm0  # C+0xe0c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0af2]  # __data_end__+0x90fd
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfdcf]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x1161a5],al  # C+0xe44
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0ab3]  # __data_end__+0x9106
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfd87]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x11615e],al  # C+0xe45
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0a7b]  # __data_end__+0x9116
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfd3f]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x116117],al  # C+0xe46
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0a3a]  # __data_end__+0x911d
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfcf7]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x7d0
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x1160d1],eax  # C+0xe48
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe09fc]  # __data_end__+0x9127
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdfcaf]  # __data_end__+0x83e9
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1b8e]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x116089],xmm0  # C+0xe4c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe05c4]  # __data_end__+0x8d3b
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe09af]  # __data_end__+0x9135
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x116002],al  # C+0xe10
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xdfc90]  # __data_end__+0x8452
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x115fc0],al  # C+0xe12
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0939]  # __data_end__+0x913f
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1770
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115f7e],eax  # C+0xe14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0903]  # __data_end__+0x914d
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xfa0
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115f3e],eax  # C+0xe18
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe08cd]  # __data_end__+0x915b
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x2ee0
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115efe],eax  # C+0xe1c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0895]  # __data_end__+0x9167
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x61a8
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115ebe],eax  # C+0xe20
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe085e]  # __data_end__+0x9174
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x9c4
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115e7e],eax  # C+0xe24
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0825]  # __data_end__+0x917f
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xbb8
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115e3e],eax  # C+0xe28
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe07ec]  # __data_end__+0x918a
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x3a98
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115dfe],eax  # C+0xe2c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe07b5]  # __data_end__+0x9197
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    xor    r9d,r9d
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115dc1],eax  # C+0xe30
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0318]  # __data_end__+0x8d3b
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe0771]  # __data_end__+0x91a3
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x115d57],al  # C+0xe11
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe073e]  # __data_end__+0x91ac
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1388
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115d36],eax  # C+0xe34
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0705]  # __data_end__+0x91b7
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xfa0
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115cf6],eax  # C+0xe38
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe06d1]  # __data_end__+0x91c7
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1770
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115cb6],eax  # C+0xe3c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0699]  # __data_end__+0x91d3
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xdac
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x115c76],eax  # C+0xe40
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe01bd]  # __data_end__+0x8d3b
    mov    rcx,rbx
    call L1e90
    lea    rdi,[rip+0xe0657]  # __data_end__+0x91e4
    mov    rcx,rsi
    mov    rdx,rdi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x115fe3],al  # C+0x11f8
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0621]  # __data_end__+0x91ea
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe15a0]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x115f9f],xmm0  # C+0x11fc
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe05e6]  # __data_end__+0x91f7
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe14ec]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x115f5b],xmm0  # C+0x1200
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe05ab]  # __data_end__+0x9204
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe1654]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x115f17],xmm0  # C+0x1204
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe056e]  # __data_end__+0x920f
    mov    rcx,rbx
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe13f0]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x115ed3],xmm0  # C+0x1208
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,rdi
    mov    rdx,r15
    mov    rcx,rbx
    lea    rax,[rip+0xe0531]  # __data_end__+0x9223
    lea    r9,[rip+0xe0523]  # __data_end__+0x921c
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_55a0
    mov    rdx,rbx
    lea    r13,[rsp+0x60]
    lea    r12,[rsp+0x68]
    lea    rcx,[rip+0x115e99]  # C+0x1210
    call L1c70
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe04fc]  # __data_end__+0x9230
    mov    DWORD PTR [rsp+0x28],0x0
    lea    r9,[rip+0xdf620]  # __data_end__+0x8363
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a99]  # C+0xe50
    lea    rdi,[rsp+0xf0]
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe04ec]  # __data_end__+0x9270
    mov    DWORD PTR [rsp+0x28],0x1
    lea    r9,[rip+0xdfabe]  # __data_end__+0x8851
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0xe98
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe04d4]  # __data_end__+0x92a0
    mov    DWORD PTR [rsp+0x28],0x1
    lea    r9,[rip+0xe04b8]  # __data_end__+0x9293
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0xee0
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe04c4]  # __data_end__+0x92d8
    mov    DWORD PTR [rsp+0x28],0x1
    lea    r9,[rip+0xdf4fd]  # __data_end__+0x8320
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0xf28
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe04b4]  # __data_end__+0x9310
    mov    DWORD PTR [rsp+0x28],0x0
    lea    r9,[rip+0xdf4d7]  # __data_end__+0x8342
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0xf70
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe04ac]  # __data_end__+0x9350
    mov    DWORD PTR [rsp+0x28],0x0
    lea    r9,[rip+0xe0493]  # __data_end__+0x9346
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0xfb8
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe048c]  # __data_end__+0x9378
    mov    DWORD PTR [rsp+0x28],0x0
    lea    r9,[rip+0xe0474]  # __data_end__+0x936f
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0x1000
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe046c]  # __data_end__+0x93a0
    mov    DWORD PTR [rsp+0x28],0x0
    lea    r9,[rip+0xdf6a4]  # __data_end__+0x85e7
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0x1048
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe044c]  # __data_end__+0x93c8
    mov    DWORD PTR [rsp+0x28],0x0
    lea    r9,[rip+0xdf8c1]  # __data_end__+0x884c
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0x1090
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe0430]  # __data_end__+0x93f4
    mov    DWORD PTR [rsp+0x28],0x31
    lea    r9,[rip+0xe0417]  # __data_end__+0x93ea
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0x10d8
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe0410]  # __data_end__+0x941c
    mov    DWORD PTR [rsp+0x28],0x31
    lea    r9,[rip+0xe03f7]  # __data_end__+0x9412
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0x1120
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe03ef]  # __data_end__+0x9443
    mov    DWORD PTR [rsp+0x28],0x31
    lea    r9,[rip+0xe03d7]  # __data_end__+0x943a
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0x1168
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r8,r13
    mov    rdx,r12
    mov    rcx,rbx
    lea    rax,[rip+0xe03cc]  # __data_end__+0x9468
    mov    DWORD PTR [rsp+0x28],0x0
    lea    r9,[rip+0xe03b5]  # __data_end__+0x9460
    mov    QWORD PTR [rsp+0x20],rax
    call loadConfig_a000
    mov    rdx,rbx
    lea    rcx,[rip+0x115a91]  # C+0x11b0
    call L2fd0
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe03b7]  # __data_end__+0x9492
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdf873]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0x1
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281312  # Ini::getB
    mov    rcx,rsi
    mov    BYTE PTR [rip+0x114cb5],al  # C+0x424
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe037e]  # __data_end__+0x94a1
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdf82b]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xe10e2]  # loadConfig
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+281856  # Ini::getF
    mov    rcx,rsi
    movss  DWORD PTR [rip+0x114c6d],xmm0  # C+0x428
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xe0346]  # __data_end__+0x94b5
    mov    rcx,rbx
    call L1e90
    lea    rdx,[rip+0xdf7df]  # __data_end__+0x895d
    mov    rcx,rsi
    call L1e90
    mov    r9d,0xc8
    mov    r8,rbx
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+282048  # Ini::getI
    mov    rcx,rsi
    mov    DWORD PTR [rip+0x114c29],eax  # C+0x42c
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,QWORD PTR [rip+0x1147c9]  # g_iniPath
    lea    rcx,[rip+0xe0306]  # __data_end__+0x94c4
    call LOG_13b0
    mov    rcx,QWORD PTR [rsp+0xb0]
    call L47d0
    nop
    movups xmm6,XMMWORD PTR [rsp+0x140]
    movups xmm7,XMMWORD PTR [rsp+0x150]
    add    rsp,0x168
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    nop    DWORD PTR [rax]
L111f8:
    cmp    eax,0x18
    jle Lf383
    mov    DWORD PTR [rdi+0x30],0x18
    jmp Lf383
    nop    DWORD PTR [rax]
L11210:
    xor    eax,eax
    jmp Lf218
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L11220:
    mov    DWORD PTR [rdi-0xe8],0x1
    jmp L10010
    nop
L11230:
    cmp    DWORD PTR [r14],0x69616863
    jne Lf920
    cmp    BYTE PTR [r14+0x4],0x6e
    mov    eax,0x1
    jne Lf920
    jmp Lf93e
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L11258:
    movabs rcx,0xd24d37cc275948cc
    mov    r13,QWORD PTR [rdi-0x20]
    call   QWORD PTR [rip+0x115994]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x115983]  # nativePush64
    call   QWORD PTR [rip+0x115975]  # nativeCall
    mov    eax,DWORD PTR [rax]
    jmp Lf1e6
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L11288:
    cmp    rax,0x9
    jne Lf920
    movabs rax,0x7669736f6c707865
    cmp    QWORD PTR [r14],rax
    jne Lf920
    cmp    BYTE PTR [r14+0x8],0x65
    mov    eax,0x3
    jne Lf920
    jmp Lf93e
L112ba:
    lea    rdx,[rip+0xdfcb9]  # __data_end__+0x8f7a
    mov    rcx,rbx
    call start_of_game+916176  # bool std::operator==<char, std::char_traits<char>, std::allocato
    mov    edx,eax
    mov    eax,0x5
    test   dl,dl
    jne Lf93e
    lea    rdx,[rip+0xdfca8]  # __data_end__+0x8f87
    mov    rcx,rbx
    call start_of_game+916176  # bool std::operator==<char, std::char_traits<char>, std::allocato
    mov    edx,eax
    mov    eax,0x6
    test   dl,dl
    jne Lf93e
    lea    rdx,[rip+0xdfc8e]  # __data_end__+0x8f8b
    mov    rcx,rbx
    call start_of_game+916176  # bool std::operator==<char, std::char_traits<char>, std::allocato
    neg    al
    sbb    eax,eax
    and    eax,0x7
    jmp Lf93e
L11311:
    mov    rax,QWORD PTR [rsp+0xd0]
    cmp    DWORD PTR [rax],0x736f7263
    jne Le546
    cmp    BYTE PTR [rax+0x4],0x73
    jne Le546
    xor    eax,eax
    jmp Le55b
L11336:
    mov    BYTE PTR [rip+0x114b43],0x0  # C+0x4e0
    jmp Le0e0
L11342:
    lea    rdx,[rip+0x114a87]  # C+0x430
    lea    rcx,[rdx+0x18]
    call L5950
    jmp Lde6c
L11357:
    cmp    WORD PTR [r14+0x8],0x6574
    mov    eax,0x2
    jne Lf920
    jmp Lf93e
L1136e:
    mov    ecx,0xd
    xor    eax,eax
    mov    rdi,rbx
    rep stos QWORD PTR es:[rdi],rax
    lea    rdx,[rip+0xdf766]  # __data_end__+0x8ae8
    mov    rcx,rbx
    mov    BYTE PTR [rsp+0x130],0x1
    call L1e90
    lea    rdi,[rsp+0xf0]
    lea    rdx,[rip+0xdf767]  # __data_end__+0x8b08
    mov    rcx,rdi
    call L1e90
    lea    rcx,[rsp+0x110]
    lea    rdx,[rip+0xdf770]  # __data_end__+0x8b28
    call L1e90
    mov    rdx,rbx
    lea    rcx,[rip+0x114a09]  # C+0x430
    call La3b0
    mov    rcx,QWORD PTR [rsp+0x110]
    lea    rax,[rsp+0x120]
    cmp    rcx,rax
    je L113f2
    mov    rax,QWORD PTR [rsp+0x120]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L113f2:
    mov    rcx,QWORD PTR [rsp+0xf0]
    lea    rax,[rsp+0x100]
    cmp    rcx,rax
    je L11418
    mov    rax,QWORD PTR [rsp+0x100]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L11418:
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r12
    je Lde58
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    jmp Lde58
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1144d:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1144d
    mov    rsi,rax
L1145f:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L11467:
    mov    rcx,QWORD PTR [rsp+0xb0]
    call L47d0
    mov    rcx,rsi
    call start_of_game+207584  # _Unwind_Resume
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1148a:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L1145f
    mov    rsi,rax
    jmp L1148a
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L114b7:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L114b7
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L114d4:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L114d4
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L114f1:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L114f1
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11511:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11511
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11531:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11531
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11551:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11551
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11571:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11571
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11591:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L115ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L115ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L115cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L115cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L115ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L115ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1160c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1160c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1162c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1162c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1164c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1164c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1166c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1166c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1168c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1168c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L116ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L116ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L116cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L116cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L116ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L116ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1170c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1170c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1172c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1172c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1174c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1174c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1176c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1176c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1178c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1178c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L117ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L117ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L117cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L117cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L117ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L117ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1180c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1180c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1182c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1182c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1184c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1184c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1186c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1186c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1188c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1188c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L118ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L118ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L118cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L118cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L118ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L118ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1190c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1190c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1192c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1192c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1194c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1194c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1196c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1196c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1198c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1198c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L119ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L119ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L119cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L119cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L119ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L119ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11a0c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11a0c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11a2c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11a2c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11a4c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11a4c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11a6c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11a6c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11a8c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11a8c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11aac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11aac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11acc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11acc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11aec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11aec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11b0c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11b0c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11b2c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11b2c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11b4c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11b4c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11b6c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11b6c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11b8c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11b8c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11bac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11bac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11bcc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11bcc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11bec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11bec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11c0c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11c0c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11c2c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11c2c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11c4c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11c4c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11c6c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11c6c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11c8c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11c8c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11cac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11cac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11ccc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11ccc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11cec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11cec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11d0c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11d0c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11d2c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11d2c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11d4c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11d4c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11d6c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11d6c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11d8c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11d8c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11dac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11dac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11dcc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11dcc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11dec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11dec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11e0c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11e0c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11e2c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11e2c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11e4c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11e4c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11e6c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11e6c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11e8c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11e8c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11eac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11eac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11ecc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11ecc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11eec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11eec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11f0c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11f0c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11f2c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11f2c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11f4c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11f4c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11f6c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11f6c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11f8c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11f8c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11fac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11fac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11fcc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11fcc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L11fec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11fec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1200c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1200c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1202c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1202c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1204c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1204c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1206c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1206c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1208c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1208c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L120ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L120ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L120cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L120cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L120ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L120ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1210c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1210c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1212c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1212c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1214c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1214c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1216c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1216c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1218c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1218c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L121ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L121ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L121cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L121cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L121ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L121ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1220c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1220c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1222c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1222c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1224c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1224c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1226c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1226c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1228c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1228c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L122ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L122ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L122cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L122cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L122ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L122ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1230c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1230c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1232c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1232c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1234c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1234c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1236c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1236c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1238c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1238c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L123ac:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L123ac
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L123cc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L123cc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L123ec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L123ec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1240c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1240c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1242c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1242c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1244c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12467:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12487:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12487
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L124a7:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L124a7
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L124c7:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L124c7
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L124e7:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L124e7
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12507:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12507
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12527:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12527
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12547:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12547
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12567:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12567
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12587:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12587
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L125a7:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
L125b7:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L125d2:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L125d2
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L125f2:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
L12602:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
L12612:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L12612
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1263d:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
L1264d:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12668:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12668
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12688:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12688
    mov    rsi,rax
L1269d:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L126b8:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L1269d
    mov    rsi,rax
    jmp L126b8
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L126e8:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L126e8
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12708:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12708
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12728:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12728
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12748:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12748
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12768:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12768
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12788:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12788
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L127a8:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L127a8
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L127c8:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L11591
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L127eb:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L127eb
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1280b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1280b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1282b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1282b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1284b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1284b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1286b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1286b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1288b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1288b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L128ab:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L128ab
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L128cb:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L128cb
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L128eb:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L128eb
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1290b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1290b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1292b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1292b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1294b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1294b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1296b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1296b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1298b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1298b
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L129ab:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L129ab
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L12602
    mov    rsi,rax
L129d3:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L129ee:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L129ee
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12a0e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12a0e
    mov    rsi,rax
L12a23:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12a3e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L12a23
    mov    rsi,rax
    jmp L12a3e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12a6e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12a6e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12a8e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12a8e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12aae:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12aae
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12ace:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12ace
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12aee:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12aee
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12b0e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12b0e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12b2e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12b2e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12b4e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12b4e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12b6e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12b6e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12b8e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12b8e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12bae:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12bae
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12bce:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12bce
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12bee:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12bee
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12c0e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12c0e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12c2e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12c2e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12c4e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12c4e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12c6e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12c6e
    mov    rsi,rax
L12c83:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12c9e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12c9e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12cbe:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12cbe
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12cde:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12cde
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12cfe:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12cfe
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12d1e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12d1e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12d3e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12d3e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12d5e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12d5e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12d7e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12d7e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12d9e:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12d9e
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12dbe:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12dbe
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12dde:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
L12dee:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
L12dfe:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L12dee
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12e29:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12e29
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12e49:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12e49
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12e69:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12e69
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12e89:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12e89
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12ea9:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12ea9
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12ec9:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12ec9
    mov    rsi,rax
    jmp L125a7
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12ef1:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12ef1
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12f11:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12f11
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12f31:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12f31
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12f51:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12f51
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12f71:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12f71
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12f91:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12f91
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12fb1:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12fb1
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L12dfe
    mov    rsi,rax
    jmp L127c8
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L12fec:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12fec
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1300c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1300c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1302c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1302c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1304c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1304c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1306c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1306c
    mov    rsi,rax
L13081:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1309c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1309c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L130bc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L130bc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L130dc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L130dc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L130fc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L130fc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1311c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1311c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1313c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1313c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1315c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1315c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1317c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1317c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1319c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1319c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L131bc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L131bc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L131dc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L131dc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L131fc:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L131fc
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1321c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1321c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1323c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1323c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1325c:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1325c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L12c83
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L1328f:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1328f
    mov    rsi,rax
L132a4:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L129d3
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L132a4
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L1264d
    mov    rcx,rbx
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rbx,rax
    mov    rcx,rsi
    call start_of_game+824592  # std::vector<Cfg::Pair, std::allocator<Cfg::Pair> >::~vector
    mov    rsi,rbx
    jmp L11467
    mov    rcx,rbx
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L12dde
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L125b7
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13343:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13343
    mov    rcx,rbx
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rcx,rbx
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L13081
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13396:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13396
    mov    rsi,rax
L133ab:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L133c6:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L133ab
    mov    rsi,rax
    jmp L133c6
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L133f6:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L133f6
    mov    rsi,rax
    jmp L1263d
    mov    rsi,rax
    jmp L125f2
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13426:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13426
    mov    rsi,rax
L1343b:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13456:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13456
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13476:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L1244c
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13499:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13499
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L134b9:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L134b9
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L134d9:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L134d9
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L134f9:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L134f9
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13519:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13519
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13539:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13539
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
L13559:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rsi,rax
    jmp L13559
    mov    rdi,rax
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rsi,rdi
    jmp L1343b
    mov    rsi,rax
    jmp L11467
    mov    rsi,rax
    jmp L13476
    mov    rcx,rbx
    mov    rsi,rax
    call start_of_game+258240  # Cfg::Pair::~Pair
    xor    eax,eax
L1359b:
    test   al,al
    je L11467
L135a3:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L11467
    mov    rcx,rdi
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    eax,0x1
    jmp L1359b
    mov    rsi,rax
    jmp L135a3
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
