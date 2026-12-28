
# RVA 01b290  startTakedown(int, int, Cfg::Pair const&, bool)
startTakedown_1b290:
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xb0
    movups XMMWORD PTR [rsp+0x60],xmm6
    movups XMMWORD PTR [rsp+0x70],xmm7
    movups XMMWORD PTR [rsp+0x80],xmm8
    movups XMMWORD PTR [rsp+0x90],xmm9
    movups XMMWORD PTR [rsp+0xa0],xmm10
    lea    rax,[rip+0xd63fd]  # __data_end__+0x96ca
    lea    rsi,[rip+0xd63ed]  # __data_end__+0x96c1
    test   r9b,r9b
    mov    ebp,edx
    lea    rdx,[rip+0xd50c1]  # __data_end__+0x83a1
    mov    r12d,ecx
    cmovne rsi,rax
    lea    rax,[rip+0xd63e5]  # __data_end__+0x96d3
    mov    rbx,r8
    mov    edi,r9d
    cmovne rdx,rax
    mov    rcx,rsi
    call cdBlocked_13800
    test   al,al
    je L1b340
L1b304:
    movups xmm6,XMMWORD PTR [rsp+0x60]
    movups xmm7,XMMWORD PTR [rsp+0x70]
    movups xmm8,XMMWORD PTR [rsp+0x80]
    movups xmm9,XMMWORD PTR [rsp+0x90]
    movups xmm10,XMMWORD PTR [rsp+0xa0]
    add    rsp,0xb0
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    ret
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1b340:
    mov    rcx,rbx
    call animState_14550
    cmp    eax,0x1
    je L1b3a0
    cmp    eax,0xffffffff
    jne L1b304
    cmp    BYTE PTR [rip+0x10a715],0x0  # C+0xce
    je L1b304
    movups xmm6,XMMWORD PTR [rsp+0x60]
    movups xmm7,XMMWORD PTR [rsp+0x70]
    lea    rcx,[rip+0xd6504]  # __data_end__+0x9870
    movups xmm8,XMMWORD PTR [rsp+0x80]
    movups xmm9,XMMWORD PTR [rsp+0x90]
    movups xmm10,XMMWORD PTR [rsp+0xa0]
    add    rsp,0xb0
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    jmp notify_2670
    nop    DWORD PTR [rax]
L1b3a0:
    test   dil,dil
    mov    edx,DWORD PTR [rip+0x10b41b]  # C+0xe24
    mov    rcx,rsi
    mov    r13d,r12d
    cmovne edx,DWORD PTR [rip+0x10b412]  # C+0xe28
    movabs rsi,0x3fef770d40960d5a
    call cdStart_14420
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10b832]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x10b821]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10b816]  # nativePush64
    call   QWORD PTR [rip+0x10b808]  # nativeCall
    mov    rcx,rsi
    mov    esi,ebp
    movss  xmm7,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x8]
    call   QWORD PTR [rip+0x10b803]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10b7f2]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10b7e7]  # nativePush64
    call   QWORD PTR [rip+0x10b7d9]  # nativeCall
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm0,DWORD PTR [rax]
    subss  xmm1,xmm8
    subss  xmm0,xmm7
    xorps  xmm0,XMMWORD PTR [rip+0xd6c90]  # loadConfig
    call start_of_game+210784  # atan2f
    mulss  xmm0,DWORD PTR [rip+0xd6eb3]  # loadConfig
    mov    eax,DWORD PTR [rip+0x10a0e5]  # g_flight
    movups xmm6,xmm0
    test   eax,eax
    jne L1b760
L1b44e:
    movabs r14,0x8e2530aa8ada980e
    mov    rcx,r14
    call   QWORD PTR [rip+0x10b79f]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x10b78e]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10b784]  # nativePush64
    call   QWORD PTR [rip+0x10b776]  # nativeCall
    movabs rcx,0xaaa34f8a7cb32098
    call   QWORD PTR [rip+0x10b776]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10b765]  # nativePush64
    call   QWORD PTR [rip+0x10b757]  # nativeCall
    addss  xmm6,DWORD PTR [rip+0xd6e7f]  # loadConfig
    mov    rcx,r14
    movabs r14,0x1c99bb7b6e96d16f
    call   QWORD PTR [rip+0x10b74c]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10b73b]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10b731]  # nativePush64
    call   QWORD PTR [rip+0x10b723]  # nativeCall
    mov    rcx,r14
    call   QWORD PTR [rip+0x10b72a]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x10b719]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b711]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b709]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b701]  # nativePush64
    call   QWORD PTR [rip+0x10b6f3]  # nativeCall
    mov    rcx,r14
    call   QWORD PTR [rip+0x10b6fa]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10b6e9]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b6e1]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b6d9]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b6d1]  # nativePush64
    call   QWORD PTR [rip+0x10b6c3]  # nativeCall
    movabs rcx,0xa794a5a57f8df91
    call   QWORD PTR [rip+0x10b6c3]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x10b6b2]  # nativePush64
    call   QWORD PTR [rip+0x10b6a4]  # nativeCall
    movabs rcx,0x3fef770d40960d5a
    movss  xmm10,DWORD PTR [rax+0x8]
    movss  xmm6,DWORD PTR [rax]
    call   QWORD PTR [rip+0x10b69a]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10b689]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10b67e]  # nativePush64
    call   QWORD PTR [rip+0x10b670]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xd6d9c]  # loadConfig
    movups xmm0,xmm10
    movabs rcx,0x239a3351ac1da385
    movss  xmm9,DWORD PTR [rax+0x10]
    mulss  xmm0,xmm1
    mulss  xmm6,xmm1
    addss  xmm8,xmm0
    call   QWORD PTR [rip+0x10b651]  # nativeInit
    addss  xmm6,xmm7
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10b63c]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10b632]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x10b627]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x10b61c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b614]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b60c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b604]  # nativePush64
    call   QWORD PTR [rip+0x10b5f6]  # nativeCall
    mov    eax,DWORD PTR [rip+0x10a884]  # C+0x4e4
    mov    edx,r12d
    movss  xmm7,DWORD PTR [rip+0xd6d01]  # loadConfig
    movss  xmm6,DWORD PTR [rip+0xd6c0d]  # loadConfig
    mov    DWORD PTR [rsp+0x58],0x0
    movabs r12,0xea47fe3719165b94
    lea    esi,[rax+rax*1]
    mov    DWORD PTR [rsp+0x50],0x0
    mov    rcx,r12
    mov    DWORD PTR [rsp+0x30],esi
    add    esi,0xc8
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    movss  DWORD PTR [rsp+0x28],xmm7
    movss  DWORD PTR [rsp+0x20],xmm6
    mov    r9,QWORD PTR [rbx+0x20]
    mov    r8,QWORD PTR [rbx]
    call start_of_game+251568  # void invoke<void, int, char const*, char const*, float, float, i
    mov    DWORD PTR [rsp+0x58],0x0
    mov    edx,ebp
    mov    rcx,r12
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],esi
    movss  DWORD PTR [rsp+0x28],xmm7
    movss  DWORD PTR [rsp+0x20],xmm6
    mov    r9,QWORD PTR [rbx+0x40]
    mov    r8,QWORD PTR [rbx]
    call start_of_game+251568  # void invoke<void, int, char const*, char const*, float, float, i
    lea    rdx,[rbx+0x40]
    lea    rcx,[rip+0x109ddf]  # g_sceneVictimAnim
    mov    DWORD PTR [rip+0x109e01],ebp  # g_sceneVictim
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    call   QWORD PTR [rip+0x10fd3e]  # __imp_GetTickCount
    mov    BYTE PTR [rip+0x109db8],dil  # g_takedownIsUppercut
    movabs rcx,0xfd55e49555e017cf
    mov    DWORD PTR [rip+0x109ddb],eax  # g_sceneStart
    mov    BYTE PTR [rip+0x109dd0],0x1  # g_inTakedown
    call   QWORD PTR [rip+0x10b50a]  # nativeInit
    lea    rcx,[rip+0xccd74]  # __data_end__+0x471
    call   QWORD PTR [rip+0x10b4f5]  # nativePush64
    mov    ecx,0x3e4ccccd
    call   QWORD PTR [rip+0x10b4ea]  # nativePush64
    call   QWORD PTR [rip+0x10b4dc]  # nativeCall
    nop
    movups xmm6,XMMWORD PTR [rsp+0x60]
    movss  xmm1,DWORD PTR [rip+0xd698a]  # loadConfig
    lea    rcx,[rip+0xd6187]  # __data_end__+0x98b0
    movups xmm8,XMMWORD PTR [rsp+0x80]
    movups xmm7,XMMWORD PTR [rsp+0x70]
    movups xmm9,XMMWORD PTR [rsp+0x90]
    movups xmm10,XMMWORD PTR [rsp+0xa0]
    add    rsp,0xb0
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    jmp sfx_1b0b0
    nop
L1b760:
    xor    edx,edx
    mov    ecx,r12d
    call endFlight_17750
    jmp L1b44e
    nop

# RVA 01b770  beginFlight(int) [clone .part.0]
beginFlight_1b770:
    push   rsi
    push   rbx
    sub    rsp,0x68
    mov    DWORD PTR [rip+0x109da8],0x1  # g_flight
    mov    ebx,ecx
    movabs rcx,0x4805d2b1d8cf94a9
    call   QWORD PTR [rip+0x10b46e]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10b45d]  # nativePush64
    call   QWORD PTR [rip+0x10b44f]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xd69eb]  # loadConfig
    mov    rdx,QWORD PTR [rax+0x8]
    mov    rcx,QWORD PTR [rax]
    movss  xmm0,DWORD PTR [rax+0x10]
    mov    eax,DWORD PTR [rax+0x14]
    mov    QWORD PTR [rip+0x109d59],rdx  # g_vel+0x8
    mov    DWORD PTR [rip+0x109d5f],eax  # g_vel+0x14
    mov    QWORD PTR [rip+0x109d44],rcx  # g_vel
    call start_of_game+209728  # fmaxf
    movabs rcx,0x4a4722448f18eef5
    movss  DWORD PTR [rip+0x109d3d],xmm0  # g_vel+0x10
    call   QWORD PTR [rip+0x10b417]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10b406]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10b3fe]  # nativePush64
    call   QWORD PTR [rip+0x10b3f0]  # nativeCall
    movabs rcx,0xa50a1eedad01e65
    call   QWORD PTR [rip+0x10b3f0]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10b3df]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10b3d4]  # nativePush64
    call   QWORD PTR [rip+0x10b3c6]  # nativeCall
    mov    eax,DWORD PTR [rip+0x109cd0]  # g_carried
    test   eax,eax
    je L1b850
L1b834:
    movss  xmm1,DWORD PTR [rip+0xd6870]  # loadConfig
    lea    rcx,[rip+0xd6079]  # __data_end__+0x98bc
    add    rsp,0x68
    pop    rbx
    pop    rsi
    jmp sfx_1b0b0
    xchg   ax,ax
L1b850:
    movabs rcx,0xe1ef3c1216aff2cd
    call   QWORD PTR [rip+0x10b3a0]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10b38f]  # nativePush64
    call   QWORD PTR [rip+0x10b381]  # nativeCall
    lea    rcx,[rip+0x10b12a]  # C+0x1000
    call animState_14550
    cmp    eax,0x1
    jne L1b834
    mov    DWORD PTR [rsp+0x58],0x0
    mov    r9,QWORD PTR [rip+0x10b131]  # C+0x1020
    mov    edx,ebx
    movabs rcx,0xea47fe3719165b94
    mov    DWORD PTR [rsp+0x50],0x0
    mov    r8,QWORD PTR [rip+0x10b0f6]  # C+0x1000
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x2bc
    mov    DWORD PTR [rsp+0x28],0xc1000000
    mov    DWORD PTR [rsp+0x20],0x41000000
    call start_of_game+251568  # void invoke<void, int, char const*, char const*, float, float, i
    call   QWORD PTR [rip+0x10fb2b]  # __imp_GetTickCount
    add    eax,0x2bc
    mov    DWORD PTR [rip+0x1099e0],eax  # g_animLockUntil
    jmp L1b834
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]

# RVA 01b900  startPiledrive(int, int)
startPiledrive_1b900:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x98
    mov    esi,ecx
    mov    ebx,edx
    test   edx,edx
    jne L1b920
L1b913:
    add    rsp,0x98
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    nop
L1b920:
    movabs rcx,0x7239b21a38f536ba
    mov    edi,ebx
    call   QWORD PTR [rip+0x10b2ce]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10b2bd]  # nativePush64
    call   QWORD PTR [rip+0x10b2af]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L1b913
    lea    rbp,[rip+0xd5d40]  # __data_end__+0x968e
    lea    rdx,[rip+0xd4a8a]  # __data_end__+0x83df
    mov    rcx,rbp
    call cdBlocked_13800
    test   al,al
    jne L1b913
    mov    edx,DWORD PTR [rip+0x10ae55]  # C+0xe1c
    mov    rcx,rbp
    call cdStart_14420
    mov    BYTE PTR [rip+0x109a92],0x1  # g_piledrive
    mov    DWORD PTR [rip+0x109a84],0x0  # g_pdPhase
    call   QWORD PTR [rip+0x10fa8a]  # __imp_GetTickCount
    mov    DWORD PTR [rip+0x109a70],ebx  # g_pdVictim
    movabs rcx,0xaaa34f8a7cb32098
    mov    DWORD PTR [rip+0x109a64],eax  # g_pdStart
    call   QWORD PTR [rip+0x10b25e]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10b24d]  # nativePush64
    call   QWORD PTR [rip+0x10b23f]  # nativeCall
    movabs rcx,0x3f428d08be5aae31
    call   QWORD PTR [rip+0x10b23f]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x10b22f]  # nativePush64
    mov    ecx,0x60f2
    call   QWORD PTR [rip+0x10b224]  # nativePush64
    call   QWORD PTR [rip+0x10b216]  # nativeCall
    mov    r8d,esi
    mov    edx,ebx
    movabs rcx,0x6b9bbd38ab0796df
    mov    r9d,DWORD PTR [rax]
    mov    DWORD PTR [rsp+0x78],0x1
    mov    DWORD PTR [rsp+0x80],0x0
    mov    DWORD PTR [rsp+0x70],0x2
    mov    DWORD PTR [rsp+0x68],0x1
    mov    DWORD PTR [rsp+0x60],0x0
    mov    DWORD PTR [rsp+0x58],0x0
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x43340000
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0xbecccccd
    mov    DWORD PTR [rsp+0x28],0x3f666666
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253248  # void invoke<void, int, int, int, float, float, float, float, flo
    mov    eax,DWORD PTR [rip+0x109ac6]  # g_flight
    test   eax,eax
    je L1baa0
L1ba66:
    movss  xmm1,DWORD PTR [rip+0xd67be]  # loadConfig
    lea    rcx,[rip+0xd5e4f]  # __data_end__+0x98c4
    call sfx_1b0b0
    cmp    BYTE PTR [rip+0x109fed],0x0  # C+0xce
    je L1b913
    lea    rcx,[rip+0xd5e45]  # __data_end__+0x98d3
    add    rsp,0x98
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    jmp notify_2670
    xchg   ax,ax
L1baa0:
    mov    ecx,esi
    call beginFlight_1b770
    jmp L1ba66
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 01bab0  execApproach(int, ApproachAct, int)
execApproach_1bab0:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x78
    movups XMMWORD PTR [rsp+0x20],xmm6
    movups XMMWORD PTR [rsp+0x30],xmm7
    movups XMMWORD PTR [rsp+0x40],xmm8
    movups XMMWORD PTR [rsp+0x50],xmm9
    movups XMMWORD PTR [rsp+0x60],xmm10
    mov    edi,ecx
    mov    esi,edx
    mov    ebx,r8d
    test   r8d,r8d
    jne L1bb08
L1bae0:
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    movups xmm9,XMMWORD PTR [rsp+0x50]
    movups xmm10,XMMWORD PTR [rsp+0x60]
    add    rsp,0x78
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    nop    DWORD PTR [rax]
L1bb08:
    movabs rcx,0x7239b21a38f536ba
    mov    ebp,ebx
    call   QWORD PTR [rip+0x10b0e6]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10b0d5]  # nativePush64
    call   QWORD PTR [rip+0x10b0c7]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L1bae0
    cmp    esi,0x2
    je L1bbb0
    cmp    esi,0x3
    je L1bb80
    mov    r9d,0x1
    lea    r8,[rip+0x10a2d2]  # C+0x478
    cmp    esi,0x1
    jne L1bae0
L1bb4b:
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    mov    edx,ebx
    mov    ecx,edi
    movups xmm8,XMMWORD PTR [rsp+0x40]
    movups xmm9,XMMWORD PTR [rsp+0x50]
    movups xmm10,XMMWORD PTR [rsp+0x60]
    add    rsp,0x78
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    jmp startTakedown_1b290
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1bb80:
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    mov    edx,ebx
    mov    ecx,edi
    movups xmm8,XMMWORD PTR [rsp+0x40]
    movups xmm9,XMMWORD PTR [rsp+0x50]
    movups xmm10,XMMWORD PTR [rsp+0x60]
    add    rsp,0x78
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    jmp startPiledrive_1b900
    nop    DWORD PTR [rax]
L1bbb0:
    movabs rcx,0xa794a5a57f8df91
    movabs rsi,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x10b036]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10b025]  # nativePush64
    call   QWORD PTR [rip+0x10b017]  # nativeCall
    mov    rcx,rsi
    movss  xmm7,DWORD PTR [rax]
    movss  xmm6,DWORD PTR [rax+0x8]
    call   QWORD PTR [rip+0x10b015]  # nativeInit
    mov    ecx,edi
    call   QWORD PTR [rip+0x10b005]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10affa]  # nativePush64
    call   QWORD PTR [rip+0x10afec]  # nativeCall
    mov    rcx,rsi
    movss  xmm8,DWORD PTR [rax]
    movss  xmm9,DWORD PTR [rax+0x8]
    movss  xmm10,DWORD PTR [rax+0x10]
    call   QWORD PTR [rip+0x10afe2]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10afd1]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10afc6]  # nativePush64
    call   QWORD PTR [rip+0x10afb8]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm0,DWORD PTR [rax]
    movss  xmm3,DWORD PTR [rax+0x10]
    subss  xmm2,xmm9
    subss  xmm0,xmm8
    subss  xmm3,xmm10
    movups xmm1,xmm0
    movups xmm4,xmm2
    mulss  xmm1,xmm0
    mulss  xmm4,xmm2
    mulss  xmm3,xmm3
    addss  xmm1,xmm4
    addss  xmm1,xmm3
    sqrtss xmm1,xmm1
    comiss xmm1,DWORD PTR [rip+0xd642e]  # loadConfig
    ja L1bcc0
L1bc7c:
    lea    rsi,[rip+0x10a14d]  # C+0x430
L1bc83:
    call start_of_game+249112  # rand
    mov    r8,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rsi+0x8]
    xor    r9d,r9d
    movabs rdx,0x4ec4ec4ec4ec4ec5
    cdqe
    sub    rcx,r8
    sar    rcx,0x3
    imul   rcx,rdx
    xor    edx,edx
    div    rcx
    lea    rax,[rdx+rdx*2]
    lea    rax,[rdx+rax*4]
    lea    r8,[r8+rax*8]
    jmp L1bb4b
    nop
L1bcc0:
    movss  xmm3,DWORD PTR [rip+0xd63e4]  # loadConfig
    lea    rsi,[rip+0x10a119]  # C+0x448
    divss  xmm3,xmm1
    pxor   xmm1,xmm1
    mulss  xmm0,xmm3
    mulss  xmm2,xmm3
    mulss  xmm0,xmm7
    mulss  xmm2,xmm6
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    comiss xmm0,DWORD PTR [rip+0xd64b2]  # loadConfig
    ja L1bc83
    jmp L1bc7c
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 01bd00  tickApproach(int)
tickApproach_1bd00:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x128
    movups XMMWORD PTR [rsp+0xc0],xmm6
    movups XMMWORD PTR [rsp+0xd0],xmm7
    movups XMMWORD PTR [rsp+0xe0],xmm8
    movups XMMWORD PTR [rsp+0xf0],xmm9
    movups XMMWORD PTR [rsp+0x100],xmm10
    movups XMMWORD PTR [rsp+0x110],xmm11
    mov    r8d,DWORD PTR [rip+0x10972a]  # g_approach
    mov    ebx,ecx
    test   r8d,r8d
    jne L1bd98
L1bd51:
    movups xmm6,XMMWORD PTR [rsp+0xc0]
    movups xmm7,XMMWORD PTR [rsp+0xd0]
    movups xmm8,XMMWORD PTR [rsp+0xe0]
    movups xmm9,XMMWORD PTR [rsp+0xf0]
    movups xmm10,XMMWORD PTR [rsp+0x100]
    movups xmm11,XMMWORD PTR [rsp+0x110]
    add    rsp,0x128
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    ret
    nop    DWORD PTR [rax]
L1bd98:
    call   QWORD PTR [rip+0x10f672]  # __imp_GetTickCount
    mov    esi,DWORD PTR [rip+0x1096cc]  # g_approachTarget
    mov    edi,eax
    test   esi,esi
    je L1bdce
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x10ae46]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x10ae36]  # nativePush64
    call   QWORD PTR [rip+0x10ae28]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    jne L1be40
L1bdce:
    cmp    BYTE PTR [rip+0x109c99],0x0  # C+0xce
    mov    DWORD PTR [rip+0x109695],0x0  # g_approach
    mov    DWORD PTR [rip+0x109687],0x0  # g_approachTarget
    je L1bd51
    movups xmm6,XMMWORD PTR [rsp+0xc0]
    lea    rcx,[rip+0xd5ae3]  # __data_end__+0x98e1
    movups xmm7,XMMWORD PTR [rsp+0xd0]
    movups xmm8,XMMWORD PTR [rsp+0xe0]
    movups xmm9,XMMWORD PTR [rsp+0xf0]
    movups xmm10,XMMWORD PTR [rsp+0x100]
    movups xmm11,XMMWORD PTR [rsp+0x110]
    add    rsp,0x128
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    jmp notify_2670
    xchg   ax,ax
L1be40:
    movabs rcx,0x3317dedb88c95038
    mov    esi,DWORD PTR [rip+0x109620]  # g_approachTarget
    call   QWORD PTR [rip+0x10adaa]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x10ad9a]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10ad8f]  # nativePush64
    call   QWORD PTR [rip+0x10ad81]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    jne L1bdce
    mov    eax,edi
    sub    eax,DWORD PTR [rip+0x1095eb]  # g_approachStart
    cmp    DWORD PTR [rip+0x10a015],eax  # C+0x4fc
    jb L1bdce
    mov    rax,QWORD PTR [rip+0xd64ec]  # loadConfig
    movdqu xmm0,XMMWORD PTR [rip+0xd6494]  # loadConfig
    mov    DWORD PTR [rsp+0xb8],0x2d
    lea    r13,[rsp+0xa0]
    mov    rsi,r13
    lea    r12,[rsp+0xbc]
    movabs rbp,0xfe99b66d079cf6bc
    mov    QWORD PTR [rsp+0xb0],rax
    movups XMMWORD PTR [rsp+0xa0],xmm0
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1bed8:
    mov    edi,DWORD PTR [rsi]
    add    rsi,0x4
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10ad19]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10ad09]  # nativePush64
    mov    ecx,edi
    call   QWORD PTR [rip+0x10ad01]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10acf6]  # nativePush64
    call   QWORD PTR [rip+0x10ace8]  # nativeCall
    cmp    r12,rsi
    jne L1bed8
    lea    rcx,[rsp+0x60]
    mov    r9d,0x1
    mov    r8d,ebx
    movabs rsi,0x3fef770d40960d5a
    mov    rdx,rsi
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    r8d,DWORD PTR [rip+0x10953c]  # g_approachTarget
    lea    rcx,[rsp+0x80]
    mov    rdx,rsi
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    pxor   xmm0,xmm0
    movss  xmm11,DWORD PTR [rsp+0x70]
    movss  xmm8,DWORD PTR [rsp+0x88]
    movss  xmm7,DWORD PTR [rsp+0x80]
    movss  xmm9,DWORD PTR [rsp+0x90]
    addss  xmm8,xmm0
    subss  xmm8,DWORD PTR [rsp+0x68]
    addss  xmm7,xmm0
    subss  xmm7,DWORD PTR [rsp+0x60]
    movups xmm1,xmm8
    mulss  xmm1,xmm8
    movups xmm10,xmm7
    mulss  xmm10,xmm7
    addss  xmm10,xmm1
    movups xmm1,xmm8
    addss  xmm0,xmm10
    movups xmm6,xmm0
    movups xmm0,xmm7
    xorps  xmm0,XMMWORD PTR [rip+0xd610b]  # loadConfig
    sqrtss xmm6,xmm6
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xd632a]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    comiss xmm6,DWORD PTR [rip+0x109eb6]  # C+0x4f8
    ja L1c0f0
    mov    DWORD PTR [rsp+0x20],0x0
    pxor   xmm3,xmm3
    mov    edx,ebx
    movabs rcx,0x1c99bb7b6e96d16f
    movups xmm2,xmm3
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    mov    rcx,r13
    mov    r8d,ebx
    mov    rdx,rsi
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm3,DWORD PTR [rip+0xd616c]  # loadConfig
    movss  xmm6,DWORD PTR [rsp+0xb0]
    lea    rax,[rsp+0x5c]
    movss  xmm1,DWORD PTR [rsp+0xa0]
    mov    QWORD PTR [rsp+0x20],rax
    movabs rcx,0xc906a7dab05c8d2b
    mov    DWORD PTR [rsp+0x30],0x0
    addss  xmm3,xmm6
    movss  xmm2,DWORD PTR [rsp+0xa8]
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x4c],xmm2
    movss  DWORD PTR [rsp+0x48],xmm1
    call start_of_game+249952  # bool invoke<bool, float, float, float, float*, bool, bool>
    test   al,al
    je L1c0ad
    movss  xmm3,DWORD PTR [rsp+0x5c]
    movss  xmm4,DWORD PTR [rip+0xd60da]  # loadConfig
    movss  xmm1,DWORD PTR [rsp+0x48]
    movss  xmm2,DWORD PTR [rsp+0x4c]
    movups xmm0,xmm3
    subss  xmm0,xmm6
    andps  xmm0,XMMWORD PTR [rip+0xd604c]  # loadConfig
    comiss xmm4,xmm0
    ja L1c1be
L1c0ad:
    mov    eax,DWORD PTR [rip+0x109475]  # g_flight
    test   eax,eax
    jne L1c1b0
L1c0bb:
    mov    r8d,DWORD PTR [rip+0x1093ae]  # g_approachTarget
    mov    edx,DWORD PTR [rip+0x1093ac]  # g_approach
    mov    ecx,ebx
    mov    DWORD PTR [rip+0x1093a0],0x0  # g_approach
    mov    DWORD PTR [rip+0x109392],0x0  # g_approachTarget
    mov    DWORD PTR [rip+0x1093ef],r8d  # g_target
    call execApproach_1bab0
    jmp L1bd51
    nop
L1c0f0:
    movss  xmm3,DWORD PTR [rip+0xd60b0]  # loadConfig
    movups xmm2,xmm8
    movups xmm1,xmm7
    mov    rcx,r13
    addss  xmm3,xmm9
    subss  xmm3,xmm11
    call vnorm_2500
    mulss  xmm3,xmm3
    movss  xmm0,DWORD PTR [rip+0xd6103]  # loadConfig
    movss  xmm2,DWORD PTR [rip+0x109d6f]  # C+0x4f4
    addss  xmm3,xmm10
    sqrtss xmm3,xmm3
    comiss xmm0,xmm3
    jbe L1c13b
    mulss  xmm2,DWORD PTR [rip+0xd6041]  # loadConfig
L1c13b:
    movss  xmm0,DWORD PTR [rsp+0xb0]
    mov    edx,ebx
    movss  xmm3,DWORD PTR [rsp+0xa8]
    movabs rcx,0x1c99bb7b6e96d16f
    mov    DWORD PTR [rip+0x1093b1],0x0  # g_vel+0x4
    mov    DWORD PTR [rip+0x1093af],0x0  # g_vel+0xc
    mulss  xmm0,xmm2
    mov    DWORD PTR [rip+0x1093a9],0x0  # g_vel+0x14
    mulss  xmm3,xmm2
    mulss  xmm2,DWORD PTR [rsp+0xa0]
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  DWORD PTR [rip+0x109382],xmm3  # g_vel+0x8
    movss  DWORD PTR [rip+0x109372],xmm2  # g_vel
    movss  DWORD PTR [rip+0x10937a],xmm0  # g_vel+0x10
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    jmp L1bd51
L1c1b0:
    xor    edx,edx
    mov    ecx,ebx
    call endFlight_17750
    jmp L1c0bb
L1c1be:
    addss  xmm3,DWORD PTR [rip+0xd5f1a]  # loadConfig
    mov    DWORD PTR [rsp+0x38],0x0
    mov    edx,ebx
    movabs rcx,0x239a3351ac1da385
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm3
    movups xmm3,xmm2
    movups xmm2,xmm1
    call start_of_game+252128  # void invoke<void, int, float, float, float, bool, bool, bool>
    jmp L1c0ad

# RVA 01c200  queueApproach(int, ApproachAct, int)
queueApproach_1c200:
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x50
    movups XMMWORD PTR [rsp+0x20],xmm6
    movups XMMWORD PTR [rsp+0x30],xmm7
    movups XMMWORD PTR [rsp+0x40],xmm8
    mov    edi,ecx
    mov    esi,edx
    mov    ebx,r8d
    test   r8d,r8d
    jne L1c280
L1c226:
    cmp    BYTE PTR [rip+0x109841],0x0  # C+0xce
    jne L1c250
L1c22f:
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    add    rsp,0x50
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1c250:
    lea    rcx,[rip+0xd56ae]  # __data_end__+0x9905
L1c257:
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    add    rsp,0x50
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    jmp notify_2670
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1c280:
    movabs rcx,0x7239b21a38f536ba
    mov    ebp,ebx
    call   QWORD PTR [rip+0x10a96e]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10a95d]  # nativePush64
    call   QWORD PTR [rip+0x10a94f]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L1c226
    movabs r12,0x3fef770d40960d5a
    mov    rcx,r12
    call   QWORD PTR [rip+0x10a942]  # nativeInit
    mov    ecx,edi
    call   QWORD PTR [rip+0x10a932]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10a927]  # nativePush64
    call   QWORD PTR [rip+0x10a919]  # nativeCall
    mov    rcx,r12
    movss  xmm6,DWORD PTR [rax]
    movss  xmm7,DWORD PTR [rax+0x8]
    movss  xmm8,DWORD PTR [rax+0x10]
    call   QWORD PTR [rip+0x10a911]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10a900]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10a8f5]  # nativePush64
    call   QWORD PTR [rip+0x10a8e7]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm0,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rax+0x10]
    subss  xmm2,xmm7
    subss  xmm0,xmm6
    subss  xmm1,xmm8
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    movss  xmm1,DWORD PTR [rip+0x109b50]  # C+0x4f0
    sqrtss xmm0,xmm0
    comiss xmm1,xmm0
    jae L1c388
    mov    DWORD PTR [rip+0x109125],esi  # g_approach
    mov    DWORD PTR [rip+0x10911b],ebx  # g_approachTarget
    call   QWORD PTR [rip+0x10f0b5]  # __imp_GetTickCount
    mov    DWORD PTR [rip+0x10910b],eax  # g_approachStart
    mov    eax,DWORD PTR [rip+0x1091c1]  # g_flight
    test   eax,eax
    je L1c3b0
L1c36b:
    cmp    BYTE PTR [rip+0x1096fc],0x0  # C+0xce
    lea    rcx,[rip+0xd557b]  # __data_end__+0x98f4
    je L1c22f
    jmp L1c257
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1c388:
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    mov    r8d,ebx
    mov    edx,esi
    movups xmm8,XMMWORD PTR [rsp+0x40]
    mov    ecx,edi
    add    rsp,0x50
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    jmp execApproach_1bab0
    xchg   ax,ax
L1c3b0:
    mov    ecx,edi
    call beginFlight_1b770
    jmp L1c36b
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 01c3c0  tickCombat(int, bool)
tickCombat_1c3c0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x238
    movups XMMWORD PTR [rsp+0x190],xmm6
    movups XMMWORD PTR [rsp+0x1a0],xmm7
    movups XMMWORD PTR [rsp+0x1b0],xmm8
    movups XMMWORD PTR [rsp+0x1c0],xmm9
    movups XMMWORD PTR [rsp+0x1d0],xmm10
    movups XMMWORD PTR [rsp+0x1e0],xmm11
    movups XMMWORD PTR [rsp+0x1f0],xmm12
    movups XMMWORD PTR [rsp+0x200],xmm13
    movups XMMWORD PTR [rsp+0x210],xmm14
    movups XMMWORD PTR [rsp+0x220],xmm15
    mov    rsi,QWORD PTR [rip+0x10efde]  # __imp_GetTickCount
    mov    ebx,ecx
    mov    ebp,edx
    call   rsi
    cmp    BYTE PTR [rip+0xc9be1],0x0  # g_combatMode
    mov    edi,eax
    je L1cbf0
    sub    eax,DWORD PTR [rip+0x10907f]  # g_lastHitAt
    cmp    DWORD PTR [rip+0x109961],eax  # C+0x414
    jb L1c960
L1c459:
    cmp    BYTE PTR [rip+0x109060],0x0  # g_inTakedown
    jne L1c98e
    cmp    BYTE PTR [rip+0x109023],0x0  # g_inHit
    je L1c551
    call   rsi
    sub    eax,DWORD PTR [rip+0x109011]  # g_hitStart
    movdqu xmm0,XMMWORD PTR [rip+0xd5ead]  # loadConfig
    mov    DWORD PTR [rsp+0x178],0x8f
    mov    DWORD PTR [rsp+0xcc],eax
    mov    rax,QWORD PTR [rip+0xd5ef4]  # loadConfig
    lea    r12,[rsp+0x150]
    lea    r14,[rsp+0x17c]
    movups XMMWORD PTR [rsp+0x150],xmm0
    mov    r15,r12
    movdqu xmm0,XMMWORD PTR [rip+0xd5ec1]  # loadConfig
    movabs r13,0xfe99b66d079cf6bc
    mov    QWORD PTR [rsp+0x170],rax
    movups XMMWORD PTR [rsp+0x160],xmm0
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1c4e0:
    mov    edi,DWORD PTR [r15]
    add    r15,0x4
    mov    rcx,r13
    call   QWORD PTR [rip+0x10a710]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10a700]  # nativePush64
    mov    ecx,edi
    call   QWORD PTR [rip+0x10a6f8]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10a6ed]  # nativePush64
    call   QWORD PTR [rip+0x10a6df]  # nativeCall
    cmp    r14,r15
    jne L1c4e0
    mov    edi,DWORD PTR [rip+0x108f68]  # g_hitVictim
    test   edi,edi
    jne L1d100
L1c524:
    cmp    BYTE PTR [rip+0x108f5d],0x0  # g_hitLanded
    jne L1c540
    mov    eax,DWORD PTR [rsp+0xcc]
    cmp    eax,DWORD PTR [rip+0x10994e]  # C+0x4e8
    jae L1d567
L1c540:
    mov    BYTE PTR [rip+0x108f49],0x0  # g_inHit
L1c547:
    mov    DWORD PTR [rip+0x108f33],0x0  # g_hitVictim
L1c551:
    test   bpl,bpl
    jne L1cdc0
    movzx  r14d,BYTE PTR [rip+0x10983e]  # C+0x400
    test   r14b,r14b
    je L1cc58
    mov    rbp,QWORD PTR [rip+0x109866]  # C+0x438
    mov    rdi,QWORD PTR [rip+0x109857]  # C+0x430
    cmp    rbp,rdi
    je L1c591
    xchg   ax,ax
L1c580:
    mov    rcx,rdi
    add    rdi,0x68
    call animState_14550
    cmp    rbp,rdi
    jne L1c580
L1c591:
    mov    rbp,QWORD PTR [rip+0x109858]  # C+0x450
    mov    rdi,QWORD PTR [rip+0x109849]  # C+0x448
    cmp    rbp,rdi
    je L1c5b9
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1c5a8:
    mov    rcx,rdi
    add    rdi,0x68
    call animState_14550
    cmp    rbp,rdi
    jne L1c5a8
L1c5b9:
    mov    rbp,QWORD PTR [rip+0x109848]  # C+0x468
    mov    rdi,QWORD PTR [rip+0x109839]  # C+0x460
    cmp    rbp,rdi
    je L1c5e1
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1c5d0:
    mov    rcx,rdi
    add    rdi,0x68
    call animState_14550
    cmp    rbp,rdi
    jne L1c5d0
L1c5e1:
    lea    rcx,[rip+0x109830]  # C+0x478
    call animState_14550
    cmp    BYTE PTR [rip+0x10914d],0x0  # g_keyDown+0x1
    je L1d070
L1c5fa:
    mov    BYTE PTR [rsp+0xd0],r14b
L1c602:
    cmp    BYTE PTR [rip+0x109038],0x0  # g_keyPressedEdge+0x1
    je L1cff8
L1c60f:
    movzx  r13d,BYTE PTR [rip+0x108e29]  # g_laserActive
    mov    eax,DWORD PTR [rip+0x108ee3]  # g_carried
    test   r13b,r13b
    jne L1c638
    movzx  r13d,BYTE PTR [rip+0x108ed2]  # g_freezeActive
    test   r13b,r13b
    je L1d649
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1c638:
    lea    rdx,[rsp+0xec]
    lea    rcx,[rsp+0xe8]
    call reticleScreenPos_50f0
    cmp    BYTE PTR [rip+0x109850],0x0  # C+0x504
    movss  xmm10,DWORD PTR [rsp+0xec]
    movss  xmm9,DWORD PTR [rsp+0xe8]
    jne L1cdf0
    mov    DWORD PTR [rsp+0xcc],0x0
L1c679:
    mov    eax,DWORD PTR [rsp+0xcc]
    mov    edx,DWORD PTR [rip+0x1093c2]  # C+0xa8
    mov    ecx,DWORD PTR [rip+0x109354]  # C+0x40
    mov    DWORD PTR [rip+0x108de6],eax  # g_candidate
    call actJust_2f60
    test   al,al
    je L1c6f0
    mov    r9d,DWORD PTR [rip+0x108e32]  # g_target
    test   r9d,r9d
    jne L1ddbf
    mov    eax,DWORD PTR [rip+0x108dc7]  # g_candidate
    test   eax,eax
    je L1d68b
L1c6b9:
    mov    DWORD PTR [rsp+0x20],0x1
    lea    r9,[rip+0xcb98c]  # __data_end__+0x54
    mov    edx,0xffffffff
    lea    r8,[rip+0xd5245]  # __data_end__+0x9919
    movabs rcx,0x67c540aa08e4a6f5
    mov    DWORD PTR [rip+0x108df0],eax  # g_target
    call start_of_game+251488  # void invoke<void, int, char const*, char const*, bool>
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1c6f0:
    mov    edx,DWORD PTR [rip+0x108dde]  # g_target
    test   edx,edx
    je L1c711
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L1d475
L1c711:
    mov    edx,r13d
    mov    ecx,DWORD PTR [rip+0x108d5e]  # g_candidate
    xor    r8d,r8d
    mov    DWORD PTR [rip+0x108dad],0x0  # g_target
    xor    edx,0x1
    and    dl,BYTE PTR [rsp+0xd0]
    je L1c74d
    mov    eax,ecx
    test   ecx,ecx
    je L1d793
L1c73d:
    test   ecx,ecx
    mov    DWORD PTR [rip+0x108d8f],ecx  # g_target
    mov    r8d,ecx
    mov    ecx,eax
    setne  dl
L1c74d:
    cmp    BYTE PTR [rip+0x109750],0x0  # C+0x504
    je L1c77b
    test   ecx,ecx
    movups xmm3,xmm10
    movups xmm2,xmm9
    movzx  edx,dl
    setne  cl
    movzx  ecx,cl
    call drawReticle_84a0
    mov    ecx,DWORD PTR [rip+0x108d04]  # g_candidate
    mov    r8d,DWORD PTR [rip+0x108d59]  # g_target
L1c77b:
    test   ecx,ecx
    je L1cd3e
    cmp    ecx,r8d
    jne L1cd21
L1c78c:
    cmp    BYTE PTR [rip+0x10960e],0x0  # C+0x401
    jne L1dca0
L1c799:
    movabs rdi,0x3fef770d40960d5a
    lea    rcx,[rsp+0xf0]
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rdx,rdi
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    r8d,DWORD PTR [rip+0x108d11]  # g_target
    lea    rcx,[rsp+0x110]
    mov    rdx,rdi
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm4,DWORD PTR [rip+0x1095cf]  # C+0x410
    movss  xmm0,DWORD PTR [rsp+0x120]
    movss  xmm1,DWORD PTR [rsp+0x118]
    subss  xmm1,DWORD PTR [rsp+0xf8]
    movups xmm7,xmm0
    movss  xmm0,DWORD PTR [rsp+0x110]
    subss  xmm0,DWORD PTR [rsp+0xf0]
    subss  xmm7,DWORD PTR [rsp+0x100]
    movups xmm2,xmm1
    mulss  xmm2,xmm1
    movups xmm6,xmm0
    mulss  xmm6,xmm0
    addss  xmm6,xmm2
    movups xmm2,xmm7
    mulss  xmm2,xmm7
    addss  xmm6,xmm2
    sqrtss xmm6,xmm6
    cmp    r13b,0x1
    je L1c854
    cmp    BYTE PTR [rsp+0xd0],0x0
    je L1c854
    comiss xmm6,xmm4
    ja L1d69f
L1c854:
    movss  xmm2,DWORD PTR [rip+0xd59d0]  # loadConfig
    addss  xmm2,xmm4
    comiss xmm2,xmm6
    jb L1c89f
    cmp    BYTE PTR [rip+0x108c24],0x0  # g_inHit
    jne L1c89f
    xorps  xmm0,XMMWORD PTR [rip+0xd584b]  # loadConfig
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xd5a6e]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
L1c897:
    movss  xmm4,DWORD PTR [rip+0x109511]  # C+0x410
L1c89f:
    addss  xmm4,DWORD PTR [rip+0xd5869]  # loadConfig
    comiss xmm4,xmm6
    jae L1d8a0
L1c8b0:
    mov    edx,DWORD PTR [rip+0x10918a]  # C+0xa0
    mov    ecx,DWORD PTR [rip+0x10911c]  # C+0x38
    call actJust_2f60
    cmp    al,0x1
    jne L1c8ce
    test   r13b,r13b
    je L1d623
L1c8ce:
    mov    edx,DWORD PTR [rip+0x109170]  # C+0xa4
    mov    ecx,DWORD PTR [rip+0x109102]  # C+0x3c
    call actJust_2f60
    cmp    al,0x1
    jne L1c8ec
    test   r13b,r13b
    je L1d597
L1c8ec:
    movups xmm6,XMMWORD PTR [rsp+0x190]
    movups xmm7,XMMWORD PTR [rsp+0x1a0]
    movups xmm8,XMMWORD PTR [rsp+0x1b0]
    movups xmm9,XMMWORD PTR [rsp+0x1c0]
    movups xmm10,XMMWORD PTR [rsp+0x1d0]
    movups xmm11,XMMWORD PTR [rsp+0x1e0]
    movups xmm12,XMMWORD PTR [rsp+0x1f0]
    movups xmm13,XMMWORD PTR [rsp+0x200]
    movups xmm14,XMMWORD PTR [rsp+0x210]
    movups xmm15,XMMWORD PTR [rsp+0x220]
    add    rsp,0x238
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1c960:
    cmp    BYTE PTR [rip+0x108b29],0x0  # g_inHit
    mov    DWORD PTR [rip+0x108b5f],0x0  # g_combo
    jne L1c459
    cmp    BYTE PTR [rip+0x108b42],0x0  # g_inTakedown
    mov    DWORD PTR [rip+0x108af8],0x0  # g_hitIndex
    je L1c551
L1c98e:
    movdqu xmm0,XMMWORD PTR [rip+0xd59aa]  # loadConfig
    mov    rax,QWORD PTR [rip+0xd59d3]  # loadConfig
    lea    r12,[rsp+0x150]
    lea    r13,[rsp+0x188]
    movabs rbp,0xfe99b66d079cf6bc
    mov    rsi,r12
    movups XMMWORD PTR [rsp+0x150],xmm0
    movdqu xmm0,XMMWORD PTR [rip+0xd5986]  # loadConfig
    mov    QWORD PTR [rsp+0x180],rax
    movups XMMWORD PTR [rsp+0x160],xmm0
    movdqu xmm0,XMMWORD PTR [rip+0xd597e]  # loadConfig
    movups XMMWORD PTR [rsp+0x170],xmm0
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1c9f0:
    mov    r14d,DWORD PTR [rsi]
    add    rsi,0x4
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10a200]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10a1f0]  # nativePush64
    mov    ecx,r14d
    call   QWORD PTR [rip+0x10a1e7]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10a1dc]  # nativePush64
    call   QWORD PTR [rip+0x10a1ce]  # nativeCall
    cmp    r13,rsi
    jne L1c9f0
    mov    eax,DWORD PTR [rip+0x109457]  # C+0x4e4
    mov    ebp,edi
    sub    ebp,DWORD PTR [rip+0x108a8f]  # g_sceneStart
    movss  xmm7,DWORD PTR [rip+0xd566f]  # loadConfig
    lea    esi,[rax+rax*1]
    cmp    ebp,esi
    jae L1ca5e
    mov    eax,ebp
    pxor   xmm7,xmm7
    pxor   xmm0,xmm0
    cvtsi2ss xmm7,rax
    mov    eax,esi
    cvtsi2ss xmm0,rax
    divss  xmm7,xmm0
L1ca5e:
    movabs rcx,0x3fef770d40960d5a
    lea    r13,[rsp+0x130]
    call   QWORD PTR [rip+0x10a18a]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x10a17a]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10a16f]  # nativePush64
    call   QWORD PTR [rip+0x10a161]  # nativeCall
    movss  xmm6,DWORD PTR [rip+0xd56f9]  # loadConfig
    movabs rcx,0xc906a7dab05c8d2b
    movss  xmm8,DWORD PTR [rax+0x10]
    movss  xmm9,DWORD PTR [rax]
    movss  xmm10,DWORD PTR [rax+0x8]
    call   QWORD PTR [rip+0x10a148]  # nativeInit
    addss  xmm6,xmm8
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x10a130]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x10a125]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10a11b]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x10a112]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10a10a]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10a102]  # nativePush64
    call   QWORD PTR [rip+0x10a0f4]  # nativeCall
    mov    r14d,DWORD PTR [rax]
    test   r14d,r14d
    je L1cb60
    movss  xmm0,DWORD PTR [rsp+0x130]
    movups xmm1,xmm0
    subss  xmm1,DWORD PTR [rip+0xd56e0]  # loadConfig
    comiss xmm1,xmm8
    jbe L1cb60
    addss  xmm0,DWORD PTR [rip+0xd55de]  # loadConfig
    movups xmm3,xmm10
    movups xmm2,xmm9
    mov    edx,ebx
    mov    DWORD PTR [rsp+0x38],0x0
    movabs rcx,0x239a3351ac1da385
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252128  # void invoke<void, int, float, float, float, bool, bool, bool>
    nop    DWORD PTR [rax]
L1cb60:
    mov    edx,DWORD PTR [rip+0x108962]  # g_sceneVictim
    test   edx,edx
    jne L1cd60
L1cb6e:
    xor    edx,edx
    cmp    BYTE PTR [rip+0x108949],0x0  # g_inTakedown
    je L1c8ec
L1cb7d:
    movups xmm6,XMMWORD PTR [rsp+0x190]
    mov    ecx,ebx
    movups xmm7,XMMWORD PTR [rsp+0x1a0]
    movups xmm8,XMMWORD PTR [rsp+0x1b0]
    movups xmm9,XMMWORD PTR [rsp+0x1c0]
    movups xmm10,XMMWORD PTR [rsp+0x1d0]
    movups xmm11,XMMWORD PTR [rsp+0x1e0]
    movups xmm12,XMMWORD PTR [rsp+0x1f0]
    movups xmm13,XMMWORD PTR [rsp+0x200]
    movups xmm14,XMMWORD PTR [rsp+0x210]
    movups xmm15,XMMWORD PTR [rsp+0x220]
    add    rsp,0x238
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    jmp endTakedown_73e0
    nop
L1cbf0:
    cmp    BYTE PTR [rip+0x1088c9],0x0  # g_inTakedown
    jne L1cd50
L1cbfd:
    lea    rdx,[rsp+0x150]
    lea    rcx,[rsp+0x130]
    mov    BYTE PTR [rip+0x10887c],0x0  # g_inHit
    mov    DWORD PTR [rip+0x1088b6],0x0  # g_target
    mov    DWORD PTR [rip+0x108850],0x0  # g_candidate
    call reticleScreenPos_50f0
    cmp    BYTE PTR [rip+0x109270],0x0  # C+0x504
    je L1c8ec
    cmp    BYTE PTR [rip+0x10927f],0x1  # C+0x520
    jne L1c8ec
    test   bpl,bpl
    jne L1c8ec
    jmp L1cc9b
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1cc58:
    lea    rdx,[rsp+0x150]
    lea    rcx,[rsp+0x130]
    mov    DWORD PTR [rip+0x108862],0x0  # g_target
    mov    DWORD PTR [rip+0x1087fc],0x0  # g_candidate
    call reticleScreenPos_50f0
    cmp    BYTE PTR [rip+0x10921c],0x0  # C+0x504
    je L1c8ec
    cmp    BYTE PTR [rip+0x10922b],0x0  # C+0x520
    je L1c8ec
L1cc9b:
    movss  xmm3,DWORD PTR [rsp+0x150]
    xor    edx,edx
    xor    ecx,ecx
    movss  xmm2,DWORD PTR [rsp+0x130]
    movups xmm6,XMMWORD PTR [rsp+0x190]
    movups xmm7,XMMWORD PTR [rsp+0x1a0]
    movups xmm8,XMMWORD PTR [rsp+0x1b0]
    movups xmm9,XMMWORD PTR [rsp+0x1c0]
    movups xmm10,XMMWORD PTR [rsp+0x1d0]
    movups xmm11,XMMWORD PTR [rsp+0x1e0]
    movups xmm12,XMMWORD PTR [rsp+0x1f0]
    movups xmm13,XMMWORD PTR [rsp+0x200]
    movups xmm14,XMMWORD PTR [rsp+0x210]
    movups xmm15,XMMWORD PTR [rsp+0x220]
    add    rsp,0x238
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    jmp drawReticle_84a0
L1cd21:
    mov    r8d,0x3c
    mov    r9d,0xaa
    mov    edx,0xd2
    call drawTargetBox_4c80
    mov    r8d,DWORD PTR [rip+0x108796]  # g_target
L1cd3e:
    test   r8d,r8d
    jne L1c78c
    jmp L1c8ec
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1cd50:
    xor    edx,edx
    mov    ecx,ebx
    call endTakedown_73e0
    jmp L1cbfd
    xchg   ax,ax
L1cd60:
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L1d7a7
L1cd77:
    mov    edx,DWORD PTR [rip+0x10874b]  # g_sceneVictim
    test   edx,edx
    je L1cb6e
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L1cb6e
    cmp    ebp,esi
    jb L1d573
L1cda4:
    cmp    BYTE PTR [rip+0x108715],0x0  # g_inTakedown
    je L1c8ec
    mov    edx,0x1
    jmp L1cb7d
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1cdc0:
    lea    rdx,[rsp+0x150]
    lea    rcx,[rsp+0x130]
    mov    DWORD PTR [rip+0x1086fa],0x0  # g_target
    mov    DWORD PTR [rip+0x108694],0x0  # g_candidate
    call reticleScreenPos_50f0
    jmp L1c8ec
    xchg   ax,ax
L1cdf0:
    lea    r12,[rsp+0x150]
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x109df8]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x109de8]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x109ddd]  # nativePush64
    call   QWORD PTR [rip+0x109dcf]  # nativeCall
    mov    rcx,r12
    movss  xmm14,DWORD PTR [rip+0x10907f]  # C+0x50c
    movss  xmm11,DWORD PTR [rax]
    movss  xmm13,DWORD PTR [rax+0x8]
    movss  xmm12,DWORD PTR [rax+0x10]
    call allPeds_6d40
    mov    rdi,QWORD PTR [rsp+0x150]
    mov    r15,QWORD PTR [rsp+0x158]
    mov    DWORD PTR [rsp+0xcc],0x0
    mov    QWORD PTR [rsp+0xd8],rdi
    cmp    rdi,r15
    je L1cfcd
    movss  xmm15,DWORD PTR [rip+0xd52e4]  # loadConfig
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1ce80:
    mov    ebp,DWORD PTR [rdi]
    mov    ecx,ebx
    mov    edx,ebp
    call pedEligible_6f00
    test   al,al
    je L1cfc0
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x109d5d]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x109d4d]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x109d42]  # nativePush64
    call   QWORD PTR [rip+0x109d34]  # nativeCall
    movss  xmm8,DWORD PTR [rax]
    movss  xmm7,DWORD PTR [rax+0x8]
    movss  xmm6,DWORD PTR [rax+0x10]
    movups xmm2,xmm7
    movups xmm0,xmm8
    subss  xmm2,xmm13
    subss  xmm0,xmm11
    movups xmm1,xmm6
    subss  xmm1,xmm12
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    mulss  xmm1,xmm1
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0x108ea1]  # C+0x404
    ja L1cfc0
    movabs rcx,0x34e82f05df2974f5
    addss  xmm6,xmm15
    call   QWORD PTR [rip+0x109ce2]  # nativeInit
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x109ccf]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x109cc5]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x109cbb]  # nativePush64
    lea    rcx,[rsp+0x110]
    call   QWORD PTR [rip+0x109cad]  # nativePush64
    lea    rcx,[rsp+0x130]
    call   QWORD PTR [rip+0x109c9f]  # nativePush64
    call   QWORD PTR [rip+0x109c91]  # nativeCall
    mov    r10d,DWORD PTR [rax]
    test   r10d,r10d
    je L1cfc0
    movss  xmm0,DWORD PTR [rsp+0x110]
    movss  xmm1,DWORD PTR [rsp+0x130]
    subss  xmm0,xmm9
    mulss  xmm0,DWORD PTR [rip+0xd514a]  # loadConfig
    subss  xmm1,xmm10
    mulss  xmm1,xmm1
    mulss  xmm0,xmm0
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm14,xmm0
    cmovbe ebp,DWORD PTR [rsp+0xcc]
    minss  xmm0,xmm14
    mov    DWORD PTR [rsp+0xcc],ebp
    movups xmm14,xmm0
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1cfc0:
    add    rdi,0x4
    cmp    r15,rdi
    jne L1ce80
L1cfcd:
    mov    rcx,QWORD PTR [rsp+0xd8]
    test   rcx,rcx
    je L1c679
    mov    rdx,QWORD PTR [rsp+0x160]
    sub    rdx,rcx
    call start_of_game+927136  # operator delete
    jmp L1c679
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1cff8:
    movabs rdi,0x580417101ddb492f
    xor    edx,edx
    mov    r8d,0x18
    mov    rcx,rdi
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L1c60f
    xor    edx,edx
    mov    r8d,0x18
    movabs rcx,0x91aef906bca88877
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L1c60f
    xor    edx,edx
    mov    r8d,0x8c
    mov    rcx,rdi
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L1c60f
    mov    r8d,0x8d
    xor    edx,edx
    mov    rcx,rdi
    call start_of_game+250304  # bool invoke<bool, int, int>
    mov    r14d,eax
    jmp L1c60f
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1d070:
    movabs rdi,0xf3a21bcd95725a4a
    xor    edx,edx
    mov    r8d,0x18
    mov    rcx,rdi
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L1c5fa
    xor    edx,edx
    mov    r8d,0x18
    movabs rcx,0xe2587f8cbbd87b1d
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L1c5fa
    xor    edx,edx
    mov    r8d,0x8c
    mov    rcx,rdi
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L1c5fa
    xor    edx,edx
    mov    r8d,0x8d
    mov    rcx,rdi
    call start_of_game+250304  # bool invoke<bool, int, int>
    test   al,al
    jne L1c5fa
    mov    r8d,0x8e
    xor    edx,edx
    mov    rcx,rdi
    call start_of_game+250304  # bool invoke<bool, int, int>
    mov    BYTE PTR [rsp+0xd0],al
    jmp L1c602
    nop    DWORD PTR [rax]
L1d100:
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x109af0]  # nativeInit
    mov    ecx,edi
    call   QWORD PTR [rip+0x109ae0]  # nativePush64
    call   QWORD PTR [rip+0x109ad2]  # nativeCall
    mov    r11d,DWORD PTR [rax]
    test   r11d,r11d
    je L1c524
    cmp    BYTE PTR [rip+0x108357],0x0  # g_hitLanded
    mov    eax,DWORD PTR [rsp+0xcc]
    jne L1d41e
    cmp    eax,DWORD PTR [rip+0x108d44]  # C+0x4e8
    jb L1d417
    mov    BYTE PTR [rip+0x108337],0x1  # g_hitLanded
    call   rsi
    mov    edx,eax
    sub    edx,DWORD PTR [rip+0x108371]  # g_lastHitAt
    cmp    edx,DWORD PTR [rip+0x108c53]  # C+0x414
    jb L1ddf8
    pxor   xmm0,xmm0
    mov    edx,0x1
L1d170:
    mulss  xmm0,DWORD PTR [rip+0x108c40]  # C+0x418
    movss  xmm6,DWORD PTR [rip+0x108c3c]  # C+0x41c
    mov    DWORD PTR [rsp+0x28],0x0
    xor    r9d,r9d
    addss  xmm0,DWORD PTR [rip+0xd4f19]  # loadConfig
    mov    DWORD PTR [rip+0x108337],edx  # g_combo
    movabs rcx,0x697157ced63f18d4
    lea    r13,[rsp+0x130]
    mov    DWORD PTR [rsp+0x20],0x0
    mov    edx,DWORD PTR [rip+0x1082cb]  # g_hitVictim
    mov    DWORD PTR [rip+0x10830d],eax  # g_lastHitAt
    minss  xmm6,xmm0
    pxor   xmm0,xmm0
    cvtsi2ss xmm0,DWORD PTR [rip+0x108cbd]  # C+0x4ec
    mulss  xmm0,xmm6
    cvttss2si r8d,xmm0
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    mov    edx,DWORD PTR [rip+0x1082a1]  # g_hitVictim
    mov    rcx,r13
    call headPos_2470
    lea    rdx,[rip+0x108af6]  # C+0x348
    movss  xmm3,DWORD PTR [rip+0xd4f3e]  # loadConfig
    mov    r8,r12
    movss  xmm0,DWORD PTR [rsp+0x140]
    lea    rcx,[rdx-0x20]
    movss  xmm2,DWORD PTR [rsp+0x138]
    mov    DWORD PTR [rsp+0x154],0x0
    mov    DWORD PTR [rsp+0x15c],0x0
    mov    DWORD PTR [rsp+0x164],0x0
    movups xmm1,xmm0
    pxor   xmm0,xmm0
    subss  xmm1,DWORD PTR [rip+0xd4f19]  # loadConfig
    addss  xmm2,xmm0
    addss  xmm0,DWORD PTR [rsp+0x130]
    movss  DWORD PTR [rsp+0x160],xmm1
    movss  DWORD PTR [rsp+0x150],xmm0
    movss  xmm0,DWORD PTR [rip+0xd4e6e]  # loadConfig
    movss  DWORD PTR [rsp+0x158],xmm2
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    cmp    BYTE PTR [rip+0x1081eb],0x0  # g_hitFinisher
    movss  xmm2,DWORD PTR [rip+0xd506b]  # loadConfig
    je L1d2a3
    movss  xmm2,DWORD PTR [rip+0xd4ed9]  # loadConfig
L1d2a3:
    lea    rdx,[rip+0xcb1c7]  # __data_end__+0x471
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    movss  xmm1,DWORD PTR [rip+0xd4deb]  # loadConfig
    lea    rcx,[rip+0xd45e8]  # __data_end__+0x98b0
    call sfx_1b0b0
    cmp    BYTE PTR [rip+0x1081a8],0x0  # g_hitFinisher
    jne L1d2f9
    mov    edx,DWORD PTR [rip+0x1081a8]  # g_hitVictim
    mov    r8d,0x1
    movabs rcx,0x3317dedb88c95038
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    je L1d417
L1d2f9:
    movabs rdi,0x3fef770d40960d5a
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rcx,r12
    mov    rdx,rdi
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    r8d,DWORD PTR [rip+0x108166]  # g_hitVictim
    mov    rcx,r13
    mov    rdx,rdi
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    lea    rcx,[rsp+0x110]
    movss  xmm3,DWORD PTR [rsp+0x140]
    movss  xmm2,DWORD PTR [rsp+0x138]
    subss  xmm3,DWORD PTR [rsp+0x160]
    subss  xmm2,DWORD PTR [rsp+0x158]
    movss  xmm1,DWORD PTR [rsp+0x130]
    subss  xmm1,DWORD PTR [rsp+0x150]
    call vnorm_2500
    pxor   xmm3,xmm3
    movss  xmm2,DWORD PTR [rsp+0x118]
    movss  xmm1,DWORD PTR [rsp+0x110]
    call vnorm_2500
    movss  xmm0,DWORD PTR [rip+0x10889f]  # C+0x294
    movss  xmm1,DWORD PTR [rsp+0x118]
    mov    DWORD PTR [rsp+0x154],0x0
    movss  xmm2,DWORD PTR [rip+0x108887]  # C+0x298
    mov    ecx,DWORD PTR [rip+0x1080cd]  # g_hitVictim
    mov    DWORD PTR [rsp+0x15c],0x0
    mov    DWORD PTR [rsp+0x164],0x0
    mulss  xmm1,xmm0
    mulss  xmm0,DWORD PTR [rsp+0x110]
    mulss  xmm2,xmm6
    mulss  xmm1,xmm6
    mulss  xmm0,xmm6
    movss  DWORD PTR [rsp+0x160],xmm2
    movss  DWORD PTR [rsp+0x158],xmm1
    movss  DWORD PTR [rsp+0x150],xmm0
    test   ecx,ecx
    je L1d40d
    mov    rdx,r12
    call queueLaunch_2c90
L1d40d:
    mov    DWORD PTR [rip+0x108069],0x0  # g_hitIndex
L1d417:
    mov    eax,DWORD PTR [rsp+0xcc]
L1d41e:
    cmp    eax,DWORD PTR [rip+0x108a60]  # C+0x4e4
    jb L1c551
    cmp    BYTE PTR [rip+0x10804b],0x0  # g_hitFinisher
    mov    BYTE PTR [rip+0x108058],0x0  # g_inHit
    jne L1c547
    movabs rcx,0x47e4e977581c5b55
    mov    edx,DWORD PTR [rip+0x108036]  # g_hitVictim
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L1c547
    movabs rcx,0xe1ef3c1216aff2cd
    mov    edx,DWORD PTR [rip+0x108019]  # g_hitVictim
    call start_of_game+251440  # void invoke<void, int>
    jmp L1c547
L1d475:
    mov    edx,DWORD PTR [rip+0x108059]  # g_target
    mov    r8d,0x1
    movabs rcx,0x3317dedb88c95038
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L1c711
    mov    edx,DWORD PTR [rip+0x108036]  # g_target
    xor    r8d,r8d
    movabs rcx,0x997abd671d25ca0b
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L1c711
    movabs rdi,0x3fef770d40960d5a
    lea    rcx,[rsp+0x150]
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rdx,rdi
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    r8d,DWORD PTR [rip+0x107ff2]  # g_target
    lea    rcx,[rsp+0x130]
    mov    rdx,rdi
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rsp+0x130]
    movss  xmm2,DWORD PTR [rsp+0x140]
    subss  xmm0,DWORD PTR [rsp+0x150]
    subss  xmm2,DWORD PTR [rsp+0x160]
    movss  xmm1,DWORD PTR [rsp+0x138]
    subss  xmm1,DWORD PTR [rsp+0x158]
    call vlen_1bb0
    movups xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0xd4bfa]  # loadConfig
    mulss  xmm0,DWORD PTR [rip+0x10885e]  # C+0x404
    comiss xmm1,xmm0
    ja L1c711
    mov    r8d,DWORD PTR [rip+0x107f7e]  # g_target
    mov    ecx,DWORD PTR [rip+0x107f1c]  # g_candidate
    test   r8d,r8d
    setne  dl
    jmp L1c74d
L1d567:
    mov    BYTE PTR [rip+0x107f1a],0x1  # g_hitLanded
    jmp L1c540
L1d573:
    comiss xmm7,DWORD PTR [rip+0xd4dfe]  # loadConfig
    jae L1cda4
    sub    edi,DWORD PTR [rip+0x107f3e]  # g_sceneStart
    cmp    edi,0x1388
    jbe L1c8ec
    jmp L1cda4
L1d597:
    mov    eax,DWORD PTR [rip+0x107ed7]  # g_approach
    test   eax,eax
    jne L1c8ec
    mov    r8d,DWORD PTR [rip+0x107f28]  # g_target
    mov    edx,0x2
    mov    ecx,ebx
    movups xmm6,XMMWORD PTR [rsp+0x190]
    movups xmm7,XMMWORD PTR [rsp+0x1a0]
    movups xmm8,XMMWORD PTR [rsp+0x1b0]
    movups xmm9,XMMWORD PTR [rsp+0x1c0]
    movups xmm10,XMMWORD PTR [rsp+0x1d0]
    movups xmm11,XMMWORD PTR [rsp+0x1e0]
    movups xmm12,XMMWORD PTR [rsp+0x1f0]
    movups xmm13,XMMWORD PTR [rsp+0x200]
    movups xmm14,XMMWORD PTR [rsp+0x210]
    movups xmm15,XMMWORD PTR [rsp+0x220]
    add    rsp,0x238
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    jmp queueApproach_1c200
L1d623:
    mov    edx,DWORD PTR [rip+0x107e4b]  # g_approach
    test   edx,edx
    jne L1c8ce
    mov    r8d,DWORD PTR [rip+0x107e9c]  # g_target
    mov    edx,0x1
    mov    ecx,ebx
    call queueApproach_1c200
    jmp L1c8ce
L1d649:
    movzx  r13d,BYTE PTR [rip+0x107ea7]  # g_gustActive
    test   r13b,r13b
    jne L1c638
    movzx  r13d,BYTE PTR [rip+0x107e97]  # g_tornadoActive
    test   r13b,r13b
    jne L1c638
    movzx  r13d,BYTE PTR [rip+0x107e1d]  # g_inHit
    test   r13b,r13b
    jne L1c638
    or     eax,DWORD PTR [rip+0x107c5a]  # g_pending
    setne  r13b
    jmp L1c638
L1d68b:
    mov    ecx,ebx
    call pickConeTarget_7010
    test   eax,eax
    je L1c6f0
    jmp L1c6b9
L1d69f:
    movups xmm2,xmm1
    lea    rcx,[rsp+0x130]
    movups xmm3,xmm7
    movups xmm1,xmm0
    call vnorm_2500
    movss  xmm9,DWORD PTR [rsp+0x130]
    movss  xmm1,DWORD PTR [rsp+0x138]
    movss  xmm8,DWORD PTR [rsp+0x140]
    movss  DWORD PTR [rsp+0xcc],xmm1
    movups xmm0,xmm9
    xorps  xmm0,XMMWORD PTR [rip+0xd49da]  # loadConfig
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xd4bfd]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm0,DWORD PTR [rip+0xd4a50]  # loadConfig
    movss  xmm2,DWORD PTR [rip+0x108694]  # C+0x40c
    movss  xmm1,DWORD PTR [rsp+0xcc]
    comiss xmm0,xmm6
    jbe L1d736
    movss  xmm2,DWORD PTR [rip+0xd4a4e]  # loadConfig
    mulss  xmm2,DWORD PTR [rip+0x108676]  # C+0x40c
L1d736:
    mov    r8d,DWORD PTR [rip+0x107deb]  # g_flight
    mulss  xmm8,xmm2
    movups xmm3,xmm1
    mulss  xmm3,xmm2
    mulss  xmm2,xmm9
    test   r8d,r8d
    je L1de1b
    mov    DWORD PTR [rip+0x107db3],0x0  # g_vel+0x4
    mov    DWORD PTR [rip+0x107db1],0x0  # g_vel+0xc
    mov    DWORD PTR [rip+0x107daf],0x0  # g_vel+0x14
    movss  DWORD PTR [rip+0x107d93],xmm2  # g_vel
    movss  DWORD PTR [rip+0x107d93],xmm3  # g_vel+0x8
    movss  DWORD PTR [rip+0x107d92],xmm8  # g_vel+0x10
    jmp L1c897
L1d793:
    mov    ecx,ebx
    call pickConeTarget_7010
    mov    ecx,eax
    mov    eax,DWORD PTR [rip+0x107cd6]  # g_candidate
    jmp L1c73d
L1d7a7:
    mov    r8d,DWORD PTR [rip+0x107d1a]  # g_sceneVictim
    mov    rcx,r12
    mov    r9d,0x1
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm3,DWORD PTR [rip+0xd49c2]  # loadConfig
    mov    QWORD PTR [rsp+0x20],r13
    movabs rcx,0xc906a7dab05c8d2b
    movss  xmm6,DWORD PTR [rsp+0x160]
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  xmm1,DWORD PTR [rsp+0x150]
    movss  xmm2,DWORD PTR [rsp+0x158]
    addss  xmm3,xmm6
    movss  DWORD PTR [rsp+0xcc],xmm1
    movss  DWORD PTR [rsp+0xd0],xmm2
    call start_of_game+249952  # bool invoke<bool, float, float, float, float*, bool, bool>
    test   al,al
    je L1cd77
    movss  xmm0,DWORD PTR [rsp+0x130]
    movss  xmm1,DWORD PTR [rsp+0xcc]
    movss  xmm2,DWORD PTR [rsp+0xd0]
    movups xmm3,xmm0
    subss  xmm3,DWORD PTR [rip+0xd49a7]  # loadConfig
    comiss xmm3,xmm6
    jbe L1cd77
    addss  xmm0,DWORD PTR [rip+0xd48a2]  # loadConfig
    mov    DWORD PTR [rsp+0x38],0x0
    movups xmm3,xmm2
    movabs rcx,0x239a3351ac1da385
    mov    DWORD PTR [rsp+0x30],0x0
    mov    edx,DWORD PTR [rip+0x107c43]  # g_sceneVictim
    movups xmm2,xmm1
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252128  # void invoke<void, int, float, float, float, bool, bool, bool>
    jmp L1cd77
L1d8a0:
    movabs rcx,0x1fee67db37f59b2
    mov    edx,DWORD PTR [rip+0x107c24]  # g_target
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L1c8b0
    mov    edx,DWORD PTR [rip+0x107c11]  # g_target
    xor    r14d,0x1
    movabs rcx,0x47e4e977581c5b55
    call start_of_game+250112  # bool invoke<bool, int>
    or     r14b,al
    jne L1c8b0
    test   r13b,r13b
    jne L1c8b0
    mov    ecx,DWORD PTR [rip+0x107c3a]  # g_flight
    test   ecx,ecx
    jne L1c8b0
    xor    edx,edx
    mov    r9d,0x1
    movabs rdi,0xfe99b66d079cf6bc
    mov    r8d,0x18
    mov    rcx,rdi
    call start_of_game+252720  # void invoke<void, int, int, bool>
    xor    edx,edx
    mov    r9d,0x1
    mov    rcx,rdi
    mov    r8d,0x8c
    call start_of_game+252720  # void invoke<void, int, int, bool>
    xor    edx,edx
    mov    rcx,rdi
    mov    r9d,0x1
    mov    r8d,0x8d
    call start_of_game+252720  # void invoke<void, int, int, bool>
    mov    edx,DWORD PTR [rip+0x1080f8]  # C+0xa0
    mov    ecx,DWORD PTR [rip+0x10808a]  # C+0x38
    call actDown_2ef0
    test   al,al
    jne L1de90
    cmp    BYTE PTR [rip+0x10851e],0x0  # C+0x4e0
    je L1c8b0
    mov    r8,QWORD PTR [rip+0x108491]  # C+0x460
    mov    rcx,QWORD PTR [rip+0x108492]  # C+0x468
    xor    edx,edx
    movabs r14,0x4ec4ec4ec4ec4ec5
    movsxd rax,DWORD PTR [rip+0x107af7]  # g_hitIndex
    mov    r15d,DWORD PTR [rip+0x107b44]  # g_target
    sub    rcx,r8
    sar    rcx,0x3
    imul   rcx,r14
    div    rcx
    lea    rax,[rdx+rdx*2]
    lea    rax,[rdx+rax*4]
    lea    rdi,[r8+rax*8]
    mov    rcx,rdi
    call animState_14550
    cmp    eax,0x1
    jne L1c8b0
    movabs rbp,0x3fef770d40960d5a
    mov    r12d,ebx
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10922f]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x10921e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x109213]  # nativePush64
    call   QWORD PTR [rip+0x109205]  # nativeCall
    mov    rcx,rbp
    mov    ebp,r15d
    movss  xmm6,DWORD PTR [rax+0x8]
    movss  xmm7,DWORD PTR [rax]
    call   QWORD PTR [rip+0x109200]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x1091ef]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1091e4]  # nativePush64
    call   QWORD PTR [rip+0x1091d6]  # nativeCall
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm0,DWORD PTR [rax]
    subss  xmm1,xmm6
    subss  xmm0,xmm7
    xorps  xmm0,XMMWORD PTR [rip+0xd468e]  # loadConfig
    call start_of_game+210784  # atan2f
    movss  xmm6,DWORD PTR [rip+0xd48b1]  # loadConfig
    movabs rdx,0x8e2530aa8ada980e
    mov    rcx,rdx
    mulss  xmm6,xmm0
    call   QWORD PTR [rip+0x1091aa]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x109199]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10918f]  # nativePush64
    call   QWORD PTR [rip+0x109181]  # nativeCall
    movabs rcx,0xe1ef3c1216aff2cd
    call   QWORD PTR [rip+0x109181]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x109170]  # nativePush64
    call   QWORD PTR [rip+0x109162]  # nativeCall
    movabs rcx,0xaaa34f8a7cb32098
    call   QWORD PTR [rip+0x109162]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x109151]  # nativePush64
    call   QWORD PTR [rip+0x109143]  # nativeCall
    addss  xmm6,DWORD PTR [rip+0xd486b]  # loadConfig
    movabs rdx,0x8e2530aa8ada980e
    mov    rcx,rdx
    call   QWORD PTR [rip+0x109138]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x109127]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10911d]  # nativePush64
    call   QWORD PTR [rip+0x10910f]  # nativeCall
    mov    r10,QWORD PTR [rdi]
    mov    rdx,QWORD PTR [rdi+0x20]
    movabs r8,0xea47fe3719165b94
    mov    eax,DWORD PTR [rip+0x10838c]  # C+0x4e4
    mov    rcx,r8
    mov    QWORD PTR [rsp+0xd8],r10
    mov    QWORD PTR [rsp+0xd0],rdx
    mov    DWORD PTR [rsp+0xcc],eax
    call   QWORD PTR [rip+0x1090e8]  # nativeInit
    mov    rcx,r12
    mov    r12d,0xc1000000
    call   QWORD PTR [rip+0x1090d1]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd8]
    call   QWORD PTR [rip+0x1090c3]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd0]
    call   QWORD PTR [rip+0x1090b5]  # nativePush64
    mov    ecx,0x41000000
    call   QWORD PTR [rip+0x1090aa]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x1090a1]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xcc]
    call   QWORD PTR [rip+0x109094]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10908c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x109084]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10907c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x109074]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10906c]  # nativePush64
    call   QWORD PTR [rip+0x10905e]  # nativeCall
    mov    eax,DWORD PTR [rip+0x1082ec]  # C+0x4e4
    mov    rdx,QWORD PTR [rdi+0x40]
    movabs r8,0xea47fe3719165b94
    mov    r11,QWORD PTR [rdi]
    mov    rcx,r8
    add    eax,0x96
    mov    QWORD PTR [rsp+0xd0],rdx
    mov    QWORD PTR [rsp+0xd8],r11
    mov    DWORD PTR [rsp+0xcc],eax
    call   QWORD PTR [rip+0x109032]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x109021]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd8]
    call   QWORD PTR [rip+0x109013]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xd0]
    call   QWORD PTR [rip+0x109005]  # nativePush64
    mov    ecx,0x41000000
    call   QWORD PTR [rip+0x108ffa]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x108ff1]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xcc]
    call   QWORD PTR [rip+0x108fe4]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x108fdc]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x108fd4]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x108fcc]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x108fc4]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x108fbc]  # nativePush64
    call   QWORD PTR [rip+0x108fae]  # nativeCall
    mov    BYTE PTR [rip+0x107847],0x1  # g_inHit
    call   rsi
    mov    rcx,QWORD PTR [rip+0x1081b6]  # C+0x468
    sub    rcx,QWORD PTR [rip+0x1081a7]  # C+0x460
    mov    BYTE PTR [rip+0x107828],0x0  # g_hitLanded
    mov    DWORD PTR [rip+0x107826],eax  # g_hitStart
    movzx  eax,BYTE PTR [rdi+0x60]
    sar    rcx,0x3
    mov    DWORD PTR [rip+0x10780f],r15d  # g_hitVictim
    mov    BYTE PTR [rip+0x107801],al  # g_hitFinisher
    mov    eax,DWORD PTR [rip+0x1077ff]  # g_hitIndex
    add    eax,0x1
    imul   rcx,r14
    cdq
    idiv   ecx
    mov    DWORD PTR [rip+0x1077ef],edx  # g_hitIndex
    jmp L1c8b0
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1dca0:
    lea    rcx,[rsp+0x150]
    mov    r9d,0x1
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    ecx,DWORD PTR [rip+0x107811]  # g_target
    mov    r9d,0xe6
    mov    r8d,0x28
    mov    edx,0x3c
    call drawTargetBox_4c80
    movss  xmm0,DWORD PTR [rip+0xd447b]  # loadConfig
    xor    edx,edx
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    movss  xmm3,DWORD PTR [rsp+0x158]
    movabs rcx,0x28477ec23d892089
    movss  DWORD PTR [rsp+0x68],xmm0
    movss  xmm2,DWORD PTR [rsp+0x150]
    movss  DWORD PTR [rsp+0x60],xmm0
    movss  DWORD PTR [rsp+0x58],xmm0
    movss  xmm0,DWORD PTR [rip+0xd45ef]  # loadConfig
    addss  xmm0,DWORD PTR [rsp+0x160]
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x20],xmm0
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    DWORD PTR [rsp+0xa8],0x1
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x1
    mov    DWORD PTR [rsp+0x88],0xbe
    mov    DWORD PTR [rsp+0x80],0x28
    mov    DWORD PTR [rsp+0x78],0x3c
    mov    DWORD PTR [rsp+0x70],0xff
    call L17c0
    jmp L1c799
L1ddbf:
    mov    DWORD PTR [rsp+0x20],0x1
    lea    r9,[rip+0xca286]  # __data_end__+0x54
    mov    edx,0xffffffff
    lea    r8,[rip+0xca2bc]  # __data_end__+0x96
    movabs rcx,0x67c540aa08e4a6f5
    mov    DWORD PTR [rip+0x1076e6],0x0  # g_target
    call start_of_game+251488  # void invoke<void, int, char const*, char const*, bool>
    jmp L1c6f0
L1ddf8:
    mov    edx,DWORD PTR [rip+0x1076d2]  # g_combo
    mov    ecx,0x1
    pxor   xmm0,xmm0
    add    edx,0x1
    test   edx,edx
    cmovg  ecx,edx
    sub    ecx,0x1
    cvtsi2ss xmm0,ecx
    jmp L1d170
L1de1b:
    lea    rcx,[rsp+0x150]
    mov    r8d,ebx
    movabs rdx,0x4805d2b1d8cf94a9
    movss  DWORD PTR [rsp+0xd0],xmm2
    movss  DWORD PTR [rsp+0xcc],xmm3
    call start_of_game+249808  # Vector3 invoke<Vector3, int>
    andps  xmm7,XMMWORD PTR [rip+0xd42a2]  # loadConfig
    comiss xmm7,DWORD PTR [rip+0xd4257]  # loadConfig
    movss  xmm3,DWORD PTR [rsp+0xcc]
    movss  xmm2,DWORD PTR [rsp+0xd0]
    ja L1de73
    movss  xmm8,DWORD PTR [rsp+0x160]
L1de73:
    movss  DWORD PTR [rsp+0x20],xmm8
    mov    edx,ebx
    movabs rcx,0x1c99bb7b6e96d16f
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    jmp L1c897
L1de90:
    mov    edx,DWORD PTR [rip+0x10763e]  # g_target
    mov    r9d,0x1
    lea    r8,[rip+0x107f75]  # C+0x478
    mov    ecx,ebx
    call startTakedown_1b290
    jmp L1c8b0
    mov    rbx,rax
    mov    rcx,r12
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    xchg   ax,ax
