#include "platform/dc/packed_float.inc"

    .section .text.face_morph,"ax",@progbits
    .align 2

    .global _ApplyFaceMorphWeights
    .type _ApplyFaceMorphWeights,@function
_ApplyFaceMorphWeights:
    mov.l @r15,r1
    mov.l r8,@-r15
    mov.l r9,@-r15
    sts.l fpscr,@-r15
    mov #4,r3
    shll16 r3
    mov.l @r15,r0
    or r3,r0
    lds r0,fpscr
    mov.l @(0,r7),r2
    mov.l @(8,r7),r3
    mov.l @(4,r7),r7
    add #12,r4
.Lvertex:
    mov.l @r2+,r9
    fldi0 fr1
    tst r9,r9
    fmov fr1,fr2
    bt/s .Lbase_position
    fmov fr1,fr3
.Lweight:
    mov.l @r7+,r0
    fmov.s @r3+,fr0
    mov r0,r8
    shll r0
    add r8,r0
    shll2 r0
    add r6,r0
    fmov.s @r0+,fr4
    fmov.s @r0+,fr5
    fmac fr0,fr4,fr1
    fmov.s @r0,fr6
    fmac fr0,fr5,fr2
    dt r9
    bf/s .Lweight
    fmac fr0,fr6,fr3
.Lbase_position:
    fmov.s @r5+,fr4
    fmov.s @r5+,fr5
    fmov.s @r5+,fr6
    fadd fr4,fr1
    fadd fr6,fr3
    fadd fr5,fr2
    fmov.s fr3,@-r4
    fmov.s fr2,@-r4
    fmov.s fr1,@-r4
    dt r1
    bf/s .Lvertex
    add #24,r4
    lds.l @r15+,fpscr
    mov.l @r15+,r9
    rts
    mov.l @r15+,r8
    .size _ApplyFaceMorphWeights,.-_ApplyFaceMorphWeights

    .global _CompareFaceMorphPositions
    .type _CompareFaceMorphPositions,@function
_CompareFaceMorphPositions:
    xor r0,r0
    mov #1,r1
.Lcompare:
    cmp/pl r4
    bf .Lcompared
    fmov.s @r5+,fr0
    fmov.s @r5+,fr1
    fmov.s @r5+,fr2
    add #-1,r4
    fmov.s @r6+,fr3
    fmov.s @r6+,fr4
    fmov.s @r6+,fr5
    fcmp/eq fr0,fr3
    bf .Lchanged
    fcmp/eq fr1,fr4
    bf .Lchanged
    fcmp/eq fr2,fr5
    bf .Lchanged
    mov.b r0,@r7
    bra .Lcompare
    add #1,r7
.Lchanged:
    mov.b r1,@r7
    bra .Lcompare
    add #1,r7
.Lcompared:
    rts
    nop
    .size _CompareFaceMorphPositions,.-_CompareFaceMorphPositions

    .macro project_axis dst
    fmov.s @r4+,fr0
    fmov fr1,\dst
    fmul fr0,\dst
    fmov.s @r4+,fr0
    fmac fr0,fr2,\dst
    fmov.s @r4+,fr0
    fmac fr0,fr3,\dst
    .endm

    .align 2
    .type _AimFaceJoint,@function
_AimFaceJoint:
    mov r4,r0
    fmov.s @r5+,fr1
    add #48,r0
    fmov.s @r5+,fr2
    fmov.s @r0+,fr0
    fmov.s @r5+,fr3
    fsub fr0,fr1
    fmov.s @r0+,fr0
    fsub fr0,fr2
    fmov.s @r0+,fr0
    fsub fr0,fr3
    project_axis fr5
    add #4,r4
    project_axis fr4
    add #4,r4
    project_axis fr6
    fmov fr4,fr2
    fmov fr5,fr0
    fmul fr4,fr2
    fmac fr0,fr5,fr2
    fmov fr2,fr3
    fsqrt fr3
    fmov fr6,fr0
    fmac fr0,fr6,fr2
    fldi1 fr1
    fsqrt fr2
    fldi0 fr0
    fmov.s fr2,@-r15
    sts.l pr,@-r15
    fcmp/gt fr0,fr2
    bf .Lzero_distance
    fmov fr1,fr7
    fmov fr3,fr8
    fdiv fr2,fr7
    fneg fr6
    fmul fr7,fr8
    fmov.s fr8,@-r15
    fmul fr7,fr6
    bra .Lrotate_aim
    fmov.s fr6,@-r15
.Lzero_distance:
    fmov.s fr1,@-r15
    fmov.s fr0,@-r15
.Lrotate_aim:
    fcmp/gt fr0,fr3
    bf .Lvertical
    fdiv fr3,fr1
    fmul fr1,fr5
    bra .Laim_z
    fmul fr1,fr4
.Lvertical:
    fmov fr1,fr5
    fmov fr0,fr4
.Laim_z:
    mov.l .Laim_rotate_z,r0
    jsr @r0
    nop
    fmov.s @r15+,fr4
    mov.l .Laim_rotate_y,r0
    jsr @r0
    fmov.s @r15+,fr5
    lds.l @r15+,pr
    rts
    fmov.s @r15+,fr0
    .align 2
.Laim_rotate_z:
    .long _RotateZSinCos__Q27shenmue12matrix_stackff
.Laim_rotate_y:
    .long _RotateYSinCos__Q27shenmue12matrix_stackff
    .size _AimFaceJoint,.-_AimFaceJoint

    .type _SolveFaceJoint,@function
_SolveFaceJoint:
    add #40,r6
    sts.l pr,@-r15
    fmov.s @r6,fr4
    mov.l r5,@-r15
    bsr _AimFaceJoint
    fmov.s fr4,@-r15
    fldi0 fr5
    mov.l .Ltranslate_joint,r1
    fmov.s @r15+,fr4
    jsr @r1
    fmov fr5,fr6
    mov.l .Ljoint_position,r0
    jsr @r0
    mov.l @r15+,r4
    lds.l @r15+,pr
    rts
    xor r0,r0
    .align 2
.Ltranslate_joint:
    .long _preTranslate__Q27shenmue9Matrix4x4fff
.Ljoint_position:
    .long _GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf
    .size _SolveFaceJoint,.-_SolveFaceJoint

    .macro limit_cosine value, bound, lhs, rhs
    fcmp/gt \lhs,\rhs
    bf .Llimited\@
    fmov \bound,\value
.Llimited\@:
    .endm

    .type _SolveFaceJointPair,@function
_SolveFaceJointPair:
    add #40,r6
    sts.l pr,@-r15
    fmov.s @r6+,fr4
    mov.l r5,@-r15
    fmov.s @r6+,fr5
    add #40,r7
    fmov.s fr5,@-r15
    fmov.s @r7+,fr6
    fmov.s fr4,@-r15
    fmov.s @r7+,fr5
    fmov.s fr6,@-r15
    bsr _AimFaceJoint
    fmov.s fr5,@-r15
    fmov fr0,fr1
    fmov.s @r15+,fr4
    fmul fr0,fr1
    fmov.s @r15+,fr3
    fmov fr4,fr5
    fmov fr3,fr6
    fmul fr5,fr5
    fmul fr0,fr3
    fmov fr5,fr2
    fmul fr6,fr4
    fadd fr3,fr3
    fmul fr6,fr6
    fadd fr4,fr4
    fsub fr1,fr2
    fadd fr6,fr1
    fldi1 fr0
    fadd fr6,fr2
    fsub fr5,fr1
    fdiv fr4,fr2
    mov.l .Lpair_rotate,r0
    fmov.s @r15+,fr6
    fmov fr0,fr4
    fdiv fr3,fr1
    limit_cosine fr2,fr0,fr0,fr2
    limit_cosine fr1,fr0,fr0,fr1
    fneg fr0
    limit_cosine fr2,fr0,fr2,fr0
    limit_cosine fr1,fr0,fr1,fr0
    fmov fr1,fr5
    fneg fr2
    fmul fr1,fr1
    fmov.s fr2,@-r15
    fsub fr1,fr4
    fmov.s fr6,@-r15
    fsqrt fr4
    jsr @r0
    fneg fr4
    fldi0 fr5
    mov.l .Lpair_translate,r0
    fmov.s @r15+,fr4
    jsr @r0
    fmov fr5,fr6
    fmov.s @r15+,fr5
    fmov fr5,fr1
    fldi1 fr4
    fmul fr1,fr1
    mov.l .Lpair_rotate,r0
    fsub fr1,fr4
    jsr @r0
    fsqrt fr4
    fldi0 fr5
    mov.l .Lpair_translate,r0
    fmov.s @r15+,fr4
    jsr @r0
    fmov fr5,fr6
    mov.l .Lpair_position,r0
    jsr @r0
    mov.l @r15+,r4
    lds.l @r15+,pr
    rts
    xor r0,r0
    .align 2
.Lpair_rotate:
    .long _RotateZSinCos__Q27shenmue12matrix_stackff
.Lpair_translate:
    .long _preTranslate__Q27shenmue9Matrix4x4fff
.Lpair_position:
    .long _GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf
    .size _SolveFaceJointPair,.-_SolveFaceJointPair

    .type _SampleFaceHermiteTrack,@function
_SampleFaceHermiteTrack:
    mov r4,r1
    xor r2,r2
.Lfind_key:
    mov r2,r3
    add r1,r2
    shlr r2
    mov r2,r0
    shll2 r0
    shll r0
    mov.w @(r0,r5),r0
    cmp/ge r6,r0
    bf .Llater_key
    mov r2,r1
    mov r3,r2
.Llater_key:
    mov r2,r3
    add #1,r3
    cmp/gt r3,r1
    bt .Lfind_key
    mov #6,r0
    tst r1,r1
    bf .Lprevious_key
    bra _DecodeFaceKey
    mov.w @(r0,r5),r4
.Lprevious_key:
    mov r1,r2
    add #-1,r2
    shll2 r2
    shll r2
    add r2,r5
    cmp/ge r4,r1
    bf .Lcheck_frame
    bra _DecodeFaceKey
    mov.w @(r0,r5),r4
.Lcheck_frame:
    mov.w @r5,r3
    cmp/eq r6,r3
    bf .Linterpolate
    bra _DecodeFaceKey
    mov.w @(r0,r5),r4
.Linterpolate:
    sts.l pr,@-r15
    add #4,r5
    bsr _DecodeFaceKey
    mov.w @r5+,r4
    fmov fr0,fr4
    bsr _DecodeFaceKey
    mov.w @r5+,r4
    fmov fr0,fr5
    mov.w @r5+,r7
    bsr _DecodeFaceKey
    mov.w @r5+,r4
    fmov fr0,fr6
    add #2,r5
    bsr _DecodeFaceKey
    mov.w @r5,r4
    sub r3,r7
    fmov fr0,fr7
    lds r7,fpul
    sub r3,r6
    float fpul,fr0
    lds r6,fpul
    float fpul,fr1
    lds.l @r15+,pr
    fdiv fr0,fr1
    fmov fr1,fr2
    fmul fr1,fr2
    fmov fr2,fr3
    fmul fr1,fr3
    fsub fr2,fr3
    fmul fr3,fr6
    fsub fr2,fr1
    fadd fr3,fr1
    fmul fr1,fr4
    fadd fr3,fr3
    fsub fr3,fr2
    fmul fr2,fr7
    fldi1 fr1
    fsub fr2,fr1
    fmul fr1,fr5
    fadd fr6,fr4
    fadd fr7,fr5
    fmul fr4,fr0
    rts
    fadd fr5,fr0
    .size _SampleFaceHermiteTrack,.-_SampleFaceHermiteTrack

    .type _DecodeFaceKey,@function
_DecodeFaceKey:
    decode_packed_float .Lface_bias
.Lface_bias:
    .long 0x38000000
    .size _DecodeFaceKey,.-_DecodeFaceKey

    .macro sample_coord
    mov.w @r13+,r5
    mov r8,r6
    shll2 r5
    shll2 r5
    bsr _SampleFaceHermiteTrack
    add r12,r5
    .endm

    .macro joint_rotation joint
    fmov.s @\joint+,fr4
    mov.l .Lpretranslate,r0
    fmov.s @\joint+,fr5
    jsr @r0
    fmov.s @\joint+,fr6
    fmov.s @\joint+,fr1
    fmul fr15,fr1
    ftrc fr1,fpul
    sts fpul,r4
    fmov.s @\joint+,fr1
    fmul fr15,fr1
    ftrc fr1,fpul
    sts fpul,r5
    mov.l .Leuler,r0
    fmov.s @\joint+,fr1
    fmul fr15,fr1
    ftrc fr1,fpul
    jsr @r0
    sts fpul,r6
    .endm

    .global _BuildFaceMorphDeltas
    .type _BuildFaceMorphDeltas,@function
_BuildFaceMorphDeltas:
    mov.l @r15,r1
    mov.l @(4,r15),r2
    mov.l @(8,r15),r3
    mov.l r8,@-r15
    mov.l r9,@-r15
    mov.l r10,@-r15
    mov.l r11,@-r15
    mov.l r12,@-r15
    mov.l r13,@-r15
    mov.l r14,@-r15
    fmov.s fr12,@-r15
    fmov.s fr13,@-r15
    fmov.s fr14,@-r15
    fmov.s fr15,@-r15
    sts.l pr,@-r15
    mov r4,r8
    mov r5,r9
    mov r6,r10
    mov r7,r11
    mov.l .Lpush,r0
    mov r1,r12
    mov r2,r13
    mov r3,r14
    jsr @r0
    mov #0,r4
    add #-12,r14
    mov.l .Langle_scale,r0
    add #-64,r15
    fmov.s @r0,fr15
.Ljoint:
    cmp/pl r9
    bf .Ldone
    mov.w @r13+,r4
    add #-1,r9
    add #24,r14
    tst r4,r4
    bf .Ltracked
    fldi0 fr0
    add #10,r13
    fmov.s fr0,@-r14
    add #48,r11
    fmov.s fr0,@-r14
    add #48,r10
    bra .Ljoint
    fmov.s fr0,@-r14
    .align 2
.Lpush:
    .long _Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.Langle_scale:
    .long .Lradians_to_angle
.Ldone:
    mov.l .Lpop,r0
    add #64,r15
    jsr @r0
    mov #1,r4
    lds.l @r15+,pr
    fmov.s @r15+,fr15
    fmov.s @r15+,fr14
    fmov.s @r15+,fr13
    fmov.s @r15+,fr12
    mov.l @r15+,r14
    mov.l @r15+,r13
    mov.l @r15+,r12
    mov.l @r15+,r11
    mov.l @r15+,r10
    mov.l @r15+,r9
    rts
    mov.l @r15+,r8
    .align 2
.Lpop:
    .long _PopCurrentMatrix__Q27shenmue2s2l

.Ltracked:
    sample_coord
    mov.w @r13+,r4
    fmov fr0,fr12
    sample_coord
    mov.w @r13+,r4
    fmov fr0,fr13
    sample_coord
    mov.l .Lunit,r0
    fmov fr0,fr14
    jsr @r0
    add #16,r10
    joint_rotation r10
    mov.l .Lget_matrix,r0
    add #8,r10
    jsr @r0
    mov r15,r4
    mov.l .Lunit,r0
    jsr @r0
    add #16,r11
    joint_rotation r11
    add #8,r11
    mov r10,r7
    mov r15,r4
    add #-48,r7
    fmov.s fr14,@-r15
    mov.l @(12,r7),r0
    fmov.s fr13,@-r15
    mov r11,r6
    fmov.s fr12,@-r15
    add #-48,r6
    cmp/eq #1,r0
    bf .Ltwo_links
    bsr _SolveFaceJoint
    mov r15,r5
    bra .Lstore_delta
    nop
    .align 2
.Lunit:
    .long _UnitCurrentMatrix__Q27shenmue12matrix_stackv
.Lpretranslate:
    .long _preTranslate__Q27shenmue9Matrix4x4fff
.Leuler:
    .long _SetViewMatrixFromEuler__Q27shenmue9Matrix4x4lll
.Lget_matrix:
    .long _GetMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4
.Ltwo_links:
    bsr _SolveFaceJointPair
    mov r15,r5
.Lstore_delta:
    fmov.s @r15+,fr4
    mov r11,r0
    fmov.s @r15+,fr5
    add #-48,r0
    fmov.s @r15+,fr6
    fmov.s @r0+,fr1
    fmov.s @r0+,fr2
    fsub fr1,fr4
    fmov.s @r0+,fr3
    fsub fr2,fr5
    fsub fr3,fr6
    fmov.s fr6,@-r14
    fmov.s fr5,@-r14
    bra .Ljoint
    fmov.s fr4,@-r14
    .align 2
.Lradians_to_angle:
    .float 10430.3779296875
    .size _BuildFaceMorphDeltas,.-_BuildFaceMorphDeltas

    .macro begin_transition state, divisor, group
    mov.b @\state,r0
    cmp/eq #1,r0
    bf .Lactive\@
    mov #2,r0
    mov.b r0,@\state
    add #5,\state
    mov.w @\state,r0
    lds r0,fpul
    mov.w r0,@r7
    xor r0,r0
    float fpul,fr0
    mov.w r0,@-r7
    fdiv fr0,\divisor
    add #2,r7
    mov #\group,\state
.Lactive\@:
    .endm

    .macro vertex_delta
    add #24,r3
    fmov.s @r1+,fr1
    fmov.s @r2+,fr7
    fmov.s @r1+,fr2
    fsub fr1,fr7
    fmov.s @r2+,fr8
    fmov.s @r1+,fr3
    fsub fr2,fr8
    .endm

    .global _BeginFaceMorphBlend
    .type _BeginFaceMorphBlend,@function
_BeginFaceMorphBlend:
    mov.l r8,@-r15
    mov.l r9,@-r15
    fldi1 fr4
    fmov fr4,fr5
    fmov fr4,fr6
    add #3,r5
    mov #1,r1
    mov.b @r5,r0
    cmp/gt r1,r0
    bf .Lblend_weights
    lds r0,fpul
    float fpul,fr0
    fdiv fr0,fr4
.Lblend_weights:
    add #-2,r5
    add #16,r7
    begin_transition r5,fr5,1
    add #17,r6
    add #4,r7
    begin_transition r6,fr6,0
    add #8,r4
    add #-8,r7
    mov.l @r4,r8
    add #16,r4
    mov.l @r4+,r9
    mov.l @r4+,r1
    mov.l @r4+,r2
    mov.l @r4+,r3
    mov.w r8,@r7
    mov.l r2,@-r7
    mov.l r3,@-r7
    mov.l r1,@-r7
    add #-12,r3
.Lnext_delta:
    cmp/pl r8
    bf .Lend_delta
    mov.b @r9+,r0
    add #-1,r8
    cmp/eq r6,r0
    bt .Lbase_delta
    cmp/eq r5,r0
    bt .Lscaled_delta
    add #24,r1
    add #12,r2
    bra .Lnext_delta
    add #12,r3
.Lbase_delta:
    vertex_delta
    fmul fr6,fr7
    fmov.s @r2+,fr9
    fmul fr6,fr8
    fsub fr3,fr9
    add #12,r1
    fmul fr6,fr9
    fmov.s fr9,@-r3
    fmov.s fr8,@-r3
    bra .Lnext_delta
    fmov.s fr7,@-r3
.Lscaled_delta:
    vertex_delta
    fmov.s @r2+,fr9
    add #12,r1
    fsub fr3,fr9
    fmul fr4,fr9
    fmul fr4,fr8
    fadd fr9,fr3
    fmul fr4,fr7
    fmov.s fr3,@-r2
    fadd fr8,fr2
    fadd fr7,fr1
    fmov.s fr2,@-r2
    fmul fr5,fr9
    fmov.s fr1,@-r2
    fmul fr5,fr8
    add #12,r2
    fmov.s fr9,@-r3
    fmul fr5,fr7
    fmov.s fr8,@-r3
    bra .Lnext_delta
    fmov.s fr7,@-r3
.Lend_delta:
    mov.l @r15+,r9
    rts
    mov.l @r15+,r8
    .size _BeginFaceMorphBlend,.-_BeginFaceMorphBlend

    .macro step_transition
    mov.w @r7,r2
    add #1,r2
    mov.w r2,@r7
    add #2,r7
    mov.w @r7+,r3
    cmp/ge r3,r2
    .endm

    .align 2
    .global _AdvanceFaceMorphBlend
    .type _AdvanceFaceMorphBlend,@function
_AdvanceFaceMorphBlend:
    mov.l r8,@-r15
    mov.l r9,@-r15
    mov.l r10,@-r15
    mov.l r11,@-r15
    mov.l r12,@-r15
    mov.l r13,@-r15
    add #24,r4
    xor r1,r1
    mov.l @r4,r4
    mov.l @r7+,r10
    mov.l @r7+,r11
    mov.l @r7+,r12
    mov.w @r7+,r13
    add #1,r5
    mov #1,r8
    mov.b @r5,r0
    mov r8,r9
    cmp/eq #0,r0
    bt .Lskip_primary
    cmp/eq #3,r0
    bt .Lskip_primary
    step_transition
    bf .Lprimary_delta
    add #2,r5
    mov #1,r2
    mov.b @r5,r0
    add #2,r1
    cmp/ge r0,r2
    bf .Ldisable_primary
    bra .Lsecondary
    shll16 r9
.Lprimary_delta:
    bra .Lsecondary
    shll16 r8
.Lskip_primary:
    add #4,r7
    add #2,r1
.Ldisable_primary:
    shll16 r8
    shll16 r9
.Lsecondary:
    mov #1,r5
    add #17,r6
    shll16 r5
    mov.b @r6,r0
    mov r5,r6
    cmp/eq #0,r0
    bt .Lskip_secondary
    step_transition
    bf .Lsecondary_delta
    add #1,r1
    bra .Lnext_vertex
    xor r5,r5
.Lsecondary_delta:
    bra .Lnext_vertex
    xor r6,r6
.Lskip_secondary:
    add #1,r1
.Lnext_vertex:
    cmp/pl r13
    bf .Lend_blend
    mov.b @r4+,r0
    add #-1,r13
    cmp/eq r5,r0
    bt .Lcopy_vertex
    cmp/eq r6,r0
    bt .Ladvance_vertex
    cmp/eq r8,r0
    bt .Lcopy_vertex
    cmp/eq r9,r0
    bt .Ladvance_vertex
    add #24,r10
    add #12,r11
    bra .Lnext_vertex
    add #12,r12
.Lcopy_vertex:
    add #12,r10
    fmov.s @r12+,fr1
    fmov.s @r12+,fr2
    fmov.s @r12+,fr3
    fmov.s fr3,@-r10
    fmov.s fr2,@-r10
    add #12,r11
    fmov.s fr1,@-r10
    bra .Lnext_vertex
    add #24,r10
.Ladvance_vertex:
    fmov.s @r10+,fr1
    fmov.s @r10+,fr2
    fmov.s @r10+,fr3
    fmov.s @r11+,fr4
    fadd fr4,fr1
    fmov.s @r11+,fr5
    fadd fr5,fr2
    fmov.s @r11+,fr6
    fadd fr6,fr3
    fmov.s fr3,@-r10
    fmov.s fr2,@-r10
    add #12,r12
    fmov.s fr1,@-r10
    bra .Lnext_vertex
    add #24,r10
.Lend_blend:
    mov.l @r15+,r13
    mov.l @r15+,r12
    mov.l @r15+,r11
    mov.l @r15+,r10
    mov.l @r15+,r9
    mov.l @r15+,r8
    rts
    mov r1,r0
    .size _AdvanceFaceMorphBlend,.-_AdvanceFaceMorphBlend
