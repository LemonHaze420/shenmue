#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.am2Inflate,"ax",@progbits
    .align 2
    .global _am2InflateCheckHeader
    .type _am2InflateCheckHeader,@function
// @verified - d
_am2InflateCheckHeader:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    bsr	.Linflate_108
    mov	r4,r14
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _am2InflateCheckHeader,.-_am2InflateCheckHeader
    .align 2
    .global _am2Inflate
    .type _am2Inflate,@function
// @verified - d
_am2Inflate:
    stc.l	gbr,@-r15
    sts.l	pr,@-r15
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    add	#36,r14
    mov.l	@r14,r14
    mov.w	.Linflate_e8,r0
    sub	r0,r15
    mov.l	r0,@-r15
    mov	r15,r0
    add	#4,r0
    mov.w	.Linflate_ea,r1
    sub	r1,r15
    mov.l	r1,@-r15
    mov	r15,r1
    add	#4,r1
    mov.w	.Linflate_ec,r2
    sub	r2,r15
    mov.l	r2,@-r15
    mov	r15,r2
    add	#4,r2
    mov	#8,r3
    sub	r3,r15
    mov.l	r3,@-r15
    mov	r15,r3
    add	#4,r3
    ldc	r0,gbr
    mov	r14,r0
    mov	r0,r0
    mov.l	r0,@(76,gbr)
    add	#1,r0
    mov	r0,r0
    mov.l	r0,@(72,gbr)
    mov	r1,r0
    mov	r0,r0
    mov.l	r0,@(68,gbr)
    mov	r3,r0
    mov	r0,r0
    mov.l	r0,@(160,gbr)
    mov	r2,r0
    mov	r0,r0
    mov.l	r0,@(168,gbr)
    mov	#68,r1
    add	r1,r0
    mov	r0,r0
    mov.l	r0,@(172,gbr)
    mov	#64,r1
    add	r1,r0
    mov	r0,r0
    mov.l	r0,@(176,gbr)
    mov.w	.Linflate_ee,r1
    add	r1,r0
    mov	r0,r0
    mov.l	r0,@(180,gbr)
    mov.l	.Linflate_f0,r0
    mov.l	r0,@(44,gbr)
    mov.l	.Linflate_f4,r0
    mov.l	r0,@(48,gbr)
    mov.l	.Linflate_f8,r0
    mov.l	r0,@(52,gbr)
    mov.l	.Linflate_fc,r0
    mov.l	r0,@(56,gbr)
    mov.l	.Linflate_100,r0
    mov.l	r0,@(60,gbr)
    mov.l	.Linflate_104,r0
    mov.l	r0,@(64,gbr)
    mov	#0,r0
    mov.l	r0,@(80,gbr)
    mov.l	r0,@(20,gbr)
    mov.l	r0,@(24,gbr)
    mov.l	r0,@(36,gbr)
    mov.l	r0,@(40,gbr)
    mov	r5,r0
    mov	r0,r0
    mov.l	r0,@(4,gbr)
    mov.l	r0,@(8,gbr)
    mov.l	r0,@(12,gbr)
    mov	r4,r0
    mov	r0,r0
    mov.l	r0,@(0,gbr)
    mov.l	r0,@(28,gbr)
    mov	r4,r14
    mov	r6,r0
    mov	r0,r0
    bsr	.Linflate_108
    mov.l	r0,@(16,gbr)
    cmp/pz	r0
    bf.s	.Linflate_c2
    mov	#0,r0
    bsr	.Linflate_164
    nop
.Linflate_c2:
    mov.l	@r15+,r14
    add	r14,r15
    mov.l	@r15+,r14
    add	r14,r15
    mov.l	@r15+,r14
    add	r14,r15
    mov.l	@r15+,r14
    add	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    lds.l	@r15+,pr
    ldc.l	@r15+,gbr
    rts
    nop
.Linflate_e8:
    .short	0x00c0
.Linflate_ea:
    .short	0x0500
.Linflate_ec:
    .short	0x0548
.Linflate_ee:
    .short	0x0480
.Linflate_f0:
    .long	.Linflate_b0c
.Linflate_f4:
    .long	.Linflate_b30
.Linflate_f8:
    .long	.Linflate_b7c
.Linflate_fc:
    .long	.Linflate_bbc
.Linflate_100:
    .long	.Linflate_bfc
.Linflate_104:
    .long	.Linflate_c38
.Linflate_108:
    sts.l	pr,@-r15
    mov.w	@r14+,r0
    extu.w	r0,r0
    swap.b	r0,r0
    mov.w	.Linflate_14a,r1
    cmp/eq	r0,r1
    bf.s	.Linflate_144
    mov	#-1,r0
    mov.b	@r14+,r0
    cmp/eq	#8,r0
    bf.s	.Linflate_144
    mov	#-1,r0
    mov.b	@r14+,r0
    and	#29,r0
    mov.l	@r14+,r1
    mov.w	@r14+,r1
    tst	#4,r0
    bt	.Linflate_130
    bsr	.Linflate_14c
    mov.w	@r14+,r1
.Linflate_130:
    tst	#8,r0
    bt	.Linflate_138
    bsr	.Linflate_158
    mov.b	@r14+,r1
.Linflate_138:
    tst	#16,r0
    bt.s	.Linflate_144
    mov	#0,r0
    bsr	.Linflate_158
    mov.b	@r14+,r1
    mov	#-1,r0
.Linflate_144:
    lds.l	@r15+,pr
    rts
    nop
.Linflate_14a:
    .short	0x1f8b
.Linflate_14c:
    dt	r1
    bf.s	.Linflate_14c
    mov.b	@r14+,r2
    rts
    add	#-1,r14
    nop
.Linflate_158:
    tst	r1,r1
    bf.s	.Linflate_158
    mov.b	@r14+,r1
    rts
    add	#-1,r14
    nop
.Linflate_164:
    sts.l	pr,@-r15
    bsr	.Linflate_aac
    nop
    cmp/eq	#3,r0
    bt.s	.Linflate_19c
    tst	r0,r0
    bf.s	.Linflate_19c
    mov.b	@(7,r14),r0
    extu.b	r0,r1
    swap.b	r1,r1
    mov.b	@(6,r14),r0
    extu.b	r0,r0
    or	r0,r1
    swap.w	r1,r1
    mov.b	@(5,r14),r0
    extu.b	r0,r0
    or	r0,r1
    swap.b	r1,r1
    mov.b	@(4,r14),r0
    extu.b	r0,r0
    or	r0,r1
    mov.l	@(72,gbr),r0
    mov	r0,r2
    mov.l	@(76,gbr),r0
    sub	r2,r0
    sub	r0,r1
    tst	r1,r1
    bt	.Linflate_1a6
.Linflate_19c:
    mov.l	@(80,gbr),r0
    tst	r0,r0
    mov	r1,r0
    bf	.Linflate_1a6
    mov	#-1,r0
.Linflate_1a6:
    lds.l	@r15+,pr
    rts
    nop
.Linflate_1ac:
    mov.l	r0,@-r15
    mov.l	r1,@-r15
    mov.l	@(24,gbr),r0
    mov	r0,r1
    mov.l	@(20,gbr),r0
    add	r1,r0
    mov.l	r0,@(24,gbr)
    mov	r0,r1
    mov.l	@(8,gbr),r0
    mov.l	r0,@(12,gbr)
    mov.l	@(4,gbr),r0
    add	r1,r0
    mov.l	r0,@(8,gbr)
    mov	#0,r0
    mov.l	r0,@(20,gbr)
    mov.l	@r15+,r1
    rts
    mov.l	@r15+,r0
.Linflate_1d0:
    mov.l	r1,@-r15
    mov.l	r2,@-r15
    mov.l	r3,@-r15
    mov.l	r4,@-r15
    mov.l	r5,@-r15
    mov.l	r6,@-r15
    mov.l	r7,@-r15
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    sts.l	macl,@-r15
    sts.l	mach,@-r15
    stc	gbr,r14
    mov.w	.Linflate_232,r0
    add	r0,r14
    mov.l	@(168,gbr),r0
    mov	r0,r4
    mov	#68,r1
    mov	#0,r2
    add	r1,r4
    shlr2	r1
.Linflate_204:
    dt	r1
    bf.s	.Linflate_204
    mov.l	r2,@-r4
    mov.l	@(128,gbr),r0
    mov	r0,r3
    mov.l	@(132,gbr),r0
    mov	r0,r1
.Linflate_212:
    mov.l	@r3+,r0
    shll2	r0
    mov.l	@(r0,r4),r2
    add	#1,r2
    dt	r1
    bf.s	.Linflate_212
    mov.l	r2,@(r0,r4)
    mov.l	@(132,gbr),r0
    mov.l	@r4,r1
    cmp/eq	r1,r0
    bf.s	.Linflate_234
    mov.l	@(152,gbr),r0
    mov	#0,r0
    mov.l	r0,@(148,gbr)
    bra	.Linflate_4c6
    mov.l	r0,@(152,gbr)
.Linflate_232:
    .short	0x0094
.Linflate_234:
    mov	r0,r5
    mov	#64,r1
    mov	#4,r0
.Linflate_23a:
    cmp/hs	r0,r1
    bf.s	.Linflate_248
    mov.l	@(r0,r4),r2
    tst	r2,r2
    bt.s	.Linflate_23a
    add	#4,r0
    add	#-4,r0
.Linflate_248:
    shlr2	r0
    mov.l	r0,@(184,gbr)
    cmp/hi	r5,r0
    bf	.Linflate_252
    mov	r0,r5
.Linflate_252:
    lds	r0,macl
    mov	r1,r0
    mov	r0,r0
.Linflate_258:
    cmp/pl	r0
    bf.s	.Linflate_266
    mov.l	@(r0,r4),r2
    tst	r2,r2
    bt.s	.Linflate_258
    add	#-4,r0
    add	#4,r0
.Linflate_266:
    shlr2	r0
    mov.l	r0,@(156,gbr)
    cmp/hi	r0,r5
    bf	.Linflate_270
    mov	r0,r5
.Linflate_270:
    lds	r0,mach
    mov	r5,r0
    mov	r0,r0
    mov.l	r0,@(152,gbr)
    sts	macl,r0
    sts	mach,r6
    mov	r0,r3
    mov	#1,r1
    shld	r3,r1
    shll2	r0
    shll2	r6
.Linflate_286:
    cmp/hi	r0,r6
    bf.s	.Linflate_29a
    mov.l	@(r0,r4),r3
    sub	r3,r1
    cmp/pz	r1
    add	#4,r0
    bt.s	.Linflate_286
    shll	r1
    bra	.Linflate_4c6
    mov	#2,r0
.Linflate_29a:
    mov	r6,r0
    mov	r0,r0
    mov.l	@(r0,r4),r3
    sub	r3,r1
    cmp/pz	r1
    bt.s	.Linflate_2ac
    add	r1,r3
    bra	.Linflate_4c6
    mov	#2,r0
.Linflate_2ac:
    mov.l	r3,@(r0,r4)
    mov	r1,r0
    mov	r0,r0
    mov.l	r0,@(164,gbr)
    mov.l	@(180,gbr),r0
    add	#4,r0
    mov	#0,r1
    mov.l	r1,@r0
    mov	r4,r2
    add	#4,r2
    add	#4,r0
    shlr2	r6
.Linflate_2c4:
    dt	r6
    bt.s	.Linflate_2d2
    mov.l	@r2+,r3
    add	r3,r1
    mov.l	r1,@r0
    bra	.Linflate_2c4
    add	#4,r0
.Linflate_2d2:
    mov	#0,r4
    mov.l	@(128,gbr),r0
    mov	r0,r1
    mov.l	@(176,gbr),r0
    mov	r0,r3
    mov.l	@(132,gbr),r0
    mov	r0,r6
    mov.l	@(180,gbr),r0
    mov	r0,r7
    mov.l	@r1+,r2
.Linflate_2e6:
    tst	r2,r2
    bt.s	.Linflate_2fa
    shll2	r2
    add	r7,r2
    mov.l	@r2,r0
    shll2	r0
    mov.l	r4,@(r0,r3)
    add	#4,r0
    shlr2	r0
    mov.l	r0,@r2
.Linflate_2fa:
    add	#1,r4
    cmp/gt	r4,r6
    bt.s	.Linflate_2e6
    mov.l	@r1+,r2
    mov	#0,r1
    mov.l	@(180,gbr),r0
    mov.l	r1,@r0
    mov.l	@(176,gbr),r0
    mov	r0,r3
    mov	#-1,r4
    neg	r5,r6
    mov.l	@(172,gbr),r0
    mov	r0,r7
    mov.l	r1,@r7
    mov	r1,r8
    mov	r1,r9
    mov.l	@(184,gbr),r0
    mov	r0,r10
.Linflate_31e:
    mov.l	@(156,gbr),r0
    cmp/ge	r10,r0
    bt.s	.Linflate_32a
    mov.l	@(168,gbr),r0
    bra	.Linflate_4ae
    nop
.Linflate_32a:
    shll2	r10
    mov.l	@(r0,r10),r2
    shlr2	r10
.Linflate_330:
    tst	r2,r2
    add	#-1,r2
    bf.s	.Linflate_33c
    lds	r2,mach
    bra	.Linflate_31e
    add	#1,r10
.Linflate_33c:
    mov	r5,r0
    add	r6,r0
    cmp/gt	r0,r10
    bf	.Linflate_402
    add	#1,r4
    add	r5,r6
    mov.l	@(156,gbr),r0
    sub	r6,r0
    cmp/hi	r5,r0
    bt.s	.Linflate_354
    mov	r5,r9
    mov	r0,r9
.Linflate_354:
    mov	r10,r11
    sub	r6,r11
    mov	#1,r2
    mov	r11,r0
    mov	r0,r0
    shld	r0,r2
    sts	mach,r0
    add	#1,r0
    cmp/hi	r0,r2
    bf	.Linflate_386
    sub	r0,r2
    mov.l	@(168,gbr),r0
    shll2	r10
    add	r10,r0
    shlr2	r10
.Linflate_372:
    add	#1,r11
    cmp/hi	r11,r9
    bf	.Linflate_386
    shll	r2
    add	#4,r0
    mov.l	@r0,r12
    cmp/hs	r2,r12
    bf.s	.Linflate_372
    sub	r12,r2
    add	r12,r2
.Linflate_386:
    mov	#1,r9
    mov	r11,r0
    mov	r0,r0
    shld	r0,r9
    mov	#8,r0
    mov	r9,r12
    add	#1,r12
    mul.l	r0,r12
    mov.l	r9,@-r15
    bsr	.Linflate_4ec
    sts	macl,r9
    mov.l	@r15+,r9
    mov.l	@(32,gbr),r0
    add	r9,r0
    add	#1,r0
    mov.l	r0,@(32,gbr)
    mov	r8,r0
    add	#8,r0
    mov.l	r0,@r14
    mov	r8,r14
    add	#4,r14
    mov	#0,r12
    mov.l	r12,@r14
    mov	r4,r0
    mov	r0,r0
    shll2	r0
    add	#8,r8
    mov.l	r8,@(r0,r7)
    tst	r4,r4
    bt.s	.Linflate_3fe
    nop
    mov.l	@(180,gbr),r0
    shll2	r4
    mov.l	r1,@(r0,r4)
    shlr2	r4
    mov.l	@(160,gbr),r0
    mov	r0,r12
    mov	r5,r0
    mov	r0,r0
    mov.b	r0,@(1,r12)
    mov	r11,r0
    add	#16,r0
    mov.b	r0,@(0,r12)
    mov.l	r8,@(4,r12)
    mov	r6,r0
    sub	r5,r0
    mov	r1,r11
    neg	r0,r0
    shld	r0,r11
    mov	r4,r0
    add	#-1,r0
    shll2	r0
    mov.l	@(r0,r7),r0
    shll2	r11
    shll	r11
    mov.l	@r12,r13
    mov.l	r13,@(r0,r11)
    mov.l	@(4,r12),r13
    add	#4,r0
    mov.l	r13,@(r0,r11)
.Linflate_3fe:
    bra	.Linflate_33c
    nop
.Linflate_402:
    mov.l	@(160,gbr),r0
    mov	r0,r13
    mov	r10,r0
    sub	r6,r0
    mov.b	r0,@(1,r13)
    mov.l	@(132,gbr),r0
    mov	r0,r12
    shll2	r12
    mov.l	@(176,gbr),r0
    add	r0,r12
    cmp/hs	r12,r3
    bf	.Linflate_420
    mov	#99,r0
    bra	.Linflate_450
    mov.b	r0,@(0,r13)
.Linflate_420:
    mov.l	@(136,gbr),r0
    mov.l	@r3+,r12
    cmp/hi	r12,r0
    bf	.Linflate_43c
    mov.w	.Linflate_43a,r0
    cmp/hi	r12,r0
    bt.s	.Linflate_432
    mov	#16,r0
    add	#-1,r0
.Linflate_432:
    mov.b	r0,@(0,r13)
    extu.w	r12,r0
    bra	.Linflate_450
    mov.w	r0,@(4,r13)
.Linflate_43a:
    .short	0x0100
.Linflate_43c:
    mov.l	@(136,gbr),r0
    sub	r0,r12
    shll	r12
    mov.l	@(144,gbr),r0
    mov.w	@(r0,r12),r0
    extu.b	r0,r0
    mov.b	r0,@(0,r13)
    mov.l	@(140,gbr),r0
    mov.w	@(r0,r12),r0
    mov.w	r0,@(4,r13)
.Linflate_450:
    mov	r10,r0
    sub	r6,r0
    mov	#1,r2
    shld	r0,r2
    mov	r6,r0
    mov	r1,r11
    neg	r0,r0
    shld	r0,r11
.Linflate_460:
    cmp/hi	r11,r9
    bf.s	.Linflate_47a
    mov	r11,r0
    mov	r0,r0
    shll2	r0
    shll	r0
    mov.l	@r13,r12
    mov.l	r12,@(r0,r8)
    mov.l	@(4,r13),r12
    add	#4,r0
    mov.l	r12,@(r0,r8)
    bra	.Linflate_460
    add	r2,r11
.Linflate_47a:
    mov	r10,r0
    add	#-1,r0
    mov	#1,r11
    shld	r0,r11
.Linflate_482:
    tst	r1,r11
    bt.s	.Linflate_48c
    xor	r11,r1
    bra	.Linflate_482
    shlr	r11
.Linflate_48c:
    shll2	r4
    mov.l	@(180,gbr),r0
.Linflate_490:
    mov	r6,r13
    mov	#1,r12
    shld	r13,r12
    add	#-1,r12
    and	r1,r12
    mov.l	@(r0,r4),r13
    cmp/eq	r13,r12
    bt.s	.Linflate_4a6
    add	#-4,r4
    bra	.Linflate_490
    sub	r5,r6
.Linflate_4a6:
    add	#4,r4
    shlr2	r4
    bra	.Linflate_330
    sts	mach,r2
.Linflate_4ae:
    mov.l	@(164,gbr),r0
    mov	r0,r1
    tst	r1,r1
    bf.s	.Linflate_4ba
    mov	#1,r1
    mov	#0,r1
.Linflate_4ba:
    mov.l	@(156,gbr),r0
    cmp/eq	#1,r0
    bf.s	.Linflate_4c4
    mov	#1,r0
    mov	#0,r0
.Linflate_4c4:
    and	r1,r0
.Linflate_4c6:
    lds.l	@r15+,mach
    lds.l	@r15+,macl
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    mov.l	@r15+,r7
    mov.l	@r15+,r6
    mov.l	@r15+,r5
    mov.l	@r15+,r4
    mov.l	@r15+,r3
    mov.l	@r15+,r2
    rts
    mov.l	@r15+,r1
    nop
.Linflate_4ec:
    mov.l	r0,@-r15
    mov.l	@(40,gbr),r0
    mov	r0,r8
    add	r9,r0
    mov.l	r0,@(40,gbr)
    mov.l	@(16,gbr),r0
    add	r0,r8
    mov.l	@(36,gbr),r0
    add	#1,r0
    mov.l	r0,@(36,gbr)
    rts
    mov.l	@r15+,r0
.Linflate_504:
    mov.l	r0,@-r15
    mov	#0,r0
    mov.l	r0,@(36,gbr)
    mov.l	r0,@(40,gbr)
    rts
    mov.l	@r15+,r0
.Linflate_510:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    mov	r4,r3
    mov.l	@(20,gbr),r0
    mov	r0,r11
    shll	r6
    mov.l	@(44,gbr),r0
    mov.w	@(r0,r6),r0
    extu.w	r0,r8
    shlr	r6
    shll	r7
    mov.l	@(44,gbr),r0
    mov.w	@(r0,r7),r0
    shlr	r7
    lds	r7,macl
    extu.w	r0,r7
.Linflate_536:
    bsr	.Linflate_ae4
    mov	r6,r4
    mov	r8,r9
    and	r13,r9
    shll2	r9
    shll	r9
    add	r3,r9
    mov.b	@(0,r9),r0
    extu.b	r0,r10
    mov	#16,r0
    cmp/hi	r0,r10
    bf	.Linflate_582
    mov	#99,r0
.Linflate_550:
    cmp/eq	r0,r10
    bf.s	.Linflate_55a
    mov.b	@(1,r9),r0
    bra	.Linflate_6dc
    mov	#1,r0
.Linflate_55a:
    bsr	.Linflate_b00
    extu.b	r0,r4
    add	#-16,r10
    bsr	.Linflate_ae4
    mov	r10,r4
    mov.l	@(44,gbr),r0
    shll	r10
    mov.w	@(r0,r10),r0
    extu.w	r0,r4
    and	r13,r4
    mov.l	@(4,r9),r9
    shll2	r4
    shll	r4
    add	r4,r9
    mov.b	@(0,r9),r0
    extu.b	r0,r10
    mov	#16,r4
    cmp/hi	r4,r10
    bt.s	.Linflate_550
    mov	#99,r0
.Linflate_582:
    mov.b	@(1,r9),r0
    bsr	.Linflate_b00
    extu.b	r0,r4
    mov	#16,r0
    cmp/eq	r0,r10
    bf.s	.Linflate_5c8
    mov.w	@(4,r9),r0
    extu.b	r0,r4
    mov.l	@(8,gbr),r0
    mov.b	r4,@(r0,r11)
    add	#1,r11
    mov.l	r0,@-r15
    mov.l	@(72,gbr),r0
    dt	r0
    bf.s	.Linflate_5a8
    mov.l	r0,@(72,gbr)
    movt	r0
    neg	r0,r0
    mov.l	r0,@(80,gbr)
.Linflate_5a8:
    bf.s	.Linflate_5b0
    mov.l	@r15+,r0
    bra	.Linflate_6dc
    nop
.Linflate_5b0:
    mov.l	.Linflate_5c4,r4
    cmp/eq	r11,r4
    bf.s	.Linflate_5c0
    mov	r11,r0
    mov	r0,r0
    bsr	.Linflate_1ac
    mov.l	r0,@(20,gbr)
    mov	#0,r11
.Linflate_5c0:
    bra	.Linflate_536
    nop
.Linflate_5c4:
    .long	0x00008000
.Linflate_5c8:
    mov	#15,r0
    cmp/eq	r0,r10
    bf	.Linflate_5d2
    bra	.Linflate_6d4
    nop
.Linflate_5d2:
    bsr	.Linflate_ae4
    mov	r10,r4
    mov.l	@(44,gbr),r0
    shll	r10
    mov.w	@(r0,r10),r0
    shlr	r10
    extu.w	r0,r2
    and	r13,r2
    mov.w	@(4,r9),r0
    extu.w	r0,r0
    add	r0,r2
    bsr	.Linflate_b00
    mov	r10,r4
    bsr	.Linflate_ae4
    sts	macl,r4
    mov	r7,r9
    and	r13,r9
    shll2	r9
    shll	r9
    add	r5,r9
    mov.b	@(0,r9),r0
    extu.b	r0,r10
    mov	#16,r0
    cmp/hi	r0,r10
    bf	.Linflate_638
    mov	#99,r0
.Linflate_606:
    cmp/eq	r0,r10
    bf.s	.Linflate_610
    mov.b	@(1,r9),r0
    bra	.Linflate_6dc
    mov	#1,r0
.Linflate_610:
    bsr	.Linflate_b00
    extu.b	r0,r4
    add	#-16,r10
    bsr	.Linflate_ae4
    mov	r10,r4
    mov.l	@(44,gbr),r0
    shll	r10
    mov.w	@(r0,r10),r0
    extu.w	r0,r4
    and	r13,r4
    shll2	r4
    shll	r4
    mov.l	@(4,r9),r9
    add	r4,r9
    mov.b	@(0,r9),r0
    extu.b	r0,r10
    mov	#16,r4
    cmp/hi	r4,r10
    bt.s	.Linflate_606
    mov	#99,r0
.Linflate_638:
    mov.b	@(1,r9),r0
    bsr	.Linflate_b00
    extu.b	r0,r4
    bsr	.Linflate_ae4
    mov	r10,r4
    mov.l	@(44,gbr),r0
    shll	r10
    mov.w	@(r0,r10),r0
    shlr	r10
    extu.w	r0,r4
    and	r13,r4
    mov.w	@(4,r9),r0
    extu.w	r0,r0
    mov	r11,r1
    sub	r0,r1
    sub	r4,r1
    bsr	.Linflate_b00
    mov	r10,r4
.Linflate_65c:
    mov.w	.Linflate_688,r0
    and	r0,r1
    cmp/hi	r11,r1
    bt.s	.Linflate_668
    mov	r1,r4
    mov	r11,r4
.Linflate_668:
    add	#1,r0
    mov	r0,r10
    sub	r4,r10
    cmp/hi	r2,r10
    bf	.Linflate_674
    mov	r2,r10
.Linflate_674:
    sub	r10,r2
    cmp/hi	r1,r11
    bf.s	.Linflate_68a
    mov.l	@(8,gbr),r0
    mov	r0,r9
    add	r11,r9
    add	r1,r0
    add	r10,r11
    bra	.Linflate_696
    add	r10,r1
.Linflate_688:
    .short	0x7fff
.Linflate_68a:
    mov	r0,r9
    add	r11,r9
    mov.l	@(12,gbr),r0
    add	r1,r0
    add	r10,r11
    add	r10,r1
.Linflate_696:
    mov.b	@r0+,r4
    mov.b	r4,@r9
    mov.l	r0,@-r15
    mov.l	@(72,gbr),r0
    dt	r0
    bf.s	.Linflate_6aa
    mov.l	r0,@(72,gbr)
    movt	r0
    neg	r0,r0
    mov.l	r0,@(80,gbr)
.Linflate_6aa:
    bf.s	.Linflate_6b2
    mov.l	@r15+,r0
    bra	.Linflate_6dc
    nop
.Linflate_6b2:
    dt	r10
    bf.s	.Linflate_696
    add	#1,r9
    mov.l	.Linflate_6d0,r4
    cmp/eq	r11,r4
    bf.s	.Linflate_6c8
    mov	r11,r0
    mov	r0,r0
    bsr	.Linflate_1ac
    mov.l	r0,@(20,gbr)
    mov	#0,r11
.Linflate_6c8:
    tst	r2,r2
    bf	.Linflate_65c
    bra	.Linflate_536
    nop
.Linflate_6d0:
    .long	0x00008000
.Linflate_6d4:
    mov	r11,r0
    mov	r0,r0
    mov.l	r0,@(20,gbr)
    mov	#0,r0
.Linflate_6dc:
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Linflate_6e8:
    sts.l	pr,@-r15
    mov	r12,r0
    and	#7,r0
    bsr	.Linflate_b00
    mov	r0,r4
    bsr	.Linflate_ae4
    mov	#16,r4
    bsr	.Linflate_b00
    extu.w	r13,r5
    bsr	.Linflate_ae4
    mov	#16,r4
    not	r13,r0
    extu.w	r0,r0
    cmp/eq	r0,r5
    bf	.Linflate_764
    bsr	.Linflate_b00
    nop
    mov.l	@(8,gbr),r0
    mov	r0,r6
    mov.l	@(20,gbr),r0
    mov	r0,r7
    tst	r5,r5
.Linflate_714:
    bt.s	.Linflate_758
    add	#-1,r5
    bsr	.Linflate_ae4
    mov	#8,r4
    mov	r6,r0
    mov	r0,r0
    mov.b	r13,@(r0,r7)
    add	#1,r7
    mov.l	r0,@-r15
    mov.l	@(72,gbr),r0
    dt	r0
    bf.s	.Linflate_734
    mov.l	r0,@(72,gbr)
    movt	r0
    neg	r0,r0
    mov.l	r0,@(80,gbr)
.Linflate_734:
    bt.s	.Linflate_764
    mov.l	@r15+,r0
    mov.l	.Linflate_754,r4
    cmp/eq	r7,r4
    bf.s	.Linflate_74c
    mov	r7,r0
    mov	r0,r0
    bsr	.Linflate_1ac
    mov.l	r0,@(20,gbr)
    mov.l	@(8,gbr),r0
    mov	r0,r6
    mov	#0,r7
.Linflate_74c:
    bsr	.Linflate_b00
    mov	#8,r4
    bra	.Linflate_714
    tst	r5,r5
.Linflate_754:
    .long	0x00008000
.Linflate_758:
    mov	r7,r0
    mov	r0,r0
    mov.l	r0,@(20,gbr)
    lds.l	@r15+,pr
    rts
    mov	#0,r0
.Linflate_764:
    lds.l	@r15+,pr
    rts
    mov	#1,r0
    nop
.Linflate_76c:
    sts.l	pr,@-r15
    mov.l	@(68,gbr),r0
    mov.w	.Linflate_7d4,r1
    add	r0,r1
    mov	#8,r2
    mov	#8,r0
.Linflate_778:
    dt	r2
    bf.s	.Linflate_778
    mov.l	r0,@-r1
    mov	#24,r2
    mov	#7,r0
.Linflate_782:
    dt	r2
    bf.s	.Linflate_782
    mov.l	r0,@-r1
    mov	#112,r2
    mov	#9,r0
.Linflate_78c:
    dt	r2
    bf.s	.Linflate_78c
    mov.l	r0,@-r1
    mov.w	.Linflate_7d6,r2
    mov	#8,r0
.Linflate_796:
    dt	r2
    bf.s	.Linflate_796
    mov.l	r0,@-r1
    mov	#7,r0
    mov.l	r0,@(112,gbr)
    mov	r1,r0
    mov	r0,r0
    mov.l	r0,@(128,gbr)
    mov.w	.Linflate_7d8,r0
    mov.l	r0,@(132,gbr)
    mov.w	.Linflate_7da,r0
    mov.l	r0,@(136,gbr)
    mov.l	@(52,gbr),r0
    mov.l	r0,@(140,gbr)
    mov.l	@(56,gbr),r0
    mov.l	r0,@(144,gbr)
    mov.l	@(108,gbr),r0
    mov.l	r0,@(148,gbr)
    mov.l	@(112,gbr),r0
    bsr	.Linflate_1d0
    mov.l	r0,@(152,gbr)
    tst	r0,r0
    mov.l	r0,@-r15
    mov.l	@(148,gbr),r0
    mov.l	r0,@(108,gbr)
    mov.l	@(152,gbr),r0
    mov.l	r0,@(112,gbr)
    bt.s	.Linflate_7dc
    mov.l	@r15+,r0
    bra	.Linflate_848
    nop
.Linflate_7d4:
    .short	0x0480
.Linflate_7d6:
    .short	0x0090
.Linflate_7d8:
    .short	0x0120
.Linflate_7da:
    .short	0x0101
.Linflate_7dc:
    mov	#120,r1
    mov.l	@(68,gbr),r0
    add	r0,r1
    mov	#5,r0
    mov	#30,r2
.Linflate_7e6:
    dt	r2
    bf.s	.Linflate_7e6
    mov.l	r0,@-r1
    mov	#5,r0
    mov.l	r0,@(120,gbr)
    mov	r1,r0
    mov	r0,r0
    mov.l	r0,@(128,gbr)
    mov	#30,r0
    mov.l	r0,@(132,gbr)
    mov	#0,r0
    mov.l	r0,@(136,gbr)
    mov.l	@(60,gbr),r0
    mov.l	r0,@(140,gbr)
    mov.l	@(64,gbr),r0
    mov.l	r0,@(144,gbr)
    mov.l	@(116,gbr),r0
    mov.l	r0,@(148,gbr)
    mov.l	@(120,gbr),r0
    bsr	.Linflate_1d0
    mov.l	r0,@(152,gbr)
    mov.l	r0,@-r15
    mov	#1,r1
    cmp/gt	r1,r0
    mov.l	@(148,gbr),r0
    mov.l	r0,@(116,gbr)
    mov.l	@(152,gbr),r0
    mov.l	r0,@(120,gbr)
    bf.s	.Linflate_82a
    mov.l	@r15+,r0
    bsr	.Linflate_504
    nop
    bra	.Linflate_848
    nop
.Linflate_82a:
    mov.l	@(108,gbr),r0
    mov	r0,r4
    mov.l	@(116,gbr),r0
    mov	r0,r5
    mov.l	@(112,gbr),r0
    mov	r0,r6
    mov.l	@(120,gbr),r0
    bsr	.Linflate_510
    mov	r0,r7
    tst	r0,r0
    bf.s	.Linflate_848
    mov	#1,r0
    bsr	.Linflate_504
    nop
    mov	#0,r0
.Linflate_848:
    lds.l	@r15+,pr
    rts
    nop
    nop
.Linflate_850:
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    bsr	.Linflate_ae4
    mov	#5,r4
    mov	#31,r0
    and	r13,r0
    mov.w	.Linflate_8b0,r5
    add	r5,r0
    mov.l	r0,@(100,gbr)
    mov	r0,r6
    bsr	.Linflate_b00
    mov	#5,r4
    bsr	.Linflate_ae4
    mov	#5,r4
    mov	#31,r0
    and	r13,r0
    add	#1,r0
    mov.l	r0,@(104,gbr)
    mov	r0,r7
    bsr	.Linflate_b00
    mov	#5,r4
    bsr	.Linflate_ae4
    mov	#4,r4
    mov	#15,r0
    and	r13,r0
    add	#4,r0
    mov	r0,r3
    bsr	.Linflate_b00
    mov	#4,r4
    mov	#0,r5
    shll2	r3
    mov.l	@(68,gbr),r0
    mov	r0,r10
    mov.l	@(48,gbr),r0
    mov	#3,r4
    cmp/hi	r5,r3
.Linflate_898:
    bf	.Linflate_8b2
    bsr	.Linflate_ae4
    mov	#7,r2
    mov.l	@(48,gbr),r0
    and	r13,r2
    mov.l	@(r0,r5),r0
    shll2	r0
    mov.l	r2,@(r0,r10)
    bsr	.Linflate_b00
    add	#4,r5
    bra	.Linflate_898
    cmp/hi	r5,r3
.Linflate_8b0:
    .short	0x0101
.Linflate_8b2:
    mov	#0,r1
    mov	#76,r3
.Linflate_8b6:
    cmp/hi	r5,r3
    bf.s	.Linflate_8c6
    mov.l	@(48,gbr),r0
    mov.l	@(r0,r5),r0
    shll2	r0
    mov.l	r1,@(r0,r10)
    bra	.Linflate_8b6
    add	#4,r5
.Linflate_8c6:
    shlr2	r3
    mov	#7,r0
    mov.l	r0,@(92,gbr)
    mov	r10,r0
    mov	r0,r0
    mov.l	r0,@(128,gbr)
    mov	#19,r0
    mov.l	r0,@(132,gbr)
    mov.l	r0,@(136,gbr)
    mov	#0,r0
    mov.l	r0,@(140,gbr)
    mov.l	r0,@(144,gbr)
    mov.l	@(84,gbr),r0
    mov.l	r0,@(148,gbr)
    mov.l	@(92,gbr),r0
    bsr	.Linflate_1d0
    mov.l	r0,@(152,gbr)
    mov.l	r0,@-r15
    tst	r0,r0
    mov.l	@(148,gbr),r0
    mov.l	r0,@(84,gbr)
    mov.l	@(152,gbr),r0
    mov.l	r0,@(92,gbr)
    bt.s	.Linflate_904
    mov.l	@r15+,r0
    cmp/eq	#1,r0
    bf	.Linflate_900
    bsr	.Linflate_504
    nop
.Linflate_900:
    bra	.Linflate_a5c
    nop
.Linflate_904:
    mov	r6,r0
    add	r7,r0
    mov	r0,r1
    mov.l	@(92,gbr),r0
    mov	r0,r2
    mov.l	@(44,gbr),r0
    shll	r2
    mov.w	@(r0,r2),r0
    extu.w	r0,r3
    mov	#0,r0
    mov	r0,r5
    mov	r0,r6
    cmp/hi	r5,r1
.Linflate_91e:
    bf	.Linflate_9c0
    bsr	.Linflate_ae4
    mov	r2,r4
    mov	r3,r4
    and	r13,r4
    mov.l	@(84,gbr),r0
    shll2	r4
    shll	r4
    add	r4,r0
    mov.l	r0,@(88,gbr)
    mov.b	@(1,r0),r0
    extu.b	r0,r7
    bsr	.Linflate_b00
    mov	r7,r4
    mov.l	@(88,gbr),r0
    mov.w	@(4,r0),r0
    extu.w	r0,r7
    mov	#16,r4
    cmp/hi	r7,r4
    bf.s	.Linflate_956
    mov	r5,r0
    mov	r0,r0
    shll2	r0
    mov.l	r7,@(r0,r10)
    mov	r7,r6
    add	#1,r5
    bra	.Linflate_91e
    cmp/hi	r5,r1
.Linflate_956:
    mov	#16,r0
    cmp/eq	r0,r7
    bf.s	.Linflate_972
    mov	#17,r0
    bsr	.Linflate_ae4
    mov	#2,r4
    mov	#3,r0
    and	r13,r0
    add	#3,r0
    mov	r0,r7
    bsr	.Linflate_b00
    mov	#2,r4
    bra	.Linflate_99e
    mov	r7,r4
.Linflate_972:
    cmp/eq	r0,r7
    bf.s	.Linflate_98c
    mov	#0,r6
    bsr	.Linflate_ae4
    mov	#3,r4
    mov	#7,r0
    and	r13,r0
    add	#3,r0
    mov	r0,r7
    bsr	.Linflate_b00
    mov	#3,r4
    bra	.Linflate_99e
    mov	r7,r4
.Linflate_98c:
    bsr	.Linflate_ae4
    mov	#7,r4
    mov	#127,r0
    and	r13,r0
    add	#11,r0
    mov	r0,r7
    bsr	.Linflate_b00
    mov	#7,r4
    mov	r7,r4
.Linflate_99e:
    add	r5,r4
    cmp/hi	r1,r4
    bt.s	.Linflate_9bc
    mov	r5,r0
    shll2	r0
    tst	r7,r7
.Linflate_9aa:
    bt.s	.Linflate_9b4
    dt	r7
    mov.l	r6,@(r0,r10)
    bra	.Linflate_9aa
    add	#4,r0
.Linflate_9b4:
    shlr2	r0
    mov	r0,r5
    bra	.Linflate_91e
    cmp/hi	r5,r1
.Linflate_9bc:
    bra	.Linflate_a5c
    mov	#1,r0
.Linflate_9c0:
    bsr	.Linflate_504
    nop
    mov	#9,r0
    mov.l	r0,@(92,gbr)
    mov	r10,r0
    mov	r0,r0
    mov.l	r0,@(128,gbr)
    mov.l	@(100,gbr),r0
    mov.l	r0,@(132,gbr)
    mov.w	.Linflate_a04,r0
    mov.l	r0,@(136,gbr)
    mov.l	@(52,gbr),r0
    mov.l	r0,@(140,gbr)
    mov.l	@(56,gbr),r0
    mov.l	r0,@(144,gbr)
    mov.l	@(84,gbr),r0
    mov.l	r0,@(148,gbr)
    mov.l	@(92,gbr),r0
    bsr	.Linflate_1d0
    mov.l	r0,@(152,gbr)
    mov.l	r0,@-r15
    tst	r0,r0
    mov.l	@(148,gbr),r0
    mov.l	r0,@(84,gbr)
    mov.l	@(152,gbr),r0
    mov.l	r0,@(92,gbr)
    bt.s	.Linflate_a06
    mov.l	@r15+,r0
    cmp/eq	#1,r0
    bf	.Linflate_a00
    bsr	.Linflate_504
    nop
.Linflate_a00:
    bra	.Linflate_a5c
    nop
.Linflate_a04:
    .short	0x0101
.Linflate_a06:
    mov	#6,r0
    mov.l	r0,@(96,gbr)
    mov.l	@(100,gbr),r0
    shll2	r0
    add	r10,r0
    mov.l	r0,@(128,gbr)
    mov.l	@(104,gbr),r0
    mov.l	r0,@(132,gbr)
    mov	#0,r0
    mov.l	r0,@(136,gbr)
    mov.l	@(60,gbr),r0
    mov.l	r0,@(140,gbr)
    mov.l	@(64,gbr),r0
    mov.l	r0,@(144,gbr)
    mov.l	@(88,gbr),r0
    mov.l	r0,@(148,gbr)
    mov.l	@(96,gbr),r0
    bsr	.Linflate_1d0
    mov.l	r0,@(152,gbr)
    mov.l	r0,@-r15
    tst	r0,r0
    mov.l	@(148,gbr),r0
    mov.l	r0,@(88,gbr)
    mov.l	@(152,gbr),r0
    mov.l	r0,@(96,gbr)
    bt.s	.Linflate_a44
    mov.l	@r15+,r0
    bsr	.Linflate_504
    nop
    bra	.Linflate_a5c
    nop
.Linflate_a44:
    stc	gbr,r0
    add	#84,r0
    mov.l	@r0+,r4
    mov.l	@r0+,r5
    mov.l	@r0+,r6
    bsr	.Linflate_510
    mov.l	@r0+,r7
    tst	r0,r0
    bf.s	.Linflate_a5c
    mov	#1,r0
    bsr	.Linflate_504
    mov	#0,r0
.Linflate_a5c:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r10
    nop
.Linflate_a64:
    sts.l	pr,@-r15
    bsr	.Linflate_ae4
    mov	#1,r4
    and	r13,r0
    mov.l	r0,@-r15
    bsr	.Linflate_b00
    mov	#1,r4
    bsr	.Linflate_ae4
    mov	#2,r4
    mov	#3,r0
    and	r13,r0
    bsr	.Linflate_b00
    mov	#2,r4
    shll2	r0
    mov.l	.Linflate_a94,r1
    add	r0,r1
    mov.l	@r1,r1
    jsr	@r1
    nop
    mov.l	@r15+,r4
    lds.l	@r15+,pr
    rts
    nop
    nop
.Linflate_a94:
    .long	.Linflate_a98
.Linflate_a98:
    .long	.Linflate_6e8
    .long	.Linflate_76c
    .long	.Linflate_850
    .long	.Linflate_aa8
.Linflate_aa8:
    rts
    mov	#2,r0
.Linflate_aac:
    sts.l	pr,@-r15
    mov.l	r11,@-r15
    mov	#0,r0
    mov.l	r0,@(20,gbr)
    mov	r0,r13
    mov	r0,r12
    mov	r0,r11
.Linflate_aba:
    bsr	.Linflate_a64
    mov.l	r0,@(32,gbr)
    tst	r0,r0
    bf	.Linflate_ada
    mov.l	@(32,gbr),r0
    cmp/hi	r11,r0
    bf.s	.Linflate_acc
    tst	r4,r4
    mov	r0,r11
.Linflate_acc:
    bt.s	.Linflate_aba
    mov	#0,r0
    mov.l	@(20,gbr),r0
    tst	r0,r0
    bt	.Linflate_ada
    bsr	.Linflate_1ac
    mov	#0,r0
.Linflate_ada:
    mov.l	@r15+,r11
    lds.l	@r15+,pr
    rts
    nop
    nop
.Linflate_ae4:
    mov.l	r1,@-r15
    mov	#0,r1
.Linflate_ae8:
    cmp/gt	r12,r4
    bf.s	.Linflate_af8
    or	r1,r13
    mov.b	@r14+,r1
    extu.b	r1,r1
    shld	r12,r1
    bra	.Linflate_ae8
    add	#8,r12
.Linflate_af8:
    mov.l	@r15+,r1
    rts
    mov	r4,r0
    nop
.Linflate_b00:
    sub	r4,r12
    neg	r4,r4
    shld	r4,r13
    rts
    neg	r4,r4
    nop
.Linflate_b0c:
    .short	0x0000
    .short	0x0001
    .short	0x0003
    .short	0x0007
    .short	0x000f
    .short	0x001f
    .short	0x003f
    .short	0x007f
    .short	0x00ff
    .short	0x01ff
    .short	0x03ff
    .short	0x07ff
    .short	0x0fff
    .short	0x1fff
    .short	0x3fff
    .short	0x7fff
    .short	0xffff
    .short	0x0009
.Linflate_b30:
    .long	0x00000010
    .long	0x00000011
    .long	0x00000012
    .long	0x00000000
    .long	0x00000008
    .long	0x00000007
    .long	0x00000009
    .long	0x00000006
    .long	0x0000000a
    .long	0x00000005
    .long	0x0000000b
    .long	0x00000004
    .long	0x0000000c
    .long	0x00000003
    .long	0x0000000d
    .long	0x00000002
    .long	0x0000000e
    .long	0x00000001
    .long	0x0000000f
.Linflate_b7c:
    .short	0x0003
    .short	0x0004
    .short	0x0005
    .short	0x0006
    .short	0x0007
    .short	0x0008
    .short	0x0009
    .short	0x000a
    .short	0x000b
    .short	0x000d
    .short	0x000f
    .short	0x0011
    .short	0x0013
    .short	0x0017
    .short	0x001b
    .short	0x001f
    .short	0x0023
    .short	0x002b
    .short	0x0033
    .short	0x003b
    .short	0x0043
    .short	0x0053
    .short	0x0063
    .short	0x0073
    .short	0x0083
    .short	0x00a3
    .short	0x00c3
    .short	0x00e3
    .short	0x0102
    .short	0x0000
    .short	0x0000
    .short	0x0009
.Linflate_bbc:
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0001
    .short	0x0001
    .short	0x0001
    .short	0x0001
    .short	0x0002
    .short	0x0002
    .short	0x0002
    .short	0x0002
    .short	0x0003
    .short	0x0003
    .short	0x0003
    .short	0x0003
    .short	0x0004
    .short	0x0004
    .short	0x0004
    .short	0x0004
    .short	0x0005
    .short	0x0005
    .short	0x0005
    .short	0x0005
    .short	0x0000
    .short	0x0063
    .short	0x0063
    .short	0x0009
.Linflate_bfc:
    .short	0x0001
    .short	0x0002
    .short	0x0003
    .short	0x0004
    .short	0x0005
    .short	0x0007
    .short	0x0009
    .short	0x000d
    .short	0x0011
    .short	0x0019
    .short	0x0021
    .short	0x0031
    .short	0x0041
    .short	0x0061
    .short	0x0081
    .short	0x00c1
    .short	0x0101
    .short	0x0181
    .short	0x0201
    .short	0x0301
    .short	0x0401
    .short	0x0601
    .short	0x0801
    .short	0x0c01
    .short	0x1001
    .short	0x1801
    .short	0x2001
    .short	0x3001
    .short	0x4001
    .short	0x6001
.Linflate_c38:
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0001
    .short	0x0001
    .short	0x0002
    .short	0x0002
    .short	0x0003
    .short	0x0003
    .short	0x0004
    .short	0x0004
    .short	0x0005
    .short	0x0005
    .short	0x0006
    .short	0x0006
    .short	0x0007
    .short	0x0007
    .short	0x0008
    .short	0x0008
    .short	0x0009
    .short	0x0009
    .short	0x000a
    .short	0x000a
    .short	0x000b
    .short	0x000b
    .short	0x000c
    .short	0x000c
    .short	0x000d
    .short	0x000d
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .size _am2Inflate,.-_am2Inflate

#endif
