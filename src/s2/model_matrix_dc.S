#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
    .section .text.am2ModelMatrix,"ax",@progbits
    .align 5

    .macro entry symbol
    .global \symbol
    .type \symbol,@function
\symbol:
    .endm

    .macro end_entry symbol
    .size \symbol,.-\symbol
    .endm

    .macro save_upper_vectors
    fmov fr12,@-r15
    fmov fr13,@-r15
    fmov fr14,@-r15
    fmov fr15,@-r15
    .endm

    .macro store_base
    mova .Lmodel_base_end,r0
    fschg
    fmov xd14,@-r0
    fmov xd12,@-r0
    fmov xd10,@-r0
    fmov xd8,@-r0
    fmov xd6,@-r0
    fmov xd4,@-r0
    fmov xd2,@-r0
    fmov xd0,@-r0
    .endm

    .macro load_base
    mova .Lmodel_base,r0
    fschg
    fmov @r0+,xd0
    fmov @r0+,xd2
    fmov @r0+,xd4
    fmov @r0+,xd6
    fmov @r0+,xd8
    fmov @r0+,xd10
    fmov @r0+,xd12
    fmov @r0+,xd14
    .endm

    .macro load_transform
    fmov @r4+,fr4
    fmov @r4+,fr5
    fmov @r4+,fr6
    fmov @r4+,fr7
    fmov @r4+,fr8
    fmov @r4+,fr9
    fmov @r4+,fr10
    fmov @r4+,fr11
    fmov @r4+,fr12
    fmov @r4+,fr13
    fmov @r4+,fr14
    fmov @r4+,fr15
    .endm

    entry _am2ModelMatrixNullsubA
    rts
    nop
    end_entry _am2ModelMatrixNullsubA

    entry _am2ModelMatrixNullsubB
    rts
    nop
    end_entry _am2ModelMatrixNullsubB

    entry _SetViewMatrixFromEuler__Q27shenmue9Matrix4x4lll
    fmov fr12,@-r15
    extu.w r4,r4
    fmov fr13,@-r15
    extu.w r5,r5
    fmov fr14,@-r15
    extu.w r6,r6
    fmov fr15,@-r15
    mov r4,r0
    or r6,r0
    tst r0,r0
    bt .Lrotation_y
    lds r4,fpul
    fsca fpul,dr12
    lds r5,fpul
    fsca fpul,dr2
    lds r6,fpul
    fsca fpul,dr14
    fmov fr3,fr0
    fmul fr15,fr0
    fmov fr3,fr1
    fmul fr14,fr1
    fmov fr12,fr6
    fmul fr3,fr6
    fmov fr13,fr10
    fmul fr3,fr10
    fmov fr12,fr4
    fmul fr15,fr4
    fmov fr12,fr5
    fmul fr14,fr5
    fmov fr13,fr7
    fmul fr14,fr7
    fmov fr13,fr11
    fmul fr15,fr11
    fmov fr11,fr8
    fmul fr2,fr8
    fadd fr5,fr8
    fmov fr7,fr9
    fmul fr2,fr9
    fsub fr4,fr9
    fmul fr2,fr4
    fsub fr7,fr4
    fmul fr2,fr5
    fadd fr11,fr5
    fldi0 fr3
    fneg fr2
    ftrv xmtrx,fv0
    fldi0 fr7
    ftrv xmtrx,fv4
    fldi0 fr11
    ftrv xmtrx,fv8
    fsub fr12,fr12
    fldi0 fr13
    fsub fr14,fr14
    fldi1 fr15
    ftrv xmtrx,fv12
    bra .Lrotation_done
    frchg
.Lrotation_y:
    tst r5,r5
    bt .Lrotation_done
    lds r5,fpul
    fsca fpul,dr0
    fmov fr1,fr4
    fldi0 fr5
    fmov fr0,fr6
    fneg fr6
    fldi0 fr7
    ftrv xmtrx,fv4
    fmov fr0,fr8
    fldi0 fr9
    fmov fr1,fr10
    fldi0 fr11
    ftrv xmtrx,fv8
    fschg
    fmov dr4,xd0
    fmov dr6,xd2
    fmov dr8,xd8
    fmov dr10,xd10
    fschg
.Lrotation_done:
    fmov @r15+,fr15
    fmov @r15+,fr14
    fmov @r15+,fr13
    rts
    fmov @r15+,fr12
    end_entry _SetViewMatrixFromEuler__Q27shenmue9Matrix4x4lll

    .align 2
    entry _ExtractMatrixEulerAnglesFixed__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1Zl
    sts.l pr,@-r15
    mov.l r14,@-r15
    mov.l r13,@-r15
    mov.l r12,@-r15
    mov.l .Latan2,r14
    mov r5,r13
    mov #8,r0
    fmov fr14,@-r15
    fmov @(r0,r4),fr0
    fmov fr15,@-r15
    fneg fr0
    fldi1 fr1
    fcmp/gt fr0,fr1
    bt/s .Ltest_negative_limit
    mov #16,r0
    add r4,r0
    fmov @r0+,fr4
    jsr @r14
    fmov @r0+,fr5
    mov.w .Lquarter_turn,r1
    bra .Lcheck_quadrants
    xor r2,r2
.Ltest_negative_limit:
    fneg fr1
    fcmp/gt fr1,fr0
    bt/s .Lextract_angles
    add r4,r0
    fmov @r0+,fr4
    fneg fr4
    jsr @r14
    fmov @r0+,fr5
    mov.l .Lnegative_quarter_turn,r1
    bra .Lcheck_quadrants
    xor r2,r2
.Lextract_angles:
    fmov fr0,fr1
    fmul fr0,fr1
    fldi1 fr2
    fsub fr1,fr2
    fsqrt fr2
    add #8,r0
    fmov @r0,fr4
    add #16,r0
    fmov @r0,fr5
    fmov @r4+,fr14
    fmov @r4+,fr15
    fmov fr2,@-r15
    jsr @r14
    fmov fr0,@-r15
    mov r0,r12
    swap.w r12,r12
    fmov @r15+,fr4
    jsr @r14
    fmov @r15+,fr5
    or r0,r12
    fmov fr15,fr4
    jsr @r14
    fmov fr14,fr5
    mov r12,r1
    extu.w r1,r1
    mov r0,r2
    swap.w r12,r0
    extu.w r0,r0
.Lcheck_quadrants:
    mov.l .Lhalf_turn,r4
    cmp/ge r4,r0
    mov r13,r5
    bf .Lstore_rotation
    cmp/ge r4,r2
    bf .Lstore_rotation
    sub r4,r0
    sub r4,r2
    sub r1,r4
    mov r4,r1
.Lstore_rotation:
    fmov @r15+,fr15
    mov.l r0,@(0,r5)
    fmov @r15+,fr14
    mov.l r1,@(4,r5)
    mov.l @r15+,r12
    mov.l @r15+,r13
    mov.l @r15+,r14
    lds.l @r15+,pr
    rts
    mov.l r2,@(8,r5)
.Lquarter_turn:
    .short 0x4000
.Lnegative_quarter_turn:
    .long 0xc000
.Lhalf_turn:
    .long 0x8000
.Latan2:
    .long _ArcTan2Fixed__Q37shenmue2dc3sdkff
    end_entry _ExtractMatrixEulerAnglesFixed__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1Zl

    entry _am2InverseTransformPoint
    save_upper_vectors
    fschg
    fmov xd0,dr0
    mov r4,r5
    fmov xd2,dr2
    fmov xd4,dr4
    fmov xd6,dr6
    fmov xd8,dr8
    fmov xd10,dr10
    fmov xd12,dr12
    fmov xd14,dr14
    bra .Linverse_point
    fschg
    end_entry _am2InverseTransformPoint

    entry _InverseTransformPointByMatrix__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1Zf
    fmov @r4+,fr0
    fmov fr12,@-r15
    fmov @r4+,fr1
    fmov fr13,@-r15
    fmov @r4+,fr2
    fmov fr14,@-r15
    fmov @r4+,fr3
    fmov fr15,@-r15
    load_transform
.Linverse_point:
    fmov @r5+,fr15
    fneg fr12
    fadd fr15,fr12
    fmov @r5+,fr15
    fneg fr13
    fadd fr15,fr13
    fmov @r5+,fr15
    fneg fr14
    fadd fr15,fr14
    fldi0 fr15
    fipr fv12,fv8
    fmov fr11,@-r5
    fipr fv12,fv4
    fmov fr7,@-r5
    fipr fv12,fv0
    fmov @r15+,fr15
    fmov fr3,@-r5
    fmov @r15+,fr14
    fmov @r15+,fr13
    rts
    fmov @r15+,fr12
    end_entry _InverseTransformPointByMatrix__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1Zf

    .align 2
    entry _TransformCharacterPoseByMatrix__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1ZfPQ27shenmuet8Vector3T1Zl
    store_base
    fschg
    fmov fr12,@-r15
    fmov @r4+,fr0
    fmov fr13,@-r15
    fmov @r4+,fr1
    fmov fr14,@-r15
    fmov @r4+,fr2
    fmov fr15,@-r15
    fmov @r4+,fr3
    load_transform
    frchg
    fmov @r5+,fr0
    fldi1 fr3
    fmov @r5+,fr1
    fmov @r5+,fr2
    ftrv xmtrx,fv0
    fschg
    fmov dr0,xd12
    fmov dr2,xd14
    fschg
    sts.l pr,@-r15
    mov.l r6,@-r15
    mov.l r5,@-r15
    mov.l @r6+,r4
    mov.l @r6+,r5
    bsr _SetViewMatrixFromEuler__Q27shenmue9Matrix4x4lll
    mov.l @r6+,r6
    mov.l @r15+,r5
    mov.l @r15+,r6
    lds.l @r15+,pr
    frchg
    load_base
    fschg
    frchg
    store_base
    fschg
    frchg
    fmov fr14,@-r5
    fmov fr13,@-r5
    fmov @r15+,fr15
    fmov fr12,@-r5
    fmov @r15+,fr14
    mov.l .Lmodel_base_ptr,r4
    fmov @r15+,fr13
    mov r6,r5
    bra _ExtractMatrixEulerAnglesFixed__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1Zl
    fmov @r15+,fr12
.Lmodel_base_ptr:
    .long __Q27shenmue2s2.g_modelNodeTransformBase
    end_entry _TransformCharacterPoseByMatrix__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1ZfPQ27shenmuet8Vector3T1Zl

    entry _CaptureModelNodeTransformBase__Q27shenmue2s2v
    store_base
    rts
    fschg
    end_entry _CaptureModelNodeTransformBase__Q27shenmue2s2v

    entry _RestoreModelNodeTransformBase__Q27shenmue2s2v
    load_base
    rts
    fschg
    end_entry _RestoreModelNodeTransformBase__Q27shenmue2s2v

    entry _am2MultiplyModelNodeTransformBase
    mova .Lmodel_base,r0
    fschg
    fmov @r0+,dr0
    fmov @r0+,dr2
    fmov @r0+,dr4
    fmov @r0+,dr6
    ftrv xmtrx,fv0
    fmov @r0+,dr8
    fmov @r0+,dr10
    ftrv xmtrx,fv4
    fmov @r0+,dr12
    fmov @r0+,dr14
    ftrv xmtrx,fv8
    ftrv xmtrx,fv12
    frchg
    rts
    fschg
    end_entry _am2MultiplyModelNodeTransformBase

    .global _am2MultiplyPlaneProjection
    .type _am2MultiplyPlaneProjection,@function
_am2MultiplyPlaneProjection:
    fmov	fr12,@-r15
    fmov	@r5+,fr0
    fmov	fr13,@-r15
    fmov	@r4+,fr8
    fmov	fr14,@-r15
    fmov	@r5+,fr1
    fmov	fr15,@-r15
    fmov	@r4+,fr9
    fmov	@r5+,fr2
    fmov	@r4+,fr10
    fldi0	fr3
    fmov	@r4+,fr4
    fldi0	fr11
    fmov	@r4+,fr5
    fldi0	fr7
    fmov	@r4+,fr6
    fipr	fv0,fv4
    fldi1	fr3
    fdiv	fr7,fr3
    mova	.Lmodel_base_end,r0
    fipr	fv8,fv4
    fmov	fr0,fr12
    fmul	fr3,fr7
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi1	fr15
    fmul	fr7,fr14
    fschg
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fschg
    fneg	fr3
    fmov	fr6,fr7
    fldi1	fr11
    fmov	fr0,fr12
    fmul	fr3,fr7
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi0	fr15
    fmul	fr7,fr14
    fadd	fr11,fr14
    fschg
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fschg
    fmov	fr5,fr7
    fmul	fr3,fr7
    fmov	fr0,fr12
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi0	fr15
    fmul	fr7,fr14
    fadd	fr11,fr13
    fschg
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fschg
    fmov	fr4,fr7
    fmul	fr3,fr7
    fmov	fr0,fr12
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi0	fr15
    fmul	fr7,fr14
    fadd	fr11,fr12
    fschg
    fmov	fr12,fr0
    fmov	fr14,fr2
    fmov	@r0+,fr4
    fmov	@r0+,fr6
    fmov	@r0+,fr8
    fmov	@r0+,fr10
    fmov	@r0+,fr12
    fmov	@r0+,fr14
    fschg
    ftrv	xmtrx,fv0
    ftrv	xmtrx,fv4
    ftrv	xmtrx,fv8
    ftrv	xmtrx,fv12
    frchg
    add	#-12,r5
    fmov	@r5+,fr0
    fmov	@r5+,fr1
    fldi1	fr3
    fmov	@r5+,fr2
    ftrv	xmtrx,fv0
    fschg
    fmov	fr0,fr13
    fmov	fr2,fr15
    fschg
    fmov	@r15+,fr15
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    rts
    fmov	@r15+,fr12
    end_entry _am2MultiplyPlaneProjection

    .align 5
    .global __Q27shenmue2s2.g_modelNodeTransformBase
    .type __Q27shenmue2s2.g_modelNodeTransformBase,@object
__Q27shenmue2s2.g_modelNodeTransformBase:
.Lmodel_base:
    .space 64
.Lmodel_base_end:
    .size __Q27shenmue2s2.g_modelNodeTransformBase,.-__Q27shenmue2s2.g_modelNodeTransformBase
#endif
