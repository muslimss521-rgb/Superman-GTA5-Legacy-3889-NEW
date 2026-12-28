
# RVA 0078d0  drawBeam(Vector3 const&, Vector3 const&, Cfg::Laser const&, int)
drawBeam_78d0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x1b8
    movups XMMWORD PTR [rsp+0x110],xmm6
    movups XMMWORD PTR [rsp+0x120],xmm7
    movups XMMWORD PTR [rsp+0x130],xmm8
    movups XMMWORD PTR [rsp+0x140],xmm9
    movups XMMWORD PTR [rsp+0x150],xmm10
    movups XMMWORD PTR [rsp+0x160],xmm11
    movups XMMWORD PTR [rsp+0x170],xmm12
    movups XMMWORD PTR [rsp+0x180],xmm13
    movups XMMWORD PTR [rsp+0x190],xmm14
    movups XMMWORD PTR [rsp+0x1a0],xmm15
    movss  xmm1,DWORD PTR [rdx+0x8]
    subss  xmm1,DWORD PTR [rcx+0x8]
    movss  xmm0,DWORD PTR [rdx+0x10]
    subss  xmm0,DWORD PTR [rcx+0x10]
    movups xmm15,xmm1
    movss  xmm1,DWORD PTR [rdx]
    subss  xmm1,DWORD PTR [rcx]
    movups xmm2,xmm15
    mov    r12,rcx
    mov    r14,rdx
    mov    r13d,r9d
    mulss  xmm2,xmm15
    movups xmm14,xmm0
    movss  DWORD PTR [rsp+0x104],xmm1
    movups xmm4,xmm1
    mulss  xmm1,xmm1
    addss  xmm1,xmm2
    movups xmm2,xmm0
    mulss  xmm2,xmm0
    addss  xmm1,xmm2
    movups xmm6,xmm1
    movss  xmm1,DWORD PTR [rip+0xea745]  # loadConfig
    sqrtss xmm6,xmm6
    comiss xmm1,xmm6
    ja L8400
    movss  xmm8,DWORD PTR [rip+0xea6fb]  # loadConfig
    pxor   xmm1,xmm1
    divss  xmm8,xmm6
    movups xmm10,xmm8
    movups xmm2,xmm8
    mulss  xmm10,xmm0
    mulss  xmm8,xmm4
    mulss  xmm2,xmm15
    movups xmm5,xmm10
    andps  xmm5,XMMWORD PTR [rip+0xea714]  # loadConfig
    movups xmm3,xmm10
    mulss  xmm3,xmm1
    comiss xmm5,DWORD PTR [rip+0xea7b1]  # loadConfig
    movups xmm4,xmm8
    mulss  xmm4,xmm1
    mulss  xmm1,xmm2
    ja L846c
    movups xmm9,xmm2
    movups xmm5,xmm8
    movups xmm11,xmm3
L7a09:
    subss  xmm11,xmm5
    subss  xmm9,xmm3
    movups xmm12,xmm4
    subss  xmm12,xmm1
    movups xmm5,xmm11
    movups xmm1,xmm9
    mulss  xmm5,xmm11
    mulss  xmm1,xmm9
    addss  xmm1,xmm5
    movups xmm5,xmm12
    mulss  xmm5,xmm12
    addss  xmm1,xmm5
    sqrtss xmm1,xmm1
    comiss xmm1,DWORD PTR [rip+0xea65e]  # loadConfig
    jbe L847f
    movss  xmm3,DWORD PTR [rip+0xea654]  # loadConfig
    movups xmm7,xmm9
    movups xmm4,xmm8
    divss  xmm3,xmm1
    mulss  xmm7,xmm3
    mulss  xmm11,xmm3
    mulss  xmm12,xmm3
    movss  DWORD PTR [rsp+0xe4],xmm7
    mulss  xmm7,xmm10
    mulss  xmm4,xmm11
    mulss  xmm8,xmm12
    mulss  xmm10,xmm11
    movups xmm3,xmm7
L7a92:
    movss  xmm13,DWORD PTR [rsp+0xe4]
    subss  xmm8,xmm3
    mov    ecx,DWORD PTR [r8+0x30]
    mulss  xmm13,xmm2
    movss  DWORD PTR [rsp+0xe8],xmm8
    mulss  xmm2,xmm12
    subss  xmm13,xmm4
    subss  xmm10,xmm2
    movss  DWORD PTR [rsp+0xec],xmm10
    test   ecx,ecx
    jle L7ddf
    pxor   xmm8,xmm8
    mov    r9d,0x1
    mov    DWORD PTR [rsp+0x218],r13d
    movss  DWORD PTR [rsp+0xf8],xmm14
    cvtsi2ss xmm8,r13d
    movss  DWORD PTR [rsp+0xfc],xmm15
    movss  DWORD PTR [rsp+0x100],xmm6
    movss  DWORD PTR [rsp+0xf4],xmm8
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L7b18:
    pxor   xmm7,xmm7
    pxor   xmm0,xmm0
    movss  xmm1,DWORD PTR [rip+0xea678]  # loadConfig
    movss  xmm6,DWORD PTR [r8+0x34]
    cvtsi2ss xmm0,ecx
    mov    eax,DWORD PTR [r8+0x148]
    cvtsi2ss xmm7,r9d
    divss  xmm7,xmm0
    movss  xmm0,DWORD PTR [rip+0xea562]  # loadConfig
    mulss  xmm1,xmm7
    mulss  xmm6,xmm7
    subss  xmm0,xmm1
    mulss  xmm0,DWORD PTR [rsp+0xf4]
    cvttss2si ebx,xmm0
    cmp    r9d,0x1
    jne L7b78
    mov    edx,eax
    sar    edx,1
    cmp    eax,0x7
    mov    eax,0x3
    cmovg  eax,edx
L7b78:
    pxor   xmm0,xmm0
    movss  xmm1,DWORD PTR [rip+0xea528]  # loadConfig
    cvtsi2ss xmm0,DWORD PTR [r8+0x24]
    subss  xmm1,xmm7
    mulss  xmm1,DWORD PTR [rip+0xea60e]  # loadConfig
    mulss  xmm0,xmm7
    addss  xmm0,xmm1
    cvttss2si ebp,xmm0
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,DWORD PTR [r8+0x28]
    mulss  xmm0,xmm7
    addss  xmm0,xmm1
    cvttss2si edi,xmm0
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,DWORD PTR [r8+0x2c]
    mulss  xmm0,xmm7
    addss  xmm0,xmm1
    cvttss2si esi,xmm0
    test   eax,eax
    jle L7dad
    mulss  xmm7,DWORD PTR [rip+0xea5ca]  # loadConfig
    pxor   xmm5,xmm5
    mov    esi,esi
    mov    ebx,ebx
    cvtsi2ss xmm5,eax
    lea    rdx,[rsp+0x108]
    mov    ebp,ebp
    mov    edi,edi
    mov    QWORD PTR [rsp+0xd0],rdx
    xor    r13d,r13d
    lea    r15,[rsp+0x10c]
    mov    DWORD PTR [rsp+0xf0],r9d
    mov    QWORD PTR [rsp+0x210],r8
    mov    QWORD PTR [rsp+0xd8],rsi
    mov    esi,r13d
    mov    r13,rbx
    mov    ebx,eax
    movss  DWORD PTR [rsp+0xcc],xmm7
    movss  DWORD PTR [rsp+0xe0],xmm5
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L7c40:
    pxor   xmm0,xmm0
    mov    r8,QWORD PTR [rsp+0xd0]
    mov    rdx,r15
    cvtsi2ss xmm0,esi
    add    esi,0x1
    divss  xmm0,DWORD PTR [rsp+0xe0]
    mulss  xmm0,DWORD PTR [rip+0xea545]  # loadConfig
    addss  xmm0,DWORD PTR [rsp+0xcc]
    call start_of_game+210928  # sincosf
    movups xmm2,xmm13
    movss  xmm9,DWORD PTR [r14+0x10]
    movss  xmm0,DWORD PTR [rsp+0x108]
    movss  xmm3,DWORD PTR [rsp+0x10c]
    movss  xmm7,DWORD PTR [r14+0x8]
    movabs rcx,0x6b7256074ae34680
    mulss  xmm0,xmm6
    movss  xmm8,DWORD PTR [r14]
    movss  xmm4,DWORD PTR [rsp+0xe8]
    mulss  xmm3,xmm6
    movups xmm1,xmm0
    mulss  xmm2,xmm3
    mulss  xmm1,xmm12
    mulss  xmm4,xmm3
    mulss  xmm3,DWORD PTR [rsp+0xec]
    addss  xmm1,xmm2
    movups xmm2,xmm0
    mulss  xmm2,xmm11
    mulss  xmm0,DWORD PTR [rsp+0xe4]
    addss  xmm9,xmm1
    addss  xmm1,DWORD PTR [r12+0x10]
    addss  xmm2,xmm4
    movups xmm14,xmm1
    addss  xmm0,xmm3
    addss  xmm7,xmm2
    addss  xmm2,DWORD PTR [r12+0x8]
    addss  xmm8,xmm0
    addss  xmm0,DWORD PTR [r12]
    movups xmm10,xmm2
    movups xmm15,xmm0
    call   QWORD PTR [rip+0x11eedf]  # nativeInit
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x11eecc]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x11eec1]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x11eeb6]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x11eeab]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x11eea1]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x11ee96]  # nativePush64
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11ee8d]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x11ee84]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd8]
    call   QWORD PTR [rip+0x11ee76]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x11ee6d]  # nativePush64
    call   QWORD PTR [rip+0x11ee5f]  # nativeCall
    cmp    ebx,esi
    jne L7c40
    mov    r8,QWORD PTR [rsp+0x210]
    mov    r9d,DWORD PTR [rsp+0xf0]
    mov    ecx,DWORD PTR [r8+0x30]
L7dad:
    add    r9d,0x1
    cmp    ecx,r9d
    jge L7b18
    movss  xmm14,DWORD PTR [rsp+0xf8]
    mov    r13d,DWORD PTR [rsp+0x218]
    movss  xmm15,DWORD PTR [rsp+0xfc]
    movss  xmm6,DWORD PTR [rsp+0x100]
L7ddf:
    movss  xmm3,DWORD PTR [r8+0x160]
    pxor   xmm1,xmm1
    comiss xmm3,xmm1
    jbe L8035
    movss  xmm1,DWORD PTR [rip+0xea2af]  # loadConfig
    mov    edi,r13d
    xor    ebx,ebx
    mov    rbp,r8
    movss  xmm9,DWORD PTR [rip+0xea3a2]  # loadConfig
    pxor   xmm2,xmm2
    movss  xmm8,DWORD PTR [rip+0xea391]  # loadConfig
    movabs rsi,0x6b7256074ae34680
    movss  DWORD PTR [rsp+0xcc],xmm11
    movups xmm0,xmm1
    movups xmm1,xmm3
    movss  DWORD PTR [rsp+0xe0],xmm14
    movss  DWORD PTR [rsp+0xd0],xmm15
    movss  DWORD PTR [rsp+0xd8],xmm6
    jmp L7e99
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L7e58:
    pxor   xmm0,xmm0
    lea    rdx,[rsp+0x10c]
    lea    r8,[rsp+0x108]
    cvtsi2ss xmm0,ebx
    mulss  xmm0,xmm9
    mulss  xmm0,xmm8
    call start_of_game+210928  # sincosf
    movss  xmm1,DWORD PTR [rbp+0x160]
    movss  xmm2,DWORD PTR [rsp+0x10c]
    movss  xmm0,DWORD PTR [rsp+0x108]
L7e99:
    mulss  xmm2,xmm1
    movss  xmm6,DWORD PTR [r14+0x10]
    add    ebx,0x1
    mov    rcx,rsi
    mulss  xmm1,xmm0
    movups xmm0,xmm13
    movss  xmm15,DWORD PTR [r14+0x8]
    movss  xmm3,DWORD PTR [rsp+0xe8]
    movss  xmm7,DWORD PTR [r14]
    mulss  xmm0,xmm2
    mulss  xmm3,xmm2
    movups xmm5,xmm1
    mulss  xmm5,xmm12
    mulss  xmm2,DWORD PTR [rsp+0xec]
    addss  xmm5,xmm0
    movss  xmm0,DWORD PTR [rsp+0xcc]
    mulss  xmm0,xmm1
    mulss  xmm1,DWORD PTR [rsp+0xe4]
    addss  xmm6,xmm5
    addss  xmm5,DWORD PTR [r12+0x10]
    movups xmm10,xmm5
    addss  xmm0,xmm3
    addss  xmm1,xmm2
    addss  xmm15,xmm0
    addss  xmm0,DWORD PTR [r12+0x8]
    addss  xmm7,xmm1
    addss  xmm1,DWORD PTR [r12]
    movups xmm14,xmm0
    movups xmm11,xmm1
    call   QWORD PTR [rip+0x11eccd]  # nativeInit
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x11ecba]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x11ecaf]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x11eca4]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x11ec9a]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x11ec8f]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x11ec85]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11ec7a]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11ec6f]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11ec64]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x11ec5b]  # nativePush64
    call   QWORD PTR [rip+0x11ec4d]  # nativeCall
    cmp    ebx,0x8
    jne L7e58
    mov    DWORD PTR [rsp+0x50],r13d
    mov    rcx,rsi
    movss  xmm14,DWORD PTR [rsp+0xe0]
    mov    DWORD PTR [rsp+0x48],0xff
    movss  xmm15,DWORD PTR [rsp+0xd0]
    mov    DWORD PTR [rsp+0x40],0xff
    movss  xmm6,DWORD PTR [rsp+0xd8]
    mov    DWORD PTR [rsp+0x38],0xff
    movss  xmm1,DWORD PTR [r14+0x10]
    mov    QWORD PTR [rsp+0x210],rbp
    movss  DWORD PTR [rsp+0x30],xmm1
    movss  xmm1,DWORD PTR [r14+0x8]
    movss  DWORD PTR [rsp+0x28],xmm1
    movss  xmm1,DWORD PTR [r14]
    movss  DWORD PTR [rsp+0x20],xmm1
    movss  xmm3,DWORD PTR [r12+0x10]
    movss  xmm2,DWORD PTR [r12+0x8]
    movss  xmm1,DWORD PTR [r12]
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    mov    r8,QWORD PTR [rsp+0x210]
L8035:
    cmp    BYTE PTR [r8+0x14c],0x0
    je L8400
    mov    ebp,DWORD PTR [r8+0x158]
    test   ebp,ebp
    jle L8400
    divss  xmm6,DWORD PTR [r8+0x150]
    cvttss2si edx,xmm6
    mov    edi,0x78
    cmp    edx,edi
    cmovle edi,edx
    test   edx,edx
    js L81f4
    test   edi,edi
    mov    edx,0x1
    mov    r15,r8
    movss  xmm10,DWORD PTR [rip+0xea130]  # loadConfig
    cmovg  edx,edi
    pxor   xmm11,xmm11
    xor    esi,esi
    movss  xmm9,DWORD PTR [rip+0xea0e9]  # loadConfig
    movss  xmm8,DWORD PTR [rip+0xea118]  # loadConfig
    movss  xmm7,DWORD PTR [rsp+0x104]
    movabs rbx,0x28477ec23d892089
    cvtsi2ss xmm11,edx
    jmp L80c7
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L80c0:
    mov    ebp,DWORD PTR [r15+0x158]
L80c7:
    pxor   xmm6,xmm6
    imul   ebp,r13d
    cvtsi2ss xmm6,esi
    add    esi,0x1
    divss  xmm6,xmm11
    movups xmm0,xmm6
    mulss  xmm0,xmm10
    call start_of_game+212608  # sinf
    movsxd rax,ebp
    movups xmm3,xmm6
    movups xmm2,xmm6
    imul   rax,rax,0xffffffff80808081
    mulss  xmm0,xmm9
    mov    edx,0x1c
    mov    rcx,rbx
    mulss  xmm6,xmm14
    mulss  xmm3,xmm15
    mulss  xmm2,xmm7
    shr    rax,0x20
    add    eax,ebp
    sar    ebp,0x1f
    sar    eax,0x7
    addss  xmm0,xmm8
    mulss  xmm0,DWORD PTR [r15+0x154]
    sub    eax,ebp
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    DWORD PTR [rsp+0x88],eax
    mov    eax,DWORD PTR [r15+0x2c]
    mov    DWORD PTR [rsp+0x80],eax
    mov    eax,DWORD PTR [r15+0x28]
    mov    DWORD PTR [rsp+0x78],eax
    mov    eax,DWORD PTR [r15+0x24]
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x70],eax
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    addss  xmm6,DWORD PTR [r12+0x10]
    movss  DWORD PTR [rsp+0x20],xmm6
    addss  xmm3,DWORD PTR [r12+0x8]
    addss  xmm2,DWORD PTR [r12]
    call L17c0
    cmp    esi,edi
    jle L80c0
    mov    r8,r15
L81f4:
    movss  xmm0,DWORD PTR [r8+0x178]
    pxor   xmm1,xmm1
    comiss xmm0,xmm1
    jbe L82fc
    mov    DWORD PTR [rsp+0xb0],0x0
    pxor   xmm1,xmm1
    movabs rcx,0x28477ec23d892089
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    QWORD PTR [rsp+0x210],r8
    cvtsi2ss xmm1,DWORD PTR [r8+0x158]
    mulss  xmm1,DWORD PTR [rip+0xe9f54]  # loadConfig
    cvttss2si edx,xmm1
    mov    DWORD PTR [rsp+0x88],edx
    mov    edx,DWORD PTR [r8+0x2c]
    mov    DWORD PTR [rsp+0x80],edx
    mov    edx,DWORD PTR [r8+0x28]
    mov    DWORD PTR [rsp+0x78],edx
    mov    edx,DWORD PTR [r8+0x24]
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x70],edx
    mov    edx,0x1c
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    movss  xmm0,DWORD PTR [r12+0x10]
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  xmm3,DWORD PTR [r12+0x8]
    movss  xmm2,DWORD PTR [r12]
    call L1580
    mov    r8,QWORD PTR [rsp+0x210]
L82fc:
    movss  xmm0,DWORD PTR [r8+0x174]
    pxor   xmm1,xmm1
    comiss xmm0,xmm1
    jbe L8400
    pxor   xmm1,xmm1
    mov    eax,0xaa
    cvtsi2ss xmm1,DWORD PTR [r8+0x158]
    mulss  xmm1,DWORD PTR [rip+0xe9e00]  # loadConfig
    comiss xmm1,DWORD PTR [rip+0xe9e8d]  # loadConfig
    ja L8339
    cvttss2si eax,xmm1
L8339:
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    edx,0x1c
    movabs rcx,0x28477ec23d892089
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    DWORD PTR [rsp+0x88],eax
    mov    eax,DWORD PTR [r8+0x2c]
    mov    DWORD PTR [rsp+0x80],eax
    mov    eax,DWORD PTR [r8+0x28]
    mov    DWORD PTR [rsp+0x78],eax
    mov    eax,DWORD PTR [r8+0x24]
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x70],eax
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    movss  xmm0,DWORD PTR [r14+0x10]
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  xmm3,DWORD PTR [r14+0x8]
    movss  xmm2,DWORD PTR [r14]
    call L1580
    nop
L8400:
    movups xmm6,XMMWORD PTR [rsp+0x110]
    movups xmm7,XMMWORD PTR [rsp+0x120]
    movups xmm8,XMMWORD PTR [rsp+0x130]
    movups xmm9,XMMWORD PTR [rsp+0x140]
    movups xmm10,XMMWORD PTR [rsp+0x150]
    movups xmm11,XMMWORD PTR [rsp+0x160]
    movups xmm12,XMMWORD PTR [rsp+0x170]
    movups xmm13,XMMWORD PTR [rsp+0x180]
    movups xmm14,XMMWORD PTR [rsp+0x190]
    movups xmm15,XMMWORD PTR [rsp+0x1a0]
    add    rsp,0x1b8
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
L846c:
    movups xmm9,xmm1
    movups xmm5,xmm4
    movups xmm11,xmm10
    movups xmm1,xmm2
    jmp L7a09
L847f:
    pxor   xmm12,xmm12
    movups xmm10,xmm3
    movups xmm8,xmm4
    movss  DWORD PTR [rsp+0xe4],xmm12
    movups xmm11,xmm12
    jmp L7a92
    nop

# RVA 0084a0  drawReticle(bool, bool, float, float) [clone .part.0]
drawReticle_84a0:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x108
    movups XMMWORD PTR [rsp+0x60],xmm6
    movups XMMWORD PTR [rsp+0x70],xmm7
    movups XMMWORD PTR [rsp+0x80],xmm8
    movups XMMWORD PTR [rsp+0x90],xmm9
    movups XMMWORD PTR [rsp+0xa0],xmm10
    movups XMMWORD PTR [rsp+0xb0],xmm11
    movups XMMWORD PTR [rsp+0xc0],xmm12
    movups XMMWORD PTR [rsp+0xd0],xmm13
    movups XMMWORD PTR [rsp+0xe0],xmm14
    movups XMMWORD PTR [rsp+0xf0],xmm15
    movss  xmm6,DWORD PTR [rip+0x11d99f]  # C+0x508
    mov    ebp,DWORD PTR [rip+0x11d9a1]  # C+0x510
    mov    r12d,DWORD PTR [rip+0x11d99e]  # C+0x514
    mov    r13d,DWORD PTR [rip+0x11d99b]  # C+0x518
    mov    esi,ecx
    movups xmm8,xmm2
    movups xmm9,xmm3
    mov    ebx,edx
    test   dl,dl
    je L8a70
    call   QWORD PTR [rip+0x122ed9]  # __imp_GetTickCount
    pxor   xmm0,xmm0
    movd   r12d,xmm8
    movd   ebp,xmm9
    mov    eax,eax
    mov    r13d,0x4
    movabs rdi,0x3a618a217e5154f0
    cvtsi2ss xmm0,rax
    mulss  xmm0,DWORD PTR [rip+0xe9bbc]  # loadConfig
    call start_of_game+212608  # sinf
    mulss  xmm0,DWORD PTR [rip+0xe9c53]  # loadConfig
    movss  xmm11,DWORD PTR [rip+0xe9c4e]  # loadConfig
    movss  xmm14,DWORD PTR [rip+0xe9c01]  # loadConfig
    movss  xmm10,DWORD PTR [rip+0xe9b44]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xe9c3b]  # loadConfig
    addss  xmm11,xmm0
L859a:
    pxor   xmm13,xmm13
    mov    rcx,rdi
    cvtsi2ss xmm13,r13d
    movups xmm7,xmm13
    mulss  xmm7,xmm14
    addss  xmm7,DWORD PTR [rip+0xe9c14]  # loadConfig
    call   QWORD PTR [rip+0x11e642]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x11e631]  # nativePush64
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11e628]  # nativePush64
    mulss  xmm7,xmm6
    mulss  xmm7,xmm11
    movups xmm15,xmm7
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x11e611]  # nativePush64
    mulss  xmm15,xmm10
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x11e601]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11e5f6]  # nativePush64
    mov    ecx,0x3c
    call   QWORD PTR [rip+0x11e5eb]  # nativePush64
    mov    ecx,0x2d
    call   QWORD PTR [rip+0x11e5e0]  # nativePush64
    movups xmm1,xmm12
    divss  xmm1,xmm13
    cvttss2si ecx,xmm1
    mov    ecx,ecx
    call   QWORD PTR [rip+0x11e5cb]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11e5c3]  # nativePush64
    call   QWORD PTR [rip+0x11e5b5]  # nativeCall
    sub    r13d,0x1
    jne L859a
    mov    edi,0xeb
    mov    r13d,0x23
    mov    r12d,0x2d
    mov    ebp,0xff
L865b:
    mov    eax,DWORD PTR [rip+0x11d85b]  # C+0x51c
    movups xmm7,xmm6
    test   eax,eax
    je L8b01
L866c:
    mulss  xmm6,DWORD PTR [rip+0xe9b74]  # loadConfig
    movups xmm12,xmm9
    movss  xmm14,DWORD PTR [rip+0xe9a97]  # loadConfig
    mulss  xmm7,DWORD PTR [rip+0xe9b5b]  # loadConfig
    mulss  xmm6,xmm10
    mulss  xmm14,xmm6
    subss  xmm12,xmm14
    addss  xmm14,xmm9
    test   bl,bl
    jne L8cd0
    cmp    sil,0x1
    mov    r12d,0x28
    sbb    ebp,ebp
    and    ebp,0xffffffc9
    add    ebp,0xff
    cmp    sil,0x1
    sbb    esi,esi
    and    sil,0x65
    add    esi,0xbe
L86ca:
    movups xmm13,xmm8
    movups xmm5,xmm8
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm12
    movss  xmm15,DWORD PTR [rip+0xe9a35]  # loadConfig
    mov    DWORD PTR [rsp+0x38],r12d
    movss  xmm10,DWORD PTR [rip+0xe9afb]  # loadConfig
    movss  xmm4,DWORD PTR [rip+0xe9af7]  # loadConfig
    mov    DWORD PTR [rsp+0x30],esi
    mulss  xmm15,xmm7
    mov    DWORD PTR [rsp+0x28],ebp
    movss  xmm11,DWORD PTR [rip+0xe9acd]  # loadConfig
    mulss  xmm4,xmm7
    mulss  xmm10,xmm6
    movss  DWORD PTR [rsp+0x20],xmm11
    subss  xmm13,xmm15
    addss  xmm15,xmm8
    subss  xmm5,xmm4
    movss  DWORD PTR [rsp+0x58],xmm4
    addss  xmm10,xmm12
    movups xmm0,xmm13
    movups xmm2,xmm5
    movss  DWORD PTR [rsp+0x5c],xmm5
    movups xmm1,xmm10
    call screenLine_26f0
    movss  xmm4,DWORD PTR [rsp+0x58]
    movss  xmm5,DWORD PTR [rsp+0x5c]
    mov    DWORD PTR [rsp+0x40],edi
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm3,xmm12
    movups xmm1,xmm12
    addss  xmm4,xmm8
    mov    DWORD PTR [rsp+0x30],esi
    movups xmm0,xmm5
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    movups xmm2,xmm4
    movss  DWORD PTR [rsp+0x58],xmm4
    call screenLine_26f0
    movss  xmm4,DWORD PTR [rsp+0x58]
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm10
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm2,xmm15
    movups xmm1,xmm12
    mov    DWORD PTR [rsp+0x30],esi
    movups xmm0,xmm4
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm14
    movups xmm2,xmm8
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm1,xmm10
    movups xmm0,xmm15
    mov    DWORD PTR [rsp+0x30],esi
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm14
    movups xmm2,xmm8
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm1,xmm10
    movups xmm0,xmm13
    mov    DWORD PTR [rsp+0x30],esi
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    call screenLine_26f0
    cmp    DWORD PTR [rip+0x11d699],0x2  # C+0x51c
    je L8d00
    cmp    bl,0x1
    movups xmm11,xmm8
    movups xmm1,xmm9
    mov    DWORD PTR [rsp+0x40],edi
    movss  xmm0,DWORD PTR [rip+0xe99b4]  # loadConfig
    sbb    esi,esi
    movups xmm13,xmm9
    movss  xmm10,DWORD PTR [rip+0xe9885]  # loadConfig
    and    esi,0xffffffb5
    mov    DWORD PTR [rsp+0x28],0xff
    movss  xmm12,DWORD PTR [rip+0xe9999]  # loadConfig
    mulss  xmm6,xmm0
    add    esi,0x78
    cmp    bl,0x1
    mulss  xmm7,xmm0
    sbb    ebx,ebx
    mov    DWORD PTR [rsp+0x38],esi
    mulss  xmm7,DWORD PTR [rip+0xe9899]  # loadConfig
    and    ebx,0xffffffdd
    movss  DWORD PTR [rsp+0x20],xmm12
    add    ebx,0xeb
    mov    DWORD PTR [rsp+0x30],ebx
    mulss  xmm10,xmm6
    mulss  xmm6,DWORD PTR [rip+0xe9958]  # loadConfig
    subss  xmm11,xmm7
    addss  xmm7,xmm8
    subss  xmm1,xmm10
    movups xmm2,xmm11
    movups xmm0,xmm7
    subss  xmm13,xmm6
    addss  xmm6,xmm9
    addss  xmm10,xmm9
    movups xmm3,xmm1
    movss  DWORD PTR [rsp+0x58],xmm1
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movss  xmm1,DWORD PTR [rsp+0x58]
    movups xmm3,xmm13
    mov    DWORD PTR [rsp+0x38],esi
    movups xmm2,xmm11
    movups xmm0,xmm11
    mov    DWORD PTR [rsp+0x30],ebx
    mov    DWORD PTR [rsp+0x28],0xff
    movss  DWORD PTR [rsp+0x20],xmm12
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm6
    movups xmm2,xmm7
    mov    DWORD PTR [rsp+0x38],esi
    movups xmm1,xmm13
    movups xmm0,xmm11
    mov    DWORD PTR [rsp+0x30],ebx
    mov    DWORD PTR [rsp+0x28],0xff
    movss  DWORD PTR [rsp+0x20],xmm12
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm10
    movups xmm2,xmm7
    mov    DWORD PTR [rsp+0x38],esi
    movups xmm1,xmm6
    movups xmm0,xmm7
    mov    DWORD PTR [rsp+0x30],ebx
    mov    DWORD PTR [rsp+0x28],0xff
    movss  DWORD PTR [rsp+0x20],xmm12
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm10
    movups xmm0,xmm7
    mov    DWORD PTR [rsp+0x38],esi
    movups xmm2,xmm11
    movups xmm1,xmm10
    mov    DWORD PTR [rsp+0x30],ebx
    mov    DWORD PTR [rsp+0x28],0xff
    movss  DWORD PTR [rsp+0x20],xmm12
    call screenLine_26f0
    movabs rcx,0x3a618a217e5154f0
    call   QWORD PTR [rip+0x11e261]  # nativeInit
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x11e24e]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x11e243]  # nativePush64
    mov    ecx,0x3ae6afcd
    call   QWORD PTR [rip+0x11e238]  # nativePush64
    mov    ecx,0x3b4cf714
    call   QWORD PTR [rip+0x11e22d]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11e222]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11e217]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11e20c]  # nativePush64
    movsxd rcx,edi
    call   QWORD PTR [rip+0x11e203]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11e1fb]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x60]
    movups xmm7,XMMWORD PTR [rsp+0x70]
    movups xmm8,XMMWORD PTR [rsp+0x80]
    movups xmm9,XMMWORD PTR [rsp+0x90]
    movups xmm10,XMMWORD PTR [rsp+0xa0]
    movups xmm11,XMMWORD PTR [rsp+0xb0]
    movups xmm12,XMMWORD PTR [rsp+0xc0]
    movups xmm13,XMMWORD PTR [rsp+0xd0]
    movups xmm14,XMMWORD PTR [rsp+0xe0]
    movups xmm15,XMMWORD PTR [rsp+0xf0]
    add    rsp,0x108
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    rex.W jmp QWORD PTR [rip+0x11e18a]  # nativeCall
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L8a70:
    test   cl,cl
    je L8ce8
    movss  xmm10,DWORD PTR [rip+0xe964f]  # loadConfig
    movss  xmm3,DWORD PTR [rip+0xe974b]  # loadConfig
    mov    DWORD PTR [rsp+0x48],0x0
    movups xmm2,xmm9
    mov    DWORD PTR [rsp+0x40],0x16
    movups xmm1,xmm8
    movabs rcx,0x3a618a217e5154f0
    mov    edi,0xe1
    mulss  xmm3,xmm6
    mov    DWORD PTR [rsp+0x38],0x32
    mov    r13d,0x2d
    mov    r12d,0xcd
    mov    DWORD PTR [rsp+0x30],0xc8
    mov    ebp,0xff
    movups xmm7,xmm6
    mov    DWORD PTR [rsp+0x28],0xff
    movups xmm0,xmm3
    mulss  xmm0,xmm10
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    mov    eax,DWORD PTR [rip+0x11d3c3]  # C+0x51c
    test   eax,eax
    jne L866c
L8b01:
    movups xmm1,xmm8
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm6
    movups xmm2,xmm9
    mulss  xmm7,DWORD PTR [rip+0xe95bc]  # loadConfig
    mov    DWORD PTR [rsp+0x48],0x0
    movabs rbx,0x3a618a217e5154f0
    movss  xmm11,DWORD PTR [rip+0xe95e5]  # loadConfig
    mov    DWORD PTR [rsp+0x38],r13d
    mov    rcx,rbx
    movss  xmm12,DWORD PTR [rip+0xe9694]  # loadConfig
    mov    DWORD PTR [rsp+0x30],r12d
    mulss  xmm11,xmm6
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm12
    subss  xmm1,xmm7
    subss  xmm1,xmm11
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    movups xmm1,xmm8
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm6
    addss  xmm1,xmm7
    mov    DWORD PTR [rsp+0x38],r13d
    movups xmm2,xmm9
    mov    rcx,rbx
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x30],r12d
    addss  xmm1,xmm11
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm12
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    movups xmm2,xmm9
    mov    DWORD PTR [rsp+0x40],edi
    mov    rcx,rbx
    addss  xmm7,xmm11
    mulss  xmm6,xmm10
    mov    DWORD PTR [rsp+0x38],r13d
    movss  xmm3,DWORD PTR [rip+0xe9616]  # loadConfig
    mov    DWORD PTR [rsp+0x48],0x0
    movups xmm1,xmm8
    mov    DWORD PTR [rsp+0x30],r12d
    mulss  xmm7,xmm10
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm6
    subss  xmm2,xmm7
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    movups xmm2,xmm7
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm1,xmm8
    addss  xmm2,xmm9
    mov    DWORD PTR [rsp+0x48],0x0
    mov    rcx,rbx
    movss  xmm3,DWORD PTR [rip+0xe95ca]  # loadConfig
    mov    DWORD PTR [rsp+0x38],r13d
    mov    DWORD PTR [rsp+0x30],r12d
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm6
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm2,xmm9
    mov    rcx,rbx
    mov    DWORD PTR [rsp+0x28],ebp
    movss  xmm3,DWORD PTR [rip+0xe959e]  # loadConfig
    movups xmm1,xmm8
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x38],r13d
    mov    DWORD PTR [rsp+0x30],r12d
    mov    DWORD PTR [rsp+0x20],0x3b5f992d
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    nop
L8c66:
    movups xmm6,XMMWORD PTR [rsp+0x60]
    movups xmm7,XMMWORD PTR [rsp+0x70]
    movups xmm8,XMMWORD PTR [rsp+0x80]
    movups xmm9,XMMWORD PTR [rsp+0x90]
    movups xmm10,XMMWORD PTR [rsp+0xa0]
    movups xmm11,XMMWORD PTR [rsp+0xb0]
    movups xmm12,XMMWORD PTR [rsp+0xc0]
    movups xmm13,XMMWORD PTR [rsp+0xd0]
    movups xmm14,XMMWORD PTR [rsp+0xe0]
    movups xmm15,XMMWORD PTR [rsp+0xf0]
    add    rsp,0x108
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    ret
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L8cd0:
    mov    ebp,0xff
    mov    esi,0x2d
    mov    r12d,0x23
    jmp L86ca
    nop    DWORD PTR [rax]
L8ce8:
    movss  xmm10,DWORD PTR [rip+0xe93df]  # loadConfig
    mov    edi,0xbe
    jmp L865b
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L8d00:
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm9
    movups xmm2,xmm15
    movups xmm1,xmm12
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm0,xmm8
    mov    DWORD PTR [rsp+0x30],esi
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm14
    movups xmm2,xmm8
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm1,xmm9
    movups xmm0,xmm15
    mov    DWORD PTR [rsp+0x30],esi
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm9
    movups xmm2,xmm13
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm1,xmm14
    movups xmm0,xmm8
    mov    DWORD PTR [rsp+0x30],esi
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    call screenLine_26f0
    mov    DWORD PTR [rsp+0x40],edi
    movups xmm3,xmm12
    movups xmm2,xmm8
    mov    DWORD PTR [rsp+0x38],r12d
    movups xmm1,xmm9
    movups xmm0,xmm13
    mov    DWORD PTR [rsp+0x30],esi
    mov    DWORD PTR [rsp+0x28],ebp
    movss  DWORD PTR [rsp+0x20],xmm11
    call screenLine_26f0
    jmp L8c66
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 008dc0  tickHearing(int)
tickHearing_8dc0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x198
    movups XMMWORD PTR [rsp+0x120],xmm6
    movups XMMWORD PTR [rsp+0x130],xmm7
    movups XMMWORD PTR [rsp+0x140],xmm8
    movups XMMWORD PTR [rsp+0x150],xmm9
    movups XMMWORD PTR [rsp+0x160],xmm10
    movups XMMWORD PTR [rsp+0x170],xmm11
    movups XMMWORD PTR [rsp+0x180],xmm12
    mov    edx,DWORD PTR [rip+0x11cc3e]  # C+0xb4
    mov    edi,ecx
    mov    ecx,DWORD PTR [rip+0x11cbe2]  # C+0x60
    call actJust_2f60
    test   al,al
    je L8ed9
    movzx  eax,BYTE PTR [rip+0x11c5d7]  # g_hearing
    mov    ebx,DWORD PTR [rip+0x11d940]  # C+0xdd8
    movabs rcx,0x96ef57a0c999bba
    mov    edx,eax
    xor    edx,0x1
    cmp    al,0x1
    mov    eax,0x44c
    cmove  rbx,rax
    mov    BYTE PTR [rip+0x11c5b1],dl  # g_hearing
    call   QWORD PTR [rip+0x11dda2]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11dd91]  # nativePush64
    call   QWORD PTR [rip+0x11dd83]  # nativeCall
    cmp    BYTE PTR [rip+0x11c595],0x0  # g_hearing
    lea    rcx,[rip+0xdf623]  # __data_end__+0x49e
    lea    rax,[rip+0xdf605]  # __data_end__+0x487
    cmovne rcx,rax
    cmp    BYTE PTR [rip+0x11cbe1],0x0  # C+0xce
    jne L8f38
L8e93:
    movabs rcx,0x67c540aa08e4a6f5
    call   QWORD PTR [rip+0x11dd5d]  # nativeInit
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x11dd4a]  # nativePush64
    lea    rcx,[rip+0xdf193]  # __data_end__+0x48
    call   QWORD PTR [rip+0x11dd3d]  # nativePush64
    lea    rcx,[rip+0xdf192]  # __data_end__+0x54
    call   QWORD PTR [rip+0x11dd30]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11dd25]  # nativePush64
    call   QWORD PTR [rip+0x11dd17]  # nativeCall
L8ed9:
    cmp    BYTE PTR [rip+0x11c529],0x0  # g_hearing
    jne L8f48
L8ee2:
    movups xmm6,XMMWORD PTR [rsp+0x120]
    movups xmm7,XMMWORD PTR [rsp+0x130]
    movups xmm8,XMMWORD PTR [rsp+0x140]
    movups xmm9,XMMWORD PTR [rsp+0x150]
    movups xmm10,XMMWORD PTR [rsp+0x160]
    movups xmm11,XMMWORD PTR [rsp+0x170]
    movups xmm12,XMMWORD PTR [rsp+0x180]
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
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L8f38:
    call notify_2670
    jmp L8e93
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L8f48:
    movabs rcx,0x96ef57a0c999bba
    mov    ebx,DWORD PTR [rip+0x11d820]  # C+0xdd8
    call   QWORD PTR [rip+0x11dca2]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x11dc92]  # nativePush64
    call   QWORD PTR [rip+0x11dc84]  # nativeCall
    cmp    BYTE PTR [rip+0x11d809],0x0  # C+0xddc
    je L8ee2
    movabs r15,0x3fef770d40960d5a
    movabs r13,0x7239b21a38f536ba
    mov    rcx,r15
    call   QWORD PTR [rip+0x11dc6a]  # nativeInit
    mov    ecx,edi
    call   QWORD PTR [rip+0x11dc5a]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11dc4f]  # nativePush64
    call   QWORD PTR [rip+0x11dc41]  # nativeCall
    movss  xmm8,DWORD PTR [rax]
    movss  xmm7,DWORD PTR [rax+0x8]
    movss  xmm9,DWORD PTR [rax+0x10]
    lea    rax,[rsp+0xe0]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xc8],rax
    call allPeds_6d40
    mov    r14,QWORD PTR [rsp+0xe0]
    mov    r12,QWORD PTR [rsp+0xe8]
    mov    rbx,r14
    cmp    r14,r12
    je L9345
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L8ff8:
    mov    esi,DWORD PTR [rbx]
    cmp    edi,esi
    je L9338
    mov    rcx,r13
    call   QWORD PTR [rip+0x11dbf5]  # nativeInit
    mov    ebp,esi
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11dbe2]  # nativePush64
    call   QWORD PTR [rip+0x11dbd4]  # nativeCall
    mov    r9d,DWORD PTR [rax]
    test   r9d,r9d
    je L9338
    mov    rcx,r15
    call   QWORD PTR [rip+0x11dbcf]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11dbbe]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11dbb3]  # nativePush64
    call   QWORD PTR [rip+0x11dba5]  # nativeCall
    movss  xmm12,DWORD PTR [rax]
    movss  xmm11,DWORD PTR [rax+0x8]
    movss  xmm10,DWORD PTR [rax+0x10]
    movups xmm2,xmm11
    movups xmm0,xmm12
    subss  xmm2,xmm7
    subss  xmm0,xmm8
    movups xmm1,xmm10
    subss  xmm1,xmm9
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    movups xmm6,xmm0
    sqrtss xmm6,xmm6
    comiss xmm6,DWORD PTR [rip+0x11d6dc]  # C+0xdd4
    ja L9338
    movabs rcx,0x3317dedb88c95038
    call   QWORD PTR [rip+0x11db52]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11db41]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11db36]  # nativePush64
    call   QWORD PTR [rip+0x11db28]  # nativeCall
    mov    r8d,DWORD PTR [rax]
    test   r8d,r8d
    jne L9338
    movabs rcx,0x4859f1fc66a6278e
    mov    r8d,edi
    mov    edx,esi
    call start_of_game+250304  # bool invoke<bool, int, int>
    mov    ebp,eax
    test   al,al
    je L9530
L90f2:
    call   QWORD PTR [rip+0x122318]  # __imp_GetTickCount
    mov    eax,eax
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,rax
    mulss  xmm0,DWORD PTR [rip+0xe9019]  # loadConfig
    addss  xmm0,xmm6
    call start_of_game+212608  # sinf
    cmp    bpl,0x1
    mov    DWORD PTR [rsp+0x50],0x0
    movups xmm3,xmm11
    mulss  xmm0,DWORD PTR [rip+0xe9054]  # loadConfig
    sbb    esi,esi
    mov    DWORD PTR [rsp+0x48],0x0
    movups xmm2,xmm12
    addss  xmm0,DWORD PTR [rip+0xe903a]  # loadConfig
    mulss  xmm0,DWORD PTR [rip+0xe8fe6]  # loadConfig
    and    esi,0xb9
    mov    DWORD PTR [rsp+0x40],0x0
    add    esi,0x46
    cmp    bpl,0x1
    mov    DWORD PTR [rsp+0x38],0x0
    mov    edx,0x1c
    movabs rcx,0x28477ec23d892089
    sbb    ebp,ebp
    mov    DWORD PTR [rsp+0x78],esi
    mov    DWORD PTR [rsp+0x30],0x0
    and    bpl,0x47
    mov    DWORD PTR [rsp+0x28],0x0
    add    ebp,0xff
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    movss  xmm0,DWORD PTR [rip+0xe9050]  # loadConfig
    mov    DWORD PTR [rsp+0xb0],0x0
    addss  xmm0,xmm10
    mov    DWORD PTR [rsp+0x70],ebp
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    movss  DWORD PTR [rsp+0x20],xmm0
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    DWORD PTR [rsp+0x88],0x96
    mov    DWORD PTR [rsp+0x80],0x46
    call L1580
    addss  xmm10,DWORD PTR [rip+0xe8fa2]  # loadConfig
    movabs rcx,0x34e82f05df2974f5
    call   QWORD PTR [rip+0x11d9d6]  # nativeInit
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x11d9c3]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x11d9b8]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x11d9ad]  # nativePush64
    lea    rcx,[rsp+0xd8]
    call   QWORD PTR [rip+0x11d99f]  # nativePush64
    lea    rcx,[rsp+0xdc]
    call   QWORD PTR [rip+0x11d991]  # nativePush64
    call   QWORD PTR [rip+0x11d983]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L9338
    mov    DWORD PTR [rsp+0x48],0x0
    movss  xmm3,DWORD PTR [rip+0xe8e9d]  # loadConfig
    movabs rcx,0x3a618a217e5154f0
    mov    DWORD PTR [rsp+0x40],0xb4
    movss  xmm2,DWORD PTR [rsp+0xdc]
    mov    DWORD PTR [rsp+0x38],0x46
    movss  xmm1,DWORD PTR [rsp+0xd8]
    mov    DWORD PTR [rsp+0x30],esi
    mov    DWORD PTR [rsp+0x28],ebp
    mov    DWORD PTR [rsp+0x20],0x3c1374bc
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    cvttss2si r9d,xmm6
    lea    rsi,[rsp+0x100]
    mov    edx,0x18
    lea    r8,[rip+0xdf1d5]  # __data_end__+0x4b6
    mov    rcx,rsi
    call snprintf_1390
    movss  xmm2,DWORD PTR [rip+0xe8f13]  # loadConfig
    mov    DWORD PTR [rsp+0x38],0x1
    mov    rcx,rsi
    mov    DWORD PTR [rsp+0x30],0xaa
    addss  xmm2,DWORD PTR [rsp+0xdc]
    mov    DWORD PTR [rsp+0x28],0xdc
    movss  xmm3,DWORD PTR [rip+0xe8e6f]  # loadConfig
    mov    DWORD PTR [rsp+0x20],0xdc
    movss  xmm1,DWORD PTR [rsp+0xd8]
    call drawText_2d50
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L9338:
    add    rbx,0x4
    cmp    r12,rbx
    jne L8ff8
L9345:
    test   r14,r14
    je L935d
    mov    rdx,QWORD PTR [rsp+0xf0]
    mov    rcx,r14
    sub    rdx,r14
    call start_of_game+927136  # operator delete
L935d:
    lea    rsi,[rsp+0x100]
    movabs rbp,0x7239b21a38f536ba
    movabs r13,0x3fef770d40960d5a
    movabs r14,0x34e82f05df2974f5
    mov    rcx,rsi
    call allVehicles_6e20
    mov    r12,QWORD PTR [rsp+0x100]
    mov    rdi,QWORD PTR [rsp+0x108]
    mov    rbx,r12
    cmp    rdi,r12
    je L94a5
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L93b0:
    mov    r15d,DWORD PTR [rbx]
    mov    rcx,rbp
    call   QWORD PTR [rip+0x11d844]  # nativeInit
    mov    rcx,r15
    call   QWORD PTR [rip+0x11d833]  # nativePush64
    call   QWORD PTR [rip+0x11d825]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L9498
    mov    rcx,r13
    call   QWORD PTR [rip+0x11d822]  # nativeInit
    mov    rcx,r15
    call   QWORD PTR [rip+0x11d811]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11d806]  # nativePush64
    call   QWORD PTR [rip+0x11d7f8]  # nativeCall
    movss  xmm10,DWORD PTR [rax]
    movss  xmm6,DWORD PTR [rax+0x8]
    movss  xmm11,DWORD PTR [rax+0x10]
    movups xmm2,xmm6
    movups xmm0,xmm10
    subss  xmm2,xmm7
    subss  xmm0,xmm8
    movups xmm1,xmm11
    subss  xmm1,xmm9
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0x11d334]  # C+0xdd4
    ja L9498
    mov    rcx,r14
    call   QWORD PTR [rip+0x11d7b5]  # nativeInit
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x11d7a2]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x11d798]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x11d78d]  # nativePush64
    lea    rcx,[rsp+0xd8]
    call   QWORD PTR [rip+0x11d77f]  # nativePush64
    lea    rcx,[rsp+0xdc]
    call   QWORD PTR [rip+0x11d771]  # nativePush64
    call   QWORD PTR [rip+0x11d763]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L94d0
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L9498:
    add    rbx,0x4
    cmp    rdi,rbx
    jne L93b0
L94a5:
    test   r12,r12
    je L8ee2
    mov    rdx,QWORD PTR [rsp+0x110]
    mov    rcx,r12
    sub    rdx,r12
    call start_of_game+927136  # operator delete
    jmp L8ee2
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L94d0:
    mov    DWORD PTR [rsp+0x48],0x0
    movss  xmm3,DWORD PTR [rip+0xe8c44]  # loadConfig
    movabs rcx,0x3a618a217e5154f0
    mov    DWORD PTR [rsp+0x40],0x8c
    movss  xmm2,DWORD PTR [rsp+0xdc]
    mov    DWORD PTR [rsp+0x38],0xff
    movss  xmm1,DWORD PTR [rsp+0xd8]
    mov    DWORD PTR [rsp+0x30],0xa0
    mov    DWORD PTR [rsp+0x28],0x3c
    mov    DWORD PTR [rsp+0x20],0x3c1374bc
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    jmp L9498
    xchg   ax,ax
L9530:
    movabs rcx,0x4e209b2c1ead5159
    mov    edx,esi
    call start_of_game+250112  # bool invoke<bool, int>
    mov    ebp,eax
    jmp L90f2
    mov    rcx,QWORD PTR [rsp+0xc8]
    mov    rbx,rax
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    mov    rcx,rsi
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop

# RVA 009580  tickXray(int)
tickXray_9580:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x148
    movups XMMWORD PTR [rsp+0xa0],xmm6
    movups XMMWORD PTR [rsp+0xb0],xmm7
    movups XMMWORD PTR [rsp+0xc0],xmm8
    movups XMMWORD PTR [rsp+0xd0],xmm9
    movups XMMWORD PTR [rsp+0xe0],xmm10
    movups XMMWORD PTR [rsp+0xf0],xmm11
    movups XMMWORD PTR [rsp+0x100],xmm12
    movups XMMWORD PTR [rsp+0x110],xmm13
    movups XMMWORD PTR [rsp+0x120],xmm14
    movups XMMWORD PTR [rsp+0x130],xmm15
    mov    edx,DWORD PTR [rip+0x11c43b]  # C+0x8c
    mov    ebp,ecx
    mov    ecx,DWORD PTR [rip+0x11c3c7]  # C+0x20
    call actJust_2f60
    test   al,al
    je L9667
    movzx  eax,BYTE PTR [rip+0x11bef4]  # g_xray
    mov    rdx,QWORD PTR [rip+0x11d5f0]  # nativeInit
    mov    rbx,QWORD PTR [rip+0x11c689]  # C+0x300
    xor    eax,0x1
    mov    BYTE PTR [rip+0x11bedd],al  # g_xray
    test   al,al
    jne L9b58
    movabs rcx,0x68e835a1d0dc0e3
    call   rdx
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11d5bb]  # nativePush64
    call   QWORD PTR [rip+0x11d5ad]  # nativeCall
    cmp    BYTE PTR [rip+0x11beb3],0x0  # g_xray
    movzx  eax,BYTE PTR [rip+0x11c41d]  # C+0xce
    je L9b9a
L9657:
    test   al,al
    je L9670
    lea    rcx,[rip+0xdee6f]  # __data_end__+0x4d1
L9662:
    call notify_2670
L9667:
    cmp    BYTE PTR [rip+0x11be8f],0x0  # g_xray
    je L9679
L9670:
    cmp    BYTE PTR [rip+0x11c649],0x0  # C+0x320
    jne L96e8
L9679:
    movups xmm6,XMMWORD PTR [rsp+0xa0]
    movups xmm7,XMMWORD PTR [rsp+0xb0]
    movups xmm8,XMMWORD PTR [rsp+0xc0]
    movups xmm9,XMMWORD PTR [rsp+0xd0]
    movups xmm10,XMMWORD PTR [rsp+0xe0]
    movups xmm11,XMMWORD PTR [rsp+0xf0]
    movups xmm12,XMMWORD PTR [rsp+0x100]
    movups xmm13,XMMWORD PTR [rsp+0x110]
    movups xmm14,XMMWORD PTR [rsp+0x120]
    movups xmm15,XMMWORD PTR [rsp+0x130]
    add    rsp,0x148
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
L96e8:
    movabs r15,0x3fef770d40960d5a
    lea    rdi,[rsp+0x60]
    movabs r13,0x7239b21a38f536ba
    mov    rcx,r15
    call   QWORD PTR [rip+0x11d4f6]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x11d4e6]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11d4db]  # nativePush64
    call   QWORD PTR [rip+0x11d4cd]  # nativeCall
    mov    rcx,rdi
    movss  xmm7,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x8]
    movss  xmm9,DWORD PTR [rax+0x10]
    call allPeds_6d40
    mov    r14,QWORD PTR [rsp+0x60]
    mov    r12,QWORD PTR [rsp+0x68]
    movss  xmm12,DWORD PTR [rip+0xe8a5a]  # loadConfig
    mov    rsi,r14
    cmp    r12,r14
    je L99bd
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L9760:
    mov    ebx,DWORD PTR [rsi]
    cmp    ebp,ebx
    je L99b0
    mov    rcx,r13
    call   QWORD PTR [rip+0x11d48d]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11d47c]  # nativePush64
    call   QWORD PTR [rip+0x11d46e]  # nativeCall
    mov    r8d,DWORD PTR [rax]
    test   r8d,r8d
    je L99b0
    mov    rcx,r15
    call   QWORD PTR [rip+0x11d469]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11d458]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11d44d]  # nativePush64
    call   QWORD PTR [rip+0x11d43f]  # nativeCall
    movss  xmm11,DWORD PTR [rax]
    movss  xmm10,DWORD PTR [rax+0x8]
    movss  xmm13,DWORD PTR [rax+0x10]
    movups xmm2,xmm10
    movups xmm0,xmm11
    subss  xmm2,xmm8
    subss  xmm0,xmm7
    movups xmm1,xmm13
    subss  xmm1,xmm9
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    movups xmm6,xmm0
    sqrtss xmm6,xmm6
    comiss xmm6,DWORD PTR [rip+0x11c49a]  # C+0x2f8
    ja L99b0
    movabs rcx,0x34e82f05df2974f5
    addss  xmm13,xmm12
    call   QWORD PTR [rip+0x11d3e7]  # nativeInit
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x11d3d4]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x11d3c9]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x11d3be]  # nativePush64
    lea    rcx,[rsp+0x58]
    call   QWORD PTR [rip+0x11d3b3]  # nativePush64
    lea    rcx,[rsp+0x5c]
    call   QWORD PTR [rip+0x11d3a8]  # nativePush64
    call   QWORD PTR [rip+0x11d39a]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L99b0
    movabs rcx,0x3317dedb88c95038
    call   QWORD PTR [rip+0x11d390]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11d37f]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11d374]  # nativePush64
    call   QWORD PTR [rip+0x11d366]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xe898e]  # loadConfig
    movups xmm0,xmm6
    mov    ebx,DWORD PTR [rax]
    call start_of_game+209728  # fmaxf
    movss  xmm10,DWORD PTR [rip+0xe897f]  # loadConfig
    divss  xmm10,xmm0
    movss  xmm0,DWORD PTR [rip+0xe895e]  # loadConfig
    mulss  xmm10,DWORD PTR [rip+0xe8949]  # loadConfig
    comiss xmm0,xmm10
    ja L9c88
    comiss xmm10,DWORD PTR [rip+0xe8837]  # loadConfig
    ja L9ca8
    movss  xmm1,DWORD PTR [rip+0xe894d]  # loadConfig
    movss  xmm3,DWORD PTR [rip+0xe8949]  # loadConfig
    mulss  xmm1,xmm10
    mulss  xmm3,xmm10
L98ed:
    cmp    rbx,0x1
    mov    DWORD PTR [rsp+0x48],0x0
    movss  xmm2,DWORD PTR [rsp+0x5c]
    movabs rcx,0x3a618a217e5154f0
    sbb    eax,eax
    mov    DWORD PTR [rsp+0x40],0xaa
    and    eax,0xffffffc4
    movss  DWORD PTR [rsp+0x20],xmm1
    movss  xmm1,DWORD PTR [rsp+0x58]
    add    eax,0x78
    cmp    rbx,0x1
    sbb    edx,edx
    mov    DWORD PTR [rsp+0x38],eax
    and    edx,0x87
    mov    DWORD PTR [rsp+0x30],eax
    add    edx,0x78
    mov    DWORD PTR [rsp+0x28],edx
    call start_of_game+250976  # void invoke<void, float, float, float, float, int, int, int, int
    cvttss2si r9d,xmm6
    lea    rbx,[rsp+0x80]
    mov    edx,0x20
    lea    r8,[rip+0xdeb58]  # __data_end__+0x4b6
    mov    rcx,rbx
    call snprintf_1390
    movss  xmm2,DWORD PTR [rip+0xe88c2]  # loadConfig
    mov    DWORD PTR [rsp+0x38],0x1
    mov    rcx,rbx
    mov    DWORD PTR [rsp+0x30],0xb4
    movss  xmm3,DWORD PTR [rip+0xe8863]  # loadConfig
    mulss  xmm2,xmm10
    mov    DWORD PTR [rsp+0x28],0xff
    movss  xmm1,DWORD PTR [rsp+0x58]
    mov    DWORD PTR [rsp+0x20],0xff
    addss  xmm2,DWORD PTR [rsp+0x5c]
    call drawText_2d50
    nop
L99b0:
    add    rsi,0x4
    cmp    r12,rsi
    jne L9760
L99bd:
    test   r14,r14
    je L99d2
    mov    rdx,QWORD PTR [rsp+0x70]
    mov    rcx,r14
    sub    rdx,r14
    call start_of_game+927136  # operator delete
L99d2:
    mov    rcx,rdi
    call allVehicles_6e20
    mov    r12,QWORD PTR [rsp+0x60]
    mov    rbp,QWORD PTR [rsp+0x68]
    mov    rsi,r12
    cmp    rbp,r12
    je L9c4d
    movss  xmm10,DWORD PTR [rip+0xe8827]  # loadConfig
    movss  xmm11,DWORD PTR [rip+0xe8822]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xe8829]  # loadConfig
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L9a10:
    movabs rcx,0x7239b21a38f536ba
    mov    ebx,DWORD PTR [rsi]
    call   QWORD PTR [rip+0x11d1de]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11d1cd]  # nativePush64
    call   QWORD PTR [rip+0x11d1bf]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L9c40
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x11d1b5]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11d1a4]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11d199]  # nativePush64
    call   QWORD PTR [rip+0x11d18b]  # nativeCall
    movss  xmm14,DWORD PTR [rax]
    movss  xmm13,DWORD PTR [rax+0x8]
    movss  xmm15,DWORD PTR [rax+0x10]
    movups xmm2,xmm13
    movups xmm0,xmm14
    subss  xmm2,xmm8
    subss  xmm0,xmm7
    movups xmm1,xmm15
    subss  xmm1,xmm9
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    movups xmm6,xmm0
    sqrtss xmm6,xmm6
    comiss xmm6,DWORD PTR [rip+0x11c1e6]  # C+0x2f8
    ja L9c40
    movabs rcx,0x34e82f05df2974f5
    call   QWORD PTR [rip+0x11d138]  # nativeInit
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x11d125]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x11d11a]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x11d10f]  # nativePush64
    lea    rcx,[rsp+0x58]
    call   QWORD PTR [rip+0x11d104]  # nativePush64
    lea    rcx,[rsp+0x5c]
    call   QWORD PTR [rip+0x11d0f9]  # nativePush64
    call   QWORD PTR [rip+0x11d0eb]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L9c40
    movups xmm0,xmm6
    movups xmm1,xmm10
    movups xmm6,xmm11
    call start_of_game+209728  # fmaxf
    divss  xmm6,xmm0
    movss  xmm0,DWORD PTR [rip+0xe86e5]  # loadConfig
    mulss  xmm6,xmm12
    comiss xmm0,xmm6
    ja L9bb0
    comiss xmm6,DWORD PTR [rip+0xe8614]  # loadConfig
    jbe L9c70
    movss  xmm15,DWORD PTR [rip+0xe86d1]  # loadConfig
    movss  xmm6,DWORD PTR [rip+0xe85fd]  # loadConfig
    jmp L9bbc
    nop    DWORD PTR [rax]
L9b58:
    movabs rcx,0x2206bf9a37b7f724
    call   rdx
    mov    rcx,rbx
    call   QWORD PTR [rip+0x11d08b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11d083]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11d078]  # nativePush64
    call   QWORD PTR [rip+0x11d06a]  # nativeCall
    cmp    BYTE PTR [rip+0x11b970],0x0  # g_xray
    movzx  eax,BYTE PTR [rip+0x11beda]  # C+0xce
    jne L9657
L9b9a:
    test   al,al
    je L9679
    lea    rcx,[rip+0xde911]  # __data_end__+0x4ba
    jmp L9662
    xchg   ax,ax
L9bb0:
    movss  xmm15,DWORD PTR [rip+0xe865f]  # loadConfig
    movups xmm6,xmm0
L9bbc:
    movss  xmm13,DWORD PTR [rsp+0x5c]
    movss  xmm14,DWORD PTR [rsp+0x58]
    movabs rcx,0x3a618a217e5154f0
    call   QWORD PTR [rip+0x11d026]  # nativeInit
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x11d013]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x11d008]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x11cffd]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x11cff3]  # nativePush64
    mov    ecx,0x3c
    call   QWORD PTR [rip+0x11cfe8]  # nativePush64
    mov    ecx,0xa0
    call   QWORD PTR [rip+0x11cfdd]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x11cfd2]  # nativePush64
    mov    ecx,0x8c
    call   QWORD PTR [rip+0x11cfc7]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11cfbf]  # nativePush64
    call   QWORD PTR [rip+0x11cfb1]  # nativeCall
    nop
L9c40:
    add    rsi,0x4
    cmp    rbp,rsi
    jne L9a10
L9c4d:
    test   r12,r12
    je L9679
    mov    rdx,QWORD PTR [rsp+0x70]
    mov    rcx,r12
    sub    rdx,r12
    call start_of_game+927136  # operator delete
    jmp L9679
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L9c70:
    movss  xmm15,DWORD PTR [rip+0xe84bf]  # loadConfig
    mulss  xmm15,xmm6
    jmp L9bbc
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L9c88:
    movss  xmm3,DWORD PTR [rip+0xe8578]  # loadConfig
    movss  xmm1,DWORD PTR [rip+0xe8574]  # loadConfig
    movups xmm10,xmm0
    jmp L98ed
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L9ca8:
    movss  xmm3,DWORD PTR [rip+0xe8554]  # loadConfig
    movss  xmm1,DWORD PTR [rip+0xe855c]  # loadConfig
    movss  xmm10,DWORD PTR [rip+0xe8443]  # loadConfig
    jmp L98ed
L9cc6:
    mov    rbx,rax
    mov    rcx,rdi
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L9cc6
    nop
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 009ce0  loadConfig()::{lambda(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, char)#1}::operator()(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, char) const [clone .isra.0]
loadConfig_9ce0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x78
    pxor   xmm0,xmm0
    xor    ebp,ebp
    lea    r13,[rip+0xde86a]  # __data_end__+0x567
    movsx  eax,r8b
    mov    rsi,rcx
    mov    rdi,rdx
    movups XMMWORD PTR [rcx],xmm0
    mov    DWORD PTR [rsp+0x2c],eax
    lea    r12,[rsp+0x30]
    lea    r14,[rsp+0x40]
    mov    QWORD PTR [rcx+0x10],0x0
    .byte 0xe9,0x7e,0x00,0x00,0x00  # jmp .+131 loadConfig
    nop    DWORD PTR [rax]
L9d28:
    lea    rbp,[rsp+0x60]
    mov    BYTE PTR [rsp+0x60],0x0
    mov    rdx,QWORD PTR [rsi+0x8]
    mov    QWORD PTR [rsp+0x50],rbp
    mov    QWORD PTR [rsp+0x58],0x0
    cmp    rdx,QWORD PTR [rsi+0x10]
    je L9e78
L9d4e:
    lea    rcx,[rdx+0x10]
    mov    QWORD PTR [rdx],rcx
    mov    rax,QWORD PTR [rsp+0x50]
    cmp    rax,rbp
    je L9ec0
    mov    QWORD PTR [rdx],rax
    mov    rax,QWORD PTR [rsp+0x60]
    mov    QWORD PTR [rdx+0x10],rax
    mov    rax,QWORD PTR [rsp+0x58]
L9d74:
    mov    QWORD PTR [rdx+0x8],rax
    add    QWORD PTR [rsi+0x8],0x20
L9d7d:
    mov    rcx,QWORD PTR [rsp+0x30]
    cmp    rcx,r14
    je L9d95
    mov    rax,QWORD PTR [rsp+0x40]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L9d95:
    lea    rbp,[rbx+0x1]
    cmp    QWORD PTR [rdi+0x8],rbp
    jb L9f10
L9da3:
    mov    edx,DWORD PTR [rsp+0x2c]
    mov    r8,rbp
    mov    rcx,rdi
    call start_of_game+334144  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rbx,rax
    cmp    rax,0xffffffffffffffff
    je L9eb0
    mov    r9,QWORD PTR [rdi+0x8]
L9dc3:
    mov    rax,rbx
    sub    rax,rbp
    cmp    r9,rbp
    jb L9f95
    mov    rdx,QWORD PTR [rdi]
    sub    r9,rbp
    mov    rcx,r12
    mov    QWORD PTR [rsp+0x30],r14
    add    rdx,rbp
    cmp    r9,rax
    cmova  r9,rax
    lea    r8,[rdx+r9*1]
    call L14e0
    xor    r8d,r8d
    mov    r9d,0x4
    mov    rdx,r13
    mov    rcx,r12
    call start_of_game+333328  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    r9d,0x4
    mov    rdx,r13
    mov    rcx,r12
    mov    r15,rax
    mov    r8,0xffffffffffffffff
    call start_of_game+332912  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    r15,0xffffffffffffffff
    je L9d28
    mov    r8,QWORD PTR [rsp+0x38]
    add    rax,0x1
    sub    rax,r15
    cmp    r8,r15
    jb L9fab
    mov    rdx,QWORD PTR [rsp+0x30]
    sub    r8,r15
    lea    rbp,[rsp+0x60]
    lea    rcx,[rsp+0x50]
    mov    QWORD PTR [rsp+0x50],rbp
    add    rdx,r15
    cmp    r8,rax
    cmova  r8,rax
    add    r8,rdx
    call L14e0
    mov    rdx,QWORD PTR [rsi+0x8]
    cmp    rdx,QWORD PTR [rsi+0x10]
    jne L9d4e
L9e78:
    lea    rax,[rsp+0x50]
    mov    rcx,rsi
    mov    r8,rax
    mov    r15,rax
    call start_of_game+825168  # void std::vector<std::__cxx11::basic_string<char, std::char_trai
    mov    rcx,QWORD PTR [rsp+0x50]
    cmp    rcx,rbp
    je L9d7d
    mov    rax,QWORD PTR [rsp+0x60]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    jmp L9d7d
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L9eb0:
    mov    rbx,QWORD PTR [rdi+0x8]
    mov    r9,rbx
    jmp L9dc3
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L9ec0:
    mov    rax,QWORD PTR [rsp+0x58]
    lea    r8,[rax+0x1]
    cmp    r8d,0x8
    jae L9f28
    test   r8b,0x4
    jne L9f7b
    test   r8d,r8d
    je L9d74
    movzx  r9d,BYTE PTR [rbp+0x0]
    mov    BYTE PTR [rdx+0x10],r9b
    test   r8b,0x2
    je L9d74
    mov    r8d,r8d
    movzx  r9d,WORD PTR [rbp+r8*1-0x2]
    mov    WORD PTR [rcx+r8*1-0x2],r9w
    jmp L9d74
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L9f10:
    mov    rax,rsi
    add    rsp,0x78
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L9f28:
    mov    r9,QWORD PTR [rbp+0x0]
    mov    QWORD PTR [rdx+0x10],r9
    mov    r9d,r8d
    mov    r10,QWORD PTR [rbp+r9*1-0x8]
    mov    QWORD PTR [rcx+r9*1-0x8],r10
    lea    r9,[rdx+0x18]
    and    r9,0xfffffffffffffff8
    sub    rcx,r9
    add    r8d,ecx
    sub    rbp,rcx
    and    r8d,0xfffffff8
    cmp    r8d,0x8
    jb L9d74
    and    r8d,0xfffffff8
    xor    ecx,ecx
L9f62:
    mov    r10d,ecx
    add    ecx,0x8
    mov    r11,QWORD PTR [rbp+r10*1+0x0]
    mov    QWORD PTR [r9+r10*1],r11
    cmp    ecx,r8d
    jb L9f62
    jmp L9d74
L9f7b:
    mov    r9d,DWORD PTR [rbp+0x0]
    mov    r8d,r8d
    mov    DWORD PTR [rdx+0x10],r9d
    mov    r9d,DWORD PTR [rbp+r8*1-0x4]
    mov    DWORD PTR [rcx+r8*1-0x4],r9d
    jmp L9d74
L9f95:
    mov    r8,rbp
    lea    rdx,[rip+0xde57c]  # __data_end__+0x51b
    lea    rcx,[rip+0xde58a]  # __data_end__+0x530
    call start_of_game+905984  # std::__throw_out_of_range_fmt
L9fab:
    mov    r9,r8
    lea    rdx,[rip+0xde566]  # __data_end__+0x51b
    mov    r8,r15
    lea    rcx,[rip+0xde571]  # __data_end__+0x530
    call start_of_game+905984  # std::__throw_out_of_range_fmt
    mov    rbx,rax
    jmp L9fd4
    mov    rcx,r15
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L9fd4:
    mov    rcx,r12
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L9fdc:
    mov    rcx,rsi
    call start_of_game+826256  # std::vector<std::__cxx11::basic_string<char, std::char_traits<ch
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    jmp L9fdc
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]

# RVA 00a000  loadConfig()::{lambda(char const*, char const*, int)#1}::operator()(char const*, char const*, int) const [clone .isra.0]
loadConfig_a000:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x78
    mov    rax,QWORD PTR [rsp+0xe0]
    mov    rdx,QWORD PTR [r8]
    lea    r8,[rip+0xde54a]  # __data_end__+0x56c
    mov    QWORD PTR [rsp+0x20],rax
    lea    r12,[rsp+0x50]
    mov    rsi,rcx
    lea    r15,[rsp+0x30]
    mov    rcx,r12
    call loadConfig_55a0
    mov    r8d,0x7c
    mov    rdx,r12
    mov    rcx,r15
    call loadConfig_9ce0
    mov    rcx,QWORD PTR [rsp+0x50]
    lea    rbx,[rsp+0x60]
    cmp    rcx,rbx
    je La06a
    mov    rax,QWORD PTR [rsp+0x60]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La06a:
    mov    rdi,QWORD PTR [rsp+0x38]
    lea    r13,[rsi+0x10]
    lea    r14,[rsi+0x30]
    mov    BYTE PTR [rsi+0x10],0x0
    mov    rbp,QWORD PTR [rsp+0x30]
    mov    QWORD PTR [rsi],r13
    mov    QWORD PTR [rsi+0x8],0x0
    mov    QWORD PTR [rsi+0x20],r14
    mov    QWORD PTR [rsi+0x28],0x0
    mov    BYTE PTR [rsi+0x30],0x0
    mov    QWORD PTR [rsp+0x50],rbx
    cmp    rdi,rbp
    je La280
    mov    rdx,QWORD PTR [rbp+0x0]
    mov    r8,QWORD PTR [rbp+0x8]
    mov    rcx,r12
    add    r8,rdx
    call L1d50
    mov    rax,QWORD PTR [rsi]
    movq   xmm0,QWORD PTR [rsp+0x58]
    mov    rdx,QWORD PTR [rsp+0x50]
    mov    rcx,rax
    cmp    r13,rax
    je La2c4
    cmp    rdx,rbx
    je La2f0
    movhps xmm0,QWORD PTR [rsp+0x60]
    mov    rcx,QWORD PTR [rsi+0x10]
    mov    QWORD PTR [rsi],rdx
    movups XMMWORD PTR [rsi+0x8],xmm0
    test   rax,rax
    je La2d5
    mov    QWORD PTR [rsp+0x50],rax
    mov    QWORD PTR [rsp+0x60],rcx
La102:
    mov    QWORD PTR [rsp+0x58],0x0
    mov    BYTE PTR [rax],0x0
    mov    rcx,QWORD PTR [rsp+0x50]
    cmp    rcx,rbx
    je La126
    mov    rax,QWORD PTR [rsp+0x60]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La126:
    mov    r13,rdi
    mov    QWORD PTR [rsp+0x50],rbx
    sub    r13,rbp
    cmp    r13,0x20
    jbe La238
    mov    rdx,QWORD PTR [rbp+0x20]
    mov    r8,QWORD PTR [rbp+0x28]
    mov    rcx,r12
    add    r8,rdx
    call L1d50
    mov    rax,QWORD PTR [rsi+0x20]
    mov    rdx,QWORD PTR [rsp+0x50]
    movq   xmm0,QWORD PTR [rsp+0x58]
    mov    rcx,rax
    cmp    r14,rax
    je La29c
    cmp    rdx,rbx
    je La32e
    movhps xmm0,QWORD PTR [rsp+0x60]
    mov    rcx,QWORD PTR [rsi+0x30]
    mov    QWORD PTR [rsi+0x20],rdx
    movups XMMWORD PTR [rsi+0x28],xmm0
    test   rax,rax
    je La2b2
    mov    QWORD PTR [rsp+0x50],rax
    mov    QWORD PTR [rsp+0x60],rcx
La196:
    mov    QWORD PTR [rsp+0x58],0x0
    mov    BYTE PTR [rax],0x0
    mov    rcx,QWORD PTR [rsp+0x50]
    cmp    rcx,rbx
    je La1ba
    mov    rax,QWORD PTR [rsp+0x60]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La1ba:
    mov    r12,QWORD PTR [rsp+0x40]
    cmp    r13,0x40
    ja La258
    mov    eax,DWORD PTR [rsp+0xe8]
    mov    DWORD PTR [rsi+0x44],0x0
    mov    DWORD PTR [rsi+0x40],eax
    cmp    rdi,rbp
    je La20a
La1df:
    mov    rbx,rbp
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
La1e8:
    mov    rcx,QWORD PTR [rbx]
    lea    rax,[rbx+0x10]
    cmp    rcx,rax
    je La201
    mov    rax,QWORD PTR [rbx+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La201:
    add    rbx,0x20
    cmp    rdi,rbx
    jne La1e8
La20a:
    test   rbp,rbp
    je La21d
La20f:
    mov    rdx,r12
    mov    rcx,rbp
    sub    rdx,rbp
    call start_of_game+927136  # operator delete
La21d:
    mov    rax,rsi
    add    rsp,0x78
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
La238:
    mov    BYTE PTR [rsp+0x60],0x0
    mov    rcx,QWORD PTR [rsi+0x20]
La241:
    xor    eax,eax
La243:
    mov    QWORD PTR [rsi+0x28],rax
    mov    BYTE PTR [rcx+rax*1],0x0
    mov    rax,QWORD PTR [rsp+0x50]
    jmp La196
    nop    DWORD PTR [rax]
La258:
    mov    rcx,QWORD PTR [rbp+0x40]
    call start_of_game+248952  # atoi
    mov    DWORD PTR [rsi+0x44],eax
    mov    eax,DWORD PTR [rsp+0xe8]
    mov    DWORD PTR [rsi+0x40],eax
    cmp    rdi,rbp
    jne La1df
    jmp La20f
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
La280:
    mov    BYTE PTR [rsp+0x60],0x0
    mov    rcx,r13
La288:
    xor    eax,eax
La28a:
    mov    QWORD PTR [rsi+0x8],rax
    mov    BYTE PTR [rcx+rax*1],0x0
    mov    rax,QWORD PTR [rsp+0x50]
    jmp La102
La29c:
    cmp    rdx,rbx
    je La32e
    mov    QWORD PTR [rsi+0x20],rdx
    movhps xmm0,QWORD PTR [rsp+0x60]
    movups XMMWORD PTR [rsi+0x28],xmm0
La2b2:
    mov    QWORD PTR [rsp+0x50],rbx
    lea    rbx,[rsp+0x60]
    mov    rax,rbx
    jmp La196
La2c4:
    cmp    rdx,rbx
    je La2f0
    mov    QWORD PTR [rsi],rdx
    movhps xmm0,QWORD PTR [rsp+0x60]
    movups XMMWORD PTR [rsi+0x8],xmm0
La2d5:
    mov    QWORD PTR [rsp+0x50],rbx
    lea    rbx,[rsp+0x60]
    mov    rax,rbx
    jmp La102
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
La2f0:
    movq   rax,xmm0
    test   rax,rax
    je La288
    cmp    rax,0x1
    je La31a
    movq   r8,xmm0
    mov    rdx,rbx
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x58]
    mov    rcx,QWORD PTR [rsi]
    jmp La28a
La31a:
    movzx  eax,BYTE PTR [rsp+0x60]
    mov    BYTE PTR [rcx],al
    mov    rax,QWORD PTR [rsp+0x58]
    mov    rcx,QWORD PTR [rsi]
    jmp La28a
La32e:
    movq   rax,xmm0
    test   rax,rax
    je La241
    cmp    rax,0x1
    je La35d
    movq   r8,xmm0
    mov    rdx,rbx
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x58]
    mov    rcx,QWORD PTR [rsi+0x20]
    jmp La243
La35d:
    movzx  eax,BYTE PTR [rsp+0x60]
    mov    BYTE PTR [rcx],al
    mov    rax,QWORD PTR [rsp+0x58]
    mov    rcx,QWORD PTR [rsi+0x20]
    jmp La243
    mov    rbx,rax
    mov    rcx,r12
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    lea    rcx,[rsi+0x20]
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r15
    call start_of_game+826256  # std::vector<std::__cxx11::basic_string<char, std::char_traits<ch
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 00a3b0  Cfg::Pair& std::vector<Cfg::Pair, std::allocator<Cfg::Pair> >::emplace_back<Cfg::Pair>(Cfg::Pair&&) [clone .isra.0]
La3b0:
    push   rdi
    push   rsi
    push   rbx
    mov    r8,rdx
    mov    rdx,QWORD PTR [rcx+0x8]
    cmp    rdx,QWORD PTR [rcx+0x10]
    je La490
    lea    r10,[rdx+0x10]
    lea    rax,[r8+0x10]
    mov    QWORD PTR [rdx],r10
    mov    r9,QWORD PTR [r8]
    cmp    r9,rax
    je La4f0
    mov    QWORD PTR [rdx],r9
    mov    r9,QWORD PTR [r8+0x10]
    mov    QWORD PTR [rdx+0x10],r9
La3e6:
    mov    r9,QWORD PTR [r8+0x8]
La3ea:
    lea    r10,[rdx+0x30]
    mov    QWORD PTR [rdx+0x8],r9
    mov    QWORD PTR [r8],rax
    lea    rax,[r8+0x30]
    mov    QWORD PTR [r8+0x8],0x0
    mov    BYTE PTR [r8+0x10],0x0
    mov    QWORD PTR [rdx+0x20],r10
    mov    r9,QWORD PTR [r8+0x20]
    cmp    r9,rax
    je La540
    mov    QWORD PTR [rdx+0x20],r9
    mov    r9,QWORD PTR [r8+0x30]
    mov    QWORD PTR [rdx+0x30],r9
La423:
    mov    r9,QWORD PTR [r8+0x28]
La427:
    lea    r10,[rdx+0x50]
    mov    QWORD PTR [rdx+0x28],r9
    mov    QWORD PTR [r8+0x20],rax
    lea    rax,[r8+0x50]
    mov    QWORD PTR [r8+0x28],0x0
    mov    BYTE PTR [r8+0x30],0x0
    mov    QWORD PTR [rdx+0x40],r10
    mov    r9,QWORD PTR [r8+0x40]
    cmp    r9,rax
    je La4a0
    mov    QWORD PTR [rdx+0x40],r9
    mov    r9,QWORD PTR [r8+0x50]
    mov    QWORD PTR [rdx+0x50],r9
La45d:
    mov    r9,QWORD PTR [r8+0x48]
La461:
    mov    QWORD PTR [r8+0x40],rax
    movzx  eax,BYTE PTR [r8+0x60]
    mov    QWORD PTR [rdx+0x48],r9
    mov    QWORD PTR [r8+0x48],0x0
    mov    BYTE PTR [r8+0x50],0x0
    mov    BYTE PTR [rdx+0x60],al
    add    QWORD PTR [rcx+0x8],0x68
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
La490:
    pop    rbx
    pop    rsi
    pop    rdi
    jmp start_of_game+821744  # void std::vector<Cfg::Pair, std::allocator<Cfg::Pair> >::_M_real
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
La4a0:
    mov    r9,QWORD PTR [r8+0x48]
    lea    r11,[r9+0x1]
    cmp    r11d,0x8
    jae La590
    test   r11b,0x4
    jne La6a7
    test   r11d,r11d
    je La461
    movzx  r9d,BYTE PTR [r8+0x50]
    mov    BYTE PTR [rdx+0x50],r9b
    test   r11b,0x2
    je La45d
    mov    r11d,r11d
    movzx  r9d,WORD PTR [rax+r11*1-0x2]
    mov    WORD PTR [r10+r11*1-0x2],r9w
    mov    r9,QWORD PTR [r8+0x48]
    jmp La461
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
La4f0:
    mov    r9,QWORD PTR [r8+0x8]
    lea    r11,[r9+0x1]
    cmp    r11d,0x8
    jae La5f0
    test   r11b,0x4
    jne La6e3
    test   r11d,r11d
    je La3ea
    movzx  r9d,BYTE PTR [r8+0x10]
    mov    BYTE PTR [rdx+0x10],r9b
    test   r11b,0x2
    je La3e6
    mov    r11d,r11d
    movzx  r9d,WORD PTR [rax+r11*1-0x2]
    mov    WORD PTR [r10+r11*1-0x2],r9w
    mov    r9,QWORD PTR [r8+0x8]
    jmp La3ea
La540:
    mov    r9,QWORD PTR [r8+0x28]
    lea    r11,[r9+0x1]
    cmp    r11d,0x8
    jae La650
    test   r11b,0x4
    jne La6c5
    test   r11d,r11d
    je La427
    movzx  r9d,BYTE PTR [r8+0x30]
    mov    BYTE PTR [rdx+0x30],r9b
    test   r11b,0x2
    je La423
    mov    r11d,r11d
    movzx  r9d,WORD PTR [rax+r11*1-0x2]
    mov    WORD PTR [r10+r11*1-0x2],r9w
    mov    r9,QWORD PTR [r8+0x28]
    jmp La427
La590:
    mov    r9,QWORD PTR [r8+0x50]
    mov    rsi,rax
    mov    QWORD PTR [rdx+0x50],r9
    mov    r9d,r11d
    mov    rbx,QWORD PTR [rax+r9*1-0x8]
    mov    QWORD PTR [r10+r9*1-0x8],rbx
    lea    rbx,[rdx+0x58]
    and    rbx,0xfffffffffffffff8
    sub    r10,rbx
    add    r11d,r10d
    sub    rsi,r10
    and    r11d,0xfffffff8
    cmp    r11d,0x8
    jb La45d
    and    r11d,0xfffffff8
    xor    r9d,r9d
La5ce:
    mov    r10d,r9d
    add    r9d,0x8
    mov    rdi,QWORD PTR [rsi+r10*1]
    mov    QWORD PTR [rbx+r10*1],rdi
    cmp    r9d,r11d
    jb La5ce
    jmp La45d
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
La5f0:
    mov    r9,QWORD PTR [r8+0x10]
    mov    rsi,rax
    mov    QWORD PTR [rdx+0x10],r9
    mov    r9d,r11d
    mov    rbx,QWORD PTR [rax+r9*1-0x8]
    mov    QWORD PTR [r10+r9*1-0x8],rbx
    lea    rbx,[rdx+0x18]
    and    rbx,0xfffffffffffffff8
    sub    r10,rbx
    add    r11d,r10d
    sub    rsi,r10
    and    r11d,0xfffffff8
    cmp    r11d,0x8
    jb La3e6
    and    r11d,0xfffffff8
    xor    r9d,r9d
La62e:
    mov    r10d,r9d
    add    r9d,0x8
    mov    rdi,QWORD PTR [rsi+r10*1]
    mov    QWORD PTR [rbx+r10*1],rdi
    cmp    r9d,r11d
    jb La62e
    jmp La3e6
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
La650:
    mov    r9,QWORD PTR [r8+0x30]
    mov    rsi,rax
    mov    QWORD PTR [rdx+0x30],r9
    mov    r9d,r11d
    mov    rbx,QWORD PTR [rax+r9*1-0x8]
    mov    QWORD PTR [r10+r9*1-0x8],rbx
    lea    rbx,[rdx+0x38]
    and    rbx,0xfffffffffffffff8
    sub    r10,rbx
    add    r11d,r10d
    sub    rsi,r10
    and    r11d,0xfffffff8
    cmp    r11d,0x8
    jb La423
    and    r11d,0xfffffff8
    xor    r9d,r9d
La68e:
    mov    r10d,r9d
    add    r9d,0x8
    mov    rdi,QWORD PTR [rsi+r10*1]
    mov    QWORD PTR [rbx+r10*1],rdi
    cmp    r9d,r11d
    jb La68e
    jmp La423
La6a7:
    mov    r9d,DWORD PTR [r8+0x50]
    mov    r11d,r11d
    mov    DWORD PTR [rdx+0x50],r9d
    mov    r9d,DWORD PTR [rax+r11*1-0x4]
    mov    DWORD PTR [r10+r11*1-0x4],r9d
    mov    r9,QWORD PTR [r8+0x48]
    jmp La461
La6c5:
    mov    r9d,DWORD PTR [r8+0x30]
    mov    r11d,r11d
    mov    DWORD PTR [rdx+0x30],r9d
    mov    r9d,DWORD PTR [rax+r11*1-0x4]
    mov    DWORD PTR [r10+r11*1-0x4],r9d
    mov    r9,QWORD PTR [r8+0x28]
    jmp La427
La6e3:
    mov    r9d,DWORD PTR [r8+0x10]
    mov    r11d,r11d
    mov    DWORD PTR [rdx+0x10],r9d
    mov    r9d,DWORD PTR [rax+r11*1-0x4]
    mov    DWORD PTR [r10+r11*1-0x4],r9d
    mov    r9,QWORD PTR [r8+0x8]
    jmp La3ea
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]

# RVA 00a710  loadConfig()::{lambda(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)#1}::operator()(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) const [clone .isra.0]
loadConfig_a710:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x108
    pxor   xmm0,xmm0
    mov    r8d,0x2c
    mov    QWORD PTR [rcx+0x10],0x0
    lea    rax,[rsp+0x70]
    mov    r14,rcx
    movups XMMWORD PTR [rcx],xmm0
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x48],rax
    call loadConfig_9ce0
    mov    rax,QWORD PTR [rsp+0x70]
    mov    rbp,QWORD PTR [rsp+0x78]
    lea    r13,[rsp+0x50]
    lea    rsi,[rsp+0x90]
    mov    QWORD PTR [rsp+0x20],rsi
    lea    rsi,[rsp+0xa0]
    mov    QWORD PTR [rsp+0x28],rsi
    lea    rsi,[rsp+0xc0]
    mov    rdi,rax
    mov    QWORD PTR [rsp+0x38],rax
    mov    QWORD PTR [rsp+0x30],rsi
    cmp    rax,rbp
    je La85a
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
La798:
    mov    r8d,0x7c
    mov    rdx,rdi
    mov    rcx,r13
    call loadConfig_9ce0
    mov    rbx,QWORD PTR [rsp+0x58]
    mov    rsi,QWORD PTR [rsp+0x50]
    mov    r12,rbx
    sub    r12,rsi
    cmp    r12,0x40
    jbe La890
    mov    r8,QWORD PTR [rsi+0x8]
    test   r8,r8
    jne La8a0
La7d0:
    mov    rdx,QWORD PTR [rsp+0x60]
    cmp    rbx,rsi
    je La9ba
La7de:
    mov    r12,rsi
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
La7e8:
    mov    rcx,QWORD PTR [r12]
    lea    rax,[r12+0x10]
    cmp    rcx,rax
    je La804
    mov    rax,QWORD PTR [r12+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La804:
    add    r12,0x20
    cmp    rbx,r12
    jne La7e8
La80d:
    test   rsi,rsi
    je La822
    mov    rdx,QWORD PTR [rsp+0x60]
    sub    rdx,rsi
La81a:
    mov    rcx,rsi
    call start_of_game+927136  # operator delete
La822:
    add    rdi,0x20
    cmp    rbp,rdi
    jne La798
    mov    rbx,QWORD PTR [rsp+0x38]
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
La838:
    mov    rcx,QWORD PTR [rbx]
    lea    rax,[rbx+0x10]
    cmp    rcx,rax
    je La851
    mov    rax,QWORD PTR [rbx+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La851:
    add    rbx,0x20
    cmp    rbp,rbx
    jne La838
La85a:
    cmp    QWORD PTR [rsp+0x38],0x0
    je La877
    mov    rdx,QWORD PTR [rsp+0x80]
    mov    rcx,QWORD PTR [rsp+0x38]
    sub    rdx,rcx
    call start_of_game+927136  # operator delete
La877:
    mov    rax,r14
    add    rsp,0x108
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    xchg   ax,ax
La890:
    cmp    rbx,rsi
    jne La7de
    jmp La80d
    xchg   ax,ax
La8a0:
    mov    rax,QWORD PTR [rsp+0x28]
    mov    rcx,QWORD PTR [rsp+0x20]
    mov    QWORD PTR [rsp+0x90],rax
    mov    rdx,QWORD PTR [rsi]
    add    r8,rdx
    call L1d50
    mov    rax,QWORD PTR [rsp+0x30]
    mov    r8,QWORD PTR [rsi+0x28]
    mov    QWORD PTR [rsp+0xb0],rax
    mov    rdx,QWORD PTR [rsi+0x20]
    lea    rax,[rsp+0xb0]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x40],rax
    add    r8,rdx
    call L1d50
    lea    r15,[rsp+0xe0]
    mov    r8,QWORD PTR [rsi+0x48]
    lea    rcx,[rsp+0xd0]
    mov    QWORD PTR [rsp+0xd0],r15
    mov    rdx,QWORD PTR [rsi+0x40]
    add    r8,rdx
    call L1d50
    xor    eax,eax
    cmp    r12,0x60
    jbe La930
    cmp    QWORD PTR [rsi+0x68],0x1
    jne La930
    mov    rax,QWORD PTR [rsi+0x60]
    movzx  eax,BYTE PTR [rax]
    and    eax,0xffffffdf
    cmp    al,0x46
    sete   al
La930:
    mov    rdx,QWORD PTR [rsp+0x20]
    mov    rcx,r14
    mov    BYTE PTR [rsp+0xf0],al
    call La3b0
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,r15
    je La962
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La962:
    mov    rcx,QWORD PTR [rsp+0xb0]
    mov    rax,QWORD PTR [rsp+0x30]
    cmp    rcx,rax
    je La985
    mov    rax,QWORD PTR [rsp+0xc0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
La985:
    mov    rcx,QWORD PTR [rsp+0x90]
    mov    rax,QWORD PTR [rsp+0x28]
    cmp    rcx,rax
    je La7d0
    mov    rax,QWORD PTR [rsp+0xa0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    mov    rdx,QWORD PTR [rsp+0x60]
    cmp    rbx,rsi
    jne La7de
La9ba:
    sub    rdx,rsi
    jmp La81a
    mov    rcx,QWORD PTR [rsp+0x40]
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
La9cf:
    mov    rcx,QWORD PTR [rsp+0x20]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
La9d9:
    mov    rcx,r13
    call start_of_game+826256  # std::vector<std::__cxx11::basic_string<char, std::char_traits<ch
La9e1:
    mov    rcx,QWORD PTR [rsp+0x48]
    call start_of_game+826256  # std::vector<std::__cxx11::basic_string<char, std::char_traits<ch
La9eb:
    mov    rcx,r14
    call start_of_game+824592  # std::vector<Cfg::Pair, std::allocator<Cfg::Pair> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rcx,QWORD PTR [rsp+0x20]
    mov    rbx,rax
    call start_of_game+258240  # Cfg::Pair::~Pair
    jmp La9d9
    mov    rbx,rax
    jmp La9cf
    mov    rbx,rax
    jmp La9d9
    mov    rbx,rax
    jmp La9e1
    mov    rbx,rax
    jmp La9eb
    xchg   ax,ax

# RVA 00aa20  freezeEntity(int, bool, unsigned long)
freezeEntity_aa20:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x78
    mov    rax,QWORD PTR [rip+0x11a881]  # g_frozen
    mov    edi,edx
    mov    rdx,QWORD PTR [rip+0x11a880]  # g_frozen+0x8
    mov    ebx,ecx
    mov    ebp,r8d
    cmp    rdx,rax
    jne Laa51
    jmp Laa60
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
Laa48:
    add    rax,0xc
    cmp    rdx,rax
    je Laa60
Laa51:
    cmp    DWORD PTR [rax],ebx
    jne Laa48
Laa55:
    add    rsp,0x78
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    xchg   ax,ax
Laa60:
    mov    rax,QWORD PTR [rip+0x11c199]  # nativeInit
    mov    esi,ebx
    test   dil,dil
    jne Lad20
    movabs rcx,0x2497c4717c8b881e
    call   rax
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c171]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c169]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11c15e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11c153]  # nativePush64
    call   QWORD PTR [rip+0x11c145]  # nativeCall
    movabs rcx,0x1760ffa8ab074d66
    call   QWORD PTR [rip+0x11c145]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c134]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11c129]  # nativePush64
    call   QWORD PTR [rip+0x11c11b]  # nativeCall
    movabs rcx,0xfaee099c6f890bb8
    call   QWORD PTR [rip+0x11c11b]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c10a]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c102]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c0fa]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c0f2]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c0ea]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c0e2]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c0da]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c0d2]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c0ca]  # nativePush64
    call   QWORD PTR [rip+0x11c0bc]  # nativeCall
    movabs rcx,0x4c7028f78ffd3681
    call   QWORD PTR [rip+0x11c0bc]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c0ab]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11c0a0]  # nativePush64
    call   QWORD PTR [rip+0x11c092]  # nativeCall
    movabs rcx,0xeb9dc3c7d8596c46
    call   QWORD PTR [rip+0x11c092]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c081]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11c076]  # nativePush64
    call   QWORD PTR [rip+0x11c068]  # nativeCall
    movabs rcx,0x3e8c8727991a8a0b
    call   QWORD PTR [rip+0x11c068]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c057]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11c04f]  # nativePush64
    call   QWORD PTR [rip+0x11c041]  # nativeCall
Labaf:
    movabs rcx,0x428ca6dbd1094446
    call   QWORD PTR [rip+0x11c041]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c030]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11c025]  # nativePush64
    call   QWORD PTR [rip+0x11c017]  # nativeCall
    movabs rcx,0x44a0870b7e92d7c0
    call   QWORD PTR [rip+0x11c017]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11c006]  # nativePush64
    mov    ecx,0xeb
    call   QWORD PTR [rip+0x11bffb]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bff3]  # nativePush64
    call   QWORD PTR [rip+0x11bfe5]  # nativeCall
    movabs rcx,0x28d3fed7190d3a0b
    call   QWORD PTR [rip+0x11bfe5]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11bfd4]  # nativePush64
    call   QWORD PTR [rip+0x11bfc6]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne Lae68
Lac34:
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x11bfbc]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11bfab]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11bfa0]  # nativePush64
    call   QWORD PTR [rip+0x11bf92]  # nativeCall
    movss  xmm2,DWORD PTR [rip+0x11afa2]  # C+0x268
    movss  xmm1,DWORD PTR [rip+0x11af96]  # C+0x264
    movdqu xmm4,XMMWORD PTR [rax]
    mov    rax,QWORD PTR [rax+0x10]
    movss  xmm0,DWORD PTR [rip+0x11af82]  # C+0x260
    movss  xmm3,DWORD PTR [rip+0xe74b2]  # loadConfig
    mov    QWORD PTR [rsp+0x60],rax
    movups XMMWORD PTR [rsp+0x50],xmm4
    test   dil,dil
    je Lac9d
    movss  xmm3,DWORD PTR [rip+0xe751f]  # loadConfig
Lac9d:
    lea    rdx,[rip+0x11af3c]  # C+0x240
    movss  DWORD PTR [rsp+0x30],xmm2
    lea    r8,[rsp+0x50]
    movss  DWORD PTR [rsp+0x28],xmm1
    lea    rcx,[rdx-0x20]
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    cmp    BYTE PTR [rip+0x11a745],0x0  # g_freezePermanent
    mov    eax,0xffffffff
    je Lae50
Lacd6:
    mov    rdx,QWORD PTR [rip+0x11a5db]  # g_frozen+0x8
    cmp    rdx,QWORD PTR [rip+0x11a5dc]  # g_frozen+0x10
    mov    DWORD PTR [rsp+0x44],ebx
    mov    DWORD PTR [rsp+0x48],eax
    mov    BYTE PTR [rsp+0x4c],dil
    je Lae7e
    mov    rax,QWORD PTR [rsp+0x44]
    add    rdx,0xc
    mov    QWORD PTR [rdx-0xc],rax
    mov    eax,DWORD PTR [rsp+0x4c]
    mov    DWORD PTR [rdx-0x4],eax
    mov    QWORD PTR [rip+0x11a5a6],rdx  # g_frozen+0x8
    add    rsp,0x78
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
Lad20:
    movabs rcx,0x3317dedb88c95038
    call   rax
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11bec3]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x11beb8]  # nativePush64
    call   QWORD PTR [rip+0x11beaa]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    jne Laa55
    movabs rcx,0x997abd671d25ca0b
    xor    r8d,r8d
    mov    edx,ebx
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne Laa55
    movabs rcx,0xaaa34f8a7cb32098
    mov    edx,ebx
    call start_of_game+251440  # void invoke<void, int>
    mov    DWORD PTR [rsp+0x38],0x0
    mov    edx,ebx
    mov    r9d,0x4b0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    r8d,0x4b0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    mov    edx,ebx
    mov    r8d,0x1
    movabs rcx,0x1760ffa8ab074d66
    call start_of_game+251824  # void invoke<void, int, bool>
    movabs rcx,0xfaee099c6f890bb8
    call   QWORD PTR [rip+0x11be1f]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x11be0e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11be06]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bdfe]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bdf6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bdee]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bde6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bdde]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bdd6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x11bdce]  # nativePush64
    call   QWORD PTR [rip+0x11bdc0]  # nativeCall
    mov    r8d,0x1
    mov    edx,ebx
    movabs rcx,0xebd76f2359f190ac
    call start_of_game+251824  # void invoke<void, int, bool>
    jmp Labaf
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
Lae50:
    mov    edx,DWORD PTR [rip+0x11ad62]  # C+0x218
    lea    r8d,[rdx+rbp*1]
    test   edx,edx
    cmovg  eax,r8d
    jmp Lacd6
    nop    DWORD PTR [rax]
Lae68:
    movabs rcx,0x7f0dd2ebbb651aff
    mov    edx,ebx
    call start_of_game+251440  # void invoke<void, int>
    jmp Lac34
Lae7e:
    lea    r8,[rsp+0x44]
    lea    rcx,[rip+0x11a426]  # g_frozen
    call start_of_game+820720  # void std::vector<Frozen, std::allocator<Frozen> >::_M_realloc_in
    jmp Laa55
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop
