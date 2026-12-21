#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c20d200,"ax",@progbits
    .align 5
    .global FUN_8c20d200
    .type FUN_8c20d200,@function
FUN_8c20d200:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20d200_10,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20d200_10:
    .long	_DAT_8c2649b0
    .balign 32
    .size FUN_8c20d200,.-FUN_8c20d200
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f34c0,"ax",@progbits
    .align 5
    .global FUN_8c1f34c0
    .type FUN_8c1f34c0,@function
FUN_8c1f34c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#31,r1
    cmp/hi	r1,r4
    bt	.LFUN_8c1f34c0_12
    mov.l	.LFUN_8c1f34c0_1c,r1
    mov	r4,r0
    shll2	r0
    mov.l	r5,@(r0,r1)
.LFUN_8c1f34c0_12:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f34c0_1c:
    .long	_DAT_8c30c898
    .size FUN_8c1f34c0,.-FUN_8c1f34c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f34e0,"ax",@progbits
    .align 5
    .global FUN_8c1f34e0
    .type FUN_8c1f34e0,@function
FUN_8c1f34e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r2
    add	r4,r2
    mov.l	.LFUN_8c1f34e0_30,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_2e,r0
    mov.l	@(r0,r1),r1
    add	r1,r2
    mov	#12,r1
    mul.l	r1,r2
    sts	macl,r0
    mov.l	.LFUN_8c1f34e0_34,r2
    mov	r0,r1
    add	r2,r1
    mov.l	r5,@(8,r1)
    mov.l	r6,@(4,r1)
    mov.l	r4,@(r0,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f34e0_2e:
    .short	0x0fc0
.LFUN_8c1f34e0_30:
    .long	_DAT_8c30cf84
.LFUN_8c1f34e0_34:
    .long	_DAT_8c30c3b0
    .balign 32
    .size FUN_8c1f34e0,.-FUN_8c1f34e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3520,"ax",@progbits
    .align 5
    .global FUN_8c1f3520
    .type FUN_8c1f3520,@function
FUN_8c1f3520:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f3520_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3520_40
    mov.l	.LFUN_8c1f3520_8c,r1
    mov.l	.LFUN_8c1f3520_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3520_76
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
.LFUN_8c1f3520_40:
    mov.l	.LFUN_8c1f3520_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3520_5a
    mov.l	.LFUN_8c1f3520_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3520_5a:
    mov.l	.LFUN_8c1f3520_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3520_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3520_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3520_74
    mov.l	.LFUN_8c1f3520_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3520_74:
    mov	r8,r0
.LFUN_8c1f3520_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3520_86:
    .short	0x10e8
.LFUN_8c1f3520_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f3520_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f3520_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3520_94:
    .long	FUN_8c1f62e0
.LFUN_8c1f3520_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3520_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f3520_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3520,.-FUN_8c1f3520
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3260_us,"ax",@progbits
    .align 5
    .global FUN_8c1f3260_us
    .type FUN_8c1f3260_us,@function
FUN_8c1f3260_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f3260_us_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3260_us_40
    mov.l	.LFUN_8c1f3260_us_8c,r1
    mov.l	.LFUN_8c1f3260_us_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3260_us_76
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
.LFUN_8c1f3260_us_40:
    mov.l	.LFUN_8c1f3260_us_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3260_us_5a
    mov.l	.LFUN_8c1f3260_us_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3260_us_5a:
    mov.l	.LFUN_8c1f3260_us_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3260_us_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3260_us_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3260_us_74
    mov.l	.LFUN_8c1f3260_us_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3260_us_74:
    mov	r8,r0
.LFUN_8c1f3260_us_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3260_us_86:
    .short	0x10e8
.LFUN_8c1f3260_us_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f3260_us_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f3260_us_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3260_us_94:
    .long	FUN_8c1f6520
.LFUN_8c1f3260_us_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3260_us_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f3260_us_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3260_us,.-FUN_8c1f3260_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3320_us,"ax",@progbits
    .align 5
    .global FUN_8c1f3320_us
    .type FUN_8c1f3320_us,@function
FUN_8c1f3320_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f3320_us_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3320_us_40
    mov.l	.LFUN_8c1f3320_us_8c,r1
    mov.l	.LFUN_8c1f3320_us_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3320_us_76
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
.LFUN_8c1f3320_us_40:
    mov.l	.LFUN_8c1f3320_us_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3320_us_5a
    mov.l	.LFUN_8c1f3320_us_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3320_us_5a:
    mov.l	.LFUN_8c1f3320_us_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3320_us_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3320_us_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3320_us_74
    mov.l	.LFUN_8c1f3320_us_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3320_us_74:
    mov	r8,r0
.LFUN_8c1f3320_us_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3320_us_86:
    .short	0x10e8
.LFUN_8c1f3320_us_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f3320_us_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f3320_us_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3320_us_94:
    .long	FUN_8c1f6460
.LFUN_8c1f3320_us_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3320_us_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f3320_us_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3320_us,.-FUN_8c1f3320_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f33e0_us,"ax",@progbits
    .align 5
    .global FUN_8c1f33e0_us
    .type FUN_8c1f33e0_us,@function
FUN_8c1f33e0_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f33e0_us_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f33e0_us_40
    mov.l	.LFUN_8c1f33e0_us_8c,r1
    mov.l	.LFUN_8c1f33e0_us_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f33e0_us_76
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
.LFUN_8c1f33e0_us_40:
    mov.l	.LFUN_8c1f33e0_us_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f33e0_us_5a
    mov.l	.LFUN_8c1f33e0_us_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f33e0_us_5a:
    mov.l	.LFUN_8c1f33e0_us_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f33e0_us_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f33e0_us_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f33e0_us_74
    mov.l	.LFUN_8c1f33e0_us_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f33e0_us_74:
    mov	r8,r0
.LFUN_8c1f33e0_us_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f33e0_us_86:
    .short	0x10e8
.LFUN_8c1f33e0_us_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f33e0_us_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f33e0_us_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f33e0_us_94:
    .long	FUN_8c1f63a0
.LFUN_8c1f33e0_us_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f33e0_us_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f33e0_us_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f33e0_us,.-FUN_8c1f33e0_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3820,"ax",@progbits
    .align 5
    .global FUN_8c1f3820
    .type FUN_8c1f3820,@function
FUN_8c1f3820:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f3820_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3820_40
    mov.l	.LFUN_8c1f3820_8c,r1
    mov.l	.LFUN_8c1f3820_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3820_76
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
.LFUN_8c1f3820_40:
    mov.l	.LFUN_8c1f3820_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3820_5a
    mov.l	.LFUN_8c1f3820_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3820_5a:
    mov.l	.LFUN_8c1f3820_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3820_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3820_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3820_74
    mov.l	.LFUN_8c1f3820_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3820_74:
    mov	r8,r0
.LFUN_8c1f3820_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3820_86:
    .short	0x10e8
.LFUN_8c1f3820_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f3820_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f3820_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3820_94:
    .long	FUN_8c1f6220
.LFUN_8c1f3820_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3820_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f3820_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3820,.-FUN_8c1f3820
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3860_us,"ax",@progbits
    .align 5
    .global FUN_8c1f3860_us
    .type FUN_8c1f3860_us,@function
FUN_8c1f3860_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f3860_us_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3860_us_40
    mov.l	.LFUN_8c1f3860_us_8c,r1
    mov.l	.LFUN_8c1f3860_us_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3860_us_76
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
.LFUN_8c1f3860_us_40:
    mov.l	.LFUN_8c1f3860_us_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3860_us_5a
    mov.l	.LFUN_8c1f3860_us_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3860_us_5a:
    mov.l	.LFUN_8c1f3860_us_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3860_us_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3860_us_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3860_us_74
    mov.l	.LFUN_8c1f3860_us_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3860_us_74:
    mov	r8,r0
.LFUN_8c1f3860_us_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3860_us_86:
    .short	0x10e8
.LFUN_8c1f3860_us_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f3860_us_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f3860_us_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3860_us_94:
    .long	FUN_8c1f69a0
.LFUN_8c1f3860_us_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3860_us_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f3860_us_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3860_us,.-FUN_8c1f3860_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3920_us,"ax",@progbits
    .align 5
    .global FUN_8c1f3920_us
    .type FUN_8c1f3920_us,@function
FUN_8c1f3920_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f3920_us_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3920_us_40
    mov.l	.LFUN_8c1f3920_us_8c,r1
    mov.l	.LFUN_8c1f3920_us_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3920_us_76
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
.LFUN_8c1f3920_us_40:
    mov.l	.LFUN_8c1f3920_us_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3920_us_5a
    mov.l	.LFUN_8c1f3920_us_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3920_us_5a:
    mov.l	.LFUN_8c1f3920_us_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3920_us_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3920_us_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3920_us_74
    mov.l	.LFUN_8c1f3920_us_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3920_us_74:
    mov	r8,r0
.LFUN_8c1f3920_us_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3920_us_86:
    .short	0x10e8
.LFUN_8c1f3920_us_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f3920_us_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f3920_us_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3920_us_94:
    .long	FUN_8c1f6a60
.LFUN_8c1f3920_us_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3920_us_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f3920_us_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3920_us,.-FUN_8c1f3920_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c207b80_us,"ax",@progbits
    .align 5
    .global FUN_8c207b80_us
    .type FUN_8c207b80_us,@function
FUN_8c207b80_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c207b80_us_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c207b80_us_40
    mov.l	.LFUN_8c207b80_us_8c,r1
    mov.l	.LFUN_8c207b80_us_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c207b80_us_76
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
.LFUN_8c207b80_us_40:
    mov.l	.LFUN_8c207b80_us_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c207b80_us_5a
    mov.l	.LFUN_8c207b80_us_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c207b80_us_5a:
    mov.l	.LFUN_8c207b80_us_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c207b80_us_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207b80_us_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207b80_us_74
    mov.l	.LFUN_8c207b80_us_a0,r1
    jsr	@r1
    nop
.LFUN_8c207b80_us_74:
    mov	r8,r0
.LFUN_8c207b80_us_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207b80_us_86:
    .short	0x10e8
.LFUN_8c207b80_us_88:
    .long	_DAT_8c1f6960
.LFUN_8c207b80_us_8c:
    .long	FUN_8c1f4740
.LFUN_8c207b80_us_90:
    .long	_DAT_8c23be3c+32
.LFUN_8c207b80_us_94:
    .long	FUN_8c208340
.LFUN_8c207b80_us_98:
    .long	FUN_8c1f34e0
.LFUN_8c207b80_us_9c:
    .long	_DAT_8c30cf84
.LFUN_8c207b80_us_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207b80_us,.-FUN_8c207b80_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f38e0,"ax",@progbits
    .align 5
    .global FUN_8c1f38e0
    .type FUN_8c1f38e0,@function
FUN_8c1f38e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r7,r10
    mov.l	.LFUN_8c1f38e0_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f38e0_40
    mov.l	.LFUN_8c1f38e0_8c,r1
    mov.l	.LFUN_8c1f38e0_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f38e0_76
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
.LFUN_8c1f38e0_40:
    mov.l	.LFUN_8c1f38e0_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f38e0_5a
    mov.l	.LFUN_8c1f38e0_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f38e0_5a:
    mov.l	.LFUN_8c1f38e0_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f38e0_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f38e0_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f38e0_74
    mov.l	.LFUN_8c1f38e0_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f38e0_74:
    mov	r8,r0
.LFUN_8c1f38e0_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f38e0_86:
    .short	0x10e8
.LFUN_8c1f38e0_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f38e0_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f38e0_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f38e0_94:
    .long	FUN_8c1f65e0
.LFUN_8c1f38e0_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f38e0_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f38e0_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f38e0,.-FUN_8c1f38e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3620,"ax",@progbits
    .align 5
    .global FUN_8c1f3620
    .type FUN_8c1f3620,@function
FUN_8c1f3620:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f3620_90,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3620_40
    mov.l	.LFUN_8c1f3620_94,r1
    mov.l	.LFUN_8c1f3620_98,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3620_7e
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
.LFUN_8c1f3620_40:
    add	#-4,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f3620_9c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c1f3620_62
    mov.l	.LFUN_8c1f3620_a0,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3620_62:
    mov.l	.LFUN_8c1f3620_90,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3620_a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3620_8c,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3620_7c
    mov.l	.LFUN_8c1f3620_a8,r1
    jsr	@r1
    nop
.LFUN_8c1f3620_7c:
    mov	r8,r0
.LFUN_8c1f3620_7e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3620_8c:
    .short	0x10e8
    nop
.LFUN_8c1f3620_90:
    .long	_DAT_8c1f6960
.LFUN_8c1f3620_94:
    .long	FUN_8c1f4740
.LFUN_8c1f3620_98:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3620_9c:
    .long	FUN_8c1f66a0
.LFUN_8c1f3620_a0:
    .long	FUN_8c1f34e0
.LFUN_8c1f3620_a4:
    .long	_DAT_8c30cf84
.LFUN_8c1f3620_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3620,.-FUN_8c1f3620
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f37a0,"ax",@progbits
    .align 5
    .global FUN_8c1f37a0
    .type FUN_8c1f37a0,@function
FUN_8c1f37a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f37a0_90,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f37a0_40
    mov.l	.LFUN_8c1f37a0_94,r1
    mov.l	.LFUN_8c1f37a0_98,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f37a0_7e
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
.LFUN_8c1f37a0_40:
    add	#-4,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f37a0_9c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c1f37a0_62
    mov.l	.LFUN_8c1f37a0_a0,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f37a0_62:
    mov.l	.LFUN_8c1f37a0_90,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f37a0_a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f37a0_8c,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f37a0_7c
    mov.l	.LFUN_8c1f37a0_a8,r1
    jsr	@r1
    nop
.LFUN_8c1f37a0_7c:
    mov	r8,r0
.LFUN_8c1f37a0_7e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f37a0_8c:
    .short	0x10e8
    nop
.LFUN_8c1f37a0_90:
    .long	_DAT_8c1f6960
.LFUN_8c1f37a0_94:
    .long	FUN_8c1f4740
.LFUN_8c1f37a0_98:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f37a0_9c:
    .long	FUN_8c1f64a0
.LFUN_8c1f37a0_a0:
    .long	FUN_8c1f34e0
.LFUN_8c1f37a0_a4:
    .long	_DAT_8c30cf84
.LFUN_8c1f37a0_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f37a0,.-FUN_8c1f37a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f36e0,"ax",@progbits
    .align 5
    .global FUN_8c1f36e0
    .type FUN_8c1f36e0,@function
FUN_8c1f36e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f36e0_98,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f36e0_40
    mov.l	.LFUN_8c1f36e0_9c,r1
    mov.l	.LFUN_8c1f36e0_a0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f36e0_86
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
.LFUN_8c1f36e0_40:
    add	#-12,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	@(20,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(24,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_8c1f36e0_a4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#12,r15
    cmp/pl	r8
    bf	.LFUN_8c1f36e0_6a
    mov.l	.LFUN_8c1f36e0_a8,r1
    mov	r9,r4
    mov.l	@(28,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f36e0_6a:
    mov.l	.LFUN_8c1f36e0_98,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f36e0_ac,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f36e0_94,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f36e0_84
    mov.l	.LFUN_8c1f36e0_b0,r1
    jsr	@r1
    nop
.LFUN_8c1f36e0_84:
    mov	r8,r0
.LFUN_8c1f36e0_86:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f36e0_94:
    .short	0x10e8
    nop
.LFUN_8c1f36e0_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f36e0_9c:
    .long	FUN_8c1f4740
.LFUN_8c1f36e0_a0:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f36e0_a4:
    .long	FUN_8c1f6760
.LFUN_8c1f36e0_a8:
    .long	FUN_8c1f34e0
.LFUN_8c1f36e0_ac:
    .long	_DAT_8c30cf84
.LFUN_8c1f36e0_b0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f36e0,.-FUN_8c1f36e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f3d60,"ax",@progbits
    .align 5
    .global FUN_8c1f3d60
    .type FUN_8c1f3d60,@function
FUN_8c1f3d60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f3d60_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3d60_40
    mov.l	.LFUN_8c1f3d60_8c,r1
    mov.l	.LFUN_8c1f3d60_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3d60_76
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
.LFUN_8c1f3d60_40:
    mov.l	.LFUN_8c1f3d60_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3d60_5a
    mov.l	.LFUN_8c1f3d60_98,r1
    mov	r9,r4
    mov.l	@(16,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3d60_5a:
    mov.l	.LFUN_8c1f3d60_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3d60_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3d60_84,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3d60_74
    mov.l	.LFUN_8c1f3d60_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3d60_74:
    mov	r8,r0
.LFUN_8c1f3d60_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3d60_84:
    .short	0x10e8
    nop
.LFUN_8c1f3d60_88:
    .long	_DAT_8c1f6960
.LFUN_8c1f3d60_8c:
    .long	FUN_8c1f4740
.LFUN_8c1f3d60_90:
    .long	_DAT_8c23b1a0+8
.LFUN_8c1f3d60_94:
    .long	FUN_8c1f67a0
.LFUN_8c1f3d60_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3d60_9c:
    .long	_DAT_8c30cf84
.LFUN_8c1f3d60_a0:
    .long	FUN_8c1f25a0
    .balign 32, 0
    .size FUN_8c1f3d60,.-FUN_8c1f3d60
#endif

#endif
