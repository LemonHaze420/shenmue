#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_KIND == SHENMUE_KIND_GAMEJAM
    .section .text.clmd,"ax",@progbits
    .align 4
    .global _clmdSolveRows
    .type _clmdSolveRows,@function
    .global FUN_8c04f4a4
    .type FUN_8c04f4a4,@function
    .global FUN_8c04f612
    .type FUN_8c04f612,@function
    .global FUN_8c04f6e2
    .type FUN_8c04f6e2,@function
    .global _clmdUpdateNormals
    .type _clmdUpdateNormals,@function
    .global FUN_8c04f860
    .type FUN_8c04f860,@function
    .global _clmdBindMeshVertices
    .type _clmdBindMeshVertices,@function
    .global _clmdWriteMeshVertices
    .type _clmdWriteMeshVertices,@function
    .global _clmdInverseTransformBindings
    .type _clmdInverseTransformBindings,@function
    .global _clmdTransformBindings
    .type _clmdTransformBindings,@function
    .global FUN_8c04f9cc
    .type FUN_8c04f9cc,@function
    .global FUN_8c04fb96
    .type FUN_8c04fb96,@function
// @verified - d
_clmdSolveRows:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r4,r14
    mov	r5,r8
    mov	r6,r9
    mov	r15,r12
    mov.b	@(5,r14),r0
    add	#-1,r0
    mov	r0,r6
    mov.b	@(6,r14),r0
    mov	r0,r7
    mov	#120,r0
    mov.l	@(r0,r14),r13
    mov	#56,r0
    mul.l	r7,r0
    sts	macl,r0
    add	r0,r13
.Lclmd_36:
    mov.b	@(6,r14),r0
    mov	r0,r7
.Lclmd_3a:
    mov.l	@(40,r13),r0
    mov.l	@(12,r0),r10
    mov.l	@(8,r0),r11
    mov	r10,r0
    mov	r11,r1
    add	#4,r0
    add	#4,r1
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    fmov	@r1+,fr12
    fmov	@r1+,fr13
    fmov	@r1+,fr14
    fsub	fr0,fr12
    fsub	fr1,fr13
    fsub	fr2,fr14
    bsr	FUN_8c04f6e2
    nop
    bsr	FUN_8c04f612
    nop
    mov.l	r6,@-r15
    mov.l	r7,@-r15
    mov	r14,r4
    mov	r12,r5
    bsr	FUN_8c04f9cc
    mov	r13,r6
    mov.l	@r15+,r7
    mov.l	@r15+,r6
    mov	r12,r0
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    mov.l	@(8,r13),r1
    add	#4,r1
    add	#12,r1
    fmov	fr2,@-r1
    fmov	fr1,@-r1
    fmov	fr0,@-r1
    dt	r7
    bf.s	.Lclmd_3a
    add	#56,r13
    mov.l	r6,@-r15
    bsr	FUN_8c04f4a4
    nop
    mov.l	@r15+,r6
    dt	r6
    bf.s	.Lclmd_36
    nop
    add	#12,r15
    lds.l	@r15+,pr
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
    .size _clmdSolveRows,.-_clmdSolveRows
// @verified - d
FUN_8c04f4a4:
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r13,r7
    mov	#56,r1
    mov.b	@(6,r14),r0
    mov	r0,r2
    mul.l	r1,r0
    sts	macl,r0
    sub	r0,r7
    mov.w	@(8,r14),r0
    mov.w	.Lclmd_192,r1
    tst	r1,r0
    bt.s	.Lclmd_1a4
    nop
    mov	r7,r8
    mov.l	.Lclmd_198,r0
    fmov	@r0,fr1
    mov	r2,r3
.Lclmd_da:
    mov.l	@(8,r8),r4
    mov.l	@(52,r8),r5
    add	#4,r4
    mov.l	@(8,r5),r5
    mov.l	.Lclmd_19c,r0
    jsr	@r0
    add	#4,r5
    fadd	fr0,fr1
    dt	r3
    bf.s	.Lclmd_da
    add	#56,r8
    extu.b	r2,r0
    lds	r0,fpul
    float	fpul,fr0
    fdiv	fr0,fr1
    mov	r14,r0
    add	#104,r0
    mov.l	@r0,r0
    add	#56,r0
    fmov	@r0,fr0
    fadd	fr0,fr0
    fcmp/gt	fr0,fr1
    bf	.Lclmd_10a
    fmov	fr0,fr1
.Lclmd_10a:
    fmov	fr1,fr3
    mov	r7,r8
    mov	r2,r3
    mov	r14,r0
    add	#104,r0
    mov.l	@r0,r0
    mov.w	@(4,r0),r0
    mov.w	.Lclmd_194,r1
    and	r1,r0
    mov	r0,r7
.Lclmd_11e:
    mov.l	@(4,r8),r0
    cmp/eq	#0,r0
    bf	.Lclmd_188
    mov.l	@(8,r8),r10
    mov.l	@(48,r8),r11
    mov.l	@(8,r11),r11
    tst	r7,r7
    bt	.Lclmd_134
    mov	r8,r0
    add	#32,r0
    fmov	@r0,fr3
.Lclmd_134:
    mov	r10,r5
    mov	r11,r4
    add	#4,r5
    mov	r15,r6
    add	#4,r4
    bsr	FUN_8c04fb96
    fmov	fr3,fr4
    tst	r7,r7
    bt	.Lclmd_14c
    mov	r8,r0
    add	#36,r0
    fmov	@r0,fr3
.Lclmd_14c:
    mov.l	@(52,r8),r11
    mov.l	@(8,r11),r11
    mov	r10,r5
    mov	r11,r4
    add	#4,r5
    add	#4,r4
    mov	r15,r6
    fmov	fr3,fr4
    bsr	FUN_8c04fb96
    add	#12,r6
    mov	r15,r0
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    fmov	@r0+,fr4
    fmov	@r0+,fr5
    fmov	@r0+,fr6
    fadd	fr4,fr0
    mov.l	.Lclmd_1a0,r1
    fadd	fr5,fr1
    fmov	@r1,fr7
    fadd	fr6,fr2
    add	#4,r10
    fmul	fr7,fr2
    add	#12,r10
    fmul	fr7,fr1
    fmov	fr2,@-r10
    fmul	fr7,fr0
    fmov	fr1,@-r10
    fmov	fr0,@-r10
.Lclmd_188:
    dt	r3
    bf.s	.Lclmd_11e
    add	#56,r8
    bra	.Lclmd_218
    nop
.Lclmd_192:
    .short	0x0080
.Lclmd_194:
    .short	0x0200
    nop
.Lclmd_198:
    .long	.Lclmd_780
.Lclmd_19c:
    .long	_GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1
.Lclmd_1a0:
    .long	.Lclmd_3bc
.Lclmd_1a4:
    mov	r14,r0
    add	#48,r0
    mov	#2,r1
    mul.l	r6,r1
    sts	macl,r1
    add	r1,r0
    mov.w	@r0,r3
    mov	#0,r0
    cmp/eq	r0,r3
    bt.s	.Lclmd_1e2
    nop
    mov	r3,r8
    add	#-1,r8
.Lclmd_1be:
    mov	r7,r0
    mov	#56,r1
    mul.l	r8,r1
    sts	macl,r1
    add	r1,r0
    mov.l	@(8,r0),r5
    add	#4,r5
    mov.l	@(52,r0),r4
    mov.l	@(8,r4),r4
    add	#4,r4
    add	#36,r0
    fmov	@r0,fr4
    mov	r5,r6
    bsr	FUN_8c04fb96
    nop
    cmp/pl	r8
    bt.s	.Lclmd_1be
    add	#-1,r8
.Lclmd_1e2:
    cmp/eq	r2,r3
    bt.s	.Lclmd_218
    nop
    mov	r3,r8
    add	#1,r8
    cmp/ge	r2,r8
    bt.s	.Lclmd_218
    nop
.Lclmd_1f2:
    mov	r7,r0
    mov	#56,r1
    mul.l	r8,r1
    sts	macl,r1
    add	r1,r0
    mov.l	@(48,r0),r4
    mov.l	@(8,r4),r4
    add	#4,r4
    mov.l	@(8,r0),r5
    add	#4,r5
    add	#32,r0
    fmov	@r0,fr4
    mov	r5,r6
    bsr	FUN_8c04fb96
    nop
    add	#1,r8
    cmp/ge	r2,r8
    bf.s	.Lclmd_1f2
    nop
.Lclmd_218:
    add	#24,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r8
    nop
    .size FUN_8c04f4a4,.-FUN_8c04f4a4
// @verified - d
FUN_8c04f612:
    sts.l	pr,@-r15
    mov.w	@(8,r14),r0
    mov	r11,r10
    tst	#64,r0
    bt.s	.Lclmd_238
    nop
    mov	r10,r11
    fldi0	fr12
    fmov	fr12,fr13
    bra	.Lclmd_23a
    fmov	fr12,fr14
.Lclmd_238:
    mov.l	@(12,r13),r11
.Lclmd_23a:
    mov	r14,r0
    add	#104,r0
    mov.l	@r0,r0
    mov	r0,r5
    add	#84,r0
    mov.l	@r0,r3
    mov	r3,r0
    add	#23,r0
    mov.b	@r0,r0
    cmp/pl	r0
    bf	.Lclmd_290
    mov.b	@(5,r14),r0
    mov	r6,r4
    sub	r4,r0
    add	#24,r3
    mov	r0,r4
    mov.b	@r3,r0
    mov	r4,r3
    cmp/hi	r3,r0
    bt	.Lclmd_290
    add	#11,r5
    mov.b	@r5,r0
    cmp/eq	#4,r0
    bf	.Lclmd_28a
    mov	#7,r0
    cmp/ge	r0,r3
    bt	.Lclmd_28a
    mov.b	@(6,r14),r0
    mov	r7,r4
    sub	r4,r0
    mov	r0,r4
    mov	#7,r0
    mov	r4,r3
    cmp/ge	r0,r3
    bt	.Lclmd_28a
    mov	#0,r0
    cmp/ge	r3,r0
    bt	.Lclmd_28a
    bra	.Lclmd_290
    nop
.Lclmd_28a:
    mov	r9,r0
    bra	.Lclmd_292
    nop
.Lclmd_290:
    mov	r8,r0
.Lclmd_292:
    fmov	@r0+,fr3
    mov	r14,r3
    fmov	@r0+,fr4
    add	#104,r3
    fmov	@r0+,fr5
    add	#4,r11
    mov.l	@r3,r3
    fmov	@r11+,fr6
    add	#92,r3
    fmov	@r11+,fr7
    fmov	@r11+,fr8
    mov	r6,r0
    fmov	@r3+,fr0
    mov	r12,r6
    fmov	@r3+,fr1
    add	#12,r6
    fmov	@r3+,fr2
    fadd	fr14,fr5
    mov.l	@(8,r13),r3
    fadd	fr5,fr8
    add	#16,r3
    fmov	fr8,@-r6
    fadd	fr13,fr4
    fmov	@r3+,fr9
    fadd	fr4,fr7
    fmov	@r3+,fr10
    fmov	fr7,@-r6
    fadd	fr12,fr3
    fmov	@r3+,fr11
    fadd	fr3,fr6
    fadd	fr9,fr0
    fmov	fr6,@-r6
    fadd	fr10,fr1
    mov	r13,r5
    fadd	fr11,fr2
    add	#4,r10
    fmov	fr2,@-r3
    mov	r10,r4
    fmov	fr1,@-r3
    add	#28,r5
    fmov	fr0,@-r3
    fmov	@r5,fr4
    bsr	FUN_8c04fb96
    mov	r6,r5
    mov	r0,r6
    lds.l	@r15+,pr
    rts
    nop
    .size FUN_8c04f612,.-FUN_8c04f612
// @verified - d
FUN_8c04f6e2:
    mov.b	@(0,r13),r0
    mov	#-1,r1
    cmp/eq	r0,r1
    bf	.Lclmd_394
    mov.l	@(4,r13),r1
    cmp/pl	r1
    bt	.Lclmd_394
    mov.l	@(8,r13),r4
    mov	r14,r2
    mov.l	.Lclmd_39c,r0
    add	#104,r2
    fmov	@r0,fr8
    mov.l	@r2,r2
    mov	r2,r5
    add	#72,r2
    fmov	@r2,fr4
    fcmp/gt	fr8,fr4
    bf	.Lclmd_368
    add	#60,r5
    fmov	fr4,fr10
    mov	#4,r0
    add	r0,r4
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fsub	fr4,fr0
    fmov	@r5+,fr4
    fsub	fr5,fr1
    fmov	@r5+,fr5
    fsub	fr6,fr2
    fmov	@r5+,fr6
    fldi0	fr3
    fipr	fv0,fv0
    mov.l	.Lclmd_3a0,r0
    fsrra	fr3
    fmov	@r0,fr7
    fdiv	fr10,fr7
    fmul	fr3,fr0
    fmul	fr3,fr1
    fmul	fr3,fr2
    fmov	fr4,fr8
    fmov	fr6,fr9
    fmul	fr7,fr4
    fmul	fr7,fr5
    fmul	fr7,fr6
    fldi0	fr3
    fldi0	fr7
    fipr	fv4,fv0
    mov.l	.Lclmd_3a4,r0
    fmov	@r0,fr0
    fmul	fr0,fr3
    fadd	fr0,fr3
    fmul	fr3,fr8
    fmul	fr3,fr9
    fadd	fr8,fr12
    fadd	fr9,fr14
.Lclmd_368:
    mov.w	@(8,r14),r0
    mov.w	.Lclmd_398,r1
    tst	r1,r0
    bf	.Lclmd_3ac
    mov	r14,r1
    add	#104,r1
    mov.l	@r1,r0
    add	#84,r0
    mov.l	@r0,r1
    add	#25,r1
    mov.b	@r1,r0
    mov	#12,r1
    mul.l	r0,r1
    sts	macl,r1
    mov.l	.Lclmd_3a8,r0
    add	r1,r0
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmul	fr0,fr12
    fmov	@r0+,fr2
    fmul	fr1,fr13
    fmul	fr2,fr14
.Lclmd_394:
    rts
    nop
.Lclmd_398:
    .short	0x0080
    nop
.Lclmd_39c:
    .long	.Lclmd_780
.Lclmd_3a0:
    .long	.Lclmd_3b8
.Lclmd_3a4:
    .long	.Lclmd_3bc
.Lclmd_3a8:
    .long	.Lclmd_3c0
.Lclmd_3ac:
    mov.l	.Lclmd_3b4,r0
    fmov	@r0,fr0
    bra	.Lclmd_394
    fmul	fr0,fr13
.Lclmd_3b4:
    .long	.Lclmd_3c0
.Lclmd_3b8:
    .long	0x3f800000
.Lclmd_3bc:
    .long	0x3f000000
.Lclmd_3c0:
    .long	0x3f000000
    .long	0x3f000000
    .long	0x3f000000
    .long	0x3f4ccccd
    .long	0x3f266666
    .long	0x3f4ccccd
    .long	0x3e4ccccd
    .long	0x3dcccccd
    .long	0x3e4ccccd
    .long	0x3f800000
    .long	0x3f800000
    .long	0x3f800000
    .size FUN_8c04f6e2,.-FUN_8c04f6e2
// @verified - d
_clmdUpdateNormals:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    mov.w	@(8,r4),r0
    mov	r0,r11
    mov.b	@(5,r4),r0
    add	#-1,r0
    mov	r0,r8
    mov.b	@(6,r4),r0
    mov	r0,r9
    mul.l	r9,r8
    sts	macl,r0
    mov	r0,r8
    mov	#120,r0
    mov.l	@(r0,r4),r10
    mov	#56,r0
    mul.l	r9,r0
    sts	macl,r0
    add	r0,r10
.Lclmd_41a:
    mov.l	@(48,r10),r0
    mov.l	@(40,r10),r4
    mov.l	@(8,r4),r4
    mov.l	@(8,r10),r5
    cmp/eq	#0,r0
    bt	.Lclmd_42c
    mov	r4,r6
    bra	.Lclmd_430
    mov.l	@(8,r0),r4
.Lclmd_42c:
    mov.l	@(52,r10),r6
    mov.l	@(8,r6),r6
.Lclmd_430:
    add	#4,r5
    add	#4,r4
    mov	r5,r9
    bsr	FUN_8c04f860
    add	#4,r6
    fmov	@r9+,fr3
    fmov	@r9+,fr4
    mov	r11,r0
    fmov	@r9+,fr5
    mov.w	.Lclmd_46e,r1
    tst	r1,r0
    bt	.Lclmd_44e
    fneg	fr0
    fneg	fr1
    fneg	fr2
.Lclmd_44e:
    fadd	fr5,fr2
    add	#12,r9
    fadd	fr4,fr1
    fmov	fr2,@-r9
    fadd	fr3,fr0
    fmov	fr1,@-r9
    fmov	fr0,@-r9
    dt	r8
    bf.s	.Lclmd_41a
    add	#56,r10
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Lclmd_46e:
    .short	0x0100
    .size _clmdUpdateNormals,.-_clmdUpdateNormals
// @verified - d
FUN_8c04f860:
    fmov	@r5+,fr0
    fmov	@r5+,fr1
    fmov	@r5+,fr2
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fmov	@r4+,fr8
    fsub	fr0,fr4
    fmov	@r4+,fr9
    fsub	fr1,fr5
    fmov	@r4+,fr10
    fsub	fr2,fr6
    fsub	fr8,fr0
    fsub	fr9,fr1
    fsub	fr10,fr2
    fmov	fr5,fr8
    fmov	fr6,fr9
    fmul	fr1,fr6
    fmul	fr2,fr5
    fsub	fr5,fr6
    fmov	fr6,fr7
    fmov	fr9,fr6
    fmul	fr4,fr2
    fmov	fr8,fr5
    fmul	fr0,fr6
    fsub	fr6,fr2
    fmul	fr0,fr5
    fmov	fr7,fr0
    fmul	fr1,fr4
    fmov	fr2,fr1
    fsub	fr4,fr5
    fldi0	fr3
    fmov	fr5,fr2
    fipr	fv0,fv0
    mov.l	.Lclmd_4c8,r1
    fmov	@r1,fr7
    fcmp/gt	fr3,fr7
    bt	.Lclmd_4cc
    fsrra	fr3
    fmul	fr3,fr0
    fmul	fr3,fr1
    rts
    fmul	fr3,fr2
    nop
.Lclmd_4c8:
    .long	.Lclmd_780
.Lclmd_4cc:
    fmov	@r1,fr0
    fmov	@r1,fr1
    rts
    fmov	@r1,fr2
    .size FUN_8c04f860,.-FUN_8c04f860
// @verified - d
_clmdBindMeshVertices:
    mov.l	@r4+,r1
    mov	#-1,r2
.Lclmd_4d8:
    mov.l	@r4,r0
    cmp/eq	r2,r0
    bt	.Lclmd_508
    mov.l	@r4+,r2
    mov	r2,r0
    mov.l	@r4+,r3
    shlr2	r0
    add	r5,r3
    fschg
    fmov	@r3+,fr0
    fmov	@r3+,fr2
    fmov	@r3+,fr4
    fschg
    add	#28,r6
    fmov	fr5,@-r6
    fmov	fr4,@-r6
    fmov	fr3,@-r6
    fmov	fr2,@-r6
    fmov	fr1,@-r6
    fmov	fr0,@-r6
    add	#-2,r6
    mov.w	r0,@-r6
    bra	.Lclmd_510
    add	#28,r6
.Lclmd_508:
    mov.w	@(2,r6),r0
    add	#1,r0
    mov.w	r0,@(2,r6)
    add	#8,r4
.Lclmd_510:
    dt	r1
    bf	.Lclmd_4d8
    rts
    nop
    .size _clmdBindMeshVertices,.-_clmdBindMeshVertices
// @verified - d
_clmdWriteMeshVertices:
    mov.l	@r4+,r1
.Lclmd_51a:
    mov.l	@r4+,r2
    mov	r5,r7
    mov.l	@r4+,r3
    add	#4,r7
    mov.l	@r7+,r0
    add	r6,r3
    fmov	@r7+,fr1
    add	#24,r3
    fmov	@r7+,fr2
    fmov	@r7+,fr3
    fmov	@r7+,fr4
    fmov	@r7,fr5
    or	#1,r0
    mov.l	@r4,r7
    fmov	fr5,@-r3
    fmov	fr4,@-r3
    fmov	fr3,@-r3
    fmov	fr2,@-r3
    fmov	fr1,@-r3
    mov.l	r0,@-r3
    cmp/eq	r7,r2
    bt.s	.Lclmd_51a
    dt	r1
    bf.s	.Lclmd_51a
    add	#28,r5
    rts
    nop
    .size _clmdWriteMeshVertices,.-_clmdWriteMeshVertices
// @verified - d
_clmdInverseTransformBindings:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    bra	.Lclmd_566
    mov	#1,r10
    .size _clmdInverseTransformBindings,.-_clmdInverseTransformBindings
// @verified - d
_clmdTransformBindings:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    xor	r10,r10
.Lclmd_566:
    mov	r4,r8
    mov.l	.Lclmd_5d0,r0
    jsr	@r0
    mov	r5,r9
    mov.w	.Lclmd_5ce,r1
    add	r8,r1
    frchg
    fschg
    fmov	@r1+,fr0
    fmov	@r1+,fr2
    fmov	@r1+,fr4
    fmov	@r1+,fr6
    fmov	@r1+,fr8
    fmov	@r1+,fr10
    fmov	@r1+,fr12
    fmov	@r1+,fr14
    frchg
    fschg
    tst	r10,r10
    bt.s	.Lclmd_596
    add	#4,r9
    mov.l	.Lclmd_5d4,r0
    jsr	@r0
    nop
.Lclmd_596:
    mov.l	@(16,r8),r7
.Lclmd_598:
    fmov	@r9+,fr0
    fmov	@r9+,fr1
    fmov	@r9+,fr2
    fldi1	fr3
    ftrv	xmtrx,fv0
    fmov	@r9+,fr4
    fmov	@r9+,fr5
    fmov	@r9+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    fmov	fr6,@-r9
    fmov	fr5,@-r9
    fmov	fr4,@-r9
    fmov	fr2,@-r9
    fmov	fr1,@-r9
    fmov	fr0,@-r9
    dt	r7
    bf.s	.Lclmd_598
    add	#28,r9
    mov.l	.Lclmd_5d8,r0
    jsr	@r0
    nop
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Lclmd_5ce:
    .short	0x0080
.Lclmd_5d0:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.Lclmd_5d4:
    .long	_InvertRigidTransform__Q27shenmue9Matrix4x4
.Lclmd_5d8:
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .size _clmdTransformBindings,.-_clmdTransformBindings
// @verified - d
FUN_8c04f9cc:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    fmov	fr12,@-r15
    mov	r4,r11
    mov.w	.Lclmd_6d8,r10
    add	#104,r11
    mov.l	@r11,r11
    mov.w	@(4,r11),r0
    mov	r0,r11
    mov.l	@(28,r4),r7
    mov.l	@(8,r6),r9
    xor	r8,r8
    mov	#-1,r0
    mov.b	r0,@r6
.Lclmd_5f8:
    mov	#12,r0
    mov	r7,r2
    fmov	@(r0,r7),fr12
    mov	r5,r1
    fmul	fr12,fr12
    fmov	@r1+,fr4
    fmov	@r2+,fr8
    fmov	@r1+,fr5
    fmov	@r2+,fr9
    fmov	@r1+,fr6
    fmov	@r2+,fr10
    fldi0	fr7
    fsub	fr8,fr4
    fldi0	fr11
    fsub	fr9,fr5
    fsub	fr10,fr6
    fipr	fv4,fv4
    fcmp/gt	fr12,fr7
    bt	.Lclmd_6c4
    tst	r10,r11
    bf	.Lclmd_6da
    mov.b	r8,@r6
    mov	r9,r0
    add	#16,r0
    mov	r5,r1
    fmov	@r0+,fr0
    fmov	@r1+,fr4
    fmov	@r0+,fr1
    fmov	@r1+,fr5
    fsub	fr4,fr0
    fmov	@r0+,fr2
    fsub	fr5,fr1
    fmov	@r1+,fr6
    mov	r7,r1
    fmov	@r1+,fr8
    fsub	fr6,fr2
    fmov	@r1+,fr9
    fsub	fr8,fr4
    fmov	@r1+,fr10
    fsub	fr9,fr5
    fsub	fr10,fr6
    fldi0	fr3
    fipr	fv0,fv0
    fldi0	fr7
    fmov	fr3,fr8
    fldi0	fr3
    fipr	fv0,fv4
    fadd	fr7,fr7
    fmov	fr7,fr9
    fldi0	fr7
    fipr	fv4,fv4
    fsub	fr12,fr7
    fmov	fr9,fr3
    fmul	fr8,fr7
    fmul	fr3,fr3
    fadd	fr7,fr7
    fldi0	fr4
    fadd	fr7,fr7
    fneg	fr9
    fsub	fr7,fr3
    fcmp/gt	fr4,fr3
    bf	.Lclmd_6a4
    fsqrt	fr3
    fadd	fr8,fr8
    fsrra	fr8
    fmul	fr8,fr8
    fmov	fr3,fr5
    fadd	fr9,fr5
    fmul	fr8,fr5
    fcmp/gt	fr4,fr5
    bt	.Lclmd_68c
    fmov	fr9,fr5
    fsub	fr3,fr5
    fmul	fr8,fr5
.Lclmd_68c:
    fmul	fr5,fr0
    fmov	@r5+,fr4
    fmul	fr5,fr1
    fmul	fr5,fr2
    fmov	@r5+,fr5
    fmov	@r5+,fr6
    fadd	fr0,fr4
    fadd	fr2,fr6
    fadd	fr1,fr5
    fmov	fr6,@-r5
    fmov	fr5,@-r5
    fmov	fr4,@-r5
.Lclmd_6a4:
    mov.l	r4,@-r15
    mov.l	r5,@-r15
    sts.l	pr,@-r15
    mov	#40,r0
    mov.l	@(r0,r6),r0
.Lclmd_6ae:
    mov.l	@(8,r0),r4
    add	#4,r4
    mov	#28,r0
    fmov	@(r0,r6),fr4
    mov	r6,r0
    bsr	FUN_8c04fb96
    mov	r5,r6
    lds.l	@r15+,pr
    mov.l	@r15+,r5
    mov.l	@r15+,r4
    mov	r0,r6
.Lclmd_6c4:
    add	#1,r8
    mov	#7,r0
    mov.b	@(r0,r4),r3
    cmp/ge	r3,r8
    bf.s	.Lclmd_5f8
    add	#20,r7
    fmov	@r15+,fr12
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Lclmd_6d8:
    .short	0x0400
.Lclmd_6da:
    mov.l	.Lclmd_710,r0
    fmov	@r0,fr0
    fmul	fr0,fr12
    fcmp/gt	fr12,fr7
    bt	.Lclmd_6c4
    fsrra	fr7
    fsqrt	fr12
    mov	r5,r0
    mov	r7,r1
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    fmov	@r0+,fr3
    fmov	@r1+,fr4
    fmov	@r1+,fr5
    fmov	@r1+,fr6
    fmul	fr12,fr7
    fsub	fr4,fr1
    fsub	fr5,fr2
    fsub	fr6,fr3
    fmov	fr7,fr0
    fmac	fr0,fr3,fr6
    fmac	fr0,fr2,fr5
    fmac	fr0,fr1,fr4
    fmov	fr6,@-r0
    fmov	fr5,@-r0
    bra	.Lclmd_6a4
    fmov	fr4,@-r0
.Lclmd_710:
    .long	.Lclmd_720
    nop
    nop
    nop
    nop
    nop
    nop
.Lclmd_720:
    .long	0x3f666666
    .size FUN_8c04f9cc,.-FUN_8c04f9cc
// @verified - d
FUN_8c04fb96:
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    fmov	fr4,fr2
    fmov	@r4+,fr4
    fmov	@r5+,fr8
    fmov	fr4,fr12
    fsub	fr8,fr4
    fmov	@r4+,fr5
    fmov	@r5+,fr9
    fmov	fr5,fr13
    fsub	fr9,fr5
    fmov	@r4+,fr6
    fsub	fr12,fr8
    fmov	@r5+,fr10
    fsub	fr13,fr9
    fmov	fr6,fr14
    fsub	fr10,fr6
    fldi0	fr7
    fsub	fr14,fr10
    fldi0	fr11
    fipr	fv4,fv4
    mov.l	.Lclmd_768,r1
    add	#12,r6
    fmov	@r1,fr1
    fmov	fr7,fr0
    fcmp/gt	fr0,fr1
    bt	.Lclmd_76c
    fsrra	fr0
    fmul	fr2,fr0
    fmac	fr0,fr10,fr14
    fmac	fr0,fr9,fr13
    bra	.Lclmd_76c
    fmac	fr0,fr8,fr12
.Lclmd_768:
    .long	.Lclmd_780
.Lclmd_76c:
    fmov	fr14,@-r6
    fmov	fr13,@-r6
    fmov	fr12,@-r6
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    rts
    fmov	@r15+,fr12
    nop
    nop
    nop
.Lclmd_780:
    .long	0x33d6bf95
.Lclmd_784:
    ocbi	@r4
    dt	r5
    bf.s	.Lclmd_784
    add	#32,r4
    rts
    nop
    .size FUN_8c04fb96,.-FUN_8c04fb96
#else
    .section .text.clmd,"ax",@progbits
    .align 4
    .global _clmdSolveRows
    .type _clmdSolveRows,@function
    .global FUN_8c04f4a4
    .type FUN_8c04f4a4,@function
    .global FUN_8c04f612
    .type FUN_8c04f612,@function
    .global FUN_8c04f6e2
    .type FUN_8c04f6e2,@function
    .global _clmdUpdateNormals
    .type _clmdUpdateNormals,@function
    .global FUN_8c04f860
    .type FUN_8c04f860,@function
    .global _clmdBindMeshVertices
    .type _clmdBindMeshVertices,@function
    .global _clmdWriteMeshVertices
    .type _clmdWriteMeshVertices,@function
    .global _clmdInverseTransformBindings
    .type _clmdInverseTransformBindings,@function
    .global _clmdTransformBindings
    .type _clmdTransformBindings,@function
    .global FUN_8c04f9cc
    .type FUN_8c04f9cc,@function
    .global FUN_8c04fb96
    .type FUN_8c04fb96,@function
// @verified - d
_clmdSolveRows:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r4,r14
    mov	r5,r8
    mov	r6,r9
    mov	r15,r12
    mov.b	@(5,r14),r0
    add	#-1,r0
    mov	r0,r6
    mov.b	@(6,r14),r0
    mov	r0,r7
    mov	#120,r0
    mov.l	@(r0,r14),r13
    mov	#56,r0
    mul.l	r7,r0
    sts	macl,r0
    add	r0,r13
.Lclmd_36:
    mov.b	@(6,r14),r0
    mov	r0,r7
.Lclmd_3a:
    mov.l	@(40,r13),r0
    mov.l	@(12,r0),r10
    mov.l	@(8,r0),r11
    mov	r10,r0
    mov	r11,r1
    add	#4,r0
    add	#4,r1
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    fmov	@r1+,fr12
    fmov	@r1+,fr13
    fmov	@r1+,fr14
    fsub	fr0,fr12
    fsub	fr1,fr13
    fsub	fr2,fr14
    bsr	FUN_8c04f6e2
    nop
    bsr	FUN_8c04f612
    nop
    mov.l	r6,@-r15
    mov.l	r7,@-r15
    mov	r14,r4
    mov	r12,r5
    bsr	FUN_8c04f9cc
    mov	r13,r6
    mov.l	@r15+,r7
    mov.l	@r15+,r6
    mov	r12,r0
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    mov.l	@(8,r13),r1
    add	#4,r1
    add	#12,r1
    fmov	fr2,@-r1
    fmov	fr1,@-r1
    fmov	fr0,@-r1
    dt	r7
    bf.s	.Lclmd_3a
    add	#56,r13
    mov.l	r6,@-r15
    bsr	FUN_8c04f4a4
    nop
    mov.l	@r15+,r6
    dt	r6
    bf.s	.Lclmd_36
    nop
    add	#12,r15
    lds.l	@r15+,pr
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
    .size _clmdSolveRows,.-_clmdSolveRows
// @verified - d
FUN_8c04f4a4:
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r13,r7
    mov	#56,r1
    mov.b	@(6,r14),r0
    mov	r0,r2
    mul.l	r1,r0
    sts	macl,r0
    sub	r0,r7
    mov.w	@(8,r14),r0
    mov.w	.Lclmd_192,r1
    tst	r1,r0
    bt.s	.Lclmd_1a4
    nop
    mov	r7,r8
    mov.l	.Lclmd_198,r0
    fmov	@r0,fr1
    mov	r2,r3
.Lclmd_da:
    mov.l	@(8,r8),r4
    mov.l	@(52,r8),r5
    add	#4,r4
    mov.l	@(8,r5),r5
    mov.l	.Lclmd_19c,r0
    jsr	@r0
    add	#4,r5
    fadd	fr0,fr1
    dt	r3
    bf.s	.Lclmd_da
    add	#56,r8
    extu.b	r2,r0
    lds	r0,fpul
    float	fpul,fr0
    fdiv	fr0,fr1
    mov	r14,r0
    add	#104,r0
    mov.l	@r0,r0
    add	#56,r0
    fmov	@r0,fr0
    fadd	fr0,fr0
    fcmp/gt	fr0,fr1
    bf	.Lclmd_10a
    fmov	fr0,fr1
.Lclmd_10a:
    fmov	fr1,fr3
    mov	r7,r8
    mov	r2,r3
    mov	r14,r0
    add	#104,r0
    mov.l	@r0,r0
    mov.w	@(4,r0),r0
    mov.w	.Lclmd_194,r1
    and	r1,r0
    mov	r0,r7
.Lclmd_11e:
    mov.l	@(4,r8),r0
    cmp/eq	#0,r0
    bf	.Lclmd_188
    mov.l	@(8,r8),r10
    mov.l	@(48,r8),r11
    mov.l	@(8,r11),r11
    tst	r7,r7
    bt	.Lclmd_134
    mov	r8,r0
    add	#32,r0
    fmov	@r0,fr3
.Lclmd_134:
    mov	r10,r5
    mov	r11,r4
    add	#4,r5
    mov	r15,r6
    add	#4,r4
    bsr	FUN_8c04fb96
    fmov	fr3,fr4
    tst	r7,r7
    bt	.Lclmd_14c
    mov	r8,r0
    add	#36,r0
    fmov	@r0,fr3
.Lclmd_14c:
    mov.l	@(52,r8),r11
    mov.l	@(8,r11),r11
    mov	r10,r5
    mov	r11,r4
    add	#4,r5
    add	#4,r4
    mov	r15,r6
    fmov	fr3,fr4
    bsr	FUN_8c04fb96
    add	#12,r6
    mov	r15,r0
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    fmov	@r0+,fr4
    fmov	@r0+,fr5
    fmov	@r0+,fr6
    fadd	fr4,fr0
    mov.l	.Lclmd_1a0,r1
    fadd	fr5,fr1
    fmov	@r1,fr7
    fadd	fr6,fr2
    add	#4,r10
    fmul	fr7,fr2
    add	#12,r10
    fmul	fr7,fr1
    fmov	fr2,@-r10
    fmul	fr7,fr0
    fmov	fr1,@-r10
    fmov	fr0,@-r10
.Lclmd_188:
    dt	r3
    bf.s	.Lclmd_11e
    add	#56,r8
    bra	.Lclmd_218
    nop
.Lclmd_192:
    .short	0x0080
.Lclmd_194:
    .short	0x0200
    nop
.Lclmd_198:
    .long	.Lclmd_800
.Lclmd_19c:
    .long	_GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1
.Lclmd_1a0:
    .long	.Lclmd_3bc
.Lclmd_1a4:
    mov	r14,r0
    add	#48,r0
    mov	#2,r1
    mul.l	r6,r1
    sts	macl,r1
    add	r1,r0
    mov.w	@r0,r3
    mov	#0,r0
    cmp/eq	r0,r3
    bt.s	.Lclmd_1e2
    nop
    mov	r3,r8
    add	#-1,r8
.Lclmd_1be:
    mov	r7,r0
    mov	#56,r1
    mul.l	r8,r1
    sts	macl,r1
    add	r1,r0
    mov.l	@(8,r0),r5
    add	#4,r5
    mov.l	@(52,r0),r4
    mov.l	@(8,r4),r4
    add	#4,r4
    add	#36,r0
    fmov	@r0,fr4
    mov	r5,r6
    bsr	FUN_8c04fb96
    nop
    cmp/pl	r8
    bt.s	.Lclmd_1be
    add	#-1,r8
.Lclmd_1e2:
    cmp/eq	r2,r3
    bt.s	.Lclmd_218
    nop
    mov	r3,r8
    add	#1,r8
    cmp/ge	r2,r8
    bt.s	.Lclmd_218
    nop
.Lclmd_1f2:
    mov	r7,r0
    mov	#56,r1
    mul.l	r8,r1
    sts	macl,r1
    add	r1,r0
    mov.l	@(48,r0),r4
    mov.l	@(8,r4),r4
    add	#4,r4
    mov.l	@(8,r0),r5
    add	#4,r5
    add	#32,r0
    fmov	@r0,fr4
    mov	r5,r6
    bsr	FUN_8c04fb96
    nop
    add	#1,r8
    cmp/ge	r2,r8
    bf.s	.Lclmd_1f2
    nop
.Lclmd_218:
    add	#24,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r8
    nop
    .size FUN_8c04f4a4,.-FUN_8c04f4a4
// @verified - d
FUN_8c04f612:
    sts.l	pr,@-r15
    mov.w	@(8,r14),r0
    mov	r11,r10
    tst	#64,r0
    bt.s	.Lclmd_238
    nop
    mov	r10,r11
    fldi0	fr12
    fmov	fr12,fr13
    bra	.Lclmd_23a
    fmov	fr12,fr14
.Lclmd_238:
    mov.l	@(12,r13),r11
.Lclmd_23a:
    mov	r14,r0
    add	#104,r0
    mov.l	@r0,r0
    mov	r0,r5
    add	#84,r0
    mov.l	@r0,r3
    mov	r3,r0
    add	#23,r0
    mov.b	@r0,r0
    cmp/pl	r0
    bf	.Lclmd_290
    mov.b	@(5,r14),r0
    mov	r6,r4
    sub	r4,r0
    add	#24,r3
    mov	r0,r4
    mov.b	@r3,r0
    mov	r4,r3
    cmp/hi	r3,r0
    bt	.Lclmd_290
    add	#11,r5
    mov.b	@r5,r0
    cmp/eq	#4,r0
    bf	.Lclmd_28a
    mov	#7,r0
    cmp/ge	r0,r3
    bt	.Lclmd_28a
    mov.b	@(6,r14),r0
    mov	r7,r4
    sub	r4,r0
    mov	r0,r4
    mov	#7,r0
    mov	r4,r3
    cmp/ge	r0,r3
    bt	.Lclmd_28a
    mov	#0,r0
    cmp/ge	r3,r0
    bt	.Lclmd_28a
    bra	.Lclmd_290
    nop
.Lclmd_28a:
    mov	r9,r0
    bra	.Lclmd_292
    nop
.Lclmd_290:
    mov	r8,r0
.Lclmd_292:
    fmov	@r0+,fr3
    mov	r14,r3
    fmov	@r0+,fr4
    add	#104,r3
    fmov	@r0+,fr5
    add	#4,r11
    mov.l	@r3,r3
    fmov	@r11+,fr6
    add	#92,r3
    fmov	@r11+,fr7
    fmov	@r11+,fr8
    mov	r6,r0
    fmov	@r3+,fr0
    mov	r12,r6
    fmov	@r3+,fr1
    add	#12,r6
    fmov	@r3+,fr2
    fadd	fr14,fr5
    mov.l	@(8,r13),r3
    fadd	fr5,fr8
    add	#16,r3
    fmov	fr8,@-r6
    fadd	fr13,fr4
    fmov	@r3+,fr9
    fadd	fr4,fr7
    fmov	@r3+,fr10
    fmov	fr7,@-r6
    fadd	fr12,fr3
    fmov	@r3+,fr11
    fadd	fr3,fr6
    fadd	fr9,fr0
    fmov	fr6,@-r6
    fadd	fr10,fr1
    mov	r13,r5
    fadd	fr11,fr2
    add	#4,r10
    fmov	fr2,@-r3
    mov	r10,r4
    fmov	fr1,@-r3
    add	#28,r5
    fmov	fr0,@-r3
    fmov	@r5,fr4
    bsr	FUN_8c04fb96
    mov	r6,r5
    mov	r0,r6
    lds.l	@r15+,pr
    rts
    nop
    .size FUN_8c04f612,.-FUN_8c04f612
// @verified - d
FUN_8c04f6e2:
    mov.b	@(0,r13),r0
    mov	#-1,r1
    cmp/eq	r0,r1
    bf	.Lclmd_394
    mov.l	@(4,r13),r1
    cmp/pl	r1
    bt	.Lclmd_394
    mov.l	@(8,r13),r4
    mov	r14,r2
    mov.l	.Lclmd_39c,r0
    add	#104,r2
    fmov	@r0,fr8
    mov.l	@r2,r2
    mov	r2,r5
    add	#72,r2
    fmov	@r2,fr4
    fcmp/gt	fr8,fr4
    bf	.Lclmd_368
    add	#60,r5
    fmov	fr4,fr10
    mov	#4,r0
    add	r0,r4
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fsub	fr4,fr0
    fmov	@r5+,fr4
    fsub	fr5,fr1
    fmov	@r5+,fr5
    fsub	fr6,fr2
    fmov	@r5+,fr6
    fldi0	fr3
    fipr	fv0,fv0
    mov.l	.Lclmd_3a0,r0
    fsrra	fr3
    fmov	@r0,fr7
    fdiv	fr10,fr7
    fmul	fr3,fr0
    fmul	fr3,fr1
    fmul	fr3,fr2
    fmov	fr4,fr8
    fmov	fr6,fr9
    fmul	fr7,fr4
    fmul	fr7,fr5
    fmul	fr7,fr6
    fldi0	fr3
    fldi0	fr7
    fipr	fv4,fv0
    mov.l	.Lclmd_3a4,r0
    fmov	@r0,fr0
    fmul	fr0,fr3
    fadd	fr0,fr3
    fmul	fr3,fr8
    fmul	fr3,fr9
    fadd	fr8,fr12
    fadd	fr9,fr14
.Lclmd_368:
    mov.w	@(8,r14),r0
    mov.w	.Lclmd_398,r1
    tst	r1,r0
    bf	.Lclmd_3ac
    mov	r14,r1
    add	#104,r1
    mov.l	@r1,r0
    add	#84,r0
    mov.l	@r0,r1
    add	#25,r1
    mov.b	@r1,r0
    mov	#12,r1
    mul.l	r0,r1
    sts	macl,r1
    mov.l	.Lclmd_3a8,r0
    add	r1,r0
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmul	fr0,fr12
    fmov	@r0+,fr2
    fmul	fr1,fr13
    fmul	fr2,fr14
.Lclmd_394:
    rts
    nop
.Lclmd_398:
    .short	0x0080
    nop
.Lclmd_39c:
    .long	.Lclmd_800
.Lclmd_3a0:
    .long	.Lclmd_3b8
.Lclmd_3a4:
    .long	.Lclmd_3bc
.Lclmd_3a8:
    .long	.Lclmd_3c0
.Lclmd_3ac:
    mov.l	.Lclmd_3b4,r0
    fmov	@r0,fr0
    bra	.Lclmd_394
    fmul	fr0,fr13
.Lclmd_3b4:
    .long	.Lclmd_3c0
.Lclmd_3b8:
    .long	0x3f800000
.Lclmd_3bc:
    .long	0x3f000000
.Lclmd_3c0:
    .long	0x3f000000
    .long	0x3f000000
    .long	0x3f000000
    .long	0x3f4ccccd
    .long	0x3f266666
    .long	0x3f4ccccd
    .long	0x3e4ccccd
    .long	0x3dcccccd
    .long	0x3e4ccccd
    .long	0x3f800000
    .long	0x3f800000
    .long	0x3f800000
    .size FUN_8c04f6e2,.-FUN_8c04f6e2
// @verified - d
_clmdUpdateNormals:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    mov.w	@(8,r4),r0
    mov	r0,r11
    mov.b	@(5,r4),r0
    add	#-1,r0
    mov	r0,r8
    mov.b	@(6,r4),r0
    mov	r0,r9
    mul.l	r9,r8
    sts	macl,r0
    mov	r0,r8
    mov	#120,r0
    mov.l	@(r0,r4),r10
    mov	#56,r0
    mul.l	r9,r0
    sts	macl,r0
    add	r0,r10
.Lclmd_41a:
    mov.l	@(48,r10),r0
    mov.l	@(40,r10),r4
    mov.l	@(8,r4),r4
    mov.l	@(8,r10),r5
    cmp/eq	#0,r0
    bt	.Lclmd_42c
    mov	r4,r6
    bra	.Lclmd_430
    mov.l	@(8,r0),r4
.Lclmd_42c:
    mov.l	@(52,r10),r6
    mov.l	@(8,r6),r6
.Lclmd_430:
    add	#4,r5
    add	#4,r4
    mov	r5,r9
    bsr	FUN_8c04f860
    add	#4,r6
    fmov	@r9+,fr3
    fmov	@r9+,fr4
    mov	r11,r0
    fmov	@r9+,fr5
    mov.w	.Lclmd_46e,r1
    tst	r1,r0
    bt	.Lclmd_44e
    fneg	fr0
    fneg	fr1
    fneg	fr2
.Lclmd_44e:
    fadd	fr5,fr2
    add	#12,r9
    fadd	fr4,fr1
    fmov	fr2,@-r9
    fadd	fr3,fr0
    fmov	fr1,@-r9
    fmov	fr0,@-r9
    dt	r8
    bf.s	.Lclmd_41a
    add	#56,r10
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Lclmd_46e:
    .short	0x0100
    .size _clmdUpdateNormals,.-_clmdUpdateNormals
// @verified - d
FUN_8c04f860:
    fmov	@r5+,fr0
    fmov	@r5+,fr1
    fmov	@r5+,fr2
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fmov	@r4+,fr8
    fsub	fr0,fr4
    fmov	@r4+,fr9
    fsub	fr1,fr5
    fmov	@r4+,fr10
    fsub	fr2,fr6
    fsub	fr8,fr0
    fsub	fr9,fr1
    fsub	fr10,fr2
    fmov	fr5,fr8
    fmov	fr6,fr9
    fmul	fr1,fr6
    fmul	fr2,fr5
    fsub	fr5,fr6
    fmov	fr6,fr7
    fmov	fr9,fr6
    fmul	fr4,fr2
    fmov	fr8,fr5
    fmul	fr0,fr6
    fsub	fr6,fr2
    fmul	fr0,fr5
    fmov	fr7,fr0
    fmul	fr1,fr4
    fmov	fr2,fr1
    fsub	fr4,fr5
    fldi0	fr3
    fmov	fr5,fr2
    fipr	fv0,fv0
    mov.l	.Lclmd_4c8,r1
    fmov	@r1,fr7
    fcmp/gt	fr3,fr7
    bt	.Lclmd_4cc
    fsrra	fr3
    fmul	fr3,fr0
    fmul	fr3,fr1
    rts
    fmul	fr3,fr2
    nop
.Lclmd_4c8:
    .long	.Lclmd_800
.Lclmd_4cc:
    fmov	@r1,fr0
    fmov	@r1,fr1
    rts
    fmov	@r1,fr2
    .size FUN_8c04f860,.-FUN_8c04f860
// @verified - d
_clmdBindMeshVertices:
    mov.l	@r4+,r1
    mov	#-1,r2
.Lclmd_4d8:
    mov.l	@r4,r0
    cmp/eq	r2,r0
    bt	.Lclmd_508
    mov.l	@r4+,r2
    mov	r2,r0
    mov.l	@r4+,r3
    shlr2	r0
    add	r5,r3
    fschg
    fmov	@r3+,fr0
    fmov	@r3+,fr2
    fmov	@r3+,fr4
    fschg
    add	#28,r6
    fmov	fr5,@-r6
    fmov	fr4,@-r6
    fmov	fr3,@-r6
    fmov	fr2,@-r6
    fmov	fr1,@-r6
    fmov	fr0,@-r6
    add	#-2,r6
    mov.w	r0,@-r6
    bra	.Lclmd_510
    add	#28,r6
.Lclmd_508:
    mov.w	@(2,r6),r0
    add	#1,r0
    mov.w	r0,@(2,r6)
    add	#8,r4
.Lclmd_510:
    dt	r1
    bf	.Lclmd_4d8
    rts
    nop
    .size _clmdBindMeshVertices,.-_clmdBindMeshVertices
// @verified - d
_clmdWriteMeshVertices:
    mov.l	@r4+,r1
.Lclmd_51a:
    mov.l	@r4+,r2
    mov	r5,r7
    mov.l	@r4+,r3
    add	#4,r7
    mov.l	@r7+,r0
    add	r6,r3
    fmov	@r7+,fr1
    add	#24,r3
    fmov	@r7+,fr2
    fmov	@r7+,fr3
    fmov	@r7+,fr4
    fmov	@r7,fr5
    or	#1,r0
    mov.l	@r4,r7
    fmov	fr5,@-r3
    fmov	fr4,@-r3
    fmov	fr3,@-r3
    fmov	fr2,@-r3
    fmov	fr1,@-r3
    mov.l	r0,@-r3
    cmp/eq	r7,r2
    bt.s	.Lclmd_51a
    dt	r1
    bf.s	.Lclmd_51a
    add	#28,r5
    rts
    nop
    .size _clmdWriteMeshVertices,.-_clmdWriteMeshVertices
// @verified - d
_clmdInverseTransformBindings:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    bra	.Lclmd_566
    mov	#1,r10
    .size _clmdInverseTransformBindings,.-_clmdInverseTransformBindings
// @verified - d
_clmdTransformBindings:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    xor	r10,r10
.Lclmd_566:
    mov	r4,r8
    mov.l	.Lclmd_5d0,r0
    jsr	@r0
    mov	r5,r9
    mov.w	.Lclmd_5ce,r1
    add	r8,r1
    frchg
    fschg
    fmov	@r1+,fr0
    fmov	@r1+,fr2
    fmov	@r1+,fr4
    fmov	@r1+,fr6
    fmov	@r1+,fr8
    fmov	@r1+,fr10
    fmov	@r1+,fr12
    fmov	@r1+,fr14
    frchg
    fschg
    tst	r10,r10
    bt.s	.Lclmd_596
    add	#4,r9
    mov.l	.Lclmd_5d4,r0
    jsr	@r0
    nop
.Lclmd_596:
    mov.l	@(16,r8),r7
.Lclmd_598:
    fmov	@r9+,fr0
    fmov	@r9+,fr1
    fmov	@r9+,fr2
    fldi1	fr3
    ftrv	xmtrx,fv0
    fmov	@r9+,fr4
    fmov	@r9+,fr5
    fmov	@r9+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    fmov	fr6,@-r9
    fmov	fr5,@-r9
    fmov	fr4,@-r9
    fmov	fr2,@-r9
    fmov	fr1,@-r9
    fmov	fr0,@-r9
    dt	r7
    bf.s	.Lclmd_598
    add	#28,r9
    mov.l	.Lclmd_5d8,r0
    jsr	@r0
    nop
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Lclmd_5ce:
    .short	0x0080
.Lclmd_5d0:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.Lclmd_5d4:
    .long	_InvertRigidTransform__Q27shenmue9Matrix4x4
.Lclmd_5d8:
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .size _clmdTransformBindings,.-_clmdTransformBindings
// @verified - d
FUN_8c04f9cc:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    mov	r4,r11
    mov.w	.Lclmd_6c0,r10
    add	#104,r11
    mov.l	@r11,r11
    mov.w	@(4,r11),r0
    add	#108,r11
    fmov	@r11,fr14
    mov	r0,r11
    mov.l	@(28,r4),r7
    mov.l	@(8,r6),r9
    xor	r8,r8
    mov	#-1,r0
    mov.b	r0,@r6
.Lclmd_600:
    mov	#12,r0
    mov	r7,r2
    fmov	@(r0,r7),fr12
    mov	r5,r1
    fmov	fr12,fr13
    fmul	fr12,fr12
    fmov	@r1+,fr4
    fmov	@r2+,fr8
    fmov	@r1+,fr5
    fmov	@r2+,fr9
    fmov	@r1+,fr6
    fmov	@r2+,fr10
    fldi0	fr7
    fsub	fr8,fr4
    fldi0	fr11
    fsub	fr9,fr5
    fsub	fr10,fr6
    fipr	fv4,fv4
    fcmp/gt	fr12,fr7
    bt	.Lclmd_6c2
    tst	r10,r11
    bf	.Lclmd_72c
    mov	#40,r0
    mov.l	@(r0,r6),r0
    mov.l	@(8,r0),r1
    add	#4,r1
    fmov	@r1+,fr0
    fmov	@r1+,fr1
    fmov	@r1+,fr2
    fldi0	fr3
    fsub	fr8,fr0
    fsub	fr9,fr1
    fsub	fr10,fr2
    fipr	fv0,fv0
    fsqrt	fr3
    mov	#28,r0
    fmov	@(r0,r6),fr11
    fadd	fr13,fr11
    fmov	fr11,fr9
    fmul	fr14,fr9
    fcmp/gt	fr9,fr3
    bt	.Lclmd_6da
    mov	r9,r0
    add	#16,r0
    mov	r5,r1
    fmov	@r0+,fr0
    fmov	@r1+,fr4
    fmov	@r0+,fr1
    fmov	@r1+,fr5
    fsub	fr4,fr0
    fmov	@r0+,fr2
    fsub	fr5,fr1
    fmov	@r1+,fr6
    fsub	fr6,fr2
.Lclmd_66c:
    mov	r7,r1
    mov.b	r8,@r6
    fmov	@r1+,fr8
    fmov	@r1+,fr9
    fsub	fr8,fr4
    fmov	@r1+,fr10
    fsub	fr9,fr5
    fsub	fr10,fr6
    fldi0	fr3
    fipr	fv0,fv0
    fldi0	fr7
    fmov	fr3,fr8
    fldi0	fr3
    fipr	fv0,fv4
    fadd	fr7,fr7
    fmov	fr7,fr9
    fldi0	fr7
    fipr	fv4,fv4
    fsub	fr12,fr7
    fmov	fr9,fr3
    fmul	fr8,fr7
    fmul	fr3,fr3
    fadd	fr7,fr7
    fldi0	fr4
    fadd	fr7,fr7
    fneg	fr9
    fsub	fr7,fr3
    fcmp/gt	fr4,fr3
    bf	.Lclmd_784
    fsqrt	fr3
    fadd	fr8,fr8
    fsrra	fr8
    fmul	fr8,fr8
    fmov	fr3,fr5
    fadd	fr9,fr5
    fmul	fr8,fr5
    fcmp/gt	fr4,fr5
    bt	.Lclmd_76c
    fmov	fr9,fr5
    fsub	fr3,fr5
    bra	.Lclmd_76c
    fmul	fr8,fr5
.Lclmd_6c0:
    .short	0x0400
.Lclmd_6c2:
    add	#1,r8
    mov	#7,r0
    mov.b	@(r0,r4),r3
    cmp/ge	r3,r8
    bf.s	.Lclmd_600
    add	#20,r7
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Lclmd_6da:
    fsub	fr9,fr11
    fsub	fr9,fr3
    fdiv	fr11,fr3
    fldi0	fr7
    fipr	fv4,fv4
    fsrra	fr7
    mov	r9,r0
    add	#16,r0
    mov	r5,r1
    fmov	@r0+,fr0
    fmov	@r1+,fr8
    fmov	@r0+,fr1
    fmov	@r1+,fr9
    fmul	fr7,fr4
    fmul	fr7,fr5
    fmul	fr7,fr6
    fmov	fr3,fr11
    fsub	fr8,fr0
    fmov	@r0+,fr2
    fsub	fr9,fr1
    fmov	@r1+,fr10
    fsub	fr10,fr2
    fldi0	fr3
    fipr	fv0,fv0
    fsrra	fr3
    fmul	fr3,fr0
    fmul	fr3,fr1
    fmul	fr3,fr2
    fmov	fr0,fr13
    fsub	fr2,fr6
    fmov	fr11,fr0
    fsub	fr13,fr4
    fsub	fr1,fr5
    fmac	fr0,fr6,fr2
    fmov	fr10,fr6
    fmac	fr0,fr4,fr13
    fmov	fr8,fr4
    fmac	fr0,fr5,fr1
    fmov	fr9,fr5
    bra	.Lclmd_66c
    fmov	fr13,fr0
.Lclmd_72c:
    mov.l	.Lclmd_764,r0
.Lclmd_72e:
    fmov	@r0,fr0
    fmul	fr0,fr12
    fcmp/gt	fr12,fr7
    bt	.Lclmd_6c2
    fsrra	fr7
    fsqrt	fr12
    mov	r5,r0
    mov	r7,r1
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    fmov	@r0+,fr3
    fmov	@r1+,fr4
    fmov	@r1+,fr5
    fmov	@r1+,fr6
    fmul	fr12,fr7
    fsub	fr4,fr1
    fsub	fr5,fr2
    fsub	fr6,fr3
    fmov	fr7,fr0
    fmac	fr0,fr3,fr6
    fmac	fr0,fr2,fr5
    fmac	fr0,fr1,fr4
    fmov	fr6,@-r0
    fmov	fr5,@-r0
    bra	.Lclmd_784
    fmov	fr4,@-r0
    nop
.Lclmd_764:
    .long	.Lclmd_768
.Lclmd_768:
    .long	0x3f666666
.Lclmd_76c:
    fmul	fr5,fr0
    fmov	@r5+,fr4
    fmul	fr5,fr1
    fmul	fr5,fr2
    fmov	@r5+,fr5
    fmov	@r5+,fr6
    fadd	fr0,fr4
    fadd	fr2,fr6
    fadd	fr1,fr5
    fmov	fr6,@-r5
    fmov	fr5,@-r5
    fmov	fr4,@-r5
.Lclmd_784:
    mov.l	r4,@-r15
    mov.l	r5,@-r15
    sts.l	pr,@-r15
    mov	#40,r0
    mov.l	@(r0,r6),r0
    mov.l	@(8,r0),r4
    add	#4,r4
    mov	#28,r0
    fmov	@(r0,r6),fr4
    mov	r6,r0
    bsr	FUN_8c04fb96
    mov	r5,r6
    lds.l	@r15+,pr
    mov.l	@r15+,r5
    mov.l	@r15+,r4
    bra	.Lclmd_6c2
    mov	r0,r6
    .size FUN_8c04f9cc,.-FUN_8c04f9cc
// @verified - d
FUN_8c04fb96:
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    fmov	fr4,fr2
    fmov	@r4+,fr4
    fmov	@r5+,fr8
    fmov	fr4,fr12
    fsub	fr8,fr4
    fmov	@r4+,fr5
    fmov	@r5+,fr9
    fmov	fr5,fr13
    fsub	fr9,fr5
    fmov	@r4+,fr6
    fsub	fr12,fr8
    fmov	@r5+,fr10
    fsub	fr13,fr9
    fmov	fr6,fr14
    fsub	fr10,fr6
    fldi0	fr7
    fsub	fr14,fr10
    fldi0	fr11
    fipr	fv4,fv4
    mov.l	.Lclmd_7ec,r1
    add	#12,r6
    fmov	@r1,fr1
    fmov	fr7,fr0
    fcmp/gt	fr0,fr1
    bt	.Lclmd_7f0
    fsrra	fr0
    fmul	fr2,fr0
    fmac	fr0,fr10,fr14
    fmac	fr0,fr9,fr13
    bra	.Lclmd_7f0
    fmac	fr0,fr8,fr12
    nop
.Lclmd_7ec:
    .long	.Lclmd_800
.Lclmd_7f0:
    fmov	fr14,@-r6
    fmov	fr13,@-r6
    fmov	fr12,@-r6
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    rts
    fmov	@r15+,fr12
    nop
.Lclmd_800:
    .long	0x33d6bf95
.Lclmd_804:
    ocbi	@r4
    dt	r5
    bf.s	.Lclmd_804
    add	#32,r4
    rts
    nop
    .size FUN_8c04fb96,.-FUN_8c04fb96
#endif

#endif
