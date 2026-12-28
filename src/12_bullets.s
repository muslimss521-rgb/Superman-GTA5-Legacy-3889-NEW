
# RVA 024a00  tickBullets(int, float)
tickBullets_24a00:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x278
    movups XMMWORD PTR [rsp+0x1d0],xmm6
    movups XMMWORD PTR [rsp+0x1e0],xmm7
    movups XMMWORD PTR [rsp+0x1f0],xmm8
    movups XMMWORD PTR [rsp+0x200],xmm9
    movups XMMWORD PTR [rsp+0x210],xmm10
    movups XMMWORD PTR [rsp+0x220],xmm11
    movups XMMWORD PTR [rsp+0x230],xmm12
    movups XMMWORD PTR [rsp+0x240],xmm13
    movups XMMWORD PTR [rsp+0x250],xmm14
    movups XMMWORD PTR [rsp+0x260],xmm15
    cmp    BYTE PTR [rip+0x1012f6],0x0  # C+0x3c8
    mov    edi,ecx
    movups xmm9,xmm1
    je L25c90
    movzx  r12d,BYTE PTR [rip+0x100a74]  # g_bulletTime
    test   r12b,r12b
    jne L25280
    mov    rax,QWORD PTR [rip+0x1008ea]  # g_bullets
    cmp    QWORD PTR [rip+0x1008eb],rax  # g_bullets+0x8
    je L25067
    mov    r13d,ecx
L24aa6:
    movabs rcx,0x17c07fc640e86b4e
    call   QWORD PTR [rip+0x10214a]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x102139]  # nativePush64
    mov    ecx,0x60f2
    call   QWORD PTR [rip+0x10212e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x102126]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10211e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x102116]  # nativePush64
    call   QWORD PTR [rip+0x102108]  # nativeCall
    lea    rcx,[rsp+0x110]
    mov    edx,edi
    movss  xmm11,DWORD PTR [rax]
    movss  xmm12,DWORD PTR [rax+0x8]
    movss  xmm10,DWORD PTR [rax+0x10]
    call headPos_2470
    movss  xmm8,DWORD PTR [rsp+0x110]
    movss  xmm7,DWORD PTR [rsp+0x118]
    movss  xmm6,DWORD PTR [rsp+0x120]
    call   QWORD PTR [rip+0x1068e6]  # __imp_GetTickCount
    cmp    BYTE PTR [rip+0x1009c9],0x0  # g_bulletTime
    mov    DWORD PTR [rsp+0xd8],eax
    jne L25760
L24b3e:
    mov    rbx,QWORD PTR [rip+0x10083b]  # g_bullets
    mov    rbp,QWORD PTR [rip+0x10083c]  # g_bullets+0x8
L24b4c:
    cmp    rbx,rbp
    je L25067
L24b55:
    lea    r9,[rip+0x100824]  # g_bullets
    movss  xmm6,DWORD PTR [rip+0xcd548]  # loadConfig
    xor    r14d,r14d
    mov    r10,rbx
    mov    QWORD PTR [rsp+0xc8],r9
    movss  xmm8,DWORD PTR [rip+0xcd879]  # loadConfig
    movss  DWORD PTR [rsp+0xd0],xmm10
    movss  DWORD PTR [rsp+0x2c8],xmm9
    nop
L24b90:
    mov    rbp,r14
    shl    rbp,0x6
    lea    r15,[r10+rbp*1]
    cmp    BYTE PTR [r15+0x3c],0x0
    movss  xmm15,DWORD PTR [r15+0x10]
    movss  xmm14,DWORD PTR [r15+0x8]
    movss  xmm7,DWORD PTR [r15]
    jne L25168
    movss  xmm0,DWORD PTR [rsp+0x2c8]
    mulss  xmm0,DWORD PTR [r15+0x30]
    mov    DWORD PTR [r15+0x4],0x0
    movss  xmm1,DWORD PTR [r15+0x28]
    movss  xmm3,DWORD PTR [r15+0x20]
    mov    DWORD PTR [r15+0xc],0x0
    movss  xmm2,DWORD PTR [r15+0x18]
    cmp    BYTE PTR [rip+0x10119d],0x0  # C+0x3ec
    mov    DWORD PTR [r15+0x14],0x0
    mulss  xmm1,xmm0
    mulss  xmm3,xmm0
    mulss  xmm2,xmm0
    addss  xmm0,DWORD PTR [r15+0x34]
    addss  xmm1,xmm15
    movss  DWORD PTR [r15+0x34],xmm0
    addss  xmm3,xmm14
    addss  xmm2,xmm7
    movss  DWORD PTR [r15+0x10],xmm1
    movss  DWORD PTR [r15+0x8],xmm3
    movss  DWORD PTR [r15],xmm2
    je L24c75
    movups xmm0,xmm2
    movups xmm4,xmm3
    subss  xmm0,xmm11
    subss  xmm4,xmm12
    mulss  xmm0,xmm0
    mulss  xmm4,xmm4
    addss  xmm0,xmm4
    movups xmm4,xmm1
    subss  xmm4,DWORD PTR [rsp+0xd0]
    mulss  xmm4,xmm4
    addss  xmm0,xmm4
    movss  xmm4,DWORD PTR [rip+0x101128]  # C+0x3f0
    sqrtss xmm0,xmm0
    comiss xmm4,xmm0
    ja L250e8
L24c75:
    movss  xmm13,DWORD PTR [rip+0x1010fa]  # C+0x3d8
    mov    DWORD PTR [rsp+0x78],0xff
    mov    edx,0x1c
    movabs rcx,0x28477ec23d892089
    mov    DWORD PTR [rsp+0x70],0xff
    mov    rsi,r15
    xor    r12d,r12d
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm1
    movss  DWORD PTR [rsp+0x68],xmm13
    movss  DWORD PTR [rsp+0x60],xmm13
    movss  DWORD PTR [rsp+0x58],xmm13
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    DWORD PTR [rsp+0x88],0xdc
    mov    DWORD PTR [rsp+0x80],0xff
    call L1580
    movss  xmm1,DWORD PTR [r15+0x20]
    movss  xmm14,DWORD PTR [r15]
    movss  xmm0,DWORD PTR [rip+0x101021]  # C+0x3d4
    movss  xmm4,DWORD PTR [r15+0x18]
    movss  xmm2,DWORD PTR [r15+0x8]
    movss  xmm9,DWORD PTR [r15+0x10]
    mulss  xmm1,xmm0
    mulss  xmm4,xmm0
    movups xmm7,xmm2
    mulss  xmm0,DWORD PTR [r15+0x28]
    mov    r15,r14
    mov    r14,rbp
    subss  xmm7,xmm1
    movups xmm1,xmm14
    subss  xmm1,xmm4
    movd   r13d,xmm1
    movups xmm1,xmm9
    subss  xmm1,xmm0
    mov    rbp,r13
    movd   eax,xmm1
    mov    QWORD PTR [rsp+0xc0],rax
L24da4:
    pxor   xmm0,xmm0
    mov    ebx,DWORD PTR [rip+0x100fd6]  # C+0x3e4
    mov    edi,DWORD PTR [rip+0x100fcc]  # C+0x3e0
    movabs rcx,0x6b7256074ae34680
    cvtsi2ss xmm0,r12d
    mov    r13d,DWORD PTR [rip+0x100fb2]  # C+0x3dc
    mulss  xmm0,xmm8
    movups xmm15,xmm0
    addss  xmm0,xmm2
    addss  xmm15,xmm7
    movups xmm10,xmm0
    call   QWORD PTR [rip+0x101e1a]  # nativeInit
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x101e07]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x101dfc]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x101df1]  # nativePush64
    mov    rcx,rbp
    call   QWORD PTR [rip+0x101de8]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x101ddd]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xc0]
    call   QWORD PTR [rip+0x101dcf]  # nativePush64
    mov    ecx,r13d
    call   QWORD PTR [rip+0x101dc6]  # nativePush64
    mov    ecx,edi
    call   QWORD PTR [rip+0x101dbe]  # nativePush64
    mov    ecx,ebx
    call   QWORD PTR [rip+0x101db6]  # nativePush64
    lea    rdx,[r12*8+0x0]
    mov    rax,r12
    sub    rax,rdx
    lea    rcx,[r12+rax*8+0xc8]
    add    r12,0x1
    call   QWORD PTR [rip+0x101d96]  # nativePush64
    call   QWORD PTR [rip+0x101d88]  # nativeCall
    cmp    r12,0x3
    je L24e88
    movss  xmm9,DWORD PTR [rsi+0x10]
    movss  xmm2,DWORD PTR [rsi+0x8]
    movss  xmm14,DWORD PTR [rsi]
    jmp L24da4
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L24e88:
    movss  xmm7,DWORD PTR [rip+0xcd39c]  # loadConfig
    mov    rbp,r14
    mov    edi,0x1
    mov    r14,r15
    movss  xmm15,DWORD PTR [rip+0xcd26c]  # loadConfig
    mov    r15,rsi
    movss  xmm14,DWORD PTR [rip+0xcd3e8]  # loadConfig
    movabs rbx,0x28477ec23d892089
    mulss  xmm7,xmm13
    movss  xmm13,DWORD PTR [rip+0xcd2b8]  # loadConfig
L24ec8:
    pxor   xmm1,xmm1
    movups xmm10,xmm6
    movups xmm0,xmm6
    mov    edx,0x1c
    cvtsi2ss xmm1,edi
    movss  xmm9,DWORD PTR [r15+0x20]
    mov    rcx,rbx
    movss  xmm5,DWORD PTR [rip+0x100e87]  # C+0x3d4
    movss  xmm3,DWORD PTR [r15+0x8]
    movss  xmm4,DWORD PTR [r15+0x18]
    add    edi,0x1
    mulss  xmm1,xmm13
    subss  xmm10,xmm1
    mulss  xmm5,xmm1
    movups xmm2,xmm1
    mulss  xmm2,xmm15
    movups xmm1,xmm10
    mulss  xmm1,xmm14
    mulss  xmm4,xmm5
    subss  xmm0,xmm2
    movss  xmm2,DWORD PTR [r15]
    mulss  xmm9,xmm5
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    cvttss2si eax,xmm1
    mulss  xmm0,xmm7
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    subss  xmm2,xmm4
    mov    DWORD PTR [rsp+0x50],0x0
    subss  xmm3,xmm9
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x88],eax
    mov    eax,DWORD PTR [rip+0x100df2]  # C+0x3e4
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x80],eax
    mov    eax,DWORD PTR [rip+0x100dd9]  # C+0x3e0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x78],eax
    mov    eax,DWORD PTR [rip+0x100dc3]  # C+0x3dc
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x70],eax
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    mulss  xmm5,DWORD PTR [r15+0x28]
    movss  xmm0,DWORD PTR [r15+0x10]
    subss  xmm0,xmm5
    movss  DWORD PTR [rsp+0x20],xmm0
    call L1580
    cmp    edi,0x4
    jne L24ec8
    movss  xmm0,DWORD PTR [r15+0x34]
    comiss xmm0,DWORD PTR [r15+0x38]
    ja L25032
    cmp    BYTE PTR [rip+0x1004e3],0x0  # g_bulletTime
    jne L250d8
    movss  xmm1,DWORD PTR [rip+0x100d4f]  # C+0x3d4
    addss  xmm1,xmm1
    comiss xmm0,xmm1
    jbe L250d8
L25032:
    mov    rcx,QWORD PTR [rsp+0xc8]
    mov    rdx,QWORD PTR [rcx]
    add    rdx,rbp
    call start_of_game+821616  # std::vector<VBullet, std::allocator<VBullet> >::_M_erase
L25045:
    mov    rax,QWORD PTR [rsp+0xc8]
    mov    r10,QWORD PTR [rax]
    mov    rax,QWORD PTR [rip+0x100331]  # g_bullets+0x8
    sub    rax,r10
    sar    rax,0x6
    cmp    r14,rax
    jb L24b90
L25067:
    movups xmm6,XMMWORD PTR [rsp+0x1d0]
    movups xmm7,XMMWORD PTR [rsp+0x1e0]
    movups xmm8,XMMWORD PTR [rsp+0x1f0]
    movups xmm9,XMMWORD PTR [rsp+0x200]
    movups xmm10,XMMWORD PTR [rsp+0x210]
    movups xmm11,XMMWORD PTR [rsp+0x220]
    movups xmm12,XMMWORD PTR [rsp+0x230]
    movups xmm13,XMMWORD PTR [rsp+0x240]
    movups xmm14,XMMWORD PTR [rsp+0x250]
    movups xmm15,XMMWORD PTR [rsp+0x260]
    add    rsp,0x278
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
L250d8:
    add    r14,0x1
    jmp L25045
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L250e8:
    mov    r9d,0x96
    mov    rcx,r15
    mov    r8d,0xdc
    mov    edx,0xff
    call popBullet_40a0
    movss  xmm0,DWORD PTR [rip+0xccfcf]  # loadConfig
    lea    rdx,[rip+0x100bd8]  # C+0x348
    mov    r8,r15
    movss  xmm3,DWORD PTR [rip+0x100bed]  # C+0x368
    lea    rcx,[rdx-0x20]
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    movss  xmm1,DWORD PTR [rip+0xcd0ee]  # loadConfig
    lea    rcx,[rip+0xcc863]  # __data_end__+0x99a8
    call sfx_1b0b0
    mov    rcx,QWORD PTR [rsp+0xc8]
    mov    rdx,QWORD PTR [rcx]
    add    rdx,rbp
    call start_of_game+821616  # std::vector<VBullet, std::allocator<VBullet> >::_M_erase
    jmp L25045
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L25168:
    mov    eax,DWORD PTR [rsp+0xd8]
    pxor   xmm0,xmm0
    add    r14,0x1
    cvtsi2ss xmm0,rax
    mulss  xmm0,DWORD PTR [rip+0xcd080]  # loadConfig
    call start_of_game+212608  # sinf
    mov    DWORD PTR [rsp+0x48],0x0
    movups xmm2,xmm7
    movss  xmm13,DWORD PTR [rip+0xccfe3]  # loadConfig
    movups xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0xcd104]  # loadConfig
    mov    DWORD PTR [rsp+0x40],0x0
    movups xmm3,xmm14
    mulss  xmm0,DWORD PTR [rip+0x100bbc]  # C+0x3d8
    mov    DWORD PTR [rsp+0x38],0x0
    mov    edx,0x1c
    movabs rcx,0x28477ec23d892089
    mulss  xmm1,xmm13
    mov    DWORD PTR [rsp+0x30],0x0
    addss  xmm1,DWORD PTR [rip+0xccfd0]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm15
    mov    DWORD PTR [rsp+0xb0],0x0
    mulss  xmm0,xmm1
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    DWORD PTR [rsp+0x88],0xe6
    mov    DWORD PTR [rsp+0x80],0xff
    mov    DWORD PTR [rsp+0x78],0xd7
    mov    DWORD PTR [rsp+0x70],0x96
    mov    DWORD PTR [rsp+0x50],0x0
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    call L1580
    jmp L25045
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L25280:
    movabs rcx,0x3fef770d40960d5a
    mov    r13d,edi
    movabs r15,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x101963]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x101952]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x101947]  # nativePush64
    call   QWORD PTR [rip+0x101939]  # nativeCall
    movss  xmm6,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x8]
    movss  xmm7,DWORD PTR [rax+0x10]
    lea    rax,[rsp+0x150]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xc8],rax
    call allPeds_6d40
    mov    rax,QWORD PTR [rsp+0x150]
    mov    rbp,QWORD PTR [rsp+0x158]
    mov    QWORD PTR [rsp+0xc0],rax
    mov    rbx,rax
    cmp    rax,rbp
    je L2572d
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L25308:
    mov    esi,DWORD PTR [rbx]
    mov    DWORD PTR [rsp+0xec],esi
    cmp    edi,esi
    je L25720
    mov    rcx,r15
    call   QWORD PTR [rip+0x1018de]  # nativeInit
    mov    r14d,esi
    mov    rcx,r14
    call   QWORD PTR [rip+0x1018ca]  # nativePush64
    call   QWORD PTR [rip+0x1018bc]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L25720
    movabs rcx,0x3317dedb88c95038
    call   QWORD PTR [rip+0x1018b2]  # nativeInit
    mov    rcx,r14
    call   QWORD PTR [rip+0x1018a1]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x101896]  # nativePush64
    call   QWORD PTR [rip+0x101888]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    jne L25720
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x10187e]  # nativeInit
    mov    rcx,r14
    call   QWORD PTR [rip+0x10186d]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x101862]  # nativePush64
    call   QWORD PTR [rip+0x101854]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm0,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rax+0x10]
    subss  xmm2,xmm8
    subss  xmm0,xmm6
    subss  xmm1,xmm7
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0x10099a]  # C+0x3d0
    ja L25720
    mov    QWORD PTR [rsp+0xf0],0x0
    movabs rcx,0x6c4d0409ba1a2bc2
    mov    QWORD PTR [rsp+0xf8],0x0
    mov    QWORD PTR [rsp+0x100],0x0
    call   QWORD PTR [rip+0x1017f0]  # nativeInit
    mov    rcx,r14
    call   QWORD PTR [rip+0x1017df]  # nativePush64
    lea    rcx,[rsp+0xf0]
    call   QWORD PTR [rip+0x1017d1]  # nativePush64
    call   QWORD PTR [rip+0x1017c3]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L25720
    cmp    QWORD PTR [rip+0xffed9],0x0  # g_lastImpact+0x18
    jne L25fa6
    mov    rax,QWORD PTR [rip+0xffec4]  # g_lastImpact+0x10
    test   rax,rax
    jne L2546c
    jmp L26001
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L25460:
    mov    rax,QWORD PTR [rax]
    test   rax,rax
    je L26001
L2546c:
    cmp    esi,DWORD PTR [rax+0x8]
    jne L25460
L25471:
    movss  xmm2,DWORD PTR [rsp+0xf8]
    subss  xmm2,DWORD PTR [rax+0x14]
    movss  xmm0,DWORD PTR [rsp+0xf0]
    subss  xmm0,DWORD PTR [rax+0xc]
    movss  xmm1,DWORD PTR [rsp+0x100]
    subss  xmm1,DWORD PTR [rax+0x1c]
    mulss  xmm2,xmm2
    mulss  xmm0,xmm0
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xccc4a]  # loadConfig
    seta   BYTE PTR [rsp+0xd0]
L254c2:
    lea    rax,[rsp+0xec]
    lea    rcx,[rip+0xffe2f]  # g_lastImpact
    mov    rdx,rax
    mov    QWORD PTR [rsp+0xd8],rax
    call start_of_game+882560  # std::__detail::_Map_base<int, std::pair<int const, Vector3>, std
    movdqu xmm5,XMMWORD PTR [rsp+0xf0]
    cmp    BYTE PTR [rsp+0xd0],0x0
    movups XMMWORD PTR [rax],xmm5
    mov    rdx,QWORD PTR [rsp+0x100]
    mov    QWORD PTR [rax+0x10],rdx
    jne L25dc8
    movabs rcx,0x34616828cd07f1a1
    call   QWORD PTR [rip+0x1016e9]  # nativeInit
    mov    rcx,r14
    call   QWORD PTR [rip+0x1016d8]  # nativePush64
    call   QWORD PTR [rip+0x1016ca]  # nativeCall
    mov    rdx,QWORD PTR [rsp+0xd8]
    lea    rcx,[rip+0xffe0b]  # g_lastShotAt
    mov    r14d,DWORD PTR [rax]
    call start_of_game+883360  # std::__detail::_Map_base<int, std::pair<int const, unsigned long
    mov    QWORD PTR [rsp+0xd0],rax
    test   r14,r14
    je L25720
    mov    r14,QWORD PTR [rip+0x105ebb]  # __imp_GetTickCount
    call   r14
    mov    rdx,QWORD PTR [rsp+0xd0]
    sub    eax,DWORD PTR [rdx]
    cmp    eax,0x45
    jbe L25720
    call   r14
    mov    rdx,QWORD PTR [rsp+0xd0]
    lea    rcx,[rsp+0x110]
    mov    DWORD PTR [rdx],eax
    mov    edx,esi
    call muzzleOf_5430
    lea    rcx,[rsp+0x130]
    mov    r8d,esi
    movabs rdx,0xa794a5a57f8df91
    call start_of_game+249808  # Vector3 invoke<Vector3, int>
    lea    rcx,[rsp+0x170]
    mov    BYTE PTR [rsp+0x1cc],0x0
    movss  xmm1,DWORD PTR [rsp+0x130]
    movss  xmm2,DWORD PTR [rsp+0x138]
    movss  xmm3,DWORD PTR [rsp+0x140]
    movss  DWORD PTR [rsp+0xd0],xmm1
    movss  DWORD PTR [rsp+0xd8],xmm2
    call vnorm_2500
    movss  xmm0,DWORD PTR [rip+0xccb71]  # loadConfig
    movss  xmm4,DWORD PTR [rsp+0x180]
    lea    rcx,[rsp+0x1a8]
    movss  xmm5,DWORD PTR [rsp+0x178]
    movss  xmm2,DWORD PTR [rsp+0xd8]
    mov    DWORD PTR [rsp+0x194],0x0
    movss  xmm1,DWORD PTR [rsp+0xd0]
    mulss  xmm4,xmm0
    mov    DWORD PTR [rsp+0x19c],0x0
    addss  xmm4,DWORD PTR [rsp+0x120]
    mulss  xmm5,xmm0
    mov    DWORD PTR [rsp+0x1a4],0x0
    mulss  xmm0,DWORD PTR [rsp+0x170]
    addss  xmm5,DWORD PTR [rsp+0x118]
    addss  xmm0,DWORD PTR [rsp+0x110]
    movss  DWORD PTR [rsp+0x1a0],xmm4
    movss  DWORD PTR [rsp+0x198],xmm5
    movss  DWORD PTR [rsp+0x190],xmm0
    call vnorm_2500
    movss  xmm0,DWORD PTR [rip+0x1006e0]  # C+0x3cc
    mov    DWORD PTR [rsp+0x1c4],0x0
    movss  DWORD PTR [rsp+0x1c0],xmm0
    movss  xmm0,DWORD PTR [rip+0x1006c8]  # C+0x3d0
L256a8:
    mov    rdx,QWORD PTR [rip+0xffcd9]  # g_bullets+0x8
    lea    r9,[rip+0xffcca]  # g_bullets
    movss  DWORD PTR [rsp+0x1c8],xmm0
    mov    rax,rdx
    sub    rax,QWORD PTR [rip+0xffcb7]  # g_bullets
    cmp    rax,0x36c0
    ja L25720
    cmp    rdx,QWORD PTR [rip+0xffcb8]  # g_bullets+0x10
    je L2600e
    movdqu xmm5,XMMWORD PTR [rsp+0x190]
    add    rdx,0x40
    movups XMMWORD PTR [rdx-0x40],xmm5
    movdqu xmm5,XMMWORD PTR [rsp+0x1a0]
    movups XMMWORD PTR [rdx-0x30],xmm5
    movdqu xmm5,XMMWORD PTR [rsp+0x1b0]
    movups XMMWORD PTR [rdx-0x20],xmm5
    movdqu xmm5,XMMWORD PTR [rsp+0x1c0]
    movups XMMWORD PTR [rdx-0x10],xmm5
    mov    QWORD PTR [rip+0xffc6b],rdx  # g_bullets+0x8
    nop    DWORD PTR [rax]
L25720:
    add    rbx,0x4
    cmp    rbp,rbx
    jne L25308
L2572d:
    cmp    QWORD PTR [rsp+0xc0],0x0
    je L24aa6
    mov    rdx,QWORD PTR [rsp+0x160]
    mov    rcx,QWORD PTR [rsp+0xc0]
    sub    rdx,rcx
    call start_of_game+927136  # operator delete
    jmp L24aa6
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L25760:
    mov    edx,DWORD PTR [rip+0x1002ba]  # C+0x80
    mov    ecx,DWORD PTR [rip+0x100248]  # C+0x14
    call actDown_2ef0
    movzx  r12d,BYTE PTR [rip+0xffd81]  # g_bulletTime
    mov    edi,eax
    test   r12b,r12b
    je L26023
    mov    edx,DWORD PTR [rip+0x1002ae]  # C+0x98
    mov    ecx,DWORD PTR [rip+0x100240]  # C+0x30
    call actDown_2ef0
    cmp    BYTE PTR [rip+0xffd5e],0x0  # g_bulletTime
    mov    r12d,eax
    jne L258fe
    mov    rbp,QWORD PTR [rip+0xffbdc]  # g_bullets+0x8
    mov    rbx,QWORD PTR [rip+0xffbcd]  # g_bullets
L257b3:
    test   dil,dil
    jne L25cb0
    test   r12b,r12b
    je L24b4c
    cmp    rbp,rbx
    je L25067
L257ce:
    pxor   xmm15,xmm15
    movss  xmm4,DWORD PTR [rip+0xcc8d1]  # loadConfig
    movss  xmm5,DWORD PTR [rip+0xccb39]  # loadConfig
    mov    rax,rbx
    movups xmm14,xmm15
    jmp L2589e
    nop
L257f0:
    movups xmm13,xmm4
    divss  xmm13,xmm3
    mulss  xmm2,xmm13
    mulss  xmm1,xmm13
    mulss  xmm0,xmm13
    movups xmm3,xmm2
    mulss  xmm3,xmm2
    movups xmm13,xmm1
    mulss  xmm13,xmm1
    addss  xmm3,xmm13
    movups xmm13,xmm0
    mulss  xmm13,xmm0
    addss  xmm3,xmm13
    sqrtss xmm3,xmm3
    cmpnltss xmm3,xmm5
    movups xmm13,xmm3
    andps  xmm0,xmm3
    andps  xmm1,xmm3
    andnps xmm13,xmm4
    andps  xmm2,xmm3
    orps   xmm0,xmm13
    movups xmm13,xmm3
    andnps xmm3,xmm14
    andnps xmm13,xmm15
    orps   xmm2,xmm3
    orps   xmm1,xmm13
L2585c:
    movss  DWORD PTR [rax+0x18],xmm2
    add    rax,0x40
    movss  DWORD PTR [rax-0x20],xmm1
    movss  DWORD PTR [rax-0x18],xmm0
    movss  xmm0,DWORD PTR [rip+0x10051d]  # C+0x3f4
    mov    DWORD PTR [rax-0x24],0x0
    mov    DWORD PTR [rax-0x1c],0x0
    mov    DWORD PTR [rax-0x14],0x0
    movss  DWORD PTR [rax-0x10],xmm0
    mov    BYTE PTR [rax-0x4],0x0
    cmp    rbp,rax
    je L25d60
L2589e:
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm2,DWORD PTR [rax]
    movss  xmm0,DWORD PTR [rax+0x10]
    subss  xmm1,xmm12
    subss  xmm2,xmm11
    subss  xmm0,xmm10
    movups xmm3,xmm2
    movups xmm13,xmm1
    mulss  xmm13,xmm1
    mulss  xmm3,xmm2
    addss  xmm3,xmm13
    movups xmm13,xmm0
    mulss  xmm13,xmm0
    addss  xmm3,xmm13
    sqrtss xmm3,xmm3
    comiss xmm3,DWORD PTR [rip+0xcc7bf]  # loadConfig
    ja L257f0
    pxor   xmm1,xmm1
    movups xmm0,xmm4
    movups xmm2,xmm1
    jmp L2585c
L258fe:
    mov    edx,DWORD PTR [rip+0x100118]  # C+0x7c
    mov    ecx,DWORD PTR [rip+0x1000a6]  # C+0x10
    call actDown_2ef0
    mov    rbp,QWORD PTR [rip+0xffa72]  # g_bullets+0x8
    mov    rbx,QWORD PTR [rip+0xffa63]  # g_bullets
    test   al,al
    je L257b3
    test   dil,dil
    jne L25d6e
    test   r12b,r12b
    jne L25d82
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L25940:
    mov    ecx,DWORD PTR [rip+0x100456]  # C+0x3fc
    mov    eax,0x1
    mov    r8d,DWORD PTR [rsp+0xd8]
    sub    r8d,DWORD PTR [rip+0xff992]  # g_lastSnipe
    test   ecx,ecx
    cmovle ecx,eax
    mov    eax,0x3e8
    xor    edx,edx
    idiv   ecx
    cmp    eax,r8d
    jae L24b4c
    movss  xmm2,DWORD PTR [rip+0x10041f]  # C+0x3f8
    cmp    rbp,rbx
    je L25067
    sub    rbp,rbx
    mov    rax,rbx
    xor    edx,edx
    mov    ecx,0xffffffff
    sar    rbp,0x6
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L25998:
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm3,DWORD PTR [rax]
    movss  xmm0,DWORD PTR [rax+0x10]
    subss  xmm1,xmm7
    subss  xmm3,xmm8
    subss  xmm0,xmm6
    mulss  xmm1,xmm1
    mulss  xmm3,xmm3
    mulss  xmm0,xmm0
    addss  xmm1,xmm3
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm2,xmm0
    minss  xmm0,xmm2
    cmova  ecx,edx
    add    rdx,0x1
    movups xmm2,xmm0
    add    rax,0x40
    cmp    rdx,rbp
    jb L25998
    test   ecx,ecx
    js L24b55
    mov    eax,DWORD PTR [rsp+0xd8]
    movsxd rdi,ecx
    lea    rcx,[rsp+0x150]
    lea    r8,[rip+0xfff9a]  # C
    shl    rdi,0x6
    lea    r12,[rsp+0x130]
    lea    r13,[rsp+0x190]
    mov    r9d,0xff
    mov    DWORD PTR [rip+0xff8c6],eax  # g_lastSnipe
    movsxd rax,DWORD PTR [rip+0xffa17]  # g_laser
    movdqu xmm5,XMMWORD PTR [rbx+rdi*1]
    lea    rax,[rax+rax*2]
    lea    rdx,[rax+rax*8]
    mov    rax,QWORD PTR [rbx+rdi*1+0x10]
    movups XMMWORD PTR [rsp+0x130],xmm5
    movss  xmm2,DWORD PTR [rsp+0x138]
    movss  xmm1,DWORD PTR [rsp+0x130]
    shl    rdx,0x4
    mov    QWORD PTR [rsp+0x140],rax
    subss  xmm2,xmm7
    movss  xmm3,DWORD PTR [rsp+0x140]
    lea    rbx,[r8+rdx*1]
    subss  xmm1,xmm8
    lea    rbp,[r8+rdx*1+0x530]
    mov    rdx,r12
    subss  xmm3,xmm6
    mov    r8,rbp
    call vnorm_2500
    lea    rcx,[rsp+0x170]
    pxor   xmm3,xmm3
    movss  xmm14,DWORD PTR [rsp+0x150]
    movss  xmm13,DWORD PTR [rsp+0x158]
    movss  xmm15,DWORD PTR [rsp+0x160]
    movups xmm2,xmm14
    xorps  xmm2,XMMWORD PTR [rip+0xcc5f9]  # loadConfig
    movups xmm1,xmm13
    call vnorm_2500
    movss  xmm0,DWORD PTR [rbx+0x698]
    movss  xmm3,DWORD PTR [rip+0xcc638]  # loadConfig
    mov    rcx,r13
    mulss  xmm3,DWORD PTR [rbx+0x694]
    movss  xmm1,DWORD PTR [rsp+0x180]
    mov    DWORD PTR [rsp+0x194],0x0
    movss  xmm2,DWORD PTR [rsp+0x178]
    movups xmm4,xmm0
    mov    DWORD PTR [rsp+0x19c],0x0
    mov    DWORD PTR [rsp+0x1a4],0x0
    mulss  xmm4,xmm14
    mulss  xmm1,xmm3
    mulss  xmm2,xmm3
    mulss  xmm3,DWORD PTR [rsp+0x170]
    addss  xmm4,xmm8
    movss  DWORD PTR [rsp+0xc0],xmm1
    movss  DWORD PTR [rsp+0xc8],xmm2
    movss  DWORD PTR [rsp+0xd0],xmm3
    subss  xmm4,xmm3
    movss  DWORD PTR [rsp+0x190],xmm4
    movups xmm4,xmm0
    mulss  xmm4,xmm13
    mulss  xmm0,xmm15
    addss  xmm4,xmm7
    addss  xmm0,xmm6
    subss  xmm4,xmm2
    subss  xmm0,xmm1
    movss  DWORD PTR [rsp+0x198],xmm4
    movss  DWORD PTR [rsp+0x1a0],xmm0
    call drawBeam_78d0
    mov    r8,rbp
    mov    rdx,r12
    mov    rcx,r13
    movss  xmm0,DWORD PTR [rbx+0x698]
    mov    r9d,0xff
    movss  xmm3,DWORD PTR [rsp+0xd0]
    mov    DWORD PTR [rsp+0x194],0x0
    movss  xmm2,DWORD PTR [rsp+0xc8]
    movss  xmm1,DWORD PTR [rsp+0xc0]
    mov    DWORD PTR [rsp+0x19c],0x0
    mov    DWORD PTR [rsp+0x1a4],0x0
    mulss  xmm14,xmm0
    mulss  xmm13,xmm0
    mulss  xmm0,xmm15
    addss  xmm14,xmm8
    addss  xmm13,xmm7
    addss  xmm0,xmm6
    addss  xmm14,xmm3
    addss  xmm13,xmm2
    addss  xmm0,xmm1
    movss  DWORD PTR [rsp+0x190],xmm14
    movss  DWORD PTR [rsp+0x198],xmm13
    movss  DWORD PTR [rsp+0x1a0],xmm0
    call drawBeam_78d0
    mov    edx,DWORD PTR [rbx+0x554]
    mov    r9d,DWORD PTR [rbx+0x55c]
    mov    rcx,r12
    mov    r8d,DWORD PTR [rbx+0x558]
    call popBullet_40a0
    movss  xmm1,DWORD PTR [rip+0xcc4d4]  # loadConfig
    lea    rcx,[rip+0xcbe26]  # __data_end__+0x9a89
    call sfx_1b0b0
    lea    r9,[rip+0xff711]  # g_bullets
    add    rdi,QWORD PTR [rip+0xff70a]  # g_bullets
    mov    rdx,rdi
    mov    rcx,r9
    call start_of_game+821616  # std::vector<VBullet, std::allocator<VBullet> >::_M_erase
    jmp L24b3e
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L25c90:
    mov    rax,QWORD PTR [rip+0xff6e9]  # g_bullets
    cmp    rax,QWORD PTR [rip+0xff6ea]  # g_bullets+0x8
    je L25067
    mov    QWORD PTR [rip+0xff6dd],rax  # g_bullets+0x8
    jmp L25067
L25cb0:
    xor    edi,edi
    cmp    rbp,rbx
    je L25067
L25cbb:
    movss  xmm13,DWORD PTR [rip+0xcc4bc]  # loadConfig
    lea    r14,[rip+0xfff15]  # C+0x240
    lea    r13,[r14-0x20]
    jmp L25ce1
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L25cd8:
    add    rbx,0x40
    cmp    rbx,rbp
    je L25d30
L25ce1:
    cmp    BYTE PTR [rbx+0x3c],0x0
    jne L25cd8
    mov    BYTE PTR [rbx+0x3c],0x1
    mov    r8,rbx
    movups xmm3,xmm13
    mov    rdx,r14
    movss  xmm0,DWORD PTR [rip+0xfff0b]  # C+0x268
    mov    rcx,r13
    add    rbx,0x40
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  xmm0,DWORD PTR [rip+0xffef2]  # C+0x264
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rip+0xffee0]  # C+0x260
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    cmp    rbx,rbp
    jne L25ce1
L25d30:
    mov    rbp,QWORD PTR [rip+0xff651]  # g_bullets+0x8
    mov    rbx,QWORD PTR [rip+0xff642]  # g_bullets
    test   r12b,r12b
    je L25d60
    cmp    rbp,rbx
    jne L257ce
    test   dil,dil
    jne L25940
    jmp L25067
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L25d60:
    test   dil,dil
    jne L25940
    jmp L24b4c
L25d6e:
    cmp    rbp,rbx
    jne L25cbb
    test   r12b,r12b
    jne L25940
    jmp L25d8e
L25d82:
    mov    edi,r12d
    cmp    rbp,rbx
    jne L257ce
L25d8e:
    mov    ecx,DWORD PTR [rip+0x100008]  # C+0x3fc
    mov    eax,0x1
    test   ecx,ecx
    cmovle ecx,eax
    mov    eax,0x3e8
    xor    edx,edx
    idiv   ecx
    mov    edx,DWORD PTR [rsp+0xd8]
    sub    edx,DWORD PTR [rip+0xff538]  # g_lastSnipe
    cmp    eax,edx
    jb L24b4c
    jmp L25067
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L25dc8:
    movss  xmm0,DWORD PTR [rsp+0xf0]
    movss  xmm2,DWORD PTR [rsp+0xf8]
    movss  xmm1,DWORD PTR [rsp+0x100]
    movss  xmm10,DWORD PTR [rip+0xcc530]  # loadConfig
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm10,xmm0
    ja L25720
    lea    rcx,[rsp+0x130]
    mov    edx,esi
    call muzzleOf_5430
    movss  xmm14,DWORD PTR [rsp+0x130]
    movss  xmm13,DWORD PTR [rsp+0x138]
    lea    rcx,[rsp+0x170]
    movss  xmm12,DWORD PTR [rsp+0xf8]
    movss  xmm5,DWORD PTR [rsp+0xf0]
    movss  xmm11,DWORD PTR [rsp+0x140]
    movss  xmm3,DWORD PTR [rsp+0x100]
    subss  xmm12,xmm13
    subss  xmm5,xmm14
    subss  xmm3,xmm11
    movups xmm2,xmm12
    movups xmm1,xmm5
    call vnorm_2500
    movss  xmm4,DWORD PTR [rsp+0x170]
    movss  xmm2,DWORD PTR [rsp+0x178]
    movss  xmm1,DWORD PTR [rsp+0x180]
    movups xmm0,xmm4
    movups xmm15,xmm2
    mulss  xmm15,xmm2
    mulss  xmm0,xmm4
    addss  xmm0,xmm15
    movups xmm15,xmm1
    mulss  xmm15,xmm1
    addss  xmm0,xmm15
    sqrtss xmm0,xmm0
    comiss xmm10,xmm0
    ja L25720
    movss  xmm0,DWORD PTR [rip+0xcc28e]  # loadConfig
    mov    rax,QWORD PTR [rsp+0x180]
    mov    BYTE PTR [rsp+0x1cc],0x0
    mov    DWORD PTR [rsp+0x194],0x0
    mulss  xmm4,xmm0
    mov    DWORD PTR [rsp+0x19c],0x0
    mulss  xmm2,xmm0
    mov    QWORD PTR [rsp+0x1b8],rax
    mov    DWORD PTR [rsp+0x1a4],0x0
    mulss  xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0xffe51]  # C+0x3cc
    mov    DWORD PTR [rsp+0x1c4],0x0
    movss  DWORD PTR [rsp+0x1c0],xmm0
    movss  xmm0,DWORD PTR [rip+0xcc201]  # loadConfig
    addss  xmm4,xmm14
    addss  xmm2,xmm13
    addss  xmm1,xmm11
    movss  DWORD PTR [rsp+0x190],xmm4
    movdqu xmm4,XMMWORD PTR [rsp+0x170]
    movss  DWORD PTR [rsp+0x198],xmm2
    movups xmm2,xmm3
    movups XMMWORD PTR [rsp+0x1a8],xmm4
    movss  xmm4,DWORD PTR [rip+0xffdfc]  # C+0x3d0
    movss  DWORD PTR [rsp+0x1a0],xmm1
    movups xmm1,xmm12
    mulss  xmm4,xmm0
    movups xmm0,xmm5
    call vlen_1bb0
    movss  xmm1,DWORD PTR [rip+0xcc1cf]  # loadConfig
    addss  xmm1,xmm0
    movups xmm0,xmm4
    call start_of_game+209776  # fminf
    jmp L256a8
L25fa6:
    mov    r8,QWORD PTR [rip+0xff35b]  # g_lastImpact+0x8
    movsxd rax,esi
    xor    edx,edx
    div    r8
    mov    rax,QWORD PTR [rip+0xff344]  # g_lastImpact
    mov    r11,QWORD PTR [rax+rdx*8]
    mov    r10,rdx
    test   r11,r11
    je L26001
    mov    rax,QWORD PTR [r11]
    mov    ecx,DWORD PTR [rax+0x8]
    cmp    esi,ecx
    je L25ff5
L25fd2:
    mov    r9,QWORD PTR [rax]
    test   r9,r9
    je L26001
    mov    ecx,DWORD PTR [r9+0x8]
    mov    r11,rax
    xor    edx,edx
    movsxd rax,ecx
    div    r8
    cmp    r10,rdx
    jne L26001
    mov    rax,r9
    cmp    esi,ecx
    jne L25fd2
L25ff5:
    mov    rax,QWORD PTR [r11]
    test   rax,rax
    jne L25471
L26001:
    mov    BYTE PTR [rsp+0xd0],r12b
    jmp L254c2
L2600e:
    lea    r8,[rsp+0x190]
    mov    rcx,r9
    call start_of_game+821136  # void std::vector<VBullet, std::allocator<VBullet> >::_M_realloc_
    jmp L25720
L26023:
    mov    rbx,QWORD PTR [rip+0xff356]  # g_bullets
    mov    rbp,QWORD PTR [rip+0xff357]  # g_bullets+0x8
    test   al,al
    je L24b4c
    xor    edi,edi
    cmp    rbx,rbp
    jne L25cbb
    jmp L25067
    mov    rcx,QWORD PTR [rsp+0xc8]
    mov    rbx,rax
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]
