
# RVA 017430  sfxLoop(char const*, bool, float)
sfxLoop_17430:
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x70
    movups XMMWORD PTR [rsp+0x60],xmm6
    cmp    BYTE PTR [rip+0x10f752],0x0  # C+0x11f8
    mov    rbx,rcx
    movups xmm6,xmm2
    je L17537
    cmp    BYTE PTR [rip+0x10e407],0x0  # g_audio
    je L17537
    test   dl,dl
    je L17550
    lea    rbp,[rsp+0x30]
    lea    r12,[rsp+0x20]
    mov    QWORD PTR [rsp+0x20],rbp
    test   rcx,rcx
    je L17718
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x40],rax
    mov    rsi,rax
    cmp    rax,0xf
    ja L17658
    cmp    rax,0x1
    jne L176b0
    movzx  edx,BYTE PTR [rbx]
    lea    rdi,[rsp+0x40]
    mov    BYTE PTR [rsp+0x30],dl
    mov    rdx,rbp
L174af:
    mov    QWORD PTR [rsp+0x28],rax
    lea    rsi,[rip+0x10e41d]  # g_audio+0x78
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    rcx,rsi
    mov    rdx,r12
    call start_of_game+291664  # std::_Hashtable<std::__cxx11::basic_string<char, std::char_trait
    mov    rcx,QWORD PTR [rsp+0x20]
    test   rax,rax
    je L176c8
    cmp    rcx,rbp
    je L174eb
    mov    rax,QWORD PTR [rsp+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L174eb:
    mov    rdx,rbx
    mov    rcx,rdi
    call L1e90
    mov    rdx,rdi
    mov    rcx,rsi
    call start_of_game+658288  # std::_Hashtable<std::__cxx11::basic_string<char, std::char_trait
    test   rax,rax
    je L17524
    mov    rcx,QWORD PTR [rax+0x28]
    test   rcx,rcx
    je L17524
    movss  xmm1,DWORD PTR [rip+0x10e381]  # g_audio+0x38
    mov    rax,QWORD PTR [rcx]
    xor    r8d,r8d
    mulss  xmm1,xmm6
    call   QWORD PTR [rax+0x60]
L17524:
    mov    rcx,QWORD PTR [rsp+0x40]
    lea    rax,[rsp+0x50]
    cmp    rcx,rax
    jne L175f2
L17537:
    movups xmm6,XMMWORD PTR [rsp+0x60]
    add    rsp,0x70
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L17550:
    lea    rbp,[rsp+0x50]
    lea    rdi,[rsp+0x40]
    mov    QWORD PTR [rsp+0x40],rbp
    test   rcx,rcx
    je L17718
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x20],rax
    mov    rsi,rax
    cmp    rax,0xf
    ja L17618
    cmp    rax,0x1
    je L176a0
    mov    rdx,rbp
    test   rax,rax
    jne L17710
L17595:
    mov    QWORD PTR [rsp+0x48],rax
    lea    rcx,[rip+0x10e337]  # g_audio+0x78
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    rdx,rdi
    call start_of_game+291664  # std::_Hashtable<std::__cxx11::basic_string<char, std::char_trait
    mov    rcx,QWORD PTR [rsp+0x40]
    test   rax,rax
    je L175e9
    cmp    rcx,rbp
    je L175ca
    mov    rax,QWORD PTR [rsp+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L175ca:
    mov    rdx,rbx
    mov    rcx,rdi
    call L1e90
    mov    rdx,rdi
    lea    rcx,[rip+0x10e281]  # g_audio
    call start_of_game+272256  # Audio::stopLoop
    mov    rcx,QWORD PTR [rsp+0x40]
L175e9:
    cmp    rcx,rbp
    je L17537
L175f2:
    mov    rax,QWORD PTR [rsp+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    nop
    movups xmm6,XMMWORD PTR [rsp+0x60]
    add    rsp,0x70
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L17618:
    mov    rcx,rdi
    lea    rdx,[rsp+0x20]
    xor    r8d,r8d
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x40],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x20]
    mov    QWORD PTR [rsp+0x50],rax
L1763a:
    mov    rdx,rbx
    mov    r8,rsi
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x20]
    mov    rdx,QWORD PTR [rsp+0x40]
    jmp L17595
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L17658:
    lea    rdi,[rsp+0x40]
    mov    rcx,r12
    xor    r8d,r8d
    mov    rdx,rdi
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x40]
    mov    QWORD PTR [rsp+0x30],rax
L1767d:
    mov    rdx,rbx
    mov    r8,rsi
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x40]
    mov    rdx,QWORD PTR [rsp+0x20]
    jmp L174af
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L176a0:
    movzx  edx,BYTE PTR [rbx]
    mov    BYTE PTR [rsp+0x50],dl
    mov    rdx,rbp
    jmp L17595
    nop
L176b0:
    test   rax,rax
    jne L17724
    mov    rdx,rbp
    lea    rdi,[rsp+0x40]
    jmp L174af
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L176c8:
    cmp    rcx,rbp
    je L176db
    mov    rax,QWORD PTR [rsp+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L176db:
    mov    rdx,rbx
    mov    rcx,rdi
    call L1e90
    movups xmm2,xmm6
    mov    rdx,rdi
    lea    rcx,[rip+0x10e16d]  # g_audio
    call start_of_game+272544  # Audio::startLoop
    mov    rcx,QWORD PTR [rsp+0x40]
    lea    rax,[rsp+0x50]
    cmp    rcx,rax
    jne L175f2
    jmp L17537
L17710:
    mov    rcx,rbp
    jmp L1763a
L17718:
    lea    rcx,[rip+0xd08e1]  # __data_end__
    call start_of_game+933584  # std::__throw_logic_error
L17724:
    mov    rcx,rbp
    lea    rdi,[rsp+0x40]
    jmp L1767d
L17731:
    mov    rbx,rax
    mov    rcx,rdi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L17731
    jmp L17731
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 017750  endFlight(int, bool) [clone .part.0]
endFlight_17750:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x70
    movups XMMWORD PTR [rsp+0x60],xmm6
    pxor   xmm2,xmm2
    mov    DWORD PTR [rip+0x10ddbe],0x0  # g_flight
    mov    ebx,ecx
    mov    edi,edx
    lea    rcx,[rip+0xda049]  # __data_end__+0x97be
    xor    edx,edx
    call sfxLoop_17430
    movabs rcx,0x4a4722448f18eef5
    call   QWORD PTR [rip+0x10f474]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f463]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10f458]  # nativePush64
    call   QWORD PTR [rip+0x10f44a]  # nativeCall
    movabs rcx,0xe83d4f9ba2a38914
    call   QWORD PTR [rip+0x10f44a]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f439]  # nativePush64
    call   QWORD PTR [rip+0x10f42b]  # nativeCall
    movabs rcx,0x8524a8b0171d5e07
    movss  xmm6,DWORD PTR [rax]
    call   QWORD PTR [rip+0x10f427]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f416]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10f40e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10f406]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10f3fc]  # nativePush64
    mov    ecx,0x2
    call   QWORD PTR [rip+0x10f3f1]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10f3e6]  # nativePush64
    call   QWORD PTR [rip+0x10f3d8]  # nativeCall
    mov    eax,DWORD PTR [rip+0x10dce2]  # g_carried
    test   eax,eax
    je L17908
    mov    rsi,QWORD PTR [rip+0x10e33b]  # C+0x1c8
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x10f3c3]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10f3b2]  # nativePush64
    call   QWORD PTR [rip+0x10f3a4]  # nativeCall
    mov    BYTE PTR [rip+0x10dcb1],0x0  # g_wasSonic
    mov    DWORD PTR [rip+0x10dcaf],0x0  # g_roll
    test   dil,dil
    jne L178bc
    movups xmm6,XMMWORD PTR [rsp+0x60]
    add    rsp,0x70
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop
L17870:
    lea    rcx,[rip+0x10f171]  # C+0x1048
    call animState_14550
    cmp    eax,0x1
    je L17978
L17885:
    mov    rsi,QWORD PTR [rip+0x10e2dc]  # C+0x1c8
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x10f364]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10f353]  # nativePush64
    call   QWORD PTR [rip+0x10f345]  # nativeCall
    mov    BYTE PTR [rip+0x10dc52],0x0  # g_wasSonic
    mov    DWORD PTR [rip+0x10dc50],0x0  # g_roll
L178bc:
    movabs rcx,0x1c99bb7b6e96d16f
    call   QWORD PTR [rip+0x10f334]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f323]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10f31b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10f313]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10f30b]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x60]
    add    rsp,0x70
    pop    rbx
    pop    rsi
    pop    rdi
    rex.W jmp QWORD PTR [rip+0x10f2ef]  # nativeCall
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L17908:
    movabs rcx,0xe1ef3c1216aff2cd
    call   QWORD PTR [rip+0x10f2e8]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f2d7]  # nativePush64
    call   QWORD PTR [rip+0x10f2c9]  # nativeCall
    test   dil,dil
    jne L17870
    mov    rbx,QWORD PTR [rip+0x10e231]  # C+0x1c8
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x10f2b9]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f2a8]  # nativePush64
    call   QWORD PTR [rip+0x10f29a]  # nativeCall
    nop
    movups xmm6,XMMWORD PTR [rsp+0x60]
    mov    BYTE PTR [rip+0x10dba1],0x0  # g_wasSonic
    mov    DWORD PTR [rip+0x10db9f],0x0  # g_roll
    add    rsp,0x70
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop    DWORD PTR [rax]
L17978:
    mov    DWORD PTR [rsp+0x58],0x0
    mov    r9,QWORD PTR [rip+0x10f081]  # C+0x1068
    mov    edx,ebx
    movabs rcx,0xea47fe3719165b94
    mov    DWORD PTR [rsp+0x50],0x0
    mov    r8,QWORD PTR [rip+0x10f046]  # C+0x1048
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x384
    mov    DWORD PTR [rsp+0x28],0xc1000000
    mov    DWORD PTR [rsp+0x20],0x41000000
    call start_of_game+251568  # void invoke<void, int, char const*, char const*, float, float, i
    call   QWORD PTR [rip+0x113a33]  # __imp_GetTickCount
    add    eax,0x258
    mov    DWORD PTR [rip+0x10d8e8],eax  # g_animLockUntil
    jmp L17885
    nop    DWORD PTR [rax]

# RVA 0179f0  setEnabled(bool)
setEnabled_179f0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    esi,ecx
    movabs rcx,0xd80958fc74e988a6
    call   QWORD PTR [rip+0x10f1ee]  # nativeInit
    call   QWORD PTR [rip+0x10f1d8]  # nativeCall
    mov    BYTE PTR [rip+0x10db0d],sil  # g_enabled
    movabs rcx,0x4f8644af03d0e0d6
    mov    r12d,DWORD PTR [rax]
    call   QWORD PTR [rip+0x10f1ce]  # nativeInit
    call   QWORD PTR [rip+0x10f1b8]  # nativeCall
    mov    ebp,DWORD PTR [rax]
    test   sil,sil
    je L17bf8
    movzx  ebx,BYTE PTR [rip+0x10e01f]  # C+0xc9
    movabs rcx,0x239528eacdc3e7de
    call   QWORD PTR [rip+0x10f1a6]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10f195]  # nativePush64
    movzx  ecx,bl
    call   QWORD PTR [rip+0x10f18c]  # nativePush64
    call   QWORD PTR [rip+0x10f17e]  # nativeCall
    movzx  ebx,BYTE PTR [rip+0x10dff1]  # C+0xca
    xor    ebx,0x1
    movzx  ebx,bl
L17a7f:
    movabs rcx,0xb128377056a54e2a
    mov    edi,r12d
    call   QWORD PTR [rip+0x10f16e]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10f15d]  # nativePush64
    mov    rcx,rbx
    movzx  ebx,sil
    call   QWORD PTR [rip+0x10f150]  # nativePush64
    call   QWORD PTR [rip+0x10f142]  # nativeCall
    movabs rcx,0xebd76f2359f190ac
    call   QWORD PTR [rip+0x10f142]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10f131]  # nativePush64
    mov    ecx,esi
    xor    ecx,0x1
    movzx  ecx,cl
    call   QWORD PTR [rip+0x10f123]  # nativePush64
    call   QWORD PTR [rip+0x10f115]  # nativeCall
    movabs rcx,0xfaee099c6f890bb8
    call   QWORD PTR [rip+0x10f115]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10f104]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0fb]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0f2]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0e9]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0e0]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0d7]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0ce]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0c5]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f0bc]  # nativePush64
    call   QWORD PTR [rip+0x10f0ae]  # nativeCall
    cmp    BYTE PTR [rip+0x10df22],0x0  # C+0xcb
    je L17b74
    movabs rcx,0xaa5f02db48d704b9
    cmp    sil,0x1
    sbb    rbx,rbx
    call   QWORD PTR [rip+0x10f09e]  # nativeInit
    and    ebx,0x5
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10f08a]  # nativePush64
    call   QWORD PTR [rip+0x10f07c]  # nativeCall
L17b74:
    mov    rax,QWORD PTR [rip+0x10f085]  # nativeInit
    lea    r14,[rip+0xd9c9c]  # __data_end__+0x981e
    lea    r13,[rip+0xd9ca2]  # __data_end__+0x982b
    test   sil,sil
    je L17c30
    movabs rcx,0x67c540aa08e4a6f5
    call   rax
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x10f04f]  # nativePush64
    mov    rcx,r14
    call   QWORD PTR [rip+0x10f046]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x10f03d]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10f032]  # nativePush64
    call   QWORD PTR [rip+0x10f024]  # nativeCall
    cmp    BYTE PTR [rip+0x10de9b],0x0  # C+0xce
    lea    rcx,[rip+0xd9c0e]  # __data_end__+0x97e8
    jne L17f63
L17be0:
    add    rsp,0x28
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
L17bf8:
    movabs rcx,0x239528eacdc3e7de
    mov    ebx,0x1
    call   QWORD PTR [rip+0x10eff3]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10efe2]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10efda]  # nativePush64
    call   QWORD PTR [rip+0x10efcc]  # nativeCall
    jmp L17a7f
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L17c30:
    movabs rcx,0x6db47aa77fd94e09
    call   rax
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10efb3]  # nativePush64
    mov    ecx,0x3f800000
    call   QWORD PTR [rip+0x10efa8]  # nativePush64
    call   QWORD PTR [rip+0x10ef9a]  # nativeCall
    movabs rcx,0x85bf80fa50a39d1
    call   QWORD PTR [rip+0x10ef9a]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10ef89]  # nativePush64
    mov    ecx,0x3f800000
    call   QWORD PTR [rip+0x10ef7e]  # nativePush64
    call   QWORD PTR [rip+0x10ef70]  # nativeCall
    mov    edx,DWORD PTR [rip+0x10d8a2]  # g_flight
    test   edx,edx
    jne L18030
L17c8e:
    mov    rsi,QWORD PTR [rip+0x10d623]  # g_frozen+0x8
    mov    r15,QWORD PTR [rip+0x10d614]  # g_frozen
    movabs rbp,0x7239b21a38f536ba
    cmp    r15,rsi
    jne L17fd4
L17caf:
    mov    edx,DWORD PTR [rip+0x10d84b]  # g_carried
    test   edx,edx
    jne L180b0
L17cbd:
    cmp    BYTE PTR [rip+0x10d77c],0x0  # g_laserActive
    je L17cf8
L17cc6:
    movsxd rax,DWORD PTR [rip+0x10d777]  # g_laser
    mov    BYTE PTR [rip+0x10d76c],0x0  # g_laserActive
    lea    rax,[rax+rax*2]
    lea    rdx,[rax+rax*8]
    lea    rax,[rip+0x10dcbd]  # C
    shl    rdx,0x4
    add    rax,rdx
    cmp    QWORD PTR [rax+0x5e0],0x0
    jne L182d0
L17cf8:
    call clearBeamProp_4920
    cmp    BYTE PTR [rip+0x10d7f9],0x0  # g_xray
    mov    BYTE PTR [rip+0x10d785],0x0  # g_inHit
    mov    DWORD PTR [rip+0x10d5c7],0x0  # g_pending
    mov    DWORD PTR [rip+0x10d759],0x0  # g_candidate
    jne L18290
    cmp    BYTE PTR [rip+0x10d7ce],0x0  # g_bulletTime
    jne L18050
L17d32:
    cmp    BYTE PTR [rip+0x10d787],0x0  # g_inTakedown
    jne L18040
L17d3f:
    mov    rsi,QWORD PTR [rip+0x10d68a]  # g_cdUntil+0x10
    mov    DWORD PTR [rip+0x10d784],0x0  # g_target
    mov    DWORD PTR [rip+0x10d776],0x0  # g_combo
    mov    DWORD PTR [rip+0x10d710],0x0  # g_approach
    mov    DWORD PTR [rip+0x10d702],0x0  # g_approachTarget
    test   rsi,rsi
    je L17daa
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L17d78:
    mov    rbx,rsi
    mov    rsi,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L17d98
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L17d98:
    mov    edx,0x38
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L17d78
L17daa:
    mov    rax,QWORD PTR [rip+0x10d617]  # g_cdUntil+0x8
    mov    rcx,QWORD PTR [rip+0x10d608]  # g_cdUntil
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    cmp    BYTE PTR [rip+0x10d63c],0x0  # g_telescope
    mov    QWORD PTR [rip+0x10d5ff],0x0  # g_cdUntil+0x18
    mov    QWORD PTR [rip+0x10d5ec],0x0  # g_cdUntil+0x10
    mov    DWORD PTR [rip+0x10d5b6],0x0  # g_heatBreath
    mov    DWORD PTR [rip+0x10d5b0],0x0  # g_heatLaser
    mov    BYTE PTR [rip+0x10d5a1],0x0  # g_lockBreath
    mov    BYTE PTR [rip+0x10d59b],0x0  # g_lockLaser
    jne L181d8
    cmp    BYTE PTR [rip+0x10d5f6],0x0  # g_hearing
    jne L1825c
L17e19:
    cmp    BYTE PTR [rip+0x10d5e8],0x0  # g_piledrive
    je L17e41
L17e22:
    mov    edx,DWORD PTR [rip+0x10d5d4]  # g_pdVictim
    test   edx,edx
    jne L182f0
L17e30:
    mov    BYTE PTR [rip+0x10d5d1],0x0  # g_piledrive
    mov    DWORD PTR [rip+0x10d5bb],0x0  # g_pdVictim
L17e41:
    cmp    BYTE PTR [rip+0x10da18],0x0  # g_audio
    jne L18110
L17e4e:
    mov    rbx,QWORD PTR [rip+0x10dd13]  # C+0x1c8
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x10ed9b]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10ed8a]  # nativePush64
    call   QWORD PTR [rip+0x10ed7c]  # nativeCall
    movabs rcx,0xef93e9f3d08c178
    call   QWORD PTR [rip+0x10ed7c]  # nativeInit
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10ed69]  # nativePush64
    call   QWORD PTR [rip+0x10ed5b]  # nativeCall
    movabs rcx,0xe1ef3c1216aff2cd
    call   QWORD PTR [rip+0x10ed5b]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10ed4a]  # nativePush64
    call   QWORD PTR [rip+0x10ed3c]  # nativeCall
    mov    rbx,QWORD PTR [rip+0x10d3d5]  # g_scriptFires
    mov    rdi,QWORD PTR [rip+0x10d3d6]  # g_scriptFires+0x8
    cmp    rdi,rbx
    je L17f11
    movabs rbp,0x7ff548385680673f
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L17ed8:
    mov    esi,DWORD PTR [rbx]
    add    rbx,0x4
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10ed19]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x10ed09]  # nativePush64
    call   QWORD PTR [rip+0x10ecfb]  # nativeCall
    cmp    rdi,rbx
    jne L17ed8
    mov    rax,QWORD PTR [rip+0x10d38f]  # g_scriptFires
    cmp    rax,QWORD PTR [rip+0x10d390]  # g_scriptFires+0x8
    je L17f11
    mov    QWORD PTR [rip+0x10d387],rax  # g_scriptFires+0x8
L17f11:
    movabs rcx,0x67c540aa08e4a6f5
    call   QWORD PTR [rip+0x10ecdf]  # nativeInit
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x10eccc]  # nativePush64
    mov    rcx,r14
    call   QWORD PTR [rip+0x10ecc3]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x10ecba]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10ecaf]  # nativePush64
    call   QWORD PTR [rip+0x10eca1]  # nativeCall
    cmp    BYTE PTR [rip+0x10db18],0x0  # C+0xce
    lea    rcx,[rip+0xd986d]  # __data_end__+0x97ca
    je L17be0
L17f63:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    jmp notify_2670
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L17f80:
    mov    ebx,DWORD PTR [r15]
    add    r15,0xc
    movabs rcx,0x428ca6dbd1094446
    call   QWORD PTR [rip+0x10ec69]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x10ec59]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10ec51]  # nativePush64
    call   QWORD PTR [rip+0x10ec43]  # nativeCall
    mov    ebx,DWORD PTR [r15-0xc]
    movabs rcx,0x9b1e824ffbb7027a
    call   QWORD PTR [rip+0x10ec3f]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x10ec2f]  # nativePush64
    call   QWORD PTR [rip+0x10ec21]  # nativeCall
    cmp    rsi,r15
    je L17ffd
L17fd4:
    mov    ebx,DWORD PTR [r15]
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10ec20]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x10ec10]  # nativePush64
    call   QWORD PTR [rip+0x10ec02]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L17f80
    add    r15,0xc
    cmp    rsi,r15
    jne L17fd4
L17ffd:
    mov    rax,QWORD PTR [rip+0x10d2ac]  # g_frozen
    cmp    rax,QWORD PTR [rip+0x10d2ad]  # g_frozen+0x8
    je L17caf
    mov    edx,DWORD PTR [rip+0x10d4e9]  # g_carried
    mov    QWORD PTR [rip+0x10d29a],rax  # g_frozen+0x8
    test   edx,edx
    je L17cbd
    jmp L180b0
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L18030:
    xor    edx,edx
    mov    ecx,r12d
    call endFlight_17750
    jmp L17c8e
    nop
L18040:
    xor    edx,edx
    mov    ecx,r12d
    call endTakedown_73e0
    jmp L17d3f
    nop
L18050:
    movabs rcx,0x1d408577d440e81e
    mov    BYTE PTR [rip+0x10d499],0x0  # g_bulletTime
    call   QWORD PTR [rip+0x10eb99]  # nativeInit
    mov    ecx,0x3f800000
    call   QWORD PTR [rip+0x10eb86]  # nativePush64
    call   QWORD PTR [rip+0x10eb78]  # nativeCall
    mov    rbx,QWORD PTR [rip+0x10dcc9]  # C+0x3a8
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x10eb71]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10eb60]  # nativePush64
    call   QWORD PTR [rip+0x10eb52]  # nativeCall
    cmp    BYTE PTR [rip+0x10d41b],0x0  # g_inTakedown
    je L17d3f
    jmp L18040
    nop    DWORD PTR [rax]
L180b0:
    mov    r9d,0x1
    mov    r8d,0x1
    movabs rcx,0x961ac54bf0613f5d
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    mov    edx,DWORD PTR [rip+0x10d42f]  # g_carried
    mov    r9d,0x1
    mov    r8d,0x1
    movabs rcx,0x1a9205c1b9ee827f
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    cmp    BYTE PTR [rip+0x10d34d],0x0  # g_laserActive
    mov    DWORD PTR [rip+0x10d403],0x0  # g_carried
    je L17cf8
    jmp L17cc6
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L18110:
    mov    rbx,QWORD PTR [rip+0x10d7d1]  # g_audio+0x88
    test   rbx,rbx
    je L1819a
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L18120:
    mov    rcx,QWORD PTR [rbx+0x28]
    test   rcx,rcx
    je L18151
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
L18151:
    mov    rbx,QWORD PTR [rbx]
    test   rbx,rbx
    jne L18120
    mov    rsi,QWORD PTR [rip+0x10d788]  # g_audio+0x88
    test   rsi,rsi
    je L1819a
    nop    DWORD PTR [rax]
L18168:
    mov    rbx,rsi
    mov    rsi,QWORD PTR [rsi]
    mov    rcx,QWORD PTR [rbx+0x8]
    lea    rax,[rbx+0x18]
    cmp    rcx,rax
    je L18188
    mov    rax,QWORD PTR [rbx+0x18]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L18188:
    mov    edx,0x38
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L18168
L1819a:
    mov    rax,QWORD PTR [rip+0x10d73f]  # g_audio+0x80
    mov    rcx,QWORD PTR [rip+0x10d730]  # g_audio+0x78
    xor    edx,edx
    lea    r8,[rax*8+0x0]
    call start_of_game+249104  # memset
    mov    QWORD PTR [rip+0x10d72e],0x0  # g_audio+0x90
    mov    QWORD PTR [rip+0x10d71b],0x0  # g_audio+0x88
    jmp L17e4e
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L181d8:
    movabs rcx,0x7e5b515db0636fc
    mov    BYTE PTR [rip+0x10d221],0x0  # g_telescope
    call   QWORD PTR [rip+0x10ea11]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10ea01]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e9f9]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e9f1]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e9e6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e9de]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e9d6]  # nativePush64
    call   QWORD PTR [rip+0x10e9c8]  # nativeCall
    mov    edx,DWORD PTR [rip+0x10d1de]  # g_zoomCam
    movabs rcx,0xa7a932170592b50e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L18330
L18245:
    cmp    BYTE PTR [rip+0x10d1bd],0x0  # g_hearing
    mov    DWORD PTR [rip+0x10d1b6],0x0  # g_zoomCam
    je L17e19
L1825c:
    mov    edx,0x44c
    mov    BYTE PTR [rip+0x10d1a1],0x0  # g_hearing
    movabs rcx,0x96ef57a0c999bba
    call start_of_game+251440  # void invoke<void, int>
    cmp    BYTE PTR [rip+0x10d18a],0x0  # g_piledrive
    je L17e41
    jmp L17e22
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L18290:
    mov    rbx,QWORD PTR [rip+0x10da09]  # C+0x300
    mov    BYTE PTR [rip+0x10d25f],0x0  # g_xray
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x10e952]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e941]  # nativePush64
    call   QWORD PTR [rip+0x10e933]  # nativeCall
    cmp    BYTE PTR [rip+0x10d236],0x0  # g_bulletTime
    je L17d32
    jmp L18050
    nop
L182d0:
    mov    rdx,QWORD PTR [rax+0x5d8]
    movabs rcx,0x68e835a1d0dc0e3
    call start_of_game+250528  # void invoke<void, char const*>
    jmp L17cf8
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L182f0:
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L17e30
    mov    edx,DWORD PTR [rip+0x10d0ef]  # g_pdVictim
    mov    r9d,0x1
    mov    r8d,0x1
    movabs rcx,0x961ac54bf0613f5d
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    jmp L17e30
    nop    DWORD PTR [rax]
L18330:
    mov    edx,DWORD PTR [rip+0x10d0d6]  # g_zoomCam
    xor    r8d,r8d
    movabs rcx,0x26fb97d0a425f84
    call start_of_game+251824  # void invoke<void, int, bool>
    mov    edx,DWORD PTR [rip+0x10d0be]  # g_zoomCam
    xor    r8d,r8d
    movabs rcx,0x865908c81a2c22e9
    call start_of_game+251824  # void invoke<void, int, bool>
    jmp L18245
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]

# RVA 018370  tickTornado(int)
tickTornado_18370:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x128
    movups XMMWORD PTR [rsp+0xb0],xmm6
    movups XMMWORD PTR [rsp+0xc0],xmm7
    movups XMMWORD PTR [rsp+0xd0],xmm8
    movups XMMWORD PTR [rsp+0xe0],xmm9
    movups XMMWORD PTR [rsp+0xf0],xmm10
    movups XMMWORD PTR [rsp+0x100],xmm11
    movups XMMWORD PTR [rsp+0x110],xmm12
    cmp    BYTE PTR [rip+0x10d0f9],0x0  # g_inTakedown
    mov    edi,ecx
    jne L183d8
    cmp    BYTE PTR [rip+0x10d0be],0x0  # g_inHit
    je L18c70
L183d8:
    cmp    BYTE PTR [rip+0x10e3d2],0x0  # C+0xe11
    jne L18470
    cmp    BYTE PTR [rip+0x10d10d],0x0  # g_tornadoActive
    je L183fe
L183ee:
    mov    r8d,DWORD PTR [rip+0x10d133]  # g_flight
    test   r8d,r8d
    je L18ca0
L183fe:
    pxor   xmm2,xmm2
    xor    edx,edx
    lea    rcx,[rip+0xd9437]  # __data_end__+0x9842
    call sfxLoop_17430
    mov    BYTE PTR [rip+0x10d0e2],0x0  # g_tornadoActive
L18417:
    movups xmm6,XMMWORD PTR [rsp+0xb0]
    movups xmm7,XMMWORD PTR [rsp+0xc0]
    movups xmm8,XMMWORD PTR [rsp+0xd0]
    movups xmm9,XMMWORD PTR [rsp+0xe0]
    movups xmm10,XMMWORD PTR [rsp+0xf0]
    movups xmm11,XMMWORD PTR [rsp+0x100]
    movups xmm12,XMMWORD PTR [rsp+0x110]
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
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L18470:
    xor    ecx,ecx
L18472:
    call breathOverheat_4b20
    cmp    BYTE PTR [rip+0x10d07b],0x0  # g_tornadoActive
    je L18c40
    test   al,al
    je L183ee
L1848c:
    movabs rcx,0xfe99b66d079cf6bc
    call   QWORD PTR [rip+0x10e764]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e754]  # nativePush64
    mov    ecx,0x18
    call   QWORD PTR [rip+0x10e749]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e73e]  # nativePush64
    call   QWORD PTR [rip+0x10e730]  # nativeCall
    mov    ecx,DWORD PTR [rip+0x10d062]  # g_flight
    test   ecx,ecx
    je L18cc0
L184ce:
    movss  xmm2,DWORD PTR [rip+0x10e6ce]  # C+0x1204
    mov    edx,0x1
    lea    rcx,[rip+0xd9360]  # __data_end__+0x9842
    mov    ebx,edi
    call sfxLoop_17430
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x10e707]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e6f6]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e6eb]  # nativePush64
    call   QWORD PTR [rip+0x10e6dd]  # nativeCall
    movabs rcx,0xe83d4f9ba2a38914
    movss  xmm7,DWORD PTR [rax]
    movss  xmm6,DWORD PTR [rax+0x8]
    movss  xmm10,DWORD PTR [rax+0x10]
    call   QWORD PTR [rip+0x10e6ce]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e6bd]  # nativePush64
    call   QWORD PTR [rip+0x10e6af]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0x10d7db]  # C+0x384
    fld    DWORD PTR [rip+0xd9dc1]  # loadConfig
    addss  xmm0,DWORD PTR [rax]
    movss  DWORD PTR [rsp+0x44],xmm0
    fld    DWORD PTR [rsp+0x44]
L1855d:
    fprem
    fnstsw ax
    test   ah,0x4
    jne L1855d
    fstp   st(1)
    fstp   DWORD PTR [rsp+0x40]
    movss  xmm8,DWORD PTR [rsp+0x40]
    ucomiss xmm8,xmm8
    jp L18d04
L1857d:
    movabs rcx,0x8e2530aa8ada980e
    lea    r12,[rsp+0x90]
    call   QWORD PTR [rip+0x10e66b]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e65a]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x10e64f]  # nativePush64
    call   QWORD PTR [rip+0x10e641]  # nativeCall
    call   QWORD PTR [rip+0x112e5b]  # __imp_GetTickCount
    mov    edx,eax
    sub    edx,DWORD PTR [rip+0x10cf1f]  # g_lastTornadoPuff
    cmp    edx,0x78
    jbe L18798
    mov    DWORD PTR [rip+0x10cf10],eax  # g_lastTornadoPuff
    pxor   xmm8,xmm8
    lea    rbx,[rsp+0x70]
    lea    r12,[rsp+0x90]
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    lea    rcx,[rsp+0x4c]
    movsxd rdx,eax
    mov    r8d,eax
    imul   rdx,rdx,0xffffffffb60b60b7
    sar    r8d,0x1f
    shr    rdx,0x20
    add    edx,eax
    sar    edx,0x8
    sub    edx,r8d
    lea    r8,[rsp+0x48]
    imul   edx,edx,0x168
    sub    eax,edx
    mov    rdx,rcx
    cvtsi2ss xmm0,eax
    mulss  xmm0,DWORD PTR [rip+0xd9a8b]  # loadConfig
    call start_of_game+210928  # sincosf
    movss  xmm11,DWORD PTR [rsp+0x48]
    movss  xmm9,DWORD PTR [rsp+0x4c]
    call start_of_game+249112  # rand
    movss  xmm0,DWORD PTR [rip+0xd9ad3]  # loadConfig
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    subss  xmm10,xmm0
    sar    rdx,0x25
    sub    edx,ecx
    imul   edx,edx,0x64
    sub    eax,edx
    cvtsi2ss xmm8,eax
    divss  xmm8,DWORD PTR [rip+0xd9ab6]  # loadConfig
    mulss  xmm8,DWORD PTR [rip+0x10d69d]  # C+0x378
    mulss  xmm8,xmm0
    addss  xmm8,DWORD PTR [rip+0xd9baf]  # loadConfig
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    mov    DWORD PTR [rsp+0x54],0x0
    movsxd rdx,eax
    mov    ecx,eax
    mov    DWORD PTR [rsp+0x5c],0x0
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    mov    DWORD PTR [rsp+0x64],0x0
    mulss  xmm11,xmm8
    mulss  xmm9,xmm8
    sar    rdx,0x25
    sub    edx,ecx
    mov    rcx,r12
    imul   edx,edx,0x64
    addss  xmm11,xmm7
    addss  xmm9,xmm6
    sub    eax,edx
    lea    rdx,[rip+0xd905e]  # __data_end__+0x9740
    cvtsi2ss xmm0,eax
    divss  xmm0,DWORD PTR [rip+0xd9ba6]  # loadConfig
    addss  xmm0,xmm10
    movss  DWORD PTR [rsp+0x50],xmm11
    movss  DWORD PTR [rsp+0x58],xmm9
    movss  DWORD PTR [rsp+0x60],xmm0
    call L1e90
    lea    rdx,[rip+0xd7f8e]  # __data_end__+0x86a1
    mov    rcx,rbx
    call L1e90
    movss  xmm0,DWORD PTR [rip+0xd99ed]  # loadConfig
    lea    r8,[rsp+0x50]
    mov    rdx,r12
    mov    rcx,rbx
    mov    DWORD PTR [rsp+0x30],0x3f400000
    movss  xmm3,DWORD PTR [rip+0xd99ee]  # loadConfig
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,QWORD PTR [rsp+0x70]
    lea    rax,[rsp+0x80]
    cmp    rcx,rax
    je L18772
    mov    rax,QWORD PTR [rsp+0x80]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L18772:
    mov    rcx,QWORD PTR [rsp+0x90]
    lea    rax,[rsp+0xa0]
    cmp    rcx,rax
    je L18798
    mov    rax,QWORD PTR [rsp+0xa0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L18798:
    movabs r13,0x7239b21a38f536ba
    mov    rcx,r12
    movabs r15,0x3fef770d40960d5a
    call allPeds_6d40
    mov    r14,QWORD PTR [rsp+0x90]
    mov    rbp,QWORD PTR [rsp+0x98]
    movss  xmm9,DWORD PTR [rip+0xd9b03]  # loadConfig
    mov    rsi,r14
    cmp    rbp,r14
    je L1898d
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L187e0:
    mov    ebx,DWORD PTR [rsi]
    cmp    edi,ebx
    je L18980
    mov    rcx,r13
    call   QWORD PTR [rip+0x10e40d]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e3fc]  # nativePush64
    call   QWORD PTR [rip+0x10e3ee]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L18980
    mov    rcx,r15
    call   QWORD PTR [rip+0x10e3eb]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e3da]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e3cf]  # nativePush64
    call   QWORD PTR [rip+0x10e3c1]  # nativeCall
    movss  xmm11,DWORD PTR [rax]
    movss  xmm0,DWORD PTR [rax+0x8]
    subss  xmm11,xmm7
    subss  xmm0,xmm6
    movups xmm8,xmm11
    movups xmm10,xmm0
    mulss  xmm8,xmm11
    mulss  xmm0,xmm0
    addss  xmm8,xmm0
    pxor   xmm0,xmm0
    addss  xmm8,xmm0
    sqrtss xmm8,xmm8
    comiss xmm8,DWORD PTR [rip+0x10d4aa]  # C+0x378
    ja L18980
    comiss xmm9,xmm8
    ja L18980
    movabs rcx,0xae99fb955581844a
    call   QWORD PTR [rip+0x10e372]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e361]  # nativePush64
    mov    ecx,0x7d0
    call   QWORD PTR [rip+0x10e356]  # nativePush64
    mov    ecx,0x7d0
    call   QWORD PTR [rip+0x10e34b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e343]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e33b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e333]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e32b]  # nativePush64
    call   QWORD PTR [rip+0x10e31d]  # nativeCall
    comiss xmm8,DWORD PTR [rip+0xd97cd]  # loadConfig
    jbe L18c58
    movss  xmm2,DWORD PTR [rip+0xd97c3]  # loadConfig
    movups xmm0,xmm10
    xorps  xmm0,XMMWORD PTR [rip+0xd97cc]  # loadConfig
    movups xmm1,xmm2
    divss  xmm1,xmm8
    mulss  xmm11,xmm1
    mulss  xmm0,xmm1
L18905:
    movss  xmm1,DWORD PTR [rip+0x10d40f]  # C+0x37c
    divss  xmm8,DWORD PTR [rip+0x10d402]  # C+0x378
    subss  xmm2,xmm8
    mulss  xmm2,DWORD PTR [rip+0x10d3fd]  # C+0x380
    movabs rcx,0x1c99bb7b6e96d16f
    mulss  xmm11,xmm1
    mulss  xmm1,xmm0
    movups xmm10,xmm2
    movups xmm8,xmm11
    movups xmm11,xmm1
    call   QWORD PTR [rip+0x10e2b8]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10e2a7]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x10e29c]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x10e291]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x10e286]  # nativePush64
    call   QWORD PTR [rip+0x10e278]  # nativeCall
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L18980:
    add    rsi,0x4
    cmp    rbp,rsi
    jne L187e0
L1898d:
    test   r14,r14
    je L189a5
    mov    rdx,QWORD PTR [rsp+0xa0]
    mov    rcx,r14
    sub    rdx,r14
    call start_of_game+927136  # operator delete
L189a5:
    mov    rcx,r12
    call allVehicles_6e20
    mov    rbp,QWORD PTR [rsp+0x90]
    mov    rsi,QWORD PTR [rsp+0x98]
    mov    rbx,rbp
    cmp    rsi,rbp
    je L18bad
    movss  xmm8,DWORD PTR [rip+0xd98fe]  # loadConfig
    movss  xmm9,DWORD PTR [rip+0xd9785]  # loadConfig
    movabs rdi,0x7239b21a38f536ba
    nop    DWORD PTR [rax]
L189e8:
    mov    r14d,DWORD PTR [rbx]
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10e20c]  # nativeInit
    mov    r13d,r14d
    mov    rcx,r13
    call   QWORD PTR [rip+0x10e1f8]  # nativePush64
    call   QWORD PTR [rip+0x10e1ea]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L18ba0
    cmp    DWORD PTR [rip+0x10cae9],r14d  # g_carried
    je L18ba0
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x10e1d3]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x10e1c2]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e1b7]  # nativePush64
    call   QWORD PTR [rip+0x10e1a9]  # nativeCall
    movss  xmm1,DWORD PTR [rax+0x8]
    movss  xmm4,DWORD PTR [rip+0x10d2c4]  # C+0x378
    movups xmm3,xmm1
    movss  xmm1,DWORD PTR [rax]
    subss  xmm3,xmm6
    subss  xmm1,xmm7
    movups xmm2,xmm3
    mulss  xmm2,xmm3
    movups xmm0,xmm1
    mulss  xmm0,xmm1
    addss  xmm0,xmm2
    pxor   xmm2,xmm2
    addss  xmm0,xmm2
    sqrtss xmm0,xmm0
    comiss xmm0,xmm4
    ja L18ba0
    comiss xmm8,xmm0
    ja L18ba0
    comiss xmm0,DWORD PTR [rip+0xd960d]  # loadConfig
    jbe L18c20
    movss  xmm2,DWORD PTR [rip+0xd9603]  # loadConfig
    xorps  xmm3,XMMWORD PTR [rip+0xd9610]  # loadConfig
    movups xmm5,xmm2
    divss  xmm5,xmm0
    mulss  xmm1,xmm5
    movups xmm10,xmm1
    movups xmm1,xmm3
    mulss  xmm1,xmm5
L18ac6:
    movss  xmm11,DWORD PTR [rip+0x10d251]  # C+0x380
    divss  xmm0,xmm4
    movabs rcx,0xc5f68be9613e2d18
    addss  xmm11,xmm11
    subss  xmm2,xmm0
    movss  xmm0,DWORD PTR [rip+0x10d22e]  # C+0x37c
    mulss  xmm10,xmm0
    mulss  xmm0,xmm1
    mulss  xmm11,xmm2
    mulss  xmm10,xmm9
    mulss  xmm0,xmm9
    movups xmm12,xmm0
    call   QWORD PTR [rip+0x10e0f0]  # nativeInit
    mov    rcx,r13
    call   QWORD PTR [rip+0x10e0df]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e0d4]  # nativePush64
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x10e0c9]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x10e0be]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x10e0b3]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e0ab]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e0a3]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e09b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e093]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e08b]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e080]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e075]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10e06d]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10e062]  # nativePush64
    call   QWORD PTR [rip+0x10e054]  # nativeCall
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L18ba0:
    add    rbx,0x4
    cmp    rsi,rbx
    jne L189e8
L18bad:
    test   rbp,rbp
    je L18417
    mov    rdx,QWORD PTR [rsp+0xa0]
    mov    rcx,rbp
    movups xmm6,XMMWORD PTR [rsp+0xb0]
    movups xmm7,XMMWORD PTR [rsp+0xc0]
    movups xmm8,XMMWORD PTR [rsp+0xd0]
    movups xmm9,XMMWORD PTR [rsp+0xe0]
    sub    rdx,rbp
    movups xmm10,XMMWORD PTR [rsp+0xf0]
    movups xmm11,XMMWORD PTR [rsp+0x100]
    movups xmm12,XMMWORD PTR [rsp+0x110]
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
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L18c20:
    pxor   xmm10,xmm10
    movss  xmm2,DWORD PTR [rip+0xd947f]  # loadConfig
    movups xmm1,xmm10
    jmp L18ac6
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L18c40:
    test   al,al
    je L183fe
L18c48:
    mov    BYTE PTR [rip+0x10c8aa],0x1  # g_tornadoActive
    jmp L1848c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L18c58:
    pxor   xmm11,xmm11
    movss  xmm2,DWORD PTR [rip+0xd9447]  # loadConfig
    movups xmm0,xmm11
    jmp L18905
    xchg   ax,ax
L18c70:
    mov    edx,DWORD PTR [rip+0x10cdbe]  # C+0x94
    mov    ecx,DWORD PTR [rip+0x10cd50]  # C+0x2c
    call actDown_2ef0
    test   al,al
    je L183d8
    cmp    BYTE PTR [rip+0x10db21],0x0  # C+0xe11
    jne L18cfa
    cmp    BYTE PTR [rip+0x10c860],0x0  # g_tornadoActive
    je L18c48
    jmp L1848c
L18ca0:
    movabs rcx,0xe1ef3c1216aff2cd
    mov    edx,edi
    call start_of_game+251440  # void invoke<void, int>
    jmp L183fe
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L18cc0:
    cmp    QWORD PTR [rip+0x10db78],0x0  # C+0xea0
    je L184ce
    cmp    QWORD PTR [rip+0x10db8a],0x0  # C+0xec0
    je L184ce
    lea    r8,[rip+0x10db75]  # C+0xeb8
    mov    r9d,DWORD PTR [rip+0x10db8e]  # C+0xed8
    mov    ecx,edi
    lea    rdx,[r8-0x20]
    call playAnim_146e0
    jmp L184ce
L18cfa:
    mov    ecx,0x1
    jmp L18472
L18d04:
    movss  xmm1,DWORD PTR [rip+0xd9604]  # loadConfig
    movss  xmm0,DWORD PTR [rsp+0x44]
    call start_of_game+211040  # fmodf
    jmp L1857d
    mov    rcx,rbx
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L18d27:
    mov    rcx,r12
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
    call start_of_game+207584  # _Unwind_Resume
L18d37:
    mov    rbx,rax
    mov    rcx,r12
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rsi,rax
    jmp L18d27
    jmp L18d37
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 018d60  tickGust(int)
tickGust_18d60:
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
    cmp    BYTE PTR [rip+0x10c6ee],0x0  # g_inTakedown
    mov    edi,ecx
    jne L18de3
    cmp    BYTE PTR [rip+0x10c6b3],0x0  # g_inHit
    je L18e90
L18de3:
    cmp    BYTE PTR [rip+0x10d9c7],0x0  # C+0xe11
    jne L18ec8
L18df0:
    cmp    BYTE PTR [rip+0x10c701],0x0  # g_gustActive
    jne L19888
L18dfd:
    movss  xmm2,DWORD PTR [rip+0x10dd9f]  # C+0x1204
    xor    edx,edx
    lea    rcx,[rip+0xd8a41]  # __data_end__+0x984f
    call sfxLoop_17430
    mov    BYTE PTR [rip+0x10c6de],0x0  # g_gustActive
L18e1a:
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
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L18e90:
    mov    edx,DWORD PTR [rip+0x10cba2]  # C+0x98
    mov    ecx,DWORD PTR [rip+0x10cb34]  # C+0x30
    call actDown_2ef0
    test   al,al
    je L18de3
    cmp    BYTE PTR [rip+0x10c590],0x0  # g_laserActive
    movzx  eax,BYTE PTR [rip+0x10d8fa]  # C+0xe11
    je L199aa
L18ebd:
    test   al,al
    je L18df0
    nop    DWORD PTR [rax]
L18ec8:
    xor    ecx,ecx
L18eca:
    call breathOverheat_4b20
    cmp    BYTE PTR [rip+0x10c622],0x0  # g_gustActive
    mov    ebx,eax
    je L19950
    test   al,al
    je L19888
L18ee6:
    movss  xmm2,DWORD PTR [rip+0x10dcb6]  # C+0x1204
    mov    edx,0x1
    lea    rcx,[rip+0xd8955]  # __data_end__+0x984f
    call sfxLoop_17430
    mov    BYTE PTR [rip+0x10c5f2],0x1  # g_gustActive
L18f06:
    movabs rcx,0xfe99b66d079cf6bc
    call   QWORD PTR [rip+0x10dcea]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10dcda]  # nativePush64
    mov    ecx,0x18
    call   QWORD PTR [rip+0x10dccf]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10dcc4]  # nativePush64
    call   QWORD PTR [rip+0x10dcb6]  # nativeCall
    call lockCameraForAim_4890
    cmp    BYTE PTR [rip+0x10cf7b],0x0  # C+0x521
    lea    rcx,[rsp+0x90]
    je L18f5d
    cmp    BYTE PTR [rip+0x10cf6b],0x0  # C+0x522
    jne L199a0
L18f5d:
    call camDir_2590
L18f62:
    movss  xmm0,DWORD PTR [rsp+0x90]
    movss  xmm1,DWORD PTR [rsp+0x98]
    movss  xmm13,DWORD PTR [rip+0xd919b]  # loadConfig
    movss  xmm3,DWORD PTR [rsp+0xa0]
    movups xmm2,xmm0
    movups xmm4,xmm1
    mulss  xmm3,xmm13
    mulss  xmm4,xmm1
    mulss  xmm2,xmm0
    addss  xmm2,xmm4
    movups xmm4,xmm3
    mulss  xmm4,xmm3
    addss  xmm2,xmm4
    sqrtss xmm2,xmm2
    comiss xmm2,DWORD PTR [rip+0xd90f5]  # loadConfig
    jbe L198c0
    movss  xmm4,DWORD PTR [rip+0xd90eb]  # loadConfig
    movups xmm5,xmm1
    mov    ecx,DWORD PTR [rip+0x10c55e]  # g_flight
    divss  xmm4,xmm2
    mulss  xmm3,xmm4
    mulss  xmm5,xmm4
    mulss  xmm4,xmm0
    movss  DWORD PTR [rsp+0x80],xmm3
    movss  DWORD PTR [rsp+0x84],xmm5
    movups xmm15,xmm4
    test   ecx,ecx
    je L198e9
L18ff8:
    movabs rcx,0x17c07fc640e86b4e
    call   QWORD PTR [rip+0x10dbf8]  # nativeInit
    mov    ecx,edi
    call   QWORD PTR [rip+0x10dbe8]  # nativePush64
    mov    ecx,0x796e
    call   QWORD PTR [rip+0x10dbdd]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10dbd5]  # nativePush64
    mov    ecx,0x3e051eb8
    call   QWORD PTR [rip+0x10dbca]  # nativePush64
    mov    ecx,0x3d23d70a
    call   QWORD PTR [rip+0x10dbbf]  # nativePush64
    call   QWORD PTR [rip+0x10dbb1]  # nativeCall
    movss  xmm10,DWORD PTR [rax]
    movss  xmm11,DWORD PTR [rax+0x8]
    movss  xmm12,DWORD PTR [rax+0x10]
    call   QWORD PTR [rip+0x1123ba]  # __imp_GetTickCount
    mov    edx,eax
    sub    edx,DWORD PTR [rip+0x10c482]  # g_lastGustPuff
    cmp    edx,0x50
    jbe L19990
    mov    DWORD PTR [rip+0x10c473],eax  # g_lastGustPuff
    mov    ebx,0x1
    movss  xmm14,DWORD PTR [rip+0xd90ad]  # loadConfig
    lea    r13,[rsp+0xd0]
    lea    r14,[rsp+0xf0]
    lea    rbp,[rsp+0x100]
    movss  xmm9,DWORD PTR [rip+0xd903c]  # loadConfig
    movabs r12,0x64756f6c635f656e
    lea    rsi,[rsp+0xe0]
    lea    r15,[rsp+0xb0]
L190b6:
    pxor   xmm6,xmm6
    movss  xmm7,DWORD PTR [rip+0x10cc66]  # C+0x388
    movss  xmm0,DWORD PTR [rsp+0x80]
    mov    QWORD PTR [rsp+0xb0],0x0
    movss  xmm8,DWORD PTR [rsp+0x84]
    cvtsi2ss xmm6,ebx
    mulss  xmm6,DWORD PTR [rip+0xd9093]  # loadConfig
    mov    QWORD PTR [rsp+0xb8],0x0
    mov    QWORD PTR [rsp+0xc0],0x0
    mulss  xmm7,xmm6
    mulss  xmm7,DWORD PTR [rip+0xd9097]  # loadConfig
    addss  xmm7,DWORD PTR [rip+0xd9067]  # loadConfig
    mulss  xmm0,xmm7
    mulss  xmm8,xmm7
    mulss  xmm7,xmm15
    addss  xmm0,xmm12
    addss  xmm8,xmm11
    addss  xmm7,xmm10
    movss  DWORD PTR [rsp+0x88],xmm0
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    sar    rdx,0x25
    sub    edx,ecx
    imul   edx,edx,0x64
    sub    eax,edx
    cvtsi2ss xmm0,eax
    divss  xmm0,xmm14
    subss  xmm0,xmm13
    mulss  xmm0,DWORD PTR [rip+0xd914c]  # loadConfig
    mulss  xmm0,xmm6
    addss  xmm0,xmm7
    movss  DWORD PTR [rsp+0xb0],xmm0
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    sar    rdx,0x25
    sub    edx,ecx
    imul   edx,edx,0x64
    sub    eax,edx
    cvtsi2ss xmm0,eax
    divss  xmm0,xmm14
    subss  xmm0,xmm13
    mulss  xmm0,DWORD PTR [rip+0xd9102]  # loadConfig
    mulss  xmm0,xmm6
    addss  xmm0,xmm8
    movss  DWORD PTR [rsp+0xb8],xmm0
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    xor    r8d,r8d
    movss  xmm3,DWORD PTR [rip+0xd912c]  # loadConfig
    movsxd rdx,eax
    mov    ecx,eax
    mov    QWORD PTR [rsp+0xf0],rbp
    imul   rdx,rdx,0x51eb851f
    sar    ecx,0x1f
    mov    QWORD PTR [rsp+0xd0],0x18
    mulss  xmm3,xmm6
    addss  xmm3,DWORD PTR [rip+0xd8f65]  # loadConfig
    sar    rdx,0x25
    sub    edx,ecx
    mov    rcx,r14
    imul   edx,edx,0x64
    sub    eax,edx
    mov    rdx,r13
    cvtsi2ss xmm0,eax
    divss  xmm0,xmm14
    subss  xmm0,xmm13
    mulss  xmm0,DWORD PTR [rip+0xd908a]  # loadConfig
    mulss  xmm0,xmm6
    addss  xmm0,DWORD PTR [rsp+0x88]
    movss  DWORD PTR [rsp+0x88],xmm3
    movss  DWORD PTR [rsp+0xc0],xmm0
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rdx,QWORD PTR [rsp+0xd0]
    mov    r8,r15
    movabs rcx,0x616c705f64656b63
    mov    QWORD PTR [rsp+0xf0],rax
    movss  xmm3,DWORD PTR [rsp+0x88]
    mov    QWORD PTR [rsp+0x100],rdx
    movabs rdx,0x6572775f65726966
    mov    QWORD PTR [rax+0x8],rcx
    mov    rcx,r13
    mov    QWORD PTR [rax],rdx
    mov    QWORD PTR [rax+0x10],r12
    mov    rax,QWORD PTR [rsp+0xd0]
    mov    rdx,QWORD PTR [rsp+0xf0]
    mov    QWORD PTR [rsp+0xf8],rax
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    rdx,r14
    mov    QWORD PTR [rsp+0xd0],rsi
    mov    DWORD PTR [rsi],0x65726f63
    movss  DWORD PTR [rsp+0x30],xmm9
    movss  DWORD PTR [rsp+0x28],xmm9
    movss  DWORD PTR [rsp+0x20],xmm9
    mov    QWORD PTR [rsp+0xd8],0x4
    mov    BYTE PTR [rsp+0xe4],0x0
    call ptfxAt_3280
    mov    rcx,QWORD PTR [rsp+0xd0]
    cmp    rcx,rsi
    je L19321
    mov    rax,QWORD PTR [rsp+0xe0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L19321:
    mov    rcx,QWORD PTR [rsp+0xf0]
    cmp    rcx,rbp
    je L1933f
    mov    rax,QWORD PTR [rsp+0x100]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L1933f:
    add    ebx,0x1
    cmp    ebx,0x5
    jne L190b6
L1934b:
    movss  xmm0,DWORD PTR [rip+0x10c9d9]  # C+0x38c
    movabs r14,0x7239b21a38f536ba
    mulss  xmm0,xmm13
    mulss  xmm0,DWORD PTR [rip+0xd8d46]  # loadConfig
    call start_of_game+210832  # cosf
    mov    rcx,r13
    movups xmm14,xmm0
    call allPeds_6d40
    mov    r15,QWORD PTR [rsp+0xd0]
    mov    r12,QWORD PTR [rsp+0xd8]
    mov    rbx,r15
    cmp    r12,r15
    je L195d5
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L193a0:
    mov    esi,DWORD PTR [rbx]
    cmp    edi,esi
    je L195c8
    mov    rcx,r14
    call   QWORD PTR [rip+0x10d84d]  # nativeInit
    mov    ebp,esi
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10d83a]  # nativePush64
    call   QWORD PTR [rip+0x10d82c]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L195c8
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x10d822]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x10d811]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10d806]  # nativePush64
    call   QWORD PTR [rip+0x10d7f8]  # nativeCall
    movss  xmm8,DWORD PTR [rax+0x8]
    movss  xmm7,DWORD PTR [rax]
    movss  xmm9,DWORD PTR [rax+0x10]
    subss  xmm8,xmm11
    subss  xmm7,xmm10
    subss  xmm9,xmm12
    movups xmm6,xmm7
    movups xmm0,xmm8
    mulss  xmm0,xmm8
    mulss  xmm6,xmm7
    addss  xmm6,xmm0
    movups xmm0,xmm9
    mulss  xmm0,xmm9
    addss  xmm6,xmm0
    sqrtss xmm6,xmm6
    comiss xmm6,DWORD PTR [rip+0x10c8e5]  # C+0x388
    ja L195c8
    movss  xmm5,DWORD PTR [rip+0xd8c8f]  # loadConfig
    comiss xmm5,xmm6
    ja L195c8
    comiss xmm6,DWORD PTR [rip+0xd8c47]  # loadConfig
    jbe L19980
    movss  xmm0,DWORD PTR [rip+0xd8c3d]  # loadConfig
    movups xmm1,xmm9
    movups xmm2,xmm8
    divss  xmm0,xmm6
    mulss  xmm1,xmm0
    mulss  xmm2,xmm0
    mulss  xmm0,xmm7
L19487:
    mulss  xmm0,xmm15
    mulss  xmm2,DWORD PTR [rsp+0x84]
    mulss  xmm1,DWORD PTR [rsp+0x80]
    addss  xmm0,xmm2
    addss  xmm0,xmm1
    comiss xmm14,xmm0
    ja L195c8
    movabs rcx,0x997abd671d25ca0b
    xor    r8d,r8d
    mov    edx,esi
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L195c8
    mov    DWORD PTR [rsp+0x38],0x0
    mov    r9d,0x3e8
    mov    r8d,0x3e8
    mov    edx,esi
    mov    DWORD PTR [rsp+0x30],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm5,DWORD PTR [rip+0xd8b9b]  # loadConfig
    movups xmm3,xmm9
    movups xmm2,xmm8
    movups xmm1,xmm7
    lea    rcx,[rsp+0xf0]
    mulss  xmm6,xmm13
    divss  xmm6,DWORD PTR [rip+0x10c7f7]  # C+0x388
    subss  xmm5,xmm6
    movss  xmm6,DWORD PTR [rip+0x10c7f3]  # C+0x390
    call vnorm_2500
    movss  xmm1,DWORD PTR [rip+0xd8cee]  # loadConfig
    movss  xmm0,DWORD PTR [rsp+0x100]
    movss  xmm3,DWORD PTR [rsp+0xf8]
    movss  xmm2,DWORD PTR [rsp+0xf0]
    mulss  xmm0,xmm6
    mulss  xmm3,xmm6
    mulss  xmm2,xmm6
    mulss  xmm0,xmm5
    mulss  xmm3,xmm5
    mulss  xmm2,xmm5
    mulss  xmm0,DWORD PTR [rip+0xd8bd7]  # loadConfig
    movss  DWORD PTR [rsp+0x8c],xmm3
    movss  DWORD PTR [rsp+0x88],xmm2
    call start_of_game+209728  # fmaxf
    mov    edx,esi
    movss  xmm3,DWORD PTR [rsp+0x8c]
    movss  xmm2,DWORD PTR [rsp+0x88]
    movabs rcx,0x1c99bb7b6e96d16f
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    nop    DWORD PTR [rax]
L195c8:
    add    rbx,0x4
    cmp    r12,rbx
    jne L193a0
L195d5:
    test   r15,r15
    je L195ed
    mov    rdx,QWORD PTR [rsp+0xe0]
    mov    rcx,r15
    sub    rdx,r15
    call start_of_game+927136  # operator delete
L195ed:
    lea    r14,[rsp+0xf0]
    movabs r12,0x7239b21a38f536ba
    movabs r15,0x3fef770d40960d5a
    mov    rcx,r14
    call allVehicles_6e20
    mov    r13,QWORD PTR [rsp+0xf0]
    mov    rbp,QWORD PTR [rsp+0xf8]
    movss  xmm6,DWORD PTR [rip+0xd8ab7]  # loadConfig
    mov    rbx,r13
    cmp    rbp,r13
    je L197fd
    nop    DWORD PTR [rax]
L19638:
    mov    esi,DWORD PTR [rbx]
    mov    rcx,r12
    call   QWORD PTR [rip+0x10d5bd]  # nativeInit
    mov    edi,esi
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10d5aa]  # nativePush64
    call   QWORD PTR [rip+0x10d59c]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L197f0
    cmp    DWORD PTR [rip+0x10be9c],esi  # g_carried
    je L197f0
    mov    rcx,r15
    call   QWORD PTR [rip+0x10d58d]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x10d57c]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10d571]  # nativePush64
    call   QWORD PTR [rip+0x10d563]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm3,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rax+0x10]
    subss  xmm2,xmm11
    subss  xmm3,xmm10
    subss  xmm1,xmm12
    movups xmm0,xmm3
    movups xmm4,xmm2
    mulss  xmm4,xmm2
    mulss  xmm0,xmm3
    addss  xmm0,xmm4
    movups xmm4,xmm1
    mulss  xmm4,xmm1
    addss  xmm0,xmm4
    movss  xmm4,DWORD PTR [rip+0x10c659]  # C+0x388
    sqrtss xmm0,xmm0
    comiss xmm0,xmm4
    ja L197f0
    comiss xmm6,xmm0
    ja L197f0
    comiss xmm0,DWORD PTR [rip+0xd89bc]  # loadConfig
    jbe L198b0
    movss  xmm5,DWORD PTR [rip+0xd89b2]  # loadConfig
    divss  xmm5,xmm0
    mulss  xmm1,xmm5
    mulss  xmm2,xmm5
    mulss  xmm5,xmm3
L1970a:
    movss  xmm7,DWORD PTR [rsp+0x84]
    movups xmm3,xmm15
    mulss  xmm3,xmm5
    mulss  xmm7,xmm2
    addss  xmm3,xmm7
    movss  xmm7,DWORD PTR [rsp+0x80]
    mulss  xmm7,xmm1
    addss  xmm3,xmm7
    comiss xmm14,xmm3
    ja L197f0
    mulss  xmm0,xmm13
    movss  xmm3,DWORD PTR [rip+0xd8961]  # loadConfig
    mov    DWORD PTR [rsp+0x70],0x1
    mov    r8d,0x1
    mov    DWORD PTR [rsp+0x68],0x0
    mov    edx,esi
    movabs rcx,0xc5f68be9613e2d18
    mov    DWORD PTR [rsp+0x60],0x1
    mov    DWORD PTR [rsp+0x58],0x1
    mov    DWORD PTR [rsp+0x50],0x0
    divss  xmm0,xmm4
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    subss  xmm3,xmm0
    movss  xmm0,DWORD PTR [rip+0x10c57f]  # C+0x394
    mulss  xmm1,xmm0
    mulss  xmm2,xmm0
    mulss  xmm5,xmm0
    mulss  xmm1,xmm3
    mulss  xmm2,xmm3
    mulss  xmm1,DWORD PTR [rip+0xd89bb]  # loadConfig
    mulss  xmm3,xmm5
    movss  DWORD PTR [rsp+0x20],xmm2
    movss  DWORD PTR [rsp+0x28],xmm1
    call start_of_game+252880  # void invoke<void, int, int, float, float, float, float, float, f
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L197f0:
    add    rbx,0x4
    cmp    rbp,rbx
    jne L19638
L197fd:
    test   r13,r13
    je L18e1a
    mov    rdx,QWORD PTR [rsp+0x100]
    mov    rcx,r13
    movups xmm6,XMMWORD PTR [rsp+0x110]
    movups xmm7,XMMWORD PTR [rsp+0x120]
    movups xmm8,XMMWORD PTR [rsp+0x130]
    movups xmm9,XMMWORD PTR [rsp+0x140]
    sub    rdx,r13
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
    jmp start_of_game+927136  # operator delete
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L19888:
    mov    r8d,DWORD PTR [rip+0x10bc99]  # g_flight
    test   r8d,r8d
    jne L18dfd
    movabs rcx,0xe1ef3c1216aff2cd
    mov    edx,edi
    call start_of_game+251440  # void invoke<void, int>
    jmp L18dfd
    xchg   ax,ax
L198b0:
    pxor   xmm1,xmm1
    movups xmm2,xmm1
    movups xmm5,xmm1
    jmp L1970a
    nop
L198c0:
    mov    ecx,DWORD PTR [rip+0x10bc62]  # g_flight
    pxor   xmm15,xmm15
    mov    DWORD PTR [rsp+0x80],0x0
    mov    DWORD PTR [rsp+0x84],0x0
    test   ecx,ecx
    jne L18ff8
L198e9:
    xorps  xmm0,XMMWORD PTR [rip+0xd87d0]  # loadConfig
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xd89f3]  # loadConfig
    mov    edx,edi
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    cmp    QWORD PTR [rip+0x10cf6e],0x0  # C+0xee8
    je L18ff8
    cmp    QWORD PTR [rip+0x10cf80],0x0  # C+0xf08
    je L18ff8
    lea    r8,[rip+0x10cf6b]  # C+0xf00
    mov    r9d,DWORD PTR [rip+0x10cf84]  # C+0xf20
    mov    ecx,edi
    lea    rdx,[r8-0x20]
    call playAnim_146e0
    jmp L18ff8
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L19950:
    movss  xmm2,DWORD PTR [rip+0x10d24c]  # C+0x1204
    movzx  edx,al
    lea    rcx,[rip+0xd7eed]  # __data_end__+0x984f
    call sfxLoop_17430
    mov    BYTE PTR [rip+0x10bb8b],bl  # g_gustActive
    test   bl,bl
    jne L18f06
    jmp L18e1a
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L19980:
    pxor   xmm1,xmm1
    movups xmm2,xmm1
    movups xmm0,xmm1
    jmp L19487
    nop
L19990:
    lea    r13,[rsp+0xd0]
    jmp L1934b
    nop    DWORD PTR [rax]
L199a0:
    call reticleAimDir_3770
    jmp L18f62
L199aa:
    cmp    BYTE PTR [rip+0x10bb4b],0x0  # g_freezeActive
    jne L18ebd
    test   al,al
    je L18ee6
    mov    ecx,0x1
    jmp L18eca
    mov    rcx,r13
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    mov    rcx,r13
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    mov    rcx,r14
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 019a10  tickFreeze(int, bool)
tickFreeze_19a10:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x2d8
    movups XMMWORD PTR [rsp+0x230],xmm6
    movups XMMWORD PTR [rsp+0x240],xmm7
    movups XMMWORD PTR [rsp+0x250],xmm8
    movups XMMWORD PTR [rsp+0x260],xmm9
    movups XMMWORD PTR [rsp+0x270],xmm10
    movups XMMWORD PTR [rsp+0x280],xmm11
    movups XMMWORD PTR [rsp+0x290],xmm12
    movups XMMWORD PTR [rsp+0x2a0],xmm13
    movups XMMWORD PTR [rsp+0x2b0],xmm14
    movups XMMWORD PTR [rsp+0x2c0],xmm15
    cmp    BYTE PTR [rip+0x10cd2f],0x0  # C+0xe11
    mov    ebp,ecx
    mov    r14d,edx
    je L19a94
    movzx  ecx,dl
    call breathOverheat_4b20
    mov    r14d,eax
L19a94:
    call   QWORD PTR [rip+0x111976]  # __imp_GetTickCount
    xor    r13d,r13d
    mov    rbx,QWORD PTR [rip+0x10b80c]  # g_frozen
    cmp    QWORD PTR [rip+0x10b80d],rbx  # g_frozen+0x8
    mov    edi,eax
    lea    rsi,[rip+0x10b7fc]  # g_frozen
    je L19df9
    mov    BYTE PTR [rsp+0xc8],r14b
    movss  xmm7,DWORD PTR [rip+0xd876e]  # loadConfig
    movabs r12,0x7239b21a38f536ba
    movss  xmm6,DWORD PTR [rip+0xd8724]  # loadConfig
    jmp L19c06
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L19ae8:
    movabs rcx,0x3fef770d40960d5a
    mov    ebx,DWORD PTR [rbx]
    call   QWORD PTR [rip+0x10d106]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x10d0f6]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10d0eb]  # nativePush64
    call   QWORD PTR [rip+0x10d0dd]  # nativeCall
    mov    edx,0x1c
    movabs rcx,0x28477ec23d892089
    movss  xmm3,DWORD PTR [rax+0x8]
    movss  xmm2,DWORD PTR [rax]
    movss  DWORD PTR [rsp+0x68],xmm7
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    DWORD PTR [rsp+0xa8],0x0
    mov    DWORD PTR [rsp+0xa0],0x2
    mov    DWORD PTR [rsp+0x98],0x0
    mov    DWORD PTR [rsp+0x90],0x0
    mov    DWORD PTR [rsp+0x88],0x3c
    mov    DWORD PTR [rsp+0x80],0xff
    mov    DWORD PTR [rsp+0x78],0xc8
    mov    DWORD PTR [rsp+0x70],0x78
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    movss  DWORD PTR [rsp+0x60],xmm6
    movss  DWORD PTR [rsp+0x58],xmm6
    movss  xmm0,DWORD PTR [rax+0x10]
    movss  DWORD PTR [rsp+0x20],xmm0
    call L1580
L19bda:
    mov    rax,QWORD PTR [rip+0x10b6d7]  # g_frozen+0x8
    mov    rbx,QWORD PTR [rsi]
    add    r13,0x1
L19be8:
    movabs rdx,0xaaaaaaaaaaaaaaab
    sub    rax,rbx
    sar    rax,0x2
    imul   rax,rdx
    cmp    r13,rax
    jae L19df0
L19c06:
    lea    r14,[r13+r13*2+0x0]
    mov    rcx,r12
    shl    r14,0x2
    add    rbx,r14
    mov    r15d,DWORD PTR [rbx]
    call   QWORD PTR [rip+0x10cfe2]  # nativeInit
    mov    ecx,r15d
    call   QWORD PTR [rip+0x10cfd1]  # nativePush64
    call   QWORD PTR [rip+0x10cfc3]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L19d37
    mov    eax,DWORD PTR [rbx+0x4]
    mov    rdx,QWORD PTR [rip+0x10cfbf]  # nativeInit
    mov    r15d,DWORD PTR [rbx]
    cmp    eax,0xffffffff
    je L19d80
    cmp    edi,eax
    jae L19ce8
L19c55:
    movabs rcx,0x1760ffa8ab074d66
    mov    r14d,DWORD PTR [rbx]
    call   rdx
    mov    ecx,r14d
    call   QWORD PTR [rip+0x10cf8b]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10cf80]  # nativePush64
    call   QWORD PTR [rip+0x10cf72]  # nativeCall
    cmp    BYTE PTR [rbx+0x8],0x0
    jne L19ae8
    movabs rcx,0x4c7028f78ffd3681
    mov    r14d,DWORD PTR [rbx]
    call   QWORD PTR [rip+0x10cf65]  # nativeInit
    mov    ecx,r14d
    call   QWORD PTR [rip+0x10cf54]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10cf49]  # nativePush64
    call   QWORD PTR [rip+0x10cf3b]  # nativeCall
    mov    ebx,DWORD PTR [rbx]
    movabs rcx,0xeb9dc3c7d8596c46
    call   QWORD PTR [rip+0x10cf39]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x10cf29]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10cf1e]  # nativePush64
    call   QWORD PTR [rip+0x10cf10]  # nativeCall
    jmp L19bda
    nop    DWORD PTR [rax]
L19ce8:
    movabs rcx,0x428ca6dbd1094446
    call   rdx
    mov    rcx,r15
    call   QWORD PTR [rip+0x10cefb]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10cef3]  # nativePush64
    call   QWORD PTR [rip+0x10cee5]  # nativeCall
    mov    r15d,DWORD PTR [rbx]
    movabs rcx,0x9b1e824ffbb7027a
    call   QWORD PTR [rip+0x10cee2]  # nativeInit
    mov    ecx,r15d
    call   QWORD PTR [rip+0x10ced1]  # nativePush64
    call   QWORD PTR [rip+0x10cec3]  # nativeCall
    cmp    BYTE PTR [rbx+0x8],0x0
    jne L1a580
L19d37:
    mov    rbx,QWORD PTR [rsi]
    mov    rax,QWORD PTR [rip+0x10b577]  # g_frozen+0x8
    lea    rcx,[rbx+r14*1]
    lea    rdx,[rcx+0xc]
    cmp    rax,rdx
    je L19d6d
    mov    r8,rax
    sub    r8,rdx
    cmp    r8,0xc
    jle L1b024
    call start_of_game+249096  # memmove
    mov    rax,QWORD PTR [rip+0x10b54e]  # g_frozen+0x8
    mov    rbx,QWORD PTR [rsi]
L19d6d:
    sub    rax,0xc
    mov    QWORD PTR [rip+0x10b540],rax  # g_frozen+0x8
    jmp L19be8
    nop    DWORD PTR [rax]
L19d80:
    cmp    BYTE PTR [rbx+0x8],0x0
    je L19c55
    movabs rcx,0x3317dedb88c95038
    call   rdx
    mov    rcx,r15
    call   QWORD PTR [rip+0x10ce59]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10ce4e]  # nativePush64
    call   QWORD PTR [rip+0x10ce40]  # nativeCall
    mov    rdx,QWORD PTR [rip+0x10ce49]  # nativeInit
    mov    r15d,DWORD PTR [rax]
    test   r15d,r15d
    je L19c55
    movabs rcx,0x428ca6dbd1094446
    mov    edx,DWORD PTR [rbx]
    xor    r8d,r8d
    call start_of_game+251824  # void invoke<void, int, bool>
    mov    edx,DWORD PTR [rbx]
    movabs rcx,0x9b1e824ffbb7027a
    call start_of_game+251440  # void invoke<void, int>
    jmp L19d37
    nop    DWORD PTR [rax]
L19df0:
    movzx  r14d,BYTE PTR [rsp+0xc8]
L19df9:
    cmp    BYTE PTR [rip+0x10b6fc],0x0  # g_freezeActive
    je L1a4e8
    test   r14b,r14b
    je L1a5c8
    movss  xmm2,DWORD PTR [rip+0x10cd8d]  # C+0x1204
    mov    edx,0x1
    lea    rcx,[rip+0xd7a39]  # __data_end__+0x985c
    call sfxLoop_17430
    mov    BYTE PTR [rip+0x10b6cd],0x1  # g_freezeActive
L19e2f:
    movabs rbx,0xfe99b66d079cf6bc
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10cdbe]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10cdae]  # nativePush64
    mov    ecx,0x18
    call   QWORD PTR [rip+0x10cda3]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10cd98]  # nativePush64
    call   QWORD PTR [rip+0x10cd8a]  # nativeCall
    mov    rcx,rbx
    call   QWORD PTR [rip+0x10cd91]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10cd81]  # nativePush64
    mov    ecx,0x25
    call   QWORD PTR [rip+0x10cd76]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10cd6b]  # nativePush64
    call   QWORD PTR [rip+0x10cd5d]  # nativeCall
    call lockCameraForAim_4890
    cmp    BYTE PTR [rip+0x10c022],0x0  # C+0x521
    lea    rcx,[rsp+0x110]
    je L19eb6
    cmp    BYTE PTR [rip+0x10c012],0x0  # C+0x522
    jne L1b03c
L19eb6:
    call camDir_2590
L19ebb:
    movss  xmm0,DWORD PTR [rsp+0x110]
    movss  xmm3,DWORD PTR [rip+0xd824c]  # loadConfig
    movss  xmm1,DWORD PTR [rsp+0x118]
    mulss  xmm3,DWORD PTR [rsp+0x120]
    movups xmm2,xmm0
    mulss  xmm2,xmm0
    movups xmm4,xmm1
    mulss  xmm4,xmm1
    addss  xmm2,xmm4
    movups xmm4,xmm3
    mulss  xmm4,xmm3
    addss  xmm2,xmm4
    sqrtss xmm2,xmm2
    comiss xmm2,DWORD PTR [rip+0xd81a2]  # loadConfig
    jbe L1ac98
    movss  xmm4,DWORD PTR [rip+0xd8198]  # loadConfig
    mov    r11d,DWORD PTR [rip+0x10b60d]  # g_flight
    mov    DWORD PTR [rsp+0x134],0x0
    mov    DWORD PTR [rsp+0x13c],0x0
    mov    DWORD PTR [rsp+0x144],0x0
    divss  xmm4,xmm2
    movups xmm2,xmm0
    mulss  xmm2,xmm4
    mulss  xmm3,xmm4
    movss  DWORD PTR [rsp+0x130],xmm2
    movups xmm2,xmm1
    movss  DWORD PTR [rsp+0x140],xmm3
    mulss  xmm2,xmm4
    movss  DWORD PTR [rsp+0x138],xmm2
    test   r11d,r11d
    je L1accc
L19f76:
    lea    r12,[rsp+0x130]
    lea    r14,[rsp+0x210]
    movabs rcx,0x17c07fc640e86b4e
    call   QWORD PTR [rip+0x10cc6a]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x10cc5a]  # nativePush64
    mov    ecx,0x796e
    call   QWORD PTR [rip+0x10cc4f]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10cc47]  # nativePush64
    mov    ecx,0x3e051eb8
    call   QWORD PTR [rip+0x10cc3c]  # nativePush64
    mov    ecx,0x3d23d70a
    call   QWORD PTR [rip+0x10cc31]  # nativePush64
    call   QWORD PTR [rip+0x10cc23]  # nativeCall
    movdqu xmm7,XMMWORD PTR [rax]
    mov    rax,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsp+0x160],rax
    mov    eax,edi
    sub    eax,DWORD PTR [rip+0x10b507]  # g_lastFreezePuff
    movups XMMWORD PTR [rsp+0x150],xmm7
    cmp    eax,0x32
    ja L1ad70
L19ff6:
    movss  xmm5,DWORD PTR [rip+0xd811a]  # loadConfig
    cmp    BYTE PTR [rip+0x10bc07],0x0  # C+0x26c
    mulss  xmm5,DWORD PTR [rip+0x10bba7]  # C+0x214
    mulss  xmm5,DWORD PTR [rip+0xd809b]  # loadConfig
    je L1a614
    movss  xmm11,DWORD PTR [rsp+0x140]
    pxor   xmm0,xmm0
    mulss  xmm0,xmm11
    movups xmm1,xmm11
    andps  xmm1,XMMWORD PTR [rip+0xd80b7]  # loadConfig
    comiss xmm1,DWORD PTR [rip+0xd815c]  # loadConfig
    ja L1ad2f
    movss  xmm7,DWORD PTR [rip+0xd805e]  # loadConfig
    movups xmm2,xmm0
    pxor   xmm4,xmm4
    movss  DWORD PTR [rsp+0xf0],xmm7
    movups xmm1,xmm7
L1a061:
    movups xmm6,xmm1
    pxor   xmm3,xmm3
    lea    rcx,[rsp+0x1d0]
    movss  xmm15,DWORD PTR [rsp+0x130]
    movss  xmm14,DWORD PTR [rsp+0x138]
    mulss  xmm3,xmm15
    mulss  xmm4,xmm14
    mulss  xmm6,xmm15
    mulss  xmm1,xmm14
    subss  xmm3,xmm4
    subss  xmm2,xmm6
    subss  xmm1,xmm0
    call vnorm_2500
    mov    eax,edi
    sub    eax,DWORD PTR [rip+0x107fd7]  # g_lastSmoke
    cmp    DWORD PTR [rip+0x10bb75],eax  # C+0x28c
    jae L1a614
    movss  xmm7,DWORD PTR [rsp+0x1d0]
    mov    r10d,DWORD PTR [rip+0x10bb5b]  # C+0x288
    mov    DWORD PTR [rip+0x107fb5],edi  # g_lastSmoke
    movss  xmm6,DWORD PTR [rsp+0x1d8]
    movss  xmm4,DWORD PTR [rsp+0x1e0]
    movss  DWORD PTR [rsp+0xd8],xmm7
    movss  DWORD PTR [rsp+0xd4],xmm6
    movss  DWORD PTR [rsp+0xc8],xmm4
    test   r10d,r10d
    jle L1a614
    movups xmm1,xmm6
    movups xmm0,xmm7
    lea    r15,[rsp+0xfc]
    xor    ebx,ebx
    mulss  xmm1,xmm15
    lea    r13,[rsp+0xf8]
    movups xmm12,xmm11
    mulss  xmm0,xmm14
    lea    rsi,[rsp+0x1f0]
    mulss  xmm7,xmm11
    mulss  xmm6,xmm11
    subss  xmm0,xmm1
    movss  DWORD PTR [rsp+0xdc],xmm0
    movups xmm0,xmm4
    mulss  xmm0,xmm15
    mulss  xmm4,xmm14
    subss  xmm0,xmm7
    movss  DWORD PTR [rsp+0xe0],xmm0
    movups xmm0,xmm6
    subss  xmm0,xmm4
    movss  DWORD PTR [rsp+0xe4],xmm0
    movups xmm0,xmm5
    call start_of_game+212640  # tanf
    movss  xmm3,DWORD PTR [rip+0xd7f4c]  # loadConfig
    movss  xmm10,DWORD PTR [rsp+0x160]
    movss  xmm9,DWORD PTR [rsp+0x158]
    movss  xmm8,DWORD PTR [rsp+0x150]
    movss  DWORD PTR [rsp+0xe8],xmm0
    movss  xmm7,DWORD PTR [rip+0xd7f7d]  # loadConfig
    movss  DWORD PTR [rsp+0xec],xmm3
    jmp L1a2a3
    nop    DWORD PTR [rax]
L1a1c8:
    movss  xmm3,DWORD PTR [rsp+0xf0]
    mov    DWORD PTR [rsp+0x214],0x0
    mov    DWORD PTR [rsp+0x21c],0x0
    mov    DWORD PTR [rsp+0x224],0x0
    divss  xmm3,xmm4
    movss  xmm4,DWORD PTR [rip+0xd811e]  # loadConfig
    mulss  xmm1,xmm3
    mulss  xmm0,xmm3
    mulss  xmm2,xmm3
    movss  DWORD PTR [rsp+0x218],xmm1
    mulss  xmm1,xmm1
    movss  DWORD PTR [rsp+0x210],xmm0
    mulss  xmm0,xmm0
    movss  DWORD PTR [rsp+0x220],xmm2
    mulss  xmm2,xmm2
    addss  xmm0,xmm1
    movups xmm1,xmm0
    addss  xmm1,xmm2
    sqrtss xmm1,xmm1
    comiss xmm4,xmm1
    ja L1a4bb
L1a249:
    movss  xmm2,DWORD PTR [rip+0xd7edb]  # loadConfig
    mov    rdx,r14
    mov    rcx,rsi
    add    ebx,0x1
    movss  xmm0,DWORD PTR [rip+0x10b9a6]  # C+0x268
    movss  xmm3,DWORD PTR [rip+0x10b996]  # C+0x260
    mulss  xmm2,xmm6
    addss  xmm2,DWORD PTR [rip+0xd7eba]  # loadConfig
    mulss  xmm2,DWORD PTR [rip+0x10b992]  # C+0x270
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rip+0x10b978]  # C+0x264
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxDir_3430
    cmp    DWORD PTR [rip+0x10b98b],ebx  # C+0x288
    jle L1a5f8
L1a2a3:
    call start_of_game+249112  # rand
    pxor   xmm6,xmm6
    movss  xmm2,DWORD PTR [rip+0x10b8fc]  # C+0x210
    movss  xmm11,DWORD PTR [rip+0xd7f3b]  # loadConfig
    mov    edx,eax
    cdqe
    imul   rax,rax,0x10624dd3
    mov    ecx,edx
    sar    ecx,0x1f
    sar    rax,0x26
    sub    eax,ecx
    imul   eax,eax,0x3e8
    sub    edx,eax
    cvtsi2ss xmm6,edx
    divss  xmm6,xmm7
    mulss  xmm6,xmm6
    mulss  xmm2,xmm6
    mulss  xmm2,DWORD PTR [rsp+0xec]
    addss  xmm11,xmm2
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    pxor   xmm5,xmm5
    movss  xmm1,DWORD PTR [rsp+0xe8]
    mov    edx,eax
    cdqe
    imul   rax,rax,0x10624dd3
    mulss  xmm1,xmm11
    mov    ecx,edx
    sar    ecx,0x1f
    sar    rax,0x26
    sub    eax,ecx
    imul   eax,eax,0x3e8
    sub    edx,eax
    cvtsi2ss xmm0,edx
    divss  xmm0,xmm7
    ucomiss xmm5,xmm0
    ja L1b046
    sqrtss xmm0,xmm0
L1a347:
    movss  xmm13,DWORD PTR [rip+0xd7e34]  # loadConfig
    mulss  xmm1,xmm0
    mulss  xmm13,xmm1
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    mov    r8,r13
    mov    edx,eax
    cdqe
    imul   rax,rax,0x10624dd3
    mov    ecx,edx
    sar    ecx,0x1f
    sar    rax,0x26
    sub    eax,ecx
    imul   eax,eax,0x3e8
    sub    edx,eax
    cvtsi2ss xmm0,edx
    mov    rdx,r15
    divss  xmm0,xmm7
    mulss  xmm0,DWORD PTR [rip+0xd7e16]  # loadConfig
    call start_of_game+210928  # sincosf
    movups xmm1,xmm12
    movups xmm5,xmm14
    movss  xmm4,DWORD PTR [rsp+0xfc]
    movss  xmm2,DWORD PTR [rsp+0xc8]
    mulss  xmm1,xmm11
    mov    DWORD PTR [rsp+0x1f4],0x0
    mov    DWORD PTR [rsp+0x1fc],0x0
    mulss  xmm4,xmm13
    mov    DWORD PTR [rsp+0x204],0x0
    mulss  xmm5,xmm11
    mulss  xmm13,DWORD PTR [rsp+0xf8]
    addss  xmm1,xmm10
    addss  xmm5,xmm9
    mulss  xmm2,xmm13
    addss  xmm1,xmm2
    movss  xmm2,DWORD PTR [rsp+0xdc]
    mulss  xmm2,xmm4
    addss  xmm2,xmm1
    movss  xmm1,DWORD PTR [rsp+0xd4]
    mulss  xmm1,xmm13
    mulss  xmm13,DWORD PTR [rsp+0xd8]
    movss  DWORD PTR [rsp+0x200],xmm2
    subss  xmm2,xmm10
    addss  xmm5,xmm1
    movss  xmm1,DWORD PTR [rsp+0xe0]
    mulss  xmm1,xmm4
    mulss  xmm4,DWORD PTR [rsp+0xe4]
    addss  xmm1,xmm5
    movups xmm5,xmm11
    mulss  xmm5,xmm15
    movss  DWORD PTR [rsp+0x1f8],xmm1
    subss  xmm1,xmm9
    addss  xmm5,xmm8
    movups xmm3,xmm1
    mulss  xmm3,xmm1
    movups xmm0,xmm5
    addss  xmm0,xmm13
    addss  xmm0,xmm4
    movss  DWORD PTR [rsp+0x1f0],xmm0
    subss  xmm0,xmm8
    movups xmm4,xmm0
    mulss  xmm4,xmm0
    addss  xmm4,xmm3
    movups xmm3,xmm2
    mulss  xmm3,xmm2
    addss  xmm4,xmm3
    sqrtss xmm4,xmm4
    comiss xmm4,DWORD PTR [rip+0xd7bf3]  # loadConfig
    ja L1a1c8
L1a4bb:
    movdqu xmm5,XMMWORD PTR [rsp+0x130]
    mov    rax,QWORD PTR [rsp+0x140]
    movups XMMWORD PTR [rsp+0x210],xmm5
    mov    QWORD PTR [rsp+0x220],rax
    jmp L1a249
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1a4e8:
    movss  xmm2,DWORD PTR [rip+0x10c6b4]  # C+0x1204
    movzx  edx,r14b
    lea    rcx,[rip+0xd7361]  # __data_end__+0x985c
    call sfxLoop_17430
    mov    BYTE PTR [rip+0x10aff5],r14b  # g_freezeActive
    test   r14b,r14b
    jne L19e2f
L1a510:
    movups xmm6,XMMWORD PTR [rsp+0x230]
    movups xmm7,XMMWORD PTR [rsp+0x240]
    movups xmm8,XMMWORD PTR [rsp+0x250]
    movups xmm9,XMMWORD PTR [rsp+0x260]
    movups xmm10,XMMWORD PTR [rsp+0x270]
    movups xmm11,XMMWORD PTR [rsp+0x280]
    movups xmm12,XMMWORD PTR [rsp+0x290]
    movups xmm13,XMMWORD PTR [rsp+0x2a0]
    movups xmm14,XMMWORD PTR [rsp+0x2b0]
    movups xmm15,XMMWORD PTR [rsp+0x2c0]
    add    rsp,0x2d8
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
L1a580:
    mov    edx,DWORD PTR [rbx]
    mov    r9d,0x7d0
    mov    DWORD PTR [rsp+0x38],0x0
    mov    r8d,0x7d0
    mov    DWORD PTR [rsp+0x30],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    jmp L19d37
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1a5c8:
    mov    ebx,DWORD PTR [rip+0x10af5a]  # g_flight
    test   ebx,ebx
    je L1ad50
L1a5d6:
    movss  xmm2,DWORD PTR [rip+0x10c5c6]  # C+0x1204
    xor    edx,edx
    lea    rcx,[rip+0xd7275]  # __data_end__+0x985c
    call sfxLoop_17430
    mov    BYTE PTR [rip+0x10af09],0x0  # g_freezeActive
    jmp L1a510
L1a5f8:
    movss  xmm0,DWORD PTR [rip+0xd7b18]  # loadConfig
    mulss  xmm0,DWORD PTR [rip+0x10b5ac]  # C+0x214
    movss  xmm5,DWORD PTR [rip+0xd7aa0]  # loadConfig
    mulss  xmm5,xmm0
L1a614:
    movups xmm0,xmm5
    movq   xmm7,r12
    call start_of_game+210832  # cosf
    lea    rax,[rsp+0x150]
    mov    rcx,r14
    movss  DWORD PTR [rsp+0x10c],xmm0
    movq   xmm0,rax
    lea    rax,[rsp+0x10c]
    punpcklqdq xmm0,xmm7
    mov    QWORD PTR [rsp+0x180],rax
    movups XMMWORD PTR [rsp+0x170],xmm0
    call allPeds_6d40
    mov    r15,QWORD PTR [rsp+0x210]
    mov    r13,QWORD PTR [rsp+0x218]
    mov    rsi,r15
    cmp    r13,r15
    jne L1a68d
    jmp L1a750
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1a680:
    add    rsi,0x4
    cmp    r13,rsi
    je L1a750
L1a68d:
    mov    ebx,DWORD PTR [rsi]
    cmp    ebp,ebx
    je L1a680
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x10c55d]  # nativeInit
    mov    r12d,ebx
    mov    rcx,r12
    call   QWORD PTR [rip+0x10c549]  # nativePush64
    call   QWORD PTR [rip+0x10c53b]  # nativeCall
    mov    r9d,DWORD PTR [rax]
    test   r9d,r9d
    je L1a680
    mov    rax,QWORD PTR [rip+0x10abec]  # g_frozen
    mov    rdx,QWORD PTR [rip+0x10abed]  # g_frozen+0x8
    cmp    rax,rdx
    je L1a6dd
L1a6d0:
    cmp    ebx,DWORD PTR [rax]
    je L1a680
    add    rax,0xc
    cmp    rdx,rax
    jne L1a6d0
L1a6dd:
    movabs rcx,0x3317dedb88c95038
    call   QWORD PTR [rip+0x10c513]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0x10c502]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x10c4f7]  # nativePush64
    call   QWORD PTR [rip+0x10c4e9]  # nativeCall
    mov    r8d,DWORD PTR [rax]
    test   r8d,r8d
    jne L1a680
    lea    rcx,[rsp+0x170]
    mov    edx,ebx
    call tickFreeze_3670
    test   al,al
    je L1a680
    mov    r8d,edi
    mov    edx,0x1
    mov    ecx,ebx
    call freezeEntity_aa20
    add    rsi,0x4
    cmp    r13,rsi
    jne L1a68d
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1a750:
    test   r15,r15
    je L1a768
    mov    rdx,QWORD PTR [rsp+0x220]
    mov    rcx,r15
    sub    rdx,r15
    call start_of_game+927136  # operator delete
L1a768:
    movabs r13,0x7239b21a38f536ba
    mov    rcx,r14
    call allVehicles_6e20
    mov    r15,QWORD PTR [rsp+0x210]
    mov    r12,QWORD PTR [rsp+0x218]
    lea    rax,[rsp+0x170]
    mov    QWORD PTR [rsp+0xc8],rax
    mov    rsi,r15
    cmp    r12,r15
    jne L1a7b9
    jmp L1a830
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1a7b0:
    add    rsi,0x4
    cmp    r12,rsi
    je L1a830
L1a7b9:
    mov    ebx,DWORD PTR [rsi]
    mov    rcx,r13
    call   QWORD PTR [rip+0x10c43c]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x10c42c]  # nativePush64
    call   QWORD PTR [rip+0x10c41e]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L1a7b0
    mov    rax,QWORD PTR [rip+0x10aad1]  # g_frozen
    mov    rdx,QWORD PTR [rip+0x10aad2]  # g_frozen+0x8
    cmp    rax,rdx
    je L1a7fd
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1a7f0:
    cmp    ebx,DWORD PTR [rax]
    je L1a7b0
    add    rax,0xc
    cmp    rdx,rax
    jne L1a7f0
L1a7fd:
    cmp    DWORD PTR [rip+0x10acfd],ebx  # g_carried
    je L1a7b0
    mov    rcx,QWORD PTR [rsp+0xc8]
    mov    edx,ebx
    call tickFreeze_3670
    test   al,al
    je L1a7b0
    mov    r8d,edi
    xor    edx,edx
    mov    ecx,ebx
    call freezeEntity_aa20
    add    rsi,0x4
    cmp    r12,rsi
    jne L1a7b9
    nop    DWORD PTR [rax]
L1a830:
    test   r15,r15
    je L1a848
    mov    rdx,QWORD PTR [rsp+0x220]
    mov    rcx,r15
    sub    rdx,r15
    call start_of_game+927136  # operator delete
L1a848:
    cmp    BYTE PTR [rip+0x10b3e1],0x0  # C+0x290
    je L1a510
    mov    eax,edi
    sub    eax,DWORD PTR [rip+0x10ac7b]  # g_lastDouse
    cmp    eax,0xb4
    jbe L1a510
    mov    DWORD PTR [rip+0x10ac6a],edi  # g_lastDouse
    mov    esi,0x1
    movss  xmm13,DWORD PTR [rsp+0x160]
    movabs rbx,0x56a8a219b8e829f
    movss  xmm12,DWORD PTR [rsp+0x158]
    movss  xmm11,DWORD PTR [rsp+0x150]
    movss  xmm10,DWORD PTR [rsp+0x140]
    movss  xmm7,DWORD PTR [rip+0xd78d3]  # loadConfig
    movss  xmm9,DWORD PTR [rsp+0x138]
    movss  xmm8,DWORD PTR [rsp+0x130]
L1a8c1:
    pxor   xmm0,xmm0
    mov    rcx,rbx
    cvtsi2ss xmm0,esi
    mulss  xmm0,DWORD PTR [rip+0x10b2dc]  # C+0x210
    add    esi,0x1
    mulss  xmm0,xmm7
    movups xmm14,xmm0
    movups xmm15,xmm0
    mulss  xmm0,xmm8
    mulss  xmm14,xmm10
    mulss  xmm15,xmm9
    movups xmm6,xmm0
    call   QWORD PTR [rip+0x10c305]  # nativeInit
    addss  xmm14,xmm13
    addss  xmm6,xmm11
    addss  xmm15,xmm12
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x10c2e4]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x10c2d9]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x10c2ce]  # nativePush64
    mov    ecx,0x40900000
    call   QWORD PTR [rip+0x10c2c3]  # nativePush64
    call   QWORD PTR [rip+0x10c2b5]  # nativeCall
    cmp    esi,0x5
    jne L1a8c1
    lea    r13,[rsp+0x190]
    lea    r15,[rsp+0x170]
    movabs r12,0x7239b21a38f536ba
    mov    rcx,r13
    call allPeds_6d40
    mov    rdi,QWORD PTR [rsp+0x198]
    mov    rbx,QWORD PTR [rsp+0x190]
    cmp    rdi,rbx
    je L1aae5
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L1a980:
    mov    esi,DWORD PTR [rbx]
    cmp    ebp,esi
    je L1aad8
    mov    rcx,r12
    call   QWORD PTR [rip+0x10c26d]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x10c25d]  # nativePush64
    call   QWORD PTR [rip+0x10c24f]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L1aad8
    mov    edx,esi
    mov    rcx,r15
    call tickFreeze_3670
    test   al,al
    je L1aad8
    movabs rcx,0x28d3fed7190d3a0b
    mov    edx,esi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L1aad8
    movabs rcx,0x7f0dd2ebbb651aff
    mov    edx,esi
    call start_of_game+251440  # void invoke<void, int>
    lea    rcx,[rsp+0x1b0]
    mov    r9d,0x1
    mov    r8d,esi
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm1,DWORD PTR [rsp+0x1b0]
    movss  xmm0,DWORD PTR [rip+0xd78b0]  # loadConfig
    lea    rdx,[rip+0xd5c90]  # __data_end__+0x86af
    mov    rcx,r14
    addss  xmm0,DWORD PTR [rsp+0x1c0]
    mov    DWORD PTR [rsp+0x1d4],0x0
    movss  DWORD PTR [rsp+0x1d0],xmm1
    movss  xmm1,DWORD PTR [rsp+0x1b8]
    mov    DWORD PTR [rsp+0x1dc],0x0
    mov    DWORD PTR [rsp+0x1e4],0x0
    movss  DWORD PTR [rsp+0x1d8],xmm1
    movss  DWORD PTR [rsp+0x1e0],xmm0
    call L1e90
    lea    rsi,[rsp+0x1f0]
    lea    rdx,[rip+0xd5c1d]  # __data_end__+0x86a1
    mov    rcx,rsi
    call L1e90
    movss  xmm0,DWORD PTR [rip+0xd7644]  # loadConfig
    movss  xmm3,DWORD PTR [rip+0xd782c]  # loadConfig
    mov    rdx,r14
    mov    rcx,rsi
    lea    r8,[rsp+0x1d0]
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1aad8:
    add    rbx,0x4
    cmp    rdi,rbx
    jne L1a980
L1aae5:
    mov    rcx,r13
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,r13
    call allVehicles_6e20
    mov    rdi,QWORD PTR [rsp+0x198]
    mov    rbx,QWORD PTR [rsp+0x190]
    cmp    rdi,rbx
    je L1ac85
    movss  xmm7,DWORD PTR [rip+0xd76a6]  # loadConfig
    movss  xmm6,DWORD PTR [rip+0xd75ba]  # loadConfig
    xchg   ax,ax
L1ab20:
    movabs rcx,0x7239b21a38f536ba
    mov    esi,DWORD PTR [rbx]
    call   QWORD PTR [rip+0x10c0ce]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x10c0be]  # nativePush64
    call   QWORD PTR [rip+0x10c0b0]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L1ac78
    cmp    DWORD PTR [rip+0x10a9b0],esi  # g_carried
    je L1ac78
    lea    rcx,[rsp+0x170]
    mov    edx,esi
    call tickFreeze_3670
    test   al,al
    je L1ac78
    movabs rcx,0x28d3fed7190d3a0b
    mov    edx,esi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L1ac78
    movabs rcx,0x7f0dd2ebbb651aff
    mov    edx,esi
    call start_of_game+251440  # void invoke<void, int>
    lea    rcx,[rsp+0x1b0]
    mov    r9d,0x1
    mov    r8d,esi
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rsp+0x1c0]
    lea    rdx,[rip+0xd5ae8]  # __data_end__+0x86af
    mov    rcx,r14
    movss  xmm1,DWORD PTR [rsp+0x1b0]
    mov    DWORD PTR [rsp+0x1d4],0x0
    movss  DWORD PTR [rsp+0x1d0],xmm1
    addss  xmm0,xmm7
    movss  xmm1,DWORD PTR [rsp+0x1b8]
    mov    DWORD PTR [rsp+0x1dc],0x0
    mov    DWORD PTR [rsp+0x1e4],0x0
    movss  DWORD PTR [rsp+0x1d8],xmm1
    movss  DWORD PTR [rsp+0x1e0],xmm0
    call L1e90
    lea    rsi,[rsp+0x1f0]
    lea    rdx,[rip+0xd5a71]  # __data_end__+0x86a1
    mov    rcx,rsi
    call L1e90
    movss  DWORD PTR [rsp+0x30],xmm6
    mov    rdx,r14
    mov    rcx,rsi
    movss  xmm3,DWORD PTR [rip+0xd7678]  # loadConfig
    movss  DWORD PTR [rsp+0x28],xmm6
    lea    r8,[rsp+0x1d0]
    movss  DWORD PTR [rsp+0x20],xmm6
    call ptfxAt_3280
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    nop    DWORD PTR [rax]
L1ac78:
    add    rbx,0x4
    cmp    rdi,rbx
    jne L1ab20
L1ac85:
    mov    rcx,r13
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    jmp L1a510
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L1ac98:
    mov    r11d,DWORD PTR [rip+0x10a889]  # g_flight
    mov    QWORD PTR [rsp+0x130],0x0
    mov    QWORD PTR [rsp+0x138],0x0
    mov    QWORD PTR [rsp+0x140],0x0
    test   r11d,r11d
    jne L19f76
L1accc:
    xorps  xmm0,XMMWORD PTR [rip+0xd73ed]  # loadConfig
    call start_of_game+210784  # atan2f
    movss  xmm2,DWORD PTR [rip+0xd7610]  # loadConfig
    mov    edx,ebp
    movabs rcx,0x8e2530aa8ada980e
    mulss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    cmp    QWORD PTR [rip+0x10bb8b],0x0  # C+0xee8
    je L19f76
    cmp    QWORD PTR [rip+0x10bb9d],0x0  # C+0xf08
    je L19f76
    lea    r8,[rip+0x10bb88]  # C+0xf00
    mov    r9d,DWORD PTR [rip+0x10bba1]  # C+0xf20
    mov    ecx,ebp
    lea    rdx,[r8-0x20]
    call playAnim_146e0
    jmp L19f76
L1ad2f:
    movss  xmm7,DWORD PTR [rip+0xd7375]  # loadConfig
    movups xmm2,xmm11
    pxor   xmm1,xmm1
    movss  DWORD PTR [rsp+0xf0],xmm7
    movups xmm4,xmm7
    jmp L1a061
L1ad50:
    movabs rcx,0xe1ef3c1216aff2cd
    mov    edx,ebp
    call start_of_game+251440  # void invoke<void, int>
    jmp L1a5d6
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1ad70:
    movss  xmm8,DWORD PTR [rsp+0x130]
    mov    rdx,r12
    movss  xmm0,DWORD PTR [rip+0xd73d3]  # loadConfig
    mov    rcx,r14
    movss  xmm11,DWORD PTR [rsp+0x150]
    mov    DWORD PTR [rip+0x10a754],edi  # g_lastFreezePuff
    movups xmm1,xmm8
    movss  xmm7,DWORD PTR [rsp+0x138]
    movss  xmm6,DWORD PTR [rsp+0x140]
    mov    DWORD PTR [rsp+0x214],0x0
    mulss  xmm1,xmm0
    movss  xmm3,DWORD PTR [rip+0x10ae3b]  # C+0x260
    movss  xmm9,DWORD PTR [rsp+0x160]
    mov    DWORD PTR [rsp+0x21c],0x0
    movss  xmm10,DWORD PTR [rsp+0x158]
    movss  xmm2,DWORD PTR [rip+0xd72e8]  # loadConfig
    mov    DWORD PTR [rsp+0x224],0x0
    addss  xmm1,xmm11
    movss  DWORD PTR [rsp+0x210],xmm1
    movups xmm1,xmm7
    mulss  xmm1,xmm0
    mulss  xmm0,xmm6
    addss  xmm1,xmm10
    addss  xmm0,xmm9
    movss  DWORD PTR [rsp+0x218],xmm1
    movss  DWORD PTR [rsp+0x220],xmm0
    movss  xmm0,DWORD PTR [rip+0x10add4]  # C+0x268
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rip+0x10adc2]  # C+0x264
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxDir_3430
    movups xmm0,xmm8
    mov    rdx,r12
    mov    rcx,r14
    movss  xmm3,DWORD PTR [rip+0xd7275]  # loadConfig
    movss  xmm2,DWORD PTR [rip+0xd731d]  # loadConfig
    mov    DWORD PTR [rsp+0x214],0x0
    mov    DWORD PTR [rsp+0x21c],0x0
    mov    DWORD PTR [rsp+0x224],0x0
    mulss  xmm0,xmm3
    addss  xmm0,xmm11
    movss  DWORD PTR [rsp+0x210],xmm0
    movups xmm0,xmm7
    mulss  xmm0,xmm3
    mulss  xmm3,xmm6
    addss  xmm0,xmm10
    addss  xmm3,xmm9
    movss  DWORD PTR [rsp+0x218],xmm0
    movss  xmm0,DWORD PTR [rip+0x10ad48]  # C+0x268
    movss  DWORD PTR [rsp+0x220],xmm3
    movss  xmm3,DWORD PTR [rip+0x10ad2f]  # C+0x260
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rip+0x10ad25]  # C+0x264
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxDir_3430
    movups xmm1,xmm8
    mov    rdx,r12
    mov    rcx,r14
    movss  xmm0,DWORD PTR [rip+0xd73c8]  # loadConfig
    movss  xmm3,DWORD PTR [rip+0x10acfc]  # C+0x260
    mov    DWORD PTR [rsp+0x214],0x0
    movss  xmm2,DWORD PTR [rip+0xd72e9]  # loadConfig
    mov    DWORD PTR [rsp+0x21c],0x0
    mov    DWORD PTR [rsp+0x224],0x0
    mulss  xmm1,xmm0
    addss  xmm1,xmm11
    movss  DWORD PTR [rsp+0x210],xmm1
    movups xmm1,xmm7
    mulss  xmm1,xmm0
    mulss  xmm0,xmm6
    addss  xmm1,xmm10
    addss  xmm0,xmm9
    movss  DWORD PTR [rsp+0x218],xmm1
    movss  DWORD PTR [rsp+0x220],xmm0
    movss  xmm0,DWORD PTR [rip+0x10ac9a]  # C+0x268
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rip+0x10ac88]  # C+0x264
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxDir_3430
    movss  xmm0,DWORD PTR [rip+0xd7255]  # loadConfig
    mov    rdx,r12
    mov    rcx,r14
    movss  xmm3,DWORD PTR [rip+0x10ac63]  # C+0x260
    movss  xmm2,DWORD PTR [rip+0xd7373]  # loadConfig
    mov    DWORD PTR [rsp+0x214],0x0
    mov    DWORD PTR [rsp+0x21c],0x0
    mulss  xmm8,xmm0
    mov    DWORD PTR [rsp+0x224],0x0
    mulss  xmm7,xmm0
    mulss  xmm6,xmm0
    movss  xmm0,DWORD PTR [rip+0x10ac2d]  # C+0x268
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rip+0x10ac1b]  # C+0x264
    addss  xmm8,xmm11
    addss  xmm7,xmm10
    movss  DWORD PTR [rsp+0x20],xmm0
    addss  xmm6,xmm9
    movss  DWORD PTR [rsp+0x210],xmm8
    movss  DWORD PTR [rsp+0x218],xmm7
    movss  DWORD PTR [rsp+0x220],xmm6
    call ptfxDir_3430
    jmp L19ff6
L1b024:
    jne L19d6d
    mov    rdx,QWORD PTR [rcx+0xc]
    mov    QWORD PTR [rcx],rdx
    mov    edx,DWORD PTR [rcx+0x14]
    mov    DWORD PTR [rcx+0x8],edx
    jmp L19d6d
L1b03c:
    call reticleAimDir_3770
    jmp L19ebb
L1b046:
    movss  DWORD PTR [rsp+0xf4],xmm1
    call start_of_game+209824  # sqrtf
    movss  xmm1,DWORD PTR [rsp+0xf4]
    jmp L1a347
L1b062:
    mov    rcx,rsi
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L1b06d:
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L1b075:
    mov    rcx,r13
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
L1b085:
    mov    rbx,rax
    jmp L1b075
L1b08a:
    mov    rbx,rax
    mov    rcx,r14
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L1b08a
L1b09f:
    mov    rbx,rax
    jmp L1b06d
    jmp L1b085
    jmp L1b062
    jmp L1b09f
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 01b0b0  sfx(char const*, float)
sfx_1b0b0:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x98
    movups XMMWORD PTR [rsp+0x70],xmm6
    movups XMMWORD PTR [rsp+0x80],xmm7
    cmp    BYTE PTR [rip+0x10bac9],0x0  # C+0x11f8
    mov    rbx,rcx
    movups xmm6,xmm1
    je L1b0e0
    cmp    BYTE PTR [rip+0x10a782],0x0  # g_audio
    jne L1b100
L1b0e0:
    movups xmm6,XMMWORD PTR [rsp+0x70]
    movups xmm7,XMMWORD PTR [rsp+0x80]
    add    rsp,0x98
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L1b100:
    lea    rdi,[rsp+0x30]
    movss  xmm7,DWORD PTR [rip+0x10ba9b]  # C+0x1208
    lea    rbp,[rsp+0x20]
    mov    QWORD PTR [rsp+0x20],rdi
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x40],rax
    mov    rsi,rax
    cmp    rax,0xf
    ja L1b1a0
    cmp    rax,0x1
    je L1b190
    mov    rdx,rdi
    test   rax,rax
    jne L1b270
L1b13c:
    mov    QWORD PTR [rsp+0x28],rax
    lea    rsi,[rip+0x10a718]  # g_audio
    mov    BYTE PTR [rdx+rax*1],0x0
    cmp    BYTE PTR [rip+0x10a70d],0x0  # g_audio
    je L1b16e
    mov    rdx,rbp
    mov    rcx,rsi
    call start_of_game+268672  # Audio::get
    mov    rbx,rax
    test   rax,rax
    je L1b16e
    cmp    BYTE PTR [rax+0x30],0x0
    jne L1b1e0
L1b16e:
    mov    rcx,QWORD PTR [rsp+0x20]
    cmp    rcx,rdi
    je L1b0e0
    mov    rax,QWORD PTR [rsp+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    jmp L1b0e0
    nop
L1b190:
    movzx  edx,BYTE PTR [rbx]
    mov    BYTE PTR [rsp+0x30],dl
    mov    rdx,rdi
    jmp L1b13c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1b1a0:
    mov    rcx,rbp
    lea    rdx,[rsp+0x40]
    xor    r8d,r8d
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x20],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x40]
    mov    QWORD PTR [rsp+0x30],rax
L1b1c2:
    mov    rdx,rbx
    mov    r8,rsi
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x40]
    mov    rdx,QWORD PTR [rsp+0x20]
    jmp L1b13c
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L1b1e0:
    mov    rdx,rax
    mov    rcx,rsi
    call start_of_game+271776  # Audio::acquire
    mov    rsi,rax
    test   rax,rax
    je L1b16e
    mov    rdx,QWORD PTR [rbx+0x18]
    mov    rax,QWORD PTR [rbx+0x20]
    pxor   xmm0,xmm0
    xor    r8d,r8d
    movups XMMWORD PTR [rsp+0x50],xmm0
    mov    rcx,rsi
    sub    rax,rdx
    mov    QWORD PTR [rsp+0x48],rdx
    lea    rdx,[rsp+0x40]
    mov    DWORD PTR [rsp+0x44],eax
    mov    rax,QWORD PTR [rsi]
    mov    DWORD PTR [rsp+0x40],0x40
    movups XMMWORD PTR [rsp+0x5c],xmm0
    call   QWORD PTR [rax+0xa8]
    mulss  xmm6,xmm7
    mov    rax,QWORD PTR [rsi]
    xor    r8d,r8d
    mov    rcx,rsi
    movups xmm1,xmm6
    mulss  xmm1,DWORD PTR [rip+0x10a64b]  # g_audio+0x38
    call   QWORD PTR [rax+0x60]
    mov    rax,QWORD PTR [rsi]
    xor    r8d,r8d
    xor    edx,edx
    mov    rcx,rsi
    call   QWORD PTR [rax+0x98]
    jmp L1b16e
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L1b270:
    mov    rcx,rdi
    jmp L1b1c2
    mov    rbx,rax
    mov    rcx,rbp
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
