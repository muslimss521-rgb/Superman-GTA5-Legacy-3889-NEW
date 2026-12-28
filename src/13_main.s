
# RVA 026070  tick()
tick_26070:
    push   r15
    push   r14
    push   r13
    push   r12
    push   rbp
    push   rdi
    push   rsi
    push   rbx
    sub    rsp,0x288
    movups XMMWORD PTR [rsp+0x1e0],xmm6
    movups XMMWORD PTR [rsp+0x1f0],xmm7
    movups XMMWORD PTR [rsp+0x200],xmm8
    movups XMMWORD PTR [rsp+0x210],xmm9
    movups XMMWORD PTR [rsp+0x220],xmm10
    movups XMMWORD PTR [rsp+0x230],xmm11
    movups XMMWORD PTR [rsp+0x240],xmm12
    movups XMMWORD PTR [rsp+0x250],xmm13
    movups XMMWORD PTR [rsp+0x260],xmm14
    movups XMMWORD PTR [rsp+0x270],xmm15
    movabs rcx,0xd80958fc74e988a6
    call   QWORD PTR [rip+0x100b15]  # nativeInit
    call   QWORD PTR [rip+0x100aff]  # nativeCall
    movabs rcx,0x4f8644af03d0e0d6
    mov    ebx,DWORD PTR [rax]
    call   QWORD PTR [rip+0x100afd]  # nativeInit
    call   QWORD PTR [rip+0x100ae7]  # nativeCall
    movabs rcx,0x15c40837039ffaf7
    mov    esi,DWORD PTR [rax]
    call   QWORD PTR [rip+0x100ae5]  # nativeInit
    call   QWORD PTR [rip+0x100acf]  # nativeCall
    pxor   xmm0,xmm0
    movss  xmm6,DWORD PTR [rax]
    comiss xmm0,xmm6
    jae L26368
    comiss xmm6,DWORD PTR [rip+0xcc047]  # loadConfig
    ja L26368
L2613f:
    movsxd rax,DWORD PTR [rip+0xff85a]  # C
    lea    edx,[rax-0x1]
    cmp    edx,0xfe
    ja L26162
    lea    rdi,[rip+0xff4e8]  # g_keyPressedEdge
    cmp    BYTE PTR [rdi+rax*1],0x0
    jne L26ce0
L26162:
    movzx  r15d,BYTE PTR [rip+0xff3c2]  # g_enabled
    test   r15b,r15b
    je L262d1
    mov    edx,DWORD PTR [rip+0xff8e7]  # C+0xc0
    mov    ecx,DWORD PTR [rip+0xff88d]  # C+0x6c
    call actJust_2f60
    test   al,al
    jne L26388
L2618c:
    xor    edi,edi
    lea    rbp,[rip+0xff84f]  # C+0x44
    lea    r12,[rip+0xff4a4]  # g_keyPressedEdge
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L261a0:
    movsxd rax,DWORD PTR [rbp+rdi*4+0x0]
    lea    edx,[rax-0x1]
    cmp    edx,0xfe
    ja L261bb
    cmp    BYTE PTR [r12+rax*1],0x0
    jne L26378
L261bb:
    add    rdi,0x1
    cmp    rdi,0x5
    jne L261a0
    mov    edx,DWORD PTR [rip+0xff881]  # C+0xac
    mov    ecx,DWORD PTR [rip+0xff827]  # C+0x58
    call actJust_2f60
    test   al,al
    jne L26400
L261de:
    movabs rcx,0x5f9532f3b5cc2551
    mov    edi,ebx
    call   QWORD PTR [rip+0x100a10]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0x1009ff]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1009f7]  # nativePush64
    call   QWORD PTR [rip+0x1009e9]  # nativeCall
    mov    ebp,DWORD PTR [rax]
    test   ebp,ebp
    jne L262d1
    movabs rcx,0x49c32d60007afa47
    call   QWORD PTR [rip+0x1009df]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x1009cf]  # nativePush64
    call   QWORD PTR [rip+0x1009c1]  # nativeCall
    mov    r11d,DWORD PTR [rax]
    test   r11d,r11d
    je L262d1
    cmp    BYTE PTR [rip+0xff827],0x0  # C+0xc9
    jne L26e00
L26248:
    cmp    BYTE PTR [rip+0xff81b],0x0  # C+0xca
    jne L26de0
L26255:
    cmp    BYTE PTR [rip+0xff810],0x0  # C+0xcc
    jne L26db8
L26262:
    cmp    BYTE PTR [rip+0xff802],0x0  # C+0xcb
    jne L26d70
L2626f:
    movabs rcx,0x997abd671d25ca0b
    xor    r8d,r8d
    mov    edx,ebx
    call start_of_game+250240  # bool invoke<bool, int, bool>
    mov    r14d,eax
    test   al,al
    jne L26296
    mov    r10d,DWORD PTR [rip+0xff297]  # g_flight
    test   r10d,r10d
    jne L262a8
L26296:
    pxor   xmm2,xmm2
    xor    edx,edx
    lea    rcx,[rip+0xcb51b]  # __data_end__+0x97be
    call sfxLoop_17430
L262a8:
    mov    ecx,ebx
    call tickApproach_1bd00
    mov    r9d,DWORD PTR [rip+0xff1be]  # g_approach
    test   r9d,r9d
    je L26430
L262bf:
    cmp    BYTE PTR [rip+0xff9fb],0x0  # C+0x321
    jne L26418
    call drawHud_138d0
L262d1:
    lea    rdx,[rip+0xff368]  # g_keyPressedEdge
    xor    eax,eax
    mov    ecx,0x20
    mov    rdi,rdx
    lea    rdx,[rip+0xff257]  # g_keyReleasedEdge
    rep stos QWORD PTR es:[rdi],rax
    mov    rdi,rdx
    mov    ecx,0x20
    rep stos QWORD PTR es:[rdi],rax
    movups xmm6,XMMWORD PTR [rsp+0x1e0]
    movups xmm7,XMMWORD PTR [rsp+0x1f0]
    movups xmm8,XMMWORD PTR [rsp+0x200]
    movups xmm9,XMMWORD PTR [rsp+0x210]
    movups xmm10,XMMWORD PTR [rsp+0x220]
    movups xmm11,XMMWORD PTR [rsp+0x230]
    movups xmm12,XMMWORD PTR [rsp+0x240]
    movups xmm13,XMMWORD PTR [rsp+0x250]
    movups xmm14,XMMWORD PTR [rsp+0x260]
    movups xmm15,XMMWORD PTR [rsp+0x270]
    add    rsp,0x288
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
L26368:
    movss  xmm6,DWORD PTR [rip+0xcbdfc]  # loadConfig
    jmp L2613f
    nop    DWORD PTR [rax]
L26378:
    mov    ecx,edi
    call setLaser_49e0
    jmp L261bb
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L26388:
    xor    BYTE PTR [rip+0xbfc91],0x1  # g_combatMode
    jne L263a5
    mov    DWORD PTR [rip+0xff139],0x0  # g_target
    mov    DWORD PTR [rip+0xff0d3],0x0  # g_candidate
L263a5:
    mov    DWORD PTR [rsp+0x20],0x1
    lea    r9,[rip+0xc1ca0]  # __data_end__+0x54
    movabs rcx,0x67c540aa08e4a6f5
    lea    r8,[rip+0xc1c83]  # __data_end__+0x48
    mov    edx,0xffffffff
    call start_of_game+251488  # void invoke<void, int, char const*, char const*, bool>
    cmp    BYTE PTR [rip+0xbfc4a],0x0  # g_combatMode
    lea    rcx,[rip+0xcb9cb]  # __data_end__+0x9da8
    lea    rax,[rip+0xcb9ac]  # __data_end__+0x9d90
    cmovne rcx,rax
    cmp    BYTE PTR [rip+0xff67f],0x0  # C+0xce
    je L2618c
    call notify_2670
    jmp L2618c
    nop
L26400:
    mov    eax,DWORD PTR [rip+0xff03e]  # g_laser
    lea    ecx,[rax+0x1]
    call setLaser_49e0
    jmp L261de
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L26418:
    mov    ecx,ebx
    call tickDeflection_1e1e0
    call drawHud_138d0
    jmp L262d1
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L26430:
    movzx  edx,r14b
    mov    ecx,ebx
    call tickCombat_1c3c0
    cmp    BYTE PTR [rip+0xff07e],0x0  # g_inTakedown
    jne L262bf
    movzx  ebp,BYTE PTR [rip+0xfefb9]  # g_piledrive
    test   bpl,bpl
    jne L26fb0
    mov    edx,DWORD PTR [rip+0xff5b2]  # C+0x70
    mov    ecx,DWORD PTR [rip+0xff540]  # C+0x4
    test   r14b,r14b
    jne L26d48
    mov    r8d,DWORD PTR [rip+0xff0b4]  # g_flight
    test   r8d,r8d
    jne L26fbc
    call actDown_2ef0
    mov    ebp,r15d
    mov    r12d,eax
L26488:
    xor    edx,edx
    mov    r9d,0x1
    mov    r8d,0x16
    movabs rcx,0xfe99b66d079cf6bc
    call start_of_game+252720  # void invoke<void, int, int, bool>
    mov    edx,DWORD PTR [rip+0xff07d]  # g_flight
    test   edx,edx
    jne L270e1
    mov    eax,DWORD PTR [rip+0xff04f]  # g_flyKeyDownAt
    test   r12b,r12b
    jne L27bbc
    test   eax,eax
    jne L27db8
L264ca:
    mov    BYTE PTR [rip+0xff034],0x0  # g_flyKeyHandled
L264d1:
    pxor   xmm2,xmm2
    xor    edx,edx
    lea    rcx,[rip+0xcb2e0]  # __data_end__+0x97be
    mov    DWORD PTR [rip+0xfed98],0x0  # g_hudSpeed
    call sfxLoop_17430
L264ed:
    movabs rcx,0x886e37ec497200b6
    mov    edx,ebx
    call start_of_game+250112  # bool invoke<bool, int>
    mov    r12d,eax
    test   al,al
    je L26518
    mov    eax,DWORD PTR [rip+0xff01d]  # g_flight
    test   eax,eax
    setne  r12b
    or     r12d,r14d
    xor    r12d,0x1
L26518:
    lea    rcx,[rsp+0xc0]
    mov    r8d,ebx
    movabs rdx,0x4805d2b1d8cf94a9
    call start_of_game+249808  # Vector3 invoke<Vector3, int>
    cmp    BYTE PTR [rip+0xfed8f],0x1  # g_wasInAir
    jne L26544
    test   r12b,r12b
    je L26fc9
L26544:
    movss  xmm7,DWORD PTR [rsp+0xd0]
    mov    BYTE PTR [rip+0xfed74],r12b  # g_wasInAir
    movss  DWORD PTR [rip+0xfed70],xmm7  # g_lastZVel
    test   bpl,bpl
    jne L26e82
L26565:
    cmp    BYTE PTR [rip+0xfef8e],0x0  # g_bulletTime
    je L26e20
    cmp    BYTE PTR [rip+0xff7f0],0x0  # C+0x3c9
    je L26e20
    test   r14b,r14b
    jne L271e9
    mov    ebp,DWORD PTR [rip+0xfef9a]  # g_flight
    test   ebp,ebp
    je L280a4
    cmp    BYTE PTR [rip+0xfef5e],0x0  # g_speedActive
    jne L27f88
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L265a8:
    mov    esi,DWORD PTR [rip+0xfed2e]  # g_pending
    test   esi,esi
    je L26668
    mov    rbp,QWORD PTR [rip+0x104e53]  # __imp_GetTickCount
    call   rbp
    cmp    eax,DWORD PTR [rip+0xfed13]  # g_pendingAt
    jb L26668
    mov    eax,DWORD PTR [rip+0xfed0b]  # g_pending
    mov    esi,DWORD PTR [rip+0xfecfd]  # g_pendingEnt
    mov    DWORD PTR [rip+0xfecfb],0x0  # g_pending
    mov    DWORD PTR [rip+0xfece9],0x0  # g_pendingEnt
    cmp    eax,0x3
    je L27e3f
    ja L27cb1
    cmp    eax,0x1
    je L27e33
    cmp    eax,0x2
    jne L26668
    movss  xmm1,DWORD PTR [rip+0xcba9c]  # loadConfig
    lea    rcx,[rip+0xcb7e2]  # __data_end__+0x9df9
    call sfx_1b0b0
    mov    eax,DWORD PTR [rip+0xff576]  # C+0x1f8
    mov    ecx,ebx
    movss  xmm0,DWORD PTR [rip+0xff570]  # C+0x1fc
    mov    DWORD PTR [rsp+0x30],0x0
    movss  xmm3,DWORD PTR [rip+0xff558]  # C+0x1f4
    mov    DWORD PTR [rsp+0x20],eax
    movss  xmm2,DWORD PTR [rip+0xff548]  # C+0x1f0
    movss  xmm1,DWORD PTR [rip+0xff53c]  # C+0x1ec
    movss  DWORD PTR [rsp+0x28],xmm0
    call shockwave_1ffd0
    call   rbp
    mov    DWORD PTR [rip+0xfee81],eax  # g_lastLandShock
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L26668:
    mov    edx,DWORD PTR [rip+0xff3ae]  # C+0x7c
    mov    ecx,DWORD PTR [rip+0xff33c]  # C+0x10
    call actDown_2ef0
    xor    edx,edx
    test   al,al
    je L26697
    cmp    BYTE PTR [rip+0xfee0a],0x0  # g_inHit
    jne L26697
    mov    r8d,DWORD PTR [rip+0xfec4d]  # g_pending
    xor    edx,edx
    test   r8d,r8d
    sete   dl
L26697:
    mov    ecx,ebx
    call tickLaser_21b40
    mov    edx,DWORD PTR [rip+0xff37c]  # C+0x80
    mov    ecx,DWORD PTR [rip+0xff30a]  # C+0x14
    call actDown_2ef0
    xor    edx,edx
    test   al,al
    je L266cb
    cmp    BYTE PTR [rip+0xfed84],0x0  # g_laserActive
    jne L266cb
    movzx  edx,BYTE PTR [rip+0xfedcb]  # g_inHit
    xor    edx,0x1
    movzx  edx,dl
L266cb:
    mov    ecx,ebx
    call tickFreeze_19a10
    mov    ecx,ebx
    call tickStrength_1f580
    mov    ecx,ebx
    call tickLift_14940
    cmp    BYTE PTR [rip+0xfedd9],0x0  # g_inTakedown
    jne L26760
    cmp    BYTE PTR [rip+0xfeda0],0x0  # g_inHit
    jne L26760
    mov    eax,DWORD PTR [rip+0xfebe4]  # g_pending
    or     eax,DWORD PTR [rip+0xfee2a]  # g_flight
    jne L26760
    mov    edx,DWORD PTR [rip+0xff32a]  # C+0x90
    mov    ecx,DWORD PTR [rip+0xff2bc]  # C+0x28
    call actJust_2f60
    test   al,al
    je L26760
    lea    rsi,[rip+0xcaf7c]  # __data_end__+0x9698
    lea    rdx,[rip+0xcb714]  # __data_end__+0x9e37
    mov    rcx,rsi
    call cdBlocked_13800
    test   al,al
    jne L26760
    mov    edx,DWORD PTR [rip+0x10007f]  # C+0xe14
    mov    rcx,rsi
    call cdStart_14420
    xor    r9d,r9d
    mov    r8d,0x1
    mov    ecx,ebx
    mov    DWORD PTR [rsp+0x20],0x578
    lea    rdx,[rip+0x100099]  # C+0xe50
    call oneShot_147f0
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L26760:
    mov    ecx,ebx
    call tickTornado_18370
    mov    ecx,ebx
    call tickGust_18d60
    mov    edx,DWORD PTR [rip+0xff2b4]  # C+0x88
    mov    ecx,DWORD PTR [rip+0xff242]  # C+0x1c
    call actJust_2f60
    test   al,al
    je L26800
    mov    ecx,DWORD PTR [rip+0xfed77]  # g_carried
    movzx  eax,BYTE PTR [rip+0xfed30]  # g_inTakedown
    test   ecx,ecx
    jne L26800
    test   al,al
    jne L26816
    mov    edx,DWORD PTR [rip+0xfed8a]  # g_flight
    test   edx,edx
    je L28026
L267a6:
    movss  xmm0,DWORD PTR [rip+0xcbc4e]  # loadConfig
    pxor   xmm3,xmm3
    mov    edx,ebx
    movabs rcx,0x1c99bb7b6e96d16f
    mulss  xmm0,DWORD PTR [rip+0xff2ba]  # C+0xe0
    movups xmm2,xmm3
    mov    QWORD PTR [rip+0xfed3c],0x0  # g_vel
    mov    QWORD PTR [rip+0xfed39],0x0  # g_vel+0x8
    mov    DWORD PTR [rip+0xfed3b],0x0  # g_vel+0x14
    movss  DWORD PTR [rsp+0x20],xmm0
    movss  DWORD PTR [rip+0xfed29],xmm0  # g_vel+0x10
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L26800:
    cmp    BYTE PTR [rip+0xfecb9],0x0  # g_inTakedown
    jne L26816
    cmp    BYTE PTR [rip+0xfebf8],0x0  # g_piledrive
    je L27257
L26816:
    mov    edx,DWORD PTR [rip+0xff234]  # C+0xb0
    mov    ecx,DWORD PTR [rip+0xff1da]  # C+0x5c
    call actDown_2ef0
    cmp    al,0x1
    jne L26e59
    cmp    BYTE PTR [rip+0xfebd2],0x0  # g_piledrive
    movzx  edx,BYTE PTR [rip+0xfebcd]  # g_telescope
    jne L26e59
    mov    rax,QWORD PTR [rip+0x1003b6]  # nativeInit
    test   dl,dl
    je L270fa
L26852:
    movabs rcx,0x15c40837039ffaf7
    call   rax
    call   QWORD PTR [rip+0x10038c]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0xfff04]  # C+0xdd0
    movss  xmm1,DWORD PTR [rip+0xbf7a4]  # g_zoomFov
    movabs rcx,0x14d6f5678d8f1b37
    mulss  xmm0,DWORD PTR [rax]
    subss  xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0xffede]  # C+0xdcc
    maxss  xmm0,xmm1
    movss  DWORD PTR [rip+0xbf77e],xmm0  # g_zoomFov
    call   QWORD PTR [rip+0x100360]  # nativeInit
    call   QWORD PTR [rip+0x10034a]  # nativeCall
    movabs rcx,0x837765a25378f0bb
    movss  xmm12,DWORD PTR [rax]
    movss  xmm11,DWORD PTR [rax+0x8]
    movss  xmm10,DWORD PTR [rax+0x10]
    call   QWORD PTR [rip+0x100339]  # nativeInit
    mov    ecx,0x2
    call   QWORD PTR [rip+0x100326]  # nativePush64
    call   QWORD PTR [rip+0x100318]  # nativeCall
    mov    esi,DWORD PTR [rip+0xfeb2e]  # g_zoomCam
    movabs rcx,0x4d41783fb745e42e
    movss  xmm7,DWORD PTR [rax+0x10]
    movss  xmm9,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x8]
    call   QWORD PTR [rip+0x100302]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x1002f2]  # nativePush64
    movd   ecx,xmm12
    call   QWORD PTR [rip+0x1002e7]  # nativePush64
    movd   ecx,xmm11
    call   QWORD PTR [rip+0x1002dc]  # nativePush64
    movd   ecx,xmm10
    call   QWORD PTR [rip+0x1002d1]  # nativePush64
    call   QWORD PTR [rip+0x1002c3]  # nativeCall
    mov    esi,DWORD PTR [rip+0xfead9]  # g_zoomCam
    movabs rcx,0x85973643155d0b07
    call   QWORD PTR [rip+0x1002bd]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0x1002ad]  # nativePush64
    movd   ecx,xmm9
    call   QWORD PTR [rip+0x1002a2]  # nativePush64
    movd   ecx,xmm8
    call   QWORD PTR [rip+0x100297]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x10028d]  # nativePush64
    mov    ecx,0x2
    call   QWORD PTR [rip+0x100282]  # nativePush64
    call   QWORD PTR [rip+0x100274]  # nativeCall
    mov    esi,DWORD PTR [rip+0xfea8a]  # g_zoomCam
    movss  xmm7,DWORD PTR [rip+0xbf68e]  # g_zoomFov
    movabs rcx,0xb13c14f66a00d047
    call   QWORD PTR [rip+0x100266]  # nativeInit
    mov    ecx,esi
    movabs rsi,0x3a618a217e5154f0
    call   QWORD PTR [rip+0x10024c]  # nativePush64
    movd   ecx,xmm7
    call   QWORD PTR [rip+0x100242]  # nativePush64
    call   QWORD PTR [rip+0x100234]  # nativeCall
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10023b]  # nativeInit
    mov    ecx,0x3f000000
    call   QWORD PTR [rip+0x100228]  # nativePush64
    mov    ecx,0x3f000000
    call   QWORD PTR [rip+0x10021d]  # nativePush64
    mov    ecx,0x3a9d4952
    call   QWORD PTR [rip+0x100212]  # nativePush64
    mov    ecx,0x3dcccccd
    call   QWORD PTR [rip+0x100207]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1001ff]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1001f7]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1001ef]  # nativePush64
    mov    ecx,0xc8
    call   QWORD PTR [rip+0x1001e4]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x1001dc]  # nativePush64
    call   QWORD PTR [rip+0x1001ce]  # nativeCall
    mov    rcx,rsi
    lea    rsi,[rsp+0x180]
    call   QWORD PTR [rip+0x1001cd]  # nativeInit
    mov    ecx,0x3f000000
    call   QWORD PTR [rip+0x1001ba]  # nativePush64
    mov    ecx,0x3f000000
    call   QWORD PTR [rip+0x1001af]  # nativePush64
    mov    ecx,0x3dcccccd
    call   QWORD PTR [rip+0x1001a4]  # nativePush64
    mov    ecx,0x3b0bbfbc
    call   QWORD PTR [rip+0x100199]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x100191]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x100189]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x100181]  # nativePush64
    mov    ecx,0xc8
    call   QWORD PTR [rip+0x100176]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10016e]  # nativePush64
    call   QWORD PTR [rip+0x100160]  # nativeCall
    movss  xmm1,DWORD PTR [rip+0xcb680]  # loadConfig
    movss  xmm0,DWORD PTR [rip+0xbf578]  # g_zoomFov
    call start_of_game+209728  # fmaxf
    pxor   xmm5,xmm5
    mov    edx,0x40
    mov    rcx,rsi
    movups xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0xcb7d8]  # loadConfig
    lea    r8,[rip+0xcb4a3]  # __data_end__+0x9f66
    divss  xmm0,xmm1
    cvtss2sd xmm5,xmm0
    movq   r9,xmm5
    movupd xmm3,xmm5
    call snprintf_1390
    mov    DWORD PTR [rsp+0x38],0x1
    mov    rcx,rsi
    movss  xmm3,DWORD PTR [rip+0xcb6bc]  # loadConfig
    mov    DWORD PTR [rsp+0x30],0xc8
    movss  xmm2,DWORD PTR [rip+0xcb8fc]  # loadConfig
    mov    DWORD PTR [rsp+0x28],0xff
    movss  xmm1,DWORD PTR [rip+0xcb60c]  # loadConfig
    mov    DWORD PTR [rsp+0x20],0xff
    call drawText_2d50
    mov    ecx,ebx
    call tickHearing_8dc0
    mov    r9d,DWORD PTR [rip+0xfe941]  # g_launchPed
    test   r9d,r9d
    je L26b6a
L26b2c:
    call   QWORD PTR [rip+0x1048de]  # __imp_GetTickCount
    cmp    eax,DWORD PTR [rip+0xfe914]  # g_launchAt
    jb L26b61
    movabs rcx,0x7239b21a38f536ba
    mov    edx,DWORD PTR [rip+0xfe91e]  # g_launchPed
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L27c18
L26b57:
    mov    DWORD PTR [rip+0xfe907],0x0  # g_launchPed
L26b61:
    test   r14b,r14b
    jne L26cc0
L26b6a:
    cmp    BYTE PTR [rip+0xfe94f],0x0  # g_inTakedown
    jne L26cc0
    cmp    BYTE PTR [rip+0xfe912],0x0  # g_inHit
    jne L26cc0
    cmp    BYTE PTR [rip+0xfe87d],0x0  # g_piledrive
    jne L26cc0
    mov    ecx,DWORD PTR [rip+0xfe969]  # g_carried
    test   ecx,ecx
    jne L26cc0
    movabs rsi,0xec3c9b8d5327b563
    mov    rcx,rsi
    call   QWORD PTR [rip+0x10004e]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x10003e]  # nativePush64
    mov    ecx,0x1e
    call   QWORD PTR [rip+0x100033]  # nativePush64
    call   QWORD PTR [rip+0x100025]  # nativeCall
    mov    rcx,rsi
    movss  xmm7,DWORD PTR [rax]
    call   QWORD PTR [rip+0x100028]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0x100018]  # nativePush64
    mov    ecx,0x1f
    call   QWORD PTR [rip+0x10000d]  # nativePush64
    call   QWORD PTR [rip+0xfffff]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0xcb4f7]  # loadConfig
    andps  xmm7,xmm0
    comiss xmm7,DWORD PTR [rip+0xcb6ad]  # loadConfig
    ja L26c19
    movss  xmm1,DWORD PTR [rax]
    andps  xmm0,xmm1
    comiss xmm0,DWORD PTR [rip+0xcb69d]  # loadConfig
    jbe L28160
L26c19:
    cmp    BYTE PTR [rip+0xfe820],0x0  # g_laserActive
    jne L27c8f
    cmp    BYTE PTR [rip+0xfe8cf],0x0  # g_freezeActive
    jne L27c8f
    cmp    BYTE PTR [rip+0xfe8be],0x0  # g_gustActive
    jne L27c8f
    movzx  esi,BYTE PTR [rip+0xfe8b2]  # g_tornadoActive
    call   QWORD PTR [rip+0x1047c3]  # __imp_GetTickCount
    lea    ecx,[rax+0x9c4]
    mov    edx,eax
    mov    eax,esi
    xor    eax,0x1
    and    eax,r15d
    cmp    ecx,DWORD PTR [rip+0xfe66d]  # g_animLockUntil
    jae L26c6b
    mov    DWORD PTR [rip+0xfe665],ecx  # g_animLockUntil
L26c6b:
    test   al,al
    je L26cc0
    cmp    edx,DWORD PTR [rip+0xfe65b]  # g_animLockUntil
    mov    eax,DWORD PTR [rip+0xfe661]  # g_pending
    jb L2800f
    test   eax,eax
    je L283d2
    mov    DWORD PTR [rip+0xfe63d],0x0  # g_animLockUntil
L26c93:
    mov    DWORD PTR [rip+0xfe63f],0x0  # g_pending
    mov    DWORD PTR [rip+0xfe62d],0x0  # g_pendingEnt
L26ca7:
    movabs rcx,0xe1ef3c1216aff2cd
    mov    edx,ebx
    call start_of_game+251440  # void invoke<void, int>
    .byte 0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L26cc0:
    call tickBulletTime_1ded0
    mov    ecx,ebx
    movups xmm1,xmm6
    call tickBullets_24a00
    mov    ecx,ebx
    call tickXray_9580
    jmp L262bf
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L26ce0:
    movzx  ecx,BYTE PTR [rip+0xfe845]  # g_enabled
    xor    ecx,0x1
    movzx  ecx,cl
    call setEnabled_179f0
    movsxd rax,DWORD PTR [rip+0xfeca7]  # C
    lea    edx,[rax-0x1]
    cmp    edx,0xfe
    ja L26162
    cmp    BYTE PTR [rdi+rax*1],0x0
    je L26162
    cmp    BYTE PTR [rip+0xfeac9],0x0  # g_keyDown+0xa2
    je L26162
    call loadConfig_aea0
    cmp    BYTE PTR [rip+0xfed43],0x0  # C+0xce
    je L26162
    lea    rcx,[rip+0xcb098]  # __data_end__+0x9dd0
    call notify_2670
    jmp L26162
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L26d48:
    call actDown_2ef0
    mov    ecx,DWORD PTR [rip+0xfe7d5]  # g_flight
    test   ecx,ecx
    je L264d1
    xor    edx,edx
    mov    ecx,ebx
    call endFlight_17750
    jmp L264ed
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L26d70:
    movabs rcx,0xaa5f02db48d704b9
    xor    edx,edx
    call start_of_game+251440  # void invoke<void, int>
    xor    r8d,r8d
    mov    edx,esi
    xor    r9d,r9d
    movabs rcx,0x39ff19c64ef7da5b
    call start_of_game+252720  # void invoke<void, int, int, bool>
    xor    r8d,r8d
    mov    edx,esi
    movabs rcx,0xe0a7d1e497ffcd6f
    call start_of_game+251824  # void invoke<void, int, bool>
    jmp L2626f
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L26db8:
    movss  xmm2,DWORD PTR [rip+0xcb368]  # loadConfig
    mov    edx,esi
    movabs rcx,0xa352c1b864cafd33
    call start_of_game+251936  # void invoke<void, int, float>
    jmp L26262
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L26de0:
    movabs rcx,0xb128377056a54e2a
    xor    r8d,r8d
    mov    edx,ebx
    call start_of_game+251824  # void invoke<void, int, bool>
    jmp L26255
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L26e00:
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0x239528eacdc3e7de
    call start_of_game+251824  # void invoke<void, int, bool>
    jmp L26248
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L26e20:
    cmp    BYTE PTR [rip+0xfe6d4],0x0  # g_speedActive
    jne L27080
L26e2d:
    test   r14b,r14b
    je L265a8
L26e36:
    xor    edx,edx
    mov    ecx,ebx
    call tickFreeze_19a10
    xor    edx,edx
    mov    ecx,ebx
    call tickLaser_21b40
    mov    edx,DWORD PTR [rip+0xfec02]  # C+0xb0
    mov    ecx,DWORD PTR [rip+0xfeba8]  # C+0x5c
    call actDown_2ef0
L26e59:
    cmp    BYTE PTR [rip+0xfe5aa],0x0  # g_telescope
    jne L27b3d
L26e66:
    mov    ecx,ebx
    call tickHearing_8dc0
    mov    r8d,DWORD PTR [rip+0xfe5f4]  # g_launchPed
    test   r8d,r8d
    je L26b61
    jmp L26b2c
L26e82:
    mov    edx,DWORD PTR [rip+0xfeb90]  # C+0x78
    mov    ecx,DWORD PTR [rip+0xfeb1e]  # C+0xc
    call actDown_2ef0
    test   al,al
    je L26565
    cmp    BYTE PTR [rip+0xfe5ee],0x0  # g_inHit
    mov    eax,DWORD PTR [rip+0xfe658]  # g_carried
    jne L26565
    or     eax,DWORD PTR [rip+0xfe428]  # g_pending
    jne L26565
    movabs rbp,0xec3c9b8d5327b563
    xor    edx,edx
    mov    r8d,0x1e
    mov    rcx,rbp
    call start_of_game+250416  # float invoke<float, int, int>
    movss  xmm8,DWORD PTR [rip+0xcb213]  # loadConfig
    andps  xmm0,xmm8
    comiss xmm0,DWORD PTR [rip+0xcb3e8]  # loadConfig
    ja L26f0b
    xor    edx,edx
    mov    r8d,0x1f
    mov    rcx,rbp
    call start_of_game+250416  # float invoke<float, int, int>
    andps  xmm0,xmm8
    comiss xmm0,DWORD PTR [rip+0xcb3cb]  # loadConfig
    jbe L26565
L26f0b:
    movss  xmm2,DWORD PTR [rip+0xfec95]  # C+0x208
    mov    edx,esi
    movabs rcx,0x6db47aa77fd94e09
    call start_of_game+251936  # void invoke<void, int, float>
    cmp    BYTE PTR [rip+0xfe5cf],0x0  # g_bulletTime
    je L286fe
    cmp    BYTE PTR [rip+0xfee31],0x0  # C+0x3c9
    je L286fe
    movss  xmm0,DWORD PTR [rip+0xcb19a]  # loadConfig
    maxss  xmm0,DWORD PTR [rip+0xfedf2]  # C+0x3a0
    movss  xmm2,DWORD PTR [rip+0xcb156]  # loadConfig
    divss  xmm2,xmm0
    mulss  xmm2,DWORD PTR [rip+0xfee26]  # C+0x3e8
L26f62:
    movabs rcx,0x85bf80fa50a39d1
    addss  xmm2,xmm2
    mov    edx,ebx
    call start_of_game+251936  # void invoke<void, int, float>
    mov    edx,ebx
    movabs rcx,0x886e37ec497200b6
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L28665
L26f90:
    cmp    BYTE PTR [rip+0xfe564],0x0  # g_speedActive
    je L28641
L26f9d:
    mov    BYTE PTR [rip+0xfe557],0x1  # g_speedActive
    jmp L26e2d
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L26fb0:
    mov    ecx,ebx
    call tickPiledrive_1e520
    jmp L262bf
L26fbc:
    call actDown_2ef0
    mov    r12d,eax
    jmp L26488
L26fc9:
    mov    r13d,DWORD PTR [rip+0xfe558]  # g_flight
    test   r13d,r13d
    jne L26544
    test   r14b,r14b
    jne L26544
    movss  xmm7,DWORD PTR [rip+0xfe2e2]  # g_lastZVel
    xorps  xmm7,XMMWORD PTR [rip+0xcb0cf]  # loadConfig
    comiss xmm7,DWORD PTR [rip+0xfeb90]  # C+0x1e8
    jbe L26544
    mov    r13,QWORD PTR [rip+0x10440b]  # __imp_GetTickCount
    call   r13
    sub    eax,DWORD PTR [rip+0xfe4d6]  # g_lastLandShock
    cmp    eax,0x320
    jbe L26544
    call   r13
    movss  xmm0,DWORD PTR [rip+0xfeb64]  # C+0x1e8
    mov    ecx,ebx
    movss  xmm3,DWORD PTR [rip+0xfeb66]  # C+0x1f4
    mov    DWORD PTR [rip+0xfe4b0],eax  # g_lastLandShock
    xor    eax,eax
    movss  xmm2,DWORD PTR [rip+0xfeb52]  # C+0x1f0
    addss  xmm0,xmm0
    movss  xmm1,DWORD PTR [rip+0xfeb42]  # C+0x1ec
    comiss xmm7,xmm0
    movss  xmm0,DWORD PTR [rip+0xfeb47]  # C+0x1fc
    movss  DWORD PTR [rsp+0x28],xmm0
    seta   al
    mov    DWORD PTR [rsp+0x30],eax
    mov    eax,DWORD PTR [rip+0xfeb30]  # C+0x1f8
    mov    DWORD PTR [rsp+0x20],eax
    call shockwave_1ffd0
    jmp L26544
    .byte 0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # cs nop WORD PTR [rax+rax*1+0x0]
L27080:
    movss  xmm2,DWORD PTR [rip+0xcb024]  # loadConfig
    mov    edx,esi
    mov    BYTE PTR [rip+0xfe46a],0x0  # g_speedActive
    movabs rcx,0x6db47aa77fd94e09
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm2,DWORD PTR [rip+0xcb004]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x85bf80fa50a39d1
    call start_of_game+251936  # void invoke<void, int, float>
    cmp    BYTE PTR [rip+0xfe444],0x0  # g_wasSonic
    jne L26e2d
    mov    rdx,QWORD PTR [rip+0xfea9b]  # C+0x1c8
    movabs rcx,0x68e835a1d0dc0e3
    call start_of_game+250528  # void invoke<void, char const*>
    jmp L26e2d
L270e1:
    mov    DWORD PTR [rip+0xfe41d],0x0  # g_flyKeyDownAt
L270eb:
    movups xmm1,xmm6
    mov    ecx,ebx
    call tickFlight_20a20
    jmp L264ed
L270fa:
    movss  xmm0,DWORD PTR [rip+0xff666]  # C+0xdc8
    mov    BYTE PTR [rip+0xfe301],0x1  # g_telescope
    movabs rcx,0xc3981dce61d9e13f
    movss  DWORD PTR [rip+0xbeefd],xmm0  # g_zoomFov
    call   rax
    lea    rcx,[rip+0xcae15]  # __data_end__+0x9f39
    call   QWORD PTR [rip+0xfface]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xffac3]  # nativePush64
    call   QWORD PTR [rip+0xffab5]  # nativeCall
    movabs rcx,0x26fb97d0a425f84
    mov    esi,DWORD PTR [rax]
    mov    DWORD PTR [rip+0xfe2bf],esi  # g_zoomCam
    call   QWORD PTR [rip+0xffaad]  # nativeInit
    mov    ecx,esi
    call   QWORD PTR [rip+0xffa9d]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xffa92]  # nativePush64
    call   QWORD PTR [rip+0xffa84]  # nativeCall
    movabs rcx,0x7e5b515db0636fc
    call   QWORD PTR [rip+0xffa84]  # nativeInit
    mov    ecx,0x1
    call   QWORD PTR [rip+0xffa71]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xffa69]  # nativePush64
    mov    ecx,0x1f4
    call   QWORD PTR [rip+0xffa5e]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xffa53]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xffa4b]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xffa43]  # nativePush64
    call   QWORD PTR [rip+0xffa35]  # nativeCall
    cmp    BYTE PTR [rip+0xfe8ac],0x0  # C+0xce
    je L271d0
    lea    rcx,[rip+0xcad86]  # __data_end__+0x9f51
    call notify_2670
L271d0:
    cmp    BYTE PTR [rip+0xfe233],0x0  # g_telescope
    je L28b55
    mov    rax,QWORD PTR [rip+0xffa1c]  # nativeInit
    jmp L26852
L271e9:
    cmp    BYTE PTR [rip+0xfe30b],0x0  # g_speedActive
    je L26e36
    movss  xmm2,DWORD PTR [rip+0xcaeae]  # loadConfig
    mov    edx,esi
    mov    BYTE PTR [rip+0xfe2f4],0x0  # g_speedActive
    movabs rcx,0x6db47aa77fd94e09
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm2,DWORD PTR [rip+0xcae8e]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x85bf80fa50a39d1
    call start_of_game+251936  # void invoke<void, int, float>
    cmp    BYTE PTR [rip+0xfe2ce],0x0  # g_wasSonic
    jne L26e36
    mov    rdx,QWORD PTR [rip+0xfe925]  # C+0x1c8
    movabs rcx,0x68e835a1d0dc0e3
    call start_of_game+250528  # void invoke<void, char const*>
    jmp L26e36
L27257:
    mov    edx,DWORD PTR [rip+0xfe7fb]  # C+0xb8
    mov    ecx,DWORD PTR [rip+0xfe7a1]  # C+0x64
    call actJust_2f60
    test   al,al
    je L2740d
    cmp    BYTE PTR [rip+0xbeda9],0x0  # g_combatMode
    mov    edx,DWORD PTR [rip+0xfe257]  # g_target
    je L27cee
    lea    r13,[rsp+0x160]
    test   edx,edx
    jne L27cd1
L27293:
    lea    rcx,[rsp+0x140]
    mov    r9d,0x1
    mov    r8d,ebx
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    rcx,r13
    movss  xmm7,DWORD PTR [rip+0xff4da]  # C+0xdf8
    call allPeds_6d40
    mov    rsi,QWORD PTR [rsp+0x160]
    mov    rbp,QWORD PTR [rsp+0x168]
    cmp    rbp,rsi
    je L27e0d
    xor    r12d,r12d
    nop
L272e0:
    mov    edi,DWORD PTR [rsi]
    cmp    edi,ebx
    je L273c0
    movabs rcx,0x7239b21a38f536ba
    mov    edx,edi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L273c0
    mov    r8d,0x1
    mov    edx,edi
    movabs rcx,0x3317dedb88c95038
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L273c0
    movabs rcx,0x997abd671d25ca0b
    xor    r8d,r8d
    mov    edx,edi
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L273c0
    movabs rcx,0xb980061da992779d
    mov    edx,edi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L273c0
    lea    rcx,[rsp+0x180]
    mov    r9d,0x1
    mov    r8d,edi
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rsp+0x180]
    movss  xmm2,DWORD PTR [rsp+0x190]
    subss  xmm0,DWORD PTR [rsp+0x140]
    subss  xmm2,DWORD PTR [rsp+0x150]
    movss  xmm1,DWORD PTR [rsp+0x188]
    subss  xmm1,DWORD PTR [rsp+0x148]
    call vlen_1bb0
    comiss xmm7,xmm0
    minss  xmm0,xmm7
    cmova  r12d,edi
    movups xmm7,xmm0
    .byte 0x0f,0x1f,0x40,0x00  # nop    DWORD PTR [rax+0x0]
L273c0:
    add    rsi,0x4
    cmp    rbp,rsi
    jne L272e0
    mov    rcx,r13
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    test   r12d,r12d
    je L27e15
L273de:
    movabs rcx,0x1fee67db37f59b2
    mov    edx,r12d
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L280f7
    cmp    BYTE PTR [rip+0xfe66f],0x0  # C+0xce
    je L2740d
    lea    rcx,[rip+0xcaa80]  # __data_end__+0x9e88
    call notify_2670
L2740d:
    mov    edx,DWORD PTR [rip+0xfe649]  # C+0xbc
    mov    ecx,DWORD PTR [rip+0xfe5ef]  # C+0x68
    call actJust_2f60
    test   al,al
    je L26816
    call   QWORD PTR [rip+0x103fe4]  # __imp_GetTickCount
    mov    esi,eax
    sub    eax,DWORD PTR [rip+0xfdfc4]  # g_lastFlare
    cmp    eax,0x4af
    jbe L26816
    lea    rdi,[rip+0xca23c]  # __data_end__+0x9682
    lea    rdx,[rip+0xcaa91]  # __data_end__+0x9ede
    mov    rcx,rdi
    call cdBlocked_13800
    test   al,al
    jne L26816
    mov    edx,DWORD PTR [rip+0xff35d]  # C+0xe20
    mov    rcx,rdi
    lea    r13,[rsp+0x160]
    call cdStart_14420
    mov    DWORD PTR [rip+0xfdf7f],esi  # g_lastFlare
    lea    rsi,[rsp+0xe0]
    mov    r8d,ebx
    mov    r9d,0x1
    mov    rcx,rsi
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    eax,DWORD PTR [rip+0xff306]  # C+0xe08
    movss  xmm0,DWORD PTR [rip+0xff302]  # C+0xe0c
    mov    DWORD PTR [rsp+0x48],0x0
    movss  xmm9,DWORD PTR [rsp+0xf0]
    mov    DWORD PTR [rsp+0x38],0x1
    movabs rcx,0xe3ad2bdbaee269ac
    movss  xmm10,DWORD PTR [rsp+0xe8]
    mov    DWORD PTR [rsp+0x20],eax
    movss  xmm11,DWORD PTR [rsp+0xe0]
    movss  DWORD PTR [rsp+0x40],xmm0
    movups xmm3,xmm9
    mov    DWORD PTR [rsp+0x30],0x1
    movups xmm2,xmm10
    mov    DWORD PTR [rsp+0x28],0x0
    movups xmm1,xmm11
    call start_of_game+251200  # void invoke<void, float, float, float, int, float, bool, bool, f
    movss  xmm1,DWORD PTR [rip+0xcab97]  # loadConfig
    lea    rcx,[rip+0xca9ce]  # __data_end__+0x9eea
    call sfx_1b0b0
    movss  xmm2,DWORD PTR [rip+0xff283]  # C+0xe0c
    lea    rdx,[rip+0xca494]  # __data_end__+0x99c4
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    lea    rax,[rsp+0x180]
    lea    rdx,[rip+0xca206]  # __data_end__+0x9754
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x90],rax
    mov    rdi,rax
    call L1e90
    lea    rdx,[rip+0xc9139]  # __data_end__+0x86a1
    mov    rcx,r13
    call L1e90
    movss  xmm7,DWORD PTR [rip+0xcab60]  # loadConfig
    mov    r8,rsi
    mov    rdx,rdi
    mov    rcx,r13
    movss  xmm3,DWORD PTR [rip+0xcad2b]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm7
    movss  DWORD PTR [rsp+0x28],xmm7
    movss  DWORD PTR [rsp+0x20],xmm7
    call ptfxAt_3280
    mov    rcx,r13
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,QWORD PTR [rsp+0x180]
    lea    rax,[rsp+0x190]
    mov    QWORD PTR [rsp+0xb8],rax
    cmp    rcx,rax
    je L275d6
    mov    rax,QWORD PTR [rsp+0x190]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L275d6:
    lea    rax,[rsp+0x120]
    mov    rcx,rax
    mov    QWORD PTR [rsp+0xa0],rax
    call allVehicles_6e20
    mov    rax,QWORD PTR [rsp+0x128]
    mov    rbp,QWORD PTR [rsp+0x120]
    mov    QWORD PTR [rsp+0x98],rax
    cmp    rbp,rax
    je L28179
    mov    DWORD PTR [rsp+0xb0],0x0
    mov    r12,rbp
    jmp L2782a
L27622:
    movss  xmm0,DWORD PTR [rsp+0xb4]
    divss  xmm0,DWORD PTR [rip+0xff169]  # C+0xdfc
    mulss  xmm0,DWORD PTR [rip+0xcabf1]  # loadConfig
    movabs rcx,0xc45d23baf168aab8
    movss  xmm8,DWORD PTR [rip+0xcaa5e]  # loadConfig
    subss  xmm8,xmm0
    call   rax
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff59a]  # nativePush64
    call   QWORD PTR [rip+0xff58c]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0xff180]  # C+0xe4c
    movss  xmm2,DWORD PTR [rax]
    mov    edx,esi
    movabs rcx,0x45f6d8eef34abef1
    mulss  xmm0,xmm8
    subss  xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    movabs rcx,0xeef059fad016d209
    call   QWORD PTR [rip+0xff566]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff555]  # nativePush64
    call   QWORD PTR [rip+0xff547]  # nativeCall
    mulss  xmm8,DWORD PTR [rip+0xff13a]  # C+0xe4c
    pxor   xmm0,xmm0
    pxor   xmm1,xmm1
    cvtsi2ss xmm0,DWORD PTR [rax]
    subss  xmm0,xmm8
    call start_of_game+209728  # fmaxf
    movabs rcx,0x6b76dc1f3ae6e6a3
    cvttss2si eax,xmm0
    mov    DWORD PTR [rsp+0xb4],eax
    call   QWORD PTR [rip+0xff51d]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff50c]  # nativePush64
    mov    ecx,DWORD PTR [rsp+0xb4]
    call   QWORD PTR [rip+0xff4ff]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xff4f7]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xff4ef]  # nativePush64
    call   QWORD PTR [rip+0xff4e1]  # nativeCall
    movups xmm3,xmm14
    movups xmm2,xmm13
    mov    r8d,0x1
    mov    edx,esi
    mov    rcx,QWORD PTR [rsp+0x90]
    movss  xmm1,DWORD PTR [rsp+0xa8]
    call vnorm_2500
    movss  xmm3,DWORD PTR [rip+0xff063]  # C+0xe00
    movss  xmm0,DWORD PTR [rip+0xca9d3]  # loadConfig
    mov    DWORD PTR [rsp+0x70],0x1
    mov    DWORD PTR [rsp+0x68],0x0
    movabs rcx,0xc5f68be9613e2d18
    mulss  xmm0,xmm3
    mov    DWORD PTR [rsp+0x60],0x1
    mov    DWORD PTR [rsp+0x58],0x1
    mov    DWORD PTR [rsp+0x50],0x0
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rsp+0x188]
    mov    DWORD PTR [rsp+0x38],0x0
    mulss  xmm0,xmm3
    mov    DWORD PTR [rsp+0x30],0x0
    mulss  xmm3,DWORD PTR [rsp+0x180]
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252880  # void invoke<void, int, int, float, float, float, float, float, f
    cmp    BYTE PTR [rip+0xff01d],0x0  # C+0xe46
    je L277e4
    movabs rcx,0x28d3fed7190d3a0b
    mov    edx,esi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L28b84
L277e4:
    movabs rcx,0xc45d23baf168aab8
    call   QWORD PTR [rip+0xff40c]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff3fb]  # nativePush64
    call   QWORD PTR [rip+0xff3ed]  # nativeCall
    pxor   xmm0,xmm0
    comiss xmm0,DWORD PTR [rax]
    jae L28ab9
L27810:
    add    DWORD PTR [rsp+0xb0],0x1
L27818:
    add    r12,0x4
    cmp    QWORD PTR [rsp+0x98],r12
    je L28182
L2782a:
    movabs rcx,0x7239b21a38f536ba
    mov    esi,DWORD PTR [r12]
    call   QWORD PTR [rip+0xff3c2]  # nativeInit
    mov    edi,esi
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff3af]  # nativePush64
    call   QWORD PTR [rip+0xff3a1]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L27818
    cmp    esi,DWORD PTR [rip+0xfdca5]  # g_carried
    je L27818
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0xff393]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff382]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xff377]  # nativePush64
    call   QWORD PTR [rip+0xff369]  # nativeCall
    movss  xmm12,DWORD PTR [rax+0x8]
    movss  xmm15,DWORD PTR [rax]
    movss  xmm8,DWORD PTR [rax+0x10]
    movups xmm13,xmm12
    movups xmm0,xmm15
    subss  xmm13,xmm10
    subss  xmm0,xmm11
    movups xmm14,xmm8
    subss  xmm14,xmm9
    movss  DWORD PTR [rsp+0xa8],xmm0
    movups xmm1,xmm13
    mulss  xmm1,xmm13
    mulss  xmm0,xmm0
    addss  xmm0,xmm1
    movups xmm1,xmm14
    mulss  xmm1,xmm14
    addss  xmm0,xmm1
    sqrtss xmm0,xmm0
    comiss xmm0,DWORD PTR [rip+0xfeeb7]  # C+0xdfc
    movss  DWORD PTR [rsp+0xb4],xmm0
    ja L27818
    movabs rcx,0x2497c4717c8b881e
    call   QWORD PTR [rip+0xff2fc]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff2eb]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xff2e3]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xff2d8]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xff2cd]  # nativePush64
    call   QWORD PTR [rip+0xff2bf]  # nativeCall
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0x8aba6af54b942b95
    call start_of_game+251824  # void invoke<void, int, bool>
    movabs rcx,0x34e710ff01247c5a
    call   QWORD PTR [rip+0xff2a8]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff297]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xff28c]  # nativePush64
    call   QWORD PTR [rip+0xff27e]  # nativeCall
    movabs rcx,0xbc2042f090af6ad3
    xor    r8d,r8d
    mov    edx,esi
    call start_of_game+251824  # void invoke<void, int, bool>
    movabs rcx,0xf4924635a19eb37d
    xor    r8d,r8d
    mov    edx,esi
    call start_of_game+251824  # void invoke<void, int, bool>
    mov    DWORD PTR [rsp+0x50],0xa0
    movups xmm2,xmm10
    movups xmm1,xmm11
    movss  xmm3,DWORD PTR [rip+0xca6fa]  # loadConfig
    addss  xmm8,DWORD PTR [rip+0xca90d]  # loadConfig
    mov    DWORD PTR [rsp+0x48],0xff
    movabs rcx,0x6b7256074ae34680
    mov    DWORD PTR [rsp+0x40],0xdc
    addss  xmm3,xmm9
    mov    DWORD PTR [rsp+0x38],0xb4
    movss  DWORD PTR [rsp+0x30],xmm8
    movss  DWORD PTR [rsp+0x28],xmm12
    movss  DWORD PTR [rsp+0x20],xmm15
    call start_of_game+250704  # void invoke<void, float, float, float, float, float, float, int,
    mov    rcx,QWORD PTR [rsp+0x90]
    lea    rdx,[rip+0xc8e1c]  # __data_end__+0x8827
    mov    DWORD PTR [rsp+0x144],0x0
    mov    DWORD PTR [rsp+0x14c],0x0
    mov    DWORD PTR [rsp+0x154],0x0
    movss  DWORD PTR [rsp+0x140],xmm15
    movss  DWORD PTR [rsp+0x148],xmm12
    movss  DWORD PTR [rsp+0x150],xmm8
    call L1e90
    lea    rdx,[rip+0xc8c4b]  # __data_end__+0x86a1
    mov    rcx,r13
    call L1e90
    movss  xmm3,DWORD PTR [rip+0xca6c6]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm7
    mov    rcx,r13
    mov    rdx,QWORD PTR [rsp+0x90]
    movss  DWORD PTR [rsp+0x28],xmm7
    lea    r8,[rsp+0x140]
    movss  DWORD PTR [rsp+0x20],xmm7
    call ptfxAt_3280
    mov    rcx,QWORD PTR [rsp+0x160]
    lea    rax,[rsp+0x170]
    cmp    rcx,rax
    je L27ab6
    mov    rax,QWORD PTR [rsp+0x170]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L27ab6:
    mov    rcx,QWORD PTR [rsp+0x180]
    mov    rax,QWORD PTR [rsp+0xb8]
    cmp    rcx,rax
    je L27adc
    mov    rax,QWORD PTR [rsp+0x190]
    lea    rdx,[rax+0x1]
    call start_of_game+927136  # operator delete
L27adc:
    cmp    BYTE PTR [rip+0xfed02],0x0  # C+0xe45
    mov    rax,QWORD PTR [rip+0xff116]  # nativeInit
    jne L27622
    movabs rcx,0xc45d23baf168aab8
    call   rax
    mov    rcx,rdi
    call   QWORD PTR [rip+0xff0f3]  # nativePush64
    call   QWORD PTR [rip+0xff0e5]  # nativeCall
    movss  xmm0,DWORD PTR [rip+0xca679]  # loadConfig
    mulss  xmm0,DWORD PTR [rax]
    movss  xmm1,DWORD PTR [rip+0xca58d]  # loadConfig
    call start_of_game+209728  # fmaxf
    mov    edx,esi
    movabs rcx,0x45f6d8eef34abef1
    movups xmm2,xmm0
    call start_of_game+251936  # void invoke<void, int, float>
    jmp L27810
L27b3d:
    movabs rcx,0x7e5b515db0636fc
    mov    BYTE PTR [rip+0xfd8bc],0x0  # g_telescope
    call   QWORD PTR [rip+0xff0ac]  # nativeInit
    xor    ecx,ecx
    call   QWORD PTR [rip+0xff09c]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xff094]  # nativePush64
    mov    ecx,0x1f4
    call   QWORD PTR [rip+0xff089]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xff07e]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xff076]  # nativePush64
    xor    ecx,ecx
    call   QWORD PTR [rip+0xff06e]  # nativePush64
    call   QWORD PTR [rip+0xff060]  # nativeCall
    mov    edx,DWORD PTR [rip+0xfd876]  # g_zoomCam
    movabs rcx,0xa7a932170592b50e
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L27dd8
L27bad:
    mov    DWORD PTR [rip+0xfd855],0x0  # g_zoomCam
    jmp L26e66
L27bbc:
    test   eax,eax
    je L27fe9
    cmp    BYTE PTR [rip+0xfd93a],0x0  # g_flyKeyHandled
    jne L264d1
    call   QWORD PTR [rip+0x103839]  # __imp_GetTickCount
    sub    eax,DWORD PTR [rip+0xfd92b]  # g_flyKeyDownAt
    cmp    eax,DWORD PTR [rip+0xfde81]  # C+0xc4
    jb L27c00
    cmp    DWORD PTR [rip+0xfd93c],0x0  # g_flight
    mov    BYTE PTR [rip+0xfd912],0x1  # g_flyKeyHandled
    jne L270eb
    mov    ecx,ebx
    call beginFlight_1b770
L27c00:
    mov    eax,DWORD PTR [rip+0xfd922]  # g_flight
    test   eax,eax
    jne L270eb
    jmp L264d1
    .byte 0x0f,0x1f,0x44,0x00,0x00  # nop    DWORD PTR [rax+rax*1+0x0]
L27c18:
    movss  xmm0,DWORD PTR [rip+0xfd840]  # g_launchVel+0x10
    movss  xmm3,DWORD PTR [rip+0xfd830]  # g_launchVel+0x8
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm2,DWORD PTR [rip+0xfd816]  # g_launchVel
    mov    edx,DWORD PTR [rip+0xfd828]  # g_launchPed
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    cmp    BYTE PTR [rip+0xfd7f6],0x0  # g_launchBurn
    je L26b57
    movabs rcx,0x28d3fed7190d3a0b
    mov    edx,DWORD PTR [rip+0xfd800]  # g_launchPed
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L26b57
    movabs rcx,0xf6a9d9708f6f23df
    mov    edx,DWORD PTR [rip+0xfd7e3]  # g_launchPed
    call start_of_game+251440  # void invoke<void, int>
    jmp L26b57
L27c8f:
    call   QWORD PTR [rip+0x10377b]  # __imp_GetTickCount
    add    eax,0x9c4
    cmp    eax,DWORD PTR [rip+0xfd630]  # g_animLockUntil
    jae L26cc0
    mov    DWORD PTR [rip+0xfd624],eax  # g_animLockUntil
    jmp L26cc0
L27cb1:
    cmp    eax,0x4
    jne L26668
    test   esi,esi
    jne L28480
L27cc2:
    mov    DWORD PTR [rip+0xfd834],0x0  # g_carried
    jmp L26668
L27cd1:
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L288e4
    mov    edx,DWORD PTR [rip+0xfd7e6]  # g_target
L27cee:
    lea    r13,[rsp+0x160]
L27cf6:
    test   edx,edx
    je L27293
    movabs rcx,0x7239b21a38f536ba
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L27293
    movabs rsi,0x3fef770d40960d5a
    lea    rcx,[rsp+0x180]
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rdx,rsi
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    r8d,DWORD PTR [rip+0xfd795]  # g_target
    mov    rdx,rsi
    mov    rcx,r13
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rsp+0x160]
    movss  xmm2,DWORD PTR [rsp+0x170]
    subss  xmm0,DWORD PTR [rsp+0x180]
    subss  xmm2,DWORD PTR [rsp+0x190]
    movss  xmm1,DWORD PTR [rsp+0x168]
    subss  xmm1,DWORD PTR [rsp+0x188]
    call vlen_1bb0
    movss  xmm1,DWORD PTR [rip+0xfea05]  # C+0xdf8
    comiss xmm1,xmm0
    jb L27293
    mov    r12d,DWORD PTR [rip+0xfd731]  # g_target
    test   r12d,r12d
    jne L273de
    jmp L27293
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L27db8:
    cmp    BYTE PTR [rip+0xfd746],0x0  # g_flyKeyHandled
    je L28123
    xor    eax,eax
    mov    DWORD PTR [rip+0xfd73b],eax  # g_flyKeyDownAt
    jmp L264ca
    .byte 0x66,0x0f,0x1f,0x44,0x00,0x00  # nop    WORD PTR [rax+rax*1+0x0]
L27dd8:
    mov    edx,DWORD PTR [rip+0xfd62e]  # g_zoomCam
    xor    r8d,r8d
    movabs rcx,0x26fb97d0a425f84
    call start_of_game+251824  # void invoke<void, int, bool>
    mov    edx,DWORD PTR [rip+0xfd616]  # g_zoomCam
    xor    r8d,r8d
    movabs rcx,0x865908c81a2c22e9
    call start_of_game+251824  # void invoke<void, int, bool>
    jmp L27bad
L27e0d:
    mov    rcx,r13
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
L27e15:
    cmp    BYTE PTR [rip+0xfdc52],0x0  # C+0xce
    je L2740d
    lea    rcx,[rip+0xca02f]  # __data_end__+0x9e58
    call notify_2670
    jmp L2740d
L27e33:
    mov    ecx,ebx
    call doThunderClap_1eed0
    jmp L26668
L27e3f:
    test   esi,esi
    je L26668
    movabs rcx,0x7239b21a38f536ba
    mov    edx,esi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L26668
    cmp    DWORD PTR [rip+0xfd699],0x0  # g_carried
    jne L26668
    xor    r8d,r8d
    mov    r9d,0x1
    mov    edx,esi
    movabs rcx,0x1a9205c1b9ee827f
    mov    DWORD PTR [rip+0xfd678],esi  # g_carried
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    movabs rcx,0x3f428d08be5aae31
    call   QWORD PTR [rip+0xfed63]  # nativeInit
    mov    rcx,rdi
    call   QWORD PTR [rip+0xfed52]  # nativePush64
    mov    ecx,0x60f2
    call   QWORD PTR [rip+0xfed47]  # nativePush64
    call   QWORD PTR [rip+0xfed39]  # nativeCall
    xor    r11d,r11d
    xor    r10d,r10d
    mov    r8d,ebx
    movss  xmm0,DWORD PTR [rip+0xfdd88]  # C+0x2b0
    mov    DWORD PTR [rsp+0x80],r10d
    mov    edx,esi
    movabs rcx,0x6b9bbd38ab0796df
    mov    DWORD PTR [rsp+0x60],r11d
    movss  DWORD PTR [rsp+0x30],xmm0
    movss  xmm0,DWORD PTR [rip+0xfdd5d]  # C+0x2ac
    mov    DWORD PTR [rsp+0x58],r11d
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  xmm0,DWORD PTR [rip+0xfdd46]  # C+0x2a8
    mov    DWORD PTR [rsp+0x50],r11d
    mov    DWORD PTR [rsp+0x78],0x1
    mov    DWORD PTR [rsp+0x70],0x2
    mov    DWORD PTR [rsp+0x68],0x1
    mov    DWORD PTR [rsp+0x48],0x0
    mov    DWORD PTR [rsp+0x40],0x0
    mov    DWORD PTR [rsp+0x38],0x0
    movss  DWORD PTR [rsp+0x20],xmm0
    mov    r9d,DWORD PTR [rax]
    call start_of_game+253248  # void invoke<void, int, int, int, float, float, float, float, flo
    movss  xmm2,DWORD PTR [rip+0xca23f]  # loadConfig
    lea    rdx,[rip+0xc051d]  # __data_end__+0x471
    movabs rcx,0xfd55e49555e017cf
    call start_of_game+250576  # void invoke<void, char const*, float>
    cmp    BYTE PTR [rip+0xfdb04],0x0  # C+0xce
    je L26668
    lea    rcx,[rip+0xc9e91]  # __data_end__+0x9e08
    call notify_2670
    jmp L26668
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L27f88:
    movss  xmm2,DWORD PTR [rip+0xca11c]  # loadConfig
    mov    edx,esi
    mov    BYTE PTR [rip+0xfd562],0x0  # g_speedActive
    movabs rcx,0x6db47aa77fd94e09
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm2,DWORD PTR [rip+0xca0fc]  # loadConfig
    mov    edx,ebx
    movabs rcx,0x85bf80fa50a39d1
    call start_of_game+251936  # void invoke<void, int, float>
    cmp    BYTE PTR [rip+0xfd53c],0x0  # g_wasSonic
    jne L265a8
    mov    rdx,QWORD PTR [rip+0xfdb93]  # C+0x1c8
    movabs rcx,0x68e835a1d0dc0e3
    call start_of_game+250528  # void invoke<void, char const*>
    jmp L265a8
L27fe9:
    call   QWORD PTR [rip+0x103421]  # __imp_GetTickCount
    mov    BYTE PTR [rip+0xfd50f],0x0  # g_flyKeyHandled
    mov    DWORD PTR [rip+0xfd50c],eax  # g_flyKeyDownAt
    mov    eax,DWORD PTR [rip+0xfd526]  # g_flight
    test   eax,eax
    jne L270eb
    jmp L264d1
L2800f:
    mov    DWORD PTR [rip+0xfd2b7],0x0  # g_animLockUntil
    test   eax,eax
    je L26ca7
    jmp L26c93
L28026:
    movabs rcx,0x886e37ec497200b6
    mov    edx,ebx
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L285c9
    cmp    DWORD PTR [rip+0xfd4e2],0x0  # g_flight
    jne L267a6
    mov    eax,DWORD PTR [rip+0xfdb46]  # C+0x1f8
    movss  xmm1,DWORD PTR [rip+0xca136]  # loadConfig
    mov    DWORD PTR [rsp+0x30],0x1
    mov    ecx,ebx
    mulss  xmm1,DWORD PTR [rip+0xfdb20]  # C+0x1ec
    movss  xmm0,DWORD PTR [rip+0xfdb28]  # C+0x1fc
    mov    DWORD PTR [rsp+0x20],eax
    movss  xmm3,DWORD PTR [rip+0xfdb14]  # C+0x1f4
    movss  xmm2,DWORD PTR [rip+0xfdb08]  # C+0x1f0
    movss  DWORD PTR [rsp+0x28],xmm0
    call shockwave_1ffd0
    call   QWORD PTR [rip+0x103377]  # __imp_GetTickCount
    mov    DWORD PTR [rip+0xfd445],eax  # g_lastLandShock
    jmp L26800
L280a4:
    movss  xmm0,DWORD PTR [rip+0xca034]  # loadConfig
    mov    edx,ebx
    maxss  xmm0,DWORD PTR [rip+0xfdc8a]  # C+0x3a0
    movabs rcx,0x85bf80fa50a39d1
    movss  xmm2,DWORD PTR [rip+0xc9fe4]  # loadConfig
    divss  xmm2,xmm0
    mulss  xmm2,DWORD PTR [rip+0xfdcb4]  # C+0x3e8
    call start_of_game+251936  # void invoke<void, int, float>
    movss  xmm2,DWORD PTR [rip+0xfdac7]  # C+0x208
    mov    edx,esi
    movabs rcx,0x6db47aa77fd94e09
    call start_of_game+251936  # void invoke<void, int, float>
    jmp L265a8
L280f7:
    mov    eax,DWORD PTR [rip+0xfd403]  # g_carried
    test   eax,eax
    je L2870b
    cmp    BYTE PTR [rip+0xfd962],0x0  # C+0xce
    je L2740d
    lea    rcx,[rip+0xc9d97]  # __data_end__+0x9eb0
    call notify_2670
    jmp L2740d
L28123:
    lea    r12,[rip+0xc9cbf]  # __data_end__+0x9de9
    mov    rcx,r12
    call cdReady_135d0
    test   al,al
    jne L2871a
L2813a:
    mov    eax,DWORD PTR [rip+0xfd3e8]  # g_flight
    mov    BYTE PTR [rip+0xfd3be],0x0  # g_flyKeyHandled
    mov    DWORD PTR [rip+0xfd3b7],0x0  # g_flyKeyDownAt
    test   eax,eax
    jne L270eb
    jmp L264d1
    xchg   ax,ax
L28160:
    mov    edx,DWORD PTR [rip+0xfd8aa]  # C+0x70
    mov    ecx,DWORD PTR [rip+0xfd838]  # C+0x4
    call actDown_2ef0
    mov    r15d,eax
    jmp L26c19
L28179:
    xor    eax,eax
    mov    DWORD PTR [rsp+0xb0],eax
L28182:
    test   rbp,rbp
    je L2819a
    mov    rdx,QWORD PTR [rsp+0x130]
    mov    rcx,rbp
    sub    rdx,rbp
    call start_of_game+927136  # operator delete
L2819a:
    mov    rcx,QWORD PTR [rsp+0xa0]
    call allPeds_6d40
    mov    rax,QWORD PTR [rsp+0x128]
    mov    rbp,QWORD PTR [rsp+0x120]
    mov    QWORD PTR [rsp+0xa8],rax
    cmp    rbp,rax
    je L28b45
    mov    DWORD PTR [rsp+0x98],0x0
    mov    rdi,rbp
    movss  xmm13,DWORD PTR [rip+0xca13d]  # loadConfig
    movss  xmm12,DWORD PTR [rip+0xc9ec4]  # loadConfig
L281e8:
    mov    esi,DWORD PTR [rdi]
    cmp    ebx,esi
    je L2835f
    movabs rcx,0x7239b21a38f536ba
    call   QWORD PTR [rip+0xfe9fe]  # nativeInit
    mov    r12d,esi
    mov    rcx,r12
    call   QWORD PTR [rip+0xfe9ea]  # nativePush64
    call   QWORD PTR [rip+0xfe9dc]  # nativeCall
    mov    eax,DWORD PTR [rax]
    test   eax,eax
    je L2835f
    movabs rcx,0x3fef770d40960d5a
    call   QWORD PTR [rip+0xfe9d2]  # nativeInit
    mov    rcx,r12
    call   QWORD PTR [rip+0xfe9c1]  # nativePush64
    mov    ecx,0x1
    call   QWORD PTR [rip+0xfe9b6]  # nativePush64
    call   QWORD PTR [rip+0xfe9a8]  # nativeCall
    movss  xmm2,DWORD PTR [rax+0x8]
    movss  xmm1,DWORD PTR [rax]
    movss  xmm3,DWORD PTR [rax+0x10]
    subss  xmm2,xmm10
    subss  xmm1,xmm11
    subss  xmm3,xmm9
    movups xmm0,xmm1
    movups xmm4,xmm2
    mulss  xmm4,xmm2
    mulss  xmm0,xmm1
    addss  xmm0,xmm4
    movups xmm4,xmm3
    mulss  xmm4,xmm3
    addss  xmm0,xmm4
    sqrtss xmm0,xmm0
    movups xmm8,xmm0
    movss  xmm0,DWORD PTR [rip+0xfe50a]  # C+0xdfc
    comiss xmm8,xmm0
    ja L2835f
    comiss xmm13,xmm8
    ja L2835f
    movups xmm4,xmm8
    movups xmm14,xmm12
    mov    r9d,0x1388
    mov    edx,esi
    divss  xmm4,xmm0
    lea    rcx,[rsp+0x100]
    mov    r8d,0x1388
    subss  xmm14,xmm4
    mulss  xmm14,DWORD PTR [rip+0xfe4ca]  # C+0xe00
    call vnorm_2500
    mov    DWORD PTR [rsp+0x38],0x0
    movabs rcx,0xae99fb955581844a
    mov    DWORD PTR [rsp+0x30],0x0
    mov    DWORD PTR [rsp+0x28],0x0
    mov    DWORD PTR [rsp+0x20],0x0
    call start_of_game+253744  # void invoke<void, int, int, int, int, bool, bool, bool>
    movss  xmm0,DWORD PTR [rip+0xc9e1e]  # loadConfig
    mov    edx,esi
    movss  xmm3,DWORD PTR [rsp+0x108]
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm2,DWORD PTR [rsp+0x100]
    mulss  xmm0,xmm14
    mulss  xmm3,xmm14
    addss  xmm0,DWORD PTR [rip+0xc9e1e]  # loadConfig
    mulss  xmm2,xmm14
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    cmp    BYTE PTR [rip+0xfe48b],0x0  # C+0xe44
    jne L28996
L2835f:
    add    rdi,0x4
    cmp    QWORD PTR [rsp+0xa8],rdi
    jne L281e8
L28371:
    test   rbp,rbp
    je L28389
    mov    rdx,QWORD PTR [rsp+0x130]
    mov    rcx,rbp
    sub    rdx,rbp
    call start_of_game+927136  # operator delete
L28389:
    mov    eax,DWORD PTR [rsp+0xb0]
    mov    rsi,QWORD PTR [rsp+0x90]
    lea    r8,[rip+0xc9b69]  # __data_end__+0x9f08
    mov    edx,0x60
    mov    r9d,DWORD PTR [rsp+0x98]
    mov    DWORD PTR [rsp+0x20],eax
    mov    rcx,rsi
    call snprintf_1390
    cmp    BYTE PTR [rip+0xfd6af],0x0  # C+0xce
    je L26816
    mov    rcx,rsi
    call notify_2670
    jmp L26816
L283d2:
    mov    edx,DWORD PTR [rip+0xfd150]  # g_flight
    test   edx,edx
    jne L26cc0
    movabs rcx,0x47e4e977581c5b55
    mov    edx,ebx
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    jne L26cc0
    mov    r9,QWORD PTR [rip+0xfe4a0]  # C+0xf00
    mov    r8,QWORD PTR [rip+0xfe479]  # C+0xee0
    mov    edx,ebx
    mov    DWORD PTR [rsp+0x20],0x3
    movabs rsi,0x1f0b79228e461ec9
    mov    rcx,rsi
    call start_of_game+250160  # bool invoke<bool, int, char const*, char const*, int>
    test   al,al
    jne L26ca7
    mov    DWORD PTR [rsp+0x20],0x3
    mov    r9,QWORD PTR [rip+0xfe4ae]  # C+0xf48
    mov    edx,ebx
    mov    rcx,rsi
    mov    r8,QWORD PTR [rip+0xfe482]  # C+0xf28
    call start_of_game+250160  # bool invoke<bool, int, char const*, char const*, int>
    test   al,al
    jne L26ca7
    mov    DWORD PTR [rsp+0x20],0x3
    mov    r9,QWORD PTR [rip+0xfe3f6]  # C+0xeb8
    mov    edx,ebx
    mov    rcx,rsi
    mov    r8,QWORD PTR [rip+0xfe3ca]  # C+0xe98
    call start_of_game+250160  # bool invoke<bool, int, char const*, char const*, int>
    test   al,al
    jne L26ca7
    jmp L26cc0
L28480:
    movabs rcx,0x7239b21a38f536ba
    mov    edx,esi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L27cc2
    xor    r9d,r9d
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0x961ac54bf0613f5d
    mov    DWORD PTR [rip+0xfd04b],r9d  # g_carried
    mov    r9d,0x1
    lea    r13,[rsp+0x160]
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    mov    r9d,0x1
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0x1a9205c1b9ee827f
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    mov    rcx,r13
    call camDir_2590
    mov    r8d,ebx
    lea    rcx,[rsp+0x180]
    movabs rdx,0x4805d2b1d8cf94a9
    call start_of_game+249808  # Vector3 invoke<Vector3, int>
    movss  xmm0,DWORD PTR [rip+0xfd735]  # C+0x2a4
    mov    edx,esi
    movss  xmm3,DWORD PTR [rsp+0x168]
    movss  xmm2,DWORD PTR [rsp+0x160]
    movabs rcx,0x1c99bb7b6e96d16f
    mulss  xmm3,xmm0
    addss  xmm3,DWORD PTR [rsp+0x188]
    mulss  xmm2,xmm0
    mulss  xmm0,DWORD PTR [rsp+0x170]
    addss  xmm2,DWORD PTR [rsp+0x180]
    addss  xmm0,DWORD PTR [rsp+0x190]
    addss  xmm0,DWORD PTR [rip+0xc9cd7]  # loadConfig
    movss  DWORD PTR [rsp+0x20],xmm0
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0xa50a1eedad01e65
    call start_of_game+251824  # void invoke<void, int, bool>
    mov    DWORD PTR [rsp+0x20],0x1
    or     edx,0xffffffff
    lea    r9,[rip+0xc91cd]  # __data_end__+0x9762
    lea    r8,[rip+0xc8ec4]  # __data_end__+0x9460
    movabs rcx,0x67c540aa08e4a6f5
    call start_of_game+251488  # void invoke<void, int, char const*, char const*, bool>
    cmp    BYTE PTR [rip+0xfd4bc],0x0  # C+0xce
    je L26668
    lea    rcx,[rip+0xc986d]  # __data_end__+0x9e2c
    call notify_2670
    jmp L26668
L285c9:
    cmp    DWORD PTR [rip+0xfcf58],0x0  # g_flight
    jne L267a6
    mov    eax,DWORD PTR [rip+0xfcd00]  # g_pending
    test   eax,eax
    jne L26800
    cmp    BYTE PTR [rip+0xfcea5],0x0  # g_inHit
    jne L26800
    lea    rsi,[rip+0xc90aa]  # __data_end__+0x96a2
    lea    rdx,[rip+0xc9845]  # __data_end__+0x9e44
    mov    rcx,rsi
    call cdBlocked_13800
    test   al,al
    jne L26800
    mov    edx,DWORD PTR [rip+0xfe1a3]  # C+0xe18
    mov    rcx,rsi
    call cdStart_14420
    xor    r9d,r9d
    mov    r8d,0x2
    mov    ecx,ebx
    mov    DWORD PTR [rsp+0x20],0x4b0
    lea    rdx,[rip+0xfe2d9]  # C+0xf70
    call oneShot_147f0
    jmp L26800
L28641:
    mov    rdx,QWORD PTR [rip+0xfd520]  # C+0x1c8
    mov    r9d,0x1
    xor    r8d,r8d
    movabs rcx,0x2206bf9a37b7f724
    call start_of_game+250640  # void invoke<void, char const*, int, bool>
    jmp L26f9d
L28665:
    lea    rcx,[rsp+0x180]
    mov    r8d,ebx
    movabs rdx,0xa794a5a57f8df91
    call start_of_game+249808  # Vector3 invoke<Vector3, int>
    movss  xmm0,DWORD PTR [rip+0xfd525]  # C+0x20c
    movups xmm4,xmm7
    mov    edx,ebx
    movss  xmm1,DWORD PTR [rsp+0x188]
    subss  xmm4,xmm7
    movss  xmm5,DWORD PTR [rip+0xc9af3]  # loadConfig
    movabs rcx,0x1c99bb7b6e96d16f
    movss  xmm2,DWORD PTR [rsp+0xc0]
    movss  xmm3,DWORD PTR [rsp+0xc8]
    mulss  xmm1,xmm0
    mulss  xmm0,DWORD PTR [rsp+0x180]
    mulss  xmm5,xmm6
    subss  xmm1,xmm3
    subss  xmm0,xmm2
    mulss  xmm4,xmm5
    mulss  xmm1,xmm5
    mulss  xmm0,xmm5
    addss  xmm4,xmm7
    addss  xmm3,xmm1
    addss  xmm2,xmm0
    movss  DWORD PTR [rsp+0x20],xmm4
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    jmp L26f90
L286fe:
    movss  xmm2,DWORD PTR [rip+0xc99a6]  # loadConfig
    jmp L26f62
L2870b:
    mov    edx,r12d
    mov    ecx,ebx
    call startPiledrive_1b900
    jmp L2740d
L2871a:
    movabs rcx,0x886e37ec497200b6
    mov    edx,ebx
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L28751
    movabs rcx,0x1dd55701034110e5
    mov    edx,ebx
    call start_of_game+250368  # float invoke<float, int>
    movss  xmm1,DWORD PTR [rip+0xc9a48]  # loadConfig
    comiss xmm1,xmm0
    jbe L2813a
L28751:
    lea    rcx,[rsp+0x100]
    mov    r8d,ebx
    movabs rdx,0x4805d2b1d8cf94a9
    call start_of_game+249808  # Vector3 invoke<Vector3, int>
    lea    rcx,[rsp+0x120]
    mov    r8d,ebx
    movss  xmm7,DWORD PTR [rsp+0x100]
    movss  xmm8,DWORD PTR [rsp+0x108]
    movabs rdx,0xa794a5a57f8df91
    call start_of_game+249808  # Vector3 invoke<Vector3, int>
    pxor   xmm2,xmm2
    movups xmm0,xmm7
    mov    edx,ebx
    movabs rcx,0x1c99bb7b6e96d16f
    movups xmm1,xmm8
    call vlen_1bb0
    movss  xmm1,DWORD PTR [rip+0xc98f0]  # loadConfig
    movss  xmm3,DWORD PTR [rsp+0x128]
    movups xmm2,xmm0
    movups xmm0,xmm1
    cmpltss xmm0,xmm2
    andps  xmm1,xmm0
    movss  xmm0,DWORD PTR [rip+0xfd3c9]  # C+0x204
    mulss  xmm3,xmm0
    mulss  xmm0,DWORD PTR [rsp+0x120]
    mulss  xmm3,xmm1
    movups xmm2,xmm0
    movss  xmm0,DWORD PTR [rip+0xfd3a9]  # C+0x200
    mulss  xmm2,xmm1
    movss  DWORD PTR [rsp+0x20],xmm0
    addss  xmm3,xmm8
    addss  xmm2,xmm7
    call start_of_game+252000  # void invoke<void, int, float, float, float>
    cmp    DWORD PTR [rip+0xfccea],0x0  # g_carried
    je L28ad8
L2881c:
    mov    edx,DWORD PTR [rip+0xfdfae]  # C+0xe30
    mov    rcx,r12
    lea    r12,[rsp+0x140]
    lea    r13,[rsp+0x160]
    call cdStart_14420
    movss  xmm1,DWORD PTR [rip+0xc986a]  # loadConfig
    lea    rcx,[rip+0xc95a5]  # __data_end__+0x9dee
    call sfx_1b0b0
    mov    r9d,0x1
    mov    r8d,ebx
    mov    rcx,r12
    movabs rdx,0x3fef770d40960d5a
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    lea    rax,[rsp+0x180]
    lea    rdx,[rip+0xc913f]  # __data_end__+0x99b7
    mov    rcx,rax
    mov    QWORD PTR [rsp+0x90],rax
    call L1e90
    lea    rdx,[rip+0xc7e12]  # __data_end__+0x86a1
    mov    rcx,r13
    call L1e90
    movss  xmm0,DWORD PTR [rip+0xc9839]  # loadConfig
    mov    r8,r12
    mov    r12,QWORD PTR [rsp+0x90]
    mov    rcx,r13
    movss  xmm3,DWORD PTR [rip+0xc97f7]  # loadConfig
    movss  DWORD PTR [rsp+0x30],xmm0
    mov    rdx,r12
    movss  DWORD PTR [rsp+0x28],xmm0
    movss  DWORD PTR [rsp+0x20],xmm0
    call ptfxAt_3280
    mov    rcx,r13
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,r12
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    jmp L2813a
L288e4:
    movabs rsi,0x3fef770d40960d5a
    lea    rcx,[rsp+0x180]
    mov    r8d,ebx
    mov    r9d,0x1
    mov    rdx,rsi
    lea    r13,[rsp+0x160]
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    r8d,DWORD PTR [rip+0xfcbbe]  # g_target
    mov    rdx,rsi
    mov    rcx,r13
    mov    r9d,0x1
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    movss  xmm0,DWORD PTR [rsp+0x160]
    movss  xmm2,DWORD PTR [rsp+0x170]
    subss  xmm0,DWORD PTR [rsp+0x180]
    subss  xmm2,DWORD PTR [rsp+0x190]
    movss  xmm1,DWORD PTR [rsp+0x168]
    subss  xmm1,DWORD PTR [rsp+0x188]
    call vlen_1bb0
    comiss xmm0,DWORD PTR [rip+0xfd527]  # C+0x4f0
    mov    edx,DWORD PTR [rip+0xfcb65]  # g_target
    jbe L27cf6
    cmp    DWORD PTR [rip+0xfcaf8],0x0  # g_approach
    jne L27cf6
    mov    r8d,edx
    mov    ecx,ebx
    mov    edx,0x3
    call queueApproach_1c200
    jmp L2740d
L28996:
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0x3317dedb88c95038
    call start_of_game+250240  # bool invoke<bool, int, bool>
    test   al,al
    jne L2835f
    pxor   xmm1,xmm1
    movups xmm0,xmm12
    xor    r11d,r11d
    mov    edx,esi
    divss  xmm8,DWORD PTR [rip+0xfddd1]  # C+0xdfc
    mov    DWORD PTR [rsp+0x28],r11d
    mulss  xmm8,DWORD PTR [rip+0xc973f]  # loadConfig
    cvtsi2ss xmm1,DWORD PTR [rip+0xfde07]  # C+0xe48
    mov    DWORD PTR [rsp+0x20],r11d
    mov    r9d,0x1
    movabs rcx,0x697157ced63f18d4
    subss  xmm0,xmm8
    mulss  xmm0,xmm1
    cvttss2si r8d,xmm0
    call start_of_game+252784  # void invoke<void, int, int, bool, int, int>
    cmp    BYTE PTR [rip+0xfddd6],0x0  # C+0xe46
    je L28a2b
    movabs rcx,0x28d3fed7190d3a0b
    mov    edx,esi
    call start_of_game+250112  # bool invoke<bool, int>
    test   al,al
    je L28b6e
L28a2b:
    lea    r12,[rsp+0x140]
    mov    r9d,0x1
    mov    r8d,esi
    movabs rdx,0x3fef770d40960d5a
    mov    rcx,r12
    call start_of_game+249872  # Vector3 invoke<Vector3, int, bool>
    mov    rsi,QWORD PTR [rsp+0x90]
    lea    rdx,[rip+0xc949d]  # __data_end__+0x9efa
    mov    rcx,rsi
    call L1e90
    lea    rdx,[rip+0xc7c35]  # __data_end__+0x86a1
    mov    rcx,r13
    call L1e90
    movss  DWORD PTR [rsp+0x30],xmm7
    mov    r8,r12
    mov    rdx,rsi
    mov    rcx,r13
    movss  xmm3,DWORD PTR [rip+0xc9621]  # loadConfig
    movss  DWORD PTR [rsp+0x28],xmm7
    movss  DWORD PTR [rsp+0x20],xmm7
    call ptfxAt_3280
    mov    rcx,r13
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rsi
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    add    DWORD PTR [rsp+0x98],0x1
    jmp L2835f
L28ab9:
    xor    r9d,r9d
    mov    r8d,0x1
    mov    edx,esi
    movabs rcx,0xba71116adf5b514c
    call start_of_game+251872  # void invoke<void, int, bool, bool>
    jmp L27810
L28ad8:
    lea    rcx,[rip+0xfde79]  # C+0xfb8
    call animState_14550
    sub    eax,0x1
    jne L2881c
    xor    eax,eax
    mov    DWORD PTR [rsp+0x40],0x0
    mov    r9,QWORD PTR [rip+0xfde7a]  # C+0xfd8
    mov    edx,ebx
    mov    DWORD PTR [rsp+0x58],eax
    mov    r8,QWORD PTR [rip+0xfde4d]  # C+0xfb8
    movabs rcx,0xea47fe3719165b94
    mov    DWORD PTR [rsp+0x50],eax
    mov    DWORD PTR [rsp+0x48],eax
    xor    eax,eax
    mov    DWORD PTR [rsp+0x38],eax
    mov    DWORD PTR [rsp+0x30],0x384
    mov    DWORD PTR [rsp+0x28],0xc1000000
    mov    DWORD PTR [rsp+0x20],0x41000000
    call start_of_game+251568  # void invoke<void, int, char const*, char const*, float, float, i
    jmp L2881c
L28b45:
    xor    r10d,r10d
    mov    DWORD PTR [rsp+0x98],r10d
    jmp L28371
L28b55:
    mov    ecx,ebx
    call tickHearing_8dc0
    cmp    DWORD PTR [rip+0xfc905],0x0  # g_launchPed
    je L26b6a
    jmp L26b2c
L28b6e:
    movabs rcx,0xf6a9d9708f6f23df
    mov    edx,esi
    call start_of_game+251440  # void invoke<void, int>
    jmp L28a2b
L28b84:
    movabs rcx,0xf6a9d9708f6f23df
    mov    edx,esi
    call start_of_game+251440  # void invoke<void, int>
    jmp L277e4
L28b9a:
    mov    rcx,r13
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L28ba5:
    mov    rcx,QWORD PTR [rsp+0x90]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L28bb2:
    mov    rcx,QWORD PTR [rsp+0xa0]
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
    jmp L28b9a
L28bc9:
    mov    rbx,rax
    jmp L28ba5
    jmp L28bc9
L28bd0:
    mov    rbx,rax
    jmp L28bf3
    mov    rbx,rax
    mov    rcx,r13
    call start_of_game+827136  # std::vector<int, std::allocator<int> >::~vector
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
L28be8:
    mov    rcx,r13
    mov    rbx,rax
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
L28bf3:
    mov    rcx,QWORD PTR [rsp+0x90]
    call start_of_game+831040  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    mov    rcx,rbx
    call start_of_game+207584  # _Unwind_Resume
L28c08:
    mov    rbx,rax
    jmp L28bb2
    jmp L28c08
    jmp L28be8
    jmp L28bd0
    .byte 0x66,0x66,0x2e,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00  # data16 cs nop WORD PTR [rax+rax*1+0x0]
    xchg   ax,ax

# RVA 028c20  ScriptMain()
ScriptMain_28c20:
    sub    rsp,0x28
    call   QWORD PTR [rip+0x1027e6]  # __imp_GetTickCount
    mov    ecx,eax
    call start_of_game+249144  # srand
    call loadConfig_aea0
    mov    eax,DWORD PTR [rip+0xfdb04]  # C+0xda0
    cmp    BYTE PTR [rip+0xfdf55],0x0  # C+0x11f8
    mov    DWORD PTR [rip+0xfc7fb],eax  # g_laser
    jne L28c7f
L28c4b:
    cmp    BYTE PTR [rip+0xfce16],0x0  # C+0xc8
    je L28c70
    mov    ecx,0x5dc
    call   QWORD PTR [rip+0xfdfc9]  # scriptWait
    mov    ecx,0x1
    call setEnabled_179f0
    .byte 0x0f,0x1f,0x80,0x00,0x00,0x00,0x00  # nop    DWORD PTR [rax+0x0]
L28c70:
    call tick_26070
    xor    ecx,ecx
    call   QWORD PTR [rip+0xfdfab]  # scriptWait
    jmp L28c70
L28c7f:
    lea    rcx,[rip+0xfcbf2]  # g_audio+0x18
    lea    rdx,[rip+0xfccb3]  # g_sfxPath
    call start_of_game+841888  # std::__cxx11::basic_string<char, std::char_traits<char>, std::al
    lea    rcx,[rip+0xfcbc7]  # g_audio
    call start_of_game+271456  # Audio::init
    test   al,al
    je L28cdf
    movss  xmm1,DWORD PTR [rip+0xfdef2]  # C+0x11fc
    mov    rcx,QWORD PTR [rip+0xfcbbf]  # g_audio+0x10
    movss  DWORD PTR [rip+0xfcbdf],xmm1  # g_audio+0x38
    test   rcx,rcx
    je L28cc7
    mov    rax,QWORD PTR [rcx]
    xor    r8d,r8d
    call   QWORD PTR [rax+0x60]
L28cc7:
    mov    rdx,QWORD PTR [rip+0xfcc72]  # g_sfxPath
    lea    rcx,[rip+0xc92a3]  # __data_end__+0x9f78
    call LOG_13b0
    jmp L28c4b
L28cdf:
    lea    rcx,[rip+0xc92ba]  # __data_end__+0x9fa0
    call LOG_13b0
    jmp L28c4b

# RVA 028cf0  __tcf_6
L28cf0:
    lea    rcx,[rip+0xfcca9]  # C
    jmp start_of_game+258352  # Cfg::~Cfg
    nop
    nop
    nop
    nop
