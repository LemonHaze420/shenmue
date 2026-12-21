#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1eed40,"ax",@progbits
    .align 5
    .global FUN_8c1eed40
    .type FUN_8c1eed40,@function
FUN_8c1eed40:
.LFUN_8c1eed40_0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1eed40_a0,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_a4,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_88
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_a0,r10
    mov.l	@r10,r6
    mov.l	@(12,r6),r1
    add	#64,r6
    mov.l	@(60,r1),r1
    mov	#1,r4
    mov	#14,r5
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1eed40_6e
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    add	#-8,r2
    mov	#10,r1
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_6e:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_9c,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1eed40_88
    mov	#0,r0
    bra	.LFUN_8c1eed40_8a
    nop
.LFUN_8c1eed40_88:
    mov	#-13,r0
.LFUN_8c1eed40_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_9c:
    .short	0xff0f
    nop
.LFUN_8c1eed40_a0:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_a4:
    .long	FUN_8c1efe20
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
    mov.l	r14,@-r15
    mov	r15,r14
    stc	sr,r0
    and	#240,r0
    mov	r0,r3
    shlr2	r3
    shlr2	r3
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_f4,r1
    mov.l	@r1,r1
    mov.l	r4,@(36,r1)
    mov.l	r5,@(40,r1)
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_f2,r2
    and	r2,r1
    shll2	r3
    shll2	r3
    or	r3,r1
    ldc	r1,sr
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1eed40_f2:
    .short	0xff0f
.LFUN_8c1eed40_f4:
    .long	_DAT_8c2658d4
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov	r6,r13
    mov.l	.LFUN_8c1eed40_210,r1
    mov.l	@r1,r1
    mov.w	@r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1eed40_130
    add	#-4,r9
    add	#2,r1
    mov.w	@r1,r1
    add	r1,r9
    add	#-4,r10
    add	r1,r10
.LFUN_8c1eed40_130:
    mov	#2,r1
    cmp/gt	r1,r9
    bf	.LFUN_8c1eed40_1f4
    mov.l	.LFUN_8c1eed40_214,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_218,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_1f4
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov.l	r0,@r14
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_214,r12
    mov.l	@r12,r1
    mov.l	@(12,r1),r1
    mov.l	@(40,r1),r1
    mov	r9,r4
    mov	r10,r5
    mov	r13,r6
    jsr	@r1
    nop
    mov	r0,r11
    tst	r11,r11
    bt	.LFUN_8c1eed40_1da
    mov.l	r11,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r12,r3
    mov.l	@(44,r3),r2
    mov.l	.LFUN_8c1eed40_21c,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1eed40_1c0
    mov	r3,r2
    add	#58,r2
    mov	#1,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1eed40_220,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1eed40_224,r1
    mov.l	r9,@r1
    mov.l	.LFUN_8c1eed40_228,r1
    mov.l	r10,@r1
    mov.l	.LFUN_8c1eed40_22c,r1
    mov.l	r13,@r1
    mov.l	.LFUN_8c1eed40_230,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1eed40_1c6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eed40_1c0:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1eed40_1c6:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1eed40_214,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_1da:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_20e,r2
    and	r2,r1
    mov.l	@r14,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r11,r11
    bt	.LFUN_8c1eed40_1f4
    mov	#0,r0
    bra	.LFUN_8c1eed40_1f6
    nop
.LFUN_8c1eed40_1f4:
    mov	#-13,r0
.LFUN_8c1eed40_1f6:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_20e:
    .short	0xff0f
.LFUN_8c1eed40_210:
    .long	_DAT_8c2be1a8
.LFUN_8c1eed40_214:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_218:
    .long	FUN_8c1efe20
.LFUN_8c1eed40_21c:
    .long	0x00010000
.LFUN_8c1eed40_220:
    .long	_DAT_8c2be1ac
.LFUN_8c1eed40_224:
    .long	_DAT_8c2be1b0
.LFUN_8c1eed40_228:
    .long	_DAT_8c2be1b4
.LFUN_8c1eed40_22c:
    .long	_DAT_8c2be1b8
.LFUN_8c1eed40_230:
    .long	_DAT_8c2be1b8+4
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r12
    mov	r6,r13
    mov.l	.LFUN_8c1eed40_330,r1
    cmp/gt	r1,r10
    bf	.LFUN_8c1eed40_314
    mov.l	.LFUN_8c1eed40_334,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_338,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_314
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov.l	r0,@r14
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_334,r11
    mov.l	@r11,r1
    mov.l	@(12,r1),r1
    mov.l	@(44,r1),r1
    mov	r10,r4
    mov	r12,r5
    mov	r13,r6
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1eed40_2fa
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r11,r3
    mov.l	@(44,r3),r2
    mov.l	.LFUN_8c1eed40_33c,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1eed40_2e0
    mov	r3,r2
    add	#58,r2
    mov	#1,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1eed40_340,r2
    mov	#2,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1eed40_344,r1
    mov.l	r10,@r1
    mov.l	.LFUN_8c1eed40_348,r1
    mov.l	r12,@r1
    mov.l	.LFUN_8c1eed40_34c,r1
    mov.l	r13,@r1
    mov.l	.LFUN_8c1eed40_350,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1eed40_2e6
    nop
    nop
    nop
.LFUN_8c1eed40_2e0:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1eed40_2e6:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1eed40_334,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_2fa:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_32e,r2
    and	r2,r1
    mov.l	@r14,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1eed40_314
    mov	#0,r0
    bra	.LFUN_8c1eed40_316
    nop
.LFUN_8c1eed40_314:
    mov	#-13,r0
.LFUN_8c1eed40_316:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_32e:
    .short	0xff0f
.LFUN_8c1eed40_330:
    .long	0x0000b05d
.LFUN_8c1eed40_334:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_338:
    .long	FUN_8c1efe20
.LFUN_8c1eed40_33c:
    .long	0x00010000
.LFUN_8c1eed40_340:
    .long	_DAT_8c2be1ac
.LFUN_8c1eed40_344:
    .long	_DAT_8c2be1b0
.LFUN_8c1eed40_348:
    .long	_DAT_8c2be1b4
.LFUN_8c1eed40_34c:
    .long	_DAT_8c2be1b8
.LFUN_8c1eed40_350:
    .long	_DAT_8c2be1b8+4
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1eed40_420,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_424,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_408
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_420,r10
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    mov.l	@(48,r1),r1
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1eed40_3ee
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r10,r2
    mov	r2,r1
    add	#58,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eed40_3d4
    mov.l	@(44,r2),r2
    mov.l	.LFUN_8c1eed40_428,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1eed40_3d4
    mov.l	.LFUN_8c1eed40_42c,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1eed40_3da
    nop
.LFUN_8c1eed40_3d4:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1eed40_3da:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1eed40_420,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_3ee:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_41c,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1eed40_408
    mov	#0,r0
    bra	.LFUN_8c1eed40_40a
    nop
.LFUN_8c1eed40_408:
    mov	#-13,r0
.LFUN_8c1eed40_40a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_41c:
    .short	0xff0f
    nop
.LFUN_8c1eed40_420:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_424:
    .long	FUN_8c1efe20
.LFUN_8c1eed40_428:
    .long	0x00010000
.LFUN_8c1eed40_42c:
    .long	_DAT_8c2be1b8+8
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1eed40_500,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_504,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_4e8
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_500,r10
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    mov.l	@(48,r1),r1
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1eed40_4ce
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r10,r2
    mov	r2,r1
    add	#58,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eed40_4b4
    mov.l	@(44,r2),r2
    mov.l	.LFUN_8c1eed40_508,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1eed40_4b4
    mov.l	.LFUN_8c1eed40_50c,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1eed40_4ba
    nop
.LFUN_8c1eed40_4b4:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1eed40_4ba:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1eed40_500,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_4ce:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_4fc,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1eed40_4e8
    mov	#0,r0
    bra	.LFUN_8c1eed40_4ea
    nop
.LFUN_8c1eed40_4e8:
    mov	#-13,r0
.LFUN_8c1eed40_4ea:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_4fc:
    .short	0xff0f
    nop
.LFUN_8c1eed40_500:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_504:
    .long	FUN_8c1efe20
.LFUN_8c1eed40_508:
    .long	0x00010000
.LFUN_8c1eed40_50c:
    .long	_DAT_8c2be1b8+8
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1eed40_664,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_668,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r9
    tst	r9,r9
    bf	.LFUN_8c1eed40_54c
    bra	.LFUN_8c1eed40_64e
    nop
.LFUN_8c1eed40_54c:
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_664,r1
    mov.l	@r1,r1
    mov	r1,r7
    add	#58,r7
    mov.w	@r7,r1
    tst	r1,r1
    bt	.LFUN_8c1eed40_57a
    mov.l	.LFUN_8c1eed40_66c,r1
    mov.l	.LFUN_8c1eed40_670,r2
    mov.l	@r1,r3
    mov.l	@r2,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c1eed40_57a
    mov	#0,r1
    mov.w	r1,@r7
.LFUN_8c1eed40_57a:
    mov.l	.LFUN_8c1eed40_664,r1
    mov.l	@r1,r3
    mov	r3,r1
    add	#58,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eed40_600
    mov.l	@(44,r3),r2
    mov.l	.LFUN_8c1eed40_674,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1eed40_600
    mov.l	.LFUN_8c1eed40_678,r1
    mov.l	@r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1eed40_5aa
    mov.l	@(12,r3),r2
    mov.l	.LFUN_8c1eed40_67c,r3
    mov.l	.LFUN_8c1eed40_680,r1
    mov.l	@r1,r5
    mov.l	.LFUN_8c1eed40_684,r1
    mov.l	@r1,r6
    mov.l	@(40,r2),r1
    bra	.LFUN_8c1eed40_5bc
    nop
.LFUN_8c1eed40_5aa:
    mov.l	.LFUN_8c1eed40_664,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r2
    mov.l	.LFUN_8c1eed40_67c,r3
    mov.l	.LFUN_8c1eed40_680,r1
    mov.l	@r1,r5
    mov.l	.LFUN_8c1eed40_684,r1
    mov.l	@r1,r6
    mov.l	@(44,r2),r1
.LFUN_8c1eed40_5bc:
    mov.l	@r3,r4
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_634
    mov.l	r8,@(60,r9)
    mov	r9,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1eed40_66c,r1
    mov.l	r1,@(4,r9)
    add	#-8,r2
    mov	#8,r1
    mov.w	r1,@r2
    mov.l	@r9,r1
    mov.l	r9,@(28,r1)
    mov.l	.LFUN_8c1eed40_664,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
    bra	.LFUN_8c1eed40_634
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eed40_600:
    mov.l	.LFUN_8c1eed40_664,r10
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    mov.l	@(52,r1),r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_634
    mov.l	r8,@(60,r9)
    mov	r9,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    add	#-8,r2
    mov	#6,r1
    mov.w	r1,@r2
    mov.l	@r9,r1
    mov.l	r9,@(28,r1)
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_634:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_662,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r8,r8
    bt	.LFUN_8c1eed40_64e
    mov	#0,r0
    bra	.LFUN_8c1eed40_650
    nop
.LFUN_8c1eed40_64e:
    mov	#-13,r0
.LFUN_8c1eed40_650:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_662:
    .short	0xff0f
.LFUN_8c1eed40_664:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_668:
    .long	FUN_8c1efe20
.LFUN_8c1eed40_66c:
    .long	_DAT_8c2be1b8+4
.LFUN_8c1eed40_670:
    .long	_DAT_8c2be1b8+8
.LFUN_8c1eed40_674:
    .long	0x00010000
.LFUN_8c1eed40_678:
    .long	_DAT_8c2be1ac
.LFUN_8c1eed40_67c:
    .long	_DAT_8c2be1b0
.LFUN_8c1eed40_680:
    .long	_DAT_8c2be1b4
.LFUN_8c1eed40_684:
    .long	_DAT_8c2be1b8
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r12
    mov.l	.LFUN_8c1eed40_748,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_74c,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_72e
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_748,r10
    mov.l	@r10,r6
    mov.l	@(12,r6),r1
    add	#64,r6
    mov.l	@(60,r1),r1
    mov	#0,r4
    mov	#100,r5
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1eed40_714
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    add	#-8,r2
    mov	#7,r1
    mov.w	r1,@r2
    mov.l	r12,@(8,r8)
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_714:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_744,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1eed40_72e
    mov	#0,r0
    bra	.LFUN_8c1eed40_730
    nop
.LFUN_8c1eed40_72e:
    mov	#-13,r0
.LFUN_8c1eed40_730:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_744:
    .short	0xff0f
    nop
.LFUN_8c1eed40_748:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_74c:
    .long	FUN_8c1efe20
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1eed40_79c,r1
    mov.l	@r1,r1
    mov.l	@(52,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c1eed40_792
    mov.l	.LFUN_8c1eed40_7a0,r1
    jsr	@r1
    nop
    cmp/eq	#6,r0
    bf	.LFUN_8c1eed40_786
    mov.l	.LFUN_8c1eed40_79c,r1
    mov.l	@r1,r1
    mov	#1,r0
    mov.l	r0,@(52,r1)
    bra	.LFUN_8c1eed40_792
    nop
.LFUN_8c1eed40_786:
    tst	r0,r0
    bf	.LFUN_8c1eed40_790
    mov.l	.LFUN_8c1eed40_7a4,r1
    jsr	@r1
    nop
.LFUN_8c1eed40_790:
    mov	#0,r0
.LFUN_8c1eed40_792:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1eed40_79c:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_7a0:
    .long	FUN_8c1eed00
.LFUN_8c1eed40_7a4:
    .long	.LFUN_8c1eed40_0
    .balign 32, 0
    .size FUN_8c1eed40,.-FUN_8c1eed40
#endif

#endif
