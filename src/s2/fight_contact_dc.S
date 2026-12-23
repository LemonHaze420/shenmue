    .section .rodata.contact,"a",@progbits
    .align 2
.Ldistance:
    .float 0.8

    .text
    .align 2

    .macro participants first, second
    mov #16,r0
    mulu.w r0,r5
    sts macl,r5
    add r4,r5
    mulu.w r0,r6
    mov #4,r0
    mov.l @(r0,r5),\first
    sts macl,r6
    add r4,r6
    mov.l @(r0,r6),\second
    .endm

    .macro test_ready_state group, locked, free
    mov #8,r0
    mov.l @(r0,\group),r2
    tst r2,r2
    bt/s \free
    .ifc \group,r9
    nop
    .else
    mov #0,r3
    .endif
    mov #68,r0
    mov.b @(r0,r2),r0
    cmp/eq #3,r0
    bt \locked
    cmp/eq #4,r0
    bt \locked
    cmp/eq #5,r0
    bf \free
    .endm

    .macro distance_squared kind
    fsub fr0,fr4
    fmul fr7,fr7
    fmov fr4,fr8
    fmul fr8,fr8
    mov.l .Lradius_\kind,r0
    fadd fr8,fr7
    fmov @r0,fr9
    fmov fr9,fr8
    fmul fr9,fr9
    fcmp/gt fr7,fr9
    bt .Lresolve_\kind
    .endm

    .macro scale_separation active, history, id
    .if \active
    mov.l r7,@-r15
    .endif
    mov.l r2,@-r15
    mov.l r1,@-r15
    fmov fr6,@-r15
    fmov fr5,@-r15
    mov r1,r4
    mov r3,r5
    mov.l .Lset_length\@,r0
    jsr @r0
    fmov fr8,fr4
    fmov @r15+,fr5
    fmov @r15+,fr6
    mov.l @r15+,r1
    mov.l @r15+,r2
    .if \active
    mov.l @r15+,r7
    .endif
    fmov @r1,fr1
    bra .Lapply\id
    fmov @r2,fr2
    .align 2
    .if \history
.Lweights\id:
    .long __Q27shenmue2s2.vfclContactMasks + 8
    .endif
.Lset_length\@:
    .long _SetVectorLength__Q37shenmue2dc3sdkPQ27shenmuet8Vector3T1ZfPCQ27shenmuet8Vector3T1Zff
    .endm

    .macro resolve_contact first, second, active
    shll2 r3
    shll2 r3
    mov.l .Lweights\@,r0
    add r3,r0
    fmov @r0+,fr5
    fmov @r0,fr6
    add #-12,r15
    mov r15,r1
    mov r1,r2
    add #8,r2
    add #-12,r15
    mov r15,r3
    mov r3,r4
    add #4,r4
    fldi0 fr0
    fmov fr0,@r4
    add #4,r4
    mov #8,r0
    fmov @(r0,r5),fr1
    fmov @(r0,r6),fr2
    fsub fr2,fr1
    add #4,r0
    fmov @(r0,r5),fr2
    fmov @(r0,r6),fr9
    fcmp/gt fr0,fr7
    bt/s .Lseparated\@
    fsub fr9,fr2
    fmov fr1,@r3
    fmov fr2,@r4
    scale_separation \active, 1, \@

.Lseparated\@:
    fmov fr1,fr10
    fmul fr3,fr10
    fmov fr2,fr9
    fmul fr4,fr9
    fadd fr10,fr9
    fsqrt fr7
    fmov fr3,@r3
    fmov fr4,@r4
    fcmp/gt fr9,fr0
    bt/s .Lcrossing\@
    fsub fr7,fr8
    scale_separation \active, 0, \@

.Lcrossing\@:
    .if \active
    mov.l r7,@-r15
    .endif
    fmov fr6,@-r15
    fmov fr5,@-r15
    fmov fr2,fr0
    fmul fr3,fr0
    fmov fr1,fr10
    fmul fr4,fr10
    fsub fr10,fr0
    mov.l r4,@-r15
    mov.l r3,@-r15
    mov.l r2,@-r15
    mov.l r1,@-r15
    fmov fr8,@-r15
    fmov fr4,@-r15
    fmov fr3,@-r15
    mov.l r3,@-r15
    mov.l r1,@-r15
    mov.l .Latan\@,r0
    fmov fr0,fr4
    jsr @r0
    fmov fr9,fr5
    mov.l .Lhalf_turn\@,r4
    shll r0
    sub r0,r4
    mov.l .Lidentity\@,r0
    jsr @r0
    mov.l r4,@-r15
    mov.l @r15+,r4
    mov.l .Langle_mask\@,r6
    mov.l .Lrotate\@,r0
    jsr @r0
    and r6,r4
    mov.l @r15+,r1
    mov.l @r15+,r3
    mov.l .Ltransform\@,r0
    mov r3,r4
    jsr @r0
    mov r1,r5
    fmov @r15+,fr3
    fmov @r15+,fr4
    fmov @r15+,fr8
    mov.l @r15+,r1
    mov.l @r15+,r2
    mov.l @r15+,r3
    fmov @r1,fr5
    fmov @r2,fr6
    fsub fr3,fr5
    fsub fr4,fr6
    mov.l r3,@-r15
    fmov fr6,@-r15
    fmov fr5,@-r15
    mov.l .Llength\@,r0
    mov r3,r4
    mov r1,r5
    jsr @r0
    fmov fr8,fr4
    fmov @r15+,fr5
    fmov @r15+,fr6
    mov.l @r15+,r3
    mov.l @r15+,r4
    fmov @r3,fr1
    fmov @r4,fr2
    fadd fr5,fr1
    fadd fr6,fr2
    fmov @r15+,fr5
    fmov @r15+,fr6
    .if \active
    mov.l @r15+,r7
    .endif

.Lapply\@:
    fmov fr5,fr4
    fmul fr1,fr4
    fmul fr2,fr5
    fmul fr6,fr1
    fmul fr6,fr2
    fneg fr1
    fneg fr2
    fmov fr2,@-r15
    fmov fr1,@-r15
    mov.l .Lmove_ready\@,r0
    jsr @r0
    mov \first,r4
    fmov @r15+,fr1
    fmov @r15+,fr2
    .if \active
    mov.l .Lmove_active\@,r0
    mov \second,r4
    fmov fr1,fr4
    jsr @r0
    fmov fr2,fr5
    add #24,r15
    lds.l @r15+,pr
    rts
    mov.l @r15+,r14
    .else
    fmov fr1,fr4
    mov.l .Lmove_ready\@,r0
    fmov fr2,fr5
    jsr @r0
    mov \second,r4
    add #24,r15
    mov.l @r15+,r9
    lds.l @r15+,pr
    rts
    mov.l @r15+,r8
    .endif

    .align 2
.Latan\@:
    .long _ArcTan2Fixed__Q37shenmue2dc3sdkff
.Lhalf_turn\@:
    .long 0x8000
.Lidentity\@:
    .long _UnitCurrentMatrix__Q27shenmue12matrix_stackv
.Langle_mask\@:
    .long 0xffff
.Lrotate\@:
    .long _RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l
.Ltransform\@:
    .long _Transform__Q27shenmue9Matrix4x4RCQ27shenmuet8Vector3T1ZfRQ27shenmuet8Vector3T1Zf
.Llength\@:
    .long _SetVectorLength__Q37shenmue2dc3sdkPQ27shenmuet8Vector3T1ZfPCQ27shenmuet8Vector3T1Zff
.Lmove_ready\@:
    .long _MoveReadyEnemy__Q27shenmue2s2PQ37shenmue2s26FCMG_tff
    .if \active
.Lmove_active\@:
    .long _vfclMoveEntityWithContactHistory__Q27shenmue2s2PQ37shenmue2s223FightActorRuntimePrefixff
    .endif
    .endm

    .global _ResolveReadyActive__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll
    .type _ResolveReadyActive__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll,@function
_ResolveReadyActive__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll:
    mov.l r14,@-r15
    sts.l pr,@-r15
    participants r7, r14
    mov.w .Lflags,r0
    mov.l @(r0,r14),r1
    mov.l .Lignore_mask,r2
    tst r1,r2
    bt .Ltest_active
    lds.l @r15+,pr
    rts
    mov.l @r15+,r14

.Lflags:
    .short 0x32c
    .align 2
.Lignore_mask:
    .long 0xc0000

.Ltest_active:
    test_ready_state r7, .Lhold_ready, .Ltest_flags
.Lhold_ready:
    bra .Lactive_position
    mov #1,r3
.Ltest_flags:
    mov.l .Lhold_flag,r2
    tst r1,r2
    bt .Ltest_partner
    bra .Lactive_position
    mov #2,r3
.Lhold_flag:
    .long 0x10000

.Ltest_partner:
    mov.w .Lpartner,r0
    mov.l @(r0,r14),r1
    tst r1,r1
    bt .Ltest_motion
    bra .Lactive_position
    mov #2,r3
.Lpartner:
    .short 0x844

.Ltest_motion:
    mov.w .Lmotion,r0
    mov.l @(r0,r14),r1
    mov.w .Lmotion_mask,r2
    tst r1,r2
    bt .Lactive_position
    mov #2,r3
.Lactive_position:
    mov #12,r0
    fmov @(r0,r7),fr3
    mov.w .Lposition_x,r0
    fmov @(r0,r14),fr4
    fsub fr4,fr3
    mov #20,r0
    fmov fr3,fr7
    fmov @(r0,r7),fr4
    mov.w .Lposition_z,r0
    fmov @(r0,r14),fr0
    distance_squared active
    lds.l @r15+,pr
    rts
    mov.l @r15+,r14

.Lmotion:
    .short 0x33c
.Lmotion_mask:
    .short 0xc00
.Lposition_x:
    .short 0xec
.Lposition_z:
    .short 0xf4
    .align 2
.Lradius_active:
    .long .Ldistance

.Lresolve_active:
    resolve_contact r7, r14, 1
    .size _ResolveReadyActive__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll, .-_ResolveReadyActive__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll

    .global _ResolveReadyReady__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll
    .type _ResolveReadyReady__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll,@function
_ResolveReadyReady__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll:
    mov.l r8,@-r15
    sts.l pr,@-r15
    mov.l r9,@-r15
    participants r8, r9
    test_ready_state r8, .Lfirst_locked, .Ltest_second
.Lfirst_locked:
    mov #1,r3
.Ltest_second:
    test_ready_state r9, .Lsecond_locked, .Lready_position
.Lsecond_locked:
    mov #1,r0
    cmp/eq r0,r3
    bf .Lhold_second
    mov.l @r15+,r9
    lds.l @r15+,pr
    rts
    mov.l @r15+,r8

.Lhold_second:
    mov #2,r3
.Lready_position:
    mov #12,r0
    fmov @(r0,r8),fr3
    fmov @(r0,r9),fr4
    fsub fr4,fr3
    mov #20,r0
    fmov fr3,fr7
    fmov @(r0,r8),fr4
    fmov @(r0,r9),fr0
    distance_squared ready
    mov.l @r15+,r9
    lds.l @r15+,pr
    rts
    mov.l @r15+,r8
    .align 2
.Lradius_ready:
    .long .Ldistance

.Lresolve_ready:
    resolve_contact r8, r9, 0
    .size _ResolveReadyReady__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll, .-_ResolveReadyReady__Q27shenmue2s2PQ37shenmue2s218VFCLParticipantTmpll

    .type .Lreturn,@function
.Lreturn:
    rts
    nop
    .size .Lreturn, .-.Lreturn
