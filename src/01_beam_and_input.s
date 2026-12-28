
# RVA 002a80  fireBeamBullet(int, Vector3 const&, Vector3 const&, Cfg::Laser const&) [clone .constprop.0]
fireBeamBullet_2a80:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x88
    movups XMMWORD PTR [rsp+0x20],xmm6
    movups XMMWORD PTR [rsp+0x30],xmm7
    movups XMMWORD PTR [rsp+0x40],xmm8
    movups XMMWORD PTR [rsp+0x50],xmm9
    movups XMMWORD PTR [rsp+0x60],xmm10
    movups XMMWORD PTR [rsp+0x70],xmm11
    mov    ebx,DWORD PTR [rip+0x12295d]  # g_loadedWeapon
    mov    r13d,DWORD PTR [r9+0xf0]
    mov    r12d,ecx
    mov    rbp,rdx
    mov    rdi,r8
    mov    rsi,r9
    cmp    r13d,ebx
    je L2b0d
    movabs rcx,0x5443438f033e29c3
    call   QWORD PTR [rip+0x124121]  # nativeInit
    mov    ecx,r13d
    call   QWORD PTR [rip+0x124110]  # nativePush64
    mov    ecx,0x1f
    call   QWORD PTR [rip+0x124105]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1240fd]  # nativePush64
    call   QWORD PTR [rip+0x1240ef]  # nativeCall
    mov    ebx,DWORD PTR [rsi+0xf0]
    mov    DWORD PTR [rip+0x122907],ebx  # g_loadedWeapon
L2b0d:
    movabs rcx,0x36e353271f0e90ee
    call   QWORD PTR [rip+0x1240e3]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x1240d3]  # nativePush64
    call   QWORD PTR [rip+0x1240c5]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L2c50
    mov    ebx,DWORD PTR [rsi+0xf0]
    mov    eax,0xffffffff
    movsxd rsi,DWORD PTR [rsi+0xf4]
    movabs rcx,0xe3a7742e0b7a2f8b
    movss  xmm11,DWORD PTR [rbp+0x0]
    movss  xmm10,DWORD PTR [rbp+0x8]
    test   esi,esi
    movss  xmm9,DWORD PTR [rbp+0x10]
    movss  xmm8,DWORD PTR [rdi]
    cmovle rsi,rax
    movss  xmm7,DWORD PTR [rdi+0x8]
    movss  xmm6,DWORD PTR [rdi+0x10]
    call   QWORD PTR [rip+0x124082]  # nativeInit
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x12406f]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x124064]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x124059]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x12404e]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x124044]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x12403a]  # nativePush64
    mov    rcx,rsi
    call   QWORD PTR [rip+0x124031]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x124026]  # nativePush64
    mov    ecx,ebx
    call   QWORD PTR [rip+0x12401e]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x124015]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x12400a]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x124002]  # nativePush64
    mov    ecx,0x447a0000
    call   QWORD PTR [rip+0x123ff7]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x123fee]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123fe6]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    movups xmm9,XMMWORD PTR [rsp+0x50]
    movups xmm10,XMMWORD PTR [rsp+0x60]
    movups xmm11,XMMWORD PTR [rsp+0x70]
    add    rsp,0x88
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    rex.W jmp QWORD PTR [rip+0x123fa5]  # nativeCall
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L2c50:
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    movups xmm9,XMMWORD PTR [rsp+0x50]
    movups xmm10,XMMWORD PTR [rsp+0x60]
    movups xmm11,XMMWORD PTR [rsp+0x70]
    add    rsp,0x88
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    ret
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]

# RVA 002c90  queueLaunch(int, Vector3 const&, bool) [clone .part.0] [clone .constprop.0]
queueLaunch_2c90:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    mov    rbx,rdx
    mov    edi,ecx
    movabs rcx,0xaaa34f8a7cb32098
    call   QWORD PTR [rip+0x123f54]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x123f43]  # nativePush64
    call   QWORD PTR [rip+0x123f35]  # nativeCall
    movabs rcx,0xae99fb955581844a
    call   QWORD PTR [rip+0x123f35]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x123f24]  # nativePush64
    mov    ecx,0x1770
    call   QWORD PTR [rip+0x123f19]  # nativePush64
    mov    ecx,0x1770
    call   QWORD PTR [rip+0x123f0e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123f06]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123efe]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123ef6]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123eee]  # nativePush64
    call   QWORD PTR [rip+0x123ee0]  # nativeCall
    movdqu xmm0,XMMWORD PTR [rbx]
    mov    rax,QWORD PTR [rbx+0x10]
    mov    DWORD PTR [rip+0x12274a],edi  # g_launchPed
    movups XMMWORD PTR [rip+0x12272b],xmm0  # g_launchVel
    mov    QWORD PTR [rip+0x122734],rax  # g_launchVel+0x10
    call   QWORD PTR [rip+0x1286de]  # __imp_GetTickCount
    mov    BYTE PTR [rip+0x12270f],0x0  # g_launchBurn
    add    eax,0x46
    mov    DWORD PTR [rip+0x12270a],eax  # g_launchAt
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 002d50  drawText(char const*, float, float, float, int, int, int, int, bool) [clone .constprop.0]
drawText_2d50:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x58
    movups XMMWORD PTR [rsp+0x20],xmm6
    movups XMMWORD PTR [rsp+0x30],xmm7
    movups XMMWORD PTR [rsp+0x40],xmm8
    mov    r13d,DWORD PTR [rsp+0xb0]
    mov    r12d,DWORD PTR [rsp+0xb8]
    mov    ebp,DWORD PTR [rsp+0xc0]
    mov    edi,DWORD PTR [rsp+0xc8]
    movups xmm6,xmm3
    movups xmm8,xmm1
    movups xmm7,xmm2
    mov    rsi,rcx
    movabs rcx,0x66e0276cc5f6b9da
    movd   ebx,xmm6
    call   QWORD PTR [rip+0x123e55]  # nativeInit
    mov    ecx,0x4
    call   QWORD PTR [rip+0x123e42]  # nativePush64
    call   QWORD PTR [rip+0x123e34]  # nativeCall
    movabs rcx,0x7c837f9a01c34c9
    call   QWORD PTR [rip+0x123e34]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x123e23]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x123e1a]  # nativePush64
    call   QWORD PTR [rip+0x123e0c]  # nativeCall
    movabs rcx,0xbe6b23ffa53fb442
    call   QWORD PTR [rip+0x123e0c]  # nativeInit
    mov    ecx,0xff
    call   QWORD PTR [rip+0x123df9]  # nativePush64
    movsxd rcx,r13d
    call   QWORD PTR [rip+0x123df0]  # nativePush64
    movsxd rcx,r12d
    call   QWORD PTR [rip+0x123de7]  # nativePush64
    movsxd rcx,ebp
    call   QWORD PTR [rip+0x123dde]  # nativePush64
    call   QWORD PTR [rip+0x123dd0]  # nativeCall
    movabs rcx,0x2513dfb0fb8400fe
    call   QWORD PTR [rip+0x123dd0]  # nativeInit
    call   QWORD PTR [rip+0x123dba]  # nativeCall
    movabs rcx,0xc02f4dbfb51d988b
    call   QWORD PTR [rip+0x123dba]  # nativeInit
    movzx  ecx,dil
    call   QWORD PTR [rip+0x123da8]  # nativePush64
    call   QWORD PTR [rip+0x123d9a]  # nativeCall
    movabs rcx,0x25fbb336df1804cb
    call   QWORD PTR [rip+0x123d9a]  # nativeInit
    lea    rcx,[rip+0xe51c5]  # __data_end__+0x32
    call   QWORD PTR [rip+0x123d85]  # nativePush64
    call   QWORD PTR [rip+0x123d77]  # nativeCall
    movabs rcx,0x6c188be134e074aa
    call   QWORD PTR [rip+0x123d77]  # nativeInit
    mov    rcx,rsi
    call   QWORD PTR [rip+0x123d66]  # nativePush64
    call   QWORD PTR [rip+0x123d58]  # nativeCall
    movabs rcx,0xcd015e5bb0d96a57
    call   QWORD PTR [rip+0x123d58]  # nativeInit
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x123d45]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x123d3b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123d33]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    add    rsp,0x58
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    rex.W jmp QWORD PTR [rip+0x123d07]  # nativeCall
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 002ef0  actDown(int, int)
actDown_2ef0:
    push   rbx
    sub    rsp,0x20
    lea    eax,[rcx-0x1]
    mov    ebx,edx
    cmp    eax,0xfe
    ja L2f20
    movsxd rcx,ecx
    lea    rax,[rip+0x122835]  # g_keyDown
    movzx  eax,BYTE PTR [rax+rcx*1]
    test   al,al
    je L2f20
L2f13:
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L2f20:
    xor    eax,eax
    test   ebx,ebx
    js L2f13
    movabs rcx,0xe2587f8cbbd87b1d
    call   QWORD PTR [rip+0x123cca]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123cba]  # nativePush64
    movsxd rcx,ebx
    call   QWORD PTR [rip+0x123cb1]  # nativePush64
    call   QWORD PTR [rip+0x123ca3]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    setne  al
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 002f60  actJust(int, int)
actJust_2f60:
    push   rbx
    sub    rsp,0x20
    lea    eax,[rcx-0x1]
    mov    ebx,edx
    cmp    eax,0xfe
    ja L2f90
    movsxd rcx,ecx
    lea    rax,[rip+0x1226c5]  # g_keyPressedEdge
    movzx  eax,BYTE PTR [rax+rcx*1]
    test   al,al
    je L2f90
L2f83:
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L2f90:
    xor    eax,eax
    test   ebx,ebx
    js L2f83
    movabs rcx,0x91aef906bca88877
    call   QWORD PTR [rip+0x123c5a]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123c4a]  # nativePush64
    movsxd rcx,ebx
    call   QWORD PTR [rip+0x123c41]  # nativePush64
    call   QWORD PTR [rip+0x123c33]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    setne  al
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 002fd0  Cfg::Anim::operator=(Cfg::Anim&&) [clone .isra.0]
L2fd0:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    mov    r8,QWORD PTR [rdx+0x8]
    mov    rsi,rcx
    mov    rcx,QWORD PTR [rcx]
    mov    rbx,rdx
    mov    rdx,QWORD PTR [rdx]
    lea    rax,[rsi+0x10]
    cmp    rcx,rax
    lea    rax,[rbx+0x10]
    je L30a0
    cmp    rax,rdx
    je L30c0
    mov    QWORD PTR [rsi],rdx
    mov    r9,QWORD PTR [rsi+0x10]
    mov    QWORD PTR [rsi+0x8],r8
    mov    rdx,QWORD PTR [rbx+0x10]
    mov    QWORD PTR [rsi+0x10],rdx
    test   rcx,rcx
    je L3190
    mov    QWORD PTR [rbx],rcx
    mov    QWORD PTR [rbx+0x10],r9
L3024:
    mov    QWORD PTR [rbx+0x8],0x0
    lea    rdx,[rsi+0x30]
    mov    BYTE PTR [rcx],0x0
    mov    rax,QWORD PTR [rsi+0x20]
    lea    rcx,[rbx+0x30]
    cmp    rax,rdx
    mov    r8,rax
    mov    rdx,QWORD PTR [rbx+0x20]
    je L30f8
    cmp    rdx,rcx
    je L3120
    mov    r8,QWORD PTR [rbx+0x28]
    mov    r9,QWORD PTR [rsi+0x30]
    mov    QWORD PTR [rsi+0x20],rdx
    mov    QWORD PTR [rsi+0x28],r8
    mov    rdx,QWORD PTR [rbx+0x30]
    mov    QWORD PTR [rsi+0x30],rdx
    test   rax,rax
    je L31a0
    mov    QWORD PTR [rbx+0x20],rax
    mov    QWORD PTR [rbx+0x30],r9
L307d:
    mov    QWORD PTR [rbx+0x28],0x0
    mov    BYTE PTR [rax],0x0
    mov    eax,DWORD PTR [rbx+0x40]
    mov    DWORD PTR [rsi+0x40],eax
    mov    eax,DWORD PTR [rbx+0x44]
    mov    DWORD PTR [rsi+0x44],eax
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L30a0:
    cmp    rax,rdx
    je L30c0
    mov    QWORD PTR [rsi],rdx
    mov    rcx,rax
    mov    QWORD PTR [rsi+0x8],r8
    mov    rdx,QWORD PTR [rbx+0x10]
    mov    QWORD PTR [rsi+0x10],rdx
L30b7:
    mov    QWORD PTR [rbx],rcx
    jmp L3024
    nop
L30c0:
    cmp    rbx,rsi
    je L3240
    test   r8,r8
    je L30e4
    cmp    r8,0x1
    je L3218
    call start_of_game+249088  # memcpy
    mov    r8,QWORD PTR [rbx+0x8]
    mov    rcx,QWORD PTR [rsi]
L30e4:
    mov    QWORD PTR [rsi+0x8],r8
    mov    BYTE PTR [rcx+r8*1],0x0
    mov    rcx,QWORD PTR [rbx]
    jmp L3024
    nop    DWORD PTR [rax]
L30f8:
    cmp    rdx,rcx
    je L3120
    mov    rax,QWORD PTR [rbx+0x28]
    mov    QWORD PTR [rsi+0x20],rdx
    mov    QWORD PTR [rsi+0x28],rax
    mov    rax,QWORD PTR [rbx+0x30]
    mov    QWORD PTR [rsi+0x30],rax
    mov    rax,rcx
L3114:
    mov    QWORD PTR [rbx+0x20],rcx
    jmp L307d
    nop    DWORD PTR [rax]
L3120:
    mov    r9,QWORD PTR [rbx+0x28]
    lea    rdi,[rbx+0x20]
    lea    r11,[rsi+0x20]
    mov    r10,r9
    cmp    rdi,r11
    je L3230
    test   r9,r9
    je L317a
    cmp    r9,0x1
    je L3200
    mov    eax,r9d
    cmp    r9d,0x8
    jae L31b0
    test   r9b,0x4
    jne L3248
    test   eax,eax
    je L3174
    movzx  edx,BYTE PTR [rcx]
    mov    BYTE PTR [r8],dl
    test   al,0x2
    jne L3263
L316c:
    mov    r8,QWORD PTR [rsi+0x20]
    mov    r10,QWORD PTR [rbx+0x28]
L3174:
    mov    r9,r10
    mov    rax,r8
L317a:
    mov    QWORD PTR [rsi+0x28],r9
    mov    BYTE PTR [rax+r9*1],0x0
    mov    rax,QWORD PTR [rbx+0x20]
    jmp L307d
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L3190:
    mov    rcx,rax
    jmp L30b7
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L31a0:
    mov    rax,rcx
    jmp L3114
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L31b0:
    mov    rax,QWORD PTR [rcx]
    mov    QWORD PTR [r8],rax
    mov    eax,r9d
    lea    r9,[r8+0x8]
    mov    rdx,QWORD PTR [rcx+rax*1-0x8]
    and    r9,0xfffffffffffffff8
    mov    QWORD PTR [r8+rax*1-0x8],rdx
    mov    rax,r8
    sub    rax,r9
    sub    rcx,rax
    add    eax,r10d
    and    eax,0xfffffff8
    cmp    eax,0x8
    jb L316c
    and    eax,0xfffffff8
    xor    edx,edx
L31e4:
    mov    r8d,edx
    add    edx,0x8
    mov    r10,QWORD PTR [rcx+r8*1]
    mov    QWORD PTR [r9+r8*1],r10
    cmp    edx,eax
    jb L31e4
    jmp L316c
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L3200:
    movzx  eax,BYTE PTR [rcx]
    mov    BYTE PTR [r8],al
    mov    r9,QWORD PTR [rbx+0x28]
    mov    rax,QWORD PTR [rsi+0x20]
    jmp L317a
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L3218:
    movzx  eax,BYTE PTR [rdx]
    mov    BYTE PTR [rcx],al
    mov    r8,QWORD PTR [rbx+0x8]
    mov    rcx,QWORD PTR [rsi]
    jmp L30e4
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L3230:
    mov    rax,rdx
    jmp L307d
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L3240:
    mov    rcx,rdx
    jmp L3024
L3248:
    mov    edx,DWORD PTR [rcx]
    mov    DWORD PTR [r8],edx
    mov    edx,DWORD PTR [rcx+rax*1-0x4]
    mov    DWORD PTR [r8+rax*1-0x4],edx
    mov    r8,QWORD PTR [rsi+0x20]
    mov    r10,QWORD PTR [rbx+0x28]
    jmp L3174
L3263:
    movzx  edx,WORD PTR [rcx+rax*1-0x2]
    mov    WORD PTR [r8+rax*1-0x2],dx
    mov    r8,QWORD PTR [rsi+0x20]
    mov    r10,QWORD PTR [rbx+0x28]
    jmp L3174
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 003280  ptfxAt(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, Vector3 const&, float, float, float, float)
ptfxAt_3280:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x68
    movups XMMWORD PTR [rsp+0x20],xmm6
    movups XMMWORD PTR [rsp+0x30],xmm7
    movups XMMWORD PTR [rsp+0x40],xmm8
    movups XMMWORD PTR [rsp+0x50],xmm9
    movss  xmm7,DWORD PTR [rsp+0xb0]
    mov    rbp,QWORD PTR [rcx]
    movss  xmm9,DWORD PTR [rsp+0xb8]
    movss  xmm8,DWORD PTR [rsp+0xc0]
    mov    rdi,rdx
    mov    rsi,r8
    movups xmm6,xmm3
    mov    rbx,rcx
    movabs rcx,0x8702416e512ec454
    call   QWORD PTR [rip+0x123926]  # nativeInit
    mov    rcx,rbp
    call   QWORD PTR [rip+0x123915]  # nativePush64
    call   QWORD PTR [rip+0x123907]  # nativeCall
    mov    rbx,QWORD PTR [rbx]
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L3338
    movabs rcx,0xb80d8756b4668ab6
    call   QWORD PTR [rip+0x1238fe]  # nativeInit
    mov    rcx,rbx
L3305:
    call   QWORD PTR [rip+0x1238ed]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    movups xmm9,XMMWORD PTR [rsp+0x50]
    add    rsp,0x68
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    rex.W jmp QWORD PTR [rip+0x1238bf]  # nativeCall
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L3338:
    movabs rcx,0x6c38af3693a69a91
    call   QWORD PTR [rip+0x1238b8]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x1238a7]  # nativePush64
    call   QWORD PTR [rip+0x123899]  # nativeCall
    pxor   xmm0,xmm0
    comiss xmm7,xmm0
    jae L33f0
L3364:
    movss  xmm7,DWORD PTR [rsi+0x10]
    movss  xmm8,DWORD PTR [rsi+0x8]
    movabs rcx,0x25129531f77b9ed3
    movss  xmm9,DWORD PTR [rsi]
    mov    rbx,QWORD PTR [rdi]
    call   QWORD PTR [rip+0x123879]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x123868]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x12385d]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x123852]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x123848]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123840]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123838]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123830]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x123826]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12381e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x123816]  # nativePush64
    xor    ecx,ecx
    jmp L3305
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L33f0:
    movabs rcx,0x26143a59ef48b262
    call   QWORD PTR [rip+0x123800]  # nativeInit
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x1237ee]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x1237e3]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x1237d8]  # nativePush64
    call   QWORD PTR [rip+0x1237ca]  # nativeCall
    jmp L3364
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 003430  ptfxDir(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, Vector3 const&, Vector3 const&, float, float, float, float) [clone .constprop.0]
ptfxDir_3430:
    push   rdi
    push   rsi
    push   rbx
    add    rsp,0xffffffffffffff80
    movups XMMWORD PTR [rsp+0x20],xmm6
    movups XMMWORD PTR [rsp+0x30],xmm7
    movups XMMWORD PTR [rsp+0x40],xmm8
    movups XMMWORD PTR [rsp+0x50],xmm9
    movups XMMWORD PTR [rsp+0x60],xmm10
    movups XMMWORD PTR [rsp+0x70],xmm11
    mov    rdi,QWORD PTR [rip+0x122760]  # C+0x220
    movss  xmm9,DWORD PTR [rsp+0xc0]
    movss  xmm8,DWORD PTR [rsp+0xc8]
    mov    rsi,rdx
    movups xmm6,xmm2
    movups xmm7,xmm3
    mov    rbx,rcx
    movabs rcx,0x8702416e512ec454
    call   QWORD PTR [rip+0x123770]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x12375f]  # nativePush64
    call   QWORD PTR [rip+0x123751]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L3500
    mov    rbx,QWORD PTR [rip+0x122714]  # C+0x220
    movabs rcx,0xb80d8756b4668ab6
    call   QWORD PTR [rip+0x123744]  # nativeInit
    mov    rcx,rbx
L34bf:
    call   QWORD PTR [rip+0x123733]  # nativePush64
    nop
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movups xmm7,XMMWORD PTR [rsp+0x30]
    movups xmm8,XMMWORD PTR [rsp+0x40]
    movups xmm9,XMMWORD PTR [rsp+0x50]
    movups xmm10,XMMWORD PTR [rsp+0x60]
    movups xmm11,XMMWORD PTR [rsp+0x70]
    sub    rsp,0xffffffffffffff80
    pop    rbx
    pop    rsi
    pop    rdi
    rex.W jmp QWORD PTR [rip+0x1236fa]  # nativeCall
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L3500:
    mov    rdi,QWORD PTR [rip+0x1226b9]  # C+0x220
    movabs rcx,0x6c38af3693a69a91
    call   QWORD PTR [rip+0x1236e9]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x1236d8]  # nativePush64
    call   QWORD PTR [rip+0x1236ca]  # nativeCall
    pxor   xmm0,xmm0
    comiss xmm7,xmm0
    jae L3630
L3533:
    movss  xmm0,DWORD PTR [rsi+0x10]
    movss  xmm1,DWORD PTR [rip+0xeeb98]  # loadConfig
    comiss xmm1,xmm0
    ja L3620
    movss  xmm1,DWORD PTR [rip+0xeeb5b]  # loadConfig
    minss  xmm1,xmm0
    movups xmm0,xmm1
L3558:
    call start_of_game+210736  # asinf
    movss  xmm1,DWORD PTR [rsi+0x8]
    movss  xmm11,DWORD PTR [rip+0xeeb71]  # loadConfig
    movups xmm7,xmm0
    movss  xmm0,DWORD PTR [rsi]
    xorps  xmm0,XMMWORD PTR [rip+0xeeb47]  # loadConfig
    mulss  xmm7,xmm11
    call start_of_game+210784  # atan2f
    movss  xmm8,DWORD PTR [rbx+0x10]
    movss  xmm9,DWORD PTR [rbx+0x8]
    movabs rcx,0x25129531f77b9ed3
    mulss  xmm11,xmm0
    movss  xmm10,DWORD PTR [rbx]
    mov    rbx,QWORD PTR [rip+0x122636]  # C+0x240
    call   QWORD PTR [rip+0x123650]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x12363f]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x123634]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x123629]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x12361e]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x123614]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12360c]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x123601]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x1235f7]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1235ef]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1235e7]  # nativePush64
    xor    ecx,ecx
    jmp L34bf
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L3620:
    movups xmm0,xmm1
    jmp L3558
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L3630:
    movabs rcx,0x26143a59ef48b262
    call   QWORD PTR [rip+0x1235c0]  # nativeInit
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x1235ae]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x1235a3]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x123598]  # nativePush64
    call   QWORD PTR [rip+0x12358a]  # nativeCall
    jmp L3533
    nop
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]

# RVA 003670  tickFreeze(int, bool)::{lambda(int)#1}::operator()(int) const
tickFreeze_3670:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    mov    rdi,QWORD PTR [rcx]
    mov    ebx,edx
    mov    rsi,rcx
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x123571]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x123561]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x123556]  # nativePush64
    call   QWORD PTR [rip+0x123548]  # nativeCall
    movss  xmm3,DWORD PTR [rax+0x8]
    movss  xmm1,DWORD PTR [rax]
    subss  xmm3,DWORD PTR [rdi+0x8]
    subss  xmm1,DWORD PTR [rdi]
    movss  xmm2,DWORD PTR [rax+0x10]
    subss  xmm2,DWORD PTR [rdi+0x10]
    xor    eax,eax
    movups xmm0,xmm1
    movups xmm4,xmm3
    mulss  xmm4,xmm3
    mulss  xmm0,xmm1
    addss  xmm0,xmm4
    movups xmm4,xmm2
    mulss  xmm4,xmm2
    addss  xmm0,xmm4
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0x1224c2]  # C+0x210
    ja L36fd
    movss  xmm4,DWORD PTR [rip+0xee9e8]  # loadConfig
    comiss xmm4,xmm0
    jbe L3708
L36fd:
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop    DWORD PTR [rax]
L3708:
    comiss xmm0,DWORD PTR [rip+0xee999]  # loadConfig
    mov    rax,QWORD PTR [rsi+0x8]
    ja L3750
    pxor   xmm2,xmm2
    movups xmm3,xmm2
    movups xmm1,xmm2
L371f:
    mulss  xmm1,DWORD PTR [rax]
    mov    rdx,QWORD PTR [rsi+0x10]
    mulss  xmm3,DWORD PTR [rax+0x8]
    mulss  xmm2,DWORD PTR [rax+0x10]
    addss  xmm1,xmm3
    addss  xmm1,xmm2
    comiss xmm1,DWORD PTR [rdx]
    seta   al
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L3750:
    movss  xmm4,DWORD PTR [rip+0xee954]  # loadConfig
    divss  xmm4,xmm0
    mulss  xmm2,xmm4
    mulss  xmm3,xmm4
    mulss  xmm1,xmm4
    jmp L371f
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 003770  reticleAimDir()
reticleAimDir_3770:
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
    mov    r13,rcx
    movabs rcx,0x14d6f5678d8f1b37
    call   QWORD PTR [rip+0x123416]  # nativeInit
    call   QWORD PTR [rip+0x123400]  # nativeCall
    lea    rcx,[rsp+0x60]
    movss  xmm6,DWORD PTR [rax]
    movss  DWORD PTR [rsp+0x28],xmm6
    movss  xmm6,DWORD PTR [rax+0x8]
    movups xmm7,xmm6
    movss  xmm6,DWORD PTR [rax+0x10]
    movss  DWORD PTR [rsp+0x2c],xmm6
    call camDir_2590
    movss  xmm6,DWORD PTR [rsp+0x60]
    movss  xmm10,DWORD PTR [rsp+0x68]
    movss  xmm8,DWORD PTR [rsp+0x70]
    movups xmm0,xmm10
    movups xmm1,xmm6
    mulss  xmm1,xmm6
    mulss  xmm0,xmm10
    addss  xmm0,xmm1
    pxor   xmm1,xmm1
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xee856]  # loadConfig
    jbe L3df8
    movss  xmm15,DWORD PTR [rip+0xee84b]  # loadConfig
    movups xmm4,xmm6
    xorps  xmm4,XMMWORD PTR [rip+0xee855]  # loadConfig
    divss  xmm15,xmm0
    mulss  xmm4,xmm15
    mulss  xmm15,xmm10
L387a:
    movups xmm0,xmm15
    movups xmm1,xmm6
    movups xmm2,xmm6
    mov    rax,QWORD PTR [rsp+0x70]
    mulss  xmm1,xmm4
    movdqu xmm5,XMMWORD PTR [rsp+0x60]
    movss  xmm11,DWORD PTR [rip+0xee848]  # loadConfig
    movss  DWORD PTR [rsp+0x34],xmm15
    mulss  xmm0,xmm10
    mov    QWORD PTR [r13+0x10],rax
    lea    rdi,[rsp+0x50]
    lea    rsi,[rsp+0x54]
    movups XMMWORD PTR [r13+0x0],xmm5
    mov    ebx,0x3
    movss  DWORD PTR [rsp+0x30],xmm4
    subss  xmm0,xmm1
    movups xmm1,xmm8
    mulss  xmm1,xmm15
    movups xmm15,xmm7
    movss  DWORD PTR [rsp+0x38],xmm0
    pxor   xmm0,xmm0
    mulss  xmm2,xmm0
    mulss  xmm0,xmm10
    subss  xmm2,xmm1
    movups xmm1,xmm8
    mulss  xmm1,xmm4
    movss  DWORD PTR [rsp+0x3c],xmm2
    subss  xmm1,xmm0
    movss  DWORD PTR [rsp+0x40],xmm1
L3906:
    movups xmm9,xmm10
    movups xmm7,xmm8
    movups xmm12,xmm6
    movabs rcx,0x34e82f05df2974f5
    mulss  xmm9,xmm11
    mulss  xmm7,xmm11
    mulss  xmm12,xmm11
    addss  xmm7,DWORD PTR [rsp+0x2c]
    addss  xmm12,DWORD PTR [rsp+0x28]
    call   QWORD PTR [rip+0x1232c2]  # nativeInit
    addss  xmm9,xmm15
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x1232aa]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x12329f]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x123295]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x12328c]  # nativePush64
    mov    rcx,rsi
    call   QWORD PTR [rip+0x123283]  # nativePush64
    call   QWORD PTR [rip+0x123275]  # nativeCall
    mov    ecx,DWORD PTR [rax]
    test   ecx,ecx
    je L3d4d
    movss  xmm12,DWORD PTR [rsp+0x50]
    movss  xmm9,DWORD PTR [rsp+0x54]
    subss  xmm12,DWORD PTR [rip+0xe2678]  # g_retX
    movss  xmm4,DWORD PTR [rip+0xee75c]  # loadConfig
    subss  xmm9,DWORD PTR [rip+0xe2663]  # g_retY
    movups xmm1,xmm12
    andps  xmm1,XMMWORD PTR [rip+0xee738]  # loadConfig
    movups xmm0,xmm9
    andps  xmm0,XMMWORD PTR [rip+0xee72d]  # loadConfig
    addss  xmm0,xmm1
    comiss xmm4,xmm0
    ja L3d4d
    movss  xmm1,DWORD PTR [rsp+0x30]
    movss  xmm2,DWORD PTR [rsp+0x34]
    pxor   xmm0,xmm0
    movss  xmm13,DWORD PTR [rip+0xee71b]  # loadConfig
    addss  xmm0,xmm8
    mulss  xmm1,xmm13
    mulss  xmm2,xmm13
    addss  xmm1,xmm10
    addss  xmm2,xmm6
    movups xmm5,xmm1
    mulss  xmm5,xmm1
    movups xmm3,xmm2
    mulss  xmm3,xmm2
    addss  xmm3,xmm5
    movups xmm5,xmm0
    mulss  xmm5,xmm0
    addss  xmm3,xmm5
    sqrtss xmm3,xmm3
    comiss xmm3,DWORD PTR [rip+0xee67f]  # loadConfig
    jbe L3dc0
    movss  xmm5,DWORD PTR [rip+0xee675]  # loadConfig
    movups xmm7,xmm0
    divss  xmm5,xmm3
    mulss  xmm1,xmm5
    mulss  xmm7,xmm5
    mulss  xmm2,xmm5
    movups xmm14,xmm1
    mulss  xmm7,xmm11
    mulss  xmm14,xmm11
    mulss  xmm2,xmm11
L3a5d:
    addss  xmm2,DWORD PTR [rsp+0x28]
    addss  xmm7,DWORD PTR [rsp+0x2c]
    movabs rcx,0x34e82f05df2974f5
    addss  xmm14,xmm15
    lea    r12,[rsp+0x58]
    lea    rbp,[rsp+0x5c]
    movss  DWORD PTR [rsp+0x44],xmm2
    call   QWORD PTR [rip+0x123172]  # nativeInit
    movss  xmm2,DWORD PTR [rsp+0x44]
    movd   ecx,xmm2
    call   QWORD PTR [rip+0x12315a]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x12314f]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x123145]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x12313c]  # nativePush64
    mov    rcx,rbp
    call   QWORD PTR [rip+0x123133]  # nativePush64
    call   QWORD PTR [rip+0x123125]  # nativeCall
    mov    edx,DWORD PTR [rax]
    test   edx,edx
    je L3d4d
    movss  xmm1,DWORD PTR [rsp+0x3c]
    movss  xmm2,DWORD PTR [rsp+0x40]
    movss  xmm0,DWORD PTR [rsp+0x38]
    movss  xmm14,DWORD PTR [rsp+0x58]
    mulss  xmm1,xmm13
    subss  xmm14,DWORD PTR [rsp+0x50]
    movss  xmm7,DWORD PTR [rsp+0x5c]
    mulss  xmm2,xmm13
    subss  xmm7,DWORD PTR [rsp+0x54]
    mulss  xmm0,xmm13
    divss  xmm14,xmm13
    addss  xmm1,xmm10
    addss  xmm2,xmm6
    addss  xmm0,xmm8
    movups xmm5,xmm1
    mulss  xmm5,xmm1
    movups xmm3,xmm2
    mulss  xmm3,xmm2
    addss  xmm3,xmm5
    movups xmm5,xmm0
    mulss  xmm5,xmm0
    divss  xmm7,xmm13
    addss  xmm3,xmm5
    sqrtss xmm3,xmm3
    comiss xmm3,DWORD PTR [rip+0xee558]  # loadConfig
    jbe L3dd0
    movss  xmm5,DWORD PTR [rip+0xee54e]  # loadConfig
    divss  xmm5,xmm3
    mulss  xmm0,xmm5
    mulss  xmm1,xmm5
    mulss  xmm2,xmm5
    mulss  xmm0,xmm11
    mulss  xmm1,xmm11
    mulss  xmm2,xmm11
L3b7d:
    addss  xmm0,DWORD PTR [rsp+0x2c]
    addss  xmm1,xmm15
    movabs rcx,0x34e82f05df2974f5
    addss  xmm2,DWORD PTR [rsp+0x28]
    movss  DWORD PTR [rsp+0x4c],xmm0
    movss  DWORD PTR [rsp+0x48],xmm1
    movss  DWORD PTR [rsp+0x44],xmm2
    call   QWORD PTR [rip+0x123050]  # nativeInit
    movss  xmm2,DWORD PTR [rsp+0x44]
    movd   ecx,xmm2
    call   QWORD PTR [rip+0x123038]  # nativePush64
    movss  xmm1,DWORD PTR [rsp+0x48]
    movd   ecx,xmm1
    call   QWORD PTR [rip+0x123028]  # nativePush64
    movss  xmm0,DWORD PTR [rsp+0x4c]
    movd   ecx,xmm0
    call   QWORD PTR [rip+0x123018]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x12300f]  # nativePush64
    mov    rcx,rbp
    call   QWORD PTR [rip+0x123006]  # nativePush64
    call   QWORD PTR [rip+0x122ff8]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L3d4d
    movss  xmm1,DWORD PTR [rsp+0x58]
    movss  xmm0,DWORD PTR [rsp+0x5c]
    movups xmm2,xmm14
    movups xmm3,xmm7
    subss  xmm1,DWORD PTR [rsp+0x50]
    subss  xmm0,DWORD PTR [rsp+0x54]
    movss  xmm4,DWORD PTR [rip+0xee4df]  # loadConfig
    divss  xmm1,xmm13
    divss  xmm0,xmm13
    mulss  xmm3,xmm1
    mulss  xmm2,xmm0
    subss  xmm2,xmm3
    movups xmm3,xmm2
    andps  xmm3,XMMWORD PTR [rip+0xee4a7]  # loadConfig
    comiss xmm4,xmm3
    ja L3d4d
    mulss  xmm0,xmm12
    mulss  xmm7,xmm9
    mulss  xmm12,xmm1
    movss  xmm1,DWORD PTR [rsp+0x38]
    mulss  xmm14,xmm9
    subss  xmm7,xmm0
    pxor   xmm0,xmm0
    movups xmm9,xmm12
    subss  xmm9,xmm14
    divss  xmm7,xmm2
    divss  xmm9,xmm2
    movss  xmm2,DWORD PTR [rsp+0x30]
    mulss  xmm0,xmm7
    mulss  xmm2,xmm7
    mulss  xmm7,DWORD PTR [rsp+0x34]
    addss  xmm0,xmm8
    addss  xmm2,xmm10
    addss  xmm7,xmm6
    mulss  xmm1,xmm9
    addss  xmm0,xmm1
    movss  xmm1,DWORD PTR [rsp+0x3c]
    mulss  xmm1,xmm9
    mulss  xmm9,DWORD PTR [rsp+0x40]
    addss  xmm2,xmm1
    addss  xmm7,xmm9
    movups xmm3,xmm2
    mulss  xmm3,xmm2
    movups xmm1,xmm7
    mulss  xmm1,xmm7
    addss  xmm1,xmm3
    movups xmm3,xmm0
    mulss  xmm3,xmm0
    addss  xmm1,xmm3
    sqrtss xmm1,xmm1
    comiss xmm1,DWORD PTR [rip+0xee3b4]  # loadConfig
    jbe L3de0
    movss  xmm6,DWORD PTR [rip+0xee3aa]  # loadConfig
    divss  xmm6,xmm1
    mulss  xmm0,xmm6
    mulss  xmm2,xmm6
    mulss  xmm6,xmm7
    movups xmm8,xmm0
    movups xmm10,xmm2
L3d1a:
    mov    DWORD PTR [r13+0x4],0x0
    mov    DWORD PTR [r13+0xc],0x0
    mov    DWORD PTR [r13+0x14],0x0
    movss  DWORD PTR [r13+0x0],xmm6
    movss  DWORD PTR [r13+0x8],xmm10
    movss  DWORD PTR [r13+0x10],xmm8
    sub    ebx,0x1
    jne L3906
L3d4d:
    movups xmm6,XMMWORD PTR [rsp+0x80]
    mov    rax,r13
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
    ret
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L3dc0:
    pxor   xmm2,xmm2
    movups xmm14,xmm2
    movups xmm7,xmm2
    jmp L3a5d
L3dd0:
    pxor   xmm2,xmm2
    movups xmm1,xmm2
    movups xmm0,xmm2
    jmp L3b7d
    nop
L3de0:
    pxor   xmm8,xmm8
    movups xmm10,xmm8
    movups xmm6,xmm8
    jmp L3d1a
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L3df8:
    pxor   xmm4,xmm4
    movups xmm15,xmm4
    jmp L387a
    nop
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]

# RVA 003e10  drawHud()::{lambda(char const*, float, bool, float)#1}::operator()(char const*, float, bool, float) const [clone .isra.0]
drawHud_3e10:
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x88
    movups XMMWORD PTR [rsp+0x40],xmm6
    movups XMMWORD PTR [rsp+0x50],xmm7
    movups XMMWORD PTR [rsp+0x60],xmm8
    movups XMMWORD PTR [rsp+0x70],xmm9
    movss  xmm8,DWORD PTR [rip+0xee2ce]  # loadConfig
    movss  xmm9,DWORD PTR [rip+0x121c29]  # C+0xd0
    addss  xmm9,xmm8
    movups xmm7,xmm3
    mov    ebx,r8d
    movups xmm6,xmm1
    mov    rsi,rcx
    movabs rcx,0x3a618a217e5154f0
    movd   edi,xmm7
    call   QWORD PTR [rip+0x122d94]  # nativeInit
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x122d81]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x122d78]  # nativePush64
    mov    ecx,0x3dae147b
    call   QWORD PTR [rip+0x122d6d]  # nativePush64
    mov    ecx,0x3be56042
    call   QWORD PTR [rip+0x122d62]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x122d5a]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x122d52]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x122d4a]  # nativePush64
    mov    ecx,0x8c
    call   QWORD PTR [rip+0x122d3f]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x122d37]  # nativePush64
    call   QWORD PTR [rip+0x122d29]  # nativeCall
    test   bl,bl
    je L3ff8
    pxor   xmm0,xmm0
    mov    r12d,0x32
    mov    r13d,0x3c
    mov    ebp,0xff
    comiss xmm0,xmm6
    jbe L400d
L3eed:
    movss  xmm0,DWORD PTR [rip+0x121b7b]  # C+0xd0
    xor    ebx,ebx
    pxor   xmm8,xmm8
    movss  xmm9,DWORD PTR [rip+0xee20f]  # loadConfig
L3f05:
    movabs rcx,0x3a618a217e5154f0
    addss  xmm8,xmm0
    call   QWORD PTR [rip+0x122ce6]  # nativeInit
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x122cd3]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x122cca]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x122cc1]  # nativePush64
    mov    ecx,0x3be56042
    call   QWORD PTR [rip+0x122cb6]  # nativePush64
    mov    rcx,rbp
    call   QWORD PTR [rip+0x122cad]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x122ca4]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x122c9b]  # nativePush64
    mov    ecx,0xdc
    call   QWORD PTR [rip+0x122c90]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x122c88]  # nativePush64
    call   QWORD PTR [rip+0x122c7a]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0x121af2]  # C+0xd0
    movups xmm2,xmm7
    movss  xmm3,DWORD PTR [rip+0xee193]  # loadConfig
    mulss  xmm3,DWORD PTR [rip+0x121ae7]  # C+0xd8
    mov    DWORD PTR [rsp+0x38],0x0
    mov    rcx,rsi
    addss  xmm1,xmm9
    mov    DWORD PTR [rsp+0x30],0xaa
    subss  xmm2,DWORD PTR [rip+0xee16f]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0xff
    addss  xmm1,DWORD PTR [rip+0xee163]  # loadConfig
    mov    DWORD PTR [rsp+0x20],0xff
    call drawText_2d50
    nop
    movups xmm6,XMMWORD PTR [rsp+0x40]
    movups xmm7,XMMWORD PTR [rsp+0x50]
    movups xmm8,XMMWORD PTR [rsp+0x60]
    movups xmm9,XMMWORD PTR [rsp+0x70]
    add    rsp,0x88
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    ret
    nop    DWORD PTR [rax]
L3ff8:
    comiss xmm6,DWORD PTR [rip+0xee111]  # loadConfig
    jbe L4040
    mov    r12d,0x5a
    mov    r13d,0xaa
L400d:
    comiss xmm6,DWORD PTR [rip+0xee098]  # loadConfig
    jbe L4090
    movss  xmm0,DWORD PTR [rip+0x121a52]  # C+0xd0
    mov    ebp,0xff
    mov    ebx,0x3dae147b
    movss  xmm9,DWORD PTR [rip+0xee0e3]  # loadConfig
    jmp L3f05
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L4040:
    pxor   xmm0,xmm0
    mov    r12d,0x5a
    mov    r13d,0xc8
    mov    ebp,0x5a
    comiss xmm0,xmm6
    ja L3eed
L405e:
    movss  xmm9,DWORD PTR [rip+0xee0ad]  # loadConfig
    movss  xmm0,DWORD PTR [rip+0x121a01]  # C+0xd0
    movss  xmm8,DWORD PTR [rip+0xee0a0]  # loadConfig
    mulss  xmm6,xmm9
    mulss  xmm8,xmm6
    movd   ebx,xmm6
    jmp L3f05
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L4090:
    mov    ebp,0xff
    jmp L405e
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]

# RVA 0040a0  popBullet(Vector3 const&, int, int, int)
popBullet_40a0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x138
    movups XMMWORD PTR [rsp+0x90],xmm6
    movups XMMWORD PTR [rsp+0xa0],xmm7
    movups XMMWORD PTR [rsp+0xb0],xmm8
    movups XMMWORD PTR [rsp+0xc0],xmm9
    movups XMMWORD PTR [rsp+0xd0],xmm10
    movups XMMWORD PTR [rsp+0xe0],xmm11
    movups XMMWORD PTR [rsp+0xf0],xmm12
    movups XMMWORD PTR [rsp+0x100],xmm13
    movups XMMWORD PTR [rsp+0x110],xmm14
    movups XMMWORD PTR [rsp+0x120],xmm15
    movss  xmm0,DWORD PTR [rip+0xedfc5]  # loadConfig
    movss  xmm3,DWORD PTR [rip+0xedf91]  # loadConfig
    movabs rax,0x6d7261635f6c7562
    lea    r14,[rsp+0x70]
    lea    r15,[rsp+0x50]
    mov    rbx,rcx
    mov    r12d,edx
    mov    ebp,r8d
    movss  DWORD PTR [rsp+0x30],xmm0
    mov    r8,rcx
    mov    rdx,r14
    lea    rsi,[rsp+0x80]
    lea    r13,[rsp+0x60]
    mov    rcx,r15
    mov    edi,r9d
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    mov    QWORD PTR [rsp+0x70],rsi
    mov    QWORD PTR [rsp+0x80],rax
    mov    DWORD PTR [rsp+0x88],0x6c617465
    mov    QWORD PTR [rsp+0x78],0xc
    mov    BYTE PTR [rsp+0x8c],0x0
    mov    QWORD PTR [rsp+0x50],r13
    mov    DWORD PTR [rsp+0x60],0x65726f63
    mov    QWORD PTR [rsp+0x58],0x4
    mov    BYTE PTR [rsp+0x64],0x0
    call ptfxAt_3280
    mov    rcx,QWORD PTR [rsp+0x50]
    cmp    rcx,r13
    je L41c4
    mov    rax,QWORD PTR [rsp+0x60]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L41c4:
    mov    rcx,QWORD PTR [rsp+0x70]
    cmp    rcx,rsi
    je L41df
    mov    rax,QWORD PTR [rsp+0x80]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L41df:
    movss  xmm8,DWORD PTR [rip+0xedf40]  # loadConfig
    movss  xmm7,DWORD PTR [rip+0xedf40]  # loadConfig
    mov    esi,0x6
    lea    r15,[rsp+0x4c]
    movss  xmm10,DWORD PTR [rip+0xedf15]  # loadConfig
    lea    r14,[rsp+0x48]
    movss  xmm9,DWORD PTR [rip+0xedf1b]  # loadConfig
    movabs r13,0x6b7256074ae34680
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L4220:
    call start_of_game+249112  # rand
    pxor   xmm0,xmm0
    mov    r8,r14
    pxor   xmm6,xmm6
    movsxd rdx,eax
    mov    ecx,eax
    imul   rdx,rdx,0x342da7f3
    sar    ecx,0x1f
    sar    rdx,0x27
    sub    edx,ecx
    imul   edx,edx,0x274
    sub    eax,edx
    mov    rdx,r15
    cvtsi2ss xmm0,eax
    divss  xmm0,xmm8
    call start_of_game+210928  # sincosf
    movss  xmm12,DWORD PTR [rsp+0x48]
    movss  xmm11,DWORD PTR [rsp+0x4c]
    call start_of_game+249112  # rand
    movss  xmm13,DWORD PTR [rbx+0x10]
    movss  xmm14,DWORD PTR [rbx+0x8]
    mulss  xmm11,xmm7
    mov    edx,eax
    cdqe
    movss  xmm15,DWORD PTR [rbx]
    imul   rax,rax,0x51eb851f
    mulss  xmm12,xmm7
    mov    ecx,edx
    sar    ecx,0x1f
    sar    rax,0x25
    sub    eax,ecx
    addss  xmm11,xmm14
    mov    rcx,r13
    imul   eax,eax,0x64
    addss  xmm12,xmm15
    sub    edx,eax
    cvtsi2ss xmm6,edx
    call   QWORD PTR [rip+0x122942]  # nativeInit
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x12292f]  # nativePush64
    movd   ecx,xmm14
    call   QWORD PTR [rip+0x122924]  # nativePush64
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x122919]  # nativePush64
    divss  xmm6,xmm8
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x122909]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x1228fe]  # nativePush64
    subss  xmm6,xmm10
    mulss  xmm6,xmm9
    mulss  xmm6,xmm7
    addss  xmm6,xmm13
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x1228e1]  # nativePush64
    mov    rcx,r12
    call   QWORD PTR [rip+0x1228d8]  # nativePush64
    mov    rcx,rbp
    call   QWORD PTR [rip+0x1228cf]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x1228c6]  # nativePush64
    mov    ecx,0xdc
    call   QWORD PTR [rip+0x1228bb]  # nativePush64
    call   QWORD PTR [rip+0x1228ad]  # nativeCall
    sub    esi,0x1
    jne L4220
    movups xmm6,XMMWORD PTR [rsp+0x90]
    movups xmm7,XMMWORD PTR [rsp+0xa0]
    movups xmm8,XMMWORD PTR [rsp+0xb0]
    movups xmm9,XMMWORD PTR [rsp+0xc0]
    movups xmm10,XMMWORD PTR [rsp+0xd0]
    movups xmm11,XMMWORD PTR [rsp+0xe0]
    movups xmm12,XMMWORD PTR [rsp+0xf0]
    movups xmm13,XMMWORD PTR [rsp+0x100]
    movups xmm14,XMMWORD PTR [rsp+0x110]
    movups xmm15,XMMWORD PTR [rsp+0x120]
    add    rsp,0x138
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    mov    rcx,r15
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop

# RVA 0043e0  std::_Rb_tree<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::_Select1st<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::less<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >::_M_erase(std::_Rb_tree_node<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > >*) [clone .isra.0]
L43e0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x38
    mov    QWORD PTR [rsp+0x80],rcx
    test   rcx,rcx
    je L47b0
L4401:
    mov    rax,QWORD PTR [rsp+0x80]
    mov    r13,QWORD PTR [rax+0x18]
    test   r13,r13
    je L472a
L4416:
    mov    r14,QWORD PTR [r13+0x18]
    test   r14,r14
    je L46d8
L4423:
    mov    r15,QWORD PTR [r14+0x18]
    test   r15,r15
    je L4686
L4430:
    mov    rbx,QWORD PTR [r15+0x18]
    test   rbx,rbx
    je L45de
L443d:
    mov    rsi,QWORD PTR [rbx+0x18]
    test   rsi,rsi
    je L452f
L444a:
    mov    rdi,QWORD PTR [rsi+0x18]
    test   rdi,rdi
    je L4588
L4457:
    mov    rbp,QWORD PTR [rdi+0x18]
    test   rbp,rbp
    je L4630
L4464:
    mov    r12,QWORD PTR [rbp+0x18]
    test   r12,r12
    je L44d9
L446d:
    mov    rcx,QWORD PTR [r12+0x18]
    call L43e0
    mov    r8,r12
    mov    r12,QWORD PTR [r12+0x10]
    mov    rcx,QWORD PTR [r8+0x40]
    lea    rdx,[r8+0x50]
    cmp    rcx,rdx
    je L44a3
    mov    rax,QWORD PTR [r8+0x50]
    mov    QWORD PTR [rsp+0x28],r8
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    mov    r8,QWORD PTR [rsp+0x28]
L44a3:
    mov    rcx,QWORD PTR [r8+0x20]
    lea    rdx,[r8+0x30]
    cmp    rcx,rdx
    je L44c7
    mov    rax,QWORD PTR [r8+0x30]
    mov    QWORD PTR [rsp+0x28],r8
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
    mov    r8,QWORD PTR [rsp+0x28]
L44c7:
    mov    edx,0x60
    mov    rcx,r8
    call start_of_game+927136  # operator delete
    test   r12,r12
    jne L446d
L44d9:
    mov    rcx,QWORD PTR [rbp+0x40]
    lea    rdx,[rbp+0x50]
    mov    r12,QWORD PTR [rbp+0x10]
    cmp    rcx,rdx
    je L44f7
    mov    rax,QWORD PTR [rbp+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L44f7:
    mov    rcx,QWORD PTR [rbp+0x20]
    lea    rdx,[rbp+0x30]
    cmp    rcx,rdx
    je L4511
    mov    rax,QWORD PTR [rbp+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L4511:
    mov    edx,0x60
    mov    rcx,rbp
    call start_of_game+927136  # operator delete
    test   r12,r12
    je L4630
    mov    rbp,r12
    jmp L4464
L452f:
    mov    rcx,QWORD PTR [rbx+0x40]
    lea    rax,[rbx+0x50]
    mov    rsi,QWORD PTR [rbx+0x10]
    cmp    rcx,rax
    je L454d
    mov    rax,QWORD PTR [rbx+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L454d:
    mov    rcx,QWORD PTR [rbx+0x20]
    lea    rax,[rbx+0x30]
    cmp    rcx,rax
    je L4567
    mov    rax,QWORD PTR [rbx+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L4567:
    mov    edx,0x60
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    je L45de
    mov    rbx,rsi
    jmp L443d
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L4588:
    mov    rcx,QWORD PTR [rsi+0x40]
    lea    rax,[rsi+0x50]
    mov    rdi,QWORD PTR [rsi+0x10]
    cmp    rcx,rax
    je L45a6
    mov    rax,QWORD PTR [rsi+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L45a6:
    mov    rcx,QWORD PTR [rsi+0x20]
    lea    rax,[rsi+0x30]
    cmp    rcx,rax
    je L45c0
    mov    rax,QWORD PTR [rsi+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L45c0:
    mov    edx,0x60
    mov    rcx,rsi
    call start_of_game+927136  # operator delete
    test   rdi,rdi
    je L452f
    mov    rsi,rdi
    jmp L444a
L45de:
    mov    rcx,QWORD PTR [r15+0x40]
    lea    rax,[r15+0x50]
    mov    rbx,QWORD PTR [r15+0x10]
    cmp    rcx,rax
    je L45fc
    mov    rax,QWORD PTR [r15+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L45fc:
    mov    rcx,QWORD PTR [r15+0x20]
    lea    rax,[r15+0x30]
    cmp    rcx,rax
    je L4616
    mov    rax,QWORD PTR [r15+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L4616:
    mov    edx,0x60
    mov    rcx,r15
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    je L4686
    mov    r15,rbx
    jmp L4430
L4630:
    mov    rcx,QWORD PTR [rdi+0x40]
    lea    rax,[rdi+0x50]
    mov    r12,QWORD PTR [rdi+0x10]
    cmp    rcx,rax
    je L464e
    mov    rax,QWORD PTR [rdi+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L464e:
    mov    rcx,QWORD PTR [rdi+0x20]
    lea    rax,[rdi+0x30]
    cmp    rcx,rax
    je L4668
    mov    rax,QWORD PTR [rdi+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L4668:
    mov    edx,0x60
    mov    rcx,rdi
    call start_of_game+927136  # operator delete
    test   r12,r12
    je L4588
    mov    rdi,r12
    jmp L4457
L4686:
    mov    rcx,QWORD PTR [r14+0x40]
    lea    rax,[r14+0x50]
    mov    rbx,QWORD PTR [r14+0x10]
    cmp    rcx,rax
    je L46a4
    mov    rax,QWORD PTR [r14+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L46a4:
    mov    rcx,QWORD PTR [r14+0x20]
    lea    rax,[r14+0x30]
    cmp    rcx,rax
    je L46be
    mov    rax,QWORD PTR [r14+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L46be:
    mov    edx,0x60
    mov    rcx,r14
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    je L46d8
    mov    r14,rbx
    jmp L4423
L46d8:
    mov    rcx,QWORD PTR [r13+0x40]
    lea    rax,[r13+0x50]
    mov    rbx,QWORD PTR [r13+0x10]
    cmp    rcx,rax
    je L46f6
    mov    rax,QWORD PTR [r13+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L46f6:
    mov    rcx,QWORD PTR [r13+0x20]
    lea    rax,[r13+0x30]
    cmp    rcx,rax
    je L4710
    mov    rax,QWORD PTR [r13+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L4710:
    mov    edx,0x60
    mov    rcx,r13
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    je L472a
    mov    r13,rbx
    jmp L4416
L472a:
    mov    rax,QWORD PTR [rsp+0x80]
    mov    rcx,QWORD PTR [rax+0x40]
    mov    rbx,QWORD PTR [rax+0x10]
    add    rax,0x50
    cmp    rcx,rax
    je L475d
    mov    rax,QWORD PTR [rsp+0x80]
    mov    rax,QWORD PTR [rax+0x50]
    lea    rdx,[rax+0x1]
    mov    QWORD PTR [rsp+0x28],rax
    call start_of_game+927136  # operator delete
L475d:
    mov    rax,QWORD PTR [rsp+0x80]
    mov    rcx,QWORD PTR [rax+0x20]
    add    rax,0x30
    cmp    rcx,rax
    je L478c
    mov    rax,QWORD PTR [rsp+0x80]
    mov    rax,QWORD PTR [rax+0x30]
    lea    rdx,[rax+0x1]
    mov    QWORD PTR [rsp+0x28],rax
    call start_of_game+927136  # operator delete
L478c:
    mov    rcx,QWORD PTR [rsp+0x80]
    mov    edx,0x60
    call start_of_game+927136  # operator delete
    test   rbx,rbx
    je L47b0
    mov    QWORD PTR [rsp+0x80],rbx
    jmp L4401
L47b0:
    add    rsp,0x38
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    pop    r15
    ret
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]

# RVA 0047d0  std::_Rb_tree<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::map<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >, std::_Select1st<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::map<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > >, std::less<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::map<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > > >::_M_erase(std::_Rb_tree_node<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::map<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > >*) [clone .isra.0]
L47d0:
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    rbp,rcx
    test   rcx,rcx
    je L4886
L47e4:
    mov    rcx,QWORD PTR [rbp+0x18]
    mov    rdi,rbp
    call L47d0
    mov    rsi,QWORD PTR [rdi+0x50]
    mov    rbp,QWORD PTR [rbp+0x10]
    test   rsi,rsi
    je L4856
    nop    DWORD PTR [rax]
L4800:
    mov    rcx,QWORD PTR [rsi+0x18]
    mov    rbx,rsi
    call L43e0
    mov    rcx,QWORD PTR [rbx+0x40]
    lea    rax,[rbx+0x50]
    mov    rsi,QWORD PTR [rsi+0x10]
    cmp    rcx,rax
    je L482a
    mov    rax,QWORD PTR [rbx+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L482a:
    mov    rcx,QWORD PTR [rbx+0x20]
    lea    rax,[rbx+0x30]
    cmp    rcx,rax
    je L4844
    mov    rax,QWORD PTR [rbx+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L4844:
    mov    edx,0x60
    mov    rcx,rbx
    call start_of_game+927136  # operator delete
    test   rsi,rsi
    jne L4800
L4856:
    mov    rcx,QWORD PTR [rdi+0x20]
    lea    rax,[rdi+0x30]
    cmp    rcx,rax
    je L4870
    mov    rax,QWORD PTR [rdi+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L4870:
    mov    edx,0x70
    mov    rcx,rdi
    call start_of_game+927136  # operator delete
    test   rbp,rbp
    jne L47e4
L4886:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    ret
    nop

# RVA 004890  lockCameraForAim()
lockCameraForAim_4890:
    push   rbx
    sub    rsp,0x20
    cmp    BYTE PTR [rip+0x121625],0x0  # C+0x521
    je L48a7
    cmp    BYTE PTR [rip+0x12161d],0x0  # C+0x522
    jne L48b0
L48a7:
    add    rsp,0x20
    pop    rbx
    ret
    nop    DWORD PTR [rax]
L48b0:
    movabs rbx,0xfe99b66d079cf6bc
    mov    rcx,rbx
    call   QWORD PTR [rip+0x12233d]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12232d]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x122322]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x122317]  # nativePush64
    call   QWORD PTR [rip+0x122309]  # nativeCall
    mov    rcx,rbx
    call   QWORD PTR [rip+0x122310]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x122300]  # nativePush64
    mov    ecx,0x2
    call   QWORD PTR [rip+0x1222f5]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x1222ea]  # nativePush64
    nop
    add    rsp,0x20
    pop    rbx
    rex.W jmp QWORD PTR [rip+0x1222d5]  # nativeCall
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 004920  clearBeamProp()
clearBeamProp_4920:
    push   rbx
    sub    rsp,0x20
    mov    ebx,DWORD PTR [rip+0x120aed]  # g_beamProp
    test   ebx,ebx
    jne L4950
L492f:
    mov    DWORD PTR [rip+0x120adf],0x0  # g_beamProp
    mov    DWORD PTR [rip+0xe16d9],0xffffffff  # g_beamPropLaser
    add    rsp,0x20
    pop    rbx
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L4950:
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x1222a0]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x122290]  # nativePush64
    call   QWORD PTR [rip+0x122282]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L492f
    movabs rcx,0x961ac54bf0613f5d
    mov    ebx,DWORD PTR [rip+0x120a94]  # g_beamProp
    call   QWORD PTR [rip+0x122276]  # nativeInit
    mov    ecx,ebx
    call   QWORD PTR [rip+0x122266]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x12225b]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x122250]  # nativePush64
    call   QWORD PTR [rip+0x122242]  # nativeCall
    movabs rcx,0xb736a491e64a32cf
    call   QWORD PTR [rip+0x122242]  # nativeInit
    lea    rcx,[rip+0x120a53]  # g_beamProp
    call   QWORD PTR [rip+0x12222d]  # nativePush64
    call   QWORD PTR [rip+0x12221f]  # nativeCall
    jmp L492f
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]

# RVA 0049e0  setLaser(int)
setLaser_49e0:
    push   rdi
    push   rsi
    push   rbx
    add    rsp,0xffffffffffffff80
    movsxd rbx,ecx
    test   ebx,ebx
    js L4ae0
    xor    eax,eax
    cmp    ebx,0x5
    cmovge rbx,rax
L49fb:
    cmp    BYTE PTR [rip+0x120a3e],0x0  # g_laserActive
    lea    rsi,[rip+0x120f97]  # C
    je L4a36
    movsxd rax,DWORD PTR [rip+0x120a32]  # g_laser
    lea    rax,[rax+rax*2]
    lea    rax,[rax+rax*8]
    shl    rax,0x4
    add    rax,rsi
    cmp    QWORD PTR [rax+0x5e0],0x0
    jne L4af0
L4a2f:
    mov    BYTE PTR [rip+0x120a0a],0x0  # g_laserActive
L4a36:
    call clearBeamProp_4920
    lea    rax,[rbx+rbx*2]
    mov    DWORD PTR [rip+0x1209ff],ebx  # g_laser
    lea    rbx,[rsp+0x20]
    lea    rax,[rax+rax*8]
    lea    r8,[rip+0xe35e4]  # __data_end__+0x39
    mov    edx,0x60
    mov    rcx,rbx
    shl    rax,0x4
    mov    BYTE PTR [rip+0x12087c],0x0  # g_beamModelBad
    mov    r9,QWORD PTR [rsi+rax*1+0x530]
    mov    DWORD PTR [rip+0x120866],0x0  # g_beamReqHash
    call snprintf_1390
    cmp    BYTE PTR [rip+0x120fe8],0x0  # C+0xce
    je L4a90
    mov    rcx,rbx
    call notify_2670
L4a90:
    movabs rcx,0x67c540aa08e4a6f5
    call   QWORD PTR [rip+0x122160]  # nativeInit
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x12214d]  # nativePush64
    lea    rcx,[rip+0xe3596]  # __data_end__+0x48
    call   QWORD PTR [rip+0x122140]  # nativePush64
    lea    rcx,[rip+0xe3595]  # __data_end__+0x54
    call   QWORD PTR [rip+0x122133]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x122128]  # nativePush64
    call   QWORD PTR [rip+0x12211a]  # nativeCall
    nop
    sub    rsp,0xffffffffffffff80
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop
L4ae0:
    mov    ebx,0x4
    jmp L49fb
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L4af0:
    mov    rdi,QWORD PTR [rax+0x5d8]
    movabs rcx,0x68e835a1d0dc0e3
    call   QWORD PTR [rip+0x1220f9]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x1220e8]  # nativePush64
    call   QWORD PTR [rip+0x1220da]  # nativeCall
    jmp L4a2f
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 004b20  breathOverheat(bool) [clone .part.0]
breathOverheat_4b20:
    push   rsi
    push   rbx
    sub    rsp,0x28
    mov    ebx,ecx
    call   QWORD PTR [rip+0x1268e2]  # __imp_GetTickCount
    movabs rcx,0x15c40837039ffaf7
    mov    esi,eax
    call   QWORD PTR [rip+0x1220c0]  # nativeInit
    call   QWORD PTR [rip+0x1220aa]  # nativeCall
    cmp    BYTE PTR [rip+0x120853],0x0  # g_lockBreath
    movss  xmm0,DWORD PTR [rax]
    jne L4c40
    mulss  xmm0,DWORD PTR [rip+0xed5d5]  # loadConfig
    movss  xmm1,DWORD PTR [rip+0x12083d]  # g_heatBreath
    test   bl,bl
    je L4c10
    addss  xmm0,xmm1
    pxor   xmm1,xmm1
    mov    eax,ebx
    cvtsi2ss xmm1,DWORD PTR [rip+0x121c5b]  # C+0xe3c
    movss  DWORD PTR [rip+0x12081b],xmm0  # g_heatBreath
    comiss xmm0,xmm1
    jb L4c00
    mov    eax,DWORD PTR [rip+0x121c4c]  # C+0xe40
    mov    BYTE PTR [rip+0x120805],0x1  # g_lockBreath
    add    eax,esi
    cmp    BYTE PTR [rip+0x120eca],0x0  # C+0xce
    mov    DWORD PTR [rip+0x1207ee],eax  # g_lockBreathUntil
    je L4bb8
    lea    rcx,[rip+0xe34d2]  # __data_end__+0x85
    call notify_2670
L4bb8:
    movabs rcx,0x67c540aa08e4a6f5
    call   QWORD PTR [rip+0x122038]  # nativeInit
    mov    ecx,0xffffffff
    call   QWORD PTR [rip+0x122025]  # nativePush64
    lea    rcx,[rip+0xe34bc]  # __data_end__+0x96
    call   QWORD PTR [rip+0x122018]  # nativePush64
    lea    rcx,[rip+0xe346d]  # __data_end__+0x54
    call   QWORD PTR [rip+0x12200b]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x122000]  # nativePush64
    call   QWORD PTR [rip+0x121ff2]  # nativeCall
L4bfe:
    xor    eax,eax
L4c00:
    add    rsp,0x28
    pop    rbx
    pop    rsi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L4c10:
    pxor   xmm2,xmm2
    comiss xmm1,xmm2
    jbe L4bfe
    mulss  xmm0,DWORD PTR [rip+0xed517]  # loadConfig
    movups xmm2,xmm1
    pxor   xmm1,xmm1
    subss  xmm2,xmm0
    movups xmm0,xmm2
    call start_of_game+209728  # fmaxf
    xor    eax,eax
    movss  DWORD PTR [rip+0x120766],xmm0  # g_heatBreath
    jmp L4c00
L4c40:
    cmp    esi,DWORD PTR [rip+0x120752]  # g_lockBreathUntil
    jb L4bfe
    cmp    BYTE PTR [rip+0x120e1f],0x0  # C+0xce
    mov    BYTE PTR [rip+0x12074a],0x0  # g_lockBreath
    mov    DWORD PTR [rip+0x120744],0x0  # g_heatBreath
    je L4bfe
    lea    rcx,[rip+0xe3409]  # __data_end__+0x72
    call notify_2670
    xor    eax,eax
    jmp L4c00
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop    DWORD PTR [rax]

# RVA 004c80  drawTargetBox(int, int, int, int, int) [clone .constprop.0]
drawTargetBox_4c80:
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xe0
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
    movabs r12,0x3fef770d40960d5a
    mov    ebp,ecx
    movsxd rdi,edx
    movsxd rsi,r8d
    movsxd rbx,r9d
    mov    rcx,r12
    call   QWORD PTR [rip+0x121f05]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x121ef5]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x121eea]  # nativePush64
    call   QWORD PTR [rip+0x121edc]  # nativeCall
    movss  xmm9,DWORD PTR [rip+0xed43f]  # loadConfig
    movabs rcx,0x34e82f05df2974f5
    movss  xmm7,DWORD PTR [rax+0x10]
    movss  xmm6,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x8]
    call   QWORD PTR [rip+0x121ec4]  # nativeInit
    addss  xmm9,xmm7
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x121ead]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x121ea2]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x121e97]  # nativePush64
    lea    rcx,[rsp+0x38]
    call   QWORD PTR [rip+0x121e8c]  # nativePush64
    lea    rcx,[rsp+0x3c]
    call   QWORD PTR [rip+0x121e81]  # nativePush64
    call   QWORD PTR [rip+0x121e73]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L4de8
L4d83:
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
    add    rsp,0xe0
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    ret
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L4de8:
    movabs rcx,0xd80958fc74e988a6
    call   QWORD PTR [rip+0x121e08]  # nativeInit
    call   QWORD PTR [rip+0x121df2]  # nativeCall
    mov    rcx,r12
    mov    ebp,DWORD PTR [rax]
    call   QWORD PTR [rip+0x121df7]  # nativeInit
    mov    ecx,ebp
    call   QWORD PTR [rip+0x121de7]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x121ddc]  # nativePush64
    call   QWORD PTR [rip+0x121dce]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xed336]  # loadConfig
    subss  xmm8,DWORD PTR [rax+0x8]
    subss  xmm6,DWORD PTR [rax]
    subss  xmm7,DWORD PTR [rax+0x10]
    mulss  xmm6,xmm6
    mulss  xmm8,xmm8
    mulss  xmm7,xmm7
    addss  xmm6,xmm8
    addss  xmm6,xmm7
    sqrtss xmm6,xmm6
    movups xmm0,xmm6
    call start_of_game+209728  # fmaxf
    movss  xmm9,DWORD PTR [rip+0xed300]  # loadConfig
    divss  xmm9,xmm0
    movss  xmm0,DWORD PTR [rip+0xed2d7]  # loadConfig
    mulss  xmm9,DWORD PTR [rip+0xed2ee]  # loadConfig
    comiss xmm0,xmm9
    ja L4ed0
    comiss xmm9,DWORD PTR [rip+0xed2d0]  # loadConfig
    jbe L5098
    movss  xmm4,DWORD PTR [rip+0xed2b6]  # loadConfig
    mov    r13d,0x3cc49ba6
    movss  xmm10,DWORD PTR [rip+0xed2ab]  # loadConfig
    movss  xmm11,DWORD PTR [rip+0xed2a6]  # loadConfig
    movss  xmm7,DWORD PTR [rip+0xed262]  # loadConfig
    movss  xmm9,DWORD PTR [rip+0xed299]  # loadConfig
    movss  DWORD PTR [rsp+0x2c],xmm4
    movss  xmm12,DWORD PTR [rip+0xed202]  # loadConfig
    jmp L4f0b
L4ed0:
    movss  xmm3,DWORD PTR [rip+0xed264]  # loadConfig
    mov    r13d,0x3bb0f27c
    movss  xmm10,DWORD PTR [rip+0xed259]  # loadConfig
    movups xmm9,xmm0
    movss  xmm11,DWORD PTR [rip+0xed250]  # loadConfig
    movss  xmm7,DWORD PTR [rip+0xed21c]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xed1cb]  # loadConfig
    movss  DWORD PTR [rsp+0x2c],xmm3
L4f0b:
    movabs rbp,0x3a618a217e5154f0
    mov    r12d,0xffffffff
L4f1b:
    pxor   xmm8,xmm8
    movss  xmm14,DWORD PTR [rsp+0x2c]
    mov    r14d,0xffffffff
    cvtsi2ss xmm8,r12d
    mulss  xmm14,xmm8
    mulss  xmm8,xmm9
L4f3c:
    pxor   xmm13,xmm13
    movss  xmm15,DWORD PTR [rsp+0x38]
    mov    rcx,rbp
    cvtsi2ss xmm13,r14d
    addss  xmm15,xmm14
    movups xmm6,xmm13
    mulss  xmm6,xmm11
    mulss  xmm6,xmm7
    addss  xmm6,DWORD PTR [rsp+0x3c]
    call   QWORD PTR [rip+0x121c92]  # nativeInit
    movd   ecx,xmm15
    movups xmm15,xmm10
    call   QWORD PTR [rip+0x121c7b]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x121c71]  # nativePush64
    mov    rcx,r13
    call   QWORD PTR [rip+0x121c68]  # nativePush64
    mov    ecx,0x3b3a54fa
    call   QWORD PTR [rip+0x121c5d]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x121c52]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x121c49]  # nativePush64
    mov    rcx,rsi
    call   QWORD PTR [rip+0x121c40]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x121c37]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x121c2f]  # nativePush64
    call   QWORD PTR [rip+0x121c21]  # nativeCall
    mulss  xmm15,xmm12
    movups xmm0,xmm11
    mov    rcx,rbp
    mulss  xmm0,xmm7
    movups xmm2,xmm15
    mulss  xmm2,xmm7
    subss  xmm0,xmm2
    mulss  xmm0,xmm13
    movups xmm13,xmm8
    addss  xmm0,DWORD PTR [rsp+0x3c]
    mulss  xmm13,xmm7
    addss  xmm13,DWORD PTR [rsp+0x38]
    movups xmm6,xmm0
    call   QWORD PTR [rip+0x121bf1]  # nativeInit
    movd   ecx,xmm13
    call   QWORD PTR [rip+0x121bde]  # nativePush64
    movd   ecx,xmm6
    call   QWORD PTR [rip+0x121bd4]  # nativePush64
    mov    ecx,0x3ad1b717
    call   QWORD PTR [rip+0x121bc9]  # nativePush64
    movd   ecx,xmm15
    call   QWORD PTR [rip+0x121bbe]  # nativePush64
    mov    ecx,0xff
    call   QWORD PTR [rip+0x121bb3]  # nativePush64
    mov    rcx,rdi
    call   QWORD PTR [rip+0x121baa]  # nativePush64
    mov    rcx,rsi
    call   QWORD PTR [rip+0x121ba1]  # nativePush64
    mov    rcx,rbx
    call   QWORD PTR [rip+0x121b98]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x121b90]  # nativePush64
    call   QWORD PTR [rip+0x121b82]  # nativeCall
    cmp    r14d,0x1
    je L5080
    mov    r14d,0x1
    jmp L4f3c
    nop
L5080:
    cmp    r12d,0x1
    je L4d83
    mov    r12d,0x1
    jmp L4f1b
    nop    DWORD PTR [rax]
L5098:
    movss  xmm7,DWORD PTR [rip+0xed078]  # loadConfig
    movups xmm13,xmm9
    movss  xmm10,DWORD PTR [rip+0xed0af]  # loadConfig
    movups xmm11,xmm9
    movss  xmm12,DWORD PTR [rip+0xed016]  # loadConfig
    mulss  xmm10,xmm9
    mulss  xmm13,xmm7
    mulss  xmm11,xmm12
    mulss  xmm11,DWORD PTR [rip+0xed066]  # loadConfig
    movups xmm0,xmm10
    movd   r13d,xmm10
    mulss  xmm0,xmm7
    subss  xmm13,xmm0
    movss  DWORD PTR [rsp+0x2c],xmm13
    jmp L4f0b

# RVA 0050f0  reticleScreenPos(int, float&, float&) [clone .isra.0]
reticleScreenPos_50f0:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x30
    movups XMMWORD PTR [rsp+0x20],xmm6
    movsxd rax,DWORD PTR [rip+0x120dc5]  # C+0x528
    mov    rbx,rdx
    lea    edx,[rax-0x1]
    mov    rsi,rcx
    cmp    edx,0xfe
    ja L5121
    lea    rdx,[rip+0x120525]  # g_keyPressedEdge
    cmp    BYTE PTR [rdx+rax*1],0x0
    jne L5160
L5121:
    cmp    BYTE PTR [rip+0x120d99],0x0  # C+0x521
    jne L5181
L512a:
    movss  xmm0,DWORD PTR [rip+0xecfe6]  # loadConfig
    movss  DWORD PTR [rsi],xmm0
    movss  DWORD PTR [rbx],xmm0
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movss  DWORD PTR [rip+0xe0ecd],xmm0  # g_retX
    movss  DWORD PTR [rip+0xe0ec1],xmm0  # g_retY
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L5160:
    movss  xmm0,DWORD PTR [rip+0xecfb0]  # loadConfig
    cmp    BYTE PTR [rip+0x120d52],0x0  # C+0x521
    movss  DWORD PTR [rip+0xe0e9d],xmm0  # g_retX
    movss  DWORD PTR [rip+0xe0e91],xmm0  # g_retY
    je L512a
L5181:
    movabs rcx,0xf3a21bcd95725a4a
    call   QWORD PTR [rip+0x121a6f]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x121a5f]  # nativePush64
    mov    ecx,0x19
    call   QWORD PTR [rip+0x121a54]  # nativePush64
    call   QWORD PTR [rip+0x121a46]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L53e8
    cmp    BYTE PTR [rip+0x120285],0x0  # g_laserActive
    mov    rax,QWORD PTR [rip+0x121a3e]  # nativeInit
    je L53b8
L51c8:
    movabs rdi,0x11e65974a982637c
L51d2:
    mov    rcx,rdi
    call   rax
    xor    ecx,ecx
    call   QWORD PTR [rip+0x121a19]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x121a0e]  # nativePush64
    call   QWORD PTR [rip+0x121a00]  # nativeCall
    mov    rcx,rdi
    movss  xmm6,DWORD PTR [rax]
    call   QWORD PTR [rip+0x121a03]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1219f3]  # nativePush64
    mov    ecx,0x2
    call   QWORD PTR [rip+0x1219e8]  # nativePush64
    call   QWORD PTR [rip+0x1219da]  # nativeCall
    movss  xmm3,DWORD PTR [rip+0xecf5a]  # loadConfig
    movss  xmm1,DWORD PTR [rip+0xececa]  # loadConfig
    movups xmm2,xmm6
    movss  xmm0,DWORD PTR [rax]
    andps  xmm2,xmm1
    movabs rcx,0x15c40837039ffaf7
    cmpnltss xmm2,xmm3
    andps  xmm1,xmm0
    cmpnltss xmm1,xmm3
    andps  xmm6,xmm2
    movss  xmm2,DWORD PTR [rip+0xecf2a]  # loadConfig
    andps  xmm0,xmm1
    movss  xmm1,DWORD PTR [rip+0x12001f]  # reticleScreenPos
    subss  xmm6,xmm1
    mulss  xmm6,xmm2
    addss  xmm6,xmm1
    movss  xmm1,DWORD PTR [rip+0x120007]  # reticleScreenPos
    subss  xmm0,xmm1
    movss  DWORD PTR [rip+0x11ffff],xmm6  # reticleScreenPos
    mulss  xmm0,xmm2
    addss  xmm0,xmm1
    movss  DWORD PTR [rip+0x11ffeb],xmm0  # reticleScreenPos
    call   QWORD PTR [rip+0x12196d]  # nativeInit
    call   QWORD PTR [rip+0x121957]  # nativeCall
    pxor   xmm0,xmm0
    movss  xmm1,DWORD PTR [rax]
    comiss xmm0,xmm1
    jae L52af
    comiss xmm1,DWORD PTR [rip+0xeced3]  # loadConfig
    jbe L52b7
L52af:
    movss  xmm1,DWORD PTR [rip+0xeceb5]  # loadConfig
L52b7:
    movss  xmm0,DWORD PTR [rip+0xecec5]  # loadConfig
    mulss  xmm0,DWORD PTR [rip+0x120bfd]  # C+0x524
    movss  xmm2,DWORD PTR [rip+0xecea1]  # loadConfig
    mulss  xmm0,xmm1
    movss  xmm1,DWORD PTR [rip+0x11ffa1]  # reticleScreenPos
    mulss  xmm1,xmm0
    divss  xmm1,DWORD PTR [rip+0xecde9]  # loadConfig
    comiss xmm2,xmm1
    ja L5398
    comiss xmm1,DWORD PTR [rip+0xece71]  # loadConfig
    jbe L5301
    movss  xmm1,DWORD PTR [rip+0xece67]  # loadConfig
L5301:
    mulss  xmm0,DWORD PTR [rip+0x11ff6f]  # reticleScreenPos
    comiss xmm2,xmm0
    ja L53ac
L5312:
    comiss xmm0,DWORD PTR [rip+0xece4f]  # loadConfig
    jbe L5323
    movss  xmm0,DWORD PTR [rip+0xece45]  # loadConfig
L5323:
    addss  xmm1,DWORD PTR [rip+0xe0ce9]  # g_retX
    movss  xmm2,DWORD PTR [rip+0xecdd1]  # loadConfig
    comiss xmm2,xmm1
    ja L5420
    comiss xmm1,DWORD PTR [rip+0xece31]  # loadConfig
    jbe L534d
    movss  xmm1,DWORD PTR [rip+0xece27]  # loadConfig
L534d:
    addss  xmm0,DWORD PTR [rip+0xe0cbb]  # g_retY
    movss  DWORD PTR [rip+0xe0cb7],xmm1  # g_retX
    comiss xmm2,xmm0
    ja L5418
    comiss xmm0,DWORD PTR [rip+0xece07]  # loadConfig
    jbe L5377
    movss  xmm0,DWORD PTR [rip+0xecdfd]  # loadConfig
L5377:
    movss  DWORD PTR [rsi],xmm1
    movss  DWORD PTR [rbx],xmm0
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movss  DWORD PTR [rip+0xe0c84],xmm0  # g_retY
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L5398:
    mulss  xmm0,DWORD PTR [rip+0x11fed8]  # reticleScreenPos
    movups xmm1,xmm2
    comiss xmm2,xmm0
    jbe L5312
L53ac:
    movups xmm0,xmm2
    jmp L5323
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L53b8:
    cmp    BYTE PTR [rip+0x12013d],0x0  # g_freezeActive
    jne L51c8
    cmp    BYTE PTR [rip+0x12012c],0x0  # g_gustActive
    movabs rdi,0xec3c9b8d5327b563
    jne L51c8
    jmp L51d2
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L53e8:
    movss  xmm0,DWORD PTR [rip+0xecd28]  # loadConfig
    movss  DWORD PTR [rsi],xmm0
    movss  DWORD PTR [rbx],xmm0
    movups xmm6,XMMWORD PTR [rsp+0x20]
    movss  DWORD PTR [rip+0xe0c0f],xmm0  # g_retX
    movss  DWORD PTR [rip+0xe0c03],xmm0  # g_retY
    add    rsp,0x30
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    nop    DWORD PTR [rax]
L5418:
    movups xmm0,xmm2
    jmp L5377
L5420:
    movups xmm1,xmm2
    jmp L534d
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]

# RVA 005430  muzzleOf(int)
muzzleOf_5430:
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    mov    ebx,edx
    mov    rsi,rcx
    movabs rcx,0x3b390a939af0b5fc
    call   QWORD PTR [rip+0x1217b4]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x1217a3]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12179b]  # nativePush64
    call   QWORD PTR [rip+0x12178d]  # nativeCall
    mov    edi,DWORD PTR [rax]
    test   edi,edi
    je L548e
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0x121787]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x121776]  # nativePush64
    call   QWORD PTR [rip+0x121768]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    jne L54f0
L548e:
    movabs rcx,0x17c07fc640e86b4e
    call   QWORD PTR [rip+0x121762]  # nativeInit
    mov    rcx,rbx
    call   QWORD PTR [rip+0x121751]  # nativePush64
    mov    ecx,0xdead
    call   QWORD PTR [rip+0x121746]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12173e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x121736]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x12172e]  # nativePush64
    call   QWORD PTR [rip+0x121720]  # nativeCall
    movdqu xmm0,XMMWORD PTR [rax]
    movups XMMWORD PTR [rsi],xmm0
    mov    rax,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsi+0x10],rax
L54df:
    mov    rax,rsi
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    ret
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L54f0:
    movabs rcx,0xfb71170b7e76acba
    call   QWORD PTR [rip+0x121700]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x1216ef]  # nativePush64
    lea    rcx,[rip+0xe2b8d]  # __data_end__+0x9d
    call   QWORD PTR [rip+0x1216e2]  # nativePush64
    call   QWORD PTR [rip+0x1216d4]  # nativeCall
    mov    ebx,DWORD PTR [rax]
    test   ebx,ebx
    js L5560
    movabs rcx,0x44a8fcb8ed227738
    call   QWORD PTR [rip+0x1216ce]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x1216bd]  # nativePush64
    movsxd rcx,ebx
    call   QWORD PTR [rip+0x1216b4]  # nativePush64
    call   QWORD PTR [rip+0x1216a6]  # nativeCall
    movdqu xmm1,XMMWORD PTR [rax]
    movups XMMWORD PTR [rsi],xmm1
    mov    rax,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsi+0x10],rax
    jmp L54df
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L5560:
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0x121690]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x12167f]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0x121674]  # nativePush64
    call   QWORD PTR [rip+0x121666]  # nativeCall
    movdqu xmm2,XMMWORD PTR [rax]
    movups XMMWORD PTR [rsi],xmm2
    mov    rax,QWORD PTR [rax+0x10]
    mov    QWORD PTR [rsi+0x10],rax
    jmp L54df
    xchg   ax,ax

# RVA 0055a0  loadConfig()::{lambda(char const*, char const*, char const*)#1}::operator()(char const*, char const*, char const*) const [clone .isra.0]
loadConfig_55a0:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0xb8
    mov    rbx,QWORD PTR [rsp+0x120]
    lea    rbp,[rsp+0xa0]
    mov    rsi,rcx
    mov    rdi,r8
    mov    r15,r9
    mov    QWORD PTR [rsp+0x108],rdx
    lea    r14,[rsp+0x90]
    mov    QWORD PTR [rsp+0x90],rbp
    test   rbx,rbx
    je L58f7
    mov    rcx,rbx
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x70],rax
    mov    r12,rax
    cmp    rax,0xf
    ja L57e0
    cmp    rax,0x1
    jne L5760
    movzx  eax,BYTE PTR [rbx]
    lea    r12,[rsp+0x80]
    mov    QWORD PTR [rsp+0x98],0x1
    mov    BYTE PTR [rsp+0xa1],0x0
    mov    BYTE PTR [rsp+0xa0],al
    lea    rax,[rsp+0x70]
    mov    QWORD PTR [rsp+0x70],r12
    mov    QWORD PTR [rsp+0x38],rax
L5646:
    mov    rcx,r15
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x50],rax
    mov    rbx,rax
    cmp    rax,0xf
    ja L5850
    mov    rcx,QWORD PTR [rsp+0x70]
    cmp    rax,0x1
    je L57a0
    test   rax,rax
    jne L58f0
    lea    r15,[rsp+0x60]
    lea    r13,[rsp+0x50]
    mov    QWORD PTR [rsp+0x78],0x0
    mov    BYTE PTR [rcx],0x0
    mov    QWORD PTR [rsp+0x50],r15
L5693:
    mov    rcx,rdi
    call start_of_game+249192  # strlen
    mov    QWORD PTR [rsp+0x48],rax
    mov    rbx,rax
    mov    rdx,rax
    cmp    rax,0xf
    ja L58b0
    mov    rcx,QWORD PTR [rsp+0x50]
    cmp    rax,0x1
    jne L57d0
    movzx  eax,BYTE PTR [rdi]
    mov    BYTE PTR [rcx],al
    mov    rdx,QWORD PTR [rsp+0x48]
    mov    rcx,QWORD PTR [rsp+0x50]
L56ce:
    mov    QWORD PTR [rsp+0x58],rdx
    mov    r9,QWORD PTR [rsp+0x38]
    mov    r8,r13
    mov    BYTE PTR [rcx+rdx*1],0x0
    mov    rdx,QWORD PTR [rsp+0x108]
    mov    rcx,rsi
    mov    QWORD PTR [rsp+0x20],r14
    call start_of_game+282224  # Ini::getS
    mov    rcx,QWORD PTR [rsp+0x50]
    cmp    rcx,r15
    je L570c
    mov    rax,QWORD PTR [rsp+0x60]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L570c:
    mov    rcx,QWORD PTR [rsp+0x70]
    cmp    rcx,r12
    je L5727
    mov    rax,QWORD PTR [rsp+0x80]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5727:
    mov    rcx,QWORD PTR [rsp+0x90]
    cmp    rcx,rbp
    je L5745
    mov    rax,QWORD PTR [rsp+0xa0]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5745:
    mov    rax,rsi
    add    rsp,0xb8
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
L5760:
    test   rax,rax
    jne L5903
    lea    r12,[rsp+0x80]
    lea    rax,[rsp+0x70]
    mov    QWORD PTR [rsp+0x98],0x0
    mov    BYTE PTR [rsp+0xa0],0x0
    mov    QWORD PTR [rsp+0x70],r12
    mov    QWORD PTR [rsp+0x38],rax
    jmp L5646
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L57a0:
    movzx  eax,BYTE PTR [r15]
    lea    r15,[rsp+0x60]
    lea    r13,[rsp+0x50]
    mov    BYTE PTR [rcx],al
    mov    rax,QWORD PTR [rsp+0x50]
    mov    rdx,QWORD PTR [rsp+0x70]
    mov    QWORD PTR [rsp+0x78],rax
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    QWORD PTR [rsp+0x50],r15
    jmp L5693
    nop    DWORD PTR [rax]
L57d0:
    test   rax,rax
    je L56ce
    jmp L58d2
    xchg   ax,ax
L57e0:
    lea    rax,[rsp+0x70]
    mov    rcx,r14
    xor    r8d,r8d
    mov    rdx,rax
    mov    QWORD PTR [rsp+0x38],rax
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x90],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x70]
    mov    QWORD PTR [rsp+0xa0],rax
L5810:
    mov    r8,r12
    mov    rdx,rbx
    lea    r12,[rsp+0x80]
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x70]
    mov    rdx,QWORD PTR [rsp+0x90]
    mov    QWORD PTR [rsp+0x98],rax
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    QWORD PTR [rsp+0x70],r12
    jmp L5646
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L5850:
    lea    r13,[rsp+0x50]
    mov    rcx,QWORD PTR [rsp+0x38]
    xor    r8d,r8d
    mov    rdx,r13
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x70],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x50]
    mov    QWORD PTR [rsp+0x80],rax
L587a:
    mov    rdx,r15
    mov    r8,rbx
    lea    r15,[rsp+0x60]
    call start_of_game+249088  # memcpy
    mov    rax,QWORD PTR [rsp+0x50]
    mov    rdx,QWORD PTR [rsp+0x70]
    mov    QWORD PTR [rsp+0x78],rax
    mov    BYTE PTR [rdx+rax*1],0x0
    mov    QWORD PTR [rsp+0x50],r15
    jmp L5693
    .byte 0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L58b0:
    lea    rdx,[rsp+0x48]
    xor    r8d,r8d
    mov    rcx,r13
    call start_of_game+842080  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    QWORD PTR [rsp+0x50],rax
    mov    rcx,rax
    mov    rax,QWORD PTR [rsp+0x48]
    mov    QWORD PTR [rsp+0x60],rax
L58d2:
    mov    rdx,rdi
    mov    r8,rbx
    call start_of_game+249088  # memcpy
    mov    rdx,QWORD PTR [rsp+0x48]
    mov    rcx,QWORD PTR [rsp+0x50]
    jmp L56ce
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L58f0:
    lea    r13,[rsp+0x50]
    jmp L587a
L58f7:
    lea    rcx,[rip+0xe2702]  # __data_end__
    call start_of_game+933584  # std::__throw_logic_error
L5903:
    lea    rax,[rsp+0x70]
    mov    rcx,rbp
    mov    QWORD PTR [rsp+0x38],rax
    jmp L5810
    mov    rcx,r13
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L5920:
    mov    rcx,QWORD PTR [rsp+0x38]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L592a:
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    mov    rbx,rax
    jmp L592a
    mov    rbx,rax
    jmp L5920
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    nop

# RVA 005950  std::vector<Cfg::Pair, std::allocator<Cfg::Pair> >::operator=(std::vector<Cfg::Pair, std::allocator<Cfg::Pair> > const&) [clone .isra.0]
L5950:
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x20
    mov    rdi,rcx
    mov    r14,rdx
    cmp    rdx,rcx
    je L5a6d
    mov    rbp,QWORD PTR [rdx+0x8]
    mov    rsi,QWORD PTR [rdx]
    mov    rbx,QWORD PTR [rcx]
    mov    rax,QWORD PTR [rcx+0x10]
    mov    r12,rbp
    sub    r12,rsi
    sub    rax,rbx
    cmp    rax,r12
    jb L5b60
    mov    r13,QWORD PTR [rcx+0x8]
    mov    rax,r13
    sub    rax,rbx
    cmp    rax,r12
    jb L5a80
    test   r12,r12
    jle L5a09
    movabs rax,0x4ec4ec4ec4ec4ec5
    mov    r14,r12
    mov    rbp,rbx
    sar    r14,0x3
    imul   r14,rax
    nop    DWORD PTR [rax]
L59c0:
    mov    rdx,rsi
    mov    rcx,rbp
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rsi+0x20]
    lea    rcx,[rbp+0x20]
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rsi+0x40]
    lea    rcx,[rbp+0x40]
    add    rsi,0x68
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movzx  eax,BYTE PTR [rsi-0x8]
    add    rbp,0x68
    mov    BYTE PTR [rbp-0x8],al
    sub    r14,0x1
    jne L59c0
    test   r12,r12
    mov    eax,0x68
    cmovg  rax,r12
    add    rbx,rax
L5a09:
    cmp    r13,rbx
    je L5a66
    xchg   ax,ax
L5a10:
    mov    rcx,QWORD PTR [rbx+0x40]
    lea    rax,[rbx+0x50]
    cmp    rcx,rax
    je L5a2a
    mov    rax,QWORD PTR [rbx+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5a2a:
    mov    rcx,QWORD PTR [rbx+0x20]
    lea    rax,[rbx+0x30]
    cmp    rcx,rax
    je L5a44
    mov    rax,QWORD PTR [rbx+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5a44:
    mov    rcx,QWORD PTR [rbx]
    lea    rax,[rbx+0x10]
    cmp    rcx,rax
    je L5a5d
    mov    rax,QWORD PTR [rbx+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5a5d:
    add    rbx,0x68
    cmp    r13,rbx
    jne L5a10
L5a66:
    add    r12,QWORD PTR [rdi]
L5a69:
    mov    QWORD PTR [rdi+0x8],r12
L5a6d:
    add    rsp,0x20
    pop    rbx
    pop    rsi
    pop    rdi
    pop    rbp
    pop    r12
    pop    r13
    pop    r14
    ret
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L5a80:
    test   rax,rax
    jle L5ad5
    nop    DWORD PTR [rax]
L5a88:
    mov    rdx,rsi
    mov    rcx,rbx
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rsi+0x20]
    lea    rcx,[rbx+0x20]
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rdx,[rsi+0x40]
    lea    rcx,[rbx+0x40]
    add    rbx,0x68
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    movzx  eax,BYTE PTR [rsi+0x60]
    add    rsi,0x68
    mov    BYTE PTR [rbx-0x8],al
    cmp    r13,rbx
    jne L5a88
    mov    r13,QWORD PTR [rdi+0x8]
    mov    rbx,QWORD PTR [rdi]
    mov    rbp,QWORD PTR [r14+0x8]
    mov    rsi,QWORD PTR [r14]
    mov    rax,r13
    sub    rax,rbx
L5ad5:
    add    rsi,rax
    mov    r14,r13
    cmp    rsi,rbp
    je L5c88
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L5ae8:
    lea    rax,[r14+0x10]
    mov    r8,QWORD PTR [rsi+0x8]
    mov    rcx,r14
    mov    QWORD PTR [r14],rax
    mov    rdx,QWORD PTR [rsi]
    add    r8,rdx
    call L1d50
    lea    rax,[r14+0x30]
    mov    r8,QWORD PTR [rsi+0x28]
    lea    rbx,[r14+0x20]
    mov    QWORD PTR [r14+0x20],rax
    mov    rdx,QWORD PTR [rsi+0x20]
    mov    rcx,rbx
    add    r8,rdx
    call L1d50
    lea    rax,[r14+0x50]
    mov    r8,QWORD PTR [rsi+0x48]
    lea    rcx,[r14+0x40]
    mov    QWORD PTR [r14+0x40],rax
    mov    rdx,QWORD PTR [rsi+0x40]
    add    r8,rdx
    call L1d50
    movzx  eax,BYTE PTR [rsi+0x60]
    add    rsi,0x68
    add    r14,0x68
    mov    BYTE PTR [r14-0x8],al
    cmp    rsi,rbp
    jne L5ae8
    jmp L5a66
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L5b60:
    movabs rax,0x7ffffffffffffff8
    cmp    rax,r12
    jb L5c90
    mov    rcx,r12
    call start_of_game+927200  # operator new
    mov    r13,rax
    cmp    rbp,rsi
    je L5bf8
    mov    rbx,rax
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L5b90:
    lea    rax,[rbx+0x10]
    mov    r8,QWORD PTR [rsi+0x8]
    mov    rcx,rbx
    mov    QWORD PTR [rbx],rax
    mov    rdx,QWORD PTR [rsi]
    add    r8,rdx
    call L1d50
    lea    rax,[rbx+0x30]
    mov    r8,QWORD PTR [rsi+0x28]
    lea    r14,[rbx+0x20]
    mov    QWORD PTR [rbx+0x20],rax
    mov    rdx,QWORD PTR [rsi+0x20]
    mov    rcx,r14
    add    r8,rdx
    call L1d50
    lea    rax,[rbx+0x50]
    mov    r8,QWORD PTR [rsi+0x48]
    lea    rcx,[rbx+0x40]
    mov    QWORD PTR [rbx+0x40],rax
    mov    rdx,QWORD PTR [rsi+0x40]
    add    r8,rdx
    call L1d50
    movzx  eax,BYTE PTR [rsi+0x60]
    add    rsi,0x68
    add    rbx,0x68
    mov    BYTE PTR [rbx-0x8],al
    cmp    rbp,rsi
    jne L5b90
L5bf8:
    mov    rsi,QWORD PTR [rdi+0x8]
    mov    rbx,QWORD PTR [rdi]
    cmp    rsi,rbx
    je L5c61
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L5c08:
    mov    rcx,QWORD PTR [rbx+0x40]
    lea    rax,[rbx+0x50]
    cmp    rcx,rax
    je L5c22
    mov    rax,QWORD PTR [rbx+0x50]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5c22:
    mov    rcx,QWORD PTR [rbx+0x20]
    lea    rax,[rbx+0x30]
    cmp    rcx,rax
    je L5c3c
    mov    rax,QWORD PTR [rbx+0x30]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5c3c:
    mov    rcx,QWORD PTR [rbx]
    lea    rax,[rbx+0x10]
    cmp    rcx,rax
    je L5c55
    mov    rax,QWORD PTR [rbx+0x10]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L5c55:
    add    rbx,0x68
    cmp    rsi,rbx
    jne L5c08
    mov    rbx,QWORD PTR [rdi]
L5c61:
    test   rbx,rbx
    je L5c75
    mov    rdx,QWORD PTR [rdi+0x10]
    mov    rcx,rbx
    sub    rdx,rbx
    call start_of_game+927136  # operator delete
L5c75:
    add    r12,r13
    mov    QWORD PTR [rdi],r13
    mov    QWORD PTR [rdi+0x10],r12
    jmp L5a69
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L5c88:
    add    r12,rbx
    jmp L5a69
L5c90:
    call start_of_game+933392  # std::__throw_bad_array_new_length
    mov    rsi,rax
L5c98:
    mov    rcx,rbx
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
L5ca3:
    call start_of_game+927536  # __cxa_begin_catch
    mov    rsi,r13
L5cab:
    cmp    rbx,rsi
    je L5d1d
    mov    rcx,rsi
    add    rsi,0x68
    call start_of_game+258240  # Cfg::Pair::~Pair
    jmp L5cab
    mov    rcx,rax
    jmp L5ca3
    mov    rcx,r14
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L5c98
    mov    rcx,rbx
    mov    rsi,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L5cdb:
    mov    rcx,r14
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
L5ce6:
    call start_of_game+927536  # __cxa_begin_catch
L5ceb:
    cmp    r13,r14
    je L5d08
    mov    rcx,r13
    add    r13,0x68
    call start_of_game+258240  # Cfg::Pair::~Pair
    jmp L5ceb
    mov    rcx,rax
    jmp L5ce6
    mov    rsi,rax
    jmp L5cdb
L5d08:
    call start_of_game+929520  # __cxa_rethrow
    mov    rbx,rax
    call start_of_game+928016  # __cxa_end_catch
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
L5d1d:
    call start_of_game+929520  # __cxa_rethrow
    mov    rbx,rax
    call start_of_game+928016  # __cxa_end_catch
    mov    rcx,rbx
    call start_of_game+927536  # __cxa_begin_catch
    mov    rdx,r12
    mov    rcx,r13
    call start_of_game+927136  # operator delete
    call start_of_game+929520  # __cxa_rethrow
    mov    rbx,rax
    call start_of_game+928016  # __cxa_end_catch
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    nop
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    xchg   ax,ax
