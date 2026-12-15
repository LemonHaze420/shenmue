#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.shenmue_dc_hand_calc_skin,"ax"
    .balign 32
    .global _shenmue_dc_hand_calc_skin_no_envelope
    .type _shenmue_dc_hand_calc_skin_no_envelope,@function
    .global _HMT_HandCalcSkin__Q27shenmue2s2PQ37shenmue2s213HandPoseStatePQ27shenmue9Matrix4x4
    .type _HMT_HandCalcSkin__Q27shenmue2s2PQ37shenmue2s213HandPoseStatePQ27shenmue9Matrix4x4,@function
_shenmue_dc_hand_calc_skin_no_envelope:
.Lhand_calc_skin_0:
    mov.l .Lhand_calc_skin_pool_0,r1
    mov.l .Lhand_calc_skin_pool_1,r4
    jsr @r1
    nop
    bra .Lhand_calc_skin_19
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_hand_calc_skin_no_envelope,.-_shenmue_dc_hand_calc_skin_no_envelope
// @verified - d
_HMT_HandCalcSkin__Q27shenmue2s2PQ37shenmue2s213HandPoseStatePQ27shenmue9Matrix4x4:
.Lhand_calc_skin_entry:
    mov.l r8,@-r15
    mov.l r9,@-r15
    mov.l r10,@-r15
    mov.l r11,@-r15
    mov.l r12,@-r15
    mov.l r13,@-r15
    mov.l r14,@-r15
    fmov fr12,@-r15
    fmov fr13,@-r15
    fmov fr14,@-r15
    fmov fr15,@-r15
    sts.l pr,@-r15
    add #-40,r15
    mov.l r4,@(24,r15)
    mov.l r5,@(28,r15)
    mov.l @r4,r14
    mov.l .Lhand_calc_skin_pool_2,r1
    tst r14,r14
    bt .Lhand_calc_skin_0
    jsr @r1
    mov #0,r4
    mov.l @(4,r14),r1
    add #8,r14
    add r1,r14
    mov.l @(4,r14),r12
    add #8,r14
    cmp/pl r12
    bf.s .Lhand_calc_skin_3
    mov.l r14,@(36,r15)
    fldi0 fr1
    add #48,r14
.Lhand_calc_skin_1:
    fmov fr1,@-r14
    fmov fr1,@-r14
    fmov fr1,@-r14
    fmov fr1,@-r14
    fmov fr1,@-r14
    fmov fr1,@-r14
    dt r12
    bf.s .Lhand_calc_skin_1
    add #72,r14
    add #-48,r14
    mov.l @(8,r14),r12
    cmp/pl r12
    bf.s .Lhand_calc_skin_3
    add #12,r14
    mov.l @(36,r15),r7
    mov.l @(28,r15),r8
.Lhand_calc_skin_2:
    mov.l @r14,r6
    mov.l @(4,r14),r13
    cmp/pl r13
    bf.s .Lhand_calc_skin_6
    add #8,r14
    shll2 r6
    shll2 r6
    shll2 r6
    mov.l @r14+,r4
    add r8,r6
    fmov @r14+,fr14
    fschg
    fmov @r6+,fr1
    fmov @r6+,fr3
    fmov @r6+,fr5
    fmov @r6+,fr7
    shll2 r4
    fmov @r6+,fr9
    shll2 r4
    fmov @r6+,fr11
    mov r4,r0
    fmov @r6+,fr13
    shll r4
    fmov @r6+,fr15
    add r4,r0
    fschg
    add r7,r0
    fldi1 fr3
    mov r0,r1
    fmov @r0+,fr0
    add #24,r1
    fmov @r0+,fr1
    fmov @r0+,fr2
    fmov @r1+,fr8
    fmov @r1+,fr9
    ftrv xmtrx,fv0
    fmov @r1+,fr10
    mov r0,r2
    mov.l @r14+,r4
    mov r1,r3
    bra .Lhand_calc_skin_5
    shll2 r4
.Lhand_calc_skin_3:
    bra .Lhand_calc_skin_18
    nop
.Lhand_calc_skin_4:
    fmul fr14,fr4
    fldi1 fr3
    fmul fr14,fr5
    fmov @r0+,fr0
    fmul fr14,fr6
    fmov @r0+,fr1
    fadd fr4,fr11
    fmov @r0+,fr2
    fadd fr5,fr12
    fmov @r14+,fr14
    fadd fr6,fr13
    fmov @r1+,fr8
    ftrv xmtrx,fv0
    mov.l @r14+,r4
    nop
    fmov @r1+,fr9
    nop
    fmov @r1+,fr10
    fmov fr13,@-r3
    mov r0,r2
    fmov fr12,@-r3
    shll2 r4
    fmov fr11,@-r3
    mov r1,r3
.Lhand_calc_skin_5:
    fmul fr14,fr0
    fldi0 fr7
    fmul fr14,fr1
    fmov @r2+,fr4
    fmul fr14,fr2
    fmov @r2+,fr5
    fadd fr0,fr8
    fmov @r2+,fr6
    fadd fr1,fr9
    shll2 r4
    fadd fr2,fr10
    fmov @r3+,fr11
    ftrv xmtrx,fv4
    fmov @r3+,fr12
    mov r4,r0
    fmov @r3+,fr13
    shll r4
    fmov fr10,@-r1
    add r4,r0
    fmov fr9,@-r1
    add r7,r0
    fmov fr8,@-r1
    dt r13
    mov r0,r1
    bf.s .Lhand_calc_skin_4
    add #24,r1
    add #-4,r14
    fmul fr14,fr4
    fmul fr14,fr5
    fmul fr14,fr6
    fadd fr4,fr11
    fadd fr5,fr12
    fadd fr6,fr13
    fmov fr13,@-r3
    fmov fr12,@-r3
    fmov fr11,@-r3
.Lhand_calc_skin_6:
    dt r12
    bf .Lhand_calc_skin_2
    mov.l @(4,r14),r13
    cmp/pl r13
    bt.s .Lhand_calc_skin_7
    mov.l @(36,r15),r4
    mov #1,r1
    add #36,r4
    mov #-24,r0
    mov #-64,r2
    extu.b r2,r2
    bra .Lhand_calc_skin_12
    nop
    bra .Lhand_calc_skin_18
    nop
.Lhand_calc_skin_7:
    add #36,r4
    mov #-24,r0
    mov #1,r1
    mov #-64,r2
    extu.b r2,r2
    mov #2,r7
    tst r7,r13
    bt .Lhand_calc_skin_9
    mov #1,r7
    tst r7,r13
    bt .Lhand_calc_skin_8
    fmov @r4+,fr0
    fmov @r4+,fr1
    fmov @r4+,fr2
    fsub fr3,fr3
    mov.l @(r0,r4),r8
    fipr fv0,fv0
    fsrra fr3
    fmul fr3,fr2
    or r1,r8
    fmul fr3,fr1
    mov.l r8,@(r0,r4)
    fmul fr3,fr0
    fmov fr2,@-r4
    fmov fr1,@-r4
    fmov fr0,@-r4
    add #48,r4
.Lhand_calc_skin_8:
    fmov @r4+,fr0
    fmov @r4+,fr1
    fmov @r4+,fr2
    fsub fr3,fr3
    mov.l @(r0,r4),r8
    fipr fv0,fv0
    fsrra fr3
    fmul fr3,fr2
    or r1,r8
    fmul fr3,fr1
    mov.l r8,@(r0,r4)
    fmul fr3,fr0
    fmov fr2,@-r4
    fmov fr1,@-r4
    fmov fr0,@-r4
    add #48,r4
.Lhand_calc_skin_9:
    mov r4,r7
    fmov @r7+,fr12
    add #48,r4
    fmov @r7+,fr13
    fsub fr15,fr15
    fmov @r7+,fr14
    mov r4,r5
    fmov @r4+,fr0
    add #48,r5
    fmov @r4+,fr1
    fsub fr3,fr3
    fmov @r4+,fr2
    fipr fv12,fv12
    mov.l @(r0,r7),r11
    mov r5,r6
    fmov @r5+,fr4
    fsub fr7,fr7
    fmov @r5+,fr5
    fipr fv0,fv0
    fmov @r5+,fr6
    add #48,r6
    mov.l @(r0,r4),r8
    fsrra fr15
    mov.l @(r0,r5),r9
    mov r6,r12
    fmov @r6+,fr8
    or r1,r11
    fmov @r6+,fr9
    add #48,r12
    fmov @r6+,fr10
    fipr fv4,fv4
    mov.l r11,@(r0,r7)
    or r1,r8
    mov.l @(r0,r6),r10
    or r1,r9
    fldi0 fr11
    fmul fr15,fr14
    shlr2 r13
    fmul fr15,fr13
    fmul fr15,fr12
    fldi0 fr15
    fsrra fr3
    fmov fr14,@-r7
    fmov fr13,@-r7
    dt r13
    fmov fr12,@-r7
    mov r12,r7
    bra .Lhand_calc_skin_11
    fsrra fr7
    mov r4,r5
    fmov @r4+,fr0
    add #48,r5
    fmov @r4+,fr1
    fsub fr3,fr3
    fmov @r4+,fr2
    mov r5,r6
    fmov @r5+,fr4
    add #48,r6
    fmov @r5+,fr5
    fsub fr7,fr7
    fmov @r5+,fr6
    fipr fv0,fv0
    mov.l @(r0,r4),r8
    mov r6,r7
    fmov @r6+,fr8
    add #48,r7
    fmov @r6+,fr9
    fipr fv4,fv4
    mov.l @(r0,r5),r9
    shlr2 r13
    fmov @r6+,fr10
    fsrra fr3
    mov.l @(r0,r6),r10
    or r1,r8
    fldi0 fr11
    or r1,r9
    fldi0 fr15
    dt r13
    bra .Lhand_calc_skin_11
    fsrra fr7
.Lhand_calc_skin_10:
    fsrra fr15
    fmov @r4+,fr0
    or r1,r11
    fmov @r4+,fr1
    add r2,r5
    fmov @r4+,fr2
    nop
    mov.l @(r0,r4),r8
    fsub fr3,fr3
    fldi0 fr7
    fmul fr11,fr10
    fmov @r5+,fr4
    fmul fr11,fr9
    fmov @r5+,fr5
    fmul fr11,fr8
    fmov @r5+,fr6
    fipr fv0,fv0
    mov.l @(r0,r5),r9
    or r1,r8
    mov.l r10,@(r0,r6)
    fmul fr15,fr14
    fmov fr10,@-r6
    fmul fr15,fr13
    fmov fr9,@-r6
    fmul fr15,fr12
    fmov fr8,@-r6
    fipr fv4,fv4
    mov.l r11,@(r0,r7)
    fsrra fr3
    fmov fr14,@-r7
    add r2,r6
    fmov fr13,@-r7
    nop
    fmov fr12,@-r7
    fsrra fr7
    fmov @r6+,fr8
    or r1,r9
    fmov @r6+,fr9
    add r2,r7
    fmov @r6+,fr10
    dt r13
    mov.l @(r0,r6),r10
    fsub fr11,fr11
    fldi0 fr15
.Lhand_calc_skin_11:
    fmul fr3,fr2
    fmov @r7+,fr12
    fmul fr3,fr1
    fmov @r7+,fr13
    fmul fr3,fr0
    fmov @r7+,fr14
    fipr fv8,fv8
    mov.l @(r0,r7),r11
    or r1,r10
    mov.l r8,@(r0,r4)
    fmul fr7,fr6
    fmov fr2,@-r4
    fmul fr7,fr5
    fmov fr1,@-r4
    fmul fr7,fr4
    fmov fr0,@-r4
    fipr fv12,fv12
    mov.l r9,@(r0,r5)
    fsrra fr11
    fmov fr6,@-r5
    add r2,r4
    fmov fr5,@-r5
    bf.s .Lhand_calc_skin_10
    fmov fr4,@-r5
    fsrra fr15
    or r1,r11
    fmul fr11,fr10
    mov.l r10,@(r0,r6)
    fmul fr11,fr9
    mov.l r11,@(r0,r7)
    fmul fr11,fr8
    fmul fr15,fr14
    fmov fr10,@-r6
    fmul fr15,fr13
    fmov fr9,@-r6
    fmul fr15,fr12
    fmov fr8,@-r6
    fmov fr14,@-r7
    fmov fr13,@-r7
    fmov fr12,@-r7
.Lhand_calc_skin_12:
    add #12,r4
    mov.l @(8,r14),r13
    cmp/pl r13
    bf.s .Lhand_calc_skin_16
    add #12,r14
    mov #3,r7
    tst r7,r13
    bt .Lhand_calc_skin_14
.Lhand_calc_skin_13:
    mov.l @(r0,r4),r8
    or r1,r8
    mov.l r8,@(r0,r4)
    add #48,r4
    dt r13
    bt .Lhand_calc_skin_16
    tst r7,r13
    bf .Lhand_calc_skin_13
.Lhand_calc_skin_14:
    mov r4,r5
    sub r2,r5
    add #48,r5
    mov r5,r6
    add #48,r6
    mov r6,r7
    add #48,r7
    shlr2 r13
.Lhand_calc_skin_15:
    mov.l @(r0,r4),r8
    add r2,r5
    mov.l @(r0,r5),r9
    add r2,r6
    mov.l @(r0,r6),r10
    add r2,r7
    mov.l @(r0,r7),r11
    or r1,r8
    mov.l r8,@(r0,r4)
    or r1,r9
    mov.l r9,@(r0,r5)
    or r1,r10
    mov.l r10,@(r0,r6)
    or r1,r11
    mov.l r11,@(r0,r7)
    dt r13
    bf.s .Lhand_calc_skin_15
    add r2,r4
.Lhand_calc_skin_16:
    mov.l @(4,r14),r13
    cmp/pl r13
    bf.s .Lhand_calc_skin_18
    add #8,r14
    mov.l @r14+,r1
    shll2 r1
    mov.l @(24,r15),r2
    shll2 r1
    mov.l @(36,r15),r7
    mov r1,r6
    mov.l @(20,r2),r4
    shll r1
    add r1,r6
    add #24,r7
    add r7,r6
    bra .Lhand_calc_skin_17
    add #24,r4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.Lhand_calc_skin_17:
    mov.l @r14+,r2
    mov r6,r8
    mov.l @r14+,r1
    add #16,r6
    fmov @r8+,fr0
    nop
    fmov @r6+,fr4
    nop
    fmov @r6+,fr5
    add r4,r2
    fmov @r8+,fr1
    shll2 r1
    fmov @r8+,fr2
    shll2 r1
    fmov @r8+,fr3
    mov r1,r6
    fmov fr5,@-r2
    shll r1
    fmov fr4,@-r2
    add r1,r6
    fmov fr3,@-r2
    add r7,r6
    fmov fr2,@-r2
    dt r13
    fmov fr1,@-r2
    bf.s .Lhand_calc_skin_17
    fmov fr0,@-r2
.Lhand_calc_skin_18:
    mov.l .Lhand_calc_skin_pool_3,r1
    jsr @r1
    mov #1,r4
.Lhand_calc_skin_19:
    add #40,r15
    lds.l @r15+,pr
    fmov @r15+,fr15
    fmov @r15+,fr14
    fmov @r15+,fr13
    fmov @r15+,fr12
    mov.l @r15+,r14
    mov.l @r15+,r13
    mov.l @r15+,r12
    mov.l @r15+,r11
    mov.l @r15+,r10
    mov.l @r15+,r9
    rts
    mov.l @r15+,r8
.Lhand_calc_skin_pool_0:
    .long _DebugLogToFileRemoved__Q27shenmue2s2PCce
.Lhand_calc_skin_pool_1:
    .long .Lhand_calc_skin_no_envelope_text
.Lhand_calc_skin_pool_2:
    .long _Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.Lhand_calc_skin_pool_3:
    .long _PopCurrentMatrix__Q27shenmue2s2l
    .size _HMT_HandCalcSkin__Q27shenmue2s2PQ37shenmue2s213HandPoseStatePQ27shenmue9Matrix4x4,.-.Lhand_calc_skin_entry
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop

    .section .rodata,"a"
    .balign 4
.Lhand_calc_skin_no_envelope_text:
    .string "!!!! HMT_HandCalcSkin:Error:No Envelope Data!!!!\n"

#endif
