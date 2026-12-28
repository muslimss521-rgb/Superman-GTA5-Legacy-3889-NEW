
# RVA 020a20  tickFlight(int, float)
tickFlight_20a20:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x1a8
    movups XMMWORD PTR [rsp+0x100],xmm6
    movups XMMWORD PTR [rsp+0x110],xmm7
    movups XMMWORD PTR [rsp+0x120],xmm8
    movups XMMWORD PTR [rsp+0x130],xmm9
    movups XMMWORD PTR [rsp+0x140],xmm10
    movups XMMWORD PTR [rsp+0x150],xmm11
    movups XMMWORD PTR [rsp+0x160],xmm12
    movups XMMWORD PTR [rsp+0x170],xmm13
    movups XMMWORD PTR [rsp+0x180],xmm14
    movups XMMWORD PTR [rsp+0x190],xmm15
    mov    rax,QWORD PTR [rip+0xd18ce]  # loadConfig
    movdqu xmm0,XMMWORD PTR [rip+0xd1936]  # loadConfig
    movabs rbp,0xfe99b66d079cf6bc
    mov    QWORD PTR [rsp+0xf0],rax
    lea    r14,[rsp+0xe0]
    mov    ebx,ecx
    movups xmm13,xmm1
    movups XMMWORD PTR [rsp+0xe0],xmm0
    mov    rsi,r14
    lea    r12,[rsp+0xf8]
    nop    DWORD PTR [rax]
L20ad0:
    mov    edi,DWORD PTR [rsi]
    add    rsi,0x4
    mov    rcx,rbp
    call   QWORD PTR [rip+0x106121]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106111]  # nativePush64
    mov    ecx,edi
    call   QWORD PTR [rip+0x106109]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1060fe]  # nativePush64
    call   QWORD PTR [rip+0x1060f0]  # nativeCall
    cmp    rsi,r12
    jne L20ad0
    movabs rsi,0x11e65974a982637c
    mov    rcx,rsi
    call   QWORD PTR [rip+0x1060e8]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1060d8]  # nativePush64
    mov    ecx,0x1e
    call   QWORD PTR [rip+0x1060cd]  # nativePush64
    call   QWORD PTR [rip+0x1060bf]  # nativeCall
    mov    rcx,rsi
    movss  xmm14,DWORD PTR [rax]
    call   QWORD PTR [rip+0x1060c1]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1060b1]  # nativePush64
    mov    ecx,0x1f
    call   QWORD PTR [rip+0x1060a6]  # nativePush64
    call   QWORD PTR [rip+0x106098]  # nativeCall
    mov    edx,DWORD PTR [rip+0x104eb2]  # C+0x70
    mov    ecx,DWORD PTR [rip+0x104e40]  # C+0x4
    movss  xmm10,DWORD PTR [rip+0xd1553]  # loadConfig
    movss  xmm7,DWORD PTR [rax]
    call actDown_2ef0
    mov    edx,DWORD PTR [rip+0x104e98]  # C+0x74
    mov    ecx,DWORD PTR [rip+0x104e26]  # C+0x8
    mov    r12d,eax
    movups xmm12,xmm7
    call actDown_2ef0
    mov    edx,DWORD PTR [rip+0x104e84]  # C+0x78
    mov    ecx,DWORD PTR [rip+0x104e12]  # C+0xc
    xorps  xmm12,xmm10
    mov    edi,eax
    call actDown_2ef0
    lea    rcx,[rsp+0x80]
    mov    esi,eax
    call camDir_2590
    movss  xmm11,DWORD PTR [rsp+0x80]
    movss  xmm6,DWORD PTR [rsp+0x88]
    movabs rcx,0x837765a25378f0bb
    call   QWORD PTR [rip+0x106029]  # nativeInit
    mov    ecx,0x2
    call   QWORD PTR [rip+0x106016]  # nativePush64
    call   QWORD PTR [rip+0x106008]  # nativeCall
    movups xmm0,xmm11
    movups xmm1,xmm6
    mulss  xmm1,xmm6
    movss  xmm8,DWORD PTR [rax+0x10]
    mulss  xmm0,xmm11
    addss  xmm0,xmm1
    pxor   xmm1,xmm1
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xd1493]  # loadConfig
    jbe L213a0
    movss  xmm9,DWORD PTR [rip+0xd1488]  # loadConfig
    movups xmm2,xmm6
    movups xmm1,xmm9
    divss  xmm1,xmm0
    mulss  xmm2,xmm1
    mulss  xmm1,xmm11
    xorps  xmm1,xmm10
    movups xmm0,xmm1
L20c3f:
    movss  xmm15,DWORD PTR [rip+0xd14a8]  # loadConfig
    movups xmm1,xmm14
    andps  xmm1,xmm15
    comiss xmm1,DWORD PTR [rip+0xd1489]  # loadConfig
    ja L21300
    andps  xmm7,xmm15
    comiss xmm7,DWORD PTR [rip+0xd1478]  # loadConfig
    ja L21300
    pxor   xmm12,xmm12
    mov    ebp,r12d
    xor    r13d,r13d
    or     ebp,edi
    movups xmm11,xmm12
    movups xmm7,xmm12
L20c83:
    test   r12b,r12b
    je L20c90
    addss  xmm7,DWORD PTR [rip+0x104df4]  # C+0xe4
L20c90:
    test   dil,dil
    je L20c9d
    subss  xmm7,DWORD PTR [rip+0x104de7]  # C+0xe4
L20c9d:
    movss  xmm1,DWORD PTR [rip+0xd143f]  # loadConfig
    movss  xmm0,DWORD PTR [rip+0x104ddb]  # C+0xe8
    movss  xmm2,DWORD PTR [rip+0x104dd7]  # C+0xec
    mulss  xmm1,xmm13
    test   r13b,r13b
    je L20cc2
    movups xmm2,xmm0
L20cc2:
    movss  xmm3,DWORD PTR [rip+0xd1716]  # loadConfig
    movsd  xmm0,QWORD PTR [rip+0xd16ee]  # loadConfig
    comiss xmm3,xmm2
    ja L20cf4
    comiss xmm2,DWORD PTR [rip+0xd1706]  # loadConfig
    movsd  xmm0,QWORD PTR [rip+0xd16e2]  # loadConfig
    ja L20cf4
    movups xmm0,xmm9
    subss  xmm0,xmm2
    cvtss2sd xmm0,xmm0
L20cf4:
    cvtss2sd xmm1,xmm1
    call start_of_game+211232  # pow
    movups xmm1,xmm9
    movss  xmm2,DWORD PTR [rip+0x10480f]  # g_vel+0x8
    movss  xmm3,DWORD PTR [rip+0x10480f]  # g_vel+0x10
    cvtsd2ss xmm0,xmm0
    subss  xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0x1047ef]  # g_vel
    mov    DWORD PTR [rip+0x1047e9],0x0  # g_vel+0x4
    subss  xmm11,xmm2
    subss  xmm7,xmm3
    subss  xmm12,xmm0
    mov    DWORD PTR [rip+0x1047d9],0x0  # g_vel+0xc
    mov    DWORD PTR [rip+0x1047d7],0x0  # g_vel+0x14
    mulss  xmm11,xmm1
    mulss  xmm7,xmm1
    mulss  xmm12,xmm1
    addss  xmm11,xmm2
    addss  xmm7,xmm3
    addss  xmm12,xmm0
    movss  DWORD PTR [rip+0x1047a6],xmm11  # g_vel+0x8
    movss  DWORD PTR [rip+0x1047a6],xmm7  # g_vel+0x10
    movss  DWORD PTR [rip+0x10478d],xmm12  # g_vel
    test   bpl,bpl
    je L21460
L20d8c:
    cmp    BYTE PTR [rip+0x104767],0x0  # g_bulletTime
    je L20dd9
    cmp    BYTE PTR [rip+0x104fcd],0x0  # C+0x3c9
    je L20dd9
    movss  xmm1,DWORD PTR [rip+0x104f9a]  # C+0x3a0
    movss  xmm2,DWORD PTR [rip+0xd1332]  # loadConfig
    movss  xmm0,DWORD PTR [rip+0xd1496]  # loadConfig
    comiss xmm2,xmm1
    ja L20dc3
    movups xmm0,xmm9
    divss  xmm0,xmm1
L20dc3:
    mulss  xmm0,DWORD PTR [rip+0x104fbd]  # C+0x3e8
    mulss  xmm7,xmm0
    mulss  xmm11,xmm0
    mulss  xmm12,xmm0
L20dd9:
    movabs rcx,0x1c99bb7b6e96d16f
    mov    ebp,ebx
    call   QWORD PTR [rip+0x105e15]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x105e04]  # nativePush64
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x105df9]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x105dee]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x105de4]  # nativePush64
    call   QWORD PTR [rip+0x105dd6]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0x1046ee]  # g_vel
    movss  xmm2,DWORD PTR [rip+0x1046ee]  # g_vel+0x8
    movss  xmm1,DWORD PTR [rip+0x1046ee]  # g_vel+0x10
    mulss  xmm2,xmm2
    mulss  xmm0,xmm0
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    movss  xmm2,DWORD PTR [rip+0x105d56]  # C+0x1200
    addss  xmm0,xmm1
    movss  xmm1,DWORD PTR [rip+0xd132a]  # loadConfig
    movups xmm7,xmm0
    sqrtss xmm7,xmm7
    movups xmm0,xmm7
    divss  xmm0,DWORD PTR [rip+0x104c14]  # C+0xdc
    comiss xmm1,xmm0
    movss  DWORD PTR [rip+0x10440d],xmm7  # g_hudSpeed
    ja L21450
    comiss xmm0,DWORD PTR [rip+0xd1444]  # loadConfig
    jbe L20e8a
    movss  xmm0,DWORD PTR [rip+0xd143a]  # loadConfig
L20e8a:
    mulss  xmm2,xmm0
    xor    edx,edx
    lea    rcx,[rip+0xd0927]  # __data_end__+0x97be
    comiss xmm7,DWORD PTR [rip+0xd12c2]  # loadConfig
    seta   dl
    call sfxLoop_17430
    movss  xmm0,DWORD PTR [rip+0xd12e6]  # loadConfig
    comiss xmm0,xmm7
    ja L21420
    movzx  eax,BYTE PTR [rip+0x104646]  # g_wasSonic
    test   r13b,r13b
    je L21928
    test   sil,sil
    je L21928
    test   al,al
    je L21560
L20ed8:
    mov    DWORD PTR [rsp+0x5c],0x3
L20ee0:
    comiss xmm7,DWORD PTR [rip+0xd12ad]  # loadConfig
    mov    eax,DWORD PTR [rsp+0x5c]
    mov    DWORD PTR [rip+0x104637],eax  # g_flight
    jbe L21990
    movss  xmm6,DWORD PTR [rip+0x104611]  # g_vel
    mov    esi,0xc2aa0000
    movss  xmm12,DWORD PTR [rip+0x10460b]  # g_vel+0x8
    movups xmm0,xmm6
    movups xmm1,xmm12
    xorps  xmm0,xmm10
    call start_of_game+210784  # atan2f
    mulss  xmm6,xmm6
    movss  xmm11,DWORD PTR [rip+0xd13c6]  # loadConfig
    movss  xmm1,DWORD PTR [rip+0xd13ea]  # loadConfig
    mulss  xmm12,xmm12
    mulss  xmm0,xmm11
    addss  xmm6,xmm12
    movups xmm8,xmm0
    sqrtss xmm6,xmm6
    movups xmm0,xmm6
    call start_of_game+209728  # fmaxf
    movups xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0x1045c4]  # g_vel+0x10
    call start_of_game+210784  # atan2f
    movss  xmm1,DWORD PTR [rip+0xd147f]  # loadConfig
    mulss  xmm0,xmm11
    mulss  xmm0,DWORD PTR [rip+0x104b1e]  # C+0xf4
    comiss xmm1,xmm0
    jbe L214e0
L20f7f:
    movups xmm6,xmm14
    xorps  xmm6,xmm10
    mulss  xmm6,DWORD PTR [rip+0x104b01]  # C+0xf0
L20f8f:
    mulss  xmm13,DWORD PTR [rip+0xd11cc]  # loadConfig
    pxor   xmm0,xmm0
    comiss xmm0,xmm13
    ja L21410
    movups xmm4,xmm9
    minss  xmm4,xmm13
    movups xmm13,xmm4
L20fb3:
    movss  xmm0,DWORD PTR [rip+0x104551]  # g_roll
    movabs rcx,0x8524a8b0171d5e07
    subss  xmm6,xmm0
    mulss  xmm6,xmm13
    addss  xmm6,xmm0
    movss  DWORD PTR [rip+0x104532],xmm6  # g_roll
    call   QWORD PTR [rip+0x105c20]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x105c0f]  # nativePush64
    mov    rcx,rsi
    call   QWORD PTR [rip+0x105c06]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x105bfc]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x105bf1]  # nativePush64
    mov    ecx,0x2
    call   QWORD PTR [rip+0x105be6]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x105bdb]  # nativePush64
    call   QWORD PTR [rip+0x105bcd]  # nativeCall
    mov    r9d,DWORD PTR [rip+0x1044d6]  # g_carried
    test   r9d,r9d
    jne L21123
    call   QWORD PTR [rip+0x10a3d7]  # __imp_GetTickCount
    cmp    eax,DWORD PTR [rip+0x104291]  # g_animLockUntil
    jb L21123
    mov    eax,DWORD PTR [rsp+0x5c]
    lea    r13,[rip+0x104a78]  # C+0x128
    lea    rsi,[r13-0x20]
    cmp    eax,0x1
    je L21077
    cmp    eax,0x3
    lea    r13,[r13+0x40]
    lea    rax,[rsi+0xa0]
    cmove  r13,rax
    lea    rsi,[rsi+0x40]
    lea    rax,[rax-0x20]
    cmove  rsi,rax
L21077:
    movzx  eax,BYTE PTR [rip+0x101122]  # guard variable for tickFlight
    test   al,al
    jne L21099
    lea    r15,[rip+0x101117]  # guard variable for tickFlight
    mov    rcx,r15
    call start_of_game+928576  # __cxa_guard_acquire
    test   eax,eax
    jne L21ada
L21099:
    movzx  eax,BYTE PTR [rip+0x1010c0]  # guard variable for tickFlight
    test   al,al
    jne L210bb
    lea    r15,[rip+0x1010b5]  # guard variable for tickFlight
    mov    rcx,r15
    call start_of_game+928576  # __cxa_guard_acquire
    test   eax,eax
    jne L21a82
L210bb:
    movzx  eax,BYTE PTR [rip+0x10105e]  # guard variable for tickFlight
    test   al,al
    jne L210dd
    lea    r15,[rip+0x101053]  # guard variable for tickFlight
    mov    rcx,r15
    call start_of_game+928576  # __cxa_guard_acquire
    test   eax,eax
    jne L21aae
L210dd:
    movzx  eax,BYTE PTR [rip+0x101004]  # guard variable for tickFlight
    test   al,al
    jne L210ff
    lea    r15,[rip+0x100ff9]  # guard variable for tickFlight
    mov    rcx,r15
    call start_of_game+928576  # __cxa_guard_acquire
    test   eax,eax
    jne L21a56
L210ff:
    mov    rcx,rsi
    call animState_14550
    cmp    eax,0xffffffff
    je L21670
L21110:
    mov    r9d,0x1
    mov    r8,r13
    mov    rdx,rsi
    mov    ecx,ebx
    call playAnim_146e0
L21123:
    movabs r15,0x3fef770d40960d5a
    mov    rcx,r15
    call   QWORD PTR [rip+0x105aca]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x105ab9]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x105aae]  # nativePush64
    call   QWORD PTR [rip+0x105aa0]  # nativeCall
    cmp    BYTE PTR [rip+0x104944],0x0  # C+0xfb
    movss  xmm8,DWORD PTR [rax]
    movss  xmm11,DWORD PTR [rax+0x8]
    movss  xmm6,DWORD PTR [rax+0x10]
    je L21176
    comiss xmm7,DWORD PTR [rip+0x104930]  # C+0x100
    ja L216a0
L21176:
    cmp    BYTE PTR [rip+0x10491d],0x0  # C+0xfa
    je L2118a
    cmp    DWORD PTR [rsp+0x5c],0x3
    je L219a0
L2118a:
    movabs rcx,0x1dd55701034110e5
    call   QWORD PTR [rip+0x105a66]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x105a55]  # nativePush64
    call   QWORD PTR [rip+0x105a47]  # nativeCall
    movss  xmm1,DWORD PTR [rax]
    test   dil,dil
    je L213c0
    movss  xmm0,DWORD PTR [rip+0xd0f7a]  # loadConfig
    comiss xmm0,xmm1
    ja L211fb
    movsxd rax,DWORD PTR [rip+0x1047fa]  # C+0x24
    lea    edx,[rax-0x1]
    cmp    edx,0xfe
    ja L21294
L211d9:
    lea    rdx,[rip+0x104460]  # g_keyPressedEdge
    cmp    BYTE PTR [rdx+rax*1],0x0
    je L213d6
    movss  xmm0,DWORD PTR [rip+0xd0f6e]  # loadConfig
    comiss xmm0,xmm1
    jbe L21294
L211fb:
    movss  xmm0,DWORD PTR [rip+0x10431d]  # g_vel+0x10
L21203:
    mov    edx,DWORD PTR [rip+0x10431f]  # g_flight
    movups xmm7,xmm0
    xorps  xmm7,xmm10
    movss  xmm10,DWORD PTR [rip+0x10496f]  # C+0x1e8
    test   edx,edx
    je L21229
    mov    edx,0x1
    mov    ecx,ebx
    call endFlight_17750
L21229:
    addss  xmm6,DWORD PTR [rip+0xd0ee7]  # loadConfig
    movabs rcx,0xc906a7dab05c8d2b
    call   QWORD PTR [rip+0x1059bf]  # nativeInit
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x1059ac]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x1059a1]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x105997]  # nativePush64
    mov    rcx,r14
    call   QWORD PTR [rip+0x10598e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x105986]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10597e]  # nativePush64
    call   QWORD PTR [rip+0x105970]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L21940
L2128a:
    comiss xmm7,xmm10
    ja L21500
L21294:
    movups xmm6,XMMWORD PTR [rsp+0x100]
    movups xmm7,XMMWORD PTR [rsp+0x110]
    movups xmm8,XMMWORD PTR [rsp+0x120]
    movups xmm9,XMMWORD PTR [rsp+0x130]
    movups xmm10,XMMWORD PTR [rsp+0x140]
    movups xmm11,XMMWORD PTR [rsp+0x150]
    movups xmm12,XMMWORD PTR [rsp+0x160]
    movups xmm13,XMMWORD PTR [rsp+0x170]
    movups xmm14,XMMWORD PTR [rsp+0x180]
    movups xmm15,XMMWORD PTR [rsp+0x190]
    add    rsp,0x1a8
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
L21300:
    movss  xmm7,DWORD PTR [rsp+0x90]
    mulss  xmm6,xmm12
    pxor   xmm1,xmm1
    mulss  xmm0,xmm14
    mulss  xmm7,xmm12
    mulss  xmm2,xmm14
    mulss  xmm12,xmm11
    mulss  xmm1,xmm14
    addss  xmm6,xmm0
    addss  xmm12,xmm2
    addss  xmm7,xmm1
    movups xmm1,xmm6
    mulss  xmm1,xmm6
    movups xmm0,xmm12
    mulss  xmm0,xmm12
    addss  xmm0,xmm1
    movups xmm1,xmm7
    mulss  xmm1,xmm7
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xd0d46]  # loadConfig
    ja L21490
    pxor   xmm7,xmm7
    movups xmm11,xmm7
    movups xmm12,xmm7
    test   sil,sil
    je L214b2
L2137d:
    movss  xmm0,DWORD PTR [rip+0x1046fb]  # C+0xe0
    mov    ebp,esi
    mov    r13d,esi
    mulss  xmm7,xmm0
    mulss  xmm11,xmm0
    mulss  xmm12,xmm0
    jmp L20c83
    nop    DWORD PTR [rax]
L213a0:
    movss  xmm0,DWORD PTR [rip+0xd0d18]  # loadConfig
    pxor   xmm2,xmm2
    movss  xmm9,DWORD PTR [rip+0xd0cf7]  # loadConfig
    jmp L20c3f
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L213c0:
    movsxd rax,DWORD PTR [rip+0x1045fd]  # C+0x24
    lea    edx,[rax-0x1]
    cmp    edx,0xfe
    jbe L211d9
L213d6:
    movss  xmm0,DWORD PTR [rip+0x104142]  # g_vel+0x10
    movss  xmm2,DWORD PTR [rip+0xd0cf2]  # loadConfig
    comiss xmm2,xmm0
    jbe L21294
    movss  xmm2,DWORD PTR [rip+0xd0dc5]  # loadConfig
    comiss xmm2,xmm1
    jbe L21294
    test   r12b,r12b
    je L21203
    jmp L21294
    xchg   ax,ax
L21410:
    pxor   xmm13,xmm13
    jmp L20fb3
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L21420:
    cmp    BYTE PTR [rip+0x1040dd],0x0  # g_wasSonic
    jne L218e8
    mov    DWORD PTR [rip+0x1040f1],0x1  # g_flight
    xor    esi,esi
    pxor   xmm6,xmm6
    mov    DWORD PTR [rsp+0x5c],0x1
    jmp L20f8f
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L21450:
    movups xmm0,xmm1
    jmp L20e8a
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L21460:
    movss  xmm0,DWORD PTR [rip+0xd0cf4]  # loadConfig
    andps  xmm15,xmm7
    comiss xmm0,xmm15
    jbe L20d8c
    mov    DWORD PTR [rip+0x1040a0],0x0  # g_vel+0x10
    pxor   xmm7,xmm7
    jmp L20d8c
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L21490:
    movups xmm1,xmm9
    divss  xmm1,xmm0
    mulss  xmm6,xmm1
    mulss  xmm7,xmm1
    mulss  xmm12,xmm1
    movups xmm11,xmm6
    test   sil,sil
    jne L2137d
L214b2:
    movss  xmm0,DWORD PTR [rip+0x1045c2]  # C+0xdc
    mov    ebp,0x1
    mov    r13d,0x1
    mulss  xmm7,xmm0
    mulss  xmm11,xmm0
    mulss  xmm12,xmm0
    jmp L20c83
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L214e0:
    comiss xmm0,DWORD PTR [rip+0xd0f05]  # loadConfig
    mov    esi,0x42aa0000
    ja L20f7f
    movd   esi,xmm0
    jmp L20f7f
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L21500:
    movss  xmm0,DWORD PTR [rip+0x104680]  # C+0x1e8
    xor    eax,eax
    movss  xmm3,DWORD PTR [rip+0x104682]  # C+0x1f4
    mov    ecx,ebx
    movss  xmm2,DWORD PTR [rip+0x104674]  # C+0x1f0
    movss  xmm1,DWORD PTR [rip+0x104668]  # C+0x1ec
    addss  xmm0,xmm0
    comiss xmm7,xmm0
    movss  xmm0,DWORD PTR [rip+0x104669]  # C+0x1fc
    movss  DWORD PTR [rsp+0x28],xmm0
    seta   al
    mov    DWORD PTR [rsp+0x30],eax
    mov    eax,DWORD PTR [rip+0x104652]  # C+0x1f8
    mov    DWORD PTR [rsp+0x20],eax
    call shockwave_1ffd0
    call   QWORD PTR [rip+0x109ebb]  # __imp_GetTickCount
    mov    DWORD PTR [rip+0x103f89],eax  # g_lastLandShock
    jmp L21294
L21560:
    cmp    BYTE PTR [rip+0x104531],0x0  # C+0xf8
    mov    BYTE PTR [rip+0x103f96],0x1  # g_wasSonic
    je L20ed8
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rcx,r14
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    DWORD PTR [rsp+0x48],0x0
    movss  xmm3,DWORD PTR [rsp+0xf0]
    movabs rcx,0xe3ad2bdbaee269ac
    mov    DWORD PTR [rsp+0x40],0x3f19999a
    movss  xmm2,DWORD PTR [rsp+0xe8]
    mov    DWORD PTR [rsp+0x38],0x1
    movss  xmm1,DWORD PTR [rsp+0xe0]
    mov    DWORD PTR [rsp+0x30],0x1
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x13
    call start_of_game+251200  # void invoke<void, float, float, float, int, float, bool, bool, f
    movss  xmm1,DWORD PTR [rip+0xd0abb]  # loadConfig
    lea    rcx,[rip+0xd0401]  # __data_end__+0x99f9
    call sfx_1b0b0
    mov    rsi,QWORD PTR [rip+0x104564]  # C+0x1c8
    movabs rcx,0x2206bf9a37b7f724
    call   QWORD PTR [rip+0x1055ec]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x1055db]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1055d3]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1055c8]  # nativePush64
    call   QWORD PTR [rip+0x1055ba]  # nativeCall
    cmp    BYTE PTR [rip+0x10445c],0x0  # C+0xf9
    je L20ed8
    movss  xmm2,DWORD PTR [rip+0xd0ae5]  # loadConfig
    lea    rdx,[rip+0xc6e1f]  # __data_end__+0x471
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    jmp L20ed8
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L21670:
    cmp    DWORD PTR [rsp+0x5c],0x1
    lea    rax,[rip+0x100b04]  # tickFlight
    lea    r13,[rip+0x100a7d]  # tickFlight
    cmove  r13,rax
    lea    rsi,[rip+0x100ab2]  # tickFlight
    lea    rax,[rip+0x100b2b]  # tickFlight
    cmove  rsi,rax
    jmp L21110
    xchg   ax,ax
L216a0:
    movss  xmm3,DWORD PTR [rip+0x103e78]  # g_vel+0x10
    movss  xmm2,DWORD PTR [rip+0x103e68]  # g_vel+0x8
    lea    rcx,[rsp+0xa0]
    movss  xmm1,DWORD PTR [rip+0x103e50]  # g_vel
    call vnorm_2500
    lea    rax,[rsp+0xc0]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x78],rax
    call allPeds_6d40
    mov    rax,QWORD PTR [rsp+0xc0]
    mov    rdx,QWORD PTR [rsp+0xc8]
    mov    QWORD PTR [rsp+0x70],rax
    mov    rsi,rax
    mov    QWORD PTR [rsp+0x60],rdx
    cmp    rdx,rax
    je L218bf
L21700:
    mov    r13d,DWORD PTR [rsi]
    cmp    ebx,r13d
    je L218b0
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x1054e4]  # nativeInit
    mov    eax,r13d
    mov    QWORD PTR [rsp+0x68],rax
    mov    rcx,rax
    call   QWORD PTR [rip+0x1054cb]  # nativePush64
    call   QWORD PTR [rip+0x1054bd]  # nativeCall
    mov    r8d,DWORD PTR [rax]
    test   r8d,r8d
    je L218b0
    movabs rcx,0x997abd671d25ca0b
    call   QWORD PTR [rip+0x1054b1]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0x68]
    call   QWORD PTR [rip+0x10549e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x105496]  # nativePush64
    call   QWORD PTR [rip+0x105488]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    jne L218b0
    mov    r9d,0x1
    mov    r8d,r13d
    mov    rdx,r15
    mov    rcx,r14
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm2,DWORD PTR [rsp+0xe8]
    movss  xmm0,DWORD PTR [rsp+0xe0]
    movss  xmm1,DWORD PTR [rsp+0xf0]
    subss  xmm2,xmm11
    subss  xmm0,xmm8
    subss  xmm1,xmm6
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0x1042ce]  # C+0xfc
    ja L218b0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    r9d,0xbb8
    mov    edx,r13d
    mov    r8d,0xbb8
    mov    DWORD PTR [rsp+0x30],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm0,DWORD PTR [rsp+0xb0]
    movss  xmm1,DWORD PTR [rip+0xd0941]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xd0a9c]  # loadConfig
    mulss  xmm0,xmm7
    mulss  xmm0,xmm12
    call start_of_game+209728  # fmaxf
    mov    edx,r13d
    movss  xmm3,DWORD PTR [rsp+0xa8]
    movss  xmm2,DWORD PTR [rsp+0xa0]
    movabs rcx,0x1c99bb7b6e96d16f
    movss  DWORD PTR [rsp+0x20],xmm0
    mulss  xmm3,xmm7
    mulss  xmm2,xmm7
    mulss  xmm3,xmm12
    mulss  xmm2,xmm12
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    movss  xmm0,DWORD PTR [rip+0xd08e2]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0x0
    xor    r9d,r9d
    mov    edx,r13d
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    mulss  xmm0,xmm7
    cvttss2si r8d,xmm0
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L218b0:
    add    rsi,0x4
    cmp    QWORD PTR [rsp+0x60],rsi
    jne L21700
L218bf:
    cmp    QWORD PTR [rsp+0x70],0x0
    je L21176
    mov    rdx,QWORD PTR [rsp+0xd0]
    mov    rcx,QWORD PTR [rsp+0x70]
    sub    rdx,rcx
    call start_of_game+927136  # operator delete
    jmp L21176
    nop    DWORD PTR [rax]
L218e8:
    mov    DWORD PTR [rsp+0x5c],0x1
L218f0:
    mov    rsi,QWORD PTR [rip+0x104271]  # C+0x1c8
    mov    BYTE PTR [rip+0x103c06],0x0  # g_wasSonic
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x1052f2]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x1052e1]  # nativePush64
    call   QWORD PTR [rip+0x1052d3]  # nativeCall
    jmp L20ee0
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L21928:
    mov    DWORD PTR [rsp+0x5c],0x2
    test   al,al
    je L20ee0
    jmp L218f0
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L21940:
    addss  xmm9,DWORD PTR [rsp+0xe0]
    movups xmm3,xmm11
    movups xmm2,xmm8
    mov    edx,ebx
    mov    DWORD PTR [rsp+0x38],0x0
    movabs rcx,0x239a3351ac1da385
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm9
    call start_of_game+252128  # void invoke<void, int, float, float, float, bool, bool, bool>
    jmp L2128a
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L21990:
    xor    esi,esi
    pxor   xmm6,xmm6
    jmp L20f8f
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L219a0:
    movabs rcx,0x8bad02f0368d9e14
    mov    edx,ebx
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L2118a
    movss  xmm3,DWORD PTR [rip+0x103b5f]  # g_vel+0x10
    movss  xmm2,DWORD PTR [rip+0x103b4f]  # g_vel+0x8
    mov    rcx,r14
    movss  xmm1,DWORD PTR [rip+0x103b3c]  # g_vel
    call vnorm_2500
    movss  xmm1,DWORD PTR [rip+0xd07af]  # loadConfig
    movss  xmm3,DWORD PTR [rsp+0xf0]
    mov    DWORD PTR [rsp+0x48],0x0
    movss  xmm2,DWORD PTR [rsp+0xe8]
    mov    DWORD PTR [rsp+0x40],0x3f000000
    movabs rcx,0xe3ad2bdbaee269ac
    mulss  xmm3,xmm1
    mov    DWORD PTR [rsp+0x38],0x0
    mulss  xmm2,xmm1
    mov    DWORD PTR [rsp+0x30],0x1
    mulss  xmm1,DWORD PTR [rsp+0xe0]
    mov    DWORD PTR [rsp+0x28],0x40000000
    mov    DWORD PTR [rsp+0x20],0x1e
    addss  xmm3,xmm6
    addss  xmm2,xmm11
    addss  xmm1,xmm8
    call start_of_game+251200  # void invoke<void, float, float, float, int, float, bool, bool, f
    jmp L2118a
L21a56:
    lea    rdx,[rip+0xceb32]  # __data_end__+0x858f
    lea    rcx,[rip+0x10069c]  # tickFlight
    call L1e90
    lea    rcx,[rip+0xfffffffffffe08e0]  # __tcf_4
    call start_of_game-48  # atexit
    mov    rcx,r15
    call start_of_game+929152  # __cxa_guard_release
    jmp L210ff
L21a82:
    lea    rdx,[rip+0xcff88]  # __data_end__+0x9a11
    lea    rcx,[rip+0x1006f0]  # tickFlight
    call L1e90
    lea    rcx,[rip+0xfffffffffffe0914]  # __tcf_2
    call start_of_game-48  # atexit
    mov    rcx,r15
    call start_of_game+929152  # __cxa_guard_release
    jmp L210bb
L21aae:
    lea    rdx,[rip+0xceac1]  # __data_end__+0x8576
    lea    rcx,[rip+0x100684]  # tickFlight
    call L1e90
    lea    rcx,[rip+0xfffffffffffe0978]  # __tcf_3
    call start_of_game-48  # atexit
    mov    rcx,r15
    call start_of_game+929152  # __cxa_guard_release
    jmp L210dd
L21ada:
    lea    rdx,[rip+0xcff23]  # __data_end__+0x9a04
    lea    rcx,[rip+0x1006d8]  # tickFlight
    call L1e90
    lea    rcx,[rip+0xfffffffffffe088c]  # __tcf_1
    call start_of_game-48  # atexit
    mov    rcx,r15
    call start_of_game+929152  # __cxa_guard_release
    jmp L21099
L21b06:
    mov    rbx,rax
    mov    rcx,r15
    call start_of_game+928320  # __cxa_guard_abort
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L21b06
    mov    rcx,QWORD PTR [rsp+0x78]
    mov    rbx,rax
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L21b06
    jmp L21b06
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop
