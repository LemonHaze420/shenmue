#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20bd20,"ax",@progbits
    .align 5
    .global FUN_8c20bd20
    .type FUN_8c20bd20,@function
FUN_8c20bd20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov.l	r4,@(32,r14)
    mov	r5,r9
    mov	r6,r10
    mov	r7,r11
    mov	#76,r0
    mov.l	@(r0,r14),r12
    mov	#0,r13
    mov	#2,r2
    mov.l	r2,@(36,r14)
    mov	r14,r2
    add	#16,r2
    mov.l	r13,@(16,r14)
    mov	#8,r1
    mov.l	r1,@(4,r2)
    mov	#16,r1
    mov.l	r1,@(8,r2)
    mov	#32,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c20bd20_26c,r2
    mov	#1,r1
    mov.l	r1,@(20,r2)
    mov.l	.LFUN_8c20bd20_270,r1
    mov.l	@(8,r1),r0
    and	#64,r0
    tst	r0,r0
    bt	.LFUN_8c20bd20_4a
    add	#32,r9
.LFUN_8c20bd20_4a:
    mov.l	.LFUN_8c20bd20_274,r1
    mov.l	@(32,r14),r3
    mov.l	r3,@r1
    mov.l	r9,@(4,r1)
    mov.l	r10,@(8,r1)
    mov.l	r11,@(12,r1)
    mov.l	r12,@(16,r1)
    mov.l	.LFUN_8c20bd20_278,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c20bd20_27c,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c20bd20_68
    bra	.LFUN_8c20bd20_300
    nop
.LFUN_8c20bd20_68:
    add	#-4,r15
    mov	#0,r8
    mov.l	r8,@r15
    mov.l	.LFUN_8c20bd20_280,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov	r0,r13
    mov.l	.LFUN_8c20bd20_284,r1
    mov.l	@(48,r1),r1
    mov.l	@(32,r14),r2
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c20bd20_288,r1
    mov.l	r8,@r1
    mov	#0,r3
    add	#4,r15
    mov	#3,r1
    mov.l	.LFUN_8c20bd20_28c,r7
    mov	#0,r2
.LFUN_8c20bd20_94:
    mov	r3,r0
    shll2	r0
    mov.l	r2,@(r0,r7)
    add	#1,r3
    cmp/hi	r1,r3
    bf	.LFUN_8c20bd20_94
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c20bd20_290,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov.l	r0,@(40,r14)
    mov.l	.LFUN_8c20bd20_294,r1
    mov	r0,r4
    jsr	@r1
    nop
    mov	r9,r8
    add	r10,r8
    add	r11,r8
    add	r12,r8
    mov	r13,r1
    shll2	r1
    add	r1,r1
    mov.w	.LFUN_8c20bd20_266,r2
    add	r2,r1
    mov	r8,r5
    add	r1,r5
    mov.l	r9,@r14
    mov.l	r10,@(4,r14)
    mov.l	r11,@(8,r14)
    mov.l	r12,@(12,r14)
    add	#8,r15
    tst	r9,r9
    bt	.LFUN_8c20bd20_ea
    mov	r9,r1
    add	#-16,r1
    mov.l	r1,@r14
.LFUN_8c20bd20_ea:
    mov	#1,r3
    mov	#3,r2
.LFUN_8c20bd20_ee:
    mov	r3,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    tst	r1,r1
    bt	.LFUN_8c20bd20_fc
    add	#-16,r1
    mov.l	r1,@(r0,r14)
.LFUN_8c20bd20_fc:
    add	#1,r3
    cmp/hi	r2,r3
    bf	.LFUN_8c20bd20_ee
    mov.l	.LFUN_8c20bd20_274,r1
    mov.l	@r14,r6
    mov.l	r6,@(4,r1)
    mov.l	@(4,r14),r7
    mov.l	r7,@(8,r1)
    mov.l	@(8,r14),r3
    mov.l	r3,@(12,r1)
    mov.l	@(12,r14),r2
    mov.l	r2,@(16,r1)
    mov	r6,r9
    mov	r7,r10
    mov	r3,r11
    mov	r2,r12
    mov.l	.LFUN_8c20bd20_298,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20bd20_126
    mov.l	r0,@(36,r14)
.LFUN_8c20bd20_126:
    add	#-12,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r5,@(4,r15)
    mov.l	@(36,r14),r3
    mov.l	r3,@(8,r15)
    mov.l	.LFUN_8c20bd20_29c,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov	r0,r13
    add	#12,r15
    tst	r13,r13
    bf	.LFUN_8c20bd20_18c
    mov.l	.LFUN_8c20bd20_274,r1
    mov.l	@(24,r1),r5
    mov.l	@(36,r1),r6
    mov.l	.LFUN_8c20bd20_2a0,r1
    mov.w	.LFUN_8c20bd20_268,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c20bd20_2a4,r1
    cmp/hi	r1,r8
    bt	.LFUN_8c20bd20_15e
    mov.l	.LFUN_8c20bd20_2a8,r8
.LFUN_8c20bd20_15e:
    mov.l	.LFUN_8c20bd20_26c,r7
    mov	r8,r2
    shll2	r2
    mov.l	@(36,r7),r1
    add	r1,r2
    mov.l	r2,@(24,r7)
    mov.l	.LFUN_8c20bd20_2ac,r3
    mov.l	@(32,r7),r1
    sub	r1,r3
    cmp/hi	r3,r2
    bf	.LFUN_8c20bd20_176
    mov.l	r3,@(24,r7)
.LFUN_8c20bd20_176:
    mov.l	.LFUN_8c20bd20_26c,r1
    mov.l	.LFUN_8c20bd20_2b0,r5
    mov	r5,r6
    add	#4,r6
    mov.l	.LFUN_8c20bd20_2b4,r2
    mov.l	@(24,r1),r4
    jsr	@r2
    nop
    mov	r0,r13
    tst	r13,r13
    bt	.LFUN_8c20bd20_190
.LFUN_8c20bd20_18c:
    bra	.LFUN_8c20bd20_324
    nop
.LFUN_8c20bd20_190:
    mov.l	.LFUN_8c20bd20_284,r2
    mov.l	.LFUN_8c20bd20_26c,r1
    mov.l	@(24,r1),r1
    mov.l	r1,@(32,r2)
    add	#-8,r15
    mov.l	.LFUN_8c20bd20_2b8,r1
    mov.l	@(48,r1),r4
    mov	#-7,r2
    mov.l	@(52,r1),r5
    shld	r2,r5
    mov.l	@(56,r1),r6
    shld	r2,r6
    mov.l	@(60,r1),r7
    shld	r2,r7
    mov.l	.LFUN_8c20bd20_274,r1
    mov.l	@(24,r1),r1
    not	r1,r1
    mov.l	@(40,r14),r3
    and	r3,r1
    mov.l	r1,@r15
    mov	#0,r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c20bd20_2bc,r1
    shld	r2,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c20bd20_2c0,r3
    mov.l	.LFUN_8c20bd20_2c4,r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	@(4,r2),r1
    mov.l	r1,@(4,r3)
    mov.l	@(8,r2),r1
    mov.l	r1,@(8,r3)
    mov.l	@(12,r2),r1
    mov.l	r1,@(12,r3)
    mov	#0,r3
    add	#8,r15
    mov	#3,r2
    mov.l	.LFUN_8c20bd20_2c8,r6
    mov.l	.LFUN_8c20bd20_2c0,r7
.LFUN_8c20bd20_1e2:
    mov	r3,r0
    shll2	r0
    mov.l	@(r0,r7),r1
    mov.l	r1,@(r0,r6)
    add	#1,r3
    cmp/hi	r2,r3
    bf	.LFUN_8c20bd20_1e2
    mov.l	.LFUN_8c20bd20_2cc,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	r1,@(4,r2)
    mov.l	r1,@(8,r2)
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c20bd20_2d0,r2
    mov.l	.LFUN_8c20bd20_2c4,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c20bd20_2d4,r2
    mov.l	.LFUN_8c20bd20_2c0,r1
    mov.l	r1,@r2
    mov	#0,r3
    mov.l	@(36,r14),r1
    cmp/hs	r1,r3
    bt	.LFUN_8c20bd20_22a
    mov.l	.LFUN_8c20bd20_2d8,r6
    mov	#20,r7
    mov.l	.LFUN_8c20bd20_2c4,r2
.LFUN_8c20bd20_216:
    mov	r3,r0
    shll2	r0
    mul.l	r7,r3
    sts	macl,r1
    add	r2,r1
    mov.l	r1,@(r0,r6)
    add	#1,r3
    mov.l	@(36,r14),r1
    cmp/hs	r1,r3
    bf	.LFUN_8c20bd20_216
.LFUN_8c20bd20_22a:
    mov.l	.LFUN_8c20bd20_2dc,r1
    mov.l	@(36,r14),r4
    jsr	@r1
    nop
    mov	#0,r3
    mov	#3,r6
    mov.l	.LFUN_8c20bd20_2d4,r4
    mov.l	.LFUN_8c20bd20_28c,r5
.LFUN_8c20bd20_23a:
    mov.l	@r4,r7
    mov	r3,r0
    shll2	r0
    mov.l	@(r0,r5),r1
    shll2	r1
    mov.l	@(r0,r7),r2
    add	r2,r1
    mov.l	r1,@(r0,r7)
    add	#1,r3
    cmp/hi	r6,r3
    bf	.LFUN_8c20bd20_23a
    mov.l	.LFUN_8c20bd20_2c0,r1
    mov.l	@(32,r14),r2
    mov.l	r1,@r2
    mov.l	.LFUN_8c20bd20_2e0,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c20bd20_2cc,r1
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_8c20bd20_2d8,r1
    mov.l	r1,@(12,r2)
    bra	.LFUN_8c20bd20_322
    nop
.LFUN_8c20bd20_266:
    .short	0x00a0
.LFUN_8c20bd20_268:
    .short	0x00ff
    nop
.LFUN_8c20bd20_26c:
    .long	_DAT_0c303b74
.LFUN_8c20bd20_270:
    .long	_kmiDeviceExtension
.LFUN_8c20bd20_274:
    .long	_DAT_0c303b34
.LFUN_8c20bd20_278:
    .long	FUN_0c203420
.LFUN_8c20bd20_27c:
    .long	0x80000000
.LFUN_8c20bd20_280:
    .long	FUN_8c20cc20
.LFUN_8c20bd20_284:
    .long	_DAT_0c303ff0
.LFUN_8c20bd20_288:
    .long	_DAT_0c25ab14
.LFUN_8c20bd20_28c:
    .long	_DAT_0c2aa534
.LFUN_8c20bd20_290:
    .long	FUN_8c20cd20
.LFUN_8c20bd20_294:
    .long	FUN_8c20d060
.LFUN_8c20bd20_298:
    .long	_DAT_0c303ef0
.LFUN_8c20bd20_29c:
    .long	FUN_8c20d120
.LFUN_8c20bd20_2a0:
    .long	FUN_8c20a340
.LFUN_8c20bd20_2a4:
    .long	0x0000ffff
.LFUN_8c20bd20_2a8:
    .long	0x00010000
.LFUN_8c20bd20_2ac:
    .long	0x00200000
.LFUN_8c20bd20_2b0:
    .long	_DAT_0c2aa52c
.LFUN_8c20bd20_2b4:
    .long	FUN_8c2119a0
.LFUN_8c20bd20_2b8:
    .long	_DAT_0c303bf4
.LFUN_8c20bd20_2bc:
    .long	FUN_8c219f40
.LFUN_8c20bd20_2c0:
    .long	_DAT_0c2aa504
.LFUN_8c20bd20_2c4:
    .long	_DAT_0c2aa4dc
.LFUN_8c20bd20_2c8:
    .long	_DAT_0c2aa518
.LFUN_8c20bd20_2cc:
    .long	_DAT_0c303ba0
.LFUN_8c20bd20_2d0:
    .long	_DAT_0c303b9c
.LFUN_8c20bd20_2d4:
    .long	_kmiCurrentVertexBuff
.LFUN_8c20bd20_2d8:
    .long	_DAT_0c2aa4d4
.LFUN_8c20bd20_2dc:
    .long	FUN_8c20ce80
.LFUN_8c20bd20_2e0:
    .long	_kmiGlobalWork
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
.LFUN_8c20bd20_300:
    mov.l	.LFUN_8c20bd20_340,r1
    mov.w	.LFUN_8c20bd20_33c,r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c20bd20_33e,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20bd20_322
    mov.l	.LFUN_8c20bd20_344,r1
    mov.l	.LFUN_8c20bd20_348,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c20bd20_34c,r1
    mov.l	.LFUN_8c20bd20_350,r2
    mov.l	@(20,r1),r4
    jsr	@r2
    nop
    mov	r0,r13
.LFUN_8c20bd20_322:
    mov	r13,r0
.LFUN_8c20bd20_324:
    add	#44,r14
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
.LFUN_8c20bd20_33c:
    .short	0x0100
.LFUN_8c20bd20_33e:
    .short	0x0b00
.LFUN_8c20bd20_340:
    .long	FUN_8c20d540
.LFUN_8c20bd20_344:
    .long	FUN_8c20d560
.LFUN_8c20bd20_348:
    .long	0x80000000
.LFUN_8c20bd20_34c:
    .long	_DAT_0c303b74
.LFUN_8c20bd20_350:
    .long	FUN_0c203200
    .balign 32
    .size FUN_8c20bd20,.-FUN_8c20bd20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20c080,"ax",@progbits
    .align 5
    .global FUN_8c20c080
    .type FUN_8c20c080,@function
FUN_8c20c080:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r5
    mov.l	.LFUN_8c20c080_8c,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c20c080_20
    mov.l	.LFUN_8c20c080_90,r3
    mov	#20,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.l	.LFUN_8c20c080_94,r2
    add	r2,r1
    mov.l	r1,@r3
    bra	.LFUN_8c20c080_26
    nop
.LFUN_8c20c080_20:
    mov.l	.LFUN_8c20c080_90,r2
    mov.l	.LFUN_8c20c080_94,r1
    mov.l	r1,@r2
.LFUN_8c20c080_26:
    mov.l	.LFUN_8c20c080_98,r3
    mov.l	@r3,r7
    mov.l	.LFUN_8c20c080_90,r2
    mov.l	@r2,r1
    mov.l	@r1,r1
    mov.l	r1,@r7
    mov.l	@r3,r3
    mov.l	@r2,r2
    mov.l	@(4,r2),r1
    mov.l	r1,@(4,r3)
    mov.l	@(8,r2),r1
    mov.l	r1,@(8,r3)
    mov.l	@(12,r2),r1
    mov.l	r1,@(12,r3)
    mov.l	@(16,r2),r1
    mov.l	r1,@(16,r3)
    mov	#0,r7
    mov	#4,r3
    mov.l	.LFUN_8c20c080_9c,r6
    mov.l	.LFUN_8c20c080_98,r1
    mov.l	@r1,r2
.LFUN_8c20c080_50:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mov.l	r1,@(r0,r6)
    add	#1,r7
    cmp/hi	r3,r7
    bf	.LFUN_8c20c080_50
    mov.l	.LFUN_8c20c080_a0,r1
    mov	r5,r0
    and	#1,r0
    mov.l	r0,@(12,r1)
    mov	#0,r7
    mov	#4,r6
    mov.l	.LFUN_8c20c080_98,r4
    mov.l	.LFUN_8c20c080_a4,r5
.LFUN_8c20c080_6e:
    mov.l	@r4,r3
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r5),r1
    shll2	r1
    mov.l	@(r0,r3),r2
    add	r2,r1
    mov.l	r1,@(r0,r3)
    add	#1,r7
    cmp/hi	r6,r7
    bf	.LFUN_8c20c080_6e
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20c080_8c:
    .long	_DAT_0c303ef0
.LFUN_8c20c080_90:
    .long	_DAT_0c303b9c
.LFUN_8c20c080_94:
    .long	_DAT_0c2aa4dc
.LFUN_8c20c080_98:
    .long	_kmiCurrentVertexBuff
.LFUN_8c20c080_9c:
    .long	_DAT_0c2aa518
.LFUN_8c20c080_a0:
    .long	_DAT_0c303ba0
.LFUN_8c20c080_a4:
    .long	_DAT_0c2aa534
    .balign 32
    .size FUN_8c20c080,.-FUN_8c20c080
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c201fe0,"ax",@progbits
    .align 5
    .global FUN_0c201fe0
    .type FUN_0c201fe0,@function
FUN_0c201fe0:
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
    mov.l	.LFUN_0c201fe0_88,r1
    mov.l	@r1,r2
    mov	r9,r0
    shll2	r0
    mov.l	.LFUN_0c201fe0_8c,r1
    mov.l	@(r0,r2),r2
    mov.l	@(r0,r1),r1
    mov	r2,r8
    sub	r1,r8
    mov	#-4,r1
    and	r1,r8
    mov	r9,r11
    shll2	r11
    mov	r14,r10
    mov.l	.LFUN_0c201fe0_90,r13
    mov.w	.LFUN_0c201fe0_86,r12
.LFUN_0c201fe0_36:
    add	#-4,r15
    mov.l	.LFUN_0c201fe0_8c,r0
    mov.l	@(r0,r11),r5
    mov.l	r10,@r15
    mov.l	.LFUN_0c201fe0_94,r4
    mov	r8,r6
    mov	#16,r7
    jsr	@r13
    nop
    add	#4,r15
    cmp/eq	r12,r0
    bt	.LFUN_0c201fe0_36
    mov.l	.LFUN_0c201fe0_88,r1
    mov.l	@r1,r3
    mov	r9,r0
    shll2	r0
    mov.l	.LFUN_0c201fe0_8c,r2
    mov.l	.LFUN_0c201fe0_98,r1
    mov.l	@(r0,r1),r1
    shll2	r1
    mov.l	@(r0,r2),r2
    add	r2,r1
    mov.l	r1,@(r0,r3)
    mov.l	.LFUN_0c201fe0_9c,r2
    mov.l	@r14,r1
    mov.l	@r1,r1
    mov.l	r1,@(48,r2)
    mov	#0,r0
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
.LFUN_0c201fe0_86:
    .short	0x0100
.LFUN_0c201fe0_88:
    .long	_kmiCurrentVertexBuff
.LFUN_0c201fe0_8c:
    .long	_DAT_0c2aa518
.LFUN_0c201fe0_90:
    .long	FUN_0c20aa20
.LFUN_0c201fe0_94:
    .long	0x10000000
.LFUN_0c201fe0_98:
    .long	_DAT_0c2aa534
.LFUN_0c201fe0_9c:
    .long	_DAT_0c303fb0
    .size FUN_0c201fe0,.-FUN_0c201fe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20c1e0,"ax",@progbits
    .align 5
    .global FUN_8c20c1e0
    .type FUN_8c20c1e0,@function
FUN_8c20c1e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20c1e0_28,r1
    mov.l	@(48,r1),r4
    mov.l	.LFUN_8c20c1e0_2c,r1
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c20c1e0_1a
    mov	#0,r0
    bra	.LFUN_8c20c1e0_1c
    nop
.LFUN_8c20c1e0_1a:
    mov	#13,r0
.LFUN_8c20c1e0_1c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20c1e0_28:
    .long	_DAT_0c303fb0
.LFUN_8c20c1e0_2c:
    .long	FUN_8c214fa0
    .balign 32
    .size FUN_8c20c1e0,.-FUN_8c20c1e0
#endif

#endif
