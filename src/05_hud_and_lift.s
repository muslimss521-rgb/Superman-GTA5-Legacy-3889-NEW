
# RVA 0135d0  cdReady(char const*)
cdReady_135d0:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x58
    cmp    BYTE PTR [rip+0x1131d1],0x0  # C+0xe10
    mov    rbx,rcx
    jne L135f8
L135e4:
    mov    eax,0x1
    add    rsp,0x58
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L135f8:
    lea    rdi,[rsp+0x40]
    lea    rbp,[rsp+0x30]
    mov    QWORD PTR [rsp+0x30],rdi
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x28],rax
    mov    rsi,rax
    cmp    rax,0xf
    ja L13690
    cmp    rax,0x1
    je L13680
    mov    rdx,rdi
    test   rax,rax
    jne L136d0
L1362c:
    mov    QWORD PTR [rsp+0x38],rax
    lea    rcx,[rip+0x111d88]  # g_cdUntil
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    rdx,rbp
    call start_of_game+659408  # std::_Hashtable<std::__cxx11::basic_string<char, std::char_trait
    mov    rcx,QWORD PTR [rsp+0x30]
    mov    rbx,rax
    cmp    rcx,rdi
    je L1365f
    mov    rax,QWORD PTR [rsp+0x40]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L1365f:
    test   rbx,rbx
    je L135e4
    call   QWORD PTR [rip+0x117da6]  # __imp_GetTickCount
    cmp    eax,DWORD PTR [rbx+0x28]
    setae  al
    add    rsp,0x58
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L13680:
    movzx  edx,BYTE PTR [rbx]
    mov    BYTE PTR [rsp+0x40],dl
    mov    rdx,rdi
    jmp L1362c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L13690:
    mov    rcx,rbp
    lea    rdx,[rsp+0x28]
    xor    r8d,r8d
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x30],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x28]
    mov    QWORD PTR [rsp+0x40],rax
L136b2:
    mov    rdx,rbx
    mov    r8,rsi
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x28]
    mov    rdx,QWORD PTR [rsp+0x30]
    jmp L1362c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L136d0:
    mov    rcx,rdi
    jmp L136b2
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]

# RVA 0136e0  cdLeft(char const*)
cdLeft_136e0:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x58
    lea    rdi,[rsp+0x40]
    mov    rsi,rcx
    lea    rbp,[rsp+0x30]
    mov    QWORD PTR [rsp+0x30],rdi
    test   rcx,rcx
    je L137ec
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x28],rax
    mov    rbx,rax
    cmp    rax,0xf
    ja L13790
    cmp    rax,0x1
    jne L13780
    movzx  edx,BYTE PTR [rsi]
    mov    BYTE PTR [rsp+0x40],dl
    mov    rdx,rdi
L13726:
    mov    QWORD PTR [rsp+0x38],rax
    lea    rcx,[rip+0x111c8e]  # g_cdUntil
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    rdx,rbp
    call start_of_game+659408  # std::_Hashtable<std::__cxx11::basic_string<char, std::char_trait
    mov    rcx,QWORD PTR [rsp+0x30]
    mov    rbx,rax
    cmp    rcx,rdi
    je L13759
    mov    rax,QWORD PTR [rsp+0x40]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L13759:
    test   rbx,rbx
    je L1376b
    call   QWORD PTR [rip+0x117cac]  # __imp_GetTickCount
    mov    edx,DWORD PTR [rbx+0x28]
    cmp    eax,edx
    jb L137d0
L1376b:
    pxor   xmm0,xmm0
    add    rsp,0x58
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L13780:
    test   rax,rax
    jne L137f8
    mov    rdx,rdi
    jmp L13726
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L13790:
    mov    rcx,rbp
    lea    rdx,[rsp+0x28]
    xor    r8d,r8d
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x30],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x28]
    mov    QWORD PTR [rsp+0x40],rax
L137b2:
    mov    rdx,rsi
    mov    r8,rbx
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x28]
    mov    rdx,QWORD PTR [rsp+0x30]
    jmp L13726
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L137d0:
    sub    edx,eax
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,rdx
    divss  xmm0,DWORD PTR [rip+0xde951]  # loadConfig
    add    rsp,0x58
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
L137ec:
    lea    rcx,[rip+0xd480d]  # __data_end__
    call start_of_game+933584  # std::__throw_logic_error
L137f8:
    mov    rcx,rdi
    jmp L137b2
    nop    DWORD PTR [rax]

# RVA 013800  cdBlocked(char const*, char const*)
cdBlocked_13800:
    push   rsi
    push   rbx
    sub    rsp,0x98
    mov    rsi,rdx
    mov    rbx,rcx
    call cdReady_135d0
    mov    edx,eax
    xor    eax,eax
    test   dl,dl
    je L13830
    add    rsp,0x98
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L13830:
    mov    rcx,rbx
    lea    rbx,[rsp+0x30]
    call cdLeft_136e0
    mov    r9,rsi
    mov    edx,0x60
    mov    rcx,rbx
    cvtss2sd xmm0,xmm0
    lea    r8,[rip+0xddc87]  # __data_end__+0x94da
    movsd  QWORD PTR [rsp+0x20],xmm0
    call snprintf_1390
    cmp    BYTE PTR [rip+0x112209],0x0  # C+0xce
    je L1386f
    mov    rcx,rbx
    call notify_2670
L1386f:
    movabs rcx,0x67c540aa08e4a6f5
    call   QWORD PTR [rip+0x113381]  # nativeInit
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x11336e]  # nativePush64
    lea    rcx,[rip+0xd4805]  # __data_end__+0x96
    call   QWORD PTR [rip+0x113361]  # nativePush64
    lea    rcx,[rip+0xd47b6]  # __data_end__+0x54
    call   QWORD PTR [rip+0x113354]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x113349]  # nativePush64
    call   QWORD PTR [rip+0x11333b]  # nativeCall
    mov    eax,0x1
    add    rsp,0x98
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop

# RVA 0138d0  drawHud()
drawHud_138d0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x198
    movups XMMWORD PTR [rsp+0x170],xmm6
    movups XMMWORD PTR [rsp+0x180],xmm7
    cmp    BYTE PTR [rip+0x112173],0x0  # C+0xcd
    je L13e06
    mov    eax,DWORD PTR [rip+0x111c22]  # g_flight
    test   eax,eax
    jne L13e30
    lea    rbx,[rsp+0xc0]
    lea    r9,[rip+0xddc20]  # __data_end__+0x953d
    mov    edx,0x40
    lea    r8,[rip+0xddc20]  # __data_end__+0x9549
    mov    rcx,rbx
    call snprintf_1390
L13931:
    mov    DWORD PTR [rsp+0x38],0x0
    mov    rcx,rbx
    lea    r14,[rsp+0x60]
    movss  xmm3,DWORD PTR [rip+0x11212f]  # C+0xd8
    mov    DWORD PTR [rsp+0x30],0xdc
    movss  xmm2,DWORD PTR [rip+0x11211b]  # C+0xd4
    lea    rsi,[rip+0x112040]  # C
    lea    rbx,[rsp+0x100]
    mov    DWORD PTR [rsp+0x28],0xff
    movss  xmm1,DWORD PTR [rip+0x1120f8]  # C+0xd0
    lea    rbp,[rsp+0x50]
    mov    DWORD PTR [rsp+0x20],0xff
    call drawText_2d50
    movsxd rdx,DWORD PTR [rip+0x111ab3]  # g_laser
    lea    r8,[rip+0xddbc1]  # __data_end__+0x9559
    mov    rcx,rbx
    mov    rax,rdx
    lea    rdx,[rdx+rdx*2]
    add    eax,0x1
    lea    rdx,[rdx+rdx*8]
    shl    rdx,0x4
    mov    DWORD PTR [rsp+0x20],eax
    mov    r9,QWORD PTR [rsi+rdx*1+0x530]
    mov    edx,0x60
    call snprintf_1390
    movss  xmm3,DWORD PTR [rip+0xde8fd]  # loadConfig
    mov    rcx,rbx
    movss  xmm2,DWORD PTR [rip+0x11209e]  # C+0xd4
    mulss  xmm3,DWORD PTR [rip+0x11209a]  # C+0xd8
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0xbe
    subss  xmm2,DWORD PTR [rip+0xde8ea]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0xff
    movss  xmm1,DWORD PTR [rip+0x11206a]  # C+0xd0
    mov    DWORD PTR [rsp+0x20],0xff
    call drawText_2d50
    cmp    BYTE PTR [rip+0x111a26],0x0  # g_laserActive
    mov    QWORD PTR [rsp+0x50],r14
    mov    QWORD PTR [rsp+0x58],0x0
    mov    BYTE PTR [rsp+0x60],0x0
    jne L13e90
    cmp    BYTE PTR [rip+0x111ac2],0x0  # g_freezeActive
    jne L13f39
    cmp    BYTE PTR [rip+0x111ab4],0x0  # g_speedActive
    jne L13f74
L13a4d:
    mov    ecx,DWORD PTR [rip+0x111aad]  # g_carried
    test   ecx,ecx
    jne L13f97
L13a5b:
    cmp    BYTE PTR [rip+0x111a9b],0x0  # g_xray
    jne L13fd2
L13a68:
    cmp    BYTE PTR [rip+0x111a8b],0x0  # g_bulletTime
    jne L1400d
L13a75:
    cmp    BYTE PTR [rip+0x111a7d],0x0  # g_tornadoActive
    jne L1406e
L13a82:
    cmp    BYTE PTR [rip+0x111a6f],0x0  # g_gustActive
    jne L140a9
L13a8f:
    mov    edx,DWORD PTR [rip+0x1119df]  # g_approach
    test   edx,edx
    jne L140e5
L13a9d:
    cmp    BYTE PTR [rip+0xd257c],0x0  # g_combatMode
    je L14120
L13aaa:
    mov    eax,DWORD PTR [rip+0x111a24]  # g_target
    test   eax,eax
    jne L1415c
L13ab8:
    cmp    BYTE PTR [rip+0x11194a],0x0  # g_hearing
    jne L14197
L13ac5:
    cmp    BYTE PTR [rip+0x11193e],0x0  # g_telescope
    jne L141d2
L13ad2:
    cmp    BYTE PTR [rip+0x11192f],0x0  # g_piledrive
    jne L1420d
L13adf:
    mov    r9d,DWORD PTR [rip+0x1119ea]  # g_combo
    cmp    r9d,0x1
    jg L1424c
L13af0:
    cmp    QWORD PTR [rsp+0x58],0x0
    jne L1429a
L13afc:
    cmp    BYTE PTR [rip+0x112caf],0x0  # C+0xe12
    je L13ded
    cmp    BYTE PTR [rip+0x112ca1],0x0  # C+0xe11
    movss  xmm6,DWORD PTR [rip+0xde7d0]  # loadConfig
    addss  xmm6,DWORD PTR [rip+0x111f54]  # C+0xd4
    je L13bb6
    cmp    BYTE PTR [rip+0x111874],0x0  # g_lockLaser
    jne L142f8
    movss  xmm1,DWORD PTR [rip+0x11186d]  # g_heatLaser
    movss  xmm7,DWORD PTR [rip+0xde569]  # loadConfig
    comiss xmm1,xmm7
    jbe L13b72
    pxor   xmm0,xmm0
    xor    r8d,r8d
    lea    rcx,[rip+0xdd9d1]  # __data_end__+0x9527
    cvtsi2ss xmm0,DWORD PTR [rip+0x112c76]  # C+0xe34
    divss  xmm1,xmm0
L13b62:
    movups xmm3,xmm6
    call drawHud_3e10
    addss  xmm6,DWORD PTR [rip+0xde77a]  # loadConfig
L13b72:
    cmp    BYTE PTR [rip+0x111827],0x0  # g_lockBreath
    jne L14318
    movss  xmm1,DWORD PTR [rip+0x11181d]  # g_heatBreath
    comiss xmm1,xmm7
    jbe L13bb6
    pxor   xmm2,xmm2
    xor    r8d,r8d
    lea    rcx,[rip+0xdd99c]  # __data_end__+0x9536
    cvtsi2ss xmm2,DWORD PTR [rip+0x112c3a]  # C+0xe3c
    divss  xmm1,xmm2
L13ba6:
    movups xmm3,xmm6
    call drawHud_3e10
    addss  xmm6,DWORD PTR [rip+0xde736]  # loadConfig
L13bb6:
    lea    rax,[rip+0xddacb]  # __data_end__+0x9688
    lea    rdi,[rip+0xddabe]  # __data_end__+0x9682
    mov    QWORD PTR [rsp+0x78],0x0
    movabs r15,0x3fffffffffffffff
    movq   xmm4,rax
    movq   xmm0,rdi
    lea    rax,[rip+0xdc7f7]  # __data_end__+0x83df
    mov    BYTE PTR [rsp+0x80],0x0
    punpcklqdq xmm0,xmm4
    lea    rdi,[rip+0xdda93]  # __data_end__+0x968e
    movq   xmm5,rax
    movups XMMWORD PTR [rsp+0x100],xmm0
    movq   xmm0,rdi
    lea    rax,[rip+0xdda89]  # __data_end__+0x969d
    lea    rdi,[rip+0xdda7d]  # __data_end__+0x9698
    punpcklqdq xmm0,xmm5
    movq   xmm4,rax
    lea    rax,[rip+0xdda7d]  # __data_end__+0x96a8
    movups XMMWORD PTR [rsp+0x110],xmm0
    movq   xmm0,rdi
    lea    rdi,[rip+0xdda63]  # __data_end__+0x96a2
    movq   xmm5,rax
    punpcklqdq xmm0,xmm4
    lea    rax,[rip+0xdda6a]  # __data_end__+0x96b9
    lea    rsi,[rip+0xdda58]  # __data_end__+0x96ae
    movups XMMWORD PTR [rsp+0x120],xmm0
    movq   xmm0,rdi
    movq   xmm4,rax
    lea    rdi,[rip+0xdda52]  # __data_end__+0x96c1
    punpcklqdq xmm0,xmm5
    lea    rax,[rip+0xdc727]  # __data_end__+0x83a1
    lea    r13,[rsp+0x170]
    movups XMMWORD PTR [rsp+0x130],xmm0
    movq   xmm0,rsi
    movq   xmm5,rax
    lea    rsi,[rip+0xdda2f]  # __data_end__+0x96ca
    punpcklqdq xmm0,xmm4
    lea    rax,[rip+0xdda2d]  # __data_end__+0x96d3
    movups XMMWORD PTR [rsp+0x140],xmm0
    movq   xmm0,rdi
    movq   xmm7,rax
    lea    rax,[rsp+0x80]
    punpcklqdq xmm0,xmm5
    mov    QWORD PTR [rsp+0x48],rax
    movups XMMWORD PTR [rsp+0x150],xmm0
    movq   xmm0,rsi
    lea    rsi,[rsp+0x70]
    punpcklqdq xmm0,xmm7
    mov    QWORD PTR [rsp+0x70],rax
    movss  xmm7,DWORD PTR [rip+0xde4bc]  # loadConfig
    movups XMMWORD PTR [rsp+0x160],xmm0
    jmp L13d09
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L13d00:
    add    rbx,0x10
    cmp    rbx,r13
    je L13d7b
L13d09:
    mov    rcx,QWORD PTR [rbx]
    mov    rdi,rsi
    call cdLeft_136e0
    comiss xmm0,DWORD PTR [rip+0xde3c5]  # loadConfig
    jbe L13d00
    addss  xmm0,xmm7
    lea    r12,[rsp+0x90]
    mov    edx,0x30
    lea    r8,[rip+0xdd9a7]  # __data_end__+0x96dc
    mov    rcx,r12
    cvtss2sd xmm0,xmm0
    movsd  QWORD PTR [rsp+0x20],xmm0
    mov    r9,QWORD PTR [rbx+0x8]
    call snprintf_1390
    mov    rcx,r12
    call start_of_game+249192  # strlen
    mov    r8,rax
    mov    rax,r15
    sub    rax,QWORD PTR [rsp+0x78]
    cmp    rax,r8
    jb L1432d
    mov    rdx,r12
    mov    rcx,rsi
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    add    rbx,0x10
    cmp    rbx,r13
    jne L13d09
L13d7b:
    cmp    QWORD PTR [rsp+0x78],0x0
    mov    rcx,QWORD PTR [rsp+0x70]
    je L13dd2
    mov    DWORD PTR [rsp+0x38],0x0
    movups xmm2,xmm6
    movss  xmm3,DWORD PTR [rip+0xde375]  # loadConfig
    lea    rdi,[rsp+0x70]
    mulss  xmm3,DWORD PTR [rip+0x111cd0]  # C+0xd8
    mov    DWORD PTR [rsp+0x30],0xb4
    mov    DWORD PTR [rsp+0x28],0xff
    movss  xmm1,DWORD PTR [rip+0x111cb0]  # C+0xd0
    mov    DWORD PTR [rsp+0x20],0xff
    call drawText_2d50
    mov    rcx,QWORD PTR [rsp+0x70]
L13dd2:
    mov    rax,QWORD PTR [rsp+0x48]
    cmp    rcx,rax
    je L13ded
    mov    rax,QWORD PTR [rsp+0x80]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L13ded:
    mov    rcx,QWORD PTR [rsp+0x50]
    cmp    rcx,r14
    je L13e06
    mov    rax,QWORD PTR [rsp+0x60]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    nop
L13e06:
    movups xmm6,XMMWORD PTR [rsp+0x170]
    movups xmm7,XMMWORD PTR [rsp+0x180]
    add    rsp,0x198
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L13e30:
    lea    r9,[rip+0xdd6c9]  # __data_end__+0x9500
    cmp    eax,0x1
    je L13e51
    cmp    eax,0x3
    lea    r9,[rip+0xdd6b0]  # __data_end__+0x94f6
    lea    rax,[rip+0xdd6bc]  # __data_end__+0x9509
    cmove  r9,rax
L13e51:
    movss  xmm0,DWORD PTR [rip+0xde483]  # loadConfig
    lea    rbx,[rsp+0xc0]
    mov    edx,0x40
    mulss  xmm0,DWORD PTR [rip+0x111412]  # g_hudSpeed
    lea    r8,[rip+0xdd6d7]  # __data_end__+0x954c
    mov    rcx,rbx
    cvttss2si eax,xmm0
    mov    DWORD PTR [rsp+0x20],eax
    call snprintf_1390
    jmp L13931
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L13e90:
    mov    r8d,0x3
    lea    rdx,[rip+0xdd6d8]  # __data_end__+0x9575
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movsxd rax,DWORD PTR [rip+0x111598]  # g_laser
    lea    rax,[rax+rax*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    add    rsi,rax
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    mov    r8,QWORD PTR [rsi+0x538]
    mov    rdx,QWORD PTR [rsi+0x530]
    cmp    rax,r8
    jb L14386
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x4
    jbe L14392
    mov    r8d,0x5
    lea    rdx,[rip+0xdd66a]  # __data_end__+0x9579
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x1115de],0x0  # g_freezeActive
    je L13f4e
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x14
    jbe L1433e
L13f39:
    mov    r8d,0x15
    lea    rdx,[rip+0xdd639]  # __data_end__+0x957f
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L13f4e:
    cmp    BYTE PTR [rip+0x1115a6],0x0  # g_speedActive
    je L13a4d
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x12
    jbe L1434a
L13f74:
    mov    r8d,0x13
    lea    rdx,[rip+0xdd614]  # __data_end__+0x9595
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    ecx,DWORD PTR [rip+0x111571]  # g_carried
    test   ecx,ecx
    je L13a5b
L13f97:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0xf
    jbe L1437a
    mov    r8d,0x10
    lea    rdx,[rip+0xdd5ec]  # __data_end__+0x95a9
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x111531],0x0  # g_xray
    je L13a68
L13fd2:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0xc
    jbe L1436e
    mov    r8d,0xd
    lea    rdx,[rip+0xdd5c2]  # __data_end__+0x95ba
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x1114f3],0x0  # g_bulletTime
    je L13a75
L1400d:
    mov    r9,QWORD PTR [rip+0x111374]  # g_bullets+0x8
    sub    r9,QWORD PTR [rip+0x111365]  # g_bullets
    lea    r8,[rip+0xdd5a6]  # __data_end__+0x95c8
    mov    rcx,rbx
    sar    r9,0x6
    mov    edx,0x30
    call snprintf_1390
    mov    rcx,rbx
    call start_of_game+249192  # strlen
    mov    r8,rax
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,r8
    jb L14362
    mov    rdx,rbx
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x111491],0x0  # g_tornadoActive
    je L13a82
L1406e:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0xe
    jbe L14356
    mov    r8d,0xf
    lea    rdx,[rip+0xdd54f]  # __data_end__+0x95e3
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x111455],0x0  # g_gustActive
    je L13a8f
L140a9:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x13
    jbe L143c2
    mov    r8d,0x14
    lea    rdx,[rip+0xdd524]  # __data_end__+0x95f3
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    edx,DWORD PTR [rip+0x111397]  # g_approach
    test   edx,edx
    je L13a9d
L140e5:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x11
    jbe L143b6
    mov    r8d,0x12
    lea    rdx,[rip+0xdd4fd]  # __data_end__+0x9608
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0xd1f06],0x0  # g_combatMode
    jne L13aaa
L14120:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x11
    jbe L143aa
    mov    r8d,0x12
    lea    rdx,[rip+0xdd4d5]  # __data_end__+0x961b
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    eax,DWORD PTR [rip+0x111380]  # g_target
    test   eax,eax
    je L13ab8
L1415c:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0xd
    jbe L1439e
    mov    r8d,0xe
    lea    rdx,[rip+0xdd4ac]  # __data_end__+0x962e
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x111278],0x0  # g_hearing
    je L13ac5
L14197:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0xe
    jbe L143da
    mov    r8d,0xf
    lea    rdx,[rip+0xdd480]  # __data_end__+0x963d
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x11123e],0x0  # g_telescope
    je L13ad2
L141d2:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x10
    jbe L143ce
    mov    r8d,0x11
    lea    rdx,[rip+0xdd455]  # __data_end__+0x964d
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    BYTE PTR [rip+0x111201],0x0  # g_piledrive
    je L13adf
L1420d:
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,0x10
    jbe L143f2
    mov    r8d,0x11
    lea    rdx,[rip+0xdd42c]  # __data_end__+0x965f
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r9d,DWORD PTR [rip+0x11128e]  # g_combo
    cmp    r9d,0x1
    jle L13af0
L1424c:
    lea    r8,[rip+0xdd41e]  # __data_end__+0x9671
    mov    edx,0x20
    mov    rcx,rbx
    call snprintf_1390
    mov    rcx,rbx
    call start_of_game+249192  # strlen
    mov    r8,rax
    movabs rax,0x3fffffffffffffff
    sub    rax,QWORD PTR [rsp+0x58]
    cmp    rax,r8
    jb L143e6
    mov    rdx,rbx
    mov    rcx,rbp
    call start_of_game+841744  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    QWORD PTR [rsp+0x58],0x0
    je L13afc
L1429a:
    movss  xmm3,DWORD PTR [rip+0xddee2]  # loadConfig
    mulss  xmm3,DWORD PTR [rip+0x1117ce]  # C+0xd8
    mov    DWORD PTR [rsp+0x38],0x0
    movss  xmm2,DWORD PTR [rip+0xde02a]  # loadConfig
    mov    DWORD PTR [rsp+0x30],0xc8
    mov    DWORD PTR [rsp+0x28],0xff
    addss  xmm2,DWORD PTR [rip+0x1117a2]  # C+0xd4
    mov    DWORD PTR [rsp+0x20],0xff
    movss  xmm1,DWORD PTR [rip+0x11178e]  # C+0xd0
    mov    rcx,QWORD PTR [rsp+0x50]
    call drawText_2d50
    jmp L13afc
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L142f8:
    movss  xmm7,DWORD PTR [rip+0xdddac]  # loadConfig
    mov    r8d,0x1
    lea    rcx,[rip+0xdd20a]  # __data_end__+0x9517
    movups xmm1,xmm7
    jmp L13b62
    nop    DWORD PTR [rax]
L14318:
    movups xmm1,xmm7
    mov    r8d,0x1
    lea    rcx,[rip+0xdd204]  # __data_end__+0x952c
    jmp L13ba6
L1432d:
    lea    rcx,[rip+0xd3e77]  # __data_end__+0x1ab
    lea    rdi,[rsp+0x70]
    call start_of_game+933824  # std::__throw_length_error
L1433e:
    lea    rcx,[rip+0xd3e66]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L1434a:
    lea    rcx,[rip+0xd3e5a]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L14356:
    lea    rcx,[rip+0xd3e4e]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L14362:
    lea    rcx,[rip+0xd3e42]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L1436e:
    lea    rcx,[rip+0xd3e36]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L1437a:
    lea    rcx,[rip+0xd3e2a]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L14386:
    lea    rcx,[rip+0xd3e1e]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L14392:
    lea    rcx,[rip+0xd3e12]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L1439e:
    lea    rcx,[rip+0xd3e06]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L143aa:
    lea    rcx,[rip+0xd3dfa]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L143b6:
    lea    rcx,[rip+0xd3dee]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L143c2:
    lea    rcx,[rip+0xd3de2]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L143ce:
    lea    rcx,[rip+0xd3dd6]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L143da:
    lea    rcx,[rip+0xd3dca]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L143e6:
    lea    rcx,[rip+0xd3dbe]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
L143f2:
    lea    rcx,[rip+0xd3db2]  # __data_end__+0x1ab
    call start_of_game+933824  # std::__throw_length_error
    mov    rbx,rax
    jmp L1440e
    mov    rcx,rdi
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L1440e:
    mov    rcx,rbp
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    nop

# RVA 014420  cdStart(char const*, int)
cdStart_14420:
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x50
    cmp    BYTE PTR [rip+0x11237f],0x0  # C+0xe10
    mov    rsi,rcx
    mov    ebx,edx
    je L1443c
    test   edx,edx
    jg L14450
L1443c:
    add    rsp,0x50
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14450:
    call   QWORD PTR [rip+0x116fba]  # __imp_GetTickCount
    lea    rbp,[rsp+0x40]
    mov    rcx,rsi
    lea    r12,[rsp+0x30]
    mov    QWORD PTR [rsp+0x30],rbp
    add    ebx,eax
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x28],rax
    mov    rdi,rax
    cmp    rax,0xf
    ja L144d8
    cmp    rax,0x1
    je L14518
    mov    rdx,rbp
    test   rax,rax
    jne L14530
L14493:
    mov    QWORD PTR [rsp+0x38],rax
    lea    rcx,[rip+0x110f21]  # g_cdUntil
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    rdx,r12
    call start_of_game+881840  # std::__detail::_Map_base<std::__cxx11::basic_string<char, std::c
    mov    rcx,QWORD PTR [rsp+0x30]
    mov    DWORD PTR [rax],ebx
    cmp    rcx,rbp
    je L1443c
    mov    rax,QWORD PTR [rsp+0x40]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    nop
    add    rsp,0x50
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L144d8:
    mov    rcx,r12
    lea    rdx,[rsp+0x28]
    xor    r8d,r8d
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x30],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x28]
    mov    QWORD PTR [rsp+0x40],rax
L144fa:
    mov    rdx,rsi
    mov    r8,rdi
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x28]
    mov    rdx,QWORD PTR [rsp+0x30]
    jmp L14493
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L14518:
    movzx  edx,BYTE PTR [rsi]
    mov    BYTE PTR [rsp+0x40],dl
    mov    rdx,rbp
    jmp L14493
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14530:
    mov    rcx,rbp
    jmp L144fa
    mov    rbx,rax
    mov    rcx,r12
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 014550  animState(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)
animState_14550:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    mov    rsi,QWORD PTR [rcx]
    mov    rbx,rcx
    movabs rcx,0xd031a9162d01088c
    call   QWORD PTR [rip+0x112693]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x112682]  # nativePush64
    call   QWORD PTR [rip+0x112674]  # nativeCall
    mov    rdx,rax
    mov    eax,0x1
    mov    edx,DWORD PTR [rdx]
    test   edx,edx
    je L14598
L1458a:
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14598:
    call   QWORD PTR [rip+0x116e72]  # __imp_GetTickCount
    lea    rdi,[rip+0x110c9b]  # g_animReq
    mov    rdx,rbx
    mov    rcx,rdi
    mov    esi,eax
    call start_of_game+659408  # std::_Hashtable<std::__cxx11::basic_string<char, std::char_trait
    test   rax,rax
    je L14620
    sub    esi,DWORD PTR [rax+0x28]
    cmp    esi,0xbb8
    ja L145f0
L145c2:
    movabs rcx,0xd3bd40951412fef6
    mov    rbx,QWORD PTR [rbx]
    call   QWORD PTR [rip+0x11262b]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11261a]  # nativePush64
    call   QWORD PTR [rip+0x11260c]  # nativeCall
    xor    eax,eax
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    xchg   ax,ax
L145f0:
    movzx  eax,BYTE PTR [rip+0x110be9]  # guard variable for animState
    test   al,al
    je L14630
L145fb:
    lea    rsi,[rip+0x110bfe]  # animState
    mov    rdx,rbx
    mov    rcx,rsi
    call start_of_game+881312  # std::__detail::_Map_base<std::__cxx11::basic_string<char, std::c
    cmp    BYTE PTR [rax],0x0
    je L146b0
L14616:
    mov    eax,0xffffffff
    jmp L1458a
L14620:
    mov    rdx,rbx
    mov    rcx,rdi
    call start_of_game+882288  # std::__detail::_Map_base<std::__cxx11::basic_string<char, std::c
    mov    DWORD PTR [rax],esi
    jmp L145c2
    nop
L14630:
    lea    rsi,[rip+0x110ba9]  # guard variable for animState
    mov    rcx,rsi
    call start_of_game+928576  # __cxa_guard_acquire
    test   eax,eax
    je L145fb
    lea    rax,[rip+0x110be6]  # animState
    lea    rcx,[rip+0xfffffffffffedbaf]  # __tcf_0
    mov    QWORD PTR [rip+0x110bac],0x1  # animState
    mov    QWORD PTR [rip+0x110b9d],rax  # animState
    mov    QWORD PTR [rip+0x110ba2],0x0  # animState
    mov    QWORD PTR [rip+0x110b9f],0x0  # animState
    mov    DWORD PTR [rip+0x110b9d],0x3f800000  # animState
    mov    QWORD PTR [rip+0x110b9a],0x0  # animState
    mov    QWORD PTR [rip+0x110b97],0x0  # animState
    call start_of_game-48  # atexit
    mov    rcx,rsi
    call start_of_game+929152  # __cxa_guard_release
    jmp L145fb
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L146b0:
    mov    rdx,rbx
    mov    rcx,rsi
    call start_of_game+881312  # std::__detail::_Map_base<std::__cxx11::basic_string<char, std::c
    mov    rdx,QWORD PTR [rbx]
    lea    rcx,[rip+0xdd02b]  # __data_end__+0x96f0
    mov    BYTE PTR [rax],0x1
    call LOG_13b0
    jmp L14616
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]

# RVA 0146e0  playAnim(int, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int)
playAnim_146e0:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    r12,QWORD PTR [r8]
    mov    r13,QWORD PTR [rdx]
    mov    ebx,ecx
    mov    rsi,rdx
    mov    rdi,r8
    mov    ebp,r9d
    movabs rcx,0x1f0b79228e461ec9
    call   QWORD PTR [rip+0x1124f3]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x1124e2]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x1124d9]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x1124d0]  # nativePush64
    mov    ecx,0x3
    call   QWORD PTR [rip+0x1124c5]  # nativePush64
    call   QWORD PTR [rip+0x1124b7]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L14750
L1473f:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    ret
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L14750:
    mov    rcx,rsi
    call animState_14550
    cmp    eax,0x1
    jne L1473f
    movabs rcx,0xea47fe3719165b94
    mov    r12,QWORD PTR [rsi]
    mov    rsi,QWORD PTR [rdi]
    call   QWORD PTR [rip+0x11248d]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11247c]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x112473]  # nativePush64
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11246a]  # nativePush64
    mov    ecx,0x41000000
    call   QWORD PTR [rip+0x11245f]  # nativePush64
    mov    ecx,0xc1000000
    call   QWORD PTR [rip+0x112454]  # nativePush64
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x112449]  # nativePush64
    mov    ecx,ebp
    call   QWORD PTR [rip+0x112441]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x112439]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x112431]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x112429]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x112421]  # nativePush64
    nop
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    rex.W jmp QWORD PTR [rip+0x112405]  # nativeCall
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 0147f0  oneShot(int, Cfg::Anim const&, PendingKind, int, int)
oneShot_147f0:
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    cmp    QWORD PTR [rdx+0x8],0x0
    mov    ebp,ecx
    mov    rbx,rdx
    mov    esi,r8d
    mov    edi,r9d
    je L1481d
    mov    rcx,rdx
    call animState_14550
    cmp    eax,0x1
    je L14860
L1481d:
    mov    DWORD PTR [rip+0x110ab9],esi  # g_pending
    call   QWORD PTR [rip+0x116be7]  # __imp_GetTickCount
    cmp    QWORD PTR [rbx+0x8],0x0
    mov    DWORD PTR [rip+0x110aa4],eax  # g_pendingAt
    jne L14850
L14836:
    mov    DWORD PTR [rip+0x110a98],edi  # g_pendingEnt
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    ret
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L14850:
    mov    rcx,rbx
    call animState_14550
    jmp L14836
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14860:
    movabs rcx,0xe1ef3c1216aff2cd
    call   QWORD PTR [rip+0x112390]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11237f]  # nativePush64
    call   QWORD PTR [rip+0x112371]  # nativeCall
    mov    r12d,DWORD PTR [rbx+0x40]
    mov    r13,QWORD PTR [rbx+0x20]
    movabs rcx,0xea47fe3719165b94
    mov    r14,QWORD PTR [rbx]
    call   QWORD PTR [rip+0x112366]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x112355]  # nativePush64
    mov    rcx,r14
    call   QWORD PTR [rip+0x11234c]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x112343]  # nativePush64
    mov    ecx,0x41000000
    call   QWORD PTR [rip+0x112338]  # nativePush64
    mov    ecx,0xc1000000
    call   QWORD PTR [rip+0x11232d]  # nativePush64
    movsxd rcx,DWORD PTR [rsp+0x80]
    call   QWORD PTR [rip+0x11231f]  # nativePush64
    mov    ecx,r12d
    call   QWORD PTR [rip+0x112316]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11230e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x112306]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1122fe]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1122f6]  # nativePush64
    call   QWORD PTR [rip+0x1122e8]  # nativeCall
    mov    rbp,QWORD PTR [rip+0x116b01]  # __imp_GetTickCount
    call   rbp
    add    eax,DWORD PTR [rsp+0x80]
    mov    DWORD PTR [rip+0x1109be],esi  # g_pending
    mov    DWORD PTR [rip+0x1109ac],eax  # g_animLockUntil
    call   rbp
    add    eax,DWORD PTR [rbx+0x44]
    mov    DWORD PTR [rip+0x1109a9],eax  # g_pendingAt
    jmp L14836
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop

# RVA 014940  tickLift(int)
tickLift_14940:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x128
    movups XMMWORD PTR [rsp+0xd0],xmm6
    movups XMMWORD PTR [rsp+0xe0],xmm7
    movups XMMWORD PTR [rsp+0xf0],xmm8
    movups XMMWORD PTR [rsp+0x100],xmm9
    movups XMMWORD PTR [rsp+0x110],xmm10
    mov    edx,DWORD PTR [rip+0x1110a0]  # C+0x84
    mov    ebx,ecx
    mov    ecx,DWORD PTR [rip+0x11102c]  # C+0x18
    call actJust_2f60
    test   al,al
    je L14a58
    mov    edi,DWORD PTR [rip+0x110b61]  # g_carried
    test   edi,edi
    je L14aa8
    mov    r15d,DWORD PTR [rip+0x11092e]  # g_pending
    test   r15d,r15d
    jne L14a62
    lea    rcx,[rsp+0xb0]
    call camDir_2590
    mov    r14d,DWORD PTR [rip+0x110b5d]  # g_flight
    test   r14d,r14d
    je L15010
L149d4:
    mov    DWORD PTR [rip+0x1108fe],0x4  # g_pending
    call   QWORD PTR [rip+0x116a2c]  # __imp_GetTickCount
    mov    esi,DWORD PTR [rip+0x110b16]  # g_carried
    mov    DWORD PTR [rip+0x1108e8],eax  # g_pendingAt
    mov    DWORD PTR [rip+0x1108de],esi  # g_pendingEnt
    test   esi,esi
    je L14a62
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14a00:
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x1121f0]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x1121e0]  # nativePush64
    call   QWORD PTR [rip+0x1121d2]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    jne L14c90
    mov    DWORD PTR [rip+0x110ace],0x0  # g_carried
    jmp L14a62
L14a34:
    mov    rdx,QWORD PTR [rsp+0xc0]
    mov    esi,DWORD PTR [rip+0x110abe]  # g_carried
    test   r15,r15
    je L14a5e
    sub    rdx,r15
    mov    rcx,r15
    call start_of_game+927136  # operator delete
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14a58:
    mov    esi,DWORD PTR [rip+0x110aa2]  # g_carried
L14a5e:
    test   esi,esi
    jne L14a00
L14a62:
    movups xmm6,XMMWORD PTR [rsp+0xd0]
    movups xmm7,XMMWORD PTR [rsp+0xe0]
    movups xmm8,XMMWORD PTR [rsp+0xf0]
    movups xmm9,XMMWORD PTR [rsp+0x100]
    movups xmm10,XMMWORD PTR [rsp+0x110]
    add    rsp,0x128
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L14aa8:
    movabs rcx,0x997abd671d25ca0b
    mov    esi,ebx
    call   QWORD PTR [rip+0x112146]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x112135]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11212d]  # nativePush64
    call   QWORD PTR [rip+0x11211f]  # nativeCall
    mov    r12d,DWORD PTR [rax]
    test   r12d,r12d
    jne L14a58
    movabs r12,0x4f8644af03d0e0d6
    mov    DWORD PTR [rsp+0x68],0x0
    mov    rcx,r12
    call   QWORD PTR [rip+0x112108]  # nativeInit
    call   QWORD PTR [rip+0x1120f2]  # nativeCall
    movabs rcx,0x2e397fd2ecd37c87
    mov    ebp,DWORD PTR [rax]
    call   QWORD PTR [rip+0x1120f0]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x1120e0]  # nativePush64
    call   QWORD PTR [rip+0x1120d2]  # nativeCall
    mov    ebp,DWORD PTR [rax]
    test   ebp,ebp
    je L14dc8
    mov    rcx,r12
    call   QWORD PTR [rip+0x1120cf]  # nativeInit
    call   QWORD PTR [rip+0x1120b9]  # nativeCall
    movabs rcx,0x2975c866e6713290
    mov    ebp,DWORD PTR [rax]
    call   QWORD PTR [rip+0x1120b7]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x1120a7]  # nativePush64
    lea    rcx,[rsp+0x68]
    call   QWORD PTR [rip+0x11209c]  # nativePush64
    call   QWORD PTR [rip+0x11208e]  # nativeCall
    mov    r11d,DWORD PTR [rax]
    test   r11d,r11d
    je L14dc8
    mov    edx,DWORD PTR [rsp+0x68]
    test   edx,edx
    je L14dc8
    movabs rcx,0x524ac5ecea15343e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L14dc8
    mov    edi,DWORD PTR [rsp+0x68]
    nop    DWORD PTR [rax]
L14b98:
    test   edi,edi
    je L14a58
    movabs rcx,0x7239b21a38f536ba
    mov    edx,edi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L14a58
    mov    r8d,DWORD PTR [rip+0x11071c]  # g_pending
    test   r8d,r8d
    jne L14a62
    movabs rsi,0x3fef770d40960d5a
    lea    rcx,[rsp+0xb0]
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rdx,rsi
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    lea    rcx,[rsp+0x90]
    mov    r8d,edi
    mov    rdx,rsi
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm1,DWORD PTR [rsp+0x98]
    subss  xmm1,DWORD PTR [rsp+0xb8]
    movss  xmm0,DWORD PTR [rsp+0x90]
    subss  xmm0,DWORD PTR [rsp+0xb0]
    xorps  xmm0,XMMWORD PTR [rip+0xdd490]  # loadConfig
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xdd6b3]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    mov    ecx,DWORD PTR [rip+0x1108d0]  # g_flight
    test   ecx,ecx
    jne L1518d
    mov    DWORD PTR [rsp+0x20],0x640
    mov    r9d,edi
    mov    r8d,0x3
    mov    ecx,ebx
    lea    rdx,[rip+0x111db6]  # C+0x1090
    call oneShot_147f0
    mov    esi,DWORD PTR [rip+0x11087b]  # g_carried
    jmp L14a5e
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14c90:
    movabs rsi,0xfe99b66d079cf6bc
    mov    rcx,rsi
    call   QWORD PTR [rip+0x111f5d]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x111f4d]  # nativePush64
    mov    ecx,0x17
    call   QWORD PTR [rip+0x111f42]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x111f37]  # nativePush64
    call   QWORD PTR [rip+0x111f29]  # nativeCall
    mov    rcx,rsi
    call   QWORD PTR [rip+0x111f30]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x111f20]  # nativePush64
    mov    ecx,0x18
    call   QWORD PTR [rip+0x111f15]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x111f0a]  # nativePush64
    call   QWORD PTR [rip+0x111efc]  # nativeCall
    call   QWORD PTR [rip+0x116716]  # __imp_GetTickCount
    cmp    eax,DWORD PTR [rip+0x1105d0]  # g_animLockUntil
    jb L14a62
    movabs rcx,0xd5037ba82e12416f
    call   QWORD PTR [rip+0x111eea]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x111eda]  # nativePush64
    call   QWORD PTR [rip+0x111ecc]  # nativeCall
    lea    rdx,[rip+0x111d4d]  # C+0x10d8
    movss  xmm0,DWORD PTR [rax]
    mov    eax,DWORD PTR [rip+0x1107f3]  # g_flight
    test   eax,eax
    jne L14d5f
    add    rdx,0x90
    comiss xmm0,DWORD PTR [rip+0xdd53d]  # loadConfig
    ja L14d5f
    comiss xmm0,DWORD PTR [rip+0xdd578]  # loadConfig
    lea    rax,[rdx-0x90]
    lea    rdx,[rdx-0x48]
    cmovbe rdx,rax
L14d5f:
    cmp    QWORD PTR [rdx+0x8],0x0
    je L14a62
    cmp    QWORD PTR [rdx+0x28],0x0
    je L14a62
    mov    r9d,DWORD PTR [rdx+0x40]
    lea    r8,[rdx+0x20]
    mov    ecx,ebx
    movups xmm6,XMMWORD PTR [rsp+0xd0]
    movups xmm7,XMMWORD PTR [rsp+0xe0]
    movups xmm8,XMMWORD PTR [rsp+0xf0]
    movups xmm9,XMMWORD PTR [rsp+0x100]
    movups xmm10,XMMWORD PTR [rsp+0x110]
    add    rsp,0x128
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    jmp playAnim_146e0
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L14dc8:
    movabs rcx,0x14d6f5678d8f1b37
    call   QWORD PTR [rip+0x111e28]  # nativeInit
    call   QWORD PTR [rip+0x111e12]  # nativeCall
    lea    rcx,[rsp+0x70]
    movss  xmm9,DWORD PTR [rax]
    movss  xmm7,DWORD PTR [rax+0x8]
    movss  xmm8,DWORD PTR [rax+0x10]
    call camDir_2590
    movss  xmm0,DWORD PTR [rsp+0x70]
    movss  xmm4,DWORD PTR [rsp+0x78]
    lea    rax,[rsp+0x6c]
    movss  xmm6,DWORD PTR [rip+0xdd353]  # loadConfig
    addss  xmm6,DWORD PTR [rip+0x110e27]  # C+0x2a0
    mov    QWORD PTR [rsp+0x40],rax
    lea    rax,[rsp+0x90]
    movss  xmm5,DWORD PTR [rsp+0x80]
    movups xmm3,xmm0
    movups xmm1,xmm4
    mov    QWORD PTR [rsp+0x38],rax
    movss  xmm10,DWORD PTR [rip+0xdd34d]  # loadConfig
    mov    DWORD PTR [rsp+0x30],ebx
    mulss  xmm4,xmm6
    movups xmm2,xmm5
    mov    QWORD PTR [rsp+0x90],0x0
    mulss  xmm5,xmm6
    mov    DWORD PTR [rsp+0x6c],0x0
    mulss  xmm3,xmm6
    mov    QWORD PTR [rsp+0x98],0x0
    mulss  xmm2,xmm10
    mov    QWORD PTR [rsp+0xa0],0x0
    mulss  xmm1,xmm10
    mulss  xmm0,xmm10
    addss  xmm4,xmm7
    addss  xmm5,xmm8
    addss  xmm3,xmm9
    addss  xmm2,xmm8
    movss  DWORD PTR [rsp+0x20],xmm4
    addss  xmm1,xmm7
    movss  DWORD PTR [rsp+0x28],xmm5
    addss  xmm0,xmm9
    call raycast_1a50
    test   al,al
    jne L15090
    lea    rax,[rsp+0xb0]
    mov    QWORD PTR [rsp+0x58],rax
    mov    rax,QWORD PTR [rip+0x111d26]  # nativeInit
L14eda:
    movabs rcx,0x3fef770d40960d5a
    call   rax
    mov    rcx,rsi
    call   QWORD PTR [rip+0x111d09]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x111cfe]  # nativePush64
    call   QWORD PTR [rip+0x111cf0]  # nativeCall
    mov    rcx,QWORD PTR [rsp+0x58]
    movss  xmm6,DWORD PTR [rip+0x110d33]  # C+0x2a0
    movss  xmm7,DWORD PTR [rax]
    movss  xmm9,DWORD PTR [rax+0x8]
    movss  xmm8,DWORD PTR [rax+0x10]
    call allVehicles_6e20
    mov    r15,QWORD PTR [rsp+0xb0]
    mov    r13,QWORD PTR [rsp+0xb8]
    cmp    r15,r13
    je L14a34
    movabs r14,0x7239b21a38f536ba
    mov    rsi,r15
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L14f50:
    mov    ebp,DWORD PTR [rsi]
    mov    rcx,r14
    call   QWORD PTR [rip+0x111ca5]  # nativeInit
    mov    r12d,ebp
    mov    rcx,r12
    call   QWORD PTR [rip+0x111c91]  # nativePush64
    call   QWORD PTR [rip+0x111c83]  # nativeCall
    mov    r9d,DWORD PTR [rax]
    test   r9d,r9d
    je L14fe0
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x111c7b]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x111c6a]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x111c5f]  # nativePush64
    call   QWORD PTR [rip+0x111c51]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm1,DWORD PTR [rax]
    movss  xmm0,DWORD PTR [rax+0x10]
    subss  xmm2,xmm9
    subss  xmm1,xmm7
    subss  xmm0,xmm8
    mulss  xmm1,xmm1
    mulss  xmm2,xmm2
    mulss  xmm0,xmm0
    addss  xmm1,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm6,xmm0
    minss  xmm0,xmm6
    cmova  edi,ebp
    movups xmm6,xmm0
L14fe0:
    add    rsi,0x4
    cmp    r13,rsi
    jne L14f50
    test   r15,r15
    je L14b98
    mov    rdx,QWORD PTR [rsp+0xc0]
    mov    rcx,r15
    sub    rdx,r15
    call start_of_game+927136  # operator delete
    jmp L14b98
    xchg   ax,ax
L15010:
    movss  xmm0,DWORD PTR [rsp+0xb0]
    xorps  xmm0,XMMWORD PTR [rip+0xdd0a0]  # loadConfig
    movss  xmm1,DWORD PTR [rsp+0xb8]
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xdd2ba]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    mov    r13d,DWORD PTR [rip+0x1104d6]  # g_flight
    test   r13d,r13d
    jne L149d4
    mov    DWORD PTR [rsp+0x20],0x44c
    mov    r9d,DWORD PTR [rip+0x110496]  # g_carried
    mov    r8d,0x4
    mov    ecx,ebx
    lea    rdx,[rip+0x111ad7]  # C+0x11b0
    call oneShot_147f0
    mov    esi,DWORD PTR [rip+0x11047c]  # g_carried
    jmp L14a5e
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L15090:
    mov    ebp,DWORD PTR [rsp+0x6c]
    lea    rdx,[rsp+0xb0]
    mov    rax,QWORD PTR [rip+0x111b5d]  # nativeInit
    mov    QWORD PTR [rsp+0x58],rdx
    test   ebp,ebp
    je L14eda
    movabs rcx,0x6ac7003fa6e5575e
    call   rax
    mov    ecx,ebp
    call   QWORD PTR [rip+0x111b34]  # nativePush64
    call   QWORD PTR [rip+0x111b26]  # nativeCall
    mov    r10d,DWORD PTR [rax]
    test   r10d,r10d
    jne L150f5
    movabs rcx,0x8d68c8fd0faca94e
    mov    edx,DWORD PTR [rsp+0x6c]
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L150f5
L150e9:
    mov    rax,QWORD PTR [rip+0x111b10]  # nativeInit
    jmp L14eda
L150f5:
    lea    rax,[rsp+0xb0]
    mov    r9d,0x1
    mov    r8d,ebx
    movabs rdx,0x3fef770d40960d5a
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x58],rax
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm2,DWORD PTR [rsp+0x98]
    movss  xmm0,DWORD PTR [rsp+0x90]
    subss  xmm2,DWORD PTR [rsp+0xb8]
    subss  xmm0,DWORD PTR [rsp+0xb0]
    movss  xmm1,DWORD PTR [rsp+0xa0]
    subss  xmm1,DWORD PTR [rsp+0xc0]
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    movss  xmm1,DWORD PTR [rip+0xdd0c9]  # loadConfig
    addss  xmm1,DWORD PTR [rip+0x110ac9]  # C+0x2a0
    sqrtss xmm0,xmm0
    comiss xmm1,xmm0
    jbe L150e9
    mov    edi,DWORD PTR [rsp+0x6c]
    jmp L14b98
L1518d:
    mov    DWORD PTR [rip+0x110145],0x3  # g_pending
    call   QWORD PTR [rip+0x116273]  # __imp_GetTickCount
    mov    DWORD PTR [rip+0x110131],edi  # g_pendingEnt
    mov    DWORD PTR [rip+0x11012f],eax  # g_pendingAt
    jmp L14a58
    mov    rcx,QWORD PTR [rsp+0x58]
    mov    rbx,rax
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop
