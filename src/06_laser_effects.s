
# RVA 0151d0  applyLaserEffect(int, Vector3 const&, int, Cfg::Laser const&, float)
applyLaserEffect_151d0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x218
    movups XMMWORD PTR [rsp+0x180],xmm6
    movups XMMWORD PTR [rsp+0x190],xmm7
    movups XMMWORD PTR [rsp+0x1a0],xmm8
    movups XMMWORD PTR [rsp+0x1b0],xmm9
    movups XMMWORD PTR [rsp+0x1c0],xmm10
    movups XMMWORD PTR [rsp+0x1d0],xmm11
    movups XMMWORD PTR [rsp+0x1e0],xmm12
    movups XMMWORD PTR [rsp+0x1f0],xmm13
    movups XMMWORD PTR [rsp+0x200],xmm14
    mov    rsi,rdx
    mov    DWORD PTR [rsp+0x270],r8d
    mov    ebx,ecx
    mov    rdi,r9
    call   QWORD PTR [rip+0x1161c8]  # __imp_GetTickCount
    mov    edx,DWORD PTR [rsp+0x270]
    mov    ebp,eax
    test   edx,edx
    jne L15510
    cmp    DWORD PTR [rdi+0x17c],0x7
    ja L154a6
    mov    eax,DWORD PTR [rdi+0x17c]
    lea    rdx,[rip+0xdc501]  # __data_end__+0x9774
    movsxd rax,DWORD PTR [rdx+rax*4]
    add    rax,rdx
    jmp    rax
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
    lea    r12,[rsp+0x100]
    mov    rcx,r12
    call allPeds_6d40
    mov    r14,QWORD PTR [rsp+0x108]
    mov    rbp,QWORD PTR [rsp+0x100]
    cmp    r14,rbp
    je L1549d
    movss  xmm9,DWORD PTR [rip+0xdcede]  # loadConfig
    movss  xmm10,DWORD PTR [rip+0xdcdf1]  # loadConfig
    movss  xmm8,DWORD PTR [rip+0xdcf80]  # loadConfig
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L152c8:
    mov    r13d,DWORD PTR [rbp+0x0]
    cmp    ebx,r13d
    je L15490
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x11191b]  # nativeInit
    mov    ecx,r13d
    call   QWORD PTR [rip+0x11190a]  # nativePush64
    call   QWORD PTR [rip+0x1118fc]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L15490
    lea    rcx,[rsp+0x120]
    mov    r9d,0x1
    mov    r8d,r13d
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm6,DWORD PTR [rsp+0x120]
    movss  xmm7,DWORD PTR [rsp+0x128]
    movss  xmm11,DWORD PTR [rsp+0x130]
    movups xmm2,xmm7
    movups xmm0,xmm6
    subss  xmm2,DWORD PTR [rsi+0x8]
    subss  xmm0,DWORD PTR [rsi]
    movups xmm1,xmm11
    subss  xmm1,DWORD PTR [rsi+0x10]
    mulss  xmm2,xmm2
    mulss  xmm0,xmm0
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xdcf43]  # loadConfig
    ja L15490
    movss  xmm0,DWORD PTR [rsp+0x280]
    mulss  xmm0,DWORD PTR [rdi+0x3c]
    movups xmm1,xmm10
    mulss  xmm0,xmm9
    call start_of_game+209728  # fmaxf
    mov    DWORD PTR [rsp+0x28],0x0
    mov    r9d,0x1
    mov    edx,r13d
    cvttss2si r8d,xmm0
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    lea    rcx,[rsp+0x160]
    mov    r9d,0x1
    mov    r8d,ebx
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    subss  xmm7,DWORD PTR [rsp+0x168]
    movups xmm3,xmm11
    subss  xmm6,DWORD PTR [rsp+0x160]
    mov    r9d,0xbb8
    subss  xmm3,DWORD PTR [rsp+0x170]
    lea    rcx,[rsp+0x140]
    mov    r8d,0xbb8
    mov    edx,r13d
    movups xmm2,xmm7
    movups xmm1,xmm6
    call vnorm_2500
    mov    DWORD PTR [rsp+0x38],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm3,DWORD PTR [rsp+0x148]
    mov    DWORD PTR [rsp+0x20],0x41200000
    mov    edx,r13d
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm2,DWORD PTR [rsp+0x140]
    mulss  xmm3,xmm8
    mulss  xmm2,xmm8
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L15490:
    add    rbp,0x4
    cmp    r14,rbp
    jne L152c8
L1549d:
    mov    rcx,r12
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    nop
L154a6:
    movups xmm6,XMMWORD PTR [rsp+0x180]
    movups xmm7,XMMWORD PTR [rsp+0x190]
    movups xmm8,XMMWORD PTR [rsp+0x1a0]
    movups xmm9,XMMWORD PTR [rsp+0x1b0]
    movups xmm10,XMMWORD PTR [rsp+0x1c0]
    movups xmm11,XMMWORD PTR [rsp+0x1d0]
    movups xmm12,XMMWORD PTR [rsp+0x1e0]
    movups xmm13,XMMWORD PTR [rsp+0x1f0]
    movups xmm14,XMMWORD PTR [rsp+0x200]
    add    rsp,0x218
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
L15510:
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L15de0
L15527:
    cmp    DWORD PTR [rdi+0x17c],0x7
    ja L154a6
    mov    eax,DWORD PTR [rdi+0x17c]
    lea    rdx,[rip+0xdc253]  # __data_end__+0x9794
    movsxd rax,DWORD PTR [rdx+rax*4]
    add    rax,rdx
    jmp    rax
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
    lea    r12,[rsp+0x100]
    mov    rcx,r12
    call allPeds_6d40
    mov    r15,QWORD PTR [rsp+0x108]
    mov    r13,QWORD PTR [rsp+0x100]
    cmp    r15,r13
    je L1576d
    movss  xmm10,DWORD PTR [rip+0xdcbaa]  # loadConfig
    movss  xmm11,DWORD PTR [rip+0xdcb21]  # loadConfig
    movss  xmm9,DWORD PTR [rip+0xdccb8]  # loadConfig
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L15598:
    mov    r14d,DWORD PTR [r13+0x0]
    cmp    r14d,ebx
    je L15760
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x11164b]  # nativeInit
    mov    ecx,r14d
    call   QWORD PTR [rip+0x11163a]  # nativePush64
    call   QWORD PTR [rip+0x11162c]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L15760
    lea    rcx,[rsp+0x120]
    mov    r9d,0x1
    mov    r8d,r14d
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm6,DWORD PTR [rsp+0x120]
    movss  xmm7,DWORD PTR [rsp+0x128]
    movss  xmm8,DWORD PTR [rsp+0x130]
    movups xmm2,xmm7
    movups xmm0,xmm6
    subss  xmm2,DWORD PTR [rsi+0x8]
    subss  xmm0,DWORD PTR [rsi]
    movups xmm1,xmm8
    subss  xmm1,DWORD PTR [rsi+0x10]
    mulss  xmm2,xmm2
    mulss  xmm0,xmm0
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xdcc73]  # loadConfig
    ja L15760
    movss  xmm0,DWORD PTR [rsp+0x280]
    mulss  xmm0,DWORD PTR [rdi+0x3c]
    movups xmm1,xmm11
    mulss  xmm0,xmm10
    call start_of_game+209728  # fmaxf
    mov    DWORD PTR [rsp+0x28],0x0
    mov    r9d,0x1
    mov    edx,r14d
    cvttss2si r8d,xmm0
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    lea    rcx,[rsp+0x160]
    mov    r9d,0x1
    mov    r8d,ebx
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    subss  xmm7,DWORD PTR [rsp+0x168]
    movups xmm3,xmm8
    subss  xmm6,DWORD PTR [rsp+0x160]
    mov    r9d,0xbb8
    subss  xmm3,DWORD PTR [rsp+0x170]
    lea    rcx,[rsp+0x140]
    mov    r8d,0xbb8
    mov    edx,r14d
    movups xmm2,xmm7
    movups xmm1,xmm6
    call vnorm_2500
    mov    DWORD PTR [rsp+0x38],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm3,DWORD PTR [rsp+0x148]
    mov    DWORD PTR [rsp+0x20],0x41100000
    mov    edx,r14d
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm2,DWORD PTR [rsp+0x140]
    mulss  xmm3,xmm9
    mulss  xmm2,xmm9
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L15760:
    add    r13,0x4
    cmp    r15,r13
    jne L15598
L1576d:
    mov    rcx,r12
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    movss  xmm1,DWORD PTR [rdi+0x190]
    pxor   xmm0,xmm0
    comiss xmm1,xmm0
    jbe L154a6
    mov    eax,ebp
    sub    eax,DWORD PTR [rip+0x10c946]  # g_lastEmp
    cmp    eax,0x258
    jbe L154a6
    lea    rbx,[rsp+0x160]
    lea    rdx,[rip+0xdbfa8]  # __data_end__+0x9754
    mov    DWORD PTR [rip+0x10c926],ebp  # g_lastEmp
    mov    rcx,rbx
    mov    QWORD PTR [rsp+0xc0],rbx
    lea    r15,[rsp+0x140]
    call L1e90
    lea    rax,[rip+0xdaed0]  # __data_end__+0x86a1
    mov    rcx,r15
    mov    rdx,rax
    mov    QWORD PTR [rsp+0xc8],rax
    call L1e90
    movss  xmm9,DWORD PTR [rip+0xdc8eb]  # loadConfig
    mov    r8,rsi
    mov    rdx,rbx
    mov    rcx,r15
    movss  xmm3,DWORD PTR [rip+0xdcac6]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm9
    movss  DWORD PTR [rsp+0x28],xmm9
    movss  DWORD PTR [rsp+0x20],xmm9
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    DWORD PTR [rsp+0x20],0x1
    mov    edx,0xffffffff
    lea    r9,[rip+0xdbf26]  # __data_end__+0x9762
    lea    r8,[rip+0xdbf2a]  # __data_end__+0x976d
    movabs rcx,0x67c540aa08e4a6f5
    call start_of_game+251488  # void invoke<void, int, char const*, char const*, bool>
    lea    rax,[rsp+0xe0]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xd0],rax
    call allVehicles_6e20
    mov    r13,QWORD PTR [rsp+0xe8]
    mov    rbp,QWORD PTR [rsp+0xe0]
    cmp    r13,rbp
    je L15b0b
    movss  xmm10,DWORD PTR [rip+0xdc8f4]  # loadConfig
    movss  xmm11,DWORD PTR [rip+0xdc817]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xdca2a]  # loadConfig
    xchg   ax,ax
L158a0:
    movabs rcx,0x7239b21a38f536ba
    mov    ebx,DWORD PTR [rbp+0x0]
    mov    edx,ebx
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L15afe
    cmp    DWORD PTR [rip+0x10fc3e],ebx  # g_carried
    je L15afe
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rcx,r12
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm8,DWORD PTR [rsp+0x100]
    movss  xmm7,DWORD PTR [rsp+0x108]
    movss  xmm6,DWORD PTR [rsp+0x110]
    movups xmm0,xmm8
    movups xmm1,xmm7
    subss  xmm0,DWORD PTR [rsi]
    subss  xmm1,DWORD PTR [rsi+0x8]
    movups xmm2,xmm6
    subss  xmm2,DWORD PTR [rsi+0x10]
    call vlen_1bb0
    comiss xmm0,DWORD PTR [rdi+0x190]
    ja L15afe
    movabs rcx,0x2497c4717c8b881e
    call   QWORD PTR [rip+0x1112c7]  # nativeInit
    mov    r14d,ebx
    mov    rcx,r14
    call   QWORD PTR [rip+0x1112b3]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1112ab]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1112a0]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x111295]  # nativePush64
    call   QWORD PTR [rip+0x111287]  # nativeCall
    mov    r8d,0x1
    mov    edx,ebx
    movabs rcx,0x8aba6af54b942b95
    call start_of_game+251824  # void invoke<void, int, bool>
    movabs rcx,0x34e710ff01247c5a
    call   QWORD PTR [rip+0x111270]  # nativeInit
    mov    rcx,r14
    call   QWORD PTR [rip+0x11125f]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x111254]  # nativePush64
    call   QWORD PTR [rip+0x111246]  # nativeCall
    movabs rcx,0xbc2042f090af6ad3
    xor    r8d,r8d
    mov    edx,ebx
    call start_of_game+251824  # void invoke<void, int, bool>
    movabs rcx,0xf4924635a19eb37d
    xor    r8d,r8d
    mov    edx,ebx
    call start_of_game+251824  # void invoke<void, int, bool>
    movabs rcx,0xc45d23baf168aab8
    mov    edx,ebx
    call start_of_game+250368  # float invoke<float, int>
    mulss  xmm0,xmm10
    movups xmm1,xmm11
    call start_of_game+209728  # fmaxf
    mov    edx,ebx
    movabs rcx,0x45f6d8eef34abef1
    movups xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    addss  xmm6,xmm12
    mov    DWORD PTR [rsp+0x50],0x96
    movabs rcx,0x6b7256074ae34680
    mov    DWORD PTR [rsp+0x48],0xff
    mov    DWORD PTR [rsp+0x40],0xdc
    mov    DWORD PTR [rsp+0x38],0xb4
    movss  DWORD PTR [rsp+0x30],xmm6
    movss  DWORD PTR [rsp+0x28],xmm7
    movss  DWORD PTR [rsp+0x20],xmm8
    movss  xmm3,DWORD PTR [rsi+0x10]
    movss  xmm2,DWORD PTR [rsi+0x8]
    movss  xmm1,DWORD PTR [rsi]
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    mov    rbx,QWORD PTR [rsp+0xc0]
    lea    rdx,[rip+0xdadbe]  # __data_end__+0x8827
    mov    DWORD PTR [rsp+0x124],0x0
    mov    DWORD PTR [rsp+0x12c],0x0
    mov    DWORD PTR [rsp+0x134],0x0
    mov    rcx,rbx
    movss  DWORD PTR [rsp+0x120],xmm8
    movss  DWORD PTR [rsp+0x128],xmm7
    movss  DWORD PTR [rsp+0x130],xmm6
    call L1e90
    mov    rdx,QWORD PTR [rsp+0xc8]
    mov    rcx,r15
    call L1e90
    movss  DWORD PTR [rsp+0x30],xmm9
    mov    rdx,rbx
    mov    rcx,r15
    movss  xmm3,DWORD PTR [rip+0xdc5d9]  # loadConfig
    movss  DWORD PTR [rsp+0x28],xmm9
    lea    r8,[rsp+0x120]
    movss  DWORD PTR [rsp+0x20],xmm9
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L15afe:
    add    rbp,0x4
    cmp    r13,rbp
    jne L158a0
L15b0b:
    mov    rcx,QWORD PTR [rsp+0xd0]
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    jmp L154a6
    nop    DWORD PTR [rax]
    mov    eax,ebp
    sub    eax,DWORD PTR [rip+0x10c5bc]  # g_lastChain
    cmp    eax,0x59
    jbe L154a6
    lea    rax,[rsp+0x120]
    mov    DWORD PTR [rip+0x10c5a5],ebp  # g_lastChain
    movabs r14,0x7239b21a38f536ba
    movabs r15,0x3317dedb88c95038
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xd0],rax
    call allPeds_6d40
    mov    r13,QWORD PTR [rsp+0x128]
    mov    rbp,QWORD PTR [rsp+0x120]
    mov    DWORD PTR [rsp+0xc0],0x0
    cmp    r13,rbp
    je L15b0b
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L15b88:
    mov    r12d,DWORD PTR [rbp+0x0]
    cmp    ebx,r12d
    je L15c28
    cmp    DWORD PTR [rsp+0x270],r12d
    je L15c28
    mov    edx,r12d
    mov    rcx,r14
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L15c28
    mov    r8d,0x1
    mov    edx,r12d
    mov    rcx,r15
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L15c28
    lea    rcx,[rsp+0x140]
    mov    r9d,0x1
    mov    r8d,r12d
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rsp+0x140]
    subss  xmm0,DWORD PTR [rsi]
    movss  xmm2,DWORD PTR [rsp+0x150]
    subss  xmm2,DWORD PTR [rsi+0x10]
    movss  xmm1,DWORD PTR [rsp+0x148]
    subss  xmm1,DWORD PTR [rsi+0x8]
    call vlen_1bb0
    comiss xmm0,DWORD PTR [rdi+0x180]
    jbe L16610
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L15c28:
    add    rbp,0x4
    cmp    r13,rbp
    jne L15b88
    jmp L15b0b
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
    mov    eax,DWORD PTR [rdi+0x50]
    mov    edx,ebp
    mov    ecx,0xfa
    sub    edx,DWORD PTR [rip+0x10c490]  # g_lastEffectExpl
    test   eax,eax
    cmovle eax,ecx
    cmp    edx,eax
    jb L154a6
    mov    edi,DWORD PTR [rdi+0x48]
    mov    eax,0x5
    movss  xmm6,DWORD PTR [rsi+0x10]
    mov    DWORD PTR [rip+0x10c470],ebp  # g_lastEffectExpl
    movss  xmm7,DWORD PTR [rsi+0x8]
    movss  xmm8,DWORD PTR [rsi]
    movabs rcx,0x172aa1b624fa1013
    test   edi,edi
    cmovs  edi,eax
    call   QWORD PTR [rip+0x110f71]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x110f61]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x110f56]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x110f4c]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x110f42]  # nativePush64
    movsxd rcx,edi
    call   QWORD PTR [rip+0x110f39]  # nativePush64
    mov    ecx,0x3f800000
    call   QWORD PTR [rip+0x110f2e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x110f23]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x110f1b]  # nativePush64
    mov    ecx,0x3ecccccd
    call   QWORD PTR [rip+0x110f10]  # nativePush64
    call   QWORD PTR [rip+0x110f02]  # nativeCall
    jmp L154a6
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
    movzx  eax,BYTE PTR [rdi+0x198]
    mov    BYTE PTR [rip+0x10f70b],al  # g_freezePermanent
L15d05:
    lea    r15,[rsp+0x140]
    movabs r14,0x7239b21a38f536ba
    mov    rcx,r15
    call allPeds_6d40
    mov    r13,QWORD PTR [rsp+0x148]
    mov    rdi,QWORD PTR [rsp+0x140]
    movss  xmm6,DWORD PTR [rip+0xdc5d1]  # loadConfig
    cmp    r13,rdi
    jne L15d51
    jmp L15dd0
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L15d48:
    add    rdi,0x4
    cmp    r13,rdi
    je L15dd0
L15d51:
    mov    r12d,DWORD PTR [rdi]
    cmp    ebx,r12d
    je L15d48
    mov    edx,r12d
    mov    rcx,r14
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L15d48
    lea    rcx,[rsp+0x160]
    mov    r9d,0x1
    mov    r8d,r12d
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rsp+0x160]
    subss  xmm0,DWORD PTR [rsi]
    movss  xmm2,DWORD PTR [rsp+0x170]
    subss  xmm2,DWORD PTR [rsi+0x10]
    movss  xmm1,DWORD PTR [rsp+0x168]
    subss  xmm1,DWORD PTR [rsi+0x8]
    call vlen_1bb0
    comiss xmm6,xmm0
    jbe L15d48
    mov    r8d,ebp
    mov    edx,0x1
    mov    ecx,r12d
    call freezeEntity_aa20
    jmp L15d48
L15dd0:
    mov    rcx,r15
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    jmp L154a6
    nop    DWORD PTR [rax]
L15de0:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x6ac7003fa6e5575e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L15527
    movss  xmm1,DWORD PTR [rip+0xdc4f6]  # loadConfig
    movss  xmm0,DWORD PTR [rdi+0x40]
    call start_of_game+209728  # fmaxf
    movss  xmm6,DWORD PTR [rsi+0x10]
    movss  xmm8,DWORD PTR [rsi+0x8]
    movabs rcx,0x2274bc1c4885e333
    movss  xmm7,DWORD PTR [rdi+0x188]
    movss  xmm9,DWORD PTR [rsi]
    mov    r12d,DWORD PTR [rsp+0x270]
    mulss  xmm7,xmm0
    mulss  xmm7,DWORD PTR [rsp+0x280]
    call   QWORD PTR [rip+0x110db3]  # nativeInit
    mov    ecx,r12d
    call   QWORD PTR [rip+0x110da2]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x110d97]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x110d8c]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x110d82]  # nativePush64
    call   QWORD PTR [rip+0x110d74]  # nativeCall
    cmp    BYTE PTR [rdi+0x18e],0x0
    movss  xmm11,DWORD PTR [rax]
    movss  xmm3,DWORD PTR [rax+0x8]
    movss  xmm10,DWORD PTR [rax+0x10]
    je L16b80
    cmp    BYTE PTR [rdi+0x18c],0x0
    jne L16cbe
L15ea6:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs r12,0xeef059fad016d209
    mov    rcx,r12
    call start_of_game+250368  # float invoke<float, int>
    movss  xmm1,DWORD PTR [rip+0xdc371]  # loadConfig
    subss  xmm0,xmm7
    call start_of_game+209728  # fmaxf
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0xb77d05ac8c78aadb
    movups xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0xc45d23baf168aab8
    call start_of_game+250368  # float invoke<float, int>
    movss  xmm1,DWORD PTR [rip+0xdc1a5]  # loadConfig
    subss  xmm0,xmm7
    call start_of_game+209728  # fmaxf
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x45f6d8eef34abef1
    movups xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm2,DWORD PTR [rip+0xdc203]  # loadConfig
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x70db57649fa8d0d8
    call start_of_game+251936  # void invoke<void, int, float>
    mov    edx,DWORD PTR [rsp+0x270]
    mov    rcx,r12
    call start_of_game+250480  # int invoke<int, int>
    pxor   xmm0,xmm0
    movss  xmm13,DWORD PTR [rip+0xdc1f9]  # loadConfig
    movss  xmm1,DWORD PTR [rip+0xdc2cd]  # loadConfig
    cvtsi2ss xmm0,eax
    mulss  xmm7,xmm13
    subss  xmm0,xmm7
    call start_of_game+209728  # fmaxf
    mov    DWORD PTR [rsp+0x20],0x0
    mov    edx,DWORD PTR [rsp+0x270]
    xor    r9d,r9d
    movabs rcx,0x6b76dc1f3ae6e6a3
    cvttss2si r8d,xmm0
    call start_of_game+253664  # void invoke<void, int, int, int, int>
    mov    eax,ebp
    sub    eax,DWORD PTR [rip+0x10c131]  # g_lastStruct
    cmp    eax,0x1a4
    jbe L15527
    mov    DWORD PTR [rip+0x10c120],ebp  # g_lastStruct
    call start_of_game+249112  # rand
    movabs rcx,0x9e5b5e4d2ccd2259
    cdq
    shr    edx,0x1d
    lea    r8d,[rax+rdx*1]
    and    r8d,0x7
    sub    r8d,edx
    mov    edx,DWORD PTR [rsp+0x270]
    call start_of_game+252672  # void invoke<void, int, int>
    call start_of_game+249112  # rand
    mov    r13d,DWORD PTR [rsp+0x270]
    movabs rcx,0xec6a202ee4960385
    mov    r12d,eax
    call   QWORD PTR [rip+0x110bfa]  # nativeInit
    mov    ecx,r13d
    call   QWORD PTR [rip+0x110be9]  # nativePush64
    movsxd rax,r12d
    mov    edx,r12d
    mov    ecx,r12d
    imul   rax,rax,0x2aaaaaab
    sar    edx,0x1f
    shr    rax,0x20
    sub    eax,edx
    lea    eax,[rax+rax*2]
    add    eax,eax
    sub    ecx,eax
    call   QWORD PTR [rip+0x110bc3]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x110bb8]  # nativePush64
    mov    ecx,0x447a0000
    call   QWORD PTR [rip+0x110bad]  # nativePush64
    call   QWORD PTR [rip+0x110b9f]  # nativeCall
    call start_of_game+249112  # rand
    imul   eax,eax,0xaaaaaaab
    add    eax,0x2aaaaaaa
    cmp    eax,0x55555554
    jbe L170b3
L1606c:
    mov    edx,DWORD PTR [rsp+0x270]
    mov    r8d,0x1
    movabs rcx,0x8aba6af54b942b95
    call start_of_game+251824  # void invoke<void, int, bool>
    mov    r12d,DWORD PTR [rsp+0x270]
    movabs rcx,0x2497c4717c8b881e
    call   QWORD PTR [rip+0x110b60]  # nativeInit
    mov    ecx,r12d
    call   QWORD PTR [rip+0x110b4f]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x110b47]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x110b3c]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x110b31]  # nativePush64
    call   QWORD PTR [rip+0x110b23]  # nativeCall
    jmp L15527
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
    mov    edx,DWORD PTR [rsp+0x270]
    test   edx,edx
    je L154a6
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L154a6
    lea    r12,[rsp+0x270]
    lea    rcx,[rip+0x10bf93]  # g_meltHeat
    mov    rdx,r12
    call start_of_game+882976  # std::__detail::_Map_base<int, std::pair<int const, float>, std::
    mov    edx,DWORD PTR [rsp+0x270]
    movss  xmm0,DWORD PTR [rsp+0x280]
    movabs rcx,0x524ac5ecea15343e
    mulss  xmm0,DWORD PTR [rip+0xdbffd]  # loadConfig
    mov    rbx,rax
    addss  xmm0,DWORD PTR [rax]
    movss  DWORD PTR [rax],xmm0
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L16e6c
L1614f:
    mov    eax,DWORD PTR [rdi+0x19c]
    movss  xmm6,DWORD PTR [rbx]
    movss  xmm0,DWORD PTR [rip+0xdc193]  # loadConfig
    test   eax,eax
    jle L1616d
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,eax
L1616d:
    divss  xmm6,xmm0
    pxor   xmm0,xmm0
    comiss xmm0,xmm6
    ja L16d06
    movss  xmm7,DWORD PTR [rip+0xdbf26]  # loadConfig
    comiss xmm6,xmm7
    ja L16f29
    subss  xmm7,xmm6
    mulss  xmm7,DWORD PTR [rip+0xdc165]  # loadConfig
    movss  xmm0,DWORD PTR [rip+0xdc125]  # loadConfig
    addss  xmm7,DWORD PTR [rip+0xdc079]  # loadConfig
    mulss  xmm0,xmm6
    addss  xmm0,DWORD PTR [rip+0xdc075]  # loadConfig
    cvttss2si eax,xmm7
L161bb:
    mulss  xmm0,DWORD PTR [rdi+0x1a8]
    mov    DWORD PTR [rsp+0x78],eax
    mov    edx,0x1c
    movabs rcx,0x28477ec23d892089
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    DWORD PTR [rsp+0x88],0xbe
    mov    DWORD PTR [rsp+0x80],0x14
    mov    DWORD PTR [rsp+0x70],0xff
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    movss  xmm0,DWORD PTR [rsi+0x10]
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  xmm3,DWORD PTR [rsi+0x8]
    movss  xmm2,DWORD PTR [rsi]
    call L1580
    mov    eax,ebp
    sub    eax,DWORD PTR [rip+0x10bdfe]  # g_lastMeltTick
    cmp    eax,0x3c
    jbe L167b0
    movss  xmm3,DWORD PTR [rip+0xdbf8d]  # loadConfig
    mulss  xmm3,DWORD PTR [rdi+0x1a8]
    lea    r14,[rsp+0x160]
    lea    rdx,[rip+0xda571]  # __data_end__+0x8827
    mov    rcx,r14
    mov    DWORD PTR [rip+0x10bdcd],ebp  # g_lastMeltTick
    lea    r15,[rsp+0x140]
    mov    QWORD PTR [rsp+0xc0],r14
    movups xmm7,xmm3
    call L1e90
    lea    rax,[rip+0xda3c3]  # __data_end__+0x86a1
    mov    rcx,r15
    mov    rdx,rax
    mov    QWORD PTR [rsp+0xc8],rax
    call L1e90
    movups xmm3,xmm7
    mov    r8,rsi
    mov    rdx,r14
    mov    rcx,r15
    movss  xmm0,DWORD PTR [rip+0xdbdd3]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    eax,ebp
    sub    eax,DWORD PTR [rip+0x10bd48]  # g_lastScorch
    cmp    eax,0x15e
    ja L170f7
L1633f:
    movss  xmm7,DWORD PTR [rip+0xdbde1]  # loadConfig
    mov    r15d,0x2
    movss  xmm11,DWORD PTR [rip+0xdbf5a]  # loadConfig
    lea    r14,[rsp+0xdc]
    movss  xmm10,DWORD PTR [rip+0xdbf9d]  # loadConfig
    lea    r13,[rsp+0xd8]
L1636f:
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    mov    r8,r13
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x342da7f3
    sar    ecx,0x1f
    sar    rdx,0x27
    sub    edx,ecx
    imul   edx,edx,0x274
    sub    eax,edx
    mov    rdx,r14
    cvtsi2ss xmm0,eax
    divss  xmm0,xmm7
    call start_of_game+210928  # sincosf
    movss  xmm0,DWORD PTR [rsi+0x10]
    movss  xmm8,DWORD PTR [rsp+0xd8]
    movss  xmm9,DWORD PTR [rsp+0xdc]
    subss  xmm0,xmm11
    movups xmm12,xmm0
    call start_of_game+249112  # rand
    pxor   xmm3,xmm3
    movss  xmm2,DWORD PTR [rsi+0x8]
    movss  xmm1,DWORD PTR [rsi]
    mov    edx,eax
    cdqe
    movups xmm0,xmm12
    mov    DWORD PTR [rsp+0x50],0xc8
    imul   rax,rax,0x66666667
    mov    ecx,edx
    mov    DWORD PTR [rsp+0x48],0x14
    mulss  xmm9,xmm10
    sar    ecx,0x1f
    mov    DWORD PTR [rsp+0x40],0x78
    mulss  xmm8,xmm10
    mov    DWORD PTR [rsp+0x38],0xff
    sar    rax,0x24
    sub    eax,ecx
    movabs rcx,0x6b7256074ae34680
    lea    eax,[rax+rax*4]
    shl    eax,0x3
    addss  xmm9,xmm2
    sub    edx,eax
    addss  xmm8,xmm1
    cvtsi2ss xmm3,edx
    movss  DWORD PTR [rsp+0x28],xmm9
    movss  DWORD PTR [rsp+0x20],xmm8
    divss  xmm3,xmm7
    subss  xmm0,xmm3
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  xmm3,DWORD PTR [rsi+0x10]
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    cmp    r15d,0x1
    je L167b0
    mov    r15d,0x1
    jmp L1636f
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
    mov    edx,DWORD PTR [rsp+0x270]
    test   edx,edx
    je L154a6
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L154a6
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x28d3fed7190d3a0b
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L154a6
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0xf6a9d9708f6f23df
    call start_of_game+251440  # void invoke<void, int>
    jmp L154a6
    nop
    movzx  eax,BYTE PTR [rdi+0x198]
    mov    edx,DWORD PTR [rsp+0x270]
    mov    BYTE PTR [rip+0x10ef1c],al  # g_freezePermanent
    test   edx,edx
    je L15d05
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L15d05
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x524ac5ecea15343e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L16e38
    cmp    BYTE PTR [rdi+0x199],0x0
    mov    r12d,DWORD PTR [rsp+0x270]
    je L16d1c
    movabs rcx,0xd75960f6bd9ea49c
    mov    DWORD PTR [rsp+0x160],0x0
    call   QWORD PTR [rip+0x11069f]  # nativeInit
    mov    ecx,r12d
    call   QWORD PTR [rip+0x11068e]  # nativePush64
    lea    rcx,[rsp+0x160]
    call   QWORD PTR [rip+0x110680]  # nativePush64
    call   QWORD PTR [rip+0x110672]  # nativeCall
    mov    edx,DWORD PTR [rsp+0x160]
    cmp    edx,0x5c01
    sete   al
    cmp    edx,0xca72
    sete   cl
    or     eax,ecx
    cmp    edx,0x9000
    sete   cl
    or     eax,ecx
    cmp    edx,0xf9bb
    sete   cl
    or     eax,ecx
    cmp    edx,0x3779
    sete   cl
    or     al,cl
    jne L165c8
    cmp    edx,0xcc4d
    jne L1726e
L165c8:
    mov    DWORD PTR [rsp+0x38],0x0
    mov    edx,DWORD PTR [rsp+0x270]
    mov    r9d,0xfa0
    mov    r8d,0xfa0
    mov    DWORD PTR [rsp+0x30],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    jmp L15d05
    nop
L16610:
    lea    rcx,[rsp+0x160]
    mov    edx,r12d
    call headPos_2470
    mov    DWORD PTR [rsp+0xc8],0x3
    movss  xmm10,DWORD PTR [rsp+0x170]
    movss  xmm6,DWORD PTR [rip+0xdbadb]  # loadConfig
    movss  xmm7,DWORD PTR [rip+0xdbae3]  # loadConfig
    movss  xmm8,DWORD PTR [rsp+0x168]
    movss  xmm9,DWORD PTR [rsp+0x160]
    movss  xmm11,DWORD PTR [rip+0xdbb1e]  # loadConfig
L16662:
    call start_of_game+249112  # rand
    pxor   xmm1,xmm1
    mov    DWORD PTR [rsp+0x50],0xdc
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    sar    rdx,0x25
    sub    edx,ecx
    movabs rcx,0x6b7256074ae34680
    imul   edx,edx,0x64
    sub    eax,edx
    cvtsi2ss xmm1,eax
    mov    eax,DWORD PTR [rdi+0x2c]
    mov    DWORD PTR [rsp+0x48],eax
    mov    eax,DWORD PTR [rdi+0x28]
    divss  xmm1,xmm7
    mov    DWORD PTR [rsp+0x40],eax
    mov    eax,DWORD PTR [rdi+0x24]
    mov    DWORD PTR [rsp+0x38],eax
    subss  xmm1,xmm6
    mulss  xmm1,xmm11
    movups xmm0,xmm1
    addss  xmm0,xmm10
    movss  DWORD PTR [rsp+0x30],xmm0
    movups xmm0,xmm1
    addss  xmm1,xmm9
    addss  xmm0,xmm8
    movss  DWORD PTR [rsp+0x20],xmm1
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm3,DWORD PTR [rsi+0x10]
    movss  xmm2,DWORD PTR [rsi+0x8]
    movss  xmm1,DWORD PTR [rsi]
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    sub    DWORD PTR [rsp+0xc8],0x1
    jne L16662
    mulss  xmm6,DWORD PTR [rdi+0x3c]
    movss  xmm1,DWORD PTR [rip+0xdb99a]  # loadConfig
    mulss  xmm6,DWORD PTR [rsp+0x280]
    movups xmm0,xmm6
    call start_of_game+209728  # fmaxf
    mov    DWORD PTR [rsp+0x28],0x0
    mov    r9d,0x1
    mov    edx,r12d
    cvttss2si r8d,xmm0
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    mov    DWORD PTR [rsp+0x38],0x0
    mov    r9d,0x384
    mov    edx,r12d
    mov    r8d,0x384
    mov    DWORD PTR [rsp+0x30],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    add    DWORD PTR [rsp+0xc0],0x1
    mov    eax,DWORD PTR [rsp+0xc0]
    cmp    DWORD PTR [rdi+0x184],eax
    jg L15c28
    jmp L15b0b
    xchg   ax,ax
L167b0:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x524ac5ecea15343e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L16d31
    mov    eax,ebp
    sub    eax,DWORD PTR [rip+0x10b8aa]  # g_lastMeltSmoke
    cmp    eax,0x78
    ja L16f95
L167df:
    cmp    BYTE PTR [rdi+0x1ac],0x0
    movss  xmm1,DWORD PTR [rbx]
    movss  xmm7,DWORD PTR [rip+0xdb8ba]  # loadConfig
    je L1680f
    mov    eax,DWORD PTR [rdi+0x1a0]
    test   eax,eax
    js L1680f
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,eax
    comiss xmm1,xmm0
    jae L17207
L1680f:
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,DWORD PTR [rdi+0x19c]
    mulss  xmm0,DWORD PTR [rip+0xdb959]  # loadConfig
    comiss xmm1,xmm0
    ja L16f3e
L1682c:
    comiss xmm6,xmm7
    jb L154a6
    lea    rax,[rsp+0x120]
    mov    r9d,0x1
    mov    r8d,DWORD PTR [rsp+0x270]
    movabs rdx,0x3fef770d40960d5a
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xd0],rax
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    cmp    BYTE PTR [rdi+0x1a4],0x0
    je L171d0
    movss  xmm11,DWORD PTR [rsp+0x130]
    mov    ebx,0xa
    movss  xmm10,DWORD PTR [rsp+0x128]
    lea    r14,[rsp+0xdc]
    movss  xmm7,DWORD PTR [rip+0xdb88d]  # loadConfig
    movss  xmm9,DWORD PTR [rsp+0x120]
    lea    r13,[rsp+0xd8]
    movabs rsi,0x6b7256074ae34680
    movss  xmm13,DWORD PTR [rip+0xdb89c]  # loadConfig
    movss  xmm14,DWORD PTR [rip+0xdb8df]  # loadConfig
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L168d0:
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    mov    r8,r13
    pxor   xmm12,xmm12
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x342da7f3
    sar    ecx,0x1f
    sar    rdx,0x27
    sub    edx,ecx
    imul   edx,edx,0x274
    sub    eax,edx
    mov    rdx,r14
    cvtsi2ss xmm0,eax
    divss  xmm0,xmm7
    call start_of_game+210928  # sincosf
    movss  xmm6,DWORD PTR [rsp+0xd8]
    movss  xmm8,DWORD PTR [rsp+0xdc]
    call start_of_game+249112  # rand
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    sar    rdx,0x25
    sub    edx,ecx
    imul   edx,edx,0x64
    sub    eax,edx
    cvtsi2ss xmm12,eax
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    movups xmm1,xmm11
    movups xmm3,xmm11
    movsxd rdx,eax
    mov    ecx,eax
    addss  xmm1,xmm13
    mov    DWORD PTR [rsp+0x50],0x96
    imul   rdx,rdx,0xffffffff88888889
    sar    ecx,0x1f
    mov    DWORD PTR [rsp+0x48],0x50
    addss  xmm3,xmm14
    divss  xmm12,xmm7
    mov    DWORD PTR [rsp+0x40],0x50
    movups xmm2,xmm10
    mov    DWORD PTR [rsp+0x38],0x50
    shr    rdx,0x20
    add    edx,eax
    sar    edx,0x6
    sub    edx,ecx
    mov    rcx,rsi
    imul   edx,edx,0x78
    sub    eax,edx
    cvtsi2ss xmm0,eax
    divss  xmm0,xmm7
    mulss  xmm8,xmm12
    mulss  xmm6,xmm12
    addss  xmm8,xmm10
    addss  xmm6,xmm9
    movss  DWORD PTR [rsp+0x28],xmm8
    movss  DWORD PTR [rsp+0x20],xmm6
    addss  xmm0,xmm1
    movups xmm1,xmm9
    movss  DWORD PTR [rsp+0x30],xmm0
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    sub    ebx,0x1
    jne L168d0
    lea    rsi,[rsp+0x160]
    lea    rdx,[rip+0xdad41]  # __data_end__+0x9740
    mov    rcx,rsi
    lea    r15,[rsp+0x140]
    lea    rbx,[rip+0xd9c90]  # __data_end__+0x86a1
    mov    QWORD PTR [rsp+0xc0],rsi
    call L1e90
    mov    rdx,rbx
    mov    rcx,r15
    call L1e90
    mov    DWORD PTR [rsp+0x30],0x3e4ccccd
    mov    rdx,rsi
    mov    rcx,r15
    mov    rdi,QWORD PTR [rsp+0xd0]
    mov    DWORD PTR [rsp+0x28],0x3e6147ae
    movss  xmm3,DWORD PTR [rip+0xdb7b1]  # loadConfig
    mov    DWORD PTR [rsp+0x20],0x3e800000
    mov    r8,rdi
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rip+0xda3cf]  # __data_end__+0x8e45
    mov    rcx,rsi
    call L1e90
    mov    rdx,rbx
    mov    rcx,r15
    call L1e90
    movss  xmm0,DWORD PTR [rip+0xdb647]  # loadConfig
    mov    r8,rdi
    mov    rdx,rsi
    mov    rcx,r15
    movss  xmm3,DWORD PTR [rip+0xdb78a]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    DWORD PTR [rsp+0x20],0x0
    xor    r9d,r9d
    xor    r8d,r8d
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x6b76dc1f3ae6e6a3
    call start_of_game+253664  # void invoke<void, int, int, int, int>
    movabs rcx,0xae3cbe5bf394c9c9
    call   QWORD PTR [rip+0x110103]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x1100f2]  # nativePush64
    call   QWORD PTR [rip+0x1100e4]  # nativeCall
L16b0c:
    cmp    QWORD PTR [rip+0x10b5a4],0x0  # g_meltHeat+0x18
    mov    ecx,DWORD PTR [rsp+0x270]
    jne L17167
    mov    rax,QWORD PTR [rip+0x10b588]  # g_meltHeat+0x10
    lea    r8,[rip+0x10b581]  # g_meltHeat+0x10
    test   rax,rax
    jne L16b52
    jmp L154a6
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L16b40:
    mov    rdx,QWORD PTR [rax]
    mov    r8,rax
    test   rdx,rdx
    je L154a6
    mov    rax,rdx
L16b52:
    cmp    ecx,DWORD PTR [rax+0x8]
    jne L16b40
    mov    r9,QWORD PTR [r8]
    xor    edx,edx
    movsxd rax,DWORD PTR [r9+0x8]
    div    QWORD PTR [rip+0x10b541]  # g_meltHeat+0x8
    mov    rsi,rdx
L16b6a:
    mov    rdx,rsi
    lea    rcx,[rip+0x10b52c]  # g_meltHeat
    call start_of_game+660240  # std::_Hashtable<int, std::pair<int const, float>, std::allocator
    jmp L154a6
    xchg   ax,ax
L16b80:
    mov    edx,DWORD PTR [rsp+0x270]
    pxor   xmm8,xmm8
    movabs rcx,0xeef059fad016d209
    movss  DWORD PTR [rsp+0xc0],xmm3
    call start_of_game+250480  # int invoke<int, int>
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0xc45d23baf168aab8
    cvtsi2ss xmm8,eax
    call start_of_game+250368  # float invoke<float, int>
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x45f6d8eef34abef1
    subss  xmm0,xmm7
    movups xmm2,xmm0
    movups xmm9,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm0,DWORD PTR [rip+0xdb644]  # loadConfig
    pxor   xmm1,xmm1
    mulss  xmm0,xmm7
    subss  xmm8,xmm0
    movups xmm0,xmm8
    call start_of_game+209728  # fmaxf
    mov    DWORD PTR [rsp+0x20],0x0
    mov    edx,DWORD PTR [rsp+0x270]
    xor    r9d,r9d
    movabs rcx,0x6b76dc1f3ae6e6a3
    cvttss2si r8d,xmm0
    call start_of_game+253664  # void invoke<void, int, int, int, int>
    cmp    BYTE PTR [rdi+0x18c],0x0
    movss  xmm3,DWORD PTR [rsp+0xc0]
    jne L16ee1
L16c3a:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x28d3fed7190d3a0b
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L16c79
    cmp    DWORD PTR [rdi+0x17c],0x2
    je L16c63
    cmp    BYTE PTR [rdi+0x54],0x0
    je L16c79
L16c63:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0xf6a9d9708f6f23df
    call start_of_game+251440  # void invoke<void, int>
L16c79:
    cmp    BYTE PTR [rdi+0x18d],0x0
    je L15527
    pxor   xmm0,xmm0
    comiss xmm0,xmm9
    jae L16c9a
    comiss xmm0,xmm8
    jb L15527
L16c9a:
    mov    edx,DWORD PTR [rsp+0x270]
    xor    r9d,r9d
    mov    r8d,0x1
    movabs rcx,0xba71116adf5b514c
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    jmp L15527
L16cbe:
    movss  xmm0,DWORD PTR [rip+0xdb4f6]  # loadConfig
    mov    DWORD PTR [rsp+0x38],0x1
    movups xmm2,xmm11
    movabs rcx,0xa1dd317ea8fd4f29
    mov    DWORD PTR [rsp+0x30],0x43200000
    mov    edx,DWORD PTR [rsp+0x270]
    mulss  xmm0,xmm7
    movss  DWORD PTR [rsp+0x20],xmm10
    movss  DWORD PTR [rsp+0x28],xmm0
    call start_of_game+252304  # void invoke<void, int, float, float, float, float, float, bool>
    jmp L15ea6
L16d06:
    movss  xmm0,DWORD PTR [rip+0xdb51e]  # loadConfig
    mov    eax,0xaa
    pxor   xmm6,xmm6
    jmp L161bb
L16d1c:
    mov    r8d,ebp
    mov    edx,0x1
    mov    ecx,r12d
    call freezeEntity_aa20
    jmp L15d05
L16d31:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x6ac7003fa6e5575e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L154a6
    cmp    BYTE PTR [rdi+0x1ac],0x0
    movss  xmm1,DWORD PTR [rbx]
    je L16d7b
    mov    eax,DWORD PTR [rdi+0x1a0]
    test   eax,eax
    jle L16d7b
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,eax
    addss  xmm0,xmm0
    comiss xmm1,xmm0
    ja L17343
L16d7b:
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,DWORD PTR [rdi+0x19c]
    mulss  xmm0,DWORD PTR [rip+0xdb389]  # loadConfig
    comiss xmm1,xmm0
    jbe L154a6
    mov    eax,ebp
    sub    eax,DWORD PTR [rip+0x10b33c]  # g_lastStruct
    cmp    eax,0x1f4
    jbe L154a6
    mov    DWORD PTR [rip+0x10b32b],ebp  # g_lastStruct
    call start_of_game+249112  # rand
    mov    ecx,0x8
    cdq
    idiv   ecx
    movabs rcx,0x9e5b5e4d2ccd2259
    mov    r8d,edx
    mov    edx,DWORD PTR [rsp+0x270]
    call start_of_game+252672  # void invoke<void, int, int>
    call start_of_game+249112  # rand
    mov    esi,DWORD PTR [rsp+0x270]
    movabs rcx,0xec6a202ee4960385
    mov    ebx,eax
    call   QWORD PTR [rip+0x10fe0b]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x10fdfb]  # nativePush64
    mov    eax,ebx
    mov    r8d,0x6
    cdq
    idiv   r8d
    mov    rcx,rdx
    call   QWORD PTR [rip+0x10fde6]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10fddb]  # nativePush64
    mov    ecx,0x447a0000
    call   QWORD PTR [rip+0x10fdd0]  # nativePush64
    call   QWORD PTR [rip+0x10fdc2]  # nativeCall
    jmp L154a6
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L16e38:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x6ac7003fa6e5575e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L15d05
    mov    ecx,DWORD PTR [rsp+0x270]
    mov    r8d,ebp
    xor    edx,edx
    call freezeEntity_aa20
    jmp L15d05
L16e6c:
    mov    edx,DWORD PTR [rsp+0x270]
    mov    r8d,0x1
    movabs rcx,0x3317dedb88c95038
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L1614f
    movss  xmm0,DWORD PTR [rsp+0x280]
    mulss  xmm0,DWORD PTR [rdi+0x3c]
    movss  xmm1,DWORD PTR [rip+0xdb206]  # loadConfig
    call start_of_game+209728  # fmaxf
    mov    DWORD PTR [rsp+0x28],0x0
    mov    edx,DWORD PTR [rsp+0x270]
    mov    r9d,0x1
    cvttss2si r8d,xmm0
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    jmp L1614f
L16ee1:
    movss  xmm6,DWORD PTR [rip+0xdb22f]  # loadConfig
    mov    DWORD PTR [rsp+0x38],0x1
    movups xmm2,xmm11
    movabs rcx,0xa1dd317ea8fd4f29
    mov    DWORD PTR [rsp+0x30],0x42f00000
    mov    edx,DWORD PTR [rsp+0x270]
    mulss  xmm7,xmm6
    movss  DWORD PTR [rsp+0x20],xmm10
    movss  DWORD PTR [rsp+0x28],xmm7
    call start_of_game+252304  # void invoke<void, int, float, float, float, float, float, bool>
    jmp L16c3a
L16f29:
    movss  xmm0,DWORD PTR [rip+0xdb3c7]  # loadConfig
    mov    eax,0x1e
    movups xmm6,xmm7
    jmp L161bb
L16f3e:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x47e4e977581c5b55
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L1682c
    xor    ecx,ecx
    mov    edx,DWORD PTR [rsp+0x270]
    mov    r9d,0xfa0
    mov    r8d,0xfa0
    mov    DWORD PTR [rsp+0x38],ecx
    mov    DWORD PTR [rsp+0x30],ecx
    mov    DWORD PTR [rsp+0x28],ecx
    mov    DWORD PTR [rsp+0x20],ecx
    movabs rcx,0xae99fb955581844a
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    jmp L1682c
L16f95:
    mov    r8d,DWORD PTR [rsp+0x270]
    mov    r9d,0x1
    lea    rcx,[rsp+0x100]
    movabs rdx,0x3fef770d40960d5a
    mov    DWORD PTR [rip+0x10b0c5],ebp  # g_lastMeltSmoke
    lea    r15,[rsp+0x140]
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rip+0xdb1ec]  # loadConfig
    movss  xmm1,DWORD PTR [rsp+0x100]
    lea    rax,[rsp+0x160]
    addss  xmm0,DWORD PTR [rsp+0x110]
    lea    rdx,[rip+0xda74f]  # __data_end__+0x9740
    mov    rcx,rax
    mov    rsi,rax
    movss  xmm14,DWORD PTR [rip+0xdb1a8]  # loadConfig
    movss  DWORD PTR [rsp+0x120],xmm1
    movss  xmm1,DWORD PTR [rsp+0x108]
    mov    DWORD PTR [rsp+0x124],0x0
    addss  xmm14,xmm6
    mov    QWORD PTR [rsp+0xc0],rax
    mulss  xmm14,DWORD PTR [rip+0xdb0fd]  # loadConfig
    mov    DWORD PTR [rsp+0x12c],0x0
    mov    DWORD PTR [rsp+0x134],0x0
    movss  DWORD PTR [rsp+0x128],xmm1
    movss  DWORD PTR [rsp+0x130],xmm0
    call L1e90
    lea    rdx,[rip+0xd963a]  # __data_end__+0x86a1
    mov    rcx,r15
    call L1e90
    mov    DWORD PTR [rsp+0x30],0x3e2e147b
    movups xmm3,xmm14
    mov    rdx,rsi
    mov    rcx,r15
    mov    DWORD PTR [rsp+0x28],0x3e3851ec
    lea    r8,[rsp+0x120]
    mov    DWORD PTR [rsp+0x20],0x3e4ccccd
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L167df
L170b3:
    call start_of_game+249112  # rand
    xor    r9d,r9d
    movabs rcx,0xd4d4f6a4ab575a33
    movsxd rdx,eax
    mov    r8,rdx
    imul   rdx,rdx,0x2aaaaaab
    mov    eax,r8d
    sar    eax,0x1f
    shr    rdx,0x20
    sub    edx,eax
    lea    eax,[rdx+rdx*2]
    mov    edx,DWORD PTR [rsp+0x270]
    add    eax,eax
    sub    r8d,eax
    call start_of_game+252720  # void invoke<void, int, int, bool>
    jmp L1606c
L170f7:
    mov    r14,QWORD PTR [rsp+0xc0]
    lea    rdx,[rip+0xda63a]  # __data_end__+0x9740
    mov    DWORD PTR [rip+0x10af70],ebp  # g_lastScorch
    mov    rcx,r14
    call L1e90
    mov    rdx,QWORD PTR [rsp+0xc8]
    mov    rcx,r15
    call L1e90
    mov    DWORD PTR [rsp+0x30],0x3dcccccd
    mov    r8,rsi
    mov    rdx,r14
    movss  xmm3,DWORD PTR [rip+0xdb022]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0x3de147ae
    mov    rcx,r15
    mov    DWORD PTR [rsp+0x20],0x3df5c28f
    call ptfxAt_3280
    mov    rcx,r15
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L1633f
L17167:
    mov    r11,QWORD PTR [rip+0x10af3a]  # g_meltHeat+0x8
    movsxd rax,ecx
    xor    edx,edx
    div    r11
    mov    rax,QWORD PTR [rip+0x10af23]  # g_meltHeat
    mov    r8,QWORD PTR [rax+rdx*8]
    mov    rbx,rdx
    mov    rsi,rdx
    test   r8,r8
    je L154a6
    mov    rax,QWORD PTR [r8]
    mov    r9d,DWORD PTR [rax+0x8]
    cmp    ecx,r9d
    je L171c8
L1719c:
    mov    r10,QWORD PTR [rax]
    test   r10,r10
    je L154a6
    mov    r9d,DWORD PTR [r10+0x8]
    mov    r8,rax
    xor    edx,edx
    movsxd rax,r9d
    div    r11
    cmp    rbx,rdx
    jne L154a6
    mov    rax,r10
    cmp    ecx,r9d
    jne L1719c
L171c8:
    mov    r9,QWORD PTR [r8]
    jmp L16b6a
L171d0:
    mov    DWORD PTR [rsp+0x28],0x0
    mov    edx,DWORD PTR [rsp+0x270]
    mov    r9d,0x1
    mov    r8d,0x3e8
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    jmp L16b0c
L17207:
    movzx  eax,BYTE PTR [rip+0x10ae12]  # guard variable for applyLaserEffect
    test   al,al
    je L172d0
L17216:
    mov    rdx,r12
    lea    rcx,[rip+0x10ae20]  # applyLaserEffect
    call start_of_game+883360  # std::__detail::_Map_base<int, std::pair<int const, unsigned long
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x28d3fed7190d3a0b
    mov    rsi,rax
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L1724d
    mov    eax,ebp
    sub    eax,DWORD PTR [rsi]
    cmp    eax,0x3e8
    jbe L17265
L1724d:
    mov    DWORD PTR [rsi],ebp
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0xf6a9d9708f6f23df
    call start_of_game+251440  # void invoke<void, int>
L17265:
    movss  xmm1,DWORD PTR [rbx]
    jmp L1680f
L1726e:
    cmp    edx,0x9d4d
    mov    r12d,DWORD PTR [rsp+0x270]
    sete   al
    cmp    edx,0xb1c5
    sete   cl
    or     eax,ecx
    cmp    edx,0xeeeb
    sete   cl
    or     eax,ecx
    cmp    edx,0x6e5c
    sete   cl
    or     eax,ecx
    cmp    edx,0x49d9
    sete   cl
    or     al,cl
    jne L172b9
    cmp    edx,0xdead
    jne L16d1c
L172b9:
    movabs rcx,0x6b7513d9966fbec0
    mov    edx,r12d
    call start_of_game+251440  # void invoke<void, int>
    jmp L15d05
L172d0:
    lea    rsi,[rip+0x10ad49]  # guard variable for applyLaserEffect
    mov    rcx,rsi
    call start_of_game+928576  # __cxa_guard_acquire
    test   eax,eax
    je L17216
    xor    r8d,r8d
    xor    r9d,r9d
    lea    rax,[rip+0x10ad7c]  # applyLaserEffect
    movss  DWORD PTR [rip+0x10ad64],xmm7  # applyLaserEffect
    lea    rcx,[rip+0xfffffffffffeac3d]  # __tcf_5
    mov    QWORD PTR [rip+0x10ad46],r8  # applyLaserEffect
    mov    QWORD PTR [rip+0x10ad47],r8  # applyLaserEffect
    mov    QWORD PTR [rip+0x10ad50],r9  # applyLaserEffect
    mov    QWORD PTR [rip+0x10ad51],r9  # applyLaserEffect
    mov    QWORD PTR [rip+0x10ad1a],rax  # applyLaserEffect
    mov    QWORD PTR [rip+0x10ad17],0x1  # applyLaserEffect
    call start_of_game-48  # atexit
    mov    rcx,rsi
    call start_of_game+929152  # __cxa_guard_release
    jmp L17216
L17343:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0x28d3fed7190d3a0b
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L17366
L1735d:
    movss  xmm1,DWORD PTR [rbx]
    jmp L16d7b
L17366:
    mov    edx,DWORD PTR [rsp+0x270]
    movabs rcx,0xf6a9d9708f6f23df
    call start_of_game+251440  # void invoke<void, int>
    jmp L1735d
L1737e:
    mov    rbx,rax
    jmp L1738e
L17383:
    mov    rcx,r15
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L1738e:
    mov    rcx,QWORD PTR [rsp+0xc0]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L1737e
L173a5:
    mov    rbx,rax
    mov    rcx,r12
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L17383
    mov    rcx,r15
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L173c5:
    mov    rcx,QWORD PTR [rsp+0xc0]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L173d2:
    mov    rcx,QWORD PTR [rsp+0xd0]
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    jmp L173c5
L173ec:
    mov    rbx,rax
    jmp L173d2
    jmp L173ec
    mov    rbx,rax
    mov    rcx,r15
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L173a5
    jmp L17383
    jmp L1737e
    jmp L17383
    jmp L1737e
    jmp L17383
    jmp L1737e
    jmp L17383
    jmp L1737e
