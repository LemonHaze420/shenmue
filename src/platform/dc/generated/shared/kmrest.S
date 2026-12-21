#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c210b20,"ax",@progbits
    .align 5
    .global FUN_8c210b20
    .type FUN_8c210b20,@function
FUN_8c210b20:
    mov.l	r14,@-r15
    mov	r15,r14
    extu.b	r4,r4
    exts.b	r4,r1
    cmp/pz	r1
    mov	#4,r0
    bf	.LFUN_8c210b20_10
    mov	#3,r0
.LFUN_8c210b20_10:
    mov	#111,r1
    cmp/hi	r1,r4
    bt	.LFUN_8c210b20_20
    mov	r4,r1
    add	#16,r1
    mov	#-5,r2
    shad	r2,r1
    extu.b	r1,r0
.LFUN_8c210b20_20:
    mov.w	.LFUN_8c210b20_38,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c210b20_30
    mov	r4,r1
    add	#-15,r1
    mov	#-5,r2
    shad	r2,r1
    extu.b	r1,r0
.LFUN_8c210b20_30:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c210b20_38:
    .short	0x008f
    .balign 32
    .size FUN_8c210b20,.-FUN_8c210b20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c210b60,"ax",@progbits
    .align 5
    .global FUN_8c210b60
    .type FUN_8c210b60,@function
FUN_8c210b60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    and	#252,r0
    or	#2,r0
    sub	r0,r4
    mov	r4,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c210b60,.-FUN_8c210b60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c210b80,"ax",@progbits
    .align 5
    .global FUN_8c210b80
    .type FUN_8c210b80,@function
FUN_8c210b80:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    and	#248,r0
    or	#4,r0
    sub	r0,r4
    mov	r4,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c210b80,.-FUN_8c210b80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c210ba0,"ax",@progbits
    .align 5
    .global FUN_8c210ba0
    .type FUN_8c210ba0,@function
FUN_8c210ba0:
.LFUN_8c210ba0_0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c210ba0_20,r1
    and	r4,r1
    mov	r4,r0
    shlr2	r0
    shlr2	r0
    and	#8,r0
    or	#4,r0
    or	r0,r1
    mov	r4,r0
    sub	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c210ba0_20:
    .short	0x00f0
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
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c210ba0_78,r1
    extu.b	r8,r4
    jsr	@r1
    nop
    mov	r0,r2
    mov	#5,r1
    shld	r1,r2
    add	#123,r1
    and	r2,r1
    tst	r1,r1
    bf	.LFUN_8c210ba0_66
    mov	r8,r0
    bra	.LFUN_8c210ba0_6a
    nop
.LFUN_8c210ba0_66:
    mov	r8,r0
    add	#-31,r0
.LFUN_8c210ba0_6a:
    sub	r2,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210ba0_78:
    .long	FUN_8c210b20
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c210ba0_c0,r1
    extu.b	r8,r4
    jsr	@r1
    nop
    mov	r0,r4
    shlr	r4
    extu.b	r4,r4
    shll8	r4
    shlr2	r4
    mov.w	.LFUN_8c210ba0_bc,r1
    and	r4,r1
    tst	r1,r1
    bf	.LFUN_8c210ba0_aa
    mov	r8,r0
    bra	.LFUN_8c210ba0_ae
    nop
.LFUN_8c210ba0_aa:
    mov	r8,r0
    add	#-63,r0
.LFUN_8c210ba0_ae:
    sub	r4,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210ba0_bc:
    .short	0x0080
    nop
.LFUN_8c210ba0_c0:
    .long	FUN_8c210b20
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.w	.LFUN_8c210ba0_2b6,r3
    sub	r3,r15
    mov	r15,r14
    mov.w	.LFUN_8c210ba0_2b8,r0
    add	r14,r0
    mov.l	r5,@(36,r0)
    mov.l	r7,@(40,r0)
    mov	r5,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c210ba0_150
    mov	r6,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c210ba0_150
    mov	r14,r11
    add	#32,r11
    mov.w	.LFUN_8c210ba0_2b8,r1
    add	r14,r1
    mov.l	@(36,r1),r2
    mov.l	r2,@(44,r1)
    tst	r2,r2
    bt	.LFUN_8c210ba0_130
    mov	#0,r1
.LFUN_8c210ba0_11c:
    mov.l	r1,@r11
    mov.l	r1,@(4,r11)
    mov.l	r1,@(8,r11)
    mov.l	r1,@(12,r11)
    add	#16,r11
    mov.w	.LFUN_8c210ba0_2ba,r0
    mov.l	@(r0,r14),r7
    dt	r7
    mov.l	r7,@(r0,r14)
    bf	.LFUN_8c210ba0_11c
.LFUN_8c210ba0_130:
    mov	#0,r1
    mov.l	r1,@r14
    mov.l	r1,@(4,r14)
    mov.l	r1,@(8,r14)
    mov.l	r1,@(12,r14)
    mov	r14,r2
    add	#16,r2
    mov.l	r1,@(16,r14)
    mov.l	r1,@(4,r2)
    mov.l	r1,@(8,r2)
    mov.l	r1,@(12,r2)
    mov	r4,r13
    mov.w	.LFUN_8c210ba0_2bc,r0
    mov.l	r6,@(r0,r14)
    tst	r6,r6
    bf	.LFUN_8c210ba0_154
.LFUN_8c210ba0_150:
    bra	.LFUN_8c210ba0_3a8
    nop
.LFUN_8c210ba0_154:
    mov	r14,r11
    add	#32,r11
    mov.w	.LFUN_8c210ba0_2b8,r1
    add	r14,r1
    mov.l	@(36,r1),r2
    mov.l	r2,@(44,r1)
    tst	r2,r2
    bf	.LFUN_8c210ba0_168
    bra	.LFUN_8c210ba0_39a
    nop
.LFUN_8c210ba0_168:
    mov	r14,r3
    add	#16,r3
    mov.l	r3,@(52,r1)
.LFUN_8c210ba0_16e:
    mov	r13,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	@r11,r2
    add	r2,r1
    mov.l	@r14,r2
    mov	r1,r8
    add	r2,r8
    mov	r13,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	@(4,r11),r2
    add	r2,r1
    mov.l	@(4,r14),r2
    mov	r1,r10
    add	r2,r10
    mov	r13,r1
    add	#1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	@(8,r11),r2
    add	r2,r1
    mov.l	@(8,r14),r2
    mov	r1,r9
    add	r2,r9
    mov.b	@r13,r1
    extu.b	r1,r12
    cmp/pz	r8
    bf	.LFUN_8c210ba0_1c0
    mov	r8,r1
    mov.w	.LFUN_8c210ba0_2be,r2
    cmp/gt	r2,r8
    bf	.LFUN_8c210ba0_1c2
    mov	r2,r1
    bra	.LFUN_8c210ba0_1c2
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_1c0:
    mov	#0,r1
.LFUN_8c210ba0_1c2:
    mov	r1,r8
    cmp/pz	r10
    bf	.LFUN_8c210ba0_1e0
    mov	r10,r1
    mov.w	.LFUN_8c210ba0_2be,r2
    cmp/gt	r2,r10
    bf	.LFUN_8c210ba0_1e2
    mov	r2,r1
    bra	.LFUN_8c210ba0_1e2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_1e0:
    mov	#0,r1
.LFUN_8c210ba0_1e2:
    mov	r1,r10
    cmp/pz	r9
    bf	.LFUN_8c210ba0_200
    mov	r9,r1
    mov.w	.LFUN_8c210ba0_2be,r2
    cmp/gt	r2,r9
    bf	.LFUN_8c210ba0_202
    mov	r2,r1
    bra	.LFUN_8c210ba0_202
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_200:
    mov	#0,r1
.LFUN_8c210ba0_202:
    mov	r1,r9
    cmp/pz	r12
    bf	.LFUN_8c210ba0_220
    mov	r12,r1
    mov.w	.LFUN_8c210ba0_2be,r2
    cmp/gt	r2,r12
    bf	.LFUN_8c210ba0_222
    mov	r2,r1
    bra	.LFUN_8c210ba0_222
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_220:
    mov	#0,r1
.LFUN_8c210ba0_222:
    mov	r1,r12
    mov	r13,r1
    add	#3,r1
    mov.b	r8,@r1
    add	#-1,r1
    mov.b	r10,@r1
    add	#-1,r1
    mov.b	r9,@r1
    mov.b	r12,@r13
    mov.l	.LFUN_8c210ba0_2c4,r1
    mov.w	.LFUN_8c210ba0_2c0,r0
    mov.l	@(r0,r14),r0
    cmp/eq	r1,r0
    bf	.LFUN_8c210ba0_280
    mov	r8,r4
    mov.l	.LFUN_8c210ba0_2c8,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c210ba0_2cc,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c210ba0_2c8,r2
    jsr	@r2
    nop
    mov	r0,r9
    mov	#0,r12
    bra	.LFUN_8c210ba0_306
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
.LFUN_8c210ba0_280:
    mov.l	.LFUN_8c210ba0_2d0,r1
    mov.w	.LFUN_8c210ba0_2c0,r0
    mov.l	@(r0,r14),r0
    cmp/eq	r1,r0
    bf	.LFUN_8c210ba0_2e0
    mov	r8,r4
    mov.l	.LFUN_8c210ba0_2d4,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov	r10,r4
    mov.l	.LFUN_8c210ba0_2d4,r2
    jsr	@r2
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c210ba0_2d4,r3
    jsr	@r3
    nop
    mov	r0,r9
    mov	r12,r4
    mov.l	.LFUN_8c210ba0_2d4,r7
    jsr	@r7
    nop
    mov	r0,r12
    bra	.LFUN_8c210ba0_306
    nop
.LFUN_8c210ba0_2b6:
    .short	0x4034
.LFUN_8c210ba0_2b8:
    .short	0x3ffc
.LFUN_8c210ba0_2ba:
    .short	0x4028
.LFUN_8c210ba0_2bc:
    .short	0x402c
.LFUN_8c210ba0_2be:
    .short	0x00ff
.LFUN_8c210ba0_2c0:
    .short	0x4024
    nop
.LFUN_8c210ba0_2c4:
    .long	0x08000000
.LFUN_8c210ba0_2c8:
    .long	FUN_8c210b80
.LFUN_8c210ba0_2cc:
    .long	FUN_8c210b60
.LFUN_8c210ba0_2d0:
    .long	0x10000000
.LFUN_8c210ba0_2d4:
    .long	.LFUN_8c210ba0_0
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_2e0:
    mov.w	.LFUN_8c210ba0_3c2,r0
    mov.l	@(r0,r14),r0
    tst	r0,r0
    bf	.LFUN_8c210ba0_306
    mov	r8,r4
    mov.l	.LFUN_8c210ba0_3cc,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov	r10,r4
    mov.l	.LFUN_8c210ba0_3cc,r2
    jsr	@r2
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c210ba0_3cc,r3
    jsr	@r3
    nop
    mov	r0,r9
.LFUN_8c210ba0_306:
    mov	r8,r1
    add	r1,r1
    mov	r1,r3
    add	r8,r3
    add	#4,r3
    mov	#-3,r7
    shad	r7,r3
    mov.l	r3,@r14
    mov.l	@(16,r14),r1
    add	r3,r1
    mov.l	r1,@r11
    mov	r3,r1
    add	r1,r1
    sub	r1,r8
    mov	r8,r1
    mov.l	r1,@(16,r14)
    mov	r10,r1
    add	r1,r1
    mov	r1,r3
    add	r10,r3
    add	#4,r3
    shad	r7,r3
    mov.l	r3,@(4,r14)
    mov.w	.LFUN_8c210ba0_3c4,r0
    mov.l	@(r0,r14),r0
    mov.l	@(4,r0),r1
    add	r3,r1
    mov.l	r1,@(4,r11)
    mov	r3,r1
    add	r1,r1
    sub	r1,r10
    mov	r10,r1
    mov.l	r1,@(4,r0)
    mov	r9,r2
    add	r2,r2
    mov	r2,r3
    add	r9,r3
    add	#4,r3
    shad	r7,r3
    mov.l	r3,@(8,r14)
    mov.l	@(8,r0),r1
    add	r3,r1
    mov.l	r1,@(8,r11)
    mov	r3,r1
    add	r1,r1
    mov	r9,r0
    sub	r1,r0
    mov	r0,r1
    mov.w	.LFUN_8c210ba0_3c4,r0
    mov.l	@(r0,r14),r3
    mov.l	r1,@(8,r3)
    mov	r2,r3
    add	r9,r3
    add	#4,r3
    shad	r7,r3
    mov.l	r3,@(12,r14)
    mov.l	@(r0,r14),r7
    mov.l	@(12,r7),r1
    add	r3,r1
    mov.l	r1,@(12,r11)
    mov	r3,r1
    add	r1,r1
    sub	r1,r12
    mov	r12,r1
    mov.l	r1,@(12,r7)
    add	#4,r13
    add	#16,r11
    add	#-8,r0
    mov.l	@(r0,r14),r2
    dt	r2
    mov.l	r2,@(r0,r14)
    bt	.LFUN_8c210ba0_39a
    bra	.LFUN_8c210ba0_16e
    nop
.LFUN_8c210ba0_39a:
    mov.w	.LFUN_8c210ba0_3c6,r0
    mov.l	@(r0,r14),r7
    dt	r7
    mov.l	r7,@(r0,r14)
    bt	.LFUN_8c210ba0_3a8
    bra	.LFUN_8c210ba0_154
    nop
.LFUN_8c210ba0_3a8:
    mov.w	.LFUN_8c210ba0_3c8,r7
    add	r7,r14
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
.LFUN_8c210ba0_3c2:
    .short	0x4024
.LFUN_8c210ba0_3c4:
    .short	0x4030
.LFUN_8c210ba0_3c6:
    .short	0x402c
.LFUN_8c210ba0_3c8:
    .short	0x4034
    nop
.LFUN_8c210ba0_3cc:
    .long	FUN_8c210b80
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
    mov	r15,r14
    mov	r4,r11
    mov	r6,r8
    mov	r7,r4
    mov	r5,r10
    mov	#0,r9
    mov	r8,r5
    tst	r5,r5
    bt	.LFUN_8c210ba0_4dc
.LFUN_8c210ba0_3fc:
    mov	#0,r6
    mov	r10,r3
    mov	r8,r7
    tst	r8,r8
    bt	.LFUN_8c210ba0_4ca
.LFUN_8c210ba0_406:
    mov.l	.LFUN_8c210ba0_4ec,r1
    cmp/eq	r1,r4
    bf	.LFUN_8c210ba0_42a
    mov	r3,r1
    add	#3,r1
    mov.b	@r1,r1
    mov	r1,r0
    and	#248,r0
    shll8	r0
    mov	r0,r2
    mov	r3,r1
    add	#2,r1
    mov.b	@r1,r0
    and	#252,r0
    shll2	r0
    add	r0,r0
    bra	.LFUN_8c210ba0_4a4
    nop
.LFUN_8c210ba0_42a:
    mov.l	.LFUN_8c210ba0_4f0,r1
    cmp/eq	r1,r4
    bf	.LFUN_8c210ba0_480
    mov.b	@r3,r1
    mov	r1,r0
    and	#240,r0
    shll8	r0
    mov	r0,r2
    mov	r3,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shlr2	r1
    shlr2	r1
    shll8	r1
    or	r1,r2
    mov	r3,r1
    add	#2,r1
    mov.b	@r1,r0
    and	#240,r0
    or	r0,r2
    add	#-1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shlr2	r1
    shlr2	r1
    bra	.LFUN_8c210ba0_4b0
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
.LFUN_8c210ba0_480:
    tst	r4,r4
    bf	.LFUN_8c210ba0_4b2
    mov.b	@r3,r1
    mov	r1,r0
    and	#128,r0
    shll8	r0
    mov	r0,r2
    mov	r3,r1
    add	#3,r1
    mov.b	@r1,r0
    and	#248,r0
    shll8	r0
    shlr	r0
    or	r0,r2
    add	#-1,r1
    mov.b	@r1,r0
    and	#248,r0
    shll2	r0
.LFUN_8c210ba0_4a4:
    or	r0,r2
    add	#-1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shlr2	r1
    shlr	r1
.LFUN_8c210ba0_4b0:
    or	r1,r2
.LFUN_8c210ba0_4b2:
    mov	r6,r1
    or	r9,r1
    mov	r1,r0
    add	r1,r0
    mov.w	r2,@(r0,r11)
    add	#4,r3
    mov.l	.LFUN_8c210ba0_4f4,r1
    add	r1,r6
    mov.l	.LFUN_8c210ba0_4f8,r1
    and	r1,r6
    dt	r7
    bf	.LFUN_8c210ba0_406
.LFUN_8c210ba0_4ca:
    mov	r8,r1
    shll2	r1
    add	r1,r10
    mov.l	.LFUN_8c210ba0_4fc,r1
    add	r1,r9
    mov.l	.LFUN_8c210ba0_500,r1
    and	r1,r9
    dt	r5
    bf	.LFUN_8c210ba0_3fc
.LFUN_8c210ba0_4dc:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210ba0_4ec:
    .long	0x08000000
.LFUN_8c210ba0_4f0:
    .long	0x10000000
.LFUN_8c210ba0_4f4:
    .long	0x55555556
.LFUN_8c210ba0_4f8:
    .long	0xaaaaaaaa
.LFUN_8c210ba0_4fc:
    .long	0xaaaaaaab
.LFUN_8c210ba0_500:
    .long	0x55555555
    .balign 32, 0
    .size FUN_8c210ba0,.-FUN_8c210ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c211f60,"ax",@progbits
    .align 5
    .global FUN_8c211f60
    .type FUN_8c211f60,@function
FUN_8c211f60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r8
    mov.l	.LFUN_8c211f60_3c,r10
    jsr	@r10
    nop
    mov.l	.LFUN_8c211f60_40,r9
    mov	r0,r4
    jsr	@r9
    nop
    tst	r0,r0
    bt	.LFUN_8c211f60_2c
    mov	r8,r4
    jsr	@r10
    nop
    mov	r0,r4
    jsr	@r9
    nop
.LFUN_8c211f60_2c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c211f60_3c:
    .long	FUN_8c214480
.LFUN_8c211f60_40:
    .long	FUN_8c211e60
    .balign 32
    .size FUN_8c211f60,.-FUN_8c211f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c212540,"ax",@progbits
    .align 5
    .global FUN_8c212540
    .type FUN_8c212540,@function
FUN_8c212540:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(12,r4),r0
    mov.w	.LFUN_8c212540_a8,r1
    mov	r0,r3
    add	r1,r3
    mov.w	.LFUN_8c212540_aa,r1
    and	r1,r3
    mov.l	@(16,r4),r1
    mov	r0,r6
    add	r1,r6
    mov.w	.LFUN_8c212540_ac,r1
    cmp/hi	r1,r5
    bt	.LFUN_8c212540_40
    cmp/hs	r6,r3
    bt	.LFUN_8c212540_a0
    mov.l	@(12,r4),r0
    mov	r3,r1
    sub	r0,r1
    cmp/hs	r5,r1
    bt	.LFUN_8c212540_a0
    mov	r6,r1
    sub	r3,r1
    cmp/hs	r5,r1
    mov	#-1,r0
    bf	.LFUN_8c212540_a0
    mov	r3,r0
    bra	.LFUN_8c212540_a0
    nop
    nop
    nop
    nop
.LFUN_8c212540_40:
    mov.l	@(12,r4),r7
    mov	r3,r2
    sub	r7,r2
    mov.w	.LFUN_8c212540_ae,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c212540_80
    mov.w	.LFUN_8c212540_ac,r0
    mov	r7,r1
    add	r0,r1
    mov	r3,r2
    sub	r1,r2
    mov	r2,r1
    add	r5,r1
    cmp/hi	r6,r1
    bf	.LFUN_8c212540_96
    bra	.LFUN_8c212540_9e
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
.LFUN_8c212540_80:
    mov.w	.LFUN_8c212540_a8,r1
    add	r1,r3
    mov.l	@(12,r4),r1
    mov.w	.LFUN_8c212540_ac,r0
    add	r0,r1
    mov	r3,r2
    sub	r1,r2
    mov	r2,r1
    add	r5,r1
    cmp/hi	r6,r1
    bt	.LFUN_8c212540_9e
.LFUN_8c212540_96:
    sub	r0,r3
    mov	r3,r0
    bra	.LFUN_8c212540_a0
    nop
.LFUN_8c212540_9e:
    mov	#-1,r0
.LFUN_8c212540_a0:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c212540_a8:
    .short	0x0800
.LFUN_8c212540_aa:
    .short	0xf800
.LFUN_8c212540_ac:
    .short	0x02b0
.LFUN_8c212540_ae:
    .short	0x02af
    .balign 32
    .size FUN_8c212540,.-FUN_8c212540
#endif

    .section .text.FUN_8c213720,"ax",@progbits
    .align 5
    .global FUN_8c213720
    .type FUN_8c213720,@function
FUN_8c213720:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@r4,r1
    tst	r1,r1
    bf	.LFUN_8c213720_16
    mov.l	r1,@(4,r6)
    mov.l	r1,@(8,r6)
    mov.l	r6,@r4
    mov.l	r6,@r5
    bra	.LFUN_8c213720_24
    nop
.LFUN_8c213720_16:
    mov.l	@r4,r1
    mov.l	@(4,r1),r2
    mov.l	r2,@(4,r6)
    mov.l	@r4,r2
    mov.l	r2,@(8,r6)
    mov.l	r6,@(4,r1)
    mov.l	r6,@r4
.LFUN_8c213720_24:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c213720,.-FUN_8c213720

    .section .text.FUN_8c213760,"ax",@progbits
    .align 5
    .global FUN_8c213760
    .type FUN_8c213760,@function
FUN_8c213760:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(8,r6),r1
    tst	r1,r1
    bf	.LFUN_8c213760_12
    mov.l	r5,@r4
    mov.l	r6,@(4,r5)
    bra	.LFUN_8c213760_1a
    nop
.LFUN_8c213760_12:
    mov.l	@(8,r6),r1
    mov.l	r5,@(4,r1)
    mov.l	r6,@(4,r5)
    mov.l	@(8,r6),r1
.LFUN_8c213760_1a:
    mov.l	r1,@(8,r5)
    mov.l	r5,@(8,r6)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c213760,.-FUN_8c213760

    .section .text.FUN_8c2137a0,"ax",@progbits
    .align 5
    .global FUN_8c2137a0
    .type FUN_8c2137a0,@function
FUN_8c2137a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(4,r6),r2
    mov.l	@(8,r6),r3
    tst	r2,r2
    bf	.LFUN_8c2137a0_12
    mov.l	r3,@r4
    bra	.LFUN_8c2137a0_16
    nop
.LFUN_8c2137a0_12:
    mov.l	@(8,r6),r1
    mov.l	r1,@(8,r2)
.LFUN_8c2137a0_16:
    mov.l	@(8,r6),r1
    tst	r1,r1
    bf	.LFUN_8c2137a0_24
    mov.l	@(4,r6),r1
    mov.l	r1,@r5
    bra	.LFUN_8c2137a0_28
    nop
.LFUN_8c2137a0_24:
    mov.l	@(4,r6),r1
    mov.l	r1,@(4,r3)
.LFUN_8c2137a0_28:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2137a0,.-FUN_8c2137a0

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2138a0,"ax",@progbits
    .align 5
    .global FUN_8c2138a0
    .type FUN_8c2138a0,@function
FUN_8c2138a0:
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
    mov.l	r4,@r14
    mov	r5,r11
    mov	#0,r13
    mov.l	@r4,r6
    tst	r6,r6
    bt	.LFUN_8c2138a0_a6
    mov	r6,r8
    mov	r8,r9
.LFUN_8c2138a0_24:
    mov.l	@(12,r8),r2
    mov.l	@(12,r9),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c2138a0_2e
    mov	r8,r9
.LFUN_8c2138a0_2e:
    mov.l	@(8,r8),r8
    add	#1,r13
    tst	r8,r8
    bf	.LFUN_8c2138a0_24
    mov	#1,r1
    cmp/gt	r1,r13
    bf	.LFUN_8c2138a0_a6
    mov.l	@r11,r1
    cmp/eq	r9,r1
    bt	.LFUN_8c2138a0_5a
    mov.l	.LFUN_8c2138a0_c0,r1
    mov.l	@r14,r4
    mov	r11,r5
    mov	r9,r6
    jsr	@r1
    nop
    mov.l	@r11,r6
    mov.l	.LFUN_8c2138a0_c4,r1
    mov	r11,r4
    mov	r9,r5
    jsr	@r1
    nop
.LFUN_8c2138a0_5a:
    add	#-2,r13
    mov	r13,r10
    mov	#0,r12
    cmp/ge	r13,r12
    bt	.LFUN_8c2138a0_a6
.LFUN_8c2138a0_64:
    mov.l	@r14,r1
    mov.l	@r1,r8
    mov	r8,r9
    mov	#0,r3
    cmp/ge	r10,r3
    bt	.LFUN_8c2138a0_82
.LFUN_8c2138a0_70:
    mov.l	@(8,r8),r8
    mov.l	@(12,r8),r2
    mov.l	@(12,r9),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c2138a0_7c
    mov	r8,r9
.LFUN_8c2138a0_7c:
    add	#1,r3
    cmp/ge	r10,r3
    bf	.LFUN_8c2138a0_70
.LFUN_8c2138a0_82:
    cmp/eq	r9,r8
    bt	.LFUN_8c2138a0_9e
    mov.l	@r14,r4
    mov	r11,r5
    mov	r9,r6
    mov.l	.LFUN_8c2138a0_c0,r1
    jsr	@r1
    nop
    mov	r11,r4
    mov	r9,r5
    mov	r8,r6
    mov.l	.LFUN_8c2138a0_c4,r1
    jsr	@r1
    nop
.LFUN_8c2138a0_9e:
    add	#-1,r10
    add	#1,r12
    cmp/ge	r13,r12
    bf	.LFUN_8c2138a0_64
.LFUN_8c2138a0_a6:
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
    nop
.LFUN_8c2138a0_c0:
    .long	FUN_8c2137a0
.LFUN_8c2138a0_c4:
    .long	FUN_8c213760
    .balign 32
    .size FUN_8c2138a0,.-FUN_8c2138a0
#endif

    .section .text.FUN_8c214040,"ax",@progbits
    .align 5
    .global FUN_8c214040
    .type FUN_8c214040,@function
FUN_8c214040:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r3
    mov.l	@(12,r5),r0
    cmp/eq	#16,r0
    bt	.LFUN_8c214040_80
    mov	#16,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c214040_20
    cmp/eq	#8,r0
    bt	.LFUN_8c214040_40
    bra	.LFUN_8c214040_140
    nop
    nop
    nop
.LFUN_8c214040_20:
    cmp/eq	#32,r0
    bt	.LFUN_8c214040_c0
    cmp/eq	#64,r0
    bt	.LFUN_8c214040_100
    bra	.LFUN_8c214040_140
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
.LFUN_8c214040_40:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_5c
    mov.w	.LFUN_8c214040_160,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#32,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_164,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_5c:
    mov.w	.LFUN_8c214040_166,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#32,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_168,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214040_80:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_9c
    mov.w	.LFUN_8c214040_16a,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#96,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_16c,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_9c:
    mov.w	.LFUN_8c214040_16e,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#64,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_170,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214040_c0:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_dc
    mov.w	.LFUN_8c214040_172,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_174,r1
    mov.l	r1,@(4,r3)
    mov.w	.LFUN_8c214040_176,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_178,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_dc:
    mov.w	.LFUN_8c214040_17a,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_17c,r1
    bra	.LFUN_8c214040_122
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
.LFUN_8c214040_100:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_11c
    mov.l	.LFUN_8c214040_188,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_17e,r1
    mov.l	r1,@(4,r3)
    mov.w	.LFUN_8c214040_180,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_182,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_11c:
    mov.w	.LFUN_8c214040_184,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_186,r1
.LFUN_8c214040_122:
    mov.l	r1,@(4,r3)
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_166,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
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
.LFUN_8c214040_140:
    mov	#0,r0
    bra	.LFUN_8c214040_156
    nop
.LFUN_8c214040_146:
    mov.w	.LFUN_8c214040_17e,r4
    mov.l	@(4,r3),r5
    mov.l	.LFUN_8c214040_18c,r2
    jsr	@r2
    nop
    sts	fpul,r2
    mov.l	r2,@(16,r3)
    mov	#1,r0
.LFUN_8c214040_156:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c214040_160:
    .short	0x2000
.LFUN_8c214040_162:
    .short	0x0080
.LFUN_8c214040_164:
    .short	0x0fa0
.LFUN_8c214040_166:
    .short	0x1000
.LFUN_8c214040_168:
    .short	0x0f90
.LFUN_8c214040_16a:
    .short	0x4000
.LFUN_8c214040_16c:
    .short	0x0fe0
.LFUN_8c214040_16e:
    .short	0x3000
.LFUN_8c214040_170:
    .short	0x0fc0
.LFUN_8c214040_172:
    .short	0x6000
.LFUN_8c214040_174:
    .short	0x0200
.LFUN_8c214040_176:
    .short	0x0160
.LFUN_8c214040_178:
    .short	0x0f60
.LFUN_8c214040_17a:
    .short	0x5000
.LFUN_8c214040_17c:
    .short	0x0100
.LFUN_8c214040_17e:
    .short	0x0800
.LFUN_8c214040_180:
    .short	0x0560
.LFUN_8c214040_182:
    .short	0x0d60
.LFUN_8c214040_184:
    .short	0x7000
.LFUN_8c214040_186:
    .short	0x0400
.LFUN_8c214040_188:
    .long	0x00008000
.LFUN_8c214040_18c:
    .long	___udivsi3_i4
    .balign 32
    .size FUN_8c214040,.-FUN_8c214040

    .section .text.FUN_8c214260,"ax",@progbits
    .align 5
    .global FUN_8c214260
    .type FUN_8c214260,@function
FUN_8c214260:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c214260_c
    mov.l	@r4,r1
.LFUN_8c214260_c:
    mov.l	r1,@(4,r5)
    mov.l	r5,@r4
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c214260,.-FUN_8c214260

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c214280,"ax",@progbits
    .align 5
    .global FUN_8c214280
    .type FUN_8c214280,@function
FUN_8c214280:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r3
    mov.l	@r4,r2
.LFUN_8c214280_8:
    tst	r2,r2
    bt	.LFUN_8c214280_20
    mov.l	@(4,r2),r1
    cmp/eq	r5,r1
    bf	.LFUN_8c214280_1a
    mov	r2,r3
    mov	#0,r2
    bra	.LFUN_8c214280_8
    nop
.LFUN_8c214280_1a:
    mov.l	@(4,r2),r2
    bra	.LFUN_8c214280_8
    nop
.LFUN_8c214280_20:
    mov.l	@r4,r1
    cmp/eq	r5,r1
    bf	.LFUN_8c214280_2e
    mov.l	@(4,r5),r1
    mov.l	r1,@r4
    bra	.LFUN_8c214280_32
    nop
.LFUN_8c214280_2e:
    mov.l	@(4,r5),r1
    mov.l	r1,@(4,r3)
.LFUN_8c214280_32:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c214280,.-FUN_8c214280
#endif

    .section .text.FUN_8c214440,"ax",@progbits
    .align 5
    .global FUN_8c214440
    .type FUN_8c214440,@function
FUN_8c214440:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#-8,r1
    mov	r4,r0
    and	r1,r0
    shlr	r0
    mov	#3,r1
    and	r4,r1
    add	r1,r0
    mov	#4,r1
    and	r4,r1
    tst	r1,r1
    bt	.LFUN_8c214440_1e
    mov.l	.LFUN_8c214440_30,r1
    add	r1,r0
.LFUN_8c214440_1e:
    mov.l	.LFUN_8c214440_34,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c214440_28
    mov.l	.LFUN_8c214440_30,r1
    add	r1,r0
.LFUN_8c214440_28:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c214440_30:
    .long	0x00400000
.LFUN_8c214440_34:
    .long	0x007fffff
    .balign 32
    .size FUN_8c214440,.-FUN_8c214440

    .section .text.FUN_8c214480,"ax",@progbits
    .align 5
    .global FUN_8c214480
    .type FUN_8c214480,@function
FUN_8c214480:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r2
    mov	#0,r3
    mov.l	.LFUN_8c214480_68,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c214480_40
    mov.l	.LFUN_8c214480_6c,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c214480_1a
    mov	#4,r3
    mov.l	.LFUN_8c214480_70,r1
    add	r1,r2
.LFUN_8c214480_1a:
    mov	#-4,r0
    and	r2,r0
    add	r0,r0
    mov	#3,r1
    and	r2,r1
    add	r1,r0
    add	r3,r0
    bra	.LFUN_8c214480_5e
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
.LFUN_8c214480_40:
    mov.l	.LFUN_8c214480_74,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c214480_4c
    mov	#4,r3
    mov.l	.LFUN_8c214480_70,r1
    add	r1,r2
.LFUN_8c214480_4c:
    mov	#-4,r0
    and	r2,r0
    add	r0,r0
    mov	#3,r1
    and	r2,r1
    add	r1,r0
    add	r3,r0
    mov.l	.LFUN_8c214480_78,r1
    add	r1,r0
.LFUN_8c214480_5e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c214480_68:
    .long	0x007fffff
.LFUN_8c214480_6c:
    .long	0x003fffff
.LFUN_8c214480_70:
    .long	0xffc00000
.LFUN_8c214480_74:
    .long	0x00bfffff
.LFUN_8c214480_78:
    .long	0xff800000
    .balign 32, 0
    .size FUN_8c214480,.-FUN_8c214480

    .section .text.FUN_8c215020,"ax",@progbits
    .align 5
    .global FUN_8c215020
    .type FUN_8c215020,@function
FUN_8c215020:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c215020_28,r9
.LFUN_8c215020_e:
    mov	r8,r4
    jsr	@r9
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c215020_e
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c215020_28:
    .long	FUN_8c214fa0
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
    add	#31,r5
    mov	#-32,r1
    and	r1,r5
    mov.l	.LFUN_8c215020_8c,r1
    mov.l	r4,@r1
    mov.l	.LFUN_8c215020_90,r2
    mov	#0,r1
    mov.l	r1,@r2
    add	#4,r2
    mov	#-5,r1
    mov	r5,r3
    shld	r1,r3
    mov	r3,r1
    mov.l	r1,@r2
    add	#4,r2
    mov.w	.LFUN_8c215020_88,r1
    mov.l	r1,@r2
    tst	r5,r5
    bf	.LFUN_8c215020_70
    mov	#0,r0
    bra	.LFUN_8c215020_80
    nop
.LFUN_8c215020_70:
    mov.l	.LFUN_8c215020_94,r2
    mov.l	.LFUN_8c215020_98,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c215020_9c,r1
    mov.l	r5,@r1
    add	#4,r1
    mov	#1,r0
    mov.l	r0,@r1
.LFUN_8c215020_80:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c215020_88:
    .short	0x12c1
    nop
.LFUN_8c215020_8c:
    .long	0xffa00020
.LFUN_8c215020_90:
    .long	0xffa00024
.LFUN_8c215020_94:
    .long	0xa05f6800
.LFUN_8c215020_98:
    .long	0x10000000
.LFUN_8c215020_9c:
    .long	0xa05f6804
    .size FUN_8c215020,.-FUN_8c215020

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2155e0,"ax",@progbits
    .align 5
    .global FUN_8c2155e0
    .type FUN_8c2155e0,@function
FUN_8c2155e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32, 0
    .size FUN_8c2155e0,.-FUN_8c2155e0
#endif

    .section .text.FUN_8c2165c0,"ax",@progbits
    .align 5
    .global FUN_8c2165c0
    .type FUN_8c2165c0,@function
FUN_8c2165c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32, 0
    .size FUN_8c2165c0,.-FUN_8c2165c0

    .section .text.FUN_8c2178c0,"ax",@progbits
    .align 5
    .global FUN_8c2178c0
    .type FUN_8c2178c0,@function
FUN_8c2178c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r8,r1
    add	r5,r1
    cmp/hi	r1,r8
    bt	.LFUN_8c2178c0_28
    mov.l	.LFUN_8c2178c0_38,r10
    mov	r4,r9
    add	r5,r9
.LFUN_8c2178c0_1c:
    mov	r8,r4
    jsr	@r10
    nop
    add	#32,r8
    cmp/hi	r9,r8
    bf	.LFUN_8c2178c0_1c
.LFUN_8c2178c0_28:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2178c0_38:
    .long	_kmyPurgeCache
    .balign 32
    .size FUN_8c2178c0,.-FUN_8c2178c0

    .section .text.FUN_8c217900,"ax",@progbits
    .align 5
    .global FUN_8c217900
    .type FUN_8c217900,@function
FUN_8c217900:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217900_14,r1
    add	r1,r4
    mov.l	@(0,r4),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217900_14:
    .long	0xa05f8000
    .balign 32
    .size FUN_8c217900,.-FUN_8c217900

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c217920,"ax",@progbits
    .align 5
    .global FUN_8c217920
    .type FUN_8c217920,@function
FUN_8c217920:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217920_1c,r1
    mov.l	.LFUN_8c217920_20,r2
    add	r1,r4
    jsr	@r2
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217920_1c:
    .long	0xa5000000
.LFUN_8c217920_20:
    .long	_kmiMemCopy4
    .balign 32
    .size FUN_8c217920,.-FUN_8c217920
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c217960,"ax",@progbits
    .align 5
    .global FUN_8c217960
    .type FUN_8c217960,@function
FUN_8c217960:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217960_1c,r1
    add	r1,r5
    mov.l	.LFUN_8c217960_20,r1
    jsr	@r1
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217960_1c:
    .long	0xa5000000
.LFUN_8c217960_20:
    .long	_kmiMemCopy4
    .balign 32
    .size FUN_8c217960,.-FUN_8c217960
#endif

    .section .text.FUN_8c217b80,"ax",@progbits
    .align 5
    .global FUN_8c217b80
    .type FUN_8c217b80,@function
FUN_8c217b80:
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
    stc	vbr,r0
    mov.w	.LFUN_8c217b80_4c,r1
    mov.l	r4,@(r0,r1)
    mov.l	.LFUN_8c217b80_50,r6
    mov	#0,r1
    mov.l	r1,@r6
    mov.l	.LFUN_8c217b80_54,r7
    mov.l	r1,@r7
    mov.l	.LFUN_8c217b80_58,r1
    mov	#-1,r2
    mov.l	r2,@r1
    add	#8,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c217b80_5c,r1
    mov.l	r1,@r6
    mov	#14,r1
    mov.l	r1,@r7
    stc	sr,r1
    mov.w	.LFUN_8c217b80_4e,r2
    and	r2,r1
    shll2	r3
    shll2	r3
    or	r3,r1
    ldc	r1,sr
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217b80_4c:
    .short	0x0224
.LFUN_8c217b80_4e:
    .short	0xff0f
.LFUN_8c217b80_50:
    .long	0xa05f6930
.LFUN_8c217b80_54:
    .long	0xa05f6938
.LFUN_8c217b80_58:
    .long	0xa05f6900
.LFUN_8c217b80_5c:
    .long	0x002807ec
    .size FUN_8c217b80,.-FUN_8c217b80

    .section .text.FUN_8c217c20,"ax",@progbits
    .align 5
    .global FUN_8c217c20
    .type FUN_8c217c20,@function
FUN_8c217c20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#1,r0
    mov.l	.LFUN_8c217c20_28,r1
    tst	r1,r4
    bt	.LFUN_8c217c20_1e
    mov	#2,r0
    mov.l	.LFUN_8c217c20_2c,r1
    tst	r1,r4
    bt	.LFUN_8c217c20_16
    mov	#3,r0
.LFUN_8c217c20_16:
    mov.l	.LFUN_8c217c20_30,r1
    tst	r1,r4
    bf	.LFUN_8c217c20_1e
    add	#1,r0
.LFUN_8c217c20_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217c20_28:
    .long	0x02000000
.LFUN_8c217c20_2c:
    .long	0x01000000
.LFUN_8c217c20_30:
    .long	0x00400000
    .balign 32
    .size FUN_8c217c20,.-FUN_8c217c20

    .section .text.FUN_8c219840,"ax",@progbits
    .align 5
    .global FUN_8c219840
    .type FUN_8c219840,@function
FUN_8c219840:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r7
    mov.l	.LFUN_8c219840_7c,r1
    mov	r7,r3
    or	r1,r3
    mov	r7,r1
    sub	r5,r1
    shlr2	r1
    add	#2,r1
    mov.l	.LFUN_8c219840_80,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c219840_84,r1
    mov.l	r1,@(4,r3)
    add	#8,r3
    mov.l	.LFUN_8c219840_88,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c219840_8c,r1
    mov.l	r1,@(4,r3)
    mov	#0,r1
    mov.l	r1,@(8,r3)
    mov	r3,r1
    add	#12,r1
    fldi0	fr2
    fmov	fr2,@r1
    add	#4,r1
    fmov	fr2,@r1
    add	#4,r1
    mova	.LFUN_8c219840_90,r0
    fmov	@r0,fr3
    fmov	fr3,@r1
    mov.l	.LFUN_8c219840_94,r1
    mov.l	r1,@(24,r3)
    mov	r3,r1
    add	#28,r1
    fmov	fr2,@r1
    add	#4,r1
    mova	.LFUN_8c219840_98,r0
    fmov	@r0,fr1
    fmov	fr1,@r1
    add	#4,r1
    fmov	fr3,@r1
    mov.l	.LFUN_8c219840_9c,r1
    mov.l	r1,@(40,r3)
    mov	r3,r1
    add	#44,r1
    mova	.LFUN_8c219840_a0,r0
    fmov	@r0,fr1
    fmov	fr1,@r1
    add	#4,r1
    fmov	fr2,@r1
    add	#4,r1
    fmov	fr3,@r1
    mov.l	.LFUN_8c219840_a4,r1
    mov.l	r1,@(56,r3)
    mov	r7,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c219840_7c:
    .long	0xa5000000
.LFUN_8c219840_80:
    .long	0x80200000
.LFUN_8c219840_84:
    .long	0xf0000000
.LFUN_8c219840_88:
    .long	0x00800000
.LFUN_8c219840_8c:
    .long	0x24900000
.LFUN_8c219840_90:
    .long	0x2edbe6ff
.LFUN_8c219840_94:
    .long	0x80ff0000
.LFUN_8c219840_98:
    .long	0x44a00000
.LFUN_8c219840_9c:
    .long	0x8000ff00
.LFUN_8c219840_a0:
    .long	0x45200000
.LFUN_8c219840_a4:
    .long	0x800000ff
    .balign 32
    .size FUN_8c219840,.-FUN_8c219840

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c219900,"ax",@progbits
    .align 5
    .global FUN_8c219900
    .type FUN_8c219900,@function
FUN_8c219900:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r15,r14
    mov.l	.LFUN_8c219900_30,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c219900_34,r1
    mov.l	r1,@(4,r14)
    mov.l	r1,@(8,r14)
    mov.l	r1,@(12,r14)
    mov.l	r1,@(16,r14)
    mov.l	r1,@(20,r14)
    mov.l	.LFUN_8c219900_38,r1
    mov	r14,r5
    mov	#24,r6
    jsr	@r1
    nop
    add	#24,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c219900_30:
    .long	0x10000000
.LFUN_8c219900_34:
    .long	0x80000000
.LFUN_8c219900_38:
    .long	FUN_8c217920
    .balign 32
    .size FUN_8c219900,.-FUN_8c219900
#endif

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c219900,"ax",@progbits
    .align 5
    .global FUN_8c219900
    .type FUN_8c219900,@function
FUN_8c219900:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r15,r14
    mov.l	.LFUN_8c219900_30,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c219900_34,r1
    mov.l	r1,@(4,r14)
    mov.l	r1,@(8,r14)
    mov.l	r1,@(12,r14)
    mov.l	r1,@(16,r14)
    mov.l	r1,@(20,r14)
    mov.l	.LFUN_8c219900_38,r1
    mov	r14,r5
    mov	#24,r6
    jsr	@r1
    nop
    add	#24,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c219900_30:
    .long	0x10000000
.LFUN_8c219900_34:
    .long	0x80000000
.LFUN_8c219900_38:
    .long	FUN_8c2175a0
    .balign 32
    .size FUN_8c219900,.-FUN_8c219900
#endif

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2175a0,"ax",@progbits
    .align 5
    .global FUN_8c2175a0
    .type FUN_8c2175a0,@function
FUN_8c2175a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2175a0_1c,r1
    mov.l	.LFUN_8c2175a0_20,r2
    add	r1,r4
    jsr	@r2
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2175a0_1c:
    .long	0xa5000000
.LFUN_8c2175a0_20:
    .long	_kmiMemCopy4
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2175a0_5c,r1
    add	r1,r5
    mov.l	.LFUN_8c2175a0_60,r1
    jsr	@r1
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2175a0_5c:
    .long	0xa5000000
.LFUN_8c2175a0_60:
    .long	_kmiMemCopy4
    .balign 32
    .size FUN_8c2175a0,.-FUN_8c2175a0
#endif

#endif
