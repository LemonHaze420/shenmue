#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c20e780,"ax",@progbits
    .align 5
    .global FUN_8c20e780
    .type FUN_8c20e780,@function
FUN_8c20e780:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20e780_10,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20e780_10:
    .long	_DAT_8c261590
    .balign 32
    .size FUN_8c20e780,.-FUN_8c20e780
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c311ec8
    .size FUN_8c1f34c0,.-FUN_8c1f34c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c3125b4
.LFUN_8c1f34e0_34:
    .long	_DAT_8c3119e0
    .balign 32
    .size FUN_8c1f34e0,.-FUN_8c1f34e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c1f7ee0
.LFUN_8c1f3520_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f3520_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f3520_94:
    .long	FUN_8c1f62e0
.LFUN_8c1f3520_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3520_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f3520_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3520,.-FUN_8c1f3520
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f47e0_eu,"ax",@progbits
    .align 5
    .global FUN_8c1f47e0_eu
    .type FUN_8c1f47e0_eu,@function
FUN_8c1f47e0_eu:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f47e0_eu_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f47e0_eu_40
    mov.l	.LFUN_8c1f47e0_eu_8c,r1
    mov.l	.LFUN_8c1f47e0_eu_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f47e0_eu_76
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
.LFUN_8c1f47e0_eu_40:
    mov.l	.LFUN_8c1f47e0_eu_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f47e0_eu_5a
    mov.l	.LFUN_8c1f47e0_eu_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f47e0_eu_5a:
    mov.l	.LFUN_8c1f47e0_eu_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f47e0_eu_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f47e0_eu_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f47e0_eu_74
    mov.l	.LFUN_8c1f47e0_eu_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f47e0_eu_74:
    mov	r8,r0
.LFUN_8c1f47e0_eu_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f47e0_eu_86:
    .short	0x10e8
.LFUN_8c1f47e0_eu_88:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f47e0_eu_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f47e0_eu_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f47e0_eu_94:
    .long	FUN_8c1f6520
.LFUN_8c1f47e0_eu_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f47e0_eu_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f47e0_eu_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f47e0_eu,.-FUN_8c1f47e0_eu
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f48a0_eu,"ax",@progbits
    .align 5
    .global FUN_8c1f48a0_eu
    .type FUN_8c1f48a0_eu,@function
FUN_8c1f48a0_eu:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f48a0_eu_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f48a0_eu_40
    mov.l	.LFUN_8c1f48a0_eu_8c,r1
    mov.l	.LFUN_8c1f48a0_eu_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f48a0_eu_76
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
.LFUN_8c1f48a0_eu_40:
    mov.l	.LFUN_8c1f48a0_eu_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f48a0_eu_5a
    mov.l	.LFUN_8c1f48a0_eu_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f48a0_eu_5a:
    mov.l	.LFUN_8c1f48a0_eu_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f48a0_eu_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f48a0_eu_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f48a0_eu_74
    mov.l	.LFUN_8c1f48a0_eu_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f48a0_eu_74:
    mov	r8,r0
.LFUN_8c1f48a0_eu_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f48a0_eu_86:
    .short	0x10e8
.LFUN_8c1f48a0_eu_88:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f48a0_eu_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f48a0_eu_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f48a0_eu_94:
    .long	FUN_8c1f6460
.LFUN_8c1f48a0_eu_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f48a0_eu_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f48a0_eu_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f48a0_eu,.-FUN_8c1f48a0_eu
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4960_eu,"ax",@progbits
    .align 5
    .global FUN_8c1f4960_eu
    .type FUN_8c1f4960_eu,@function
FUN_8c1f4960_eu:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f4960_eu_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4960_eu_40
    mov.l	.LFUN_8c1f4960_eu_8c,r1
    mov.l	.LFUN_8c1f4960_eu_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4960_eu_76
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
.LFUN_8c1f4960_eu_40:
    mov.l	.LFUN_8c1f4960_eu_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f4960_eu_5a
    mov.l	.LFUN_8c1f4960_eu_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f4960_eu_5a:
    mov.l	.LFUN_8c1f4960_eu_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f4960_eu_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4960_eu_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4960_eu_74
    mov.l	.LFUN_8c1f4960_eu_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f4960_eu_74:
    mov	r8,r0
.LFUN_8c1f4960_eu_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4960_eu_86:
    .short	0x10e8
.LFUN_8c1f4960_eu_88:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f4960_eu_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f4960_eu_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f4960_eu_94:
    .long	FUN_8c1f63a0
.LFUN_8c1f4960_eu_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f4960_eu_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f4960_eu_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f4960_eu,.-FUN_8c1f4960_eu
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c1f7ee0
.LFUN_8c1f3820_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f3820_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f3820_94:
    .long	FUN_8c1f6220
.LFUN_8c1f3820_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3820_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f3820_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f3820,.-FUN_8c1f3820
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4de0_eu,"ax",@progbits
    .align 5
    .global FUN_8c1f4de0_eu
    .type FUN_8c1f4de0_eu,@function
FUN_8c1f4de0_eu:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f4de0_eu_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4de0_eu_40
    mov.l	.LFUN_8c1f4de0_eu_8c,r1
    mov.l	.LFUN_8c1f4de0_eu_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4de0_eu_76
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
.LFUN_8c1f4de0_eu_40:
    mov.l	.LFUN_8c1f4de0_eu_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f4de0_eu_5a
    mov.l	.LFUN_8c1f4de0_eu_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f4de0_eu_5a:
    mov.l	.LFUN_8c1f4de0_eu_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f4de0_eu_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4de0_eu_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4de0_eu_74
    mov.l	.LFUN_8c1f4de0_eu_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f4de0_eu_74:
    mov	r8,r0
.LFUN_8c1f4de0_eu_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4de0_eu_86:
    .short	0x10e8
.LFUN_8c1f4de0_eu_88:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f4de0_eu_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f4de0_eu_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f4de0_eu_94:
    .long	FUN_8c1f69a0
.LFUN_8c1f4de0_eu_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f4de0_eu_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f4de0_eu_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f4de0_eu,.-FUN_8c1f4de0_eu
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4ea0_eu,"ax",@progbits
    .align 5
    .global FUN_8c1f4ea0_eu
    .type FUN_8c1f4ea0_eu,@function
FUN_8c1f4ea0_eu:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f4ea0_eu_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4ea0_eu_40
    mov.l	.LFUN_8c1f4ea0_eu_8c,r1
    mov.l	.LFUN_8c1f4ea0_eu_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4ea0_eu_76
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
.LFUN_8c1f4ea0_eu_40:
    mov.l	.LFUN_8c1f4ea0_eu_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f4ea0_eu_5a
    mov.l	.LFUN_8c1f4ea0_eu_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f4ea0_eu_5a:
    mov.l	.LFUN_8c1f4ea0_eu_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f4ea0_eu_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4ea0_eu_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4ea0_eu_74
    mov.l	.LFUN_8c1f4ea0_eu_a0,r1
    jsr	@r1
    nop
.LFUN_8c1f4ea0_eu_74:
    mov	r8,r0
.LFUN_8c1f4ea0_eu_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4ea0_eu_86:
    .short	0x10e8
.LFUN_8c1f4ea0_eu_88:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f4ea0_eu_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f4ea0_eu_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f4ea0_eu_94:
    .long	FUN_8c1f6a60
.LFUN_8c1f4ea0_eu_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f4ea0_eu_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f4ea0_eu_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f4ea0_eu,.-FUN_8c1f4ea0_eu
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c1f7ee0
.LFUN_8c1f38e0_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f38e0_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f38e0_94:
    .long	FUN_8c1f65e0
.LFUN_8c1f38e0_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f38e0_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f38e0_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f38e0,.-FUN_8c1f38e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4ba0,"ax",@progbits
    .align 5
    .global FUN_8c1f4ba0
    .type FUN_8c1f4ba0,@function
FUN_8c1f4ba0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f4ba0_90,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4ba0_40
    mov.l	.LFUN_8c1f4ba0_94,r1
    mov.l	.LFUN_8c1f4ba0_98,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4ba0_7e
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
.LFUN_8c1f4ba0_40:
    add	#-4,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f4ba0_9c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c1f4ba0_62
    mov.l	.LFUN_8c1f4ba0_a0,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f4ba0_62:
    mov.l	.LFUN_8c1f4ba0_90,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f4ba0_a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4ba0_8c,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4ba0_7c
    mov.l	.LFUN_8c1f4ba0_a8,r1
    jsr	@r1
    nop
.LFUN_8c1f4ba0_7c:
    mov	r8,r0
.LFUN_8c1f4ba0_7e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4ba0_8c:
    .short	0x10e8
    nop
.LFUN_8c1f4ba0_90:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f4ba0_94:
    .long	FUN_8c1f5cc0
.LFUN_8c1f4ba0_98:
    .long	_DAT_8c238860+8
.LFUN_8c1f4ba0_9c:
    .long	FUN_8c1f66a0
.LFUN_8c1f4ba0_a0:
    .long	FUN_8c1f34e0
.LFUN_8c1f4ba0_a4:
    .long	_DAT_8c3125b4
.LFUN_8c1f4ba0_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f4ba0,.-FUN_8c1f4ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4d20,"ax",@progbits
    .align 5
    .global FUN_8c1f4d20
    .type FUN_8c1f4d20,@function
FUN_8c1f4d20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f4d20_90,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4d20_40
    mov.l	.LFUN_8c1f4d20_94,r1
    mov.l	.LFUN_8c1f4d20_98,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4d20_7e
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
.LFUN_8c1f4d20_40:
    add	#-4,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f4d20_9c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c1f4d20_62
    mov.l	.LFUN_8c1f4d20_a0,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f4d20_62:
    mov.l	.LFUN_8c1f4d20_90,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f4d20_a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4d20_8c,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4d20_7c
    mov.l	.LFUN_8c1f4d20_a8,r1
    jsr	@r1
    nop
.LFUN_8c1f4d20_7c:
    mov	r8,r0
.LFUN_8c1f4d20_7e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4d20_8c:
    .short	0x10e8
    nop
.LFUN_8c1f4d20_90:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f4d20_94:
    .long	FUN_8c1f5cc0
.LFUN_8c1f4d20_98:
    .long	_DAT_8c238860+8
.LFUN_8c1f4d20_9c:
    .long	FUN_8c1f7a20
.LFUN_8c1f4d20_a0:
    .long	FUN_8c1f34e0
.LFUN_8c1f4d20_a4:
    .long	_DAT_8c3125b4
.LFUN_8c1f4d20_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f4d20,.-FUN_8c1f4d20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4c60,"ax",@progbits
    .align 5
    .global FUN_8c1f4c60
    .type FUN_8c1f4c60,@function
FUN_8c1f4c60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f4c60_98,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4c60_40
    mov.l	.LFUN_8c1f4c60_9c,r1
    mov.l	.LFUN_8c1f4c60_a0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4c60_86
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
.LFUN_8c1f4c60_40:
    add	#-12,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	@(20,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(24,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_8c1f4c60_a4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#12,r15
    cmp/pl	r8
    bf	.LFUN_8c1f4c60_6a
    mov.l	.LFUN_8c1f4c60_a8,r1
    mov	r9,r4
    mov.l	@(28,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f4c60_6a:
    mov.l	.LFUN_8c1f4c60_98,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f4c60_ac,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4c60_94,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4c60_84
    mov.l	.LFUN_8c1f4c60_b0,r1
    jsr	@r1
    nop
.LFUN_8c1f4c60_84:
    mov	r8,r0
.LFUN_8c1f4c60_86:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4c60_94:
    .short	0x10e8
    nop
.LFUN_8c1f4c60_98:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f4c60_9c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f4c60_a0:
    .long	_DAT_8c238860+8
.LFUN_8c1f4c60_a4:
    .long	FUN_8c1f6760
.LFUN_8c1f4c60_a8:
    .long	FUN_8c1f34e0
.LFUN_8c1f4c60_ac:
    .long	_DAT_8c3125b4
.LFUN_8c1f4c60_b0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f4c60,.-FUN_8c1f4c60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c1f7ee0
.LFUN_8c1f3d60_8c:
    .long	FUN_8c1f5cc0
.LFUN_8c1f3d60_90:
    .long	_DAT_8c238860+8
.LFUN_8c1f3d60_94:
    .long	FUN_8c1f7d20
.LFUN_8c1f3d60_98:
    .long	FUN_8c1f34e0
.LFUN_8c1f3d60_9c:
    .long	_DAT_8c3125b4
.LFUN_8c1f3d60_a0:
    .long	FUN_8c1f25a0
    .balign 32, 0
    .size FUN_8c1f3d60,.-FUN_8c1f3d60
#endif

#endif
