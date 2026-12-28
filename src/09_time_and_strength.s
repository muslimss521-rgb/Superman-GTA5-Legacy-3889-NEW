
# RVA 01ded0  tickBulletTime()
tickBulletTime_1ded0:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x70
    movups XMMWORD PTR [rsp+0x60],xmm6
    mov    edx,DWORD PTR [rip+0x107b5a]  # C+0x9c
    mov    ecx,DWORD PTR [rip+0x107aec]  # C+0x34
    call actJust_2f60
    test   al,al
    je L1dff0
    cmp    BYTE PTR [rip+0x1075fe],0x0  # g_bulletTime
    je L1e000
    mov    BYTE PTR [rip+0x1075f1],0x0  # g_bulletTime
    lea    rbx,[rip+0xd379e]  # __data_end__+0x96ae
L1df10:
    mov    edx,DWORD PTR [rip+0x1088b6]  # C+0xe2c
    mov    rcx,rbx
    call cdStart_14420
    cmp    BYTE PTR [rip+0x1075d5],0x0  # g_bulletTime
    jne L1e027
    movabs rcx,0x1d408577d440e81e
    xor    edi,edi
    call   QWORD PTR [rip+0x108cc3]  # nativeInit
    mov    ecx,0x3f800000
    call   QWORD PTR [rip+0x108cb0]  # nativePush64
    call   QWORD PTR [rip+0x108ca2]  # nativeCall
    mov    rbx,QWORD PTR [rip+0x107df3]  # C+0x3a8
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x108c9b]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x108c8a]  # nativePush64
    call   QWORD PTR [rip+0x108c7c]  # nativeCall
    mov    rsi,QWORD PTR [rip+0x10740d]  # g_bullets+0x8
    mov    rbx,QWORD PTR [rip+0x1073fe]  # g_bullets
    cmp    rsi,rbx
    jne L1df99
    jmp L1dfe3
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1df90:
    add    rbx,0x40
    cmp    rsi,rbx
    je L1dfc4
L1df99:
    cmp    BYTE PTR [rbx+0x3c],0x0
    je L1df90
    mov    rcx,rbx
    mov    r9d,0xff
    add    rbx,0x40
    add    edi,0x1
    mov    r8d,0xd7
    mov    edx,0x96
    call popBullet_40a0
    cmp    rsi,rbx
    jne L1df99
L1dfc4:
    test   edi,edi
    jne L1e190
L1dfcc:
    mov    rax,QWORD PTR [rip+0x1073ad]  # g_bullets
    cmp    rax,QWORD PTR [rip+0x1073ae]  # g_bullets+0x8
    je L1dfe3
    mov    QWORD PTR [rip+0x1073a5],rax  # g_bullets+0x8
L1dfe3:
    cmp    BYTE PTR [rip+0x107a84],0x0  # C+0xce
    jne L1e170
L1dff0:
    movups xmm6,XMMWORD PTR [rsp+0x60]
    add    rsp,0x70
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop    DWORD PTR [rax]
L1e000:
    lea    rbx,[rip+0xd36a7]  # __data_end__+0x96ae
    lea    rdx,[rip+0xd36ab]  # __data_end__+0x96b9
    mov    rcx,rbx
    call cdBlocked_13800
    test   al,al
    jne L1dff0
    xor    BYTE PTR [rip+0x1074d9],0x1  # g_bulletTime
    je L1df10
L1e027:
    movss  xmm6,DWORD PTR [rip+0x107d11]  # C+0x3a0
    movabs rcx,0x1d408577d440e81e
    call   QWORD PTR [rip+0x108bc1]  # nativeInit
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x108baf]  # nativePush64
    call   QWORD PTR [rip+0x108ba1]  # nativeCall
    mov    rbx,QWORD PTR [rip+0x107cf2]  # C+0x3a8
    movabs rcx,0x2206bf9a37b7f724
    call   QWORD PTR [rip+0x108b9a]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x108b89]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x108b81]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x108b76]  # nativePush64
    call   QWORD PTR [rip+0x108b68]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xd401c]  # loadConfig
    lea    rcx,[rip+0xd3889]  # __data_end__+0x9920
    call sfx_1b0b0
    mov    rbx,QWORD PTR [rip+0x10726d]  # g_lastImpact+0x10
    test   rbx,rbx
    je L1e0c5
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1e0b0:
    mov    rcx,rbx
    mov    rbx,QWORD PTR [rbx]
    mov    edx,0x28
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    jne L1e0b0
L1e0c5:
    mov    rax,QWORD PTR [rip+0x10723c]  # g_lastImpact+0x8
    mov    rcx,QWORD PTR [rip+0x10722d]  # g_lastImpact
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rbx,QWORD PTR [rip+0x107267]  # g_lastShotAt+0x10
    mov    QWORD PTR [rip+0x107224],0x0  # g_lastImpact+0x18
    mov    QWORD PTR [rip+0x107211],0x0  # g_lastImpact+0x10
    test   rbx,rbx
    je L1e11d
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1e108:
    mov    rcx,rbx
    mov    rbx,QWORD PTR [rbx]
    mov    edx,0x10
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    jne L1e108
L1e11d:
    mov    rax,QWORD PTR [rip+0x107224]  # g_lastShotAt+0x8
    mov    rcx,QWORD PTR [rip+0x107215]  # g_lastShotAt
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    cmp    BYTE PTR [rip+0x10792d],0x0  # C+0xce
    mov    QWORD PTR [rip+0x10720c],0x0  # g_lastShotAt+0x18
    mov    QWORD PTR [rip+0x1071f9],0x0  # g_lastShotAt+0x10
    je L1dff0
    lea    rcx,[rip+0xd37cc]  # __data_end__+0x9930
    jmp L1e177
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1e170:
    lea    rcx,[rip+0xd3816]  # __data_end__+0x998d
L1e177:
    movups xmm6,XMMWORD PTR [rsp+0x60]
    add    rsp,0x70
    pop    rbx
    pop    rsi
    pop    rdi
    jmp notify_2670
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1e190:
    movss  xmm1,DWORD PTR [rip+0xd3f78]  # loadConfig
    lea    rcx,[rip+0xd37cd]  # __data_end__+0x996c
    lea    rbx,[rsp+0x20]
    call sfx_1b0b0
    mov    r9d,edi
    mov    edx,0x40
    mov    rcx,rbx
    lea    r8,[rip+0xd37bb]  # __data_end__+0x9976
    call snprintf_1390
    cmp    BYTE PTR [rip+0x1078a7],0x0  # C+0xce
    je L1dfcc
    mov    rcx,rbx
    call notify_2670
    jmp L1dfcc
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 01e1e0  tickDeflection(int) [clone .part.0]
tickDeflection_1e1e0:
    push   rsi
    push   rbx
    sub    rsp,0xd8
    movups XMMWORD PTR [rsp+0x60],xmm6
    movups XMMWORD PTR [rsp+0x70],xmm7
    movups XMMWORD PTR [rsp+0x80],xmm8
    movups XMMWORD PTR [rsp+0x90],xmm9
    movups XMMWORD PTR [rsp+0xa0],xmm10
    movups XMMWORD PTR [rsp+0xb0],xmm11
    movups XMMWORD PTR [rsp+0xc0],xmm12
    mov    ebx,ecx
    movabs rcx,0x605f5a140f202491
    call   QWORD PTR [rip+0x1089ce]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x1089bd]  # nativePush64
    call   QWORD PTR [rip+0x1089af]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L1e455
    movabs rcx,0xa72cd9ca74a5ecba
    call   QWORD PTR [rip+0x1089a5]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x108994]  # nativePush64
    call   QWORD PTR [rip+0x108986]  # nativeCall
    call   QWORD PTR [rip+0x10d1a0]  # __imp_GetTickCount
    mov    edx,eax
    sub    edx,DWORD PTR [rip+0x107270]  # g_lastSparks
    cmp    edx,0x3b
    ja L1e2c0
L1e27d:
    movups xmm6,XMMWORD PTR [rsp+0x60]
    movups xmm7,XMMWORD PTR [rsp+0x70]
    movups xmm8,XMMWORD PTR [rsp+0x80]
    movups xmm9,XMMWORD PTR [rsp+0x90]
    movups xmm10,XMMWORD PTR [rsp+0xa0]
    movups xmm11,XMMWORD PTR [rsp+0xb0]
    movups xmm12,XMMWORD PTR [rsp+0xc0]
    add    rsp,0xd8
    pop    rbx
    pop    rsi
    ret
    xchg   ax,ax
L1e2c0:
    mov    DWORD PTR [rip+0x107222],eax  # g_lastSparks
    pxor   xmm10,xmm10
    pxor   xmm6,xmm6
    movabs rcx,0x17c07fc640e86b4e
    call   QWORD PTR [rip+0x108921]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x108910]  # nativePush64
    mov    ecx,0x60f2
    call   QWORD PTR [rip+0x108905]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1088fd]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1088f5]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1088ed]  # nativePush64
    call   QWORD PTR [rip+0x1088df]  # nativeCall
    movss  xmm12,DWORD PTR [rax]
    movss  xmm11,DWORD PTR [rax+0x8]
    movss  xmm7,DWORD PTR [rax+0x10]
    call start_of_game+249112  # rand
    movss  xmm8,DWORD PTR [rip+0xd3de9]  # loadConfig
    movss  xmm9,DWORD PTR [rip+0xd3df0]  # loadConfig
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    sar    rdx,0x25
    sub    edx,ecx
    imul   edx,edx,0x64
    sub    eax,edx
    cvtsi2ss xmm10,eax
    call start_of_game+249112  # rand
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    divss  xmm10,xmm9
    sar    rdx,0x25
    sub    edx,ecx
    imul   edx,edx,0x64
    sub    eax,edx
    cvtsi2ss xmm6,eax
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    movss  xmm3,DWORD PTR [rip+0x107978]  # C+0x368
    lea    r8,[rsp+0x40]
    movsxd rdx,eax
    mov    ecx,eax
    mov    DWORD PTR [rsp+0x44],0x0
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    mov    DWORD PTR [rsp+0x4c],0x0
    mov    DWORD PTR [rsp+0x54],0x0
    divss  xmm6,xmm9
    sar    rdx,0x25
    sub    edx,ecx
    imul   edx,edx,0x64
    subss  xmm10,xmm8
    sub    eax,edx
    lea    rdx,[rip+0x107910]  # C+0x348
    cvtsi2ss xmm0,eax
    lea    rcx,[rdx-0x20]
    mulss  xmm10,xmm8
    addss  xmm10,xmm12
    divss  xmm0,xmm9
    movss  DWORD PTR [rsp+0x40],xmm10
    subss  xmm6,xmm8
    mulss  xmm6,xmm8
    addss  xmm6,xmm11
    movss  DWORD PTR [rsp+0x48],xmm6
    subss  xmm0,xmm8
    mulss  xmm0,DWORD PTR [rip+0xd3eb0]  # loadConfig
    addss  xmm0,xmm7
    movss  DWORD PTR [rsp+0x50],xmm0
    movss  xmm0,DWORD PTR [rip+0xd3cae]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    movss  xmm1,DWORD PTR [rip+0xd3cc7]  # loadConfig
    lea    rcx,[rip+0xd3558]  # __data_end__+0x99a8
    call sfx_1b0b0
L1e455:
    movabs rcx,0x15d757606d170c3c
    call   QWORD PTR [rip+0x10879b]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10878a]  # nativePush64
    call   QWORD PTR [rip+0x10877c]  # nativeCall
    movabs rcx,0xeef059fad016d209
    mov    esi,DWORD PTR [rax]
    call   QWORD PTR [rip+0x10877a]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x108769]  # nativePush64
    call   QWORD PTR [rip+0x10875b]  # nativeCall
    cmp    DWORD PTR [rax],esi
    jge L1e27d
    movabs rcx,0x6b76dc1f3ae6e6a3
    call   QWORD PTR [rip+0x108753]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x108742]  # nativePush64
    mov    ecx,esi
    call   QWORD PTR [rip+0x10873a]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x108732]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10872a]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x60]
    movups xmm7,XMMWORD PTR [rsp+0x70]
    movups xmm8,XMMWORD PTR [rsp+0x80]
    movups xmm9,XMMWORD PTR [rsp+0x90]
    movups xmm10,XMMWORD PTR [rsp+0xa0]
    movups xmm11,XMMWORD PTR [rsp+0xb0]
    movups xmm12,XMMWORD PTR [rsp+0xc0]
    add    rsp,0xd8
    pop    rbx
    pop    rsi
    rex.W jmp QWORD PTR [rip+0x1086da]  # nativeCall
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]

# RVA 01e520  tickPiledrive(int)
tickPiledrive_1e520:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x158
    movups XMMWORD PTR [rsp+0xf0],xmm6
    movups XMMWORD PTR [rsp+0x100],xmm7
    movups XMMWORD PTR [rsp+0x110],xmm8
    movups XMMWORD PTR [rsp+0x120],xmm9
    movups XMMWORD PTR [rsp+0x130],xmm10
    movups XMMWORD PTR [rsp+0x140],xmm11
    cmp    BYTE PTR [rip+0x106e9a],0x0  # g_piledrive
    mov    ebp,ecx
    jne L1e5c0
L1e572:
    movups xmm6,XMMWORD PTR [rsp+0xf0]
    movups xmm7,XMMWORD PTR [rsp+0x100]
    movups xmm8,XMMWORD PTR [rsp+0x110]
    movups xmm9,XMMWORD PTR [rsp+0x120]
    movups xmm10,XMMWORD PTR [rsp+0x130]
    movups xmm11,XMMWORD PTR [rsp+0x140]
    add    rsp,0x158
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
L1e5c0:
    mov    r14,QWORD PTR [rip+0x10ce49]  # __imp_GetTickCount
    lea    r13,[rsp+0xd0]
    lea    rdi,[rsp+0xf0]
    movabs rsi,0xfe99b66d079cf6bc
    call   r14
    movdqu xmm0,XMMWORD PTR [rip+0xd3d54]  # loadConfig
    mov    r15d,DWORD PTR [rip+0x106e0d]  # g_pdStart
    mov    r12,r13
    mov    DWORD PTR [rsp+0x8c],eax
    movups XMMWORD PTR [rsp+0xd0],xmm0
    movdqu xmm0,XMMWORD PTR [rip+0xd3d93]  # loadConfig
    movups XMMWORD PTR [rsp+0xe0],xmm0
    nop    DWORD PTR [rax]
L1e618:
    mov    ebx,DWORD PTR [r12]
    add    r12,0x4
    mov    rcx,rsi
    call   QWORD PTR [rip+0x1085d7]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1085c7]  # nativePush64
    mov    ecx,ebx
    call   QWORD PTR [rip+0x1085bf]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1085b4]  # nativePush64
    call   QWORD PTR [rip+0x1085a6]  # nativeCall
    cmp    rdi,r12
    jne L1e618
    mov    ebx,DWORD PTR [rip+0x106da7]  # g_pdVictim
    test   ebx,ebx
    je L1e7e8
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x108593]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x108583]  # nativePush64
    call   QWORD PTR [rip+0x108575]  # nativeCall
    mov    r9d,DWORD PTR [rax]
    test   r9d,r9d
    je L1e7e8
    mov    ebx,DWORD PTR [rsp+0x8c]
    mov    r8d,DWORD PTR [rip+0x106d6f]  # g_pdPhase
    sub    ebx,r15d
    test   r8d,r8d
    jne L1e800
    movss  xmm0,DWORD PTR [rip+0x1080db]  # C+0xde4
    pxor   xmm3,xmm3
    mov    edx,ebp
    movabs rcx,0x1c99bb7b6e96d16f
    movups xmm2,xmm3
    lea    rdi,[rsp+0x90]
    mov    QWORD PTR [rip+0x106e41],0x0  # g_vel
    lea    rsi,[rsp+0xb0]
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  DWORD PTR [rip+0x106e3b],xmm0  # g_vel+0x10
    mov    QWORD PTR [rip+0x106e28],0x0  # g_vel+0x8
    mov    DWORD PTR [rip+0x106e2a],0x0  # g_vel+0x14
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    mov    r9d,0x1
    mov    r8d,ebp
    mov    rcx,rdi
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    lea    rdx,[rip+0xd3296]  # __data_end__+0x99b7
    mov    rcx,r13
    call L1e90
    lea    rdx,[rip+0xd1f71]  # __data_end__+0x86a1
    mov    rcx,rsi
    call L1e90
    movss  xmm0,DWORD PTR [rip+0xd3998]  # loadConfig
    mov    r8,rdi
    mov    rdx,r13
    mov    rcx,rsi
    movss  xmm3,DWORD PTR [rip+0xd395b]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r13
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    cmp    DWORD PTR [rip+0x108002],ebx  # C+0xde0
    jae L1e572
    mov    eax,DWORD PTR [rsp+0x8c]
    mov    edx,ebp
    movabs rcx,0xe83d4f9ba2a38914
    mov    DWORD PTR [rip+0x106c63],0x1  # g_pdPhase
    mov    DWORD PTR [rip+0x106c59],eax  # g_pdStart
    call start_of_game+250368  # float invoke<float, int>
    mov    DWORD PTR [rsp+0x30],0x1
    pxor   xmm3,xmm3
    mov    edx,ebp
    mov    DWORD PTR [rsp+0x28],0x2
    movss  xmm2,DWORD PTR [rip+0xd3b56]  # loadConfig
    movabs rcx,0x8524a8b0171d5e07
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252512  # void invoke<void, int, float, float, float, int, bool>
    jmp L1e572
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1e7e8:
    mov    BYTE PTR [rip+0x106c19],0x0  # g_piledrive
    mov    DWORD PTR [rip+0x106c03],0x0  # g_pdVictim
    jmp L1e572
    xchg   ax,ax
L1e800:
    movss  xmm0,DWORD PTR [rip+0x107f80]  # C+0xde8
    pxor   xmm3,xmm3
    mov    edx,ebp
    xorps  xmm0,XMMWORD PTR [rip+0xd38ab]  # loadConfig
    movabs rcx,0x1c99bb7b6e96d16f
    movups xmm2,xmm3
    mov    QWORD PTR [rip+0x106ce3],0x0  # g_vel
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  DWORD PTR [rip+0x106ce5],xmm0  # g_vel+0x10
    mov    QWORD PTR [rip+0x106cd2],0x0  # g_vel+0x8
    mov    DWORD PTR [rip+0x106cd4],0x0  # g_vel+0x14
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    movabs rcx,0x1dd55701034110e5
    call   QWORD PTR [rip+0x10839b]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x10838b]  # nativePush64
    call   QWORD PTR [rip+0x10837d]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0xd391d]  # loadConfig
    comiss xmm0,DWORD PTR [rax]
    ja L1e88c
    cmp    ebx,0xfa0
    jbe L1e572
L1e88c:
    lea    rdi,[rsp+0x90]
    mov    r9d,0x1
    mov    r8d,ebp
    movabs rdx,0x3fef770d40960d5a
    mov    rcx,rdi
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    edx,DWORD PTR [rip+0x106b47]  # g_pdVictim
    mov    r9d,0x1
    mov    r8d,0x1
    movabs rcx,0x961ac54bf0613f5d
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    mov    edx,ebp
    movabs rcx,0xe83d4f9ba2a38914
    call start_of_game+250368  # float invoke<float, int>
    mov    DWORD PTR [rsp+0x30],0x1
    pxor   xmm3,xmm3
    mov    edx,ebp
    mov    DWORD PTR [rsp+0x28],0x2
    movups xmm2,xmm3
    movabs rcx,0x8524a8b0171d5e07
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252512  # void invoke<void, int, float, float, float, int, bool>
    mov    ecx,DWORD PTR [rip+0x106c13]  # g_flight
    test   ecx,ecx
    jne L1ee82
L1e91d:
    mov    eax,DWORD PTR [rip+0x107275]  # C+0x1f8
    movss  xmm6,DWORD PTR [rsp+0xa0]
    mov    DWORD PTR [rsp+0x48],0x0
    movabs rbx,0xe3ad2bdbaee269ac
    movss  xmm7,DWORD PTR [rsp+0x98]
    mov    DWORD PTR [rsp+0x38],0x0
    mov    rcx,rbx
    lea    rsi,[rsp+0xb0]
    movss  xmm9,DWORD PTR [rip+0xd38d5]  # loadConfig
    mov    DWORD PTR [rsp+0x20],eax
    movups xmm3,xmm6
    movss  xmm8,DWORD PTR [rsp+0x90]
    mov    DWORD PTR [rsp+0x30],0x1
    movups xmm2,xmm7
    mov    DWORD PTR [rsp+0x28],0x0
    movups xmm1,xmm8
    movss  DWORD PTR [rsp+0x40],xmm9
    call start_of_game+251200  # void invoke<void, float, float, float, int, float, bool, bool, f
    mov    DWORD PTR [rsp+0x48],0x0
    movups xmm3,xmm6
    movups xmm2,xmm7
    mov    DWORD PTR [rsp+0x38],0x0
    mov    rcx,rbx
    movups xmm1,xmm8
    mov    DWORD PTR [rsp+0x30],0x1
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x1b
    movss  DWORD PTR [rsp+0x40],xmm9
    call start_of_game+251200  # void invoke<void, float, float, float, int, float, bool, bool, f
    movss  xmm1,DWORD PTR [rip+0xd36cc]  # loadConfig
    lea    rcx,[rip+0xd2edd]  # __data_end__+0x98c4
    call sfx_1b0b0
    movss  xmm2,DWORD PTR [rip+0xd379c]  # loadConfig
    lea    rdx,[rip+0xd2fc9]  # __data_end__+0x99c4
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    mov    rcx,rsi
    call allPeds_6d40
    mov    rbx,QWORD PTR [rsp+0xb0]
    mov    r15,QWORD PTR [rsp+0xb8]
    cmp    rbx,r15
    je L1ebdd
    movss  xmm9,DWORD PTR [rip+0xd38e8]  # loadConfig
    movss  xmm10,DWORD PTR [rip+0xd366f]  # loadConfig
    nop    DWORD PTR [rax]
L1ea40:
    mov    r12d,DWORD PTR [rbx]
    cmp    ebp,r12d
    je L1ebd0
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x1081a4]  # nativeInit
    mov    ecx,r12d
    call   QWORD PTR [rip+0x108193]  # nativePush64
    call   QWORD PTR [rip+0x108185]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L1ebd0
    mov    r9d,0x1
    mov    r8d,r12d
    mov    rcx,r13
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm2,DWORD PTR [rsp+0xd8]
    movss  xmm1,DWORD PTR [rsp+0xd0]
    movss  xmm3,DWORD PTR [rsp+0xe0]
    subss  xmm2,xmm7
    subss  xmm1,xmm8
    subss  xmm3,xmm6
    movups xmm0,xmm1
    movups xmm4,xmm2
    mulss  xmm4,xmm2
    mulss  xmm0,xmm1
    addss  xmm0,xmm4
    movups xmm4,xmm3
    mulss  xmm4,xmm3
    addss  xmm0,xmm4
    movss  xmm4,DWORD PTR [rip+0x107caf]  # C+0xdec
    sqrtss xmm0,xmm0
    comiss xmm0,xmm4
    ja L1ebd0
    comiss xmm9,xmm0
    ja L1ebd0
    divss  xmm0,xmm4
    mov    rcx,r13
    movups xmm11,xmm10
    mov    edx,r12d
    mov    r9d,0x1388
    mov    r8d,0x1388
    subss  xmm11,xmm0
    mulss  xmm11,DWORD PTR [rip+0x107c74]  # C+0xdf0
    call vnorm_2500
    mov    DWORD PTR [rsp+0x38],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm0,DWORD PTR [rip+0xd35c0]  # loadConfig
    mov    edx,r12d
    movss  xmm3,DWORD PTR [rsp+0xd8]
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm2,DWORD PTR [rsp+0xd0]
    mulss  xmm0,xmm11
    mulss  xmm3,xmm11
    addss  xmm0,DWORD PTR [rip+0xd360b]  # loadConfig
    mulss  xmm2,xmm11
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    mulss  xmm11,DWORD PTR [rip+0xd35be]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0x0
    xor    r9d,r9d
    mov    edx,r12d
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    cvttss2si r8d,xmm11
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1ebd0:
    add    rbx,0x4
    cmp    r15,rbx
    jne L1ea40
L1ebdd:
    mov    rcx,rsi
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rsi
    call allVehicles_6e20
    mov    rbx,QWORD PTR [rsp+0xb0]
    mov    r12,QWORD PTR [rsp+0xb8]
    cmp    r12,rbx
    je L1ed8d
    movss  xmm9,DWORD PTR [rip+0xd370d]  # loadConfig
    movss  xmm10,DWORD PTR [rip+0xd3494]  # loadConfig
    movss  xmm11,DWORD PTR [rip+0xd360b]  # loadConfig
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1ec28:
    movabs rcx,0x7239b21a38f536ba
    mov    ebp,DWORD PTR [rbx]
    call   QWORD PTR [rip+0x107fc6]  # nativeInit
    mov    r15d,ebp
    mov    rcx,r15
    call   QWORD PTR [rip+0x107fb2]  # nativePush64
    call   QWORD PTR [rip+0x107fa4]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L1ed80
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x107f9a]  # nativeInit
    mov    rcx,r15
    call   QWORD PTR [rip+0x107f89]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107f7e]  # nativePush64
    call   QWORD PTR [rip+0x107f70]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm1,DWORD PTR [rax]
    movss  xmm3,DWORD PTR [rax+0x10]
    subss  xmm2,xmm7
    subss  xmm1,xmm8
    subss  xmm3,xmm6
    movups xmm0,xmm1
    movups xmm4,xmm2
    mulss  xmm4,xmm2
    mulss  xmm0,xmm1
    addss  xmm0,xmm4
    movups xmm4,xmm3
    mulss  xmm4,xmm3
    addss  xmm0,xmm4
    movss  xmm4,DWORD PTR [rip+0x107acc]  # C+0xdec
    sqrtss xmm0,xmm0
    comiss xmm0,xmm4
    ja L1ed80
    comiss xmm9,xmm0
    ja L1ed80
    divss  xmm0,xmm4
    movups xmm5,xmm10
    mov    rcx,r13
    mov    edx,ebp
    mov    r8d,0x1
    subss  xmm5,xmm0
    mulss  xmm5,DWORD PTR [rip+0x107a9a]  # C+0xdf0
    call vnorm_2500
    mov    DWORD PTR [rsp+0x70],0x1
    movabs rcx,0xc5f68be9613e2d18
    mov    DWORD PTR [rsp+0x68],0x0
    mov    DWORD PTR [rsp+0x60],0x1
    mov    DWORD PTR [rsp+0x58],0x1
    movups xmm0,xmm5
    mov    DWORD PTR [rsp+0x50],0x0
    mulss  xmm0,xmm11
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rsp+0xd8]
    mulss  xmm0,xmm5
    mulss  xmm5,DWORD PTR [rsp+0xd0]
    movss  DWORD PTR [rsp+0x20],xmm0
    movups xmm3,xmm5
    call start_of_game+252880  # void invoke<void, int, int, float, float, float, float, float, f
    nop
L1ed80:
    add    rbx,0x4
    cmp    r12,rbx
    jne L1ec28
L1ed8d:
    mov    rcx,rsi
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    DWORD PTR [rsp+0x38],0x0
    mov    edx,DWORD PTR [rip+0x106659]  # g_pdVictim
    mov    r9d,0x1770
    mov    DWORD PTR [rsp+0x30],0x0
    mov    r8d,0x1770
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    mov    DWORD PTR [rsp+0x28],0x0
    xor    r9d,r9d
    mov    r8d,DWORD PTR [rip+0x1079ac]  # C+0xdf4
    mov    DWORD PTR [rsp+0x20],0x0
    mov    edx,DWORD PTR [rip+0x106606]  # g_pdVictim
    movabs rcx,0x697157ced63f18d4
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    lea    rdx,[rip+0xd2934]  # __data_end__+0x9740
    mov    rcx,r13
    call L1e90
    lea    rdx,[rip+0xd1886]  # __data_end__+0x86a1
    mov    rcx,rsi
    call L1e90
    movss  xmm0,DWORD PTR [rip+0xd32ad]  # loadConfig
    mov    r8,rdi
    mov    rdx,r13
    mov    rcx,rsi
    movss  xmm3,DWORD PTR [rip+0xd3324]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r13
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    BYTE PTR [rip+0x10659e],0x0  # g_piledrive
    mov    DWORD PTR [rip+0x106588],0x0  # g_pdVictim
    call   r14
    mov    DWORD PTR [rip+0x106667],eax  # g_lastLandShock
    jmp L1e572
L1ee82:
    mov    edx,0x1
    mov    ecx,ebp
    call endFlight_17750
    jmp L1e91d
L1ee93:
    mov    rbx,rax
    mov    rcx,rsi
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L1ee93
L1eea8:
    mov    rcx,rsi
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L1eeb3:
    mov    rcx,r13
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
L1eec3:
    mov    rbx,rax
    jmp L1eeb3
    jmp L1eea8
    jmp L1eec3
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 01eed0  doThunderClap(int)
doThunderClap_1eed0:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xe8
    movups XMMWORD PTR [rsp+0x40],xmm6
    movups XMMWORD PTR [rsp+0x50],xmm7
    movups XMMWORD PTR [rsp+0x60],xmm8
    movups XMMWORD PTR [rsp+0x70],xmm9
    movups XMMWORD PTR [rsp+0x80],xmm10
    movups XMMWORD PTR [rsp+0x90],xmm11
    movups XMMWORD PTR [rsp+0xa0],xmm12
    movups XMMWORD PTR [rsp+0xb0],xmm13
    movups XMMWORD PTR [rsp+0xc0],xmm14
    movups XMMWORD PTR [rsp+0xd0],xmm15
    mov    ebp,ecx
    lea    rdi,[rsp+0x20]
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x107cbe]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x107cae]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107ca3]  # nativePush64
    call   QWORD PTR [rip+0x107c95]  # nativeCall
    movss  xmm11,DWORD PTR [rip+0xd31b4]  # loadConfig
    movabs rcx,0xe3ad2bdbaee269ac
    movss  xmm9,DWORD PTR [rax+0x10]
    movss  xmm8,DWORD PTR [rax]
    movss  xmm7,DWORD PTR [rax+0x8]
    call   QWORD PTR [rip+0x107c7c]  # nativeInit
    movups xmm6,xmm9
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x107c65]  # nativePush64
    addss  xmm6,xmm11
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x107c56]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x107c4c]  # nativePush64
    mov    ecx,0x13
    call   QWORD PTR [rip+0x107c41]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107c39]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107c2e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107c23]  # nativePush64
    mov    ecx,0x3f800000
    call   QWORD PTR [rip+0x107c18]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107c10]  # nativePush64
    call   QWORD PTR [rip+0x107c02]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xd30b6]  # loadConfig
    lea    rcx,[rip+0xd29dd]  # __data_end__+0x99da
    call sfx_1b0b0
    movabs rcx,0xfd55e49555e017cf
    call   QWORD PTR [rip+0x107bee]  # nativeInit
    lea    rcx,[rip+0xd29ab]  # __data_end__+0x99c4
    call   QWORD PTR [rip+0x107bd9]  # nativePush64
    mov    ecx,0x3f4ccccd
    call   QWORD PTR [rip+0x107bce]  # nativePush64
    call   QWORD PTR [rip+0x107bc0]  # nativeCall
    mov    rcx,rdi
    movss  xmm6,DWORD PTR [rip+0x106cd1]  # C+0x36c
    call allPeds_6d40
    mov    r13,QWORD PTR [rsp+0x20]
    mov    r12,QWORD PTR [rsp+0x28]
    mov    rsi,r13
    cmp    r12,r13
    je L1f24d
    movss  xmm10,DWORD PTR [rip+0xd3271]  # loadConfig
    nop
L1f060:
    mov    ebx,DWORD PTR [rsi]
    cmp    ebp,ebx
    je L1f240
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x107b86]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x107b75]  # nativePush64
    call   QWORD PTR [rip+0x107b67]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L1f240
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x107b5d]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x107b4c]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107b41]  # nativePush64
    call   QWORD PTR [rip+0x107b33]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm3,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rax+0x10]
    subss  xmm2,xmm7
    subss  xmm3,xmm8
    subss  xmm1,xmm9
    movups xmm0,xmm3
    movups xmm4,xmm2
    mulss  xmm0,xmm3
    mulss  xmm4,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm4
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,xmm6
    ja L1f240
    comiss xmm10,xmm0
    ja L1f240
    movups xmm1,xmm0
    comiss xmm0,DWORD PTR [rip+0xd2f94]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xd2f8f]  # loadConfig
    movss  xmm13,DWORD PTR [rip+0x106bea]  # C+0x370
    divss  xmm1,xmm6
    subss  xmm12,xmm1
    mulss  xmm13,xmm12
    ja L1f4e0
    pxor   xmm14,xmm14
    movups xmm15,xmm14
L1f143:
    movabs rcx,0xae99fb955581844a
    call   QWORD PTR [rip+0x107aad]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x107a9c]  # nativePush64
    mov    ecx,0xfa0
    call   QWORD PTR [rip+0x107a91]  # nativePush64
    mov    ecx,0xfa0
    call   QWORD PTR [rip+0x107a86]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107a7e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107a76]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107a6e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107a66]  # nativePush64
    call   QWORD PTR [rip+0x107a58]  # nativeCall
    mulss  xmm12,DWORD PTR [rip+0x106b73]  # C+0x374
    movabs rcx,0x1c99bb7b6e96d16f
    addss  xmm12,DWORD PTR [rip+0xd2fac]  # loadConfig
    mulss  xmm14,xmm13
    mulss  xmm15,xmm13
    call   QWORD PTR [rip+0x107a3c]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x107a2b]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x107a20]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x107a15]  # nativePush64
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x107a0a]  # nativePush64
    call   QWORD PTR [rip+0x1079fc]  # nativeCall
    movabs rcx,0x697157ced63f18d4
    call   QWORD PTR [rip+0x1079fc]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x1079eb]  # nativePush64
    mov    ecx,0x32
    call   QWORD PTR [rip+0x1079e0]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1079d8]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1079d0]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1079c8]  # nativePush64
    call   QWORD PTR [rip+0x1079ba]  # nativeCall
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1f240:
    add    rsi,0x4
    cmp    r12,rsi
    jne L1f060
L1f24d:
    test   r13,r13
    je L1f262
    mov    rdx,QWORD PTR [rsp+0x30]
    mov    rcx,r13
    sub    rdx,r13
    call start_of_game+927136  # operator delete
L1f262:
    mov    rcx,rdi
    call allVehicles_6e20
    mov    r13,QWORD PTR [rsp+0x20]
    mov    r12,QWORD PTR [rsp+0x28]
    mov    rsi,r13
    cmp    r12,r13
    je L1f44d
    movss  xmm10,DWORD PTR [rip+0xd3047]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xd2e1a]  # loadConfig
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1f298:
    movabs rcx,0x7239b21a38f536ba
    mov    ebx,DWORD PTR [rsi]
    call   QWORD PTR [rip+0x107956]  # nativeInit
    mov    ebp,ebx
    mov    rcx,rbp
    call   QWORD PTR [rip+0x107943]  # nativePush64
    call   QWORD PTR [rip+0x107935]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L1f440
    cmp    DWORD PTR [rip+0x106235],ebx  # g_carried
    je L1f440
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x10791f]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10790e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107903]  # nativePush64
    call   QWORD PTR [rip+0x1078f5]  # nativeCall
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm14,DWORD PTR [rax]
    movss  xmm2,DWORD PTR [rax+0x10]
    subss  xmm1,xmm7
    subss  xmm14,xmm8
    subss  xmm2,xmm9
    movups xmm0,xmm14
    movups xmm3,xmm1
    mulss  xmm0,xmm14
    mulss  xmm3,xmm1
    mulss  xmm2,xmm2
    addss  xmm0,xmm3
    addss  xmm0,xmm2
    sqrtss xmm0,xmm0
    comiss xmm0,xmm6
    ja L1f440
    comiss xmm10,xmm0
    ja L1f440
    movups xmm3,xmm0
    comiss xmm0,DWORD PTR [rip+0xd2d53]  # loadConfig
    movups xmm2,xmm12
    divss  xmm3,xmm6
    subss  xmm2,xmm3
    mulss  xmm2,DWORD PTR [rip+0x1069a7]  # C+0x370
    mulss  xmm2,DWORD PTR [rip+0xd2def]  # loadConfig
    jbe L1f4c8
    movups xmm3,xmm12
    divss  xmm3,xmm0
    mulss  xmm1,xmm3
    mulss  xmm14,xmm3
    movups xmm15,xmm1
L1f38c:
    movss  xmm13,DWORD PTR [rip+0x10697f]  # C+0x374
    mulss  xmm15,xmm2
    movabs rcx,0xc5f68be9613e2d18
    mulss  xmm14,xmm2
    mulss  xmm13,xmm11
    call   QWORD PTR [rip+0x10784c]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10783b]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107830]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x107825]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x10781a]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x10780f]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107807]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1077ff]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1077f7]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1077ef]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1077e7]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1077dc]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1077d1]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1077c9]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1077be]  # nativePush64
    call   QWORD PTR [rip+0x1077b0]  # nativeCall
L1f440:
    add    rsi,0x4
    cmp    r12,rsi
    jne L1f298
L1f44d:
    test   r13,r13
    je L1f508
    mov    rdx,QWORD PTR [rsp+0x30]
    movups xmm6,XMMWORD PTR [rsp+0x40]
    mov    rcx,r13
    movups xmm7,XMMWORD PTR [rsp+0x50]
    movups xmm8,XMMWORD PTR [rsp+0x60]
    movups xmm9,XMMWORD PTR [rsp+0x70]
    sub    rdx,r13
    movups xmm10,XMMWORD PTR [rsp+0x80]
    movups xmm11,XMMWORD PTR [rsp+0x90]
    movups xmm12,XMMWORD PTR [rsp+0xa0]
    movups xmm13,XMMWORD PTR [rsp+0xb0]
    movups xmm14,XMMWORD PTR [rsp+0xc0]
    movups xmm15,XMMWORD PTR [rsp+0xd0]
    add    rsp,0xe8
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1f4c8:
    pxor   xmm15,xmm15
    movups xmm14,xmm15
    jmp L1f38c
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1f4e0:
    movss  xmm1,DWORD PTR [rip+0xd2bc4]  # loadConfig
    divss  xmm1,xmm0
    mulss  xmm2,xmm1
    mulss  xmm3,xmm1
    movups xmm14,xmm2
    movups xmm15,xmm3
    jmp L1f143
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1f508:
    movups xmm6,XMMWORD PTR [rsp+0x40]
    movups xmm7,XMMWORD PTR [rsp+0x50]
    movups xmm8,XMMWORD PTR [rsp+0x60]
    movups xmm9,XMMWORD PTR [rsp+0x70]
    movups xmm10,XMMWORD PTR [rsp+0x80]
    movups xmm11,XMMWORD PTR [rsp+0x90]
    movups xmm12,XMMWORD PTR [rsp+0xa0]
    movups xmm13,XMMWORD PTR [rsp+0xb0]
    movups xmm14,XMMWORD PTR [rsp+0xc0]
    movups xmm15,XMMWORD PTR [rsp+0xd0]
    add    rsp,0xe8
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    ret
L1f564:
    mov    rbx,rax
    mov    rcx,rdi
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L1f564
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 01f580  tickStrength(int)
tickStrength_1f580:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x188
    movups XMMWORD PTR [rsp+0x100],xmm6
    movups XMMWORD PTR [rsp+0x110],xmm7
    movups XMMWORD PTR [rsp+0x120],xmm8
    movups XMMWORD PTR [rsp+0x130],xmm9
    movups XMMWORD PTR [rsp+0x140],xmm10
    movups XMMWORD PTR [rsp+0x150],xmm11
    movups XMMWORD PTR [rsp+0x160],xmm12
    movups XMMWORD PTR [rsp+0x170],xmm13
    cmp    BYTE PTR [rip+0x105ee0],0x0  # g_inTakedown
    mov    edi,ecx
    jne L1f5ed
    cmp    BYTE PTR [rip+0x105ea5],0x0  # g_inHit
    je L1f650
L1f5ed:
    movups xmm6,XMMWORD PTR [rsp+0x100]
    movups xmm7,XMMWORD PTR [rsp+0x110]
    movups xmm8,XMMWORD PTR [rsp+0x120]
    movups xmm9,XMMWORD PTR [rsp+0x130]
    movups xmm10,XMMWORD PTR [rsp+0x140]
    movups xmm11,XMMWORD PTR [rsp+0x150]
    movups xmm12,XMMWORD PTR [rsp+0x160]
    movups xmm13,XMMWORD PTR [rsp+0x170]
    add    rsp,0x188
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
L1f650:
    movabs r15,0x3fef770d40960d5a
    mov    esi,edi
    movabs r13,0x7239b21a38f536ba
    mov    rcx,r15
    call   QWORD PTR [rip+0x107591]  # nativeInit
    mov    rcx,rsi
    mov    QWORD PTR [rsp+0x88],rsi
    call   QWORD PTR [rip+0x107578]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10756d]  # nativePush64
    call   QWORD PTR [rip+0x10755f]  # nativeCall
    movabs rcx,0xa794a5a57f8df91
    movss  xmm7,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x8]
    movss  xmm6,DWORD PTR [rax+0x10]
    call   QWORD PTR [rip+0x107550]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10753f]  # nativePush64
    call   QWORD PTR [rip+0x107531]  # nativeCall
    mov    edx,DWORD PTR [rip+0x10637b]  # C+0xa0
    mov    ecx,DWORD PTR [rip+0x10630d]  # C+0x38
    movss  xmm9,DWORD PTR [rax]
    movss  xmm10,DWORD PTR [rax+0x8]
    call actDown_2ef0
    mov    BYTE PTR [rsp+0x9f],al
    lea    rax,[rsp+0xa0]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x90],rax
    call allPeds_6d40
    mov    r14,QWORD PTR [rsp+0xa0]
    mov    r12,QWORD PTR [rsp+0xa8]
    mov    rbx,r14
    cmp    r12,r14
    je L1fa4d
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1f720:
    mov    esi,DWORD PTR [rbx]
    cmp    edi,esi
    je L1fa40
    mov    rcx,r13
    call   QWORD PTR [rip+0x1074cd]  # nativeInit
    mov    ebp,esi
    mov    rcx,rbp
    call   QWORD PTR [rip+0x1074ba]  # nativePush64
    call   QWORD PTR [rip+0x1074ac]  # nativeCall
    mov    r9d,DWORD PTR [rax]
    test   r9d,r9d
    je L1fa40
    mov    rcx,r15
    call   QWORD PTR [rip+0x1074a7]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x107496]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10748b]  # nativePush64
    call   QWORD PTR [rip+0x10747d]  # nativeCall
    movss  xmm12,DWORD PTR [rax+0x8]
    movss  xmm11,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rax+0x10]
    subss  xmm12,xmm8
    subss  xmm11,xmm7
    subss  xmm1,xmm6
    movups xmm0,xmm11
    movups xmm2,xmm12
    mulss  xmm0,xmm11
    mulss  xmm2,xmm12
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xd2bf6]  # loadConfig
    ja L1fa40
    movabs rcx,0xc86d67d52a707cf8
    call   QWORD PTR [rip+0x107430]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10741f]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0x88]
    call   QWORD PTR [rip+0x107411]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107406]  # nativePush64
    call   QWORD PTR [rip+0x1073f8]  # nativeCall
    mov    r8d,DWORD PTR [rax]
    test   r8d,r8d
    je L1fa40
    movabs rcx,0xa72cd9ca74a5ecba
    call   QWORD PTR [rip+0x1073ec]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x1073db]  # nativePush64
    call   QWORD PTR [rip+0x1073cd]  # nativeCall
    movabs rcx,0x997abd671d25ca0b
    xor    r8d,r8d
    mov    edx,esi
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L1fa40
    call   QWORD PTR [rip+0x10bbcb]  # __imp_GetTickCount
    mov    edx,eax
    sub    edx,DWORD PTR [rip+0x105c7f]  # g_lastHitAt
    cmp    edx,DWORD PTR [rip+0x106561]  # C+0x414
    jae L1fe30
    mov    edx,DWORD PTR [rip+0x105c71]  # g_combo
    mov    ecx,0x1
    pxor   xmm0,xmm0
    add    edx,0x1
    test   edx,edx
    cmovg  ecx,edx
    sub    ecx,0x1
    cvtsi2ss xmm0,ecx
L1f877:
    mulss  xmm0,DWORD PTR [rip+0x106539]  # C+0x418
    movups xmm2,xmm12
    movups xmm1,xmm11
    movss  xmm13,DWORD PTR [rip+0x10652c]  # C+0x41c
    addss  xmm0,DWORD PTR [rip+0xd2814]  # loadConfig
    pxor   xmm3,xmm3
    lea    rcx,[rsp+0xc0]
    mov    DWORD PTR [rip+0x105c26],edx  # g_combo
    mov    DWORD PTR [rip+0x105c1c],eax  # g_lastHitAt
    minss  xmm13,xmm0
    call vnorm_2500
    movss  xmm12,DWORD PTR [rsp+0xc0]
    movss  xmm11,DWORD PTR [rsp+0xc8]
    movss  xmm1,DWORD PTR [rsp+0xd0]
    movups xmm0,xmm12
    movups xmm2,xmm11
    mulss  xmm0,xmm12
    mulss  xmm2,xmm11
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    movss  xmm1,DWORD PTR [rip+0xd29d3]  # loadConfig
    sqrtss xmm0,xmm0
    comiss xmm1,xmm0
    ja L1ff90
L1f90a:
    cmp    BYTE PTR [rsp+0x9f],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    je L1fe40
    mov    r9d,0x1770
    mov    r8d,0x1770
    mov    edx,esi
    movabs rcx,0xae99fb955581844a
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm2,DWORD PTR [rip+0xd2837]  # loadConfig
    movups xmm3,xmm11
    mov    edx,esi
    movabs rcx,0x1c99bb7b6e96d16f
    mulss  xmm13,DWORD PTR [rip+0x1063c2]  # C+0x398
    mulss  xmm3,xmm2
    mulss  xmm2,xmm12
    movss  DWORD PTR [rsp+0x20],xmm13
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    mov    DWORD PTR [rsp+0x28],0x0
    mov    r8d,DWORD PTR [rip+0x1063a2]  # C+0x39c
    xor    r9d,r9d
    mov    edx,esi
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    lea    rbp,[rsp+0xe0]
    mov    r9d,0x1
    mov    r8d,esi
    movabs rdx,0x3fef770d40960d5a
    mov    rcx,rbp
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rip+0xd26f7]  # loadConfig
    lea    rdx,[rip+0x106300]  # C+0x348
    movss  xmm3,DWORD PTR [rip+0xd2770]  # loadConfig
    mov    r8,rbp
    lea    rcx,[rdx-0x20]
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    movss  xmm2,DWORD PTR [rip+0xd2792]  # loadConfig
    lea    rdx,[rip+0xc8a54]  # __data_end__+0x471
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
L1fa2c:
    cmp    DWORD PTR [rip+0x105aa2],esi  # g_target
    je L1ff61
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1fa40:
    add    rbx,0x4
    cmp    r12,rbx
    jne L1f720
L1fa4d:
    test   r14,r14
    je L1fa65
    mov    rdx,QWORD PTR [rsp+0xb0]
    mov    rcx,r14
    sub    rdx,r14
    call start_of_game+927136  # operator delete
L1fa65:
    mov    rcx,QWORD PTR [rsp+0x90]
    movabs r12,0x7239b21a38f536ba
    movabs r14,0x3fef770d40960d5a
    movabs r15,0xc86d67d52a707cf8
    call allVehicles_6e20
    mov    r13,QWORD PTR [rsp+0xa0]
    mov    rbp,QWORD PTR [rsp+0xa8]
    mov    rbx,r13
    cmp    rbp,r13
    je L1fdb5
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1fab0:
    mov    edi,DWORD PTR [rbx]
    mov    rcx,r12
    call   QWORD PTR [rip+0x107145]  # nativeInit
    mov    esi,edi
    mov    rcx,rsi
    call   QWORD PTR [rip+0x107132]  # nativePush64
    call   QWORD PTR [rip+0x107124]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L1fda8
    cmp    DWORD PTR [rip+0x105a24],edi  # g_carried
    je L1fda8
    mov    rcx,r14
    call   QWORD PTR [rip+0x107115]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x107104]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1070f9]  # nativePush64
    call   QWORD PTR [rip+0x1070eb]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm0,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rax+0x10]
    subss  xmm2,xmm8
    subss  xmm0,xmm7
    subss  xmm1,xmm6
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xd2875]  # loadConfig
    ja L1fda8
    mov    rcx,r15
    call   QWORD PTR [rip+0x1070b2]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x1070a1]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0x88]
    call   QWORD PTR [rip+0x107093]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x107088]  # nativePush64
    call   QWORD PTR [rip+0x10707a]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L1fda8
    movabs rcx,0xa72cd9ca74a5ecba
    call   QWORD PTR [rip+0x107070]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10705f]  # nativePush64
    call   QWORD PTR [rip+0x107051]  # nativeCall
    movabs rcx,0x997abd671d25ca0b
    call   QWORD PTR [rip+0x107051]  # nativeInit
    mov    rcx,QWORD PTR [rsp+0x88]
    call   QWORD PTR [rip+0x10703b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x107033]  # nativePush64
    call   QWORD PTR [rip+0x107025]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L1fda8
    pxor   xmm3,xmm3
    movups xmm2,xmm10
    movups xmm1,xmm9
    mov    edx,edi
    lea    rcx,[rsp+0xc0]
    mov    r8d,0x1
    call vnorm_2500
    movss  xmm3,DWORD PTR [rip+0x10603e]  # C+0x29c
    movss  xmm0,DWORD PTR [rip+0xd252a]  # loadConfig
    mov    DWORD PTR [rsp+0x70],0x1
    movss  xmm11,DWORD PTR [rsp+0xc8]
    mov    DWORD PTR [rsp+0x68],0x0
    movabs rcx,0xc5f68be9613e2d18
    mulss  xmm0,xmm3
    mov    DWORD PTR [rsp+0x60],0x1
    movss  xmm12,DWORD PTR [rsp+0xc0]
    mov    DWORD PTR [rsp+0x58],0x1
    mov    DWORD PTR [rsp+0x50],0x1
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x3f000000
    movss  DWORD PTR [rsp+0x28],xmm0
    movups xmm0,xmm3
    mulss  xmm0,xmm11
    mov    DWORD PTR [rsp+0x38],0x0
    mulss  xmm3,xmm12
    mov    DWORD PTR [rsp+0x30],0x0
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252880  # void invoke<void, int, int, float, float, float, float, float, f
    movabs rcx,0xeef059fad016d209
    call   QWORD PTR [rip+0x106f62]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x106f51]  # nativePush64
    call   QWORD PTR [rip+0x106f43]  # nativeCall
    movabs rcx,0x45f6d8eef34abef1
    pxor   xmm2,xmm2
    mov    edx,edi
    cvtsi2ss xmm2,DWORD PTR [rax]
    subss  xmm2,DWORD PTR [rip+0xd25cf]  # loadConfig
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm1,DWORD PTR [rip+0xd2456]  # loadConfig
    lea    rdx,[rip+0x10600b]  # C+0x348
    movss  xmm0,DWORD PTR [rsp+0xd0]
    lea    r8,[rsp+0xe0]
    movss  xmm3,DWORD PTR [rip+0xd2542]  # loadConfig
    lea    rcx,[rdx-0x20]
    mov    DWORD PTR [rsp+0xe4],0x0
    mov    DWORD PTR [rsp+0xec],0x0
    mulss  xmm0,xmm1
    mov    DWORD PTR [rsp+0xf4],0x0
    mulss  xmm12,xmm1
    mulss  xmm11,xmm1
    addss  xmm0,xmm6
    addss  xmm12,xmm7
    addss  xmm11,xmm8
    movss  DWORD PTR [rsp+0xf0],xmm0
    movss  xmm0,DWORD PTR [rip+0xd2390]  # loadConfig
    movss  DWORD PTR [rsp+0xe0],xmm12
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  DWORD PTR [rsp+0xe8],xmm11
    call ptfxAt_3280
    movabs rcx,0xfd55e49555e017cf
    call   QWORD PTR [rip+0x106e7d]  # nativeInit
    lea    rcx,[rip+0xc86e7]  # __data_end__+0x471
    call   QWORD PTR [rip+0x106e68]  # nativePush64
    mov    ecx,0x3e800000
    call   QWORD PTR [rip+0x106e5d]  # nativePush64
    call   QWORD PTR [rip+0x106e4f]  # nativeCall
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1fda8:
    add    rbx,0x4
    cmp    rbp,rbx
    jne L1fab0
L1fdb5:
    test   r13,r13
    je L1f5ed
    mov    rdx,QWORD PTR [rsp+0xb0]
    mov    rcx,r13
    movups xmm6,XMMWORD PTR [rsp+0x100]
    movups xmm7,XMMWORD PTR [rsp+0x110]
    movups xmm8,XMMWORD PTR [rsp+0x120]
    movups xmm9,XMMWORD PTR [rsp+0x130]
    sub    rdx,r13
    movups xmm10,XMMWORD PTR [rsp+0x140]
    movups xmm11,XMMWORD PTR [rsp+0x150]
    movups xmm12,XMMWORD PTR [rsp+0x160]
    movups xmm13,XMMWORD PTR [rsp+0x170]
    add    rsp,0x188
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    jmp start_of_game+927136  # operator delete
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1fe30:
    pxor   xmm0,xmm0
    mov    edx,0x1
    jmp L1f877
    xchg   ax,ax
L1fe40:
    mov    r9d,0xfa0
    mov    r8d,0xfa0
    mov    edx,esi
    movabs rcx,0xae99fb955581844a
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm2,DWORD PTR [rip+0x105dcf]  # C+0x294
    movups xmm3,xmm11
    movss  xmm0,DWORD PTR [rip+0x105dc7]  # C+0x298
    mov    edx,esi
    movabs rcx,0x1c99bb7b6e96d16f
    mulss  xmm3,xmm2
    mulss  xmm2,xmm12
    mulss  xmm0,xmm13
    mulss  xmm3,xmm13
    mulss  xmm2,xmm13
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    mulss  xmm13,DWORD PTR [rip+0xd223b]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0x0
    xor    r9d,r9d
    mov    edx,esi
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    cvttss2si r8d,xmm13
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    lea    rbp,[rsp+0xe0]
    mov    r9d,0x1
    mov    r8d,esi
    movabs rdx,0x3fef770d40960d5a
    mov    rcx,rbp
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rip+0xd21db]  # loadConfig
    lea    rdx,[rip+0x105de4]  # C+0x348
    movss  xmm3,DWORD PTR [rip+0xd2284]  # loadConfig
    mov    r8,rbp
    lea    rcx,[rdx-0x20]
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    movss  xmm2,DWORD PTR [rip+0xd237e]  # loadConfig
    lea    rdx,[rip+0xc8538]  # __data_end__+0x471
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    movss  xmm1,DWORD PTR [rip+0xd215c]  # loadConfig
    lea    rcx,[rip+0xd1959]  # __data_end__+0x98b0
    call sfx_1b0b0
    jmp L1fa2c
L1ff61:
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0x3317dedb88c95038
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    je L1fa40
    mov    DWORD PTR [rip+0x10554a],0x0  # g_target
    jmp L1fa40
    nop
L1ff90:
    movups xmm2,xmm10
    movups xmm1,xmm9
    call vnorm_2500
    movss  xmm12,DWORD PTR [rsp+0xc0]
    movss  xmm11,DWORD PTR [rsp+0xc8]
    jmp L1f90a
L1ffb6:
    mov    rcx,QWORD PTR [rsp+0x90]
    mov    rbx,rax
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L1ffb6

# RVA 01ffd0  shockwave(int, float, float, float, int, float, bool)
shockwave_1ffd0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x128
    movups XMMWORD PTR [rsp+0x80],xmm6
    movups XMMWORD PTR [rsp+0x90],xmm7
    movups XMMWORD PTR [rsp+0xa0],xmm8
    movups XMMWORD PTR [rsp+0xb0],xmm9
    movups XMMWORD PTR [rsp+0xc0],xmm10
    movups XMMWORD PTR [rsp+0xd0],xmm11
    movups XMMWORD PTR [rsp+0xe0],xmm12
    movups XMMWORD PTR [rsp+0xf0],xmm13
    movups XMMWORD PTR [rsp+0x100],xmm14
    movups XMMWORD PTR [rsp+0x110],xmm15
    mov    ebx,DWORD PTR [rsp+0x1a0]
    mov    esi,DWORD PTR [rsp+0x190]
    movss  xmm7,DWORD PTR [rsp+0x198]
    mov    r14d,ebx
    movups xmm9,xmm1
    movups xmm13,xmm2
    movups xmm14,xmm3
    mov    ebp,ecx
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x106b8d]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x106b7d]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x106b72]  # nativePush64
    call   QWORD PTR [rip+0x106b64]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xd2234]  # loadConfig
    movss  xmm11,DWORD PTR [rax]
    movss  xmm10,DWORD PTR [rax+0x8]
    movss  xmm12,DWORD PTR [rax+0x10]
    test   bl,bl
    je L200b1
    movss  xmm1,DWORD PTR [rip+0xd1ffb]  # loadConfig
L200b1:
    lea    rcx,[rip+0xd192f]  # __data_end__+0x99e7
    movups xmm6,xmm12
    movabs rdi,0xe3ad2bdbaee269ac
    call sfx_1b0b0
    subss  xmm6,DWORD PTR [rip+0xd2045]  # loadConfig
    mov    rcx,rdi
    call   QWORD PTR [rip+0x106b24]  # nativeInit
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x106b11]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x106b06]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x106afc]  # nativePush64
    mov    ecx,esi
    call   QWORD PTR [rip+0x106af4]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106aec]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x106ae1]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106ad9]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x106acf]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106ac7]  # nativePush64
    call   QWORD PTR [rip+0x106ab9]  # nativeCall
    test   bl,bl
    jne L20908
L2013f:
    lea    r15,[rsp+0x60]
    mov    rcx,r15
    call allPeds_6d40
    mov    r13,QWORD PTR [rsp+0x60]
    mov    r12,QWORD PTR [rsp+0x68]
    mov    rbx,r13
    cmp    r12,r13
    je L2034d
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L20168:
    mov    esi,DWORD PTR [rbx]
    cmp    ebp,esi
    je L20340
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x106a7e]  # nativeInit
    mov    edi,esi
    mov    rcx,rdi
    call   QWORD PTR [rip+0x106a6b]  # nativePush64
    call   QWORD PTR [rip+0x106a5d]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L20340
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x106a53]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x106a42]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x106a37]  # nativePush64
    call   QWORD PTR [rip+0x106a29]  # nativeCall
    movss  xmm7,DWORD PTR [rax+0x8]
    movss  xmm8,DWORD PTR [rax]
    movss  xmm0,DWORD PTR [rax+0x10]
    subss  xmm7,xmm10
    subss  xmm8,xmm11
    subss  xmm0,xmm12
    movups xmm6,xmm8
    movups xmm1,xmm7
    mulss  xmm6,xmm8
    mulss  xmm1,xmm7
    mulss  xmm0,xmm0
    addss  xmm6,xmm1
    addss  xmm6,xmm0
    sqrtss xmm6,xmm6
    comiss xmm6,xmm9
    ja L20340
    movss  xmm5,DWORD PTR [rip+0xd2105]  # loadConfig
    comiss xmm5,xmm6
    ja L20340
    movups xmm0,xmm6
    movss  xmm5,DWORD PTR [rip+0xd1e81]  # loadConfig
    movabs rcx,0xae99fb955581844a
    divss  xmm0,xmm9
    subss  xmm5,xmm0
    movups xmm15,xmm5
    movss  DWORD PTR [rsp+0x5c],xmm5
    mulss  xmm15,xmm13
    call   QWORD PTR [rip+0x1069ad]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10699c]  # nativePush64
    mov    ecx,0x9c4
    call   QWORD PTR [rip+0x106991]  # nativePush64
    mov    ecx,0x9c4
    call   QWORD PTR [rip+0x106986]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10697e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106976]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10696e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106966]  # nativePush64
    call   QWORD PTR [rip+0x106958]  # nativeCall
    comiss xmm6,DWORD PTR [rip+0xd1e09]  # loadConfig
    ja L20880
    pxor   xmm7,xmm7
    movups xmm8,xmm7
L202ad:
    movss  xmm6,DWORD PTR [rsp+0x5c]
    mulss  xmm7,xmm15
    movabs rcx,0x1c99bb7b6e96d16f
    mulss  xmm8,xmm15
    mulss  xmm6,xmm14
    addss  xmm6,DWORD PTR [rip+0xd1f64]  # loadConfig
    call   QWORD PTR [rip+0x106926]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x106915]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x10690a]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x106900]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x1068f6]  # nativePush64
    call   QWORD PTR [rip+0x1068e8]  # nativeCall
    test   r14b,r14b
    je L20340
    mulss  xmm15,DWORD PTR [rip+0xd1e7e]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0x0
    xor    r9d,r9d
    mov    edx,esi
    mov    DWORD PTR [rsp+0x20],0x0
    movabs rcx,0x697157ced63f18d4
    cvttss2si r8d,xmm15
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    nop
L20340:
    add    rbx,0x4
    cmp    r12,rbx
    jne L20168
L2034d:
    test   r13,r13
    je L20362
    mov    rdx,QWORD PTR [rsp+0x70]
    mov    rcx,r13
    sub    rdx,r13
    call start_of_game+927136  # operator delete
L20362:
    mov    rcx,r15
    call allVehicles_6e20
    mov    rbp,QWORD PTR [rsp+0x60]
    mov    rdi,QWORD PTR [rsp+0x68]
    mov    rbx,rbp
    cmp    rdi,rbp
    je L2056d
    movss  xmm6,DWORD PTR [rip+0xd1f94]  # loadConfig
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L20390:
    movabs rcx,0x7239b21a38f536ba
    mov    r12d,DWORD PTR [rbx]
    call   QWORD PTR [rip+0x10685d]  # nativeInit
    mov    esi,r12d
    mov    rcx,rsi
    call   QWORD PTR [rip+0x106849]  # nativePush64
    call   QWORD PTR [rip+0x10683b]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L20560
    cmp    DWORD PTR [rip+0x10513a],r12d  # g_carried
    je L20560
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x106824]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x106813]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x106808]  # nativePush64
    call   QWORD PTR [rip+0x1067fa]  # nativeCall
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm3,DWORD PTR [rax]
    movss  xmm2,DWORD PTR [rax+0x10]
    subss  xmm1,xmm10
    subss  xmm3,xmm11
    subss  xmm2,xmm12
    movups xmm0,xmm3
    movups xmm4,xmm1
    mulss  xmm0,xmm3
    mulss  xmm4,xmm1
    mulss  xmm2,xmm2
    addss  xmm0,xmm4
    addss  xmm0,xmm2
    sqrtss xmm0,xmm0
    comiss xmm0,xmm9
    ja L20560
    comiss xmm6,xmm0
    ja L20560
    movups xmm2,xmm0
    movss  xmm4,DWORD PTR [rip+0xd1c5d]  # loadConfig
    comiss xmm0,DWORD PTR [rip+0xd1c52]  # loadConfig
    divss  xmm2,xmm9
    subss  xmm4,xmm2
    movups xmm2,xmm13
    mulss  xmm2,xmm4
    jbe L20860
    movss  xmm5,DWORD PTR [rip+0xd1c37]  # loadConfig
    divss  xmm5,xmm0
    mulss  xmm3,xmm5
    mulss  xmm1,xmm5
    movups xmm0,xmm3
L20484:
    mulss  xmm1,xmm2
    movss  xmm3,DWORD PTR [rip+0xd1d2c]  # loadConfig
    movss  xmm15,DWORD PTR [rip+0xd1e2f]  # loadConfig
    movabs rcx,0xc5f68be9613e2d18
    mulss  xmm0,xmm2
    mulss  xmm15,xmm14
    mulss  xmm1,xmm3
    movups xmm7,xmm0
    mulss  xmm15,xmm4
    mulss  xmm7,xmm3
    movups xmm8,xmm1
    call   QWORD PTR [rip+0x10673a]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x106729]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10671e]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x106714]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x106709]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x1066fe]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1066f6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1066ee]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1066e6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1066de]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1066d6]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1066cb]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1066c0]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1066b8]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1066ad]  # nativePush64
    call   QWORD PTR [rip+0x10669f]  # nativeCall
    test   r14b,r14b
    jne L208a0
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L20560:
    add    rbx,0x4
    cmp    rdi,rbx
    jne L20390
L2056d:
    test   rbp,rbp
    je L20582
    mov    rdx,QWORD PTR [rsp+0x70]
    mov    rcx,rbp
    sub    rdx,rbp
    call start_of_game+927136  # operator delete
L20582:
    lea    rbx,[rip+0x101c57]  # allObjects
    mov    edx,0x400
    mov    rcx,rbx
    call   QWORD PTR [rip+0x106641]  # worldGetAllObjects
    pxor   xmm0,xmm0
    mov    QWORD PTR [rsp+0x70],0x0
    movsxd rbp,eax
    movups XMMWORD PTR [rsp+0x60],xmm0
    movabs rax,0x7ffffffffffffffc
    shl    rbp,0x2
    cmp    rax,rbp
    jb L209dc
    test   rbp,rbp
    je L20970
    mov    rcx,rbp
    call start_of_game+927200  # operator new
    lea    rdi,[rax+rbp*1]
    mov    QWORD PTR [rsp+0x60],rax
    mov    r12,rax
    mov    QWORD PTR [rsp+0x70],rdi
    cmp    rbp,0x4
    jle L2094e
    mov    r8,rbp
    mov    rdx,rbx
    mov    rcx,rax
    call start_of_game+249088  # memcpy
    mov    QWORD PTR [rsp+0x68],rdi
    cmp    rdi,r12
    je L207e5
L2060b:
    movss  xmm6,DWORD PTR [rip+0xd1afd]  # loadConfig
    mov    rbx,r12
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L20620:
    movabs rcx,0x7239b21a38f536ba
    mov    r13d,DWORD PTR [rbx]
    call   QWORD PTR [rip+0x1065cd]  # nativeInit
    mov    esi,r13d
    mov    rcx,rsi
    call   QWORD PTR [rip+0x1065b9]  # nativePush64
    call   QWORD PTR [rip+0x1065ab]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L207d8
    cmp    DWORD PTR [rip+0x104eaa],r13d  # g_carried
    je L207d8
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x106594]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x106583]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x106578]  # nativePush64
    call   QWORD PTR [rip+0x10656a]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm3,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rax+0x10]
    subss  xmm2,xmm10
    subss  xmm3,xmm11
    subss  xmm1,xmm12
    movups xmm0,xmm3
    movups xmm4,xmm2
    mulss  xmm0,xmm3
    mulss  xmm4,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm4
    addss  xmm0,xmm1
    movups xmm1,xmm9
    mulss  xmm1,xmm6
    sqrtss xmm0,xmm0
    comiss xmm0,xmm1
    ja L207d8
    movss  xmm5,DWORD PTR [rip+0xd1c42]  # loadConfig
    comiss xmm5,xmm0
    ja L207d8
    movups xmm1,xmm0
    comiss xmm0,DWORD PTR [rip+0xd19bb]  # loadConfig
    movss  xmm15,DWORD PTR [rip+0xd19b6]  # loadConfig
    divss  xmm1,xmm9
    subss  xmm15,xmm1
    movups xmm1,xmm13
    mulss  xmm1,xmm15
    jbe L20870
    movss  xmm4,DWORD PTR [rip+0xd1995]  # loadConfig
    divss  xmm4,xmm0
    mulss  xmm2,xmm4
    mulss  xmm3,xmm4
    movups xmm8,xmm2
L20727:
    mulss  xmm15,xmm14
    movups xmm7,xmm3
    movabs rcx,0xc5f68be9613e2d18
    mulss  xmm8,xmm1
    mulss  xmm7,xmm1
    call   QWORD PTR [rip+0x1064b8]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x1064a7]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10649c]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x106492]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x106487]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x10647c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106474]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10646c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106464]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10645c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106454]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x106449]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10643e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x106436]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10642b]  # nativePush64
    call   QWORD PTR [rip+0x10641d]  # nativeCall
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L207d8:
    add    rbx,0x4
    cmp    rdi,rbx
    jne L20620
L207e5:
    movups xmm6,XMMWORD PTR [rsp+0x80]
    mov    rdx,rbp
    mov    rcx,r12
    movups xmm7,XMMWORD PTR [rsp+0x90]
    movups xmm8,XMMWORD PTR [rsp+0xa0]
    movups xmm9,XMMWORD PTR [rsp+0xb0]
    movups xmm10,XMMWORD PTR [rsp+0xc0]
    movups xmm11,XMMWORD PTR [rsp+0xd0]
    movups xmm12,XMMWORD PTR [rsp+0xe0]
    movups xmm13,XMMWORD PTR [rsp+0xf0]
    movups xmm14,XMMWORD PTR [rsp+0x100]
    movups xmm15,XMMWORD PTR [rsp+0x110]
    add    rsp,0x128
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L20860:
    pxor   xmm1,xmm1
    movups xmm0,xmm1
    jmp L20484
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L20870:
    pxor   xmm8,xmm8
    movups xmm3,xmm8
    jmp L20727
    xchg   ax,ax
L20880:
    movss  xmm0,DWORD PTR [rip+0xd1824]  # loadConfig
    divss  xmm0,xmm6
    mulss  xmm7,xmm0
    mulss  xmm8,xmm0
    jmp L202ad
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L208a0:
    movabs rcx,0xeef059fad016d209
    call   QWORD PTR [rip+0x106350]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10633f]  # nativePush64
    call   QWORD PTR [rip+0x106331]  # nativeCall
    movabs rcx,0x45f6d8eef34abef1
    pxor   xmm15,xmm15
    cvtsi2ss xmm15,DWORD PTR [rax]
    subss  xmm15,DWORD PTR [rip+0xd1adc]  # loadConfig
    call   QWORD PTR [rip+0x10631e]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10630d]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x106302]  # nativePush64
    call   QWORD PTR [rip+0x1062f4]  # nativeCall
    jmp L20560
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L20908:
    mov    DWORD PTR [rsp+0x48],0x0
    movups xmm3,xmm6
    movups xmm2,xmm10
    movups xmm1,xmm11
    mov    DWORD PTR [rsp+0x38],0x0
    mov    rcx,rdi
    mov    DWORD PTR [rsp+0x30],0x1
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x1b
    movss  DWORD PTR [rsp+0x40],xmm7
    call start_of_game+251200  # void invoke<void, float, float, float, int, float, bool, bool, f
    jmp L2013f
L2094e:
    mov    eax,DWORD PTR [rip+0x10188c]  # allObjects
    mov    QWORD PTR [rsp+0x68],rdi
    mov    DWORD PTR [r12],eax
    cmp    rdi,r12
    jne L2060b
    jmp L207e5
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L20970:
    movups xmm6,XMMWORD PTR [rsp+0x80]
    movups xmm7,XMMWORD PTR [rsp+0x90]
    movups xmm8,XMMWORD PTR [rsp+0xa0]
    movups xmm9,XMMWORD PTR [rsp+0xb0]
    movups xmm10,XMMWORD PTR [rsp+0xc0]
    movups xmm11,XMMWORD PTR [rsp+0xd0]
    movups xmm12,XMMWORD PTR [rsp+0xe0]
    movups xmm13,XMMWORD PTR [rsp+0xf0]
    movups xmm14,XMMWORD PTR [rsp+0x100]
    movups xmm15,XMMWORD PTR [rsp+0x110]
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
L209dc:
    lea    rcx,[rip+0xc7a5d]  # __data_end__+0x440
    call start_of_game+933824  # std::__throw_length_error
L209e8:
    mov    rbx,rax
    mov    rcx,r15
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L209e8
    jmp L209e8
    mov    rbx,rax
    mov    rcx,r15
    call start_of_game+674400  # std::_Vector_base<int, std::allocator<int> >::~_Vector_base
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    xchg   ax,ax
