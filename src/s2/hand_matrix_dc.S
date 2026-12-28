#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.shenmue_dc_hand_joint_transform,"ax"
    .align 5
    .global _shenmue_dc_hand_joint_transform
    .type _shenmue_dc_hand_joint_transform,@function
// @verified - d
_shenmue_dc_hand_joint_transform:
    extu.w r5, r5
    fschg 
    mov #-0x8, r0
    lds r5,FPUL
    fsca FPUL, dr2
    extu.w r4, r4
    mov r15, r3
    and r0, r15
    mova .Lhand_joint_transform_constants, r0
    lds r4,FPUL
    fsca FPUL, dr8
    fldi0 fr7
    mov r0, r1
    fmov.s fr4, @-r0
    extu.w r6, r6
    fmov.s fr12, @-r15
    nop 
    lds r6,FPUL
    fsca FPUL, dr4
    fmov.s @r1, fr0
    nop 
    fmov.s fr14, @-r15
    nop 
    fmov.s @r1, fr10
    nop 
    fmov fr8, fr12
    nop 
    fmov.s fr6, @-r0
    fmul fr2, fr8
    fmov fr10, fr14
    fmul fr2, fr13
    fneg fr2
    fsub fr4, fr1
    flds fr5, FPUL
    fipr fv8, fv4
    fsts FPUL, fr0
    nop 
    fldi0 fr6
    nop 
    flds fr3, FPUL
    fipr fv0, fv8
    fsts FPUL, fr10
    fipr fv12, fv0
    fneg fr1
    fipr fv4, fv12
    fmov fr6, fr4
    nop 
    fsts FPUL, fr6
    fadd fr11, fr4
    fldi0 fr7
    fmul fr12, fr6
    fsts FPUL, fr12
    fmul fr9, fr10
    fmov fr2, fr8
    fmul fr12, fr0
    flds fr15, FPUL
    fmul fr12, fr1
    fsts FPUL, fr8
    ftrv xmtrx, fv4
    fldi0 fr3
    fneg fr9
    fldi0 fr11
    fmov.s @r0+, fr14
    ftrv xmtrx, fv0
    fmov.s @r0+, fr12
    fldi1 fr15
    ftrv xmtrx, fv8
    ftrv xmtrx, fv12
    fmov.s @r15+, fr15
    fmov.s @r15+, fr13
    mov r3, r15
    fschg 
    rts 
    frchg 
    .size _shenmue_dc_hand_joint_transform,.-_shenmue_dc_hand_joint_transform

    .balign 8
.Lhand_joint_transform_scratch:
    .space 16
.Lhand_joint_transform_constants:
    .float 0.0, 0.0

    .macro store_joint_row first, second
    fmov \first, @r4
    add #8, r4
    fmov \second, @r4
    add #8, r4
    .endm

    .macro finish_joint_matrix
    ftrv xmtrx, fv12
    store_joint_row dr8, dr10
    store_joint_row dr12, dr14
    fmov @r15+, dr14
    fmov @r15+, dr12
    fschg
    rts
    mov r7, r15
    .endm

    .align 5
    .global _PublishHandJointMatrix__Q27shenmue2s2l
    .type _PublishHandJointMatrix__Q27shenmue2s2l,@function
_PublishHandJointMatrix__Q27shenmue2s2l:
    mova .Ljoint_translation_end, r0
    fschg
    mov r15, r7
    mov.l .Ljoint_positions, r1
    mov #-8, r6
    mov.l .Ljoint_matrices, r2
    and r6, r15
    mov.l .Ljoint_cursor, r3
    shll2 r4
    fmov dr12, @-r15
    mov r4, r6
    fmov dr14, @-r15
    shll r4
    mov.l @r1, r1
    add r4, r6
    mov.l @r2, r2
    shll r4
    mov.l @r3, r5
    shll2 r4
    fmov xd14, @-r0
    add r1, r6
    fmov xd12, @-r0
    add r2, r4
    mov.l @r0+, r1
    add #32, r5
    mov.l @r0+, r2
    add #12, r6
    mov.l @r0+, r3
    mov #7, r0
    mov.l r3, @-r6
    tst r0, r5
    mov.l r2, @-r6
    bf/s .Ljoint_unaligned
    mov.l r1, @-r6

    fmov @r5+, dr0
    fmov @r5+, dr2
    fmov @r5+, dr4
    fmov @r5+, dr6
    ftrv xmtrx, fv0
    fmov @r5+, dr8
    fmov @r5+, dr10
    fmov @r5+, dr12
    fmov @r5+, dr14
    ftrv xmtrx, fv4
    store_joint_row dr0, dr2
    ftrv xmtrx, fv8
    store_joint_row dr4, dr6
    finish_joint_matrix

.Ljoint_unaligned:
    fschg
    fmov @r5+, fr0
    fmov @r5+, fr1
    fmov @r5+, fr2
    fmov @r5+, fr3
    fmov @r5+, fr4
    fmov @r5+, fr5
    ftrv xmtrx, fv0
    fmov @r5+, fr6
    fmov @r5+, fr7
    fmov @r5+, fr8
    fmov @r5+, fr9
    ftrv xmtrx, fv4
    fmov @r5+, fr10
    fmov @r5+, fr11
    fmov @r5+, fr12
    fmov @r5+, fr13
    fmov @r5+, fr14
    fmov @r5+, fr15
    fschg
    ftrv xmtrx, fv8
    store_joint_row dr0, dr2
    store_joint_row dr4, dr6
    finish_joint_matrix
    .size _PublishHandJointMatrix__Q27shenmue2s2l,.-_PublishHandJointMatrix__Q27shenmue2s2l

    .align 2
.Ljoint_positions:
    .long __Q27shenmue2s2.g_handPoseJointPositions
.Ljoint_cursor:
    .long __Q27shenmue2s2.g_handPoseJointCursor
.Ljoint_matrices:
    .long __Q27shenmue2s2.g_handPoseMatrixOutput
    .balign 8
.Ljoint_translation:
    .space 16
.Ljoint_translation_end:
#endif
