#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef940,"ax",@progbits
    .align 5
    .global FUN_0c1ef940
    .type FUN_0c1ef940,@function
FUN_0c1ef940:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r4,@r14
    mov	#1,r7
    add	#-8,r15
    mov	r14,r4
    mov.l	.LFUN_0c1ef940_30,r5
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_0c1ef940_34,r1
    mov	#4,r6
    jsr	@r1
    nop
    mov	#0,r0
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1ef940_30:
    .long	0xa0710004
.LFUN_0c1ef940_34:
    .long	_syG2Write
    .balign 32
    .size FUN_0c1ef940,.-FUN_0c1ef940
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef980,"ax",@progbits
    .align 5
    .global FUN_0c1ef980
    .type FUN_0c1ef980,@function
FUN_0c1ef980:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r4,@r14
    mov	#1,r7
    add	#-8,r15
    mov	r14,r4
    mov.l	.LFUN_0c1ef980_30,r5
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_0c1ef980_34,r1
    mov	#4,r6
    jsr	@r1
    nop
    mov	#0,r0
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1ef980_30:
    .long	0xa0710000
.LFUN_0c1ef980_34:
    .long	_syG2Write
    .balign 32
    .size FUN_0c1ef980,.-FUN_0c1ef980
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef9c0,"ax",@progbits
    .align 5
    .global FUN_0c1ef9c0
    .type FUN_0c1ef9c0,@function
FUN_0c1ef9c0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    extu.w	r4,r3
    extu.b	r5,r5
    extu.b	r6,r6
    mov	#2,r1
    cmp/hi	r1,r5
    bt	.LFUN_0c1ef9c0_1e
    mov	r3,r1
    add	#-1,r1
    extu.w	r1,r3
    mov	r5,r1
    add	#12,r1
    extu.b	r1,r5
.LFUN_0c1ef9c0_1e:
    mov	r3,r1
    shlr2	r1
    add	r1,r3
    mov	#13,r1
    mul.l	r1,r5
    sts	macl,r4
    add	#8,r4
    mov	#5,r5
    mov.l	.LFUN_0c1ef9c0_5c,r7
    jsr	@r7
    nop
    sts	fpul,r1
    add	#-15,r1
    add	r1,r3
    add	r6,r3
    mov	r3,r4
    mov	#7,r5
    jsr	@r7
    nop
    sts	fpul,r7
    mov	#7,r1
    mul.l	r1,r7
    sts	macl,r1
    sub	r1,r3
    extu.b	r3,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1ef9c0_5c:
    .long	___sdivsi3_i4
    .size FUN_0c1ef9c0,.-FUN_0c1ef9c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1efa20,"ax",@progbits
    .align 5
    .global FUN_0c1efa20
    .type FUN_0c1efa20,@function
FUN_0c1efa20:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r14,r5
    mov.l	.LFUN_0c1efa20_6c,r1
    jsr	@r1
    nop
    mov.l	@r14,r2
    mov.l	.LFUN_0c1efa20_70,r1
    cmp/hi	r1,r2
    bf	.LFUN_0c1efa20_34
    mov.l	.LFUN_0c1efa20_74,r1
    mov	r2,r3
    add	r1,r3
    mov.l	.LFUN_0c1efa20_78,r1
    dmulu.l	r1,r3
    sts	mach,r1
    shlr16	r1
    shlr	r1
    mov.l	.LFUN_0c1efa20_7c,r2
    mul.l	r2,r1
    sts	macl,r1
    sub	r1,r3
    bra	.LFUN_0c1efa20_52
    nop
.LFUN_0c1efa20_34:
    mov.l	.LFUN_0c1efa20_80,r2
    mov.l	@r14,r1
    mov	r2,r3
    sub	r1,r3
    mov.l	.LFUN_0c1efa20_78,r1
    dmulu.l	r1,r3
    sts	mach,r1
    shlr16	r1
    shlr	r1
    mov.l	.LFUN_0c1efa20_7c,r2
    mul.l	r2,r1
    sts	macl,r1
    sub	r1,r3
    sub	r3,r2
    mov	r2,r3
.LFUN_0c1efa20_52:
    mov.l	.LFUN_0c1efa20_84,r1
    mov.l	@r1,r1
    dmulu.l	r1,r3
    sts	mach,r1
    shlr16	r1
    extu.b	r1,r0
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1efa20_6c:
    .long	FUN_0c1ef480
.LFUN_0c1efa20_70:
    .long	0x5cb417d0
.LFUN_0c1efa20_74:
    .long	0xa34be82f
.LFUN_0c1efa20_78:
    .long	0x0d26b919
.LFUN_0c1efa20_7c:
    .long	0x0026ee7f
.LFUN_0c1efa20_80:
    .long	0x5cb417d1
.LFUN_0c1efa20_84:
    .long	_DAT_0c22fc58
    .balign 32
    .size FUN_0c1efa20,.-FUN_0c1efa20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1efac0,"ax",@progbits
    .align 5
    .global FUN_0c1efac0
    .type FUN_0c1efac0,@function
FUN_0c1efac0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1efac0_20,r1
    mov.l	@r1,r0
    and	#8,r0
    tst	r0,r0
    bt	.LFUN_0c1efac0_16
    mov.l	.LFUN_0c1efac0_24,r1
    mov.l	r4,@r1
    mov.l	.LFUN_0c1efac0_28,r1
    mov.l	r5,@r1
.LFUN_0c1efac0_16:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1efac0_20:
    .long	_DAT_0c2fb7c0
.LFUN_0c1efac0_24:
    .long	_DAT_0c2fb7c4
.LFUN_0c1efac0_28:
    .long	_DAT_0c2fb7c8
    .balign 32
    .size FUN_0c1efac0,.-FUN_0c1efac0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1efb00,"ax",@progbits
    .align 5
    .global FUN_0c1efb00
    .type FUN_0c1efb00,@function
FUN_0c1efb00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1efb00_2c,r1
    mov.l	@r1,r0
    and	#8,r0
    tst	r0,r0
    bt	.LFUN_0c1efb00_22
    mov.l	.LFUN_0c1efb00_30,r3
    mov.l	.LFUN_0c1efb00_34,r1
    mov.l	@r3,r2
    mov.l	@r1,r1
    cmp/hs	r1,r2
    bt	.LFUN_0c1efb00_22
    mov.l	r4,@r2
    mov.l	@r3,r1
    add	#4,r1
    mov.l	r1,@r3
.LFUN_0c1efb00_22:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1efb00_2c:
    .long	_DAT_0c2fb7c0
.LFUN_0c1efb00_30:
    .long	_DAT_0c2fb7c4
.LFUN_0c1efb00_34:
    .long	_DAT_0c2fb7c8
    .balign 32, 0
    .size FUN_0c1efb00,.-FUN_0c1efb00
#endif

#endif
