
# RVA 021b40  tickLaser(int, bool)
tickLaser_21b40:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x378
    movups XMMWORD PTR [rsp+0x2d0],xmm6
    movups XMMWORD PTR [rsp+0x2e0],xmm7
    movups XMMWORD PTR [rsp+0x2f0],xmm8
    movups XMMWORD PTR [rsp+0x300],xmm9
    movups XMMWORD PTR [rsp+0x310],xmm10
    movups XMMWORD PTR [rsp+0x320],xmm11
    movups XMMWORD PTR [rsp+0x330],xmm12
    movups XMMWORD PTR [rsp+0x340],xmm13
    movups XMMWORD PTR [rsp+0x350],xmm14
    movups XMMWORD PTR [rsp+0x360],xmm15
    movsxd rbx,DWORD PTR [rip+0x103892]  # g_laser
    lea    rsi,[rip+0x103de7]  # C
    mov    rbp,QWORD PTR [rip+0x109850]  # __imp_GetTickCount
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    cmp    BYTE PTR [rip+0x104bde],0x0  # C+0xe11
    mov    r15,rax
    lea    rax,[rsi+rax*1+0x530]
    mov    DWORD PTR [rsp+0x3c0],ecx
    mov    edi,edx
    mov    QWORD PTR [rsp+0xd8],rax
    jne L22618
    test   dl,dl
    je L21ce0
L21bfd:
    cmp    BYTE PTR [rip+0x10383c],0x0  # g_laserActive
    je L23670
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    cmp    DWORD PTR [rsi+rax*1+0x550],0x1
    je L21c44
L21c20:
    movsxd rdx,DWORD PTR [rip+0x10381d]  # g_laser
    lea    rax,[rip+0xd03d2]  # tickLaser
    movss  xmm2,DWORD PTR [rip+0x104f6e]  # C+0x1204
    mov    rcx,QWORD PTR [rax+rdx*8]
    mov    edx,0x1
    call sfxLoop_17430
L21c44:
    call   rbp
    movss  xmm7,DWORD PTR [rip+0xd0532]  # loadConfig
    pxor   xmm6,xmm6
    mov    DWORD PTR [rsp+0xc0],eax
    sub    eax,DWORD PTR [rip+0x100419]  # g_beamOnAt
    cvtsi2ss xmm6,rax
    divss  xmm6,DWORD PTR [rip+0xd0694]  # loadConfig
    comiss xmm7,xmm6
    jbe L23bbe
    call start_of_game+249112  # rand
    mov    edx,DWORD PTR [rsp+0x3c0]
    lea    rcx,[rsp+0x130]
    movups xmm6,xmm7
    mov    edi,eax
    call headPos_2470
    jmp L21d96
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L21ca0:
    pxor   xmm2,xmm2
    mov    eax,DWORD PTR [rsi+r15*1+0x550]
    comiss xmm1,xmm2
    jbe L23b78
    mulss  xmm0,DWORD PTR [rip+0xd047b]  # loadConfig
    movups xmm2,xmm1
    pxor   xmm1,xmm1
    subss  xmm2,xmm0
    movups xmm0,xmm2
    call start_of_game+209728  # fmaxf
    movss  DWORD PTR [rip+0x1036d0],xmm0  # g_heatLaser
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L21ce0:
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    cmp    DWORD PTR [rsi+rax*1+0x550],0x1
    jne L2267a
L21cfa:
    lea    rdi,[rip+0xd02ff]  # tickLaser
    lea    r12,[rdi+0x28]
    nop    DWORD PTR [rax]
L21d08:
    mov    rcx,QWORD PTR [rdi]
    pxor   xmm2,xmm2
    xor    edx,edx
    add    rdi,0x8
    call sfxLoop_17430
    cmp    rdi,r12
    jne L21d08
    cmp    BYTE PTR [rip+0x10371a],0x0  # g_laserActive
    jne L226a0
L21d2c:
    call   rbp
    movss  xmm0,DWORD PTR [rip+0xd044a]  # loadConfig
    pxor   xmm6,xmm6
    xor    r13d,r13d
    mov    DWORD PTR [rsp+0xc0],eax
    sub    eax,DWORD PTR [rip+0x10032e]  # g_beamOnAt
    cvtsi2ss xmm6,rax
    divss  xmm6,DWORD PTR [rip+0xd05a9]  # loadConfig
    comiss xmm0,xmm6
    ja L22578
L21d60:
    movss  xmm0,DWORD PTR [rip+0xd0344]  # loadConfig
    lea    r12,[rsp+0x130]
    minss  xmm0,xmm6
    movups xmm6,xmm0
    call start_of_game+249112  # rand
    mov    edx,DWORD PTR [rsp+0x3c0]
    mov    rcx,r12
    mov    edi,eax
    call headPos_2470
    test   r13b,r13b
    je L22594
L21d96:
    xor    edx,edx
    mov    r9d,0x1
    movabs r12,0xfe99b66d079cf6bc
    mov    r8d,0x18
    mov    rcx,r12
    call start_of_game+252720  # void invoke<void, int, int, bool>
    xor    edx,edx
    mov    rcx,r12
    mov    r9d,0x1
    mov    r8d,0x19
    call start_of_game+252720  # void invoke<void, int, int, bool>
    xor    edx,edx
    mov    r9d,0x1
    mov    rcx,r12
    mov    r8d,0x2d
    lea    r12,[rsp+0x1f0]
    call start_of_game+252720  # void invoke<void, int, int, bool>
    call lockCameraForAim_4890
    movabs rcx,0x14d6f5678d8f1b37
    mov    QWORD PTR [rsp+0x150],0x0
    mov    QWORD PTR [rsp+0x158],0x0
    mov    QWORD PTR [rsp+0x160],0x0
    mov    DWORD PTR [rsp+0x12c],0x0
    call   QWORD PTR [rip+0x104dd2]  # nativeInit
    call   QWORD PTR [rip+0x104dbc]  # nativeCall
    cmp    BYTE PTR [rip+0x104086],0x0  # C+0x521
    mov    rcx,r12
    movss  xmm11,DWORD PTR [rax]
    movss  xmm9,DWORD PTR [rax+0x8]
    movss  xmm10,DWORD PTR [rax+0x10]
    je L21e5e
    cmp    BYTE PTR [rip+0x10406a],0x0  # C+0x522
    jne L236d0
L21e5e:
    call camDir_2590
L21e63:
    movss  xmm7,DWORD PTR [rsp+0x1f0]
    mov    r13d,DWORD PTR [rip+0x103661]  # g_target
    movss  xmm8,DWORD PTR [rsp+0x1f8]
    movss  xmm12,DWORD PTR [rsp+0x200]
    test   r13d,r13d
    je L21eb5
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x104d64]  # nativeInit
    mov    ecx,r13d
    call   QWORD PTR [rip+0x104d53]  # nativePush64
    call   QWORD PTR [rip+0x104d45]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L23340
L21eb5:
    lea    rax,[rbx+rbx*2]
    movups xmm1,xmm12
    movups xmm0,xmm8
    mov    DWORD PTR [rsp+0x214],0x0
    lea    rax,[rax+rax*8]
    addss  xmm12,xmm12
    mov    DWORD PTR [rsp+0x21c],0x0
    shl    rax,0x4
    addss  xmm8,xmm8
    lea    r13,[rsp+0x230]
    mov    DWORD PTR [rsp+0x224],0x0
    movss  xmm3,DWORD PTR [rsi+rax*1+0x568]
    lea    rax,[rsp+0x12c]
    mov    QWORD PTR [rsp+0x38],r13
    mov    QWORD PTR [rsp+0x40],rax
    movups xmm2,xmm12
    mov    eax,DWORD PTR [rsp+0x3c0]
    mulss  xmm1,xmm3
    addss  xmm2,xmm10
    mov    QWORD PTR [rsp+0x230],0x0
    mulss  xmm0,xmm3
    mov    DWORD PTR [rsp+0x30],eax
    mulss  xmm3,xmm7
    addss  xmm7,xmm7
    mov    QWORD PTR [rsp+0x238],0x0
    mov    QWORD PTR [rsp+0x240],0x0
    mov    DWORD PTR [rsp+0x12c],0x0
    addss  xmm1,xmm10
    addss  xmm7,xmm11
    mov    QWORD PTR [rsp+0x108],r13
    addss  xmm0,xmm9
    addss  xmm3,xmm11
    movss  DWORD PTR [rsp+0x220],xmm1
    movss  DWORD PTR [rsp+0x28],xmm1
    movups xmm1,xmm8
    addss  xmm1,xmm9
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  DWORD PTR [rsp+0x218],xmm0
    movups xmm0,xmm7
    movss  DWORD PTR [rsp+0x210],xmm3
    call raycast_1a50
    mov    r14d,eax
    lea    rax,[rsp+0x210]
    test   r14b,r14b
    cmovne rax,r13
    movdqu xmm4,XMMWORD PTR [rax]
    mov    rax,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsp+0x160],rax
    movups XMMWORD PTR [rsp+0x150],xmm4
L21fe8:
    lea    rcx,[rsp+0x170]
    call camDir_2590
    mov    eax,DWORD PTR [rip+0x10352d]  # g_flight
    movss  xmm4,DWORD PTR [rsp+0x158]
    movss  xmm5,DWORD PTR [rsp+0x150]
    movss  xmm7,DWORD PTR [rsp+0x130]
    movss  xmm12,DWORD PTR [rsp+0x138]
    movss  DWORD PTR [rsp+0xe8],xmm4
    movss  DWORD PTR [rsp+0xe4],xmm5
    movss  DWORD PTR [rsp+0xf0],xmm7
    test   eax,eax
    je L235c8
    subss  xmm4,xmm12
    subss  xmm5,xmm7
    movss  DWORD PTR [rsp+0x100],xmm4
    movss  DWORD PTR [rsp+0xfc],xmm5
L2205e:
    movss  xmm4,DWORD PTR [rsp+0x100]
    movss  xmm7,DWORD PTR [rsp+0xfc]
    movss  xmm13,DWORD PTR [rsp+0x160]
    movss  xmm11,DWORD PTR [rsp+0x140]
    movups xmm1,xmm4
    movups xmm0,xmm7
    mulss  xmm1,xmm4
    movups xmm5,xmm13
    mulss  xmm0,xmm7
    subss  xmm5,xmm11
    movss  DWORD PTR [rsp+0x104],xmm5
    addss  xmm0,xmm1
    movups xmm1,xmm5
    mulss  xmm1,xmm5
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xcffea]  # loadConfig
    movss  DWORD PTR [rsp+0x114],xmm0
    movups xmm3,xmm0
    jbe L22548
    movss  xmm0,DWORD PTR [rip+0xcffd4]  # loadConfig
    movups xmm1,xmm0
    divss  xmm1,xmm3
    mulss  xmm4,xmm1
    mulss  xmm5,xmm1
    mulss  xmm1,xmm7
    movss  DWORD PTR [rsp+0xe0],xmm4
    movss  DWORD PTR [rsp+0xf8],xmm5
    movss  DWORD PTR [rsp+0xec],xmm1
    movups xmm7,xmm1
    movups xmm5,xmm1
    movups xmm1,xmm4
    mulss  xmm1,xmm4
    movups xmm2,xmm7
    xorps  xmm5,XMMWORD PTR [rip+0xcffa3]  # loadConfig
    mulss  xmm2,xmm7
    addss  xmm1,xmm2
    pxor   xmm2,xmm2
    addss  xmm1,xmm2
    sqrtss xmm1,xmm1
    comiss xmm1,DWORD PTR [rip+0xcff70]  # loadConfig
    jbe L22569
    divss  xmm0,xmm1
    mulss  xmm5,xmm0
    mulss  xmm0,DWORD PTR [rsp+0xe0]
L2214f:
    lea    rax,[rbx+rbx*2]
    pxor   xmm4,xmm4
    movss  xmm1,DWORD PTR [rip+0xcffb9]  # loadConfig
    movss  xmm3,DWORD PTR [rsp+0xf8]
    lea    rax,[rax+rax*8]
    mov    r8,QWORD PTR [rsp+0x150]
    movss  xmm2,DWORD PTR [rsp+0xe0]
    mov    DWORD PTR [rsp+0x194],0x0
    shl    rax,0x4
    mov    r9,QWORD PTR [rsp+0x158]
    movss  xmm10,DWORD PTR [rip+0xd011b]  # loadConfig
    mov    DWORD PTR [rsp+0x19c],0x0
    add    rax,rsi
    mov    rdx,QWORD PTR [rsp+0x160]
    mov    DWORD PTR [rsp+0x1a4],0x0
    mulss  xmm1,DWORD PTR [rax+0x694]
    mov    DWORD PTR [rsp+0x1b4],0x0
    mov    DWORD PTR [rsp+0x1bc],0x0
    mov    DWORD PTR [rsp+0x1c4],0x0
    mov    QWORD PTR [rsp+0x1d0],r8
    mov    QWORD PTR [rsp+0x1d8],r9
    mulss  xmm5,xmm1
    movups xmm14,xmm1
    mov    QWORD PTR [rsp+0x1e0],rdx
    mulss  xmm1,xmm0
    movss  xmm0,DWORD PTR [rax+0x698]
    mov    QWORD PTR [rsp+0x1f0],r8
    mulss  xmm14,xmm4
    mov    QWORD PTR [rsp+0x1f8],r9
    mulss  xmm3,xmm0
    mov    QWORD PTR [rsp+0x200],rdx
    mulss  xmm2,xmm0
    mulss  xmm0,DWORD PTR [rsp+0xec]
    addss  xmm0,DWORD PTR [rsp+0xf0]
    addss  xmm3,xmm11
    addss  xmm2,xmm12
    movups xmm9,xmm0
    addss  xmm0,xmm1
    subss  xmm9,xmm1
    movups xmm7,xmm3
    addss  xmm3,xmm14
    movups xmm8,xmm2
    addss  xmm2,xmm5
    subss  xmm7,xmm14
    subss  xmm8,xmm5
    addss  xmm0,xmm4
    addss  xmm3,xmm10
    addss  xmm9,xmm4
    movups xmm5,xmm2
    addss  xmm7,xmm10
    addss  xmm5,xmm4
    addss  xmm8,xmm4
    movss  DWORD PTR [rsp+0xd0],xmm0
    movss  DWORD PTR [rsp+0x190],xmm9
    movss  DWORD PTR [rsp+0x1a0],xmm7
    movss  DWORD PTR [rsp+0x198],xmm8
    movss  DWORD PTR [rsp+0xc4],xmm3
    movss  DWORD PTR [rsp+0xc8],xmm5
    movss  DWORD PTR [rsp+0x1b0],xmm0
    movss  DWORD PTR [rsp+0x1b8],xmm5
    movss  DWORD PTR [rsp+0x1c0],xmm3
    cmp    BYTE PTR [rax+0x69c],0x0
    je L234d8
    movss  xmm10,DWORD PTR [rax+0x6a0]
    comiss xmm10,xmm4
    ja L22fc8
L2230d:
    movsxd rax,edi
    mov    edx,edi
    pxor   xmm0,xmm0
    movabs rcx,0x15c40837039ffaf7
    imul   rax,rax,0x51eb851f
    sar    edx,0x1f
    sar    rax,0x25
    sub    eax,edx
    imul   eax,eax,0x64
    sub    edi,eax
    cvtsi2ss xmm0,edi
    divss  xmm0,DWORD PTR [rip+0xcfde7]  # loadConfig
    mulss  xmm0,DWORD PTR [rip+0xcff87]  # loadConfig
    addss  xmm0,DWORD PTR [rip+0xcfe6b]  # loadConfig
    movups xmm15,xmm0
    movss  xmm0,DWORD PTR [rip+0xcfe47]  # loadConfig
    mulss  xmm0,xmm6
    mulss  xmm0,xmm15
    cvttss2si edi,xmm0
    call   QWORD PTR [rip+0x104890]  # nativeInit
    call   QWORD PTR [rip+0x10487a]  # nativeCall
    movss  xmm4,DWORD PTR [rax]
    lea    rax,[rbx+rbx*2]
    lea    r13,[rax+rax*8]
    movss  DWORD PTR [rsp+0x110],xmm4
    shl    r13,0x4
    add    r13,rsi
    cmp    DWORD PTR [r13+0x550],0x1
    jne L22700
    mov    eax,DWORD PTR [r13+0x580]
    mov    edx,0x32
    mov    ecx,DWORD PTR [rsp+0xc0]
    sub    ecx,DWORD PTR [rip+0x103083]  # g_lastPulse
    cmp    eax,edx
    cmovl  eax,edx
    cmp    ecx,eax
    jae L232b8
    xor    r14d,r14d
L223c9:
    mov    eax,DWORD PTR [rsp+0xc0]
    cmp    eax,DWORD PTR [rip+0x103062]  # g_pulseDrawUntil
    jb L23b10
    movss  xmm10,DWORD PTR [rip+0xcfe47]  # loadConfig
    lea    rax,[rbx+rbx*2]
    mov    edi,0x2
    movss  xmm12,DWORD PTR [rsp+0xf8]
    movss  xmm11,DWORD PTR [rsp+0xe0]
    lea    rbp,[rax+rax*8]
    movss  DWORD PTR [rsp+0x114],xmm13
    movups xmm13,xmm6
    mulss  xmm12,xmm10
    shl    rbp,0x4
    mulss  xmm11,xmm10
    add    rbp,rsi
    mulss  xmm10,DWORD PTR [rsp+0xec]
    movups xmm2,xmm12
    addss  xmm12,DWORD PTR [rsp+0xc4]
    movups xmm14,xmm11
    addss  xmm2,xmm7
    addss  xmm11,DWORD PTR [rsp+0xc8]
    movups xmm5,xmm10
    addss  xmm14,xmm8
    addss  xmm10,DWORD PTR [rsp+0xd0]
    addss  xmm5,xmm9
    movss  DWORD PTR [rsp+0xf0],xmm2
    movups xmm6,xmm5
L22473:
    mov    DWORD PTR [rsp+0x50],0xa0
    mov    eax,DWORD PTR [rbp+0x55c]
    movups xmm3,xmm7
    movups xmm2,xmm8
    movss  xmm4,DWORD PTR [rsp+0xf0]
    movups xmm1,xmm9
    movabs r12,0x6b7256074ae34680
    mov    DWORD PTR [rsp+0x48],eax
    mov    eax,DWORD PTR [rbp+0x558]
    mov    rcx,r12
    mov    DWORD PTR [rsp+0x40],eax
    mov    eax,DWORD PTR [rbp+0x554]
    movss  DWORD PTR [rsp+0x30],xmm4
    mov    DWORD PTR [rsp+0x38],eax
    movss  DWORD PTR [rsp+0x28],xmm14
    movss  DWORD PTR [rsp+0x20],xmm6
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    mov    DWORD PTR [rsp+0x50],0xa0
    mov    rcx,r12
    mov    eax,DWORD PTR [rbp+0x55c]
    movss  xmm3,DWORD PTR [rsp+0xc4]
    movss  xmm2,DWORD PTR [rsp+0xc8]
    movss  xmm1,DWORD PTR [rsp+0xd0]
    mov    DWORD PTR [rsp+0x48],eax
    mov    eax,DWORD PTR [rbp+0x558]
    mov    DWORD PTR [rsp+0x40],eax
    mov    eax,DWORD PTR [rbp+0x554]
    movss  DWORD PTR [rsp+0x30],xmm12
    mov    DWORD PTR [rsp+0x38],eax
    movss  DWORD PTR [rsp+0x28],xmm11
    movss  DWORD PTR [rsp+0x20],xmm10
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    cmp    edi,0x1
    je L236b0
    mov    edi,0x1
    jmp L22473
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L22548:
    mov    DWORD PTR [rsp+0xf8],0x0
    mov    DWORD PTR [rsp+0xec],0x0
    mov    DWORD PTR [rsp+0xe0],0x0
L22569:
    pxor   xmm5,xmm5
    movups xmm0,xmm5
    jmp L2214f
    nop    DWORD PTR [rax]
L22578:
    call start_of_game+249112  # rand
    lea    r12,[rsp+0x130]
    mov    edx,DWORD PTR [rsp+0x3c0]
    mov    rcx,r12
    call headPos_2470
L22594:
    mov    eax,DWORD PTR [rip+0x102e9e]  # g_pulseDrawUntil
    cmp    DWORD PTR [rsp+0xc0],eax
    jb L23490
L225a7:
    movups xmm6,XMMWORD PTR [rsp+0x2d0]
    movups xmm7,XMMWORD PTR [rsp+0x2e0]
    movups xmm8,XMMWORD PTR [rsp+0x2f0]
    movups xmm9,XMMWORD PTR [rsp+0x300]
    movups xmm10,XMMWORD PTR [rsp+0x310]
    movups xmm11,XMMWORD PTR [rsp+0x320]
    movups xmm12,XMMWORD PTR [rsp+0x330]
    movups xmm13,XMMWORD PTR [rsp+0x340]
    movups xmm14,XMMWORD PTR [rsp+0x350]
    movups xmm15,XMMWORD PTR [rsp+0x360]
    add    rsp,0x378
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L22618:
    call   rbp
    movabs rcx,0x15c40837039ffaf7
    mov    r12d,eax
    call   QWORD PTR [rip+0x1045d3]  # nativeInit
    call   QWORD PTR [rip+0x1045bd]  # nativeCall
    cmp    BYTE PTR [rip+0x102d67],0x0  # g_lockLaser
    movss  xmm0,DWORD PTR [rax]
    je L22f30
    cmp    r12d,DWORD PTR [rip+0x102d51]  # g_lockLaserUntil
    jb L2266b
    cmp    BYTE PTR [rip+0x10341a],0x0  # C+0xce
    mov    BYTE PTR [rip+0x102d46],0x0  # g_lockLaser
    mov    DWORD PTR [rip+0x102d43],0x0  # g_heatLaser
    jne L23b60
L2266b:
    cmp    DWORD PTR [rsi+r15*1+0x550],0x1
    je L21cfa
L2267a:
    movsxd rdx,DWORD PTR [rip+0x102dc3]  # g_laser
    lea    rax,[rip+0xcf978]  # tickLaser
    movss  xmm2,DWORD PTR [rip+0x104514]  # C+0x1204
    mov    rcx,QWORD PTR [rax+rdx*8]
    xor    edx,edx
    call sfxLoop_17430
    jmp L21cfa
L226a0:
    mov    edx,DWORD PTR [rip+0x102e82]  # g_flight
    mov    BYTE PTR [rip+0x102d93],0x0  # g_laserActive
    test   edx,edx
    je L23298
L226b5:
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    add    rax,rsi
    cmp    QWORD PTR [rax+0x5e0],0x0
    jne L23278
L226d2:
    movabs rcx,0xef93e9f3d08c178
    call   QWORD PTR [rip+0x10451e]  # nativeInit
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10450b]  # nativePush64
    call   QWORD PTR [rip+0x1044fd]  # nativeCall
    call clearBeamProp_4920
    jmp L21d2c
    nop    DWORD PTR [rax]
L22700:
    movss  xmm10,DWORD PTR [rip+0xcf9d7]  # loadConfig
    mov    r13d,DWORD PTR [r13+0x668]
    test   r13d,r13d
    je L227e0
    cmp    BYTE PTR [rip+0x102bc4],0x0  # g_beamModelBad
    jne L227e0
    movabs rcx,0x98a4eb5d89a0c952
    call   QWORD PTR [rip+0x1044ca]  # nativeInit
    mov    eax,r13d
    mov    QWORD PTR [rsp+0x118],rax
    mov    rcx,rax
    call   QWORD PTR [rip+0x1044ae]  # nativePush64
    call   QWORD PTR [rip+0x1044a0]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L23cbe
    cmp    r13d,DWORD PTR [rip+0x102b7f]  # g_beamReqHash
    je L23bd9
L22767:
    mov    edx,DWORD PTR [rip+0x102cab]  # g_beamProp
    test   edx,edx
    jne L23b86
L22775:
    movabs rcx,0x98a4eb5d89a0c952
    call   QWORD PTR [rip+0x10447b]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0x118]
    call   QWORD PTR [rip+0x104465]  # nativePush64
    call   QWORD PTR [rip+0x104457]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L23fdd
    cmp    r13d,DWORD PTR [rip+0x102b36]  # g_beamReqHash
    je L227bb
    mov    DWORD PTR [rip+0x102b2d],r13d  # g_beamReqHash
    call   rbp
    mov    DWORD PTR [rip+0x102b2d],eax  # g_beamReqAt
L227bb:
    movabs rcx,0x963d27a58df860ac
    mov    edx,r13d
    call start_of_game+251440  # void invoke<void, int>
    call   rbp
L227cf:
    movss  xmm10,DWORD PTR [rip+0xcf908]  # loadConfig
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L227e0:
    mov    rbp,QWORD PTR [rsp+0xd8]
    mov    r9d,edi
    lea    rdx,[rsp+0x1d0]
    lea    rcx,[rsp+0x190]
    mov    r8,rbp
    call drawBeam_78d0
    mov    r9d,edi
    mov    r8,rbp
    mov    rdx,r12
    lea    rcx,[rsp+0x1b0]
    call drawBeam_78d0
    lea    rax,[rbx+rbx*2]
    pxor   xmm0,xmm0
    lea    rdi,[rax+rax*8]
    shl    rdi,0x4
    add    rdi,rsi
    movss  xmm1,DWORD PTR [rdi+0x5f8]
    comiss xmm1,xmm0
    ja L23230
L2283d:
    movss  xmm0,DWORD PTR [rip+0xcf97b]  # loadConfig
    lea    rax,[rbx+rbx*2]
    mulss  xmm10,xmm6
    mov    DWORD PTR [rsp+0xb0],0x0
    lea    r8,[rax+rax*8]
    movups xmm3,xmm8
    mov    DWORD PTR [rsp+0xa8],0x0
    movabs rdi,0x28477ec23d892089
    mulss  xmm0,xmm6
    shl    r8,0x4
    mov    rcx,rdi
    movups xmm2,xmm9
    lea    r12,[rsi+r8*1]
    mov    edx,0x1c
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mulss  xmm0,xmm15
    cvttss2si ebp,xmm0
    mov    DWORD PTR [rsp+0x88],ebp
    mov    eax,DWORD PTR [r12+0x55c]
    mov    DWORD PTR [rsp+0x80],eax
    mov    eax,DWORD PTR [r12+0x558]
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x68],xmm10
    movss  DWORD PTR [rsp+0x60],xmm10
    movss  DWORD PTR [rsp+0x58],xmm10
    movss  DWORD PTR [rsp+0x20],xmm7
    mov    DWORD PTR [rsp+0x78],eax
    mov    DWORD PTR [rsp+0x70],0xff
    call L1580
    mov    DWORD PTR [rsp+0x88],ebp
    mov    rcx,rdi
    movss  xmm4,DWORD PTR [rsp+0xc4]
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    edx,0x1c
    movss  xmm3,DWORD PTR [rsp+0xc8]
    movabs rbp,0xf2a1b2771a01dbd4
    mov    DWORD PTR [rsp+0xa8],0x0
    movss  xmm2,DWORD PTR [rsp+0xd0]
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    eax,DWORD PTR [r12+0x55c]
    mov    DWORD PTR [rsp+0x80],eax
    mov    eax,DWORD PTR [r12+0x558]
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm4
    movss  DWORD PTR [rsp+0x58],xmm10
    mov    DWORD PTR [rsp+0x78],eax
    movss  DWORD PTR [rsp+0x68],xmm10
    movss  DWORD PTR [rsp+0x60],xmm10
    mov    DWORD PTR [rsp+0x70],0xff
    call L1580
    movss  xmm1,DWORD PTR [rip+0xcf868]  # loadConfig
    mov    edx,0x1c
    mov    rcx,rdi
    movss  xmm0,DWORD PTR [r12+0x564]
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    DWORD PTR [rsp+0xa8],0x0
    mulss  xmm1,xmm6
    movss  xmm11,DWORD PTR [rsp+0xe8]
    mov    DWORD PTR [rsp+0xa0],0x2
    addss  xmm0,xmm0
    addss  xmm0,DWORD PTR [rip+0xcf6f7]  # loadConfig
    mov    DWORD PTR [rsp+0x98],0x0
    movups xmm3,xmm11
    mov    DWORD PTR [rsp+0x90],0x0
    mulss  xmm1,xmm15
    movss  xmm15,DWORD PTR [rsp+0xe4]
    movups xmm2,xmm15
    cvttss2si eax,xmm1
    mov    DWORD PTR [rsp+0x88],eax
    mov    eax,DWORD PTR [r12+0x55c]
    mov    DWORD PTR [rsp+0x80],eax
    mov    eax,DWORD PTR [r12+0x558]
    mov    DWORD PTR [rsp+0x78],eax
    mov    eax,DWORD PTR [r12+0x554]
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm13
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    mov    DWORD PTR [rsp+0x70],eax
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    call L17c0
    mov    eax,DWORD PTR [r12+0x554]
    mov    edi,DWORD PTR [r12+0x55c]
    mov    rcx,rbp
    movss  xmm10,DWORD PTR [rip+0xcf632]  # loadConfig
    mov    r13d,DWORD PTR [r12+0x558]
    mov    DWORD PTR [rsp+0xc4],eax
    call   QWORD PTR [rip+0x1040bd]  # nativeInit
    mulss  xmm10,xmm6
    movd   eax,xmm15
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xc8],rax
    call   QWORD PTR [rip+0x10409a]  # nativePush64
    movd   eax,xmm11
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xd0],rax
    call   QWORD PTR [rip+0x104084]  # nativePush64
    movss  xmm0,DWORD PTR [rip+0xcf734]  # loadConfig
    addss  xmm0,xmm13
    movd   ecx,xmm0
    call   QWORD PTR [rip+0x10406d]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xc4]
    call   QWORD PTR [rip+0x104060]  # nativePush64
    mov    ecx,r13d
    call   QWORD PTR [rip+0x104057]  # nativePush64
    mov    ecx,edi
    call   QWORD PTR [rip+0x10404f]  # nativePush64
    mov    ecx,0x40e00000
    call   QWORD PTR [rip+0x104044]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x104039]  # nativePush64
    call   QWORD PTR [rip+0x10402b]  # nativeCall
    mulss  xmm6,DWORD PTR [rip+0xcf55f]  # loadConfig
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10402a]  # nativeInit
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x104017]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x10400c]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x104002]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x103ff7]  # nativePush64
    mov    ecx,0x3c
    call   QWORD PTR [rip+0x103fec]  # nativePush64
    mov    ecx,0x28
    call   QWORD PTR [rip+0x103fe1]  # nativePush64
    mov    ecx,0x40000000
    call   QWORD PTR [rip+0x103fd6]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x103fcc]  # nativePush64
    call   QWORD PTR [rip+0x103fbe]  # nativeCall
    test   r14b,r14b
    je L225a7
    mov    edi,DWORD PTR [rsp+0xc0]
    mov    eax,edi
    sub    eax,DWORD PTR [rip+0xff43a]  # g_lastImpactPtfx
    cmp    eax,0x5a
    jbe L22cd7
    cmp    DWORD PTR [r12+0x6ac],0x7
    mov    DWORD PTR [rip+0xff422],edi  # g_lastImpactPtfx
    movss  xmm3,DWORD PTR [r12+0x5d0]
    je L23c48
L22c72:
    lea    rax,[rbx+rbx*2]
    movss  xmm2,DWORD PTR [rip+0x102f8a]  # C+0x268
    movss  xmm1,DWORD PTR [rip+0x102f7e]  # C+0x264
    lea    rax,[rax+rax*8]
    movss  xmm0,DWORD PTR [rip+0xcf446]  # loadConfig
    shl    rax,0x4
    cmp    DWORD PTR [rsi+rax*1+0x550],0x2
    jne L22ca8
    movss  xmm0,DWORD PTR [rip+0x102f58]  # C+0x260
L22ca8:
    lea    rdx,[rsi+r15*1+0x5b0]
    lea    rcx,[rsi+r15*1+0x590]
    movss  DWORD PTR [rsp+0x30],xmm2
    movss  DWORD PTR [rsp+0x28],xmm1
    lea    r8,[rsp+0x150]
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
L22cd7:
    lea    rax,[rbx+rbx*2]
    mov    r13d,DWORD PTR [rsp+0x12c]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    mov    r15d,DWORD PTR [rsi+rax*1+0x550]
    cmp    r15d,0x2
    jne L23170
    test   r13d,r13d
    jne L23c68
L22d06:
    lea    r15,[rsp+0x210]
    movabs r13,0x7239b21a38f536ba
    movabs r14,0x3fef770d40960d5a
    mov    rcx,r15
    call allPeds_6d40
    mov    rdi,QWORD PTR [rsp+0x218]
    mov    rbx,QWORD PTR [rsp+0x210]
    movss  xmm6,DWORD PTR [rip+0xcf44e]  # loadConfig
    cmp    rdi,rbx
    je L22de2
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L22d50:
    mov    esi,DWORD PTR [rbx]
    cmp    DWORD PTR [rsp+0x3c0],esi
    je L22dd5
    mov    edx,esi
    mov    rcx,r13
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L22dd5
    mov    rcx,QWORD PTR [rsp+0x108]
    mov    r9d,0x1
    mov    r8d,esi
    mov    rdx,r14
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm2,DWORD PTR [rsp+0x238]
    movss  xmm0,DWORD PTR [rsp+0x230]
    subss  xmm2,DWORD PTR [rsp+0xe8]
    subss  xmm0,DWORD PTR [rsp+0xe4]
    movss  xmm1,DWORD PTR [rsp+0x240]
    mulss  xmm0,xmm0
    subss  xmm1,xmm13
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm6,xmm0
    ja L23ab0
L22dd5:
    add    rbx,0x4
    cmp    rdi,rbx
    jne L22d50
L22de2:
    mov    rcx,r15
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    cmp    BYTE PTR [rip+0x102e3f],0x0  # C+0x290
    je L225a7
    mov    esi,DWORD PTR [rsp+0xc0]
    mov    eax,esi
    sub    eax,DWORD PTR [rip+0x1026d2]  # g_lastDouse
    cmp    eax,0xb4
    jbe L225a7
    movabs rcx,0x56a8a219b8e829f
    mov    DWORD PTR [rip+0x1026b7],esi  # g_lastDouse
    call   QWORD PTR [rip+0x103dd9]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0xc8]
    call   QWORD PTR [rip+0x103dc3]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd0]
    call   QWORD PTR [rip+0x103db5]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x103daa]  # nativePush64
    mov    ecx,0x40800000
    call   QWORD PTR [rip+0x103d9f]  # nativePush64
    call   QWORD PTR [rip+0x103d91]  # nativeCall
    mov    edx,DWORD PTR [rsp+0x12c]
    test   edx,edx
    je L225a7
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L225a7
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x28d3fed7190d3a0b
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L225a7
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x7f0dd2ebbb651aff
    call start_of_game+251440  # void invoke<void, int>
    mov    rsi,QWORD PTR [rsp+0x108]
    lea    rdx,[rip+0xcd7e7]  # __data_end__+0x86af
    mov    rcx,rsi
    call L1e90
    lea    rdx,[rip+0xcd7ca]  # __data_end__+0x86a1
    mov    rcx,r15
    call L1e90
    movss  xmm0,DWORD PTR [rip+0xcf1f1]  # loadConfig
    movss  xmm3,DWORD PTR [rip+0xcf3d9]  # loadConfig
    mov    rdx,rsi
    mov    rcx,r15
    lea    r8,[rsp+0x150]
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L225a7
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L22f30:
    mulss  xmm0,DWORD PTR [rip+0xcf1fc]  # loadConfig
    movss  xmm1,DWORD PTR [rip+0x102468]  # g_heatLaser
    test   dil,dil
    je L21ca0
    addss  xmm0,xmm1
    pxor   xmm1,xmm1
    cvtsi2ss xmm1,DWORD PTR [rip+0x10387b]  # C+0xe34
    movss  DWORD PTR [rip+0x102447],xmm0  # g_heatLaser
    comiss xmm0,xmm1
    jb L21bfd
    add    r12d,DWORD PTR [rip+0x103867]  # C+0xe38
    cmp    BYTE PTR [rip+0x102af6],0x0  # C+0xce
    mov    BYTE PTR [rip+0x102422],0x1  # g_lockLaser
    mov    DWORD PTR [rip+0x102416],r12d  # g_lockLaserUntil
    je L22f94
    lea    rcx,[rip+0xceae7]  # __data_end__+0x9a76
    call notify_2670
L22f94:
    mov    DWORD PTR [rsp+0x20],0x1
    lea    r9,[rip+0xc50b1]  # __data_end__+0x54
    mov    edx,0xffffffff
    lea    r8,[rip+0xc50e7]  # __data_end__+0x96
    movabs rcx,0x67c540aa08e4a6f5
    call start_of_game+251488  # void invoke<void, int, char const*, char const*, bool>
    jmp L21ce0
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L22fc8:
    movss  xmm14,DWORD PTR [rsp+0xf8]
    movss  xmm15,DWORD PTR [rsp+0xe0]
    movss  xmm2,DWORD PTR [rsp+0x104]
    movss  xmm1,DWORD PTR [rsp+0x100]
    movss  xmm0,DWORD PTR [rsp+0xfc]
    mulss  xmm14,xmm10
    mulss  xmm15,xmm10
    addss  xmm15,DWORD PTR [rsp+0xe8]
    mulss  xmm10,DWORD PTR [rsp+0xec]
    addss  xmm10,DWORD PTR [rsp+0xe4]
    call vlen_1bb0
    addss  xmm14,xmm13
    movups xmm1,xmm15
    movd   r13d,xmm0
    subss  xmm1,xmm12
    movups xmm0,xmm10
    subss  xmm0,DWORD PTR [rsp+0xf0]
    movups xmm2,xmm14
    subss  xmm2,xmm11
    call vlen_1bb0
    movss  xmm1,DWORD PTR [rip+0xcf2c2]  # loadConfig
    call start_of_game+209728  # fmaxf
    movss  xmm4,DWORD PTR [rsp+0xd0]
    movss  xmm5,DWORD PTR [rsp+0xc8]
    mov    DWORD PTR [rsp+0x1d4],0x0
    mov    DWORD PTR [rsp+0x1dc],0x0
    movups xmm1,xmm0
    movd   xmm0,r13d
    mov    DWORD PTR [rsp+0x1e4],0x0
    divss  xmm0,xmm1
    movups xmm1,xmm10
    subss  xmm10,xmm4
    mov    DWORD PTR [rsp+0x1f4],0x0
    subss  xmm1,xmm9
    mov    DWORD PTR [rsp+0x1fc],0x0
    mov    DWORD PTR [rsp+0x204],0x0
    mulss  xmm1,xmm0
    mulss  xmm10,xmm0
    addss  xmm1,xmm9
    addss  xmm10,xmm4
    movss  xmm4,DWORD PTR [rsp+0xc4]
    movss  DWORD PTR [rsp+0x1d0],xmm1
    movups xmm1,xmm15
    subss  xmm15,xmm5
    movss  DWORD PTR [rsp+0x1f0],xmm10
    subss  xmm1,xmm8
    mulss  xmm15,xmm0
    mulss  xmm1,xmm0
    addss  xmm15,xmm5
    addss  xmm1,xmm8
    movss  DWORD PTR [rsp+0x1f8],xmm15
    movss  DWORD PTR [rsp+0x1d8],xmm1
    movups xmm1,xmm14
    subss  xmm14,xmm4
    subss  xmm1,xmm7
    mulss  xmm14,xmm0
    mulss  xmm1,xmm0
    addss  xmm14,xmm4
    addss  xmm1,xmm7
    movss  DWORD PTR [rsp+0x200],xmm14
    movss  DWORD PTR [rsp+0x1e0],xmm1
    jmp L2230d
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L23170:
    mov    r14,QWORD PTR [rip+0xfef39]  # g_meltHeat+0x10
    test   r14,r14
    je L236f4
    movss  xmm6,DWORD PTR [rip+0xcf268]  # loadConfig
    movss  xmm7,DWORD PTR [rsp+0x110]
    movabs rdi,0x7239b21a38f536ba
    movabs rbp,0x9b1e824ffbb7027a
    jmp L231e0
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L231b0:
    movups xmm1,xmm7
    movss  xmm0,DWORD PTR [r14+0xc]
    mulss  xmm1,xmm6
    subss  xmm0,xmm1
    pxor   xmm1,xmm1
    comiss xmm1,xmm0
    movss  DWORD PTR [r14+0xc],xmm0
    jae L23ad0
L231d4:
    mov    r14,QWORD PTR [r14]
L231d7:
    test   r14,r14
    je L236e0
L231e0:
    mov    edx,DWORD PTR [r14+0x8]
    cmp    edx,r13d
    je L231d4
    mov    rcx,rdi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L231b0
    movsxd rax,DWORD PTR [r14+0x8]
    xor    edx,edx
    lea    rcx,[rip+0xfee9e]  # g_meltHeat
    div    QWORD PTR [rip+0xfee9f]  # g_meltHeat+0x8
    mov    rax,QWORD PTR [rip+0xfee90]  # g_meltHeat
    mov    rax,QWORD PTR [rax+rdx*8]
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L23218:
    mov    r8,rax
    mov    rax,QWORD PTR [rax]
    cmp    r14,rax
    jne L23218
L23223:
    mov    r9,r14
    call start_of_game+660240  # std::_Hashtable<int, std::pair<int const, float>, std::allocator
    mov    r14,rax
    jmp L231d7
L23230:
    movabs rcx,0x16c090630df1f89
    call   QWORD PTR [rip+0x1039c0]  # nativeInit
    call   QWORD PTR [rip+0x1039aa]  # nativeCall
    mov    ebp,DWORD PTR [rax]
    test   ebp,ebp
    jne L2283d
    movss  xmm2,DWORD PTR [rdi+0x5f8]
    lea    rdx,[rip+0xcea72]  # __data_end__+0x9cd1
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    jmp L2283d
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L23278:
    mov    rdx,QWORD PTR [rax+0x5d8]
    movabs rcx,0x68e835a1d0dc0e3
    call start_of_game+250528  # void invoke<void, char const*>
    jmp L226d2
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L23298:
    mov    edx,DWORD PTR [rsp+0x3c0]
    movabs rcx,0xe1ef3c1216aff2cd
    call start_of_game+251440  # void invoke<void, int>
    jmp L226b5
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L232b8:
    mov    eax,DWORD PTR [rsp+0xc0]
    movss  xmm1,DWORD PTR [rip+0xcede5]  # loadConfig
    lea    rcx,[rip+0xce7bb]  # __data_end__+0x9a89
    movdqu xmm5,XMMWORD PTR [rsp+0x150]
    mov    DWORD PTR [rip+0x10215f],eax  # g_lastPulse
    add    eax,0x5a
    mov    DWORD PTR [rip+0x102152],eax  # g_pulseDrawUntil
    mov    rax,QWORD PTR [rsp+0x160]
    movups XMMWORD PTR [rip+0x10212b],xmm5  # g_pulseEnd
    mov    QWORD PTR [rip+0x102134],rax  # g_pulseEnd+0x10
    call sfx_1b0b0
    pxor   xmm0,xmm0
    movss  xmm2,DWORD PTR [r13+0x5f8]
    comiss xmm2,xmm0
    jbe L223c9
    mulss  xmm2,DWORD PTR [rip+0xcedf9]  # loadConfig
    lea    rdx,[rip+0xc514b]  # __data_end__+0x471
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    jmp L223c9
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L23340:
    mov    r13d,DWORD PTR [rip+0x10218d]  # g_target
    movabs rcx,0x3317dedb88c95038
    call   QWORD PTR [rip+0x1038a9]  # nativeInit
    mov    ecx,r13d
    call   QWORD PTR [rip+0x103898]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10388d]  # nativePush64
    call   QWORD PTR [rip+0x10387f]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L21eb5
    mov    edx,DWORD PTR [rip+0x102153]  # g_target
    lea    rcx,[rsp+0x210]
    call headPos_2470
    movups xmm2,xmm12
    movss  xmm0,DWORD PTR [rip+0xcedf6]  # loadConfig
    movups xmm1,xmm8
    lea    rax,[rsp+0x1d0]
    movss  xmm14,DWORD PTR [rsp+0x210]
    movss  xmm13,DWORD PTR [rsp+0x218]
    mov    QWORD PTR [rsp+0x230],0x0
    mulss  xmm2,xmm0
    mov    QWORD PTR [rsp+0x40],rax
    lea    rax,[rsp+0x230]
    movss  xmm15,DWORD PTR [rsp+0x220]
    mulss  xmm1,xmm0
    mov    QWORD PTR [rsp+0x38],rax
    movups xmm3,xmm14
    mulss  xmm0,xmm7
    mov    QWORD PTR [rsp+0x108],rax
    mov    eax,DWORD PTR [rsp+0x3c0]
    movss  DWORD PTR [rsp+0x28],xmm15
    mov    DWORD PTR [rsp+0x30],eax
    addss  xmm2,xmm10
    movss  DWORD PTR [rsp+0x20],xmm13
    mov    DWORD PTR [rsp+0x1d0],0x0
    addss  xmm1,xmm9
    addss  xmm0,xmm11
    mov    QWORD PTR [rsp+0x238],0x0
    mov    QWORD PTR [rsp+0x240],0x0
    call raycast_1a50
    test   al,al
    jne L24350
    mov    eax,DWORD PTR [rip+0x10207c]  # g_target
L23458:
    mov    rdx,QWORD PTR [rsp+0x220]
    movdqu xmm4,XMMWORD PTR [rsp+0x210]
    mov    QWORD PTR [rsp+0x160],rdx
    movups XMMWORD PTR [rsp+0x150],xmm4
L23479:
    mov    DWORD PTR [rsp+0x12c],eax
    mov    r14d,0x1
    jmp L21fe8
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L23490:
    mov    esi,DWORD PTR [rsp+0xc0]
    pxor   xmm0,xmm0
    mov    rcx,r12
    mov    r8,QWORD PTR [rsp+0xd8]
    lea    rdx,[rip+0x101f73]  # g_pulseEnd
    sub    eax,esi
    cvtsi2ss xmm0,rax
    mulss  xmm0,DWORD PTR [rip+0xcece8]  # loadConfig
    divss  xmm0,DWORD PTR [rip+0xcedb0]  # loadConfig
    cvttss2si r9d,xmm0
    call drawBeam_78d0
    jmp L225a7
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L234d8:
    movss  xmm2,DWORD PTR [rsp+0x104]
    movups xmm3,xmm9
    movss  xmm1,DWORD PTR [rsp+0x100]
    movss  xmm0,DWORD PTR [rsp+0xfc]
    call vlen_1bb0
    movss  xmm1,DWORD PTR [rsp+0xf8]
    movss  xmm2,DWORD PTR [rsp+0xe0]
    mov    DWORD PTR [rsp+0x1d4],0x0
    mov    DWORD PTR [rsp+0x1dc],0x0
    mov    DWORD PTR [rsp+0x1e4],0x0
    mulss  xmm1,xmm0
    mov    DWORD PTR [rsp+0x1f4],0x0
    mulss  xmm2,xmm0
    mulss  xmm0,DWORD PTR [rsp+0xec]
    mov    DWORD PTR [rsp+0x1fc],0x0
    mov    DWORD PTR [rsp+0x204],0x0
    addss  xmm3,xmm0
    addss  xmm0,DWORD PTR [rsp+0xd0]
    movss  DWORD PTR [rsp+0x1d0],xmm3
    movups xmm3,xmm8
    movss  DWORD PTR [rsp+0x1f0],xmm0
    addss  xmm3,xmm2
    addss  xmm2,xmm5
    movss  DWORD PTR [rsp+0x1d8],xmm3
    movups xmm3,xmm7
    movss  DWORD PTR [rsp+0x1f8],xmm2
    addss  xmm3,xmm1
    addss  xmm1,DWORD PTR [rsp+0xc4]
    movss  DWORD PTR [rsp+0x1e0],xmm3
    movss  DWORD PTR [rsp+0x200],xmm1
    jmp L2230d
    nop    DWORD PTR [rax]
L235c8:
    movss  xmm1,DWORD PTR [rsp+0xe8]
    movss  xmm4,DWORD PTR [rsp+0xe4]
    subss  xmm4,DWORD PTR [rsp+0xf0]
    subss  xmm1,xmm12
    movss  DWORD PTR [rsp+0xfc],xmm4
    movups xmm0,xmm4
    xorps  xmm0,XMMWORD PTR [rip+0xceac5]  # loadConfig
    movss  DWORD PTR [rsp+0x100],xmm1
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xcecdf]  # loadConfig
    mov    edx,DWORD PTR [rsp+0x3c0]
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    cmp    QWORD PTR [rip+0x10329d],0x0  # C+0xf30
    je L2205e
    cmp    QWORD PTR [rip+0x1032af],0x0  # C+0xf50
    je L2205e
    lea    r8,[rip+0x10329a]  # C+0xf48
    mov    r9d,DWORD PTR [rip+0x1032b3]  # C+0xf68
    mov    ecx,DWORD PTR [rsp+0x3c0]
    lea    rdx,[r8-0x20]
    call playAnim_146e0
    jmp L2205e
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L23670:
    mov    BYTE PTR [rip+0x101dc9],0x1  # g_laserActive
    call   rbp
    mov    DWORD PTR [rip+0xfe9f9],eax  # g_beamOnAt
    lea    rax,[rbx+rbx*2]
    lea    rdi,[rax+rax*8]
    shl    rdi,0x4
    add    rdi,rsi
    cmp    QWORD PTR [rdi+0x5e0],0x0
    jne L23c20
L2369c:
    cmp    DWORD PTR [rdi+0x550],0x1
    je L21c44
    jmp L21c20
    xchg   ax,ax
L236b0:
    movss  xmm10,DWORD PTR [rip+0xcea27]  # loadConfig
    movups xmm6,xmm13
    movss  xmm13,DWORD PTR [rsp+0x114]
    jmp L2283d
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L236d0:
    call reticleAimDir_3770
    jmp L21e63
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L236e0:
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    mov    r15d,DWORD PTR [rsi+rax*1+0x550]
L236f4:
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    add    rax,rsi
    cmp    DWORD PTR [rax+0x5fc],0x1
    je L24133
    mov    r14d,DWORD PTR [rax+0x578]
    test   r14d,r14d
    js L237dc
    cmp    r15d,0x1
    je L23bc9
    mov    eax,DWORD PTR [rax+0x57c]
    mov    edx,0x1e
    mov    ecx,DWORD PTR [rsp+0xc0]
    sub    ecx,DWORD PTR [rip+0x101db2]  # g_lastHeatExplode
    cmp    eax,edx
    cmovl  eax,edx
    cmp    eax,ecx
    jae L237dc
    xor    edi,edi
    mov    r13d,0x3f19999a
L23757:
    mov    eax,DWORD PTR [rsp+0xc0]
    movabs rcx,0x172aa1b624fa1013
    mov    DWORD PTR [rip+0x101d86],eax  # g_lastHeatExplode
    call   QWORD PTR [rip+0x10348c]  # nativeInit
    mov    ecx,DWORD PTR [rsp+0x3c0]
    call   QWORD PTR [rip+0x103477]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xc8]
    call   QWORD PTR [rip+0x103469]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd0]
    call   QWORD PTR [rip+0x10345b]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x103450]  # nativePush64
    movsxd rcx,r14d
    call   QWORD PTR [rip+0x103447]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x10343e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x103433]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10342b]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x103422]  # nativePush64
    call   QWORD PTR [rip+0x103414]  # nativeCall
L237dc:
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    add    rax,rsi
    cmp    BYTE PTR [rax+0x584],0x0
    je L238f0
    mov    eax,DWORD PTR [rax+0x588]
    test   eax,eax
    jle L238f0
    mov    edx,DWORD PTR [rsp+0xc0]
    sub    edx,DWORD PTR [rip+0x101cdd]  # g_lastHeatFire
    cmp    eax,edx
    jae L238f0
    mov    eax,DWORD PTR [rsp+0xc0]
    movabs rcx,0x6b83617e04503888
    mov    DWORD PTR [rip+0x101cbe],eax  # g_lastHeatFire
    call   QWORD PTR [rip+0x1033c8]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0xc8]
    call   QWORD PTR [rip+0x1033b2]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd0]
    call   QWORD PTR [rip+0x1033a4]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x103399]  # nativePush64
    mov    ecx,0x3
    call   QWORD PTR [rip+0x10338e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x103386]  # nativePush64
    call   QWORD PTR [rip+0x103378]  # nativeCall
    mov    eax,DWORD PTR [rax]
    mov    DWORD PTR [rsp+0x230],eax
    test   eax,eax
    jne L24650
L23889:
    mov    rax,QWORD PTR [rip+0x101a08]  # g_scriptFires+0x8
L23890:
    mov    rdx,QWORD PTR [rip+0x1019f9]  # g_scriptFires
    sub    rax,rdx
    cmp    rax,0x64
    jbe L238f0
    movabs rcx,0x7ff548385680673f
    mov    edx,DWORD PTR [rdx]
    call start_of_game+251440  # void invoke<void, int>
    mov    rcx,QWORD PTR [rip+0x1019d8]  # g_scriptFires
    mov    rax,QWORD PTR [rip+0x1019d9]  # g_scriptFires+0x8
    lea    rdx,[rcx+0x4]
    cmp    rax,rdx
    je L238e4
    mov    r8,rax
    sub    r8,rdx
    cmp    r8,0x4
    jle L24987
    call start_of_game+249096  # memmove
    mov    rax,QWORD PTR [rip+0x1019b4]  # g_scriptFires+0x8
L238e4:
    sub    rax,0x4
    mov    QWORD PTR [rip+0x1019a9],rax  # g_scriptFires+0x8
    nop
L238f0:
    movss  xmm6,DWORD PTR [rsp+0x110]
    mov    r9,QWORD PTR [rsp+0xd8]
    lea    rdx,[rsp+0x150]
    mov    r8d,DWORD PTR [rsp+0x12c]
    mov    ecx,DWORD PTR [rsp+0x3c0]
    movss  DWORD PTR [rsp+0x20],xmm6
    call applyLaserEffect_151d0
    mov    edx,DWORD PTR [rsp+0x12c]
    test   edx,edx
    je L225a7
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L225a7
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x524ac5ecea15343e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L24481
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    movss  xmm0,DWORD PTR [rsi+rax*1+0x56c]
    cmp    r15d,0x1
    je L24698
    mulss  xmm0,DWORD PTR [rsp+0x110]
    movss  xmm1,DWORD PTR [rip+0xce715]  # loadConfig
    call start_of_game+209728  # fmaxf
L2399c:
    cvttss2si r8d,xmm0
    test   r8d,r8d
    jle L239d2
L239a6:
    mov    DWORD PTR [rsp+0x28],0x0
    mov    edx,DWORD PTR [rsp+0x12c]
    mov    r9d,0x1
    movabs rcx,0x697157ced63f18d4
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
L239d2:
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    cmp    BYTE PTR [rsi+rax*1+0x584],0x0
    jne L246ee
L239ec:
    lea    rax,[rbx+rbx*2]
    pxor   xmm0,xmm0
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    movss  xmm6,DWORD PTR [rsi+rax*1+0x574]
    comiss xmm6,xmm0
    jbe L24676
    cmp    r15d,0x1
    je L24680
L23a18:
    mov    DWORD PTR [rsp+0x38],0x0
    mov    edx,DWORD PTR [rsp+0x12c]
    mov    r9d,0x5dc
    mov    r8d,0x5dc
    mov    DWORD PTR [rsp+0x30],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm1,DWORD PTR [rip+0xce6fe]  # loadConfig
    movss  xmm0,DWORD PTR [rsp+0xf8]
    mulss  xmm0,xmm6
    call start_of_game+209728  # fmaxf
    mov    edx,DWORD PTR [rsp+0x12c]
    movss  xmm3,DWORD PTR [rsp+0xe0]
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm2,DWORD PTR [rsp+0xec]
    movss  DWORD PTR [rsp+0x20],xmm0
    mulss  xmm3,xmm6
    mulss  xmm2,xmm6
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    jmp L225a7
    nop
L23ab0:
    mov    r8d,DWORD PTR [rsp+0xc0]
    mov    edx,0x1
    mov    ecx,esi
    call freezeEntity_aa20
    jmp L22dd5
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L23ad0:
    mov    edx,DWORD PTR [r14+0x8]
    mov    rcx,rbp
    call start_of_game+251440  # void invoke<void, int>
    movsxd rax,DWORD PTR [r14+0x8]
    xor    edx,edx
    lea    rcx,[rip+0xfe5b7]  # g_meltHeat
    div    QWORD PTR [rip+0xfe5b8]  # g_meltHeat+0x8
    mov    rax,QWORD PTR [rip+0xfe5a9]  # g_meltHeat
    mov    rax,QWORD PTR [rax+rdx*8]
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L23b00:
    mov    r8,rax
    mov    rax,QWORD PTR [rax]
    cmp    r14,rax
    jne L23b00
    jmp L23223
L23b10:
    mov    r12,QWORD PTR [rsp+0xd8]
    lea    rbp,[rip+0x101901]  # g_pulseEnd
    lea    rcx,[rsp+0x190]
    mov    r9d,edi
    mov    rdx,rbp
    mov    r8,r12
    call drawBeam_78d0
    mov    r9d,edi
    mov    r8,r12
    mov    rdx,rbp
    lea    rcx,[rsp+0x1b0]
    call drawBeam_78d0
    movss  xmm10,DWORD PTR [rip+0xce58c]  # loadConfig
    jmp L2283d
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L23b60:
    lea    rcx,[rip+0xcdefb]  # __data_end__+0x9a62
    call notify_2670
    jmp L2266b
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L23b78:
    cmp    eax,0x1
    je L21cfa
    jmp L2267a
L23b86:
    movabs rcx,0x7239b21a38f536ba
    mov    eax,DWORD PTR [rip+0x1018ae]  # g_laser
    cmp    DWORD PTR [rip+0xc2480],eax  # g_beamPropLaser
    je L23ec4
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L24438
L23baf:
    mov    DWORD PTR [rip+0x10185f],0x0  # g_beamProp
    jmp L22775
L23bbe:
    mov    r13d,0x1
    jmp L21d60
L23bc9:
    mov    edi,0x3e99999a
    mov    r13d,0x3f800000
    jmp L23757
L23bd9:
    mov    eax,DWORD PTR [rip+0x101709]  # g_beamReqAt
    test   eax,eax
    je L22767
    call   rbp
    mov    rdx,QWORD PTR [rsp+0xd8]
    sub    eax,DWORD PTR [rip+0x1016f1]  # g_beamReqAt
    lea    rcx,[rip+0xce0aa]  # __data_end__+0x9ca8
    mov    r8d,eax
    mov    rdx,QWORD PTR [rdx+0xf8]
    call LOG_13b0
    mov    DWORD PTR [rip+0x1016d1],0x0  # g_beamReqAt
    jmp L22767
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L23c20:
    mov    rdx,QWORD PTR [rdi+0x5d8]
    mov    r9d,0x1
    xor    r8d,r8d
    movabs rcx,0x2206bf9a37b7f724
    call start_of_game+250640  # void invoke<void, char const*, int, bool>
    jmp L2369c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L23c48:
    comiss xmm3,DWORD PTR [rip+0xce5dd]  # loadConfig
    jbe L22c72
    movss  xmm3,DWORD PTR [rip+0xce5cf]  # loadConfig
    jmp L22c72
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L23c68:
    movabs rcx,0x7239b21a38f536ba
    mov    edx,r13d
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L22d06
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x524ac5ecea15343e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L243d9
    mov    r8d,DWORD PTR [rsp+0xc0]
    mov    ecx,DWORD PTR [rsp+0x12c]
    mov    edx,0x1
    call freezeEntity_aa20
    jmp L22d06
L23cbe:
    cmp    r13d,DWORD PTR [rip+0x10161b]  # g_beamReqHash
    je L23d94
    mov    DWORD PTR [rip+0x10160e],r13d  # g_beamReqHash
    call   rbp
    movabs rcx,0xd24d37cc275948cc
    mov    DWORD PTR [rip+0x101604],eax  # g_beamReqAt
    mov    rax,QWORD PTR [rip+0x102a5d]  # C+0xda8
    mov    QWORD PTR [rsp+0xf0],rax
    call   QWORD PTR [rip+0x102f07]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0xf0]
    call   QWORD PTR [rip+0x102ef1]  # nativePush64
    call   QWORD PTR [rip+0x102ee3]  # nativeCall
    movabs rcx,0x812595a0644ce1de
    mov    edx,DWORD PTR [rax]
    call start_of_game+250112  # bool invoke<bool, int>
    mov    edx,r13d
    movabs rcx,0x35b9e0803292b641
    mov    BYTE PTR [rsp+0xf0],al
    call start_of_game+250112  # bool invoke<bool, int>
    mov    edx,r13d
    movabs rcx,0xc0296a2edf545e92
    mov    BYTE PTR [rsp+0x114],al
    call start_of_game+250112  # bool invoke<bool, int>
    mov    rdx,QWORD PTR [rsp+0xd8]
    movzx  ecx,BYTE PTR [rsp+0x114]
    mov    r8d,r13d
    movzx  eax,al
    mov    r9,QWORD PTR [rip+0x1029db]  # C+0xda8
    mov    rdx,QWORD PTR [rdx+0xf8]
    mov    DWORD PTR [rsp+0x28],eax
    movzx  eax,BYTE PTR [rsp+0xf0]
    mov    DWORD PTR [rsp+0x30],ecx
    lea    rcx,[rip+0xcdd0d]  # __data_end__+0x9a98
    mov    DWORD PTR [rsp+0x20],eax
    call LOG_13b0
L23d94:
    movabs rcx,0x963d27a58df860ac
    mov    edx,r13d
    call start_of_game+251440  # void invoke<void, int>
    call   rbp
    sub    eax,DWORD PTR [rip+0x10153a]  # g_beamReqAt
    movss  xmm10,DWORD PTR [rip+0xce329]  # loadConfig
    cmp    eax,0x1770
    jbe L227e0
    mov    rbp,QWORD PTR [rip+0x10297f]  # C+0xda8
    mov    BYTE PTR [rip+0x101514],0x1  # g_beamModelBad
    movabs rcx,0xd24d37cc275948cc
    call   QWORD PTR [rip+0x102e20]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x102e0f]  # nativePush64
    call   QWORD PTR [rip+0x102e01]  # nativeCall
    movabs rcx,0x812595a0644ce1de
    mov    edx,DWORD PTR [rax]
    call start_of_game+250112  # bool invoke<bool, int>
    mov    edx,r13d
    movabs rcx,0xc0296a2edf545e92
    mov    ebp,eax
    call start_of_game+250112  # bool invoke<bool, int>
    mov    edx,r13d
    movabs rcx,0x35b9e0803292b641
    mov    BYTE PTR [rsp+0xf0],al
    call start_of_game+250112  # bool invoke<bool, int>
    test   bpl,bpl
    movzx  r8d,BYTE PTR [rsp+0xf0]
    movzx  r9d,al
    je L24412
    test   r8b,r8b
    jne L246b0
    lea    rax,[rip+0xcdd25]  # __data_end__+0x9b78
    xor    r8d,r8d
    mov    edx,0x1
    mov    QWORD PTR [rsp+0x20],rax
    lea    rcx,[rip+0xcdca1]  # __data_end__+0x9b08
    call LOG_13b0
    lea    r9,[rip+0xcdbc8]  # __data_end__+0x9a3b
L23e73:
    mov    rcx,QWORD PTR [rsp+0x108]
    lea    r8,[rip+0xcddcd]  # __data_end__+0x9c4f
    mov    edx,0xa0
    call snprintf_1390
    cmp    BYTE PTR [rip+0x101bdb],0x0  # C+0xce
    je L227cf
    mov    rcx,QWORD PTR [rsp+0x108]
    call notify_2670
    cmp    BYTE PTR [rip+0x101bc1],0x0  # C+0xce
    je L227cf
    lea    rcx,[rip+0xcddae]  # __data_end__+0x9c68
    call notify_2670
    jmp L227cf
L23ec4:
    call start_of_game+250112  # bool invoke<bool, int>
    movss  xmm10,DWORD PTR [rip+0xce20e]  # loadConfig
    test   al,al
    je L22775
L23eda:
    movss  xmm0,DWORD PTR [rip+0xce43a]  # loadConfig
    movss  xmm5,DWORD PTR [rsp+0x114]
    comiss xmm0,xmm5
    ja L227e0
    movss  xmm3,DWORD PTR [rip+0xce1b0]  # loadConfig
    movss  xmm4,DWORD PTR [rip+0xce1d4]  # loadConfig
    movss  xmm0,DWORD PTR [rsp+0x104]
    movss  xmm1,DWORD PTR [rsp+0x100]
    movups xmm2,xmm3
    divss  xmm2,xmm5
    mulss  xmm0,xmm2
    mulss  xmm1,xmm2
    mulss  xmm2,DWORD PTR [rsp+0xfc]
    comiss xmm4,xmm0
    movups xmm14,xmm2
    ja L243d1
    minss  xmm3,xmm0
    movups xmm0,xmm3
L23f42:
    movss  DWORD PTR [rsp+0xf0],xmm1
    call start_of_game+210736  # asinf
    movss  xmm12,DWORD PTR [rip+0xce397]  # loadConfig
    movss  xmm1,DWORD PTR [rsp+0xf0]
    mulss  xmm0,xmm12
    movups xmm11,xmm0
    movups xmm0,xmm14
    xorps  xmm0,XMMWORD PTR [rip+0xce14a]  # loadConfig
    call start_of_game+210784  # atan2f
    mov    ebp,DWORD PTR [rip+0x101497]  # g_beamProp
    movabs rcx,0x8524a8b0171d5e07
    mulss  xmm12,xmm0
    call   QWORD PTR [rip+0x102c6a]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x102c5a]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x102c4f]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x102c47]  # nativePush64
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x102c3c]  # nativePush64
    mov    ecx,0x2
    call   QWORD PTR [rip+0x102c31]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x102c26]  # nativePush64
    call   QWORD PTR [rip+0x102c18]  # nativeCall
    jmp L227e0
L23fdd:
    movabs rcx,0x509d5878eb39e842
    call   QWORD PTR [rip+0x102c13]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0x118]
    call   QWORD PTR [rip+0x102bfd]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xf0]
    call   QWORD PTR [rip+0x102bf0]  # nativePush64
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x102be5]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x102bda]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x102bd2]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x102bca]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x102bc2]  # nativePush64
    call   QWORD PTR [rip+0x102bb4]  # nativeCall
    movss  xmm10,DWORD PTR [rip+0xce09b]  # loadConfig
    mov    edx,DWORD PTR [rax]
    mov    DWORD PTR [rip+0x1013cb],edx  # g_beamProp
    test   edx,edx
    je L227e0
    movabs rcx,0x1a9205c1b9ee827f
    xor    r9d,r9d
    xor    r8d,r8d
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    mov    eax,DWORD PTR [rip+0x1013d4]  # g_laser
    movabs rcx,0x3f428d08be5aae31
    mov    DWORD PTR [rip+0xc1f9c],eax  # g_beamPropLaser
    call   QWORD PTR [rip+0x102b7a]  # nativeInit
    mov    ecx,DWORD PTR [rsp+0x3c0]
    call   QWORD PTR [rip+0x102b65]  # nativePush64
    mov    ecx,0x796e
    call   QWORD PTR [rip+0x102b5a]  # nativePush64
    call   QWORD PTR [rip+0x102b4c]  # nativeCall
    mov    r8d,DWORD PTR [rsp+0x3c0]
    mov    edx,DWORD PTR [rip+0x101366]  # g_beamProp
    movabs rcx,0x6b9bbd38ab0796df
    mov    r9d,DWORD PTR [rax]
    mov    DWORD PTR [rsp+0x78],0x1
    mov    DWORD PTR [rsp+0x80],0x0
    mov    DWORD PTR [rsp+0x70],0x2
    mov    DWORD PTR [rsp+0x68],0x0
    mov    DWORD PTR [rsp+0x60],0x0
    mov    DWORD PTR [rsp+0x58],0x0
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x3ca3d70a
    mov    DWORD PTR [rsp+0x28],0x3df5c28f
    movss  DWORD PTR [rsp+0x20],xmm10
    call start_of_game+253248  # void invoke<void, int, int, int, float, float, float, float, flo
    jmp L23eda
L24133:
    mov    r14,QWORD PTR [rsp+0xd8]
    lea    rdi,[rsp+0x150]
    mov    ecx,DWORD PTR [rsp+0x3c0]
    lea    rdx,[rsp+0x190]
    mov    r8,rdi
    mov    r9,r14
    call fireBeamBullet_2a80
    cmp    r15d,0x1
    je L2417d
    mov    ecx,DWORD PTR [rsp+0x3c0]
    lea    rdx,[rsp+0x1b0]
    mov    r9,r14
    mov    r8,rdi
    call fireBeamBullet_2a80
L2417d:
    movss  xmm6,DWORD PTR [rsp+0x110]
    mov    r9,QWORD PTR [rsp+0xd8]
    mov    rdx,rdi
    mov    r8d,DWORD PTR [rsp+0x12c]
    mov    ecx,DWORD PTR [rsp+0x3c0]
    movss  DWORD PTR [rsp+0x20],xmm6
    call applyLaserEffect_151d0
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    add    rax,rsi
    cmp    BYTE PTR [rax+0x6dc],0x0
    je L241db
    mov    eax,DWORD PTR [rax+0x6ac]
    cmp    eax,0x7
    je L245d3
    cmp    eax,0x2
    je L245d3
L241db:
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    add    rax,rsi
    cmp    BYTE PTR [rax+0x584],0x0
    je L24212
    mov    eax,DWORD PTR [rax+0x588]
    test   eax,eax
    jle L24212
    mov    edx,DWORD PTR [rsp+0xc0]
    sub    edx,DWORD PTR [rip+0x1012e6]  # g_lastHeatFire
    cmp    eax,edx
    jb L247e3
L24212:
    lea    rax,[rbx+rbx*2]
    pxor   xmm0,xmm0
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    movss  xmm1,DWORD PTR [rsi+rax*1+0x574]
    comiss xmm1,xmm0
    jbe L225a7
    mov    edx,DWORD PTR [rsp+0x12c]
    test   edx,edx
    je L225a7
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L225a7
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x524ac5ecea15343e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L225a7
    movss  xmm3,DWORD PTR [rsp+0x104]
    mov    rcx,QWORD PTR [rsp+0x108]
    xor    r11d,r11d
    imul   rbx,rbx,0x1b0
    movss  xmm2,DWORD PTR [rsp+0x100]
    mov    r9d,0x4b0
    movss  xmm1,DWORD PTR [rsp+0xfc]
    mov    r8d,0x4b0
    call vnorm_2500
    mov    DWORD PTR [rsp+0x38],r11d
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x30],r11d
    mov    DWORD PTR [rsp+0x28],r11d
    mov    DWORD PTR [rsp+0x20],r11d
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm1,DWORD PTR [rip+0xcde78]  # loadConfig
    movss  xmm2,DWORD PTR [rsi+rbx*1+0x574]
    movss  DWORD PTR [rsp+0xc0],xmm2
    movups xmm0,xmm2
    mulss  xmm0,DWORD PTR [rsp+0x240]
    call start_of_game+209728  # fmaxf
    mov    edx,DWORD PTR [rsp+0x12c]
    movss  xmm2,DWORD PTR [rsp+0xc0]
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm3,DWORD PTR [rsp+0x238]
    movss  DWORD PTR [rsp+0x20],xmm0
    mulss  xmm3,xmm2
    mulss  xmm2,DWORD PTR [rsp+0x230]
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    jmp L225a7
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L24350:
    mov    edx,DWORD PTR [rsp+0x1d0]
    mov    eax,DWORD PTR [rip+0x101177]  # g_target
    test   edx,edx
    je L23458
    cmp    edx,eax
    je L23458
    movss  xmm0,DWORD PTR [rsp+0x230]
    movss  xmm2,DWORD PTR [rsp+0x240]
    movss  xmm1,DWORD PTR [rsp+0x238]
    subss  xmm0,xmm14
    subss  xmm2,xmm15
    subss  xmm1,xmm13
    call vlen_1bb0
    comiss xmm0,DWORD PTR [rip+0xcde89]  # loadConfig
    jbe L23458
    mov    rax,QWORD PTR [rsp+0x240]
    movdqu xmm4,XMMWORD PTR [rsp+0x230]
    mov    QWORD PTR [rsp+0x160],rax
    mov    eax,edx
    movups XMMWORD PTR [rsp+0x150],xmm4
    jmp L23479
L243d1:
    movups xmm0,xmm4
    jmp L23f42
L243d9:
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x6ac7003fa6e5575e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L22d06
    mov    r8d,DWORD PTR [rsp+0xc0]
    mov    ecx,DWORD PTR [rsp+0x12c]
    xor    edx,edx
    call freezeEntity_aa20
    jmp L22d06
L24412:
    lea    rax,[rip+0xcd7bf]  # __data_end__+0x9bd8
    xor    edx,edx
    lea    rcx,[rip+0xcd6e6]  # __data_end__+0x9b08
    mov    QWORD PTR [rsp+0x20],rax
    call LOG_13b0
    lea    r9,[rip+0xcd5e8]  # __data_end__+0x9a1b
    jmp L23e73
L24438:
    mov    edx,DWORD PTR [rip+0x100fda]  # g_beamProp
    mov    r9d,0x1
    mov    r8d,0x1
    movabs rcx,0x961ac54bf0613f5d
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    movabs rcx,0xb736a491e64a32cf
    call   QWORD PTR [rip+0x102797]  # nativeInit
    lea    rcx,[rip+0x100fa8]  # g_beamProp
    call   QWORD PTR [rip+0x102782]  # nativePush64
    call   QWORD PTR [rip+0x102774]  # nativeCall
    jmp L23baf
L24481:
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x6ac7003fa6e5575e
    call start_of_game+250112  # bool invoke<bool, int>
    mov    edx,DWORD PTR [rsp+0x12c]
    test   al,al
    je L24727
    movabs rcx,0xeef059fad016d209
    pxor   xmm6,xmm6
    call start_of_game+250480  # int invoke<int, int>
    cvtsi2ss xmm6,eax
    cmp    r15d,0x1
    je L24943
    movss  xmm0,DWORD PTR [rsp+0x110]
    lea    rax,[rbx+rbx*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    mulss  xmm0,DWORD PTR [rsi+rax*1+0x570]
L244e5:
    subss  xmm6,xmm0
    movss  xmm0,DWORD PTR [rip+0xcdda3]  # loadConfig
    mov    edx,DWORD PTR [rsp+0x12c]
    comiss xmm0,xmm6
    jb L248e5
    xor    r9d,r9d
    mov    r8d,0x1
    movabs rcx,0xba71116adf5b514c
    call start_of_game+251872  # void invoke<void, int, bool, bool>
L24519:
    lea    rax,[rbx+rbx*2]
    pxor   xmm1,xmm1
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    movss  xmm0,DWORD PTR [rsi+rax*1+0x574]
    comiss xmm0,xmm1
    jbe L225a7
    movss  xmm3,DWORD PTR [rsp+0xec]
    movss  DWORD PTR [rsp+0x28],xmm0
    xor    r8d,r8d
    xor    r9d,r9d
    movss  xmm1,DWORD PTR [rip+0xcdc3c]  # loadConfig
    mov    DWORD PTR [rsp+0x68],r8d
    movabs rcx,0xc5f68be9613e2d18
    mov    r8d,0x1
    mulss  xmm3,xmm0
    mov    DWORD PTR [rsp+0x70],0x1
    mov    edx,DWORD PTR [rsp+0x12c]
    mulss  xmm0,DWORD PTR [rsp+0xe0]
    mov    DWORD PTR [rsp+0x60],0x1
    mov    DWORD PTR [rsp+0x58],0x1
    mov    DWORD PTR [rsp+0x50],r9d
    mov    DWORD PTR [rsp+0x48],r9d
    mulss  xmm3,xmm1
    mov    DWORD PTR [rsp+0x40],0x0
    mulss  xmm0,xmm1
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252880  # void invoke<void, int, int, float, float, float, float, float, f
    jmp L225a7
L245d3:
    mov    edx,DWORD PTR [rsp+0x12c]
    test   edx,edx
    je L241db
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L241db
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x524ac5ecea15343e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L241db
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x28d3fed7190d3a0b
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L241db
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0xf6a9d9708f6f23df
    call start_of_game+251440  # void invoke<void, int>
    jmp L241db
L24650:
    mov    rdx,QWORD PTR [rip+0x100c41]  # g_scriptFires+0x8
    cmp    rdx,QWORD PTR [rip+0x100c42]  # g_scriptFires+0x10
    je L2492a
    mov    DWORD PTR [rdx],eax
    lea    rax,[rdx+0x4]
    mov    QWORD PTR [rip+0x100c27],rax  # g_scriptFires+0x8
    jmp L23890
L24676:
    cmp    r15d,0x1
    jne L225a7
L24680:
    movss  xmm1,DWORD PTR [rip+0xcdbc8]  # loadConfig
    movups xmm0,xmm6
    call start_of_game+209728  # fmaxf
    movups xmm6,xmm0
    jmp L23a18
L24698:
    pxor   xmm1,xmm1
    comiss xmm0,xmm1
    ja L2399c
    mov    r8d,0x96
    jmp L239a6
L246b0:
    test   r9b,r9b
    je L248b3
    lea    rax,[rip+0xcd620]  # __data_end__+0x9ce0
    mov    r9d,0x1
    mov    r8d,0x1
    mov    edx,0x1
    mov    QWORD PTR [rsp+0x20],rax
    lea    rcx,[rip+0xcd42b]  # __data_end__+0x9b08
    call LOG_13b0
    lea    r9,[rip+0xcd343]  # __data_end__+0x9a2c
    jmp L23e73
L246ee:
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x28d3fed7190d3a0b
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L239ec
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0xf6a9d9708f6f23df
    call start_of_game+251440  # void invoke<void, int>
    jmp L239ec
L24727:
    movabs rcx,0x8d68c8fd0faca94e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L225a7
    imul   rbx,rbx,0x1b0
    movss  xmm1,DWORD PTR [rip+0xcda17]  # loadConfig
    movss  xmm0,DWORD PTR [rsi+rbx*1+0x574]
    call start_of_game+209728  # fmaxf
    xor    ecx,ecx
    xor    edx,edx
    mov    r8d,0x1
    movups xmm3,xmm0
    mov    DWORD PTR [rsp+0x68],edx
    movss  xmm0,DWORD PTR [rsp+0xe0]
    mov    DWORD PTR [rsp+0x50],ecx
    mov    edx,DWORD PTR [rsp+0x12c]
    mulss  xmm0,xmm3
    mov    DWORD PTR [rsp+0x48],ecx
    movabs rcx,0xc5f68be9613e2d18
    mulss  xmm3,DWORD PTR [rsp+0xec]
    mov    DWORD PTR [rsp+0x70],0x1
    mov    DWORD PTR [rsp+0x60],0x1
    mov    DWORD PTR [rsp+0x58],0x1
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x40400000
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252880  # void invoke<void, int, int, float, float, float, float, float, f
    jmp L225a7
L247e3:
    mov    eax,DWORD PTR [rsp+0xc0]
    movabs rcx,0x6b83617e04503888
    mov    DWORD PTR [rip+0x100cf6],eax  # g_lastHeatFire
    call   QWORD PTR [rip+0x102400]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0xc8]
    call   QWORD PTR [rip+0x1023ea]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd0]
    call   QWORD PTR [rip+0x1023dc]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x1023d1]  # nativePush64
    mov    ecx,0x3
    call   QWORD PTR [rip+0x1023c6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1023be]  # nativePush64
    call   QWORD PTR [rip+0x1023b0]  # nativeCall
    mov    eax,DWORD PTR [rax]
    mov    DWORD PTR [rsp+0x230],eax
    test   eax,eax
    jne L24965
L24851:
    mov    rdx,QWORD PTR [rip+0x100a38]  # g_scriptFires
    mov    rax,QWORD PTR [rip+0x100a39]  # g_scriptFires+0x8
    sub    rax,rdx
    cmp    rax,0x64
    jbe L24212
    movabs rcx,0x7ff548385680673f
    mov    edx,DWORD PTR [rdx]
    call start_of_game+251440  # void invoke<void, int>
    mov    rcx,QWORD PTR [rip+0x100a0c]  # g_scriptFires
    mov    r8,QWORD PTR [rip+0x100a0d]  # g_scriptFires+0x8
    lea    rdx,[rcx+0x4]
    cmp    r8,rdx
    je L248a6
    sub    r8,rdx
    cmp    r8,0x4
    jle L24997
    call start_of_game+249096  # memmove
L248a6:
    sub    QWORD PTR [rip+0x1009ea],0x4  # g_scriptFires+0x8
    jmp L24212
L248b3:
    lea    rax,[rip+0xcd47e]  # __data_end__+0x9d38
    xor    r9d,r9d
    mov    r8d,0x1
    mov    edx,0x1
    mov    QWORD PTR [rsp+0x20],rax
    lea    rcx,[rip+0xcd234]  # __data_end__+0x9b08
    call LOG_13b0
    lea    r9,[rip+0xcd16d]  # __data_end__+0x9a4d
    jmp L23e73
L248e5:
    movabs rcx,0x45f6d8eef34abef1
    movups xmm2,xmm6
    subss  xmm2,DWORD PTR [rip+0xcd82e]  # loadConfig
    call start_of_game+251936  # void invoke<void, int, float>
    xor    r10d,r10d
    cvttss2si r8d,xmm6
    xor    r9d,r9d
    mov    DWORD PTR [rsp+0x20],r10d
    mov    edx,DWORD PTR [rsp+0x12c]
    movabs rcx,0x6b76dc1f3ae6e6a3
    call start_of_game+253664  # void invoke<void, int, int, int, int>
    jmp L24519
L2492a:
    mov    r8,QWORD PTR [rsp+0x108]
    lea    rcx,[rip+0x100957]  # g_scriptFires
    call start_of_game+826768  # void std::vector<int, std::allocator<int> >::_M_realloc_insert<i
    jmp L23889
L24943:
    imul   rax,rbx,0x1b0
    movss  xmm1,DWORD PTR [rip+0xcd9aa]  # loadConfig
    movss  xmm0,DWORD PTR [rsi+rax*1+0x570]
    call start_of_game+209728  # fmaxf
    jmp L244e5
L24965:
    mov    rdx,QWORD PTR [rip+0x10092c]  # g_scriptFires+0x8
    cmp    rdx,QWORD PTR [rip+0x10092d]  # g_scriptFires+0x10
    je L249a7
    mov    DWORD PTR [rdx],eax
    add    rdx,0x4
    mov    QWORD PTR [rip+0x100916],rdx  # g_scriptFires+0x8
    jmp L24851
L24987:
    jne L238e4
    mov    edx,DWORD PTR [rcx+0x4]
    mov    DWORD PTR [rcx],edx
    jmp L238e4
L24997:
    jne L248a6
    mov    eax,DWORD PTR [rcx+0x4]
    mov    DWORD PTR [rcx],eax
    jmp L248a6
L249a7:
    mov    r8,QWORD PTR [rsp+0x108]
    lea    rcx,[rip+0x1008da]  # g_scriptFires
    call start_of_game+826768  # void std::vector<int, std::allocator<int> >::_M_realloc_insert<i
    jmp L24851
    mov    rbx,rax
    mov    rcx,r15
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rcx,r15
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L249de:
    mov    rcx,QWORD PTR [rsp+0x108]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    jmp L249de
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
