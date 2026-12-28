
# RVA 005d60  DllMain
DllMain_5d60:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x1f8
    mov    rsi,rcx
    test   edx,edx
    je L65d0
    cmp    edx,0x1
    jne L65b4
    lea    rbx,[rsp+0xe0]
    lea    r12,[rsp+0x40]
    mov    r8d,0x104
    mov    rdx,rbx
    call   QWORD PTR [rip+0x12563d]  # __imp_GetModuleFileNameA
    mov    rdx,rbx
    mov    rcx,r12
    call L1e90
    mov    r8,0xffffffffffffffff
    mov    edx,0x2e
    mov    rcx,r12
    call start_of_game+334656  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    rax,0xffffffffffffffff
    je L6770
    mov    rcx,QWORD PTR [rsp+0x48]
    mov    rdx,QWORD PTR [rsp+0x40]
    lea    rdi,[rsp+0x60]
    lea    r15,[rsp+0x70]
    mov    QWORD PTR [rsp+0x38],rdi
    cmp    rax,rcx
    mov    QWORD PTR [rsp+0x60],r15
    cmova  rax,rcx
    mov    rcx,rdi
    lea    r8,[rdx+rax*1]
    call L14e0
L5dfd:
    mov    rbp,QWORD PTR [rsp+0x68]
    lea    rdi,[rsp+0xc0]
    lea    rbx,[rsp+0xd0]
    mov    QWORD PTR [rsp+0xc8],0x0
    mov    rcx,rdi
    mov    QWORD PTR [rsp+0xc0],rbx
    mov    r13,QWORD PTR [rsp+0x60]
    lea    rdx,[rbp+0x4]
    mov    BYTE PTR [rsp+0xd0],0x0
    call start_of_game+841424  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0xc8]
    cmp    rax,rbp
    jb L6c92
    mov    r8,rbp
    mov    rdx,r13
    mov    rcx,rdi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0xc8]
    cmp    rax,0x3
    jbe L6c9e
    mov    r8d,0x4
    lea    rdx,[rip+0xe232f]  # __data_end__+0x1c0
    mov    rcx,rdi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rax,QWORD PTR [rsp+0xc0]
    mov    rcx,QWORD PTR [rip+0x11fad8]  # g_iniPath
    mov    r8,QWORD PTR [rsp+0xc8]
    cmp    rax,rbx
    je L68c0
    movq   xmm0,r8
    lea    rdx,[rip+0x11facb]  # g_iniPath+0x10
    movhps xmm0,QWORD PTR [rsp+0xd0]
    cmp    rcx,rdx
    je L67f0
    mov    rdx,QWORD PTR [rip+0x11fab3]  # g_iniPath+0x10
    mov    QWORD PTR [rip+0x11fa9c],rax  # g_iniPath
    movups XMMWORD PTR [rip+0x11fa9d],xmm0  # g_iniPath+0x8
    test   rcx,rcx
    je L67fe
    mov    QWORD PTR [rsp+0xc0],rcx
    mov    QWORD PTR [rsp+0xd0],rdx
L5f04:
    mov    QWORD PTR [rsp+0xc8],0x0
    mov    BYTE PTR [rcx],0x0
    mov    rcx,QWORD PTR [rsp+0xc0]
    cmp    rcx,rbx
    je L5f31
    mov    rax,QWORD PTR [rsp+0xd0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5f31:
    mov    rbp,QWORD PTR [rsp+0x68]
    mov    rcx,rdi
    mov    QWORD PTR [rsp+0xc0],rbx
    mov    BYTE PTR [rsp+0xd0],0x0
    mov    r13,QWORD PTR [rsp+0x60]
    mov    QWORD PTR [rsp+0xc8],0x0
    lea    rdx,[rbp+0x4]
    call start_of_game+841424  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0xc8]
    cmp    rax,rbp
    jb L6c86
    mov    r8,rbp
    mov    rdx,r13
    mov    rcx,rdi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0xc8]
    cmp    rax,0x3
    jbe L6caa
    mov    r8d,0x4
    lea    rdx,[rip+0xe2210]  # __data_end__+0x1c5
    mov    rcx,rdi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rax,QWORD PTR [rsp+0xc0]
    mov    rcx,QWORD PTR [rip+0x11f994]  # g_logPath
    mov    r8,QWORD PTR [rsp+0xc8]
    cmp    rax,rbx
    je L6880
    movq   xmm0,r8
    lea    rdx,[rip+0x11f987]  # g_logPath+0x10
    movhps xmm0,QWORD PTR [rsp+0xd0]
    cmp    rcx,rdx
    je L6850
    mov    rdx,QWORD PTR [rip+0x11f96f]  # g_logPath+0x10
    mov    QWORD PTR [rip+0x11f958],rax  # g_logPath
    movups XMMWORD PTR [rip+0x11f959],xmm0  # g_logPath+0x8
    test   rcx,rcx
    je L685e
    mov    QWORD PTR [rsp+0xc0],rcx
    mov    QWORD PTR [rsp+0xd0],rdx
L6028:
    mov    QWORD PTR [rsp+0xc8],0x0
    mov    BYTE PTR [rcx],0x0
    mov    rcx,QWORD PTR [rsp+0xc0]
    cmp    rcx,rbx
    je L6055
    mov    rax,QWORD PTR [rsp+0xd0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L6055:
    mov    r9d,0x2
    mov    r8,0xffffffffffffffff
    lea    rdx,[rip+0xe2161]  # __data_end__+0x1ca
    mov    rcx,r12
    call start_of_game+331920  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    rax,0xffffffffffffffff
    je L67a0
    mov    rcx,QWORD PTR [rsp+0x48]
    lea    rdx,[rsp+0xb0]
    lea    r11,[rsp+0xa0]
    mov    QWORD PTR [rsp+0xa0],rdx
    mov    rdx,QWORD PTR [rsp+0x40]
    cmp    rax,rcx
    mov    QWORD PTR [rsp+0x30],r11
    cmova  rax,rcx
    mov    rcx,r11
    lea    r8,[rdx+rax*1]
    call L14e0
L60b5:
    mov    rbp,QWORD PTR [rsp+0xa8]
    mov    rcx,rdi
    mov    QWORD PTR [rsp+0xc0],rbx
    mov    BYTE PTR [rsp+0xd0],0x0
    mov    r13,QWORD PTR [rsp+0xa0]
    mov    QWORD PTR [rsp+0xc8],0x0
    lea    rdx,[rbp+0xd]
    call start_of_game+841424  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0xc8]
    cmp    rax,rbp
    jb L6cb6
    mov    r8,rbp
    mov    rdx,r13
    mov    rcx,rdi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0xc8]
    cmp    rax,0xc
    jbe L6c6e
    mov    r8d,0xd
    lea    rdx,[rip+0xe2090]  # __data_end__+0x1cf
    mov    rcx,rdi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rax,QWORD PTR [rsp+0xc0]
    mov    rcx,QWORD PTR [rip+0x11f7ea]  # g_sfxPath
    mov    r8,QWORD PTR [rsp+0xc8]
    cmp    rax,rbx
    je L6900
    movq   xmm0,r8
    lea    rdx,[rip+0x11f7dd]  # g_sfxPath+0x10
    movhps xmm0,QWORD PTR [rsp+0xd0]
    cmp    rcx,rdx
    je L6820
    mov    rdx,QWORD PTR [rip+0x11f7c5]  # g_sfxPath+0x10
    mov    QWORD PTR [rip+0x11f7ae],rax  # g_sfxPath
    movups XMMWORD PTR [rip+0x11f7af],xmm0  # g_sfxPath+0x8
    test   rcx,rcx
    je L682e
    mov    QWORD PTR [rsp+0xc0],rcx
    mov    QWORD PTR [rsp+0xd0],rdx
L61b2:
    mov    QWORD PTR [rsp+0xc8],0x0
    mov    BYTE PTR [rcx],0x0
    mov    rcx,QWORD PTR [rsp+0xc0]
    cmp    rcx,rbx
    je L61df
    mov    rax,QWORD PTR [rsp+0xd0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L61df:
    mov    rcx,QWORD PTR [rsp+0xa0]
    lea    r13,[rsp+0xb0]
    cmp    rcx,r13
    je L6205
    mov    rax,QWORD PTR [rsp+0xb0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L6205:
    mov    rcx,QWORD PTR [rip+0x11f754]  # g_logPath
    lea    rdx,[rip+0xe1fca]  # __data_end__+0x1dd
    call start_of_game+248984  # fopen
    lea    r14,[rip+0xe1ec5]  # __data_end__+0xe4
    mov    QWORD PTR [rip+0x11f61a],rax  # g_log
    mov    rcx,r14
    call   QWORD PTR [rip+0x1251b9]  # __imp_GetModuleHandleA
    mov    rbp,rax
    test   rax,rax
    je L67c8
L623b:
    mov    r14,QWORD PTR [rip+0x1251b6]  # __imp_GetProcAddress
    lea    rdx,[rip+0xe1f96]  # __data_end__+0x1df
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L63b0
    mov    QWORD PTR [rip+0x1209c9],rax  # scriptWait
L625f:
    lea    rdx,[rip+0xe1f92]  # __data_end__+0x1f8
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L693f
    mov    QWORD PTR [rip+0x1209a4],rax  # scriptRegister
L627c:
    lea    rdx,[rip+0xe1fa5]  # __data_end__+0x228
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6a98
    mov    QWORD PTR [rip+0x12097f],rax  # scriptUnregister
L6299:
    lea    rdx,[rip+0xe1fb8]  # __data_end__+0x258
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L696d
    mov    QWORD PTR [rip+0x12095a],rax  # keyboardHandlerRegister
L62b6:
    lea    rdx,[rip+0xe1fcb]  # __data_end__+0x288
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6b20
    mov    QWORD PTR [rip+0x120935],rax  # keyboardHandlerUnregister
L62d3:
    lea    rdx,[rip+0xe1fdd]  # __data_end__+0x2b7
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6b4e
    mov    QWORD PTR [rip+0x120910],rax  # nativeInit
L62f0:
    lea    rdx,[rip+0xe1fd5]  # __data_end__+0x2cc
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6b7c
    mov    QWORD PTR [rip+0x1208eb],rax  # nativePush64
L630d:
    lea    rdx,[rip+0xe1fcf]  # __data_end__+0x2e3
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6baa
    mov    QWORD PTR [rip+0x1208c6],rax  # nativeCall
L632a:
    lea    rdx,[rip+0xe1fcf]  # __data_end__+0x300
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6bd8
    mov    QWORD PTR [rip+0x1208a1],rax  # worldGetAllVehicles
L6347:
    lea    rdx,[rip+0xe1fd3]  # __data_end__+0x321
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6c06
    mov    QWORD PTR [rip+0x12087c],rax  # worldGetAllPeds
L6364:
    lea    rdx,[rip+0xe1fd5]  # __data_end__+0x340
    mov    rcx,rbp
    call   r14
    test   rax,rax
    je L6c40
    mov    QWORD PTR [rip+0x120857],rax  # worldGetAllObjects
L6381:
    lea    rcx,[rip+0xe1fd8]  # __data_end__+0x360
    call LOG_13b0
    lea    rcx,[rip+0xffffffffffffb07c]  # onKeyboard
    call   QWORD PTR [rip+0x120876]  # keyboardHandlerRegister
    lea    rdx,[rip+0x2287f]  # ScriptMain
    mov    rcx,rsi
    call   QWORD PTR [rip+0x120876]  # scriptRegister
    jmp L657f
    nop
L63b0:
    lea    rdx,[rip+0xe1de9]  # __data_end__+0x1a0
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe1ddc]  # __data_end__+0x1a0
    mov    QWORD PTR [rip+0x12085d],rax  # scriptWait
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    jne L625f
L63d9:
    mov    r14,QWORD PTR [rsp+0x28]
    lea    rcx,[rip+0xe1fb3]  # __data_end__+0x398
    mov    rdx,r14
    call LOG_13b0
    lea    rsi,[rsp+0x80]
    lea    rdx,[rip+0xe1fec]  # __data_end__+0x3e8
    mov    rcx,rsi
    call L1e90
    mov    rcx,r14
    call start_of_game+249192  # strlen
    mov    r8,rax
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x88]
    cmp    rax,r8
    jb L6c34
    mov    rdx,QWORD PTR [rsp+0x28]
    mov    rcx,rsi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0xa0],r13
    mov    rdx,QWORD PTR [rax]
    lea    rcx,[rax+0x10]
    mov    r8,QWORD PTR [rax+0x8]
    cmp    rdx,rcx
    je L69f8
    mov    QWORD PTR [rsp+0xa0],rdx
    mov    rdx,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsp+0xb0],rdx
L6467:
    mov    rdx,QWORD PTR [rax+0x8]
    mov    QWORD PTR [rsp+0xa8],rdx
    mov    QWORD PTR [rax+0x8],0x0
    mov    BYTE PTR [rax+0x10],0x0
    mov    QWORD PTR [rax],rcx
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0xa8]
    cmp    rax,0x15
    jbe L6c7a
    mov    rcx,QWORD PTR [rsp+0x30]
    mov    r8d,0x16
    lea    rdx,[rip+0xe1f6a]  # __data_end__+0x41a
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0xc0],rbx
    mov    rdx,QWORD PTR [rax]
    lea    rcx,[rax+0x10]
    mov    r8,QWORD PTR [rax+0x8]
    cmp    rdx,rcx
    je L69a0
    mov    QWORD PTR [rsp+0xc0],rdx
    mov    rdx,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsp+0xd0],rdx
L64e5:
    mov    rdx,QWORD PTR [rax+0x8]
    mov    r9d,0x10
    lea    r8,[rip+0xe1f3b]  # __data_end__+0x431
    mov    QWORD PTR [rsp+0xc8],rdx
    mov    QWORD PTR [rax],rcx
    xor    ecx,ecx
    mov    BYTE PTR [rax+0x10],0x0
    mov    rdx,QWORD PTR [rsp+0xc0]
    mov    QWORD PTR [rax+0x8],0x0
    call   QWORD PTR [rip+0x1251db]  # __imp_MessageBoxA
    mov    rcx,QWORD PTR [rsp+0xc0]
    cmp    rcx,rbx
    je L653b
    mov    rax,QWORD PTR [rsp+0xd0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L653b:
    mov    rcx,QWORD PTR [rsp+0xa0]
    cmp    rcx,r13
    je L6559
    mov    rax,QWORD PTR [rsp+0xb0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L6559:
    mov    rcx,QWORD PTR [rsp+0x80]
    lea    rax,[rsp+0x90]
    cmp    rcx,rax
    je L657f
    mov    rax,QWORD PTR [rsp+0x90]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L657f:
    mov    rcx,QWORD PTR [rsp+0x60]
    cmp    rcx,r15
    je L6597
    mov    rax,QWORD PTR [rsp+0x70]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L6597:
    mov    rcx,QWORD PTR [rsp+0x40]
    lea    rax,[rsp+0x50]
    cmp    rcx,rax
    je L65b4
    mov    rax,QWORD PTR [rsp+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L65b4:
    mov    eax,0x1
    add    rsp,0x1f8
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
L65d0:
    mov    rbx,QWORD PTR [rip+0x11f311]  # g_audio+0x88
    test   rbx,rbx
    je L665a
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L65e0:
    mov    rcx,QWORD PTR [rbx+0x28]
    test   rcx,rcx
    je L6611
    mov    rax,QWORD PTR [rcx]
    xor    r8d,r8d
    xor    edx,edx
    call   QWORD PTR [rax+0xa0]
    mov    rcx,QWORD PTR [rbx+0x28]
    mov    rax,QWORD PTR [rcx]
    call   QWORD PTR [rax+0xb0]
    mov    rcx,QWORD PTR [rbx+0x28]
    mov    rax,QWORD PTR [rcx]
    call   QWORD PTR [rax+0x90]
L6611:
    mov    rbx,QWORD PTR [rbx]
    test   rbx,rbx
    jne L65e0
    mov    rdi,QWORD PTR [rip+0x11f2c8]  # g_audio+0x88
    test   rdi,rdi
    je L665a
    nop    DWORD PTR [rax]
L6628:
    mov    rbx,rdi
    mov    rdi,QWORD PTR [rdi]
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L6648
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L6648:
    mov    edx,0x38
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rdi,rdi
    jne L6628
L665a:
    mov    rax,QWORD PTR [rip+0x11f27f]  # g_audio+0x80
    mov    rcx,QWORD PTR [rip+0x11f270]  # g_audio+0x78
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rdi,QWORD PTR [rip+0x11f29a]  # g_audio+0xb8
    mov    rbx,QWORD PTR [rip+0x11f28b]  # g_audio+0xb0
    mov    QWORD PTR [rip+0x11f260],0x0  # g_audio+0x90
    mov    QWORD PTR [rip+0x11f24d],0x0  # g_audio+0x88
    cmp    rbx,rdi
    je L66e2
L66a0:
    mov    rcx,QWORD PTR [rbx]
    test   rcx,rcx
    je L66c2
    mov    rax,QWORD PTR [rcx]
    xor    r8d,r8d
    xor    edx,edx
    call   QWORD PTR [rax+0xa0]
    mov    rcx,QWORD PTR [rbx]
    mov    rax,QWORD PTR [rcx]
    call   QWORD PTR [rax+0x90]
L66c2:
    add    rbx,0x20
    cmp    rdi,rbx
    jne L66a0
    mov    rax,QWORD PTR [rip+0x11f23e]  # g_audio+0xb0
    cmp    rax,QWORD PTR [rip+0x11f23f]  # g_audio+0xb8
    je L66e2
    mov    QWORD PTR [rip+0x11f236],rax  # g_audio+0xb8
L66e2:
    mov    rcx,QWORD PTR [rip+0x11f187]  # g_audio+0x10
    test   rcx,rcx
    je L6702
    mov    rax,QWORD PTR [rcx]
    call   QWORD PTR [rax+0x90]
    mov    QWORD PTR [rip+0x11f16e],0x0  # g_audio+0x10
L6702:
    mov    rcx,QWORD PTR [rip+0x11f15f]  # g_audio+0x8
    test   rcx,rcx
    je L671f
    mov    rax,QWORD PTR [rcx]
    call   QWORD PTR [rax+0x10]
    mov    QWORD PTR [rip+0x11f149],0x0  # g_audio+0x8
L671f:
    mov    rax,QWORD PTR [rip+0x1204e2]  # keyboardHandlerUnregister
    mov    BYTE PTR [rip+0x11f133],0x0  # g_audio
    test   rax,rax
    je L673b
    lea    rcx,[rip+0xffffffffffffacd7]  # onKeyboard
    call   rax
L673b:
    mov    rax,QWORD PTR [rip+0x1204d6]  # scriptUnregister
    test   rax,rax
    je L674c
    mov    rcx,rsi
    call   rax
L674c:
    mov    rcx,QWORD PTR [rip+0x11f0ed]  # g_log
    test   rcx,rcx
    je L65b4
    call start_of_game+248968  # fclose
    jmp L65b4
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L6770:
    mov    rdx,QWORD PTR [rsp+0x40]
    mov    r8,QWORD PTR [rsp+0x48]
    lea    rax,[rsp+0x60]
    lea    r15,[rsp+0x70]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x38],rax
    add    r8,rdx
    mov    QWORD PTR [rsp+0x60],r15
    call L1d50
    jmp L5dfd
    xchg   ax,ax
L67a0:
    lea    rax,[rsp+0xa0]
    lea    rdx,[rip+0xe1a1e]  # __data_end__+0x1cd
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x30],rax
    call L1e90
    jmp L60b5
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L67c8:
    mov    rcx,r14
    call   QWORD PTR [rip+0x124c67]  # __imp_LoadLibraryA
    mov    rbp,rax
    test   rax,rax
    jne L623b
    lea    rax,[rip+0xe1900]  # __data_end__+0xe4
    mov    QWORD PTR [rsp+0x28],rax
    jmp L63d9
    xchg   ax,ax
L67f0:
    mov    QWORD PTR [rip+0x11f189],rax  # g_iniPath
    movups XMMWORD PTR [rip+0x11f18a],xmm0  # g_iniPath+0x8
L67fe:
    mov    QWORD PTR [rsp+0xc0],rbx
    lea    rbx,[rsp+0xd0]
    mov    rcx,rbx
    jmp L5f04
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L6820:
    mov    QWORD PTR [rip+0x11f119],rax  # g_sfxPath
    movups XMMWORD PTR [rip+0x11f11a],xmm0  # g_sfxPath+0x8
L682e:
    mov    QWORD PTR [rsp+0xc0],rbx
    lea    rbx,[rsp+0xd0]
    mov    rcx,rbx
    jmp L61b2
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L6850:
    mov    QWORD PTR [rip+0x11f109],rax  # g_logPath
    movups XMMWORD PTR [rip+0x11f10a],xmm0  # g_logPath+0x8
L685e:
    mov    QWORD PTR [rsp+0xc0],rbx
    lea    rbx,[rsp+0xd0]
    mov    rcx,rbx
    jmp L6028
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L6880:
    test   r8,r8
    je L68a6
    cmp    r8,0x1
    je L6b02
    mov    rdx,rbx
    call start_of_game+249088  # memcpy
    mov    r8,QWORD PTR [rsp+0xc8]
    mov    rcx,QWORD PTR [rip+0x11f0ba]  # g_logPath
L68a6:
    mov    QWORD PTR [rip+0x11f0bb],r8  # g_logPath+0x8
    mov    BYTE PTR [rcx+r8*1],0x0
    mov    rcx,QWORD PTR [rsp+0xc0]
    jmp L6028
    nop
L68c0:
    test   r8,r8
    je L68e6
    cmp    r8,0x1
    je L6ae4
    mov    rdx,rbx
    call start_of_game+249088  # memcpy
    mov    r8,QWORD PTR [rsp+0xc8]
    mov    rcx,QWORD PTR [rip+0x11f09a]  # g_iniPath
L68e6:
    mov    QWORD PTR [rip+0x11f09b],r8  # g_iniPath+0x8
    mov    BYTE PTR [rcx+r8*1],0x0
    mov    rcx,QWORD PTR [rsp+0xc0]
    jmp L5f04
    nop
L6900:
    test   r8,r8
    je L6926
    cmp    r8,0x1
    je L6ac6
    mov    rdx,rbx
    call start_of_game+249088  # memcpy
    mov    r8,QWORD PTR [rsp+0xc8]
    mov    rcx,QWORD PTR [rip+0x11f01a]  # g_sfxPath
L6926:
    mov    QWORD PTR [rip+0x11f01b],r8  # g_sfxPath+0x8
    mov    BYTE PTR [rcx+r8*1],0x0
    mov    rcx,QWORD PTR [rsp+0xc0]
    jmp L61b2
L693f:
    lea    rdx,[rip+0xe184b]  # __data_end__+0x191
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe183e]  # __data_end__+0x191
    mov    QWORD PTR [rip+0x1202c6],rax  # scriptRegister
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L627c
L696d:
    lea    rdx,[rip+0xe17f4]  # __data_end__+0x168
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe17e7]  # __data_end__+0x168
    mov    QWORD PTR [rip+0x120288],rax  # keyboardHandlerRegister
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L62b6
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L69a0:
    add    r8,0x1
    mov    r10,rbx
    mov    rdx,rcx
    cmp    r8d,0x8
    jae L6a70
L69b4:
    xor    r9d,r9d
    test   r8b,0x4
    je L69c9
    mov    r9d,DWORD PTR [rdx]
    mov    DWORD PTR [r10],r9d
    mov    r9d,0x4
L69c9:
    test   r8b,0x2
    je L69dd
    movzx  r11d,WORD PTR [rdx+r9*1]
    mov    WORD PTR [r10+r9*1],r11w
    add    r9,0x2
L69dd:
    and    r8d,0x1
    je L64e5
    movzx  edx,BYTE PTR [rdx+r9*1]
    mov    BYTE PTR [r10+r9*1],dl
    jmp L64e5
    nop    DWORD PTR [rax]
L69f8:
    add    r8,0x1
    mov    r10,r13
    mov    rdx,rcx
    cmp    r8d,0x8
    jae L6a49
L6a08:
    xor    r9d,r9d
    test   r8b,0x4
    je L6a1d
    mov    r9d,DWORD PTR [rdx]
    mov    DWORD PTR [r10],r9d
    mov    r9d,0x4
L6a1d:
    test   r8b,0x2
    je L6a31
    movzx  r11d,WORD PTR [rdx+r9*1]
    mov    WORD PTR [r10+r9*1],r11w
    add    r9,0x2
L6a31:
    and    r8d,0x1
    je L6467
    movzx  edx,BYTE PTR [rdx+r9*1]
    mov    BYTE PTR [r10+r9*1],dl
    jmp L6467
L6a49:
    mov    r11d,r8d
    xor    edx,edx
    and    r11d,0xfffffff8
L6a52:
    mov    r9d,edx
    add    edx,0x8
    mov    r10,QWORD PTR [rcx+r9*1]
    mov    QWORD PTR [r13+r9*1+0x0],r10
    cmp    edx,r11d
    jb L6a52
    lea    r10,[r13+rdx*1+0x0]
    add    rdx,rcx
    jmp L6a08
L6a70:
    mov    r11d,r8d
    xor    edx,edx
    and    r11d,0xfffffff8
L6a79:
    mov    r9d,edx
    add    edx,0x8
    mov    r10,QWORD PTR [rcx+r9*1]
    mov    QWORD PTR [rbx+r9*1],r10
    cmp    edx,r11d
    jb L6a79
    lea    r10,[rbx+rdx*1]
    add    rdx,rcx
    jmp L69b4
L6a98:
    lea    rdx,[rip+0xe16e1]  # __data_end__+0x180
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe16d4]  # __data_end__+0x180
    mov    QWORD PTR [rip+0x120165],rax  # scriptUnregister
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L6299
L6ac6:
    movzx  eax,BYTE PTR [rsp+0xd0]
    mov    BYTE PTR [rcx],al
    mov    r8,QWORD PTR [rsp+0xc8]
    mov    rcx,QWORD PTR [rip+0x11ee61]  # g_sfxPath
    jmp L6926
L6ae4:
    movzx  eax,BYTE PTR [rsp+0xd0]
    mov    BYTE PTR [rcx],al
    mov    r8,QWORD PTR [rsp+0xc8]
    mov    rcx,QWORD PTR [rip+0x11ee83]  # g_iniPath
    jmp L68e6
L6b02:
    movzx  eax,BYTE PTR [rsp+0xd0]
    mov    BYTE PTR [rcx],al
    mov    r8,QWORD PTR [rsp+0xc8]
    mov    rcx,QWORD PTR [rip+0x11ee45]  # g_logPath
    jmp L68a6
L6b20:
    lea    rdx,[rip+0xe1627]  # __data_end__+0x14e
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe161a]  # __data_end__+0x14e
    mov    QWORD PTR [rip+0x1200cd],rax  # keyboardHandlerUnregister
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L62d3
L6b4e:
    lea    rdx,[rip+0xe15ee]  # __data_end__+0x143
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe15e1]  # __data_end__+0x143
    mov    QWORD PTR [rip+0x120097],rax  # nativeInit
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L62f0
L6b7c:
    lea    rdx,[rip+0xe15b3]  # __data_end__+0x136
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe15a6]  # __data_end__+0x136
    mov    QWORD PTR [rip+0x120061],rax  # nativePush64
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L630d
L6baa:
    lea    rdx,[rip+0xe157a]  # __data_end__+0x12b
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe156d]  # __data_end__+0x12b
    mov    QWORD PTR [rip+0x12002b],rax  # nativeCall
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L632a
L6bd8:
    lea    rdx,[rip+0xe1538]  # __data_end__+0x117
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe152b]  # __data_end__+0x117
    mov    QWORD PTR [rip+0x11fff5],rax  # worldGetAllVehicles
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L6347
L6c06:
    lea    rdx,[rip+0xe14fa]  # __data_end__+0x107
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe14ed]  # __data_end__+0x107
    mov    QWORD PTR [rip+0x11ffbf],rax  # worldGetAllPeds
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L6364
L6c34:
    lea    rcx,[rip+0xe1570]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6c40:
    lea    rdx,[rip+0xe14ad]  # __data_end__+0xf4
    mov    rcx,rbp
    call   r14
    lea    rdx,[rip+0xe14a0]  # __data_end__+0xf4
    mov    QWORD PTR [rip+0x11ff7d],rax  # worldGetAllObjects
    mov    QWORD PTR [rsp+0x28],rdx
    test   rax,rax
    je L63d9
    jmp L6381
L6c6e:
    lea    rcx,[rip+0xe1536]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6c7a:
    lea    rcx,[rip+0xe152a]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6c86:
    lea    rcx,[rip+0xe151e]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6c92:
    lea    rcx,[rip+0xe1512]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6c9e:
    lea    rcx,[rip+0xe1506]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6caa:
    lea    rcx,[rip+0xe14fa]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6cb6:
    lea    rcx,[rip+0xe14ee]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L6cc2:
    mov    rcx,rdi
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L6ce4
    mov    rcx,rdi
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,QWORD PTR [rsp+0x30]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L6ce4:
    mov    rcx,QWORD PTR [rsp+0x38]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L6cee:
    mov    rcx,r12
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    jmp L6d18
    mov    rcx,rdi
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L6d0e:
    mov    rcx,QWORD PTR [rsp+0x30]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L6d18:
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L6ce4
    mov    rbx,rax
    jmp L6d0e
    jmp L6cc2
    mov    rbx,rax
    jmp L6ce4
    mov    rbx,rax
    jmp L6cee
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    xchg   ax,ax

# RVA 006d40  allPeds()
allPeds_6d40:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x28
    lea    rdi,[rip+0x11d491]  # allPeds
    mov    edx,0x400
    mov    rsi,rcx
    mov    rcx,rdi
    call   QWORD PTR [rip+0x11fe80]  # worldGetAllPeds
    pxor   xmm0,xmm0
    mov    QWORD PTR [rsi+0x10],0x0
    movsxd rbx,eax
    movups XMMWORD PTR [rsi],xmm0
    movabs rax,0x7ffffffffffffffc
    shl    rbx,0x2
    cmp    rax,rbx
    jb L6dfa
    test   rbx,rbx
    je L6dc8
    mov    rcx,rbx
    call start_of_game+927200  # operator new
    lea    rbp,[rax+rbx*1]
    mov    QWORD PTR [rsi],rax
    mov    rcx,rax
    mov    QWORD PTR [rsi+0x10],rbp
    cmp    rbx,0x4
    jle L6df0
    mov    r8,rbx
    mov    rdx,rdi
    call start_of_game+249088  # memcpy
L6db1:
    mov    rax,rsi
    mov    QWORD PTR [rsi+0x8],rbp
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L6dc8:
    xor    ebp,ebp
    mov    rax,rsi
    mov    QWORD PTR [rsi],0x0
    mov    QWORD PTR [rsi+0x10],0x0
    mov    QWORD PTR [rsi+0x8],rbp
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L6df0:
    mov    eax,DWORD PTR [rip+0x11d3ea]  # allPeds
    mov    DWORD PTR [rcx],eax
    jmp L6db1
L6dfa:
    lea    rcx,[rip+0xe163f]  # __data_end__+0x440
    call start_of_game+933824  # std::__throw_length_error
    mov    rbx,rax
    mov    rcx,rsi
    call start_of_game+674400  # std::_Vector_base<int, std::allocator<int> >::~_Vector_base
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 006e20  allVehicles()
allVehicles_6e20:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x28
    lea    rdi,[rip+0x11c3b1]  # allVehicles
    mov    edx,0x400
    mov    rsi,rcx
    mov    rcx,rdi
    call   QWORD PTR [rip+0x11fda8]  # worldGetAllVehicles
    pxor   xmm0,xmm0
    mov    QWORD PTR [rsi+0x10],0x0
    movsxd rbx,eax
    movups XMMWORD PTR [rsi],xmm0
    movabs rax,0x7ffffffffffffffc
    shl    rbx,0x2
    cmp    rax,rbx
    jb L6eda
    test   rbx,rbx
    je L6ea8
    mov    rcx,rbx
    call start_of_game+927200  # operator new
    lea    rbp,[rax+rbx*1]
    mov    QWORD PTR [rsi],rax
    mov    rcx,rax
    mov    QWORD PTR [rsi+0x10],rbp
    cmp    rbx,0x4
    jle L6ed0
    mov    r8,rbx
    mov    rdx,rdi
    call start_of_game+249088  # memcpy
L6e91:
    mov    rax,rsi
    mov    QWORD PTR [rsi+0x8],rbp
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L6ea8:
    xor    ebp,ebp
    mov    rax,rsi
    mov    QWORD PTR [rsi],0x0
    mov    QWORD PTR [rsi+0x10],0x0
    mov    QWORD PTR [rsi+0x8],rbp
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L6ed0:
    mov    eax,DWORD PTR [rip+0x11c30a]  # allVehicles
    mov    DWORD PTR [rcx],eax
    jmp L6e91
L6eda:
    lea    rcx,[rip+0xe155f]  # __data_end__+0x440
    call start_of_game+933824  # std::__throw_length_error
    mov    rbx,rax
    mov    rcx,rsi
    call start_of_game+674400  # std::_Vector_base<int, std::allocator<int> >::~_Vector_base
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 006f00  pedEligible(int, int)
pedEligible_6f00:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    mov    esi,ecx
    mov    ebx,edx
    cmp    edx,ecx
    jne L6f20
L6f0f:
    xor    edi,edi
L6f11:
    mov    eax,edi
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L6f20:
    movabs rcx,0x7239b21a38f536ba
    mov    edi,ebx
    call   QWORD PTR [rip+0x11fcce]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x11fcbd]  # nativePush64
    call   QWORD PTR [rip+0x11fcaf]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L6f0f
    movabs rcx,0x3317dedb88c95038
    call   QWORD PTR [rip+0x11fca9]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x11fc98]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11fc8d]  # nativePush64
    call   QWORD PTR [rip+0x11fc7f]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    jne L6f0f
    movabs rcx,0x997abd671d25ca0b
    call   QWORD PTR [rip+0x11fc79]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x11fc68]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11fc60]  # nativePush64
    call   QWORD PTR [rip+0x11fc52]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L6f0f
    movabs rcx,0xb980061da992779d
    mov    edx,ebx
    call start_of_game+250112  # bool invoke<bool, int>
    mov    edi,eax
    test   al,al
    je L6f0f
    cmp    BYTE PTR [rip+0x11edd8],0x0  # C+0x402
    je L6f11
    movabs rcx,0x4859f1fc66a6278e
    mov    r8d,esi
    mov    edx,ebx
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L6f11
    movabs rcx,0x4e209b2c1ead5159
    mov    edx,ebx
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    jmp start_of_game+250112  # bool invoke<bool, int>
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop

# RVA 007010  pickConeTarget(int)
pickConeTarget_7010:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x118
    movups XMMWORD PTR [rsp+0x70],xmm6
    movups XMMWORD PTR [rsp+0x80],xmm7
    movups XMMWORD PTR [rsp+0x90],xmm8
    movups XMMWORD PTR [rsp+0xa0],xmm9
    movups XMMWORD PTR [rsp+0xb0],xmm10
    movups XMMWORD PTR [rsp+0xc0],xmm11
    movups XMMWORD PTR [rsp+0xd0],xmm12
    movups XMMWORD PTR [rsp+0xe0],xmm13
    movups XMMWORD PTR [rsp+0xf0],xmm14
    movups XMMWORD PTR [rsp+0x100],xmm15
    mov    edi,ecx
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x11fb76]  # nativeInit
    mov    eax,edi
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x20],rax
    call   QWORD PTR [rip+0x11fb5e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11fb53]  # nativePush64
    call   QWORD PTR [rip+0x11fb45]  # nativeCall
    lea    rcx,[rsp+0x30]
    movss  xmm11,DWORD PTR [rax]
    movss  xmm10,DWORD PTR [rax+0x8]
    movss  xmm12,DWORD PTR [rax+0x10]
    call camDir_2590
    movss  xmm8,DWORD PTR [rsp+0x38]
    movss  xmm9,DWORD PTR [rsp+0x30]
    movups xmm1,xmm8
    movups xmm0,xmm9
    mulss  xmm1,xmm8
    mulss  xmm0,xmm9
    addss  xmm0,xmm1
    pxor   xmm1,xmm1
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xeafab]  # loadConfig
    jbe L7360
    movss  xmm1,DWORD PTR [rip+0xeafa1]  # loadConfig
    divss  xmm1,xmm0
    mulss  xmm8,xmm1
    mulss  xmm9,xmm1
L7119:
    movss  xmm0,DWORD PTR [rip+0xeaff7]  # loadConfig
    mulss  xmm0,DWORD PTR [rip+0x11ec7f]  # C+0x408
    mulss  xmm0,DWORD PTR [rip+0xeaf7f]  # loadConfig
    call start_of_game+210832  # cosf
    lea    rax,[rsp+0x50]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x28],rax
    movups xmm13,xmm0
    call allPeds_6d40
    mov    r13,QWORD PTR [rsp+0x50]
    mov    rbp,QWORD PTR [rsp+0x58]
    cmp    rbp,r13
    je L73c0
    movss  xmm15,DWORD PTR [rip+0xeb020]  # loadConfig
    mov    rbx,r13
    xor    r15d,r15d
    movabs r14,0x3fef770d40960d5a
    pxor   xmm14,xmm14
    nop    DWORD PTR [rax]
L7180:
    mov    esi,DWORD PTR [rbx]
    mov    ecx,edi
    mov    edx,esi
    call pedEligible_6f00
    test   al,al
    je L72b8
    mov    rcx,r14
    call   QWORD PTR [rip+0x11fa64]  # nativeInit
    mov    r12d,esi
    mov    rcx,r12
    call   QWORD PTR [rip+0x11fa50]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11fa45]  # nativePush64
    call   QWORD PTR [rip+0x11fa37]  # nativeCall
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm0,DWORD PTR [rax]
    movss  xmm6,DWORD PTR [rax+0x10]
    subss  xmm1,xmm10
    subss  xmm0,xmm11
    subss  xmm6,xmm12
    movups xmm2,xmm0
    movups xmm3,xmm1
    mulss  xmm2,xmm0
    mulss  xmm3,xmm1
    mulss  xmm6,xmm6
    addss  xmm2,xmm3
    addss  xmm6,xmm2
    sqrtss xmm6,xmm6
    comiss xmm6,DWORD PTR [rip+0x11eba9]  # C+0x404
    ja L72b8
    movss  xmm4,DWORD PTR [rip+0xeaf83]  # loadConfig
    comiss xmm4,xmm6
    ja L72b8
    addss  xmm2,xmm14
    sqrtss xmm2,xmm2
    comiss xmm2,DWORD PTR [rip+0xeae86]  # loadConfig
    jbe L7350
    movss  xmm3,DWORD PTR [rip+0xeae7c]  # loadConfig
    divss  xmm3,xmm2
    mulss  xmm1,xmm3
    mulss  xmm0,xmm3
L723c:
    mulss  xmm0,xmm9
    mulss  xmm1,xmm8
    addss  xmm0,xmm1
    movups xmm7,xmm0
    addss  xmm7,xmm14
    comiss xmm13,xmm7
    ja L72b8
    movabs rcx,0x4859f1fc66a6278e
    call   QWORD PTR [rip+0x11f998]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x11f987]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0x20]
    call   QWORD PTR [rip+0x11f97c]  # nativePush64
    call   QWORD PTR [rip+0x11f96e]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L7370
    movss  xmm0,DWORD PTR [rip+0xeaea4]  # loadConfig
    subss  xmm0,xmm7
    mulss  xmm0,xmm6
    subss  xmm0,DWORD PTR [rip+0xeaec0]  # loadConfig
L72a4:
    comiss xmm15,xmm0
    minss  xmm0,xmm15
    cmova  r15d,esi
    movups xmm15,xmm0
    nop    DWORD PTR [rax]
L72b8:
    add    rbx,0x4
    cmp    rbp,rbx
    jne L7180
L72c5:
    test   r13,r13
    je L72db
    mov    rdx,QWORD PTR [rsp+0x60]
    mov    rcx,r13
    sub    rdx,r13
    call start_of_game+927136  # operator delete
    nop
L72db:
    movups xmm6,XMMWORD PTR [rsp+0x70]
    mov    eax,r15d
    movups xmm7,XMMWORD PTR [rsp+0x80]
    movups xmm8,XMMWORD PTR [rsp+0x90]
    movups xmm9,XMMWORD PTR [rsp+0xa0]
    movups xmm10,XMMWORD PTR [rsp+0xb0]
    movups xmm11,XMMWORD PTR [rsp+0xc0]
    movups xmm12,XMMWORD PTR [rsp+0xd0]
    movups xmm13,XMMWORD PTR [rsp+0xe0]
    movups xmm14,XMMWORD PTR [rsp+0xf0]
    movups xmm15,XMMWORD PTR [rsp+0x100]
    add    rsp,0x118
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L7350:
    pxor   xmm1,xmm1
    movups xmm0,xmm1
    jmp L723c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L7360:
    pxor   xmm8,xmm8
    movups xmm9,xmm8
    jmp L7119
    xchg   ax,ax
L7370:
    movabs rcx,0x4e209b2c1ead5159
    call   QWORD PTR [rip+0x11f880]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x11f86f]  # nativePush64
    call   QWORD PTR [rip+0x11f861]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0xeada1]  # loadConfig
    mov    eax,DWORD PTR [rax]
    subss  xmm0,xmm7
    mulss  xmm0,xmm6
    test   eax,eax
    je L72a4
    subss  xmm0,DWORD PTR [rip+0xeadb3]  # loadConfig
    jmp L72a4
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L73c0:
    xor    r15d,r15d
    jmp L72c5
    mov    rcx,QWORD PTR [rsp+0x28]
    mov    rbx,rax
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    xchg   ax,ax

# RVA 0073e0  endTakedown(int, bool) [clone .part.0]
endTakedown_73e0:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xe8
    movups XMMWORD PTR [rsp+0xa0],xmm6
    movups XMMWORD PTR [rsp+0xb0],xmm7
    movups XMMWORD PTR [rsp+0xc0],xmm8
    movups XMMWORD PTR [rsp+0xd0],xmm9
    mov    BYTE PTR [rip+0x11e0a8],0x0  # g_inTakedown
    mov    ebp,ecx
    mov    r12d,edx
    lea    r13,[rsp+0x80]
    movabs rcx,0xe1ef3c1216aff2cd
    call   QWORD PTR [rip+0x11f7cb]  # nativeInit
    mov    rcx,rbp
    mov    rdi,rbp
    call   QWORD PTR [rip+0x11f7b7]  # nativePush64
    call   QWORD PTR [rip+0x11f7a9]  # nativeCall
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x11f7a9]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11f798]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11f78d]  # nativePush64
    call   QWORD PTR [rip+0x11f77f]  # nativeCall
    movss  xmm6,DWORD PTR [rip+0xead17]  # loadConfig
    movabs rcx,0xc906a7dab05c8d2b
    movss  xmm7,DWORD PTR [rax+0x10]
    movss  xmm9,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x8]
    call   QWORD PTR [rip+0x11f767]  # nativeInit
    addss  xmm6,xmm7
    movd   esi,xmm9
    movd   ebx,xmm8
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11f748]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11f73f]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x11f735]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x11f72c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11f724]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11f71c]  # nativePush64
    call   QWORD PTR [rip+0x11f70e]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L7505
    movss  xmm6,DWORD PTR [rsp+0x80]
    movups xmm1,xmm6
    subss  xmm1,DWORD PTR [rip+0xeabe4]  # loadConfig
    comiss xmm1,xmm7
    ja L77d0
L7505:
    mov    ebx,DWORD PTR [rip+0x11dfbd]  # g_sceneVictim
    test   ebx,ebx
    jne L7558
L750f:
    movups xmm6,XMMWORD PTR [rsp+0xa0]
    mov    BYTE PTR [rip+0x11df73],0x0  # g_takedownIsUppercut
    movups xmm7,XMMWORD PTR [rsp+0xb0]
    movups xmm8,XMMWORD PTR [rsp+0xc0]
    mov    DWORD PTR [rip+0x11df8f],0x0  # g_sceneVictim
    movups xmm9,XMMWORD PTR [rsp+0xd0]
    add    rsp,0xe8
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L7558:
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x11f698]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x11f688]  # nativePush64
    call   QWORD PTR [rip+0x11f67a]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L750f
    movabs rcx,0xaaa34f8a7cb32098
    mov    ebx,DWORD PTR [rip+0x11df3c]  # g_sceneVictim
    call   QWORD PTR [rip+0x11f66e]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x11f65e]  # nativePush64
    call   QWORD PTR [rip+0x11f650]  # nativeCall
    test   r12b,r12b
    je L750f
    call   QWORD PTR [rip+0x123e61]  # __imp_GetTickCount
    mov    edx,eax
    sub    edx,DWORD PTR [rip+0x11df15]  # g_lastHitAt
    cmp    edx,DWORD PTR [rip+0x11e7f7]  # C+0x414
    jae L7830
    mov    esi,DWORD PTR [rip+0x11df07]  # g_combo
    mov    ecx,0x1
    pxor   xmm0,xmm0
    lea    edx,[rsi+0x1]
    test   edx,edx
    cmovg  ecx,edx
    sub    ecx,0x1
    cvtsi2ss xmm0,ecx
L75e1:
    mulss  xmm0,DWORD PTR [rip+0x11e7cf]  # C+0x418
    mov    DWORD PTR [rip+0x11dee1],edx  # g_combo
    mov    r8d,edi
    mov    rcx,r13
    addss  xmm0,DWORD PTR [rip+0xeaaaf]  # loadConfig
    movss  xmm6,DWORD PTR [rip+0x11e7b7]  # C+0x41c
    movabs rbx,0x3fef770d40960d5a
    mov    r9d,0x1
    mov    rdx,rbx
    mov    DWORD PTR [rip+0x11deae],eax  # g_lastHitAt
    minss  xmm6,xmm0
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    r8d,DWORD PTR [rip+0x11de9a]  # g_sceneVictim
    lea    rcx,[rsp+0x60]
    mov    rdx,rbx
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm3,DWORD PTR [rsp+0x70]
    movss  xmm2,DWORD PTR [rsp+0x68]
    lea    rcx,[rsp+0x40]
    subss  xmm3,DWORD PTR [rsp+0x90]
    movss  xmm1,DWORD PTR [rsp+0x60]
    subss  xmm2,DWORD PTR [rsp+0x88]
    subss  xmm1,DWORD PTR [rsp+0x80]
    call vnorm_2500
    movss  xmm1,DWORD PTR [rsp+0x40]
    movss  xmm2,DWORD PTR [rsp+0x48]
    pxor   xmm3,xmm3
    call vnorm_2500
    cmp    BYTE PTR [rip+0x11ddfd],0x0  # g_takedownIsUppercut
    movss  xmm1,DWORD PTR [rsp+0x40]
    movss  xmm0,DWORD PTR [rsp+0x48]
    je L7850
    movss  xmm2,DWORD PTR [rip+0xeaae6]  # loadConfig
    mulss  xmm6,DWORD PTR [rip+0x11e682]  # C+0x398
    mov    DWORD PTR [rsp+0x84],0x0
    mov    ecx,DWORD PTR [rip+0x11de01]  # g_sceneVictim
    mov    DWORD PTR [rsp+0x8c],0x0
    mov    DWORD PTR [rsp+0x94],0x0
    mulss  xmm1,xmm2
    mulss  xmm0,xmm2
    movss  DWORD PTR [rsp+0x90],xmm6
    movss  DWORD PTR [rsp+0x80],xmm1
    movss  DWORD PTR [rsp+0x88],xmm0
    test   ecx,ecx
    je L7840
L7708:
    mov    rdx,r13
    call queueLaunch_2c90
    movzx  eax,BYTE PTR [rip+0x11dd7a]  # g_takedownIsUppercut
    mov    ecx,DWORD PTR [rip+0x11ddab]  # g_sceneVictim
    test   al,al
    jne L7840
L7725:
    mov    r8d,DWORD PTR [rip+0x11e6a0]  # C+0x42c
L772c:
    mov    DWORD PTR [rsp+0x28],0x0
    xor    r9d,r9d
    mov    edx,ecx
    movabs rcx,0x697157ced63f18d4
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    mov    r8d,DWORD PTR [rip+0x11dd71]  # g_sceneVictim
    mov    r9d,0x1
    mov    rcx,r13
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rip+0xea961]  # loadConfig
    lea    rdx,[rip+0x11e56a]  # C+0x348
    mov    r8,r13
    movss  xmm3,DWORD PTR [rip+0xeaa0f]  # loadConfig
    lea    rcx,[rdx-0x20]
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    movss  xmm2,DWORD PTR [rip+0xea96c]  # loadConfig
    lea    rdx,[rip+0xe0cbe]  # __data_end__+0x471
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    jmp L750f
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L77d0:
    addss  xmm6,DWORD PTR [rip+0xea92c]  # loadConfig
    movabs rcx,0x239a3351ac1da385
    call   QWORD PTR [rip+0x11f418]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11f407]  # nativePush64
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11f3fe]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11f3f5]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x11f3eb]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11f3e3]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11f3db]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11f3d3]  # nativePush64
    call   QWORD PTR [rip+0x11f3c5]  # nativeCall
    jmp L7505
L7830:
    pxor   xmm0,xmm0
    mov    edx,0x1
    jmp L75e1
    xchg   ax,ax
L7840:
    mov    r8d,DWORD PTR [rip+0x11e4f5]  # C+0x39c
    jmp L772c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L7850:
    cmp    BYTE PTR [rip+0x11e56d],0x0  # C+0x424
    mov    ecx,DWORD PTR [rip+0x11dc6b]  # g_sceneVictim
    je L7725
    movss  xmm2,DWORD PTR [rip+0x11e55d]  # C+0x428
    mov    DWORD PTR [rsp+0x84],0x0
    mov    DWORD PTR [rsp+0x8c],0x0
    mov    DWORD PTR [rsp+0x94],0x0
    mulss  xmm1,xmm2
    mulss  xmm0,xmm2
    mulss  xmm2,DWORD PTR [rip+0xea8e0]  # loadConfig
    mulss  xmm1,xmm6
    mulss  xmm0,xmm6
    mulss  xmm2,xmm6
    movss  DWORD PTR [rsp+0x80],xmm1
    movss  DWORD PTR [rsp+0x88],xmm0
    movss  DWORD PTR [rsp+0x90],xmm2
    test   ecx,ecx
    je L7725
    jmp L7708
