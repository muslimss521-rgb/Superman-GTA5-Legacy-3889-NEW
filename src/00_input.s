
# RVA 001390  snprintf(char*, unsigned long long, char const*, ...)
snprintf_1390:
    sub    rsp,0x38
    mov    QWORD PTR [rsp+0x58],r9
    lea    r9,[rsp+0x58]
    mov    QWORD PTR [rsp+0x28],r9
    call start_of_game+210560  # __mingw_vsnprintf
    add    rsp,0x38
    ret
    nop    DWORD PTR [rax]

# RVA 0013b0  LOG(char const*, ...)
LOG_13b0:
    sub    rsp,0x38
    mov    rax,QWORD PTR [rip+0x124485]  # g_log
    mov    QWORD PTR [rsp+0x48],rdx
    mov    QWORD PTR [rsp+0x50],r8
    mov    QWORD PTR [rsp+0x58],r9
    test   rax,rax
    je L1402
    lea    r8,[rsp+0x48]
    mov    rdx,rcx
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x28],r8
    call start_of_game+210480  # __mingw_vfprintf
    mov    rdx,QWORD PTR [rip+0x124455]  # g_log
    mov    ecx,0xa
    call start_of_game+248992  # fputc
    mov    rcx,QWORD PTR [rip+0x124444]  # g_log
    call start_of_game+248976  # fflush
    nop
L1402:
    add    rsp,0x38
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 001410  onKeyboard(unsigned long, unsigned short, unsigned char, int, int, int, int)
onKeyboard_1410:
    push   rsi
    push   rbx
    sub    rsp,0x28
    cmp    ecx,0xff
    ja L1444
    mov    edx,DWORD PTR [rsp+0x70]
    lea    rsi,[rip+0x124317]  # g_keyDown
    mov    ebx,ecx
    test   edx,edx
    je L1450
    cmp    BYTE PTR [rsi+rbx*1],0x0
    je L1440
    lea    rax,[rip+0x124104]  # g_keyReleasedEdge
    mov    BYTE PTR [rax+rbx*1],0x1
L1440:
    mov    BYTE PTR [rsi+rbx*1],0x0
L1444:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1450:
    mov    eax,DWORD PTR [rsp+0x68]
    test   eax,eax
    jne L146f
    cmp    BYTE PTR [rsi+rbx*1],0x0
    jne L146f
    call   QWORD PTR [rip+0x129fac]  # __imp_GetTickCount
    lea    rax,[rip+0x1241d5]  # g_keyPressedEdge
    mov    BYTE PTR [rax+rbx*1],0x1
L146f:
    mov    BYTE PTR [rsi+rbx*1],0x1
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 001480  __tcf_16
L1480:
    mov    rcx,QWORD PTR [rip+0x123e29]  # g_frozen
    test   rcx,rcx
    je L14a0
    mov    rdx,QWORD PTR [rip+0x123e2d]  # g_frozen+0x10
    sub    rdx,rcx
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L14a0:
    ret
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 0014b0  __tcf_13
L14b0:
    mov    rcx,QWORD PTR [rip+0x123ec9]  # g_bullets
    test   rcx,rcx
    je L14d0
    mov    rdx,QWORD PTR [rip+0x123ecd]  # g_bullets+0x10
    sub    rdx,rcx
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L14d0:
    ret
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]

# RVA 0014e0  void std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >::_M_construct<char const*>(char const*, char const*, std::forward_iterator_tag) [clone .isra.0]
L14e0:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x30
    mov    rbx,r8
    mov    rsi,rcx
    mov    rdi,rdx
    sub    rbx,rdx
    mov    QWORD PTR [rsp+0x28],rbx
    cmp    rbx,0xf
    ja L1540
    mov    rcx,QWORD PTR [rcx]
    cmp    rbx,0x1
    jne L1528
    movzx  eax,BYTE PTR [rdx]
    mov    BYTE PTR [rcx],al
    mov    rbx,QWORD PTR [rsp+0x28]
    mov    rcx,QWORD PTR [rsi]
    mov    QWORD PTR [rsi+0x8],rbx
    mov    BYTE PTR [rcx+rbx*1],0x0
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1528:
    test   rbx,rbx
    jne L155c
    mov    QWORD PTR [rsi+0x8],rbx
    mov    BYTE PTR [rcx+rbx*1],0x0
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop    DWORD PTR [rax]
L1540:
    lea    rdx,[rsp+0x28]
    xor    r8d,r8d
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsi],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x28]
    mov    QWORD PTR [rsi+0x10],rax
L155c:
    mov    r8,rbx
    mov    rdx,rdi
    call start_of_game+249088  # memcpy
    mov    rbx,QWORD PTR [rsp+0x28]
    mov    rcx,QWORD PTR [rsi]
    mov    QWORD PTR [rsi+0x8],rbx
    mov    BYTE PTR [rcx+rbx*1],0x0
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop

# RVA 001580  void invoke<void, int, float, float, float, int, int, int, int, int, int, float, float, float, int, int, int, int, bool, bool, int, bool, decltype(nullptr), decltype(nullptr), bool>(unsigned long long, int, float, float, float, int, int, int, int, int, int, float, float, float, int, int, int, int, bool, bool, int, bool, decltype(nullptr), decltype(nullptr), bool) [clone .isra.0]
L1580:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xa8
    movups XMMWORD PTR [rsp+0x40],xmm6
    movups XMMWORD PTR [rsp+0x50],xmm7
    movups XMMWORD PTR [rsp+0x60],xmm8
    movups XMMWORD PTR [rsp+0x70],xmm9
    movups XMMWORD PTR [rsp+0x80],xmm10
    movups XMMWORD PTR [rsp+0x90],xmm11
    mov    esi,DWORD PTR [rsp+0x130]
    mov    edi,DWORD PTR [rsp+0x138]
    mov    eax,DWORD PTR [rsp+0x128]
    mov    r8d,DWORD PTR [rsp+0x160]
    mov    r9d,DWORD PTR [rsp+0x168]
    mov    r10d,DWORD PTR [rsp+0x170]
    mov    r11d,DWORD PTR [rsp+0x178]
    movss  xmm11,DWORD PTR [rsp+0x110]
    movss  xmm10,DWORD PTR [rsp+0x148]
    mov    DWORD PTR [rsp+0x24],esi
    mov    ebx,edx
    movups xmm7,xmm2
    mov    edx,DWORD PTR [rsp+0x140]
    mov    DWORD PTR [rsp+0x28],edi
    movups xmm6,xmm3
    movss  xmm9,DWORD PTR [rsp+0x150]
    mov    r15d,DWORD PTR [rsp+0x118]
    mov    DWORD PTR [rsp+0x20],eax
    movss  xmm8,DWORD PTR [rsp+0x158]
    mov    r14d,DWORD PTR [rsp+0x120]
    mov    DWORD PTR [rsp+0x2c],edx
    mov    r13d,DWORD PTR [rsp+0x180]
    mov    r12d,DWORD PTR [rsp+0x188]
    mov    DWORD PTR [rsp+0x30],r8d
    mov    ebp,DWORD PTR [rsp+0x190]
    mov    edi,DWORD PTR [rsp+0x198]
    mov    DWORD PTR [rsp+0x34],r9d
    mov    esi,DWORD PTR [rsp+0x1a0]
    mov    DWORD PTR [rsp+0x38],r10d
    mov    DWORD PTR [rsp+0x3c],r11d
    call   QWORD PTR [rip+0x12557a]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x12556a]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x125560]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x125556]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x12554b]  # nativePush64
    mov    ecx,r15d
    call   QWORD PTR [rip+0x125542]  # nativePush64
    mov    ecx,r14d
    call   QWORD PTR [rip+0x125539]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x20]
    call   QWORD PTR [rip+0x12552f]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x24]
    call   QWORD PTR [rip+0x125525]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x28]
    call   QWORD PTR [rip+0x12551b]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x2c]
    call   QWORD PTR [rip+0x125511]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x125506]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x1254fb]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x1254f0]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x30]
    call   QWORD PTR [rip+0x1254e6]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x34]
    call   QWORD PTR [rip+0x1254dc]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x38]
    call   QWORD PTR [rip+0x1254d2]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x3c]
    call   QWORD PTR [rip+0x1254c8]  # nativePush64
    movzx  ecx,r13b
    call   QWORD PTR [rip+0x1254be]  # nativePush64
    movzx  ecx,r12b
    call   QWORD PTR [rip+0x1254b4]  # nativePush64
    mov    ecx,ebp
    call   QWORD PTR [rip+0x1254ac]  # nativePush64
    movzx  ecx,dil
    call   QWORD PTR [rip+0x1254a2]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12549a]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x125492]  # nativePush64
    movzx  ecx,sil
    call   QWORD PTR [rip+0x125488]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x40]
    movups xmm7,XMMWORD PTR [rsp+0x50]
    movups xmm8,XMMWORD PTR [rsp+0x60]
    movups xmm9,XMMWORD PTR [rsp+0x70]
    movups xmm10,XMMWORD PTR [rsp+0x80]
    movups xmm11,XMMWORD PTR [rsp+0x90]
    add    rsp,0xa8
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    rex.W jmp QWORD PTR [rip+0x12543d]  # nativeCall
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    xchg   ax,ax

# RVA 0017c0  void invoke<void, int, float, float, float, float, float, float, float, float, float, float, float, float, int, int, int, int, bool, bool, int, bool, decltype(nullptr), decltype(nullptr), bool>(unsigned long long, int, float, float, float, float, float, float, float, float, float, float, float, float, int, int, int, int, bool, bool, int, bool, decltype(nullptr), decltype(nullptr), bool) [clone .isra.0]
L17c0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xd8
    movups XMMWORD PTR [rsp+0x30],xmm6
    movups XMMWORD PTR [rsp+0x40],xmm7
    movups XMMWORD PTR [rsp+0x50],xmm8
    movups XMMWORD PTR [rsp+0x60],xmm9
    movups XMMWORD PTR [rsp+0x70],xmm10
    movups XMMWORD PTR [rsp+0x80],xmm11
    movups XMMWORD PTR [rsp+0x90],xmm12
    movups XMMWORD PTR [rsp+0xa0],xmm13
    movups XMMWORD PTR [rsp+0xb0],xmm14
    movups XMMWORD PTR [rsp+0xc0],xmm15
    mov    eax,DWORD PTR [rsp+0x190]
    mov    esi,DWORD PTR [rsp+0x198]
    movss  xmm0,DWORD PTR [rsp+0x148]
    movss  xmm1,DWORD PTR [rsp+0x140]
    movss  xmm15,DWORD PTR [rsp+0x150]
    movss  xmm12,DWORD PTR [rsp+0x158]
    movss  xmm11,DWORD PTR [rsp+0x160]
    movss  xmm10,DWORD PTR [rsp+0x168]
    movups xmm14,xmm2
    movups xmm13,xmm3
    mov    ebx,edx
    mov    DWORD PTR [rsp+0x20],eax
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm9,DWORD PTR [rsp+0x170]
    movss  xmm8,DWORD PTR [rsp+0x178]
    movss  DWORD PTR [rsp+0x2c],xmm1
    mov    r15d,DWORD PTR [rsp+0x1a0]
    movss  xmm7,DWORD PTR [rsp+0x180]
    movss  xmm6,DWORD PTR [rsp+0x188]
    mov    DWORD PTR [rsp+0x24],esi
    mov    r14d,DWORD PTR [rsp+0x1a8]
    mov    r13d,DWORD PTR [rsp+0x1b0]
    mov    r12d,DWORD PTR [rsp+0x1b8]
    mov    ebp,DWORD PTR [rsp+0x1c0]
    mov    edi,DWORD PTR [rsp+0x1c8]
    mov    esi,DWORD PTR [rsp+0x1d0]
    call   QWORD PTR [rip+0x12531d]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x12530d]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x125302]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x1252f7]  # nativePush64
    movss  xmm1,DWORD PTR [rsp+0x2c]
    movd   ecx,xmm1
    call   QWORD PTR [rip+0x1252e7]  # nativePush64
    movss  xmm0,DWORD PTR [rsp+0x28]
    movd   ecx,xmm0
    call   QWORD PTR [rip+0x1252d7]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x1252cc]  # nativePush64
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x1252c1]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x1252b6]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x1252ab]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x1252a0]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x125295]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x12528b]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x125281]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x20]
    call   QWORD PTR [rip+0x125277]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0x24]
    call   QWORD PTR [rip+0x12526d]  # nativePush64
    mov    ecx,r15d
    call   QWORD PTR [rip+0x125264]  # nativePush64
    mov    ecx,r14d
    call   QWORD PTR [rip+0x12525b]  # nativePush64
    movzx  ecx,r13b
    call   QWORD PTR [rip+0x125251]  # nativePush64
    movzx  ecx,r12b
    call   QWORD PTR [rip+0x125247]  # nativePush64
    mov    ecx,ebp
    call   QWORD PTR [rip+0x12523f]  # nativePush64
    movzx  ecx,dil
    call   QWORD PTR [rip+0x125235]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12522d]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x125225]  # nativePush64
    movzx  ecx,sil
    call   QWORD PTR [rip+0x12521b]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x30]
    movups xmm7,XMMWORD PTR [rsp+0x40]
    movups xmm8,XMMWORD PTR [rsp+0x50]
    movups xmm9,XMMWORD PTR [rsp+0x60]
    movups xmm11,XMMWORD PTR [rsp+0x80]
    movups xmm10,XMMWORD PTR [rsp+0x70]
    movups xmm12,XMMWORD PTR [rsp+0x90]
    movups xmm13,XMMWORD PTR [rsp+0xa0]
    movups xmm14,XMMWORD PTR [rsp+0xb0]
    movups xmm15,XMMWORD PTR [rsp+0xc0]
    add    rsp,0xd8
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    rex.W jmp QWORD PTR [rip+0x1251af]  # nativeCall
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 001a50  raycast(Vector3 const&, Vector3 const&, int, Vector3&, int&) [clone .constprop.0] [clone .isra.0]
raycast_1a50:
    push   rsi
    push   rbx
    sub    rsp,0x98
    movups XMMWORD PTR [rsp+0x50],xmm6
    movups XMMWORD PTR [rsp+0x60],xmm7
    movups XMMWORD PTR [rsp+0x70],xmm8
    movups XMMWORD PTR [rsp+0x80],xmm9
    movabs rcx,0x377906d8a31e5586
    mov    rbx,QWORD PTR [rsp+0xf0]
    movups xmm9,xmm0
    movups xmm8,xmm1
    movups xmm7,xmm2
    movups xmm6,xmm3
    call   QWORD PTR [rip+0x125168]  # nativeInit
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x125155]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x12514a]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x125140]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x125136]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xd0]
    call   QWORD PTR [rip+0x125129]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xd8]
    call   QWORD PTR [rip+0x12511c]  # nativePush64
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x125111]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xe0]
    call   QWORD PTR [rip+0x125104]  # nativePush64
    mov    ecx,0x7
    call   QWORD PTR [rip+0x1250f9]  # nativePush64
    call   QWORD PTR [rip+0x1250eb]  # nativeCall
    movabs rcx,0x3d87450e15d98694
    mov    esi,DWORD PTR [rax]
    mov    DWORD PTR [rsp+0x2c],0x0
    mov    QWORD PTR [rsp+0x30],0x0
    mov    QWORD PTR [rsp+0x38],0x0
    mov    QWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rbx],0x0
    call   QWORD PTR [rip+0x1250c0]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x1250b0]  # nativePush64
    lea    rcx,[rsp+0x2c]
    call   QWORD PTR [rip+0x1250a5]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0xe8]
    call   QWORD PTR [rip+0x125097]  # nativePush64
    lea    rcx,[rsp+0x30]
    call   QWORD PTR [rip+0x12508c]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x125083]  # nativePush64
    call   QWORD PTR [rip+0x125075]  # nativeCall
    mov    eax,DWORD PTR [rsp+0x2c]
    movups xmm6,XMMWORD PTR [rsp+0x50]
    movups xmm7,XMMWORD PTR [rsp+0x60]
    movups xmm8,XMMWORD PTR [rsp+0x70]
    movups xmm9,XMMWORD PTR [rsp+0x80]
    test   eax,eax
    setne  al
    add    rsp,0x98
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 001bb0  vlen(Vector3 const&) [clone .isra.0]
vlen_1bb0:
    mulss  xmm1,xmm1
    mulss  xmm0,xmm0
    mulss  xmm2,xmm2
    addss  xmm0,xmm1
    addss  xmm0,xmm2
    sqrtss xmm0,xmm0
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 001bd0  __tcf_19
L1bd0:
    push   rbx
    sub    rsp,0x20
    mov    rbx,QWORD PTR [rip+0x1204d4]  # g_meltHeat+0x10
    test   rbx,rbx
    je L1bfd
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1be8:
    mov    rcx,rbx
    mov    rbx,QWORD PTR [rbx]
    mov    edx,0x10
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    jne L1be8
L1bfd:
    mov    rax,QWORD PTR [rip+0x1204a4]  # g_meltHeat+0x8
    mov    rcx,QWORD PTR [rip+0x120495]  # g_meltHeat
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x12047f]  # g_meltHeat
    lea    rax,[rip+0x1204a8]  # g_meltHeat+0x30
    mov    QWORD PTR [rip+0x120485],0x0  # g_meltHeat+0x18
    mov    QWORD PTR [rip+0x120472],0x0  # g_meltHeat+0x10
    mov    rdx,QWORD PTR [rip+0x120463]  # g_meltHeat+0x8
    cmp    rcx,rax
    je L1c60
    shl    rdx,0x3
    add    rsp,0x20
    pop    rbx
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1c60:
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]

# RVA 001c70  std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >::operator=(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >&&) [clone .isra.0]
L1c70:
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    r8,QWORD PTR [rdx+0x8]
    mov    rsi,rcx
    mov    rcx,QWORD PTR [rcx]
    mov    rbx,rdx
    mov    rdx,QWORD PTR [rdx]
    lea    rax,[rsi+0x10]
    cmp    rcx,rax
    lea    rax,[rbx+0x10]
    je L1cd0
    cmp    rax,rdx
    je L1cf0
    mov    QWORD PTR [rsi],rdx
    mov    r9,QWORD PTR [rsi+0x10]
    mov    QWORD PTR [rsi+0x8],r8
    mov    rdx,QWORD PTR [rbx+0x10]
    mov    QWORD PTR [rsi+0x10],rdx
    test   rcx,rcx
    je L1d20
    mov    QWORD PTR [rbx],rcx
    mov    QWORD PTR [rbx+0x10],r9
L1cb7:
    mov    QWORD PTR [rbx+0x8],0x0
    mov    BYTE PTR [rcx],0x0
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1cd0:
    cmp    rax,rdx
    je L1cf0
    mov    QWORD PTR [rsi],rdx
    mov    rcx,rax
    mov    QWORD PTR [rsi+0x8],r8
    mov    rdx,QWORD PTR [rbx+0x10]
    mov    QWORD PTR [rsi+0x10],rdx
L1ce7:
    mov    QWORD PTR [rbx],rcx
    jmp L1cb7
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1cf0:
    cmp    rsi,rbx
    je L1d40
    test   r8,r8
    je L1d0c
    cmp    r8,0x1
    je L1d28
    call start_of_game+249088  # memcpy
    mov    r8,QWORD PTR [rbx+0x8]
    mov    rcx,QWORD PTR [rsi]
L1d0c:
    mov    QWORD PTR [rsi+0x8],r8
    mov    BYTE PTR [rcx+r8*1],0x0
    mov    rcx,QWORD PTR [rbx]
    jmp L1cb7
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1d20:
    mov    rcx,rax
    jmp L1ce7
    nop    DWORD PTR [rax]
L1d28:
    movzx  eax,BYTE PTR [rdx]
    mov    BYTE PTR [rcx],al
    mov    r8,QWORD PTR [rbx+0x8]
    mov    rcx,QWORD PTR [rsi]
    jmp L1d0c
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1d40:
    mov    rcx,rdx
    jmp L1cb7
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 001d50  void std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >::_M_construct<char*>(char*, char*, std::forward_iterator_tag) [clone .isra.0]
L1d50:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x30
    mov    rbx,r8
    mov    rsi,rcx
    mov    rdi,rdx
    sub    rbx,rdx
    mov    QWORD PTR [rsp+0x28],rbx
    cmp    rbx,0xf
    ja L1db0
    mov    rcx,QWORD PTR [rcx]
    cmp    rbx,0x1
    jne L1d98
    movzx  eax,BYTE PTR [rdx]
    mov    BYTE PTR [rcx],al
    mov    rbx,QWORD PTR [rsp+0x28]
    mov    rcx,QWORD PTR [rsi]
    mov    QWORD PTR [rsi+0x8],rbx
    mov    BYTE PTR [rcx+rbx*1],0x0
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1d98:
    test   rbx,rbx
    jne L1dcc
    mov    QWORD PTR [rsi+0x8],rbx
    mov    BYTE PTR [rcx+rbx*1],0x0
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop    DWORD PTR [rax]
L1db0:
    lea    rdx,[rsp+0x28]
    xor    r8d,r8d
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsi],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x28]
    mov    QWORD PTR [rsi+0x10],rax
L1dcc:
    mov    r8,rbx
    mov    rdx,rdi
    call start_of_game+249088  # memcpy
    mov    rbx,QWORD PTR [rsp+0x28]
    mov    rcx,QWORD PTR [rsi]
    mov    QWORD PTR [rsi+0x8],rbx
    mov    BYTE PTR [rcx+rbx*1],0x0
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop

# RVA 001df0  __tcf_15
L1df0:
    push   rbx
    sub    rsp,0x20
    mov    rbx,QWORD PTR [rip+0x123514]  # g_lastImpact+0x10
    test   rbx,rbx
    je L1e1d
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1e08:
    mov    rcx,rbx
    mov    rbx,QWORD PTR [rbx]
    mov    edx,0x28
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    jne L1e08
L1e1d:
    mov    rax,QWORD PTR [rip+0x1234e4]  # g_lastImpact+0x8
    mov    rcx,QWORD PTR [rip+0x1234d5]  # g_lastImpact
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x1234bf]  # g_lastImpact
    lea    rax,[rip+0x1234e8]  # g_lastImpact+0x30
    mov    QWORD PTR [rip+0x1234c5],0x0  # g_lastImpact+0x18
    mov    QWORD PTR [rip+0x1234b2],0x0  # g_lastImpact+0x10
    mov    rdx,QWORD PTR [rip+0x1234a3]  # g_lastImpact+0x8
    cmp    rcx,rax
    je L1e80
    shl    rdx,0x3
    add    rsp,0x20
    pop    rbx
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1e80:
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]

# RVA 001e90  std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string<std::allocator<char> >(char const*, std::allocator<char> const&) [clone .isra.0]
L1e90:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x38
    lea    rbp,[rcx+0x10]
    mov    rbx,rcx
    mov    rdi,rdx
    mov    QWORD PTR [rcx],rbp
    test   rdx,rdx
    je L1f27
    mov    rcx,rdx
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x28],rax
    mov    rsi,rax
    cmp    rax,0xf
    ja L1ef0
    cmp    rax,0x1
    jne L1ee0
    movzx  edx,BYTE PTR [rdi]
    mov    BYTE PTR [rbx+0x10],dl
L1ecc:
    mov    QWORD PTR [rbx+0x8],rax
    mov    BYTE PTR [rbp+rax*1+0x0],0x0
    add    rsp,0x38
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    xchg   ax,ax
L1ee0:
    test   rax,rax
    je L1ecc
    jmp L1f0f
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1ef0:
    lea    rdx,[rsp+0x28]
    xor    r8d,r8d
    mov    rcx,rbx
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rbx],rax
    mov    rbp,rax
    mov    rax,QWORD PTR [rsp+0x28]
    mov    QWORD PTR [rbx+0x10],rax
L1f0f:
    mov    rcx,rbp
    mov    r8,rsi
    mov    rdx,rdi
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x28]
    mov    rbp,QWORD PTR [rbx]
    jmp L1ecc
L1f27:
    lea    rcx,[rip+0xe60d2]  # __data_end__
    call start_of_game+933584  # std::__throw_logic_error
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop

# RVA 001f40  __tcf_5
L1f40:
    push   rbx
    sub    rsp,0x20
    mov    rbx,QWORD PTR [rip+0x120104]  # applyLaserEffect
    test   rbx,rbx
    je L1f6d
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1f58:
    mov    rcx,rbx
    mov    rbx,QWORD PTR [rbx]
    mov    edx,0x10
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    jne L1f58
L1f6d:
    mov    rax,QWORD PTR [rip+0x1200d4]  # applyLaserEffect
    mov    rcx,QWORD PTR [rip+0x1200c5]  # applyLaserEffect
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x1200af]  # applyLaserEffect
    lea    rax,[rip+0x1200d8]  # applyLaserEffect
    mov    QWORD PTR [rip+0x1200b5],0x0  # applyLaserEffect
    mov    QWORD PTR [rip+0x1200a2],0x0  # applyLaserEffect
    mov    rdx,QWORD PTR [rip+0x120093]  # applyLaserEffect
    cmp    rcx,rax
    je L1fd0
    shl    rdx,0x3
    add    rsp,0x20
    pop    rbx
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1fd0:
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]

# RVA 001fe0  __tcf_14
L1fe0:
    push   rbx
    sub    rsp,0x20
    mov    rbx,QWORD PTR [rip+0x123364]  # g_lastShotAt+0x10
    test   rbx,rbx
    je L200d
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1ff8:
    mov    rcx,rbx
    mov    rbx,QWORD PTR [rbx]
    mov    edx,0x10
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    jne L1ff8
L200d:
    mov    rax,QWORD PTR [rip+0x123334]  # g_lastShotAt+0x8
    mov    rcx,QWORD PTR [rip+0x123325]  # g_lastShotAt
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x12330f]  # g_lastShotAt
    lea    rax,[rip+0x123338]  # g_lastShotAt+0x30
    mov    QWORD PTR [rip+0x123315],0x0  # g_lastShotAt+0x18
    mov    QWORD PTR [rip+0x123302],0x0  # g_lastShotAt+0x10
    mov    rdx,QWORD PTR [rip+0x1232f3]  # g_lastShotAt+0x8
    cmp    rcx,rax
    je L2070
    shl    rdx,0x3
    add    rsp,0x20
    pop    rbx
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2070:
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]

# RVA 002080  __tcf_12
L2080:
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    rsi,QWORD PTR [rip+0x123343]  # g_cdUntil+0x10
    test   rsi,rsi
    je L20ca
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L2098:
    mov    rbx,rsi
    mov    rsi,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L20b8
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L20b8:
    mov    edx,0x38
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L2098
L20ca:
    mov    rax,QWORD PTR [rip+0x1232f7]  # g_cdUntil+0x8
    mov    rcx,QWORD PTR [rip+0x1232e8]  # g_cdUntil
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x1232d2]  # g_cdUntil
    lea    rax,[rip+0x1232fb]  # g_cdUntil+0x30
    mov    QWORD PTR [rip+0x1232d8],0x0  # g_cdUntil+0x18
    mov    QWORD PTR [rip+0x1232c5],0x0  # g_cdUntil+0x10
    mov    rdx,QWORD PTR [rip+0x1232b6]  # g_cdUntil+0x8
    cmp    rcx,rax
    je L2130
    shl    rdx,0x3
    add    rsp,0x28
    pop    rbx
    pop    rsi
    jmp start_of_game+927136  # operator delete
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L2130:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 002140  __tcf_18
L2140:
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    rsi,QWORD PTR [rip+0x123103]  # g_animReq+0x10
    test   rsi,rsi
    je L218a
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L2158:
    mov    rbx,rsi
    mov    rsi,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L2178
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L2178:
    mov    edx,0x38
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L2158
L218a:
    mov    rax,QWORD PTR [rip+0x1230b7]  # g_animReq+0x8
    mov    rcx,QWORD PTR [rip+0x1230a8]  # g_animReq
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x123092]  # g_animReq
    lea    rax,[rip+0x1230bb]  # g_animReq+0x30
    mov    QWORD PTR [rip+0x123098],0x0  # g_animReq+0x18
    mov    QWORD PTR [rip+0x123085],0x0  # g_animReq+0x10
    mov    rdx,QWORD PTR [rip+0x123076]  # g_animReq+0x8
    cmp    rcx,rax
    je L21f0
    shl    rdx,0x3
    add    rsp,0x28
    pop    rbx
    pop    rsi
    jmp start_of_game+927136  # operator delete
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L21f0:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 002200  __tcf_0
L2200:
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    rsi,QWORD PTR [rip+0x123003]  # animState
    test   rsi,rsi
    je L224a
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L2218:
    mov    rbx,rsi
    mov    rsi,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L2238
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L2238:
    mov    edx,0x38
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L2218
L224a:
    mov    rax,QWORD PTR [rip+0x122fb7]  # animState
    mov    rcx,QWORD PTR [rip+0x122fa8]  # animState
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x122f92]  # animState
    lea    rax,[rip+0x122fbb]  # animState
    mov    QWORD PTR [rip+0x122f98],0x0  # animState
    mov    QWORD PTR [rip+0x122f85],0x0  # animState
    mov    rdx,QWORD PTR [rip+0x122f76]  # animState
    cmp    rcx,rax
    je L22b0
    shl    rdx,0x3
    add    rsp,0x28
    pop    rbx
    pop    rsi
    jmp start_of_game+927136  # operator delete
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L22b0:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 0022c0  __tcf_17
L22c0:
    mov    rcx,QWORD PTR [rip+0x122fc9]  # g_scriptFires
    test   rcx,rcx
    je L22e0
    mov    rdx,QWORD PTR [rip+0x122fcd]  # g_scriptFires+0x10
    sub    rdx,rcx
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L22e0:
    ret
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 0022f0  __tcf_7
L22f0:
    mov    rcx,QWORD PTR [rip+0x123689]  # g_iniPath
    lea    rax,[rip+0x123692]  # g_iniPath+0x10
    cmp    rcx,rax
    je L2318
    mov    rax,QWORD PTR [rip+0x123686]  # g_iniPath+0x10
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2318:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 002320  __tcf_11
L2320:
    mov    rcx,QWORD PTR [rip+0x123179]  # g_sceneVictimAnim
    lea    rax,[rip+0x123182]  # g_sceneVictimAnim+0x10
    cmp    rcx,rax
    je L2348
    mov    rax,QWORD PTR [rip+0x123176]  # g_sceneVictimAnim+0x10
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2348:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 002350  __tcf_4
L2350:
    mov    rcx,QWORD PTR [rip+0x11fda9]  # tickFlight
    lea    rax,[rip+0x11fdb2]  # tickFlight
    cmp    rcx,rax
    je L2378
    mov    rax,QWORD PTR [rip+0x11fda6]  # tickFlight
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2378:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 002380  __tcf_1
L2380:
    mov    rcx,QWORD PTR [rip+0x11fe39]  # tickFlight
    lea    rax,[rip+0x11fe42]  # tickFlight
    cmp    rcx,rax
    je L23a8
    mov    rax,QWORD PTR [rip+0x11fe36]  # tickFlight
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L23a8:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 0023b0  __tcf_2
L23b0:
    mov    rcx,QWORD PTR [rip+0x11fdc9]  # tickFlight
    lea    rax,[rip+0x11fdd2]  # tickFlight
    cmp    rcx,rax
    je L23d8
    mov    rax,QWORD PTR [rip+0x11fdc6]  # tickFlight
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L23d8:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 0023e0  __tcf_9
L23e0:
    mov    rcx,QWORD PTR [rip+0x123559]  # g_sfxPath
    lea    rax,[rip+0x123562]  # g_sfxPath+0x10
    cmp    rcx,rax
    je L2408
    mov    rax,QWORD PTR [rip+0x123556]  # g_sfxPath+0x10
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2408:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 002410  __tcf_8
L2410:
    mov    rcx,QWORD PTR [rip+0x123549]  # g_logPath
    lea    rax,[rip+0x123552]  # g_logPath+0x10
    cmp    rcx,rax
    je L2438
    mov    rax,QWORD PTR [rip+0x123546]  # g_logPath+0x10
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2438:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 002440  __tcf_3
L2440:
    mov    rcx,QWORD PTR [rip+0x11fcf9]  # tickFlight
    lea    rax,[rip+0x11fd02]  # tickFlight
    cmp    rcx,rax
    je L2468
    mov    rax,QWORD PTR [rip+0x11fcf6]  # tickFlight
    lea    rdx,[rax+0x1]
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2468:
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 002470  headPos(int)
headPos_2470:
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    ebx,edx
    mov    rsi,rcx
    movabs rcx,0x3f428d08be5aae31
    call   QWORD PTR [rip+0x124775]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x124764]  # nativePush64
    mov    ecx,0x796e
    call   QWORD PTR [rip+0x124759]  # nativePush64
    call   QWORD PTR [rip+0x12474b]  # nativeCall
    movabs rcx,0x17c07fc640e86b4e
    call   QWORD PTR [rip+0x12474b]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x12473a]  # nativePush64
    mov    ecx,0x796e
    call   QWORD PTR [rip+0x12472f]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x124727]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12471f]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x124717]  # nativePush64
    call   QWORD PTR [rip+0x124709]  # nativeCall
    movdqu xmm0,XMMWORD PTR [rax]
    mov    rax,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsi+0x10],rax
    mov    rax,rsi
    movups XMMWORD PTR [rsi],xmm0
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret

# RVA 002500  vnorm(Vector3 const&) [clone .isra.0]
vnorm_2500:
    movups xmm0,xmm2
    movups xmm4,xmm1
    mov    rax,rcx
    mulss  xmm4,xmm1
    mulss  xmm0,xmm2
    addss  xmm0,xmm4
    movups xmm4,xmm3
    mulss  xmm4,xmm3
    addss  xmm0,xmm4
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xefb7d]  # loadConfig
    jbe L2570
    movss  xmm4,DWORD PTR [rip+0xefb77]  # loadConfig
    mov    DWORD PTR [rcx+0x4],0x0
    mov    DWORD PTR [rcx+0xc],0x0
    divss  xmm4,xmm0
    mov    DWORD PTR [rcx+0x14],0x0
    mulss  xmm1,xmm4
    mulss  xmm2,xmm4
    mulss  xmm4,xmm3
    movss  DWORD PTR [rcx],xmm1
    movss  DWORD PTR [rcx+0x8],xmm2
    movss  DWORD PTR [rcx+0x10],xmm4
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L2570:
    mov    QWORD PTR [rcx],0x0
    mov    QWORD PTR [rcx+0x8],0x0
    mov    QWORD PTR [rcx+0x10],0x0
    ret
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 002590  camDir()
camDir_2590:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x68
    movups XMMWORD PTR [rsp+0x30],xmm6
    movups XMMWORD PTR [rsp+0x40],xmm7
    movups XMMWORD PTR [rsp+0x50],xmm8
    mov    rbx,rcx
    lea    rdi,[rsp+0x2c]
    lea    rbp,[rsp+0x28]
    movabs rcx,0x837765a25378f0bb
    call   QWORD PTR [rip+0x12463b]  # nativeInit
    mov    ecx,0x2
    call   QWORD PTR [rip+0x124628]  # nativePush64
    call   QWORD PTR [rip+0x12461a]  # nativeCall
    movss  xmm7,DWORD PTR [rip+0xefad2]  # loadConfig
    mov    r8,rbp
    mov    rdx,rdi
    movss  xmm0,DWORD PTR [rax+0x10]
    mov    rsi,rax
    mulss  xmm0,xmm7
    call start_of_game+210928  # sincosf
    mulss  xmm7,DWORD PTR [rsi]
    mov    r8,rbp
    mov    rdx,rdi
    movss  xmm8,DWORD PTR [rsp+0x28]
    movss  xmm6,DWORD PTR [rsp+0x2c]
    movups xmm0,xmm7
    call start_of_game+210928  # sincosf
    movss  xmm0,DWORD PTR [rsp+0x28]
    xorps  xmm6,XMMWORD PTR [rip+0xefa9f]  # loadConfig
    mov    rax,rbx
    mov    DWORD PTR [rbx+0x4],0x0
    mulss  xmm6,xmm0
    mov    DWORD PTR [rbx+0xc],0x0
    mulss  xmm8,xmm0
    movss  DWORD PTR [rbx],xmm6
    movss  DWORD PTR [rbx+0x8],xmm8
    movss  xmm0,DWORD PTR [rsp+0x2c]
    mov    DWORD PTR [rbx+0x14],0x0
    movss  DWORD PTR [rbx+0x10],xmm0
    movups xmm6,XMMWORD PTR [rsp+0x30]
    movups xmm7,XMMWORD PTR [rsp+0x40]
    movups xmm8,XMMWORD PTR [rsp+0x50]
    add    rsp,0x68
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret

# RVA 002670  notify(char const*) [clone .part.0]
notify_2670:
    push   rbx
    sub    rsp,0x20
    mov    rbx,rcx
    movabs rcx,0x202709f4c58a0424
    call   QWORD PTR [rip+0x124578]  # nativeInit
    lea    rcx,[rip+0xe59a3]  # __data_end__+0x32
    call   QWORD PTR [rip+0x124563]  # nativePush64
    call   QWORD PTR [rip+0x124555]  # nativeCall
    movabs rcx,0x6c188be134e074aa
    call   QWORD PTR [rip+0x124555]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x124544]  # nativePush64
    call   QWORD PTR [rip+0x124536]  # nativeCall
    movabs rcx,0x2ed7843f8f801023
    call   QWORD PTR [rip+0x124536]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x124526]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x12451b]  # nativePush64
    nop
    add    rsp,0x20
    pop    rbx
    rex.W jmp QWORD PTR [rip+0x124506]  # nativeCall
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 0026f0  screenLine(float, float, float, float, float, int, int, int, int)
screenLine_26f0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xa8
    movups XMMWORD PTR [rsp+0x30],xmm6
    movups XMMWORD PTR [rsp+0x40],xmm7
    movups XMMWORD PTR [rsp+0x50],xmm8
    movups XMMWORD PTR [rsp+0x60],xmm9
    movups XMMWORD PTR [rsp+0x70],xmm10
    movups XMMWORD PTR [rsp+0x80],xmm11
    movups XMMWORD PTR [rsp+0x90],xmm12
    movss  xmm4,DWORD PTR [rsp+0x110]
    subss  xmm2,xmm0
    subss  xmm3,xmm1
    movups xmm11,xmm1
    movups xmm10,xmm0
    movups xmm8,xmm2
    movss  xmm2,DWORD PTR [rip+0xef97a]  # loadConfig
    movups xmm1,xmm3
    movups xmm9,xmm3
    movups xmm0,xmm8
    divss  xmm1,xmm2
    mulss  xmm0,xmm8
    mulss  xmm1,xmm1
    addss  xmm0,xmm1
    movss  xmm1,DWORD PTR [rip+0xef92e]  # loadConfig
    sqrtss xmm0,xmm0
    comiss xmm1,xmm0
    ja L2895
    movss  xmm1,DWORD PTR [rip+0xef945]  # loadConfig
    mov    eax,0x5a
    pxor   xmm12,xmm12
    mov    r15d,DWORD PTR [rsp+0x118]
    mulss  xmm2,xmm4
    mov    r14d,DWORD PTR [rsp+0x120]
    movd   edi,xmm4
    mov    r13d,DWORD PTR [rsp+0x128]
    mulss  xmm1,xmm4
    movsxd r12,DWORD PTR [rsp+0x130]
    movabs rbp,0x3a618a217e5154f0
    divss  xmm0,xmm1
    cvttss2si ebx,xmm0
    cmp    ebx,eax
    cmovg  ebx,eax
    mov    eax,0x2
    cmp    ebx,eax
    cmovl  ebx,eax
    movd   eax,xmm2
    xor    esi,esi
    mov    QWORD PTR [rsp+0x28],rax
    cvtsi2ss xmm12,ebx
    add    ebx,0x1
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L2800:
    pxor   xmm0,xmm0
    movups xmm7,xmm9
    mov    rcx,rbp
    cvtsi2ss xmm0,esi
    add    esi,0x1
    divss  xmm0,xmm12
    mulss  xmm7,xmm0
    mulss  xmm0,xmm8
    addss  xmm7,xmm11
    movups xmm6,xmm0
    call   QWORD PTR [rip+0x1243d2]  # nativeInit
    addss  xmm6,xmm10
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x1243bb]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x1243b1]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x1243a8]  # nativePush64
    mov    rcx,QWORD PTR [rsp+0x28]
    call   QWORD PTR [rip+0x12439d]  # nativePush64
    mov    rcx,r15
    call   QWORD PTR [rip+0x124394]  # nativePush64
    mov    rcx,r14
    call   QWORD PTR [rip+0x12438b]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x124382]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x124379]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x124371]  # nativePush64
    call   QWORD PTR [rip+0x124363]  # nativeCall
    cmp    esi,ebx
    jne L2800
L2895:
    movups xmm6,XMMWORD PTR [rsp+0x30]
    movups xmm7,XMMWORD PTR [rsp+0x40]
    movups xmm8,XMMWORD PTR [rsp+0x50]
    movups xmm9,XMMWORD PTR [rsp+0x60]
    movups xmm11,XMMWORD PTR [rsp+0x80]
    movups xmm10,XMMWORD PTR [rsp+0x70]
    movups xmm12,XMMWORD PTR [rsp+0x90]
    add    rsp,0xa8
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

# RVA 0028e0  __tcf_10
L28e0:
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    rcx,QWORD PTR [rip+0x123023]  # g_audio+0xb0
    test   rcx,rcx
    je L2901
    mov    rdx,QWORD PTR [rip+0x123027]  # g_audio+0xc0
    sub    rdx,rcx
    call start_of_game+927136  # operator delete
L2901:
    mov    rsi,QWORD PTR [rip+0x122fe0]  # g_audio+0x88
    test   rsi,rsi
    je L2942
    nop    DWORD PTR [rax]
L2910:
    mov    rbx,rsi
    mov    rsi,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L2930
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L2930:
    mov    edx,0x38
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L2910
L2942:
    mov    rax,QWORD PTR [rip+0x122f97]  # g_audio+0x80
    mov    rcx,QWORD PTR [rip+0x122f88]  # g_audio+0x78
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x122f72]  # g_audio+0x78
    lea    rax,[rip+0x122f9b]  # g_audio+0xa8
    mov    QWORD PTR [rip+0x122f78],0x0  # g_audio+0x90
    mov    QWORD PTR [rip+0x122f65],0x0  # g_audio+0x88
    mov    rdx,QWORD PTR [rip+0x122f56]  # g_audio+0x80
    cmp    rcx,rax
    je L2998
    shl    rdx,0x3
    call start_of_game+927136  # operator delete
L2998:
    mov    rsi,QWORD PTR [rip+0x122f11]  # g_audio+0x50
    test   rsi,rsi
    je L29ef
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L29a8:
    mov    rbx,rsi
    mov    rsi,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rbx+0x40]
    test   rcx,rcx
    je L29c3
    mov    rdx,QWORD PTR [rbx+0x50]
    sub    rdx,rcx
    call start_of_game+927136  # operator delete
L29c3:
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L29dd
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L29dd:
    mov    edx,0x68
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L29a8
L29ef:
    mov    rax,QWORD PTR [rip+0x122eb2]  # g_audio+0x48
    mov    rcx,QWORD PTR [rip+0x122ea3]  # g_audio+0x40
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    rcx,QWORD PTR [rip+0x122e8d]  # g_audio+0x40
    lea    rax,[rip+0x122eb6]  # g_audio+0x70
    mov    QWORD PTR [rip+0x122e93],0x0  # g_audio+0x58
    mov    QWORD PTR [rip+0x122e80],0x0  # g_audio+0x50
    mov    rdx,QWORD PTR [rip+0x122e71]  # g_audio+0x48
    cmp    rcx,rax
    je L2a45
    shl    rdx,0x3
    call start_of_game+927136  # operator delete
L2a45:
    mov    rcx,QWORD PTR [rip+0x122e2c]  # g_audio+0x18
    lea    rax,[rip+0x122e35]  # g_audio+0x28
    cmp    rcx,rax
    je L2a70
    mov    rax,QWORD PTR [rip+0x122e29]  # g_audio+0x28
    lea    rdx,[rax+0x1]
    add    rsp,0x28
    pop    rbx
    pop    rsi
    jmp start_of_game+927136  # operator delete
    xchg   ax,ax
L2a70:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
