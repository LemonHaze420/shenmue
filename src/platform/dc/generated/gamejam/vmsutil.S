#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2017a0,"ax",@progbits
    .align 5
    .global FUN_8c2017a0
    .type FUN_8c2017a0,@function
FUN_8c2017a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2017a0,.-FUN_8c2017a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f87e0_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c1f87e0_gamejam
    .type FUN_0c1f87e0_gamejam,@function
FUN_0c1f87e0_gamejam:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c1f87e0_gamejam,.-FUN_0c1f87e0_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c206f60_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c206f60_gamejam
    .type FUN_0c206f60_gamejam,@function
FUN_0c206f60_gamejam:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c206f60_gamejam,.-FUN_0c206f60_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7d80,"ax",@progbits
    .align 5
    .global FUN_0c1f7d80
    .type FUN_0c1f7d80,@function
FUN_0c1f7d80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r10
    mov.l	.LFUN_0c1f7d80_54,r8
    jsr	@r8
    nop
    mov	r0,r9
    mov	r10,r4
    jsr	@r8
    nop
    cmp/eq	r0,r9
    bt	.LFUN_0c1f7d80_2a
.LFUN_0c1f7d80_24:
    mov	#0,r0
    bra	.LFUN_0c1f7d80_40
    nop
.LFUN_0c1f7d80_2a:
    mov	#0,r0
    cmp/ge	r9,r0
    bt	.LFUN_0c1f7d80_3e
.LFUN_0c1f7d80_30:
    mov.b	@(r0,r11),r2
    mov.b	@(r0,r10),r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f7d80_24
    add	#1,r0
    cmp/ge	r9,r0
    bf	.LFUN_0c1f7d80_30
.LFUN_0c1f7d80_3e:
    mov	#1,r0
.LFUN_0c1f7d80_40:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1f7d80_54:
    .long	FUN_8c202020
    .balign 32
    .size FUN_0c1f7d80,.-FUN_0c1f7d80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2020c0,"ax",@progbits
    .align 5
    .global FUN_8c2020c0
    .type FUN_8c2020c0,@function
FUN_8c2020c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.b	@r9,r1
    extu.b	r1,r1
    mov.l	r1,@(4,r10)
    mov	#0,r0
    mov	#11,r3
    mov	r10,r2
    add	#16,r2
.LFUN_8c2020c0_1e:
    mov	r0,r1
    add	r9,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c2020c0_1e
    mov	r10,r2
    add	#28,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	#0,r0
    mov	#7,r3
    add	#4,r2
.LFUN_8c2020c0_3c:
    mov	r0,r1
    add	r9,r1
    add	#16,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c2020c0_3c
    mov.l	.LFUN_8c2020c0_98,r8
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#2,r5
    jsr	@r1
    nop
    mov.l	r0,@(12,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#24,r5
    jsr	@r1
    nop
    mov.l	r0,@(40,r10)
    mov	r10,r2
    add	#10,r2
    mov	r9,r1
    add	#1,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#26,r5
    jsr	@r1
    nop
    mov	r10,r1
    add	#8,r1
    mov.w	r0,@r1
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2020c0_98:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_8c2020c0,.-FUN_8c2020c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c202700,"ax",@progbits
    .align 5
    .global FUN_8c202700
    .type FUN_8c202700,@function
FUN_8c202700:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c202700_78,r12
    mov.l	.LFUN_8c202700_7c,r11
    mov.l	.LFUN_8c202700_80,r10
.LFUN_8c202700_18:
    mov	r9,r4
    mov.l	.LFUN_8c202700_84,r5
    jsr	@r12
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.LFUN_8c202700_2c
    mov	#-1,r0
    bra	.LFUN_8c202700_62
    nop
.LFUN_8c202700_2c:
    extu.w	r8,r5
    mov	r9,r4
    jsr	@r11
    nop
    cmp/pz	r0
    bt	.LFUN_8c202700_60
    mov	r9,r4
    mov	r8,r5
    mov.l	.LFUN_8c202700_88,r6
    jsr	@r10
    nop
    bra	.LFUN_8c202700_18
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
.LFUN_8c202700_60:
    mov	r8,r0
.LFUN_8c202700_62:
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
    nop
.LFUN_8c202700_78:
    .long	FUN_0c1f83a0
.LFUN_8c202700_7c:
    .long	FUN_0c1f84c0
.LFUN_8c202700_80:
    .long	FUN_0c1f8560
.LFUN_8c202700_84:
    .long	0x0000fffc
.LFUN_8c202700_88:
    .long	0x0000fffa
    .balign 32
    .size FUN_8c202700,.-FUN_8c202700
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8760,"ax",@progbits
    .align 5
    .global FUN_0c1f8760
    .type FUN_0c1f8760,@function
FUN_0c1f8760:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f8760_40,r0
    mov	#0,r2
    mov.l	.LFUN_0c1f8760_44,r1
    mov.l	@r1,r1
    cmp/ge	r1,r2
    bt	.LFUN_0c1f8760_2c
    mov	#1,r7
    mov.l	.LFUN_0c1f8760_44,r1
    mov.l	@r1,r3
.LFUN_0c1f8760_16:
    mov.b	@r0,r1
    tst	r1,r1
    bf	.LFUN_0c1f8760_24
    mov.b	r7,@r0
    mov.l	r2,@(12,r0)
    bra	.LFUN_0c1f8760_34
    nop
.LFUN_0c1f8760_24:
    add	#1,r2
    add	#72,r0
    cmp/ge	r3,r2
    bf	.LFUN_0c1f8760_16
.LFUN_0c1f8760_2c:
    mov.l	.LFUN_0c1f8760_48,r2
    mov.w	.LFUN_0c1f8760_3c,r1
    mov.l	r1,@r2
    mov	#0,r0
.LFUN_0c1f8760_34:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f8760_3c:
    .short	0xff07
    nop
.LFUN_0c1f8760_40:
    .long	_DAT_0c2a7478
.LFUN_0c1f8760_44:
    .long	_DAT_0c2a76b8
.LFUN_0c1f8760_48:
    .long	_DAT_0c2a76bc
    .balign 32
    .size FUN_0c1f8760,.-FUN_0c1f8760
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c202bc0,"ax",@progbits
    .align 5
    .global FUN_8c202bc0
    .type FUN_8c202bc0,@function
FUN_8c202bc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c202bc0_28,r1
    mov.l	@r1,r1
    dmulu.l	r1,r4
    sts	mach,r1
    shlr2	r1
    shlr	r1
    mov	#10,r2
    mul.l	r2,r1
    sts	macl,r2
    sub	r2,r4
    shll2	r1
    shll2	r1
    add	r4,r1
    extu.b	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202bc0_28:
    .long	_DAT_0c2300ac
    .balign 32
    .size FUN_8c202bc0,.-FUN_8c202bc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8940,"ax",@progbits
    .align 5
    .global FUN_0c1f8940
    .type FUN_0c1f8940,@function
FUN_0c1f8940:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	@r9,r4
    extu.w	r4,r4
    mov	#100,r5
    mov.l	.LFUN_0c1f8940_bc,r11
    jsr	@r11
    nop
    sts	fpul,r2
    mov.l	.LFUN_0c1f8940_c0,r10
    extu.w	r2,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r12
    mov.w	@r12+,r2
    extu.w	r2,r2
    mov	r2,r4
    mov	#100,r5
    jsr	@r11
    nop
    sts	fpul,r3
    mov	#100,r1
    mul.l	r1,r3
    sts	macl,r1
    sub	r1,r2
    extu.w	r2,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov.b	@r12,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#3,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#4,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#5,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#6,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov.l	.LFUN_0c1f8940_c4,r1
    add	#7,r9
    mov.b	@r9,r0
    and	#7,r0
    mov.b	@(r0,r1),r1
    mov.b	r1,@r8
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
.LFUN_0c1f8940_bc:
    .long	___udivsi3_i4
.LFUN_0c1f8940_c0:
    .long	FUN_8c202bc0
.LFUN_0c1f8940_c4:
    .long	_DAT_0c2300ac+4
    .balign 32
    .size FUN_0c1f8940,.-FUN_0c1f8940
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c202d00,"ax",@progbits
    .align 5
    .global FUN_8c202d00
    .type FUN_8c202d00,@function
FUN_8c202d00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r8
    mov	r8,r11
    mov.b	@r11+,r4
    mov.l	.LFUN_8c202d00_b0,r9
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r0,r12
    mov.b	@r11,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	#100,r1
    mulu.w	r1,r12
    sts	macl,r1
    add	r0,r1
    mov.w	r1,@r10
    mov	r8,r1
    add	#2,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#2,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#3,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#3,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#4,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#5,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#5,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#6,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#6,r1
    mov.b	r0,@r1
    add	#7,r10
    mov.l	.LFUN_8c202d00_b4,r1
    add	#7,r8
    mov.b	@r8,r0
    and	#7,r0
    mov.b	@(r0,r1),r1
    mov.b	r1,@r10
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
.LFUN_8c202d00_b0:
    .long	FUN_8c202c00
.LFUN_8c202d00_b4:
    .long	_DAT_0c2300ac+12
    .balign 32
    .size FUN_8c202d00,.-FUN_8c202d00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c202dc0,"ax",@progbits
    .align 5
    .global FUN_8c202dc0
    .type FUN_8c202dc0,@function
FUN_8c202dc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(28,r4),r3
    mov.l	@r3,r1
    add	#-1,r1
    mov.w	.LFUN_8c202dc0_130,r2
    cmp/hi	r2,r1
    bt	.LFUN_8c202dc0_7c
    mov.l	@r3,r2
    mov.l	@(8,r3),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@(12,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@r3,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c202dc0_7c
    mov.l	@(20,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@r3,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c202dc0_7c
    mov.l	@(52,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@r3,r1
    cmp/gt	r1,r2
    bt	.LFUN_8c202dc0_7c
    mov.l	@(56,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_120
    mov.l	@r3,r1
    cmp/gt	r1,r2
    bt	.LFUN_8c202dc0_120
    mov.l	.LFUN_8c202dc0_13c,r1
    mov.l	@r1,r1
    mov.l	@(8,r1),r1
    tst	r1,r1
    bf	.LFUN_8c202dc0_6a
    mov	r4,r1
    add	#16,r1
    mov.w	@r1,r2
    mov.l	@(16,r3),r1
    cmp/ge	r1,r2
    bf	.LFUN_8c202dc0_120
    mov	r4,r1
    add	#18,r1
    mov.w	@r1,r2
    mov.l	@(24,r3),r1
    cmp/ge	r1,r2
    bf	.LFUN_8c202dc0_120
.LFUN_8c202dc0_6a:
    mov.l	@r3,r2
    mov.w	.LFUN_8c202dc0_132,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_c0
    cmp/gt	r1,r2
    bt	.LFUN_8c202dc0_80
    mov.w	.LFUN_8c202dc0_134,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_a0
.LFUN_8c202dc0_7c:
    bra	.LFUN_8c202dc0_120
    nop
.LFUN_8c202dc0_80:
    mov.w	.LFUN_8c202dc0_136,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_e0
    mov.w	.LFUN_8c202dc0_138,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_100
    bra	.LFUN_8c202dc0_120
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202dc0_a0:
    mov	#0,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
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
.LFUN_8c202dc0_c0:
    mov	#1,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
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
.LFUN_8c202dc0_e0:
    mov	#2,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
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
.LFUN_8c202dc0_100:
    mov	#3,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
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
.LFUN_8c202dc0_120:
    mov	#-1,r0
    bra	.LFUN_8c202dc0_128
    nop
.LFUN_8c202dc0_126:
    mov	#0,r0
.LFUN_8c202dc0_128:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202dc0_130:
    .short	0x07fe
.LFUN_8c202dc0_132:
    .short	0x01ff
.LFUN_8c202dc0_134:
    .short	0x00ff
.LFUN_8c202dc0_136:
    .short	0x03ff
.LFUN_8c202dc0_138:
    .short	0x07ff
    nop
.LFUN_8c202dc0_13c:
    .long	_DAT_0c303a84
    .size FUN_8c202dc0,.-FUN_8c202dc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2036e0,"ax",@progbits
    .align 5
    .global FUN_8c2036e0
    .type FUN_8c2036e0,@function
FUN_8c2036e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r11
    mov.l	@(40,r8),r12
    mov	r8,r2
    add	#64,r2
    mov.l	@(56,r8),r1
    mov.l	r1,@(0,r2)
    mov	#0,r10
    cmp/hs	r11,r10
    bt	.LFUN_8c2036e0_62
    mov	r8,r9
    add	#64,r9
    mov.l	.LFUN_8c2036e0_7c,r13
.LFUN_8c2036e0_2c:
    mov.l	@(0,r9),r1
    mov.l	.LFUN_8c2036e0_80,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c2036e0_40
    mov.l	@(52,r8),r1
    tst	r1,r1
    bf	.LFUN_8c2036e0_46
    mov	#0,r0
    bra	.LFUN_8c2036e0_64
    nop
.LFUN_8c2036e0_40:
    mov.l	@(52,r8),r1
    tst	r1,r1
    bf	.LFUN_8c2036e0_4c
.LFUN_8c2036e0_46:
    mov.l	.LFUN_8c2036e0_84,r0
    bra	.LFUN_8c2036e0_64
    nop
.LFUN_8c2036e0_4c:
    mov.l	@(0,r9),r5
    mov	r12,r4
    jsr	@r13
    nop
    mov.l	r0,@(0,r9)
    mov.l	@(52,r8),r1
    add	#-1,r1
    mov.l	r1,@(52,r8)
    add	#1,r10
    cmp/hs	r11,r10
    bf	.LFUN_8c2036e0_2c
.LFUN_8c2036e0_62:
    mov.l	@(52,r8),r0
.LFUN_8c2036e0_64:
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
.LFUN_8c2036e0_7c:
    .long	FUN_0c1f85a0
.LFUN_8c2036e0_80:
    .long	0x0000fffa
.LFUN_8c2036e0_84:
    .long	0xffff0000
    .balign 32
    .size FUN_8c2036e0,.-FUN_8c2036e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f9aa0,"ax",@progbits
    .align 5
    .global FUN_0c1f9aa0
    .type FUN_0c1f9aa0,@function
FUN_0c1f9aa0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	#0,r0
    mov	#0,r3
    cmp/hs	r5,r0
    bt	.LFUN_0c1f9aa0_3c
    mov.l	.LFUN_0c1f9aa0_4c,r4
    mov.w	.LFUN_0c1f9aa0_48,r6
    mov	#7,r7
.LFUN_0c1f9aa0_16:
    mov.b	@r8+,r1
    shll8	r1
    xor	r1,r0
    mov	#0,r2
.LFUN_0c1f9aa0_1e:
    tst	r4,r0
    bt	.LFUN_0c1f9aa0_2e
    mov	r0,r1
    add	r1,r1
    mov	r1,r0
    xor	r6,r0
    bra	.LFUN_0c1f9aa0_30
    nop
.LFUN_0c1f9aa0_2e:
    add	r0,r0
.LFUN_0c1f9aa0_30:
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_0c1f9aa0_1e
    add	#1,r3
    cmp/hs	r5,r3
    bf	.LFUN_0c1f9aa0_16
.LFUN_0c1f9aa0_3c:
    extu.w	r0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f9aa0_48:
    .short	0x1021
    nop
.LFUN_0c1f9aa0_4c:
    .long	0x00008000
    .balign 32, 0
    .size FUN_0c1f9aa0,.-FUN_0c1f9aa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f9bc0,"ax",@progbits
    .align 5
    .global FUN_0c1f9bc0
    .type FUN_0c1f9bc0,@function
FUN_0c1f9bc0:
    mov.l	r14,@-r15
    mov	r15,r14
    cmp/pl	r5
    bf	.LFUN_0c1f9bc0_14
    mov	#-1,r1
.LFUN_0c1f9bc0_a:
    mov.b	r1,@r4
    add	#1,r4
    add	#-1,r5
    cmp/pl	r5
    bt	.LFUN_0c1f9bc0_a
.LFUN_0c1f9bc0_14:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c1f9bc0,.-FUN_0c1f9bc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205000,"ax",@progbits
    .align 5
    .global FUN_8c205000
    .type FUN_8c205000,@function
FUN_8c205000:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c205000_2a,r6
    mov.l	.LFUN_8c205000_2c,r1
    mov.l	.LFUN_8c205000_30,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c205000_34,r1
    mov	#0,r2
    mov.l	r2,@r1
    mov.l	.LFUN_8c205000_38,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c205000_3c,r1
    mov.l	r2,@r1
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205000_2a:
    .short	0x1af8
.LFUN_8c205000_2c:
    .long	_memset
.LFUN_8c205000_30:
    .long	_DAT_0c2a8938
.LFUN_8c205000_34:
    .long	_DAT_0c2aa430
.LFUN_8c205000_38:
    .long	_DAT_0c2aa434
.LFUN_8c205000_3c:
    .long	_DAT_0c2aa438
    .size FUN_8c205000,.-FUN_8c205000
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6a80,"ax",@progbits
    .align 5
    .global FUN_0c1f6a80
    .type FUN_0c1f6a80,@function
FUN_0c1f6a80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r12
    mov	r6,r10
    mov.w	.LFUN_0c1f6a80_106,r6
    mul.l	r6,r9
    sts	macl,r2
    mov.l	.LFUN_0c1f6a80_110,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f6a80_114,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r9
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f6a80_56
    mov.l	.LFUN_0c1f6a80_118,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f6a80_60
    mov.l	.LFUN_0c1f6a80_11c,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_0c1f6a80_56:
    mov.w	.LFUN_0c1f6a80_108,r0
    bra	.LFUN_0c1f6a80_f0
    nop
    nop
    nop
.LFUN_0c1f6a80_60:
    mov.l	.LFUN_0c1f6a80_120,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f6a80_56
    mov.w	.LFUN_0c1f6a80_106,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f6a80_124,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6a80_56
    mov.l	.LFUN_0c1f6a80_128,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6a80_8c
    mov.w	.LFUN_0c1f6a80_10a,r0
    bra	.LFUN_0c1f6a80_f0
    nop
.LFUN_0c1f6a80_8c:
    mov	#0,r8
    cmp/ge	r10,r8
    bt	.LFUN_0c1f6a80_aa
    mov.l	.LFUN_0c1f6a80_12c,r11
.LFUN_0c1f6a80_94:
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r12),r5
    mov	r9,r4
    jsr	@r11
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f6a80_ee
    add	#1,r8
    cmp/ge	r10,r8
    bf	.LFUN_0c1f6a80_94
.LFUN_0c1f6a80_aa:
    mov	#0,r11
    mov	#0,r8
    cmp/ge	r10,r11
    bt	.LFUN_0c1f6a80_cc
    mov.l	.LFUN_0c1f6a80_130,r13
.LFUN_0c1f6a80_b4:
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r12),r5
    mov	r9,r4
    jsr	@r13
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6a80_c6
    mov	#1,r11
.LFUN_0c1f6a80_c6:
    add	#1,r8
    cmp/ge	r10,r8
    bf	.LFUN_0c1f6a80_b4
.LFUN_0c1f6a80_cc:
    mov.l	.LFUN_0c1f6a80_134,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f6a80_f0
    mov.l	.LFUN_0c1f6a80_138,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f6a80_f0
    tst	r11,r11
    bf	.LFUN_0c1f6a80_ee
    mov	#0,r0
    bra	.LFUN_0c1f6a80_f0
    nop
.LFUN_0c1f6a80_ee:
    mov.w	.LFUN_0c1f6a80_10c,r0
.LFUN_0c1f6a80_f0:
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
.LFUN_0c1f6a80_106:
    .short	0x0148
.LFUN_0c1f6a80_108:
    .short	0xff01
.LFUN_0c1f6a80_10a:
    .short	0xff03
.LFUN_0c1f6a80_10c:
    .short	0xff0a
    nop
.LFUN_0c1f6a80_110:
    .long	_DAT_0c303044
.LFUN_0c1f6a80_114:
    .long	_DAT_0c25a77c
.LFUN_0c1f6a80_118:
    .long	FUN_8c2076c0
.LFUN_0c1f6a80_11c:
    .long	FUN_0c1f4940
.LFUN_0c1f6a80_120:
    .long	FUN_0c1fe320
.LFUN_0c1f6a80_124:
    .long	_DAT_0c30304c
.LFUN_0c1f6a80_128:
    .long	_buIsFormat
.LFUN_0c1f6a80_12c:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f6a80_130:
    .long	FUN_8c200a80
.LFUN_0c1f6a80_134:
    .long	FUN_0c1f7b80
.LFUN_0c1f6a80_138:
    .long	FUN_0c1f82a0
    .balign 32
    .size FUN_0c1f6a80,.-FUN_0c1f6a80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6bc0,"ax",@progbits
    .align 5
    .global FUN_0c1f6bc0
    .type FUN_0c1f6bc0,@function
FUN_0c1f6bc0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov	r6,r10
    mov.w	.LFUN_0c1f6bc0_112,r6
    mul.l	r6,r8
    sts	macl,r2
    mov.l	.LFUN_0c1f6bc0_120,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f6bc0_124,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r8
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f6bc0_52
    mov.l	.LFUN_0c1f6bc0_128,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f6bc0_60
    mov.l	.LFUN_0c1f6bc0_12c,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6bc0_52:
    mov.w	.LFUN_0c1f6bc0_114,r0
    bra	.LFUN_0c1f6bc0_100
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f6bc0_60:
    mov.l	.LFUN_0c1f6bc0_130,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f6bc0_52
    mov.w	.LFUN_0c1f6bc0_112,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f6bc0_134,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6bc0_52
    mov.l	.LFUN_0c1f6bc0_138,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6bc0_8c
    mov.w	.LFUN_0c1f6bc0_116,r0
    bra	.LFUN_0c1f6bc0_100
    nop
.LFUN_0c1f6bc0_8c:
    mov.l	.LFUN_0c1f6bc0_13c,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6bc0_a0
    mov.w	.LFUN_0c1f6bc0_118,r0
    bra	.LFUN_0c1f6bc0_100
    nop
.LFUN_0c1f6bc0_a0:
    mov.l	.LFUN_0c1f6bc0_140,r1
    mov	r8,r4
    mov	r9,r5
    mov	r14,r6
    jsr	@r1
    nop
    mov	r0,r9
    cmp/pz	r9
    bt	.LFUN_0c1f6bc0_b8
    mov.w	.LFUN_0c1f6bc0_11a,r0
    bra	.LFUN_0c1f6bc0_100
    nop
.LFUN_0c1f6bc0_b8:
    mov.l	.LFUN_0c1f6bc0_140,r1
    mov	r8,r4
    mov	r10,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f6bc0_ce
    mov.w	.LFUN_0c1f6bc0_11c,r0
    bra	.LFUN_0c1f6bc0_100
    nop
.LFUN_0c1f6bc0_ce:
    mov.l	.LFUN_0c1f6bc0_144,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r0,r7
    mov	#0,r0
    mov	#11,r3
.LFUN_0c1f6bc0_de:
    mov	r0,r1
    add	r7,r1
    add	#4,r1
    mov.b	@(r0,r10),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_0c1f6bc0_de
    mov.l	.LFUN_0c1f6bc0_148,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f6bc0_14c,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6bc0_100:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f6bc0_112:
    .short	0x0148
.LFUN_0c1f6bc0_114:
    .short	0xff01
.LFUN_0c1f6bc0_116:
    .short	0xff03
.LFUN_0c1f6bc0_118:
    .short	0xff0b
.LFUN_0c1f6bc0_11a:
    .short	0xff05
.LFUN_0c1f6bc0_11c:
    .short	0xff06
    nop
.LFUN_0c1f6bc0_120:
    .long	_DAT_0c303044
.LFUN_0c1f6bc0_124:
    .long	_DAT_0c25a758
.LFUN_0c1f6bc0_128:
    .long	FUN_8c2076c0
.LFUN_0c1f6bc0_12c:
    .long	FUN_0c1f4940
.LFUN_0c1f6bc0_130:
    .long	FUN_0c1fe320
.LFUN_0c1f6bc0_134:
    .long	_DAT_0c30304c
.LFUN_0c1f6bc0_138:
    .long	_buIsFormat
.LFUN_0c1f6bc0_13c:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f6bc0_140:
    .long	FUN_0c1f7e80
.LFUN_0c1f6bc0_144:
    .long	FUN_0c1f86e0
.LFUN_0c1f6bc0_148:
    .long	FUN_0c1f8720
.LFUN_0c1f6bc0_14c:
    .long	FUN_0c1f7b80
    .balign 32
    .size FUN_0c1f6bc0,.-FUN_0c1f6bc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6d20,"ax",@progbits
    .align 5
    .global FUN_0c1f6d20
    .type FUN_0c1f6d20,@function
FUN_0c1f6d20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-52,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov	r6,r11
    mov.w	.LFUN_0c1f6d20_10a,r6
    mul.l	r6,r8
    sts	macl,r2
    mov.l	.LFUN_0c1f6d20_114,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f6d20_118,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r8
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f6d20_54
    mov.l	.LFUN_0c1f6d20_11c,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f6d20_60
    mov.l	.LFUN_0c1f6d20_120,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6d20_54:
    mov.w	.LFUN_0c1f6d20_10c,r0
    bra	.LFUN_0c1f6d20_f6
    nop
    nop
    nop
    nop
.LFUN_0c1f6d20_60:
    mov.l	.LFUN_0c1f6d20_124,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f6d20_54
    mov.w	.LFUN_0c1f6d20_10a,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f6d20_128,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6d20_54
    mov.l	.LFUN_0c1f6d20_12c,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6d20_8c
    mov.w	.LFUN_0c1f6d20_10e,r0
    bra	.LFUN_0c1f6d20_f6
    nop
.LFUN_0c1f6d20_8c:
    mov.l	.LFUN_0c1f6d20_130,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6d20_a0
    mov.w	.LFUN_0c1f6d20_110,r0
    bra	.LFUN_0c1f6d20_f6
    nop
.LFUN_0c1f6d20_a0:
    mov	r14,r6
    add	#8,r6
    mov.l	.LFUN_0c1f6d20_134,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r0,r9
    cmp/pz	r9
    bt	.LFUN_0c1f6d20_ba
    mov.w	.LFUN_0c1f6d20_112,r0
    bra	.LFUN_0c1f6d20_f6
    nop
.LFUN_0c1f6d20_ba:
    mov.l	.LFUN_0c1f6d20_138,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	.LFUN_0c1f6d20_13c,r1
    mov	r14,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	#0,r0
    mov	#7,r3
.LFUN_0c1f6d20_d4:
    mov	r0,r1
    add	r10,r1
    add	#16,r1
    mov.b	@(r0,r14),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_0c1f6d20_d4
    mov.l	.LFUN_0c1f6d20_140,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f6d20_144,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6d20_f6:
    add	#52,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f6d20_10a:
    .short	0x0148
.LFUN_0c1f6d20_10c:
    .short	0xff01
.LFUN_0c1f6d20_10e:
    .short	0xff03
.LFUN_0c1f6d20_110:
    .short	0xff0b
.LFUN_0c1f6d20_112:
    .short	0xff05
.LFUN_0c1f6d20_114:
    .long	_DAT_0c303044
.LFUN_0c1f6d20_118:
    .long	_DAT_0c25a760
.LFUN_0c1f6d20_11c:
    .long	FUN_8c2076c0
.LFUN_0c1f6d20_120:
    .long	FUN_0c1f4940
.LFUN_0c1f6d20_124:
    .long	FUN_0c1fe320
.LFUN_0c1f6d20_128:
    .long	_DAT_0c30304c
.LFUN_0c1f6d20_12c:
    .long	_buIsFormat
.LFUN_0c1f6d20_130:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f6d20_134:
    .long	FUN_0c1f7e80
.LFUN_0c1f6d20_138:
    .long	FUN_0c1f86e0
.LFUN_0c1f6d20_13c:
    .long	FUN_0c1f8940
.LFUN_0c1f6d20_140:
    .long	FUN_0c1f8720
.LFUN_0c1f6d20_144:
    .long	FUN_0c1f7b80
    .balign 32
    .size FUN_0c1f6d20,.-FUN_0c1f6d20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6e80,"ax",@progbits
    .align 5
    .global FUN_0c1f6e80
    .type FUN_0c1f6e80,@function
FUN_0c1f6e80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-52,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov	r6,r10
    mov.w	.LFUN_0c1f6e80_da,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f6e80_e4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6e80_36
    mov.l	.LFUN_0c1f6e80_e8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f6e80_40
    mov.l	.LFUN_0c1f6e80_ec,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6e80_36:
    mov.w	.LFUN_0c1f6e80_dc,r0
    bra	.LFUN_0c1f6e80_c8
    nop
    nop
    nop
.LFUN_0c1f6e80_40:
    mov.l	.LFUN_0c1f6e80_f0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f6e80_36
    mov.w	.LFUN_0c1f6e80_da,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f6e80_f4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6e80_36
    mov.l	.LFUN_0c1f6e80_f8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6e80_6c
    mov.w	.LFUN_0c1f6e80_de,r0
    bra	.LFUN_0c1f6e80_c8
    nop
.LFUN_0c1f6e80_6c:
    mov.l	.LFUN_0c1f6e80_fc,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6e80_80
    mov.w	.LFUN_0c1f6e80_e0,r0
    bra	.LFUN_0c1f6e80_c8
    nop
.LFUN_0c1f6e80_80:
    mov.l	.LFUN_0c1f6e80_100,r1
    mov	r8,r4
    mov	r9,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6e80_96
    mov.w	.LFUN_0c1f6e80_e2,r0
    bra	.LFUN_0c1f6e80_c8
    nop
.LFUN_0c1f6e80_96:
    mov.l	.LFUN_0c1f6e80_104,r1
    mov	r8,r4
    mov	r0,r5
    jsr	@r1
    nop
    mov	r0,r7
    mov	#0,r0
    mov	#7,r3
    mov	r14,r2
    add	#44,r2
.LFUN_0c1f6e80_aa:
    mov	r0,r1
    add	r7,r1
    add	#16,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_0c1f6e80_aa
    mov	r14,r5
    add	#44,r5
    mov.l	.LFUN_0c1f6e80_108,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_0c1f6e80_c8:
    add	#52,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f6e80_da:
    .short	0x0148
.LFUN_0c1f6e80_dc:
    .short	0xff01
.LFUN_0c1f6e80_de:
    .short	0xff03
.LFUN_0c1f6e80_e0:
    .short	0xff0b
.LFUN_0c1f6e80_e2:
    .short	0xff05
.LFUN_0c1f6e80_e4:
    .long	_DAT_0c303046
.LFUN_0c1f6e80_e8:
    .long	FUN_8c2076c0
.LFUN_0c1f6e80_ec:
    .long	FUN_0c1f4940
.LFUN_0c1f6e80_f0:
    .long	FUN_0c1fe320
.LFUN_0c1f6e80_f4:
    .long	_DAT_0c30304c
.LFUN_0c1f6e80_f8:
    .long	_buIsFormat
.LFUN_0c1f6e80_fc:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f6e80_100:
    .long	FUN_0c1f7e80
.LFUN_0c1f6e80_104:
    .long	FUN_0c1f86e0
.LFUN_0c1f6e80_108:
    .long	FUN_8c202d00
    .balign 32
    .size FUN_0c1f6e80,.-FUN_0c1f6e80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6fa0,"ax",@progbits
    .align 5
    .global FUN_0c1f6fa0
    .type FUN_0c1f6fa0,@function
FUN_0c1f6fa0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    extu.b	r7,r10
    mov.w	.LFUN_0c1f6fa0_f4,r6
    mul.l	r6,r9
    sts	macl,r2
    mov.l	.LFUN_0c1f6fa0_100,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f6fa0_104,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r9
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f6fa0_52
    mov.l	.LFUN_0c1f6fa0_108,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f6fa0_60
    mov.l	.LFUN_0c1f6fa0_10c,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_0c1f6fa0_52:
    mov.w	.LFUN_0c1f6fa0_f6,r0
    bra	.LFUN_0c1f6fa0_e2
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f6fa0_60:
    mov.l	.LFUN_0c1f6fa0_110,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f6fa0_52
    mov.w	.LFUN_0c1f6fa0_f4,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f6fa0_114,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6fa0_52
    mov.l	.LFUN_0c1f6fa0_118,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6fa0_8c
    mov.w	.LFUN_0c1f6fa0_f8,r0
    bra	.LFUN_0c1f6fa0_e2
    nop
.LFUN_0c1f6fa0_8c:
    mov.l	.LFUN_0c1f6fa0_11c,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6fa0_a0
    mov.w	.LFUN_0c1f6fa0_fa,r0
    bra	.LFUN_0c1f6fa0_e2
    nop
.LFUN_0c1f6fa0_a0:
    mov.l	.LFUN_0c1f6fa0_120,r1
    mov	r9,r4
    mov	r8,r5
    mov	r14,r6
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f6fa0_e0
    mov.l	.LFUN_0c1f6fa0_124,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r1
    add	#1,r1
    mov.b	r10,@r1
    mov.l	.LFUN_0c1f6fa0_128,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f6fa0_12c,r1
    mov	r9,r4
    jsr	@r1
    nop
    bra	.LFUN_0c1f6fa0_e2
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f6fa0_e0:
    mov.w	.LFUN_0c1f6fa0_fc,r0
.LFUN_0c1f6fa0_e2:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f6fa0_f4:
    .short	0x0148
.LFUN_0c1f6fa0_f6:
    .short	0xff01
.LFUN_0c1f6fa0_f8:
    .short	0xff03
.LFUN_0c1f6fa0_fa:
    .short	0xff0b
.LFUN_0c1f6fa0_fc:
    .short	0xff05
    nop
.LFUN_0c1f6fa0_100:
    .long	_DAT_0c303044
.LFUN_0c1f6fa0_104:
    .long	_DAT_0c25a760
.LFUN_0c1f6fa0_108:
    .long	FUN_8c2076c0
.LFUN_0c1f6fa0_10c:
    .long	FUN_0c1f4940
.LFUN_0c1f6fa0_110:
    .long	FUN_0c1fe320
.LFUN_0c1f6fa0_114:
    .long	_DAT_0c30304c
.LFUN_0c1f6fa0_118:
    .long	_buIsFormat
.LFUN_0c1f6fa0_11c:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f6fa0_120:
    .long	FUN_0c1f7e80
.LFUN_0c1f6fa0_124:
    .long	FUN_0c1f86e0
.LFUN_0c1f6fa0_128:
    .long	FUN_0c1f8720
.LFUN_0c1f6fa0_12c:
    .long	FUN_0c1f7b80
    .balign 32
    .size FUN_0c1f6fa0,.-FUN_0c1f6fa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f70e0,"ax",@progbits
    .align 5
    .global FUN_0c1f70e0
    .type FUN_0c1f70e0,@function
FUN_0c1f70e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_0c1f70e0_a8,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f70e0_b4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f70e0_32
    mov.l	.LFUN_0c1f70e0_b8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f70e0_40
    mov.l	.LFUN_0c1f70e0_bc,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f70e0_32:
    mov.w	.LFUN_0c1f70e0_aa,r0
    bra	.LFUN_0c1f70e0_98
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f70e0_40:
    mov.l	.LFUN_0c1f70e0_c0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f70e0_32
    mov.w	.LFUN_0c1f70e0_a8,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f70e0_c4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f70e0_32
    mov.l	.LFUN_0c1f70e0_c8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f70e0_6c
    mov.w	.LFUN_0c1f70e0_ac,r0
    bra	.LFUN_0c1f70e0_98
    nop
.LFUN_0c1f70e0_6c:
    mov.l	.LFUN_0c1f70e0_cc,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f70e0_80
    mov.w	.LFUN_0c1f70e0_ae,r0
    bra	.LFUN_0c1f70e0_98
    nop
.LFUN_0c1f70e0_80:
    mov.l	.LFUN_0c1f70e0_d0,r1
    mov	r8,r4
    mov	r9,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f70e0_96
    mov.l	@(40,r14),r0
    bra	.LFUN_0c1f70e0_98
    nop
.LFUN_0c1f70e0_96:
    mov.w	.LFUN_0c1f70e0_b0,r0
.LFUN_0c1f70e0_98:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f70e0_a8:
    .short	0x0148
.LFUN_0c1f70e0_aa:
    .short	0xff01
.LFUN_0c1f70e0_ac:
    .short	0xff03
.LFUN_0c1f70e0_ae:
    .short	0xff0b
.LFUN_0c1f70e0_b0:
    .short	0xff05
    nop
.LFUN_0c1f70e0_b4:
    .long	_DAT_0c303046
.LFUN_0c1f70e0_b8:
    .long	FUN_8c2076c0
.LFUN_0c1f70e0_bc:
    .long	FUN_0c1f4940
.LFUN_0c1f70e0_c0:
    .long	FUN_0c1fe320
.LFUN_0c1f70e0_c4:
    .long	_DAT_0c30304c
.LFUN_0c1f70e0_c8:
    .long	_buIsFormat
.LFUN_0c1f70e0_cc:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f70e0_d0:
    .long	FUN_0c1f7e80
    .balign 32
    .size FUN_0c1f70e0,.-FUN_0c1f70e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f71c0,"ax",@progbits
    .align 5
    .global FUN_0c1f71c0
    .type FUN_0c1f71c0,@function
FUN_0c1f71c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_0c1f71c0_ac,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f71c0_b4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f71c0_32
    mov.l	.LFUN_0c1f71c0_b8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f71c0_40
    mov.l	.LFUN_0c1f71c0_bc,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f71c0_32:
    mov.w	.LFUN_0c1f71c0_ae,r0
    bra	.LFUN_0c1f71c0_9c
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f71c0_40:
    mov.l	.LFUN_0c1f71c0_c0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f71c0_32
    mov.w	.LFUN_0c1f71c0_ac,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f71c0_c4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f71c0_32
    mov.l	.LFUN_0c1f71c0_c8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f71c0_6c
    mov.w	.LFUN_0c1f71c0_b0,r0
    bra	.LFUN_0c1f71c0_9c
    nop
.LFUN_0c1f71c0_6c:
    mov.l	.LFUN_0c1f71c0_cc,r1
    mov	r8,r4
    mov	r14,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f71c0_80
    mov.w	.LFUN_0c1f71c0_b2,r0
    bra	.LFUN_0c1f71c0_9c
    nop
.LFUN_0c1f71c0_80:
    mov	#0,r0
    mov	#11,r3
    mov	r14,r2
    add	#16,r2
.LFUN_0c1f71c0_88:
    mov.b	@(r0,r2),r1
    mov.b	r1,@(r0,r9)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_0c1f71c0_88
    mov	r9,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	#0,r0
.LFUN_0c1f71c0_9c:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f71c0_ac:
    .short	0x0148
.LFUN_0c1f71c0_ae:
    .short	0xff01
.LFUN_0c1f71c0_b0:
    .short	0xff03
.LFUN_0c1f71c0_b2:
    .short	0xff05
.LFUN_0c1f71c0_b4:
    .long	_DAT_0c303046
.LFUN_0c1f71c0_b8:
    .long	FUN_8c2076c0
.LFUN_0c1f71c0_bc:
    .long	FUN_0c1f4940
.LFUN_0c1f71c0_c0:
    .long	FUN_0c1fe320
.LFUN_0c1f71c0_c4:
    .long	_DAT_0c30304c
.LFUN_0c1f71c0_c8:
    .long	_buIsFormat
.LFUN_0c1f71c0_cc:
    .long	FUN_0c1f7f40
    .balign 32
    .size FUN_0c1f71c0,.-FUN_0c1f71c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f72a0,"ax",@progbits
    .align 5
    .global FUN_0c1f72a0
    .type FUN_0c1f72a0,@function
FUN_0c1f72a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.w	.LFUN_0c1f72a0_bc,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f72a0_c4,r2
    mov	r1,r9
    add	r2,r9
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f72a0_36
    mov.l	.LFUN_0c1f72a0_c8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f72a0_40
    mov.l	.LFUN_0c1f72a0_cc,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f72a0_36:
    mov.w	.LFUN_0c1f72a0_be,r0
    bra	.LFUN_0c1f72a0_ae
    nop
    nop
    nop
.LFUN_0c1f72a0_40:
    mov.l	.LFUN_0c1f72a0_d0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f72a0_36
    mov.w	.LFUN_0c1f72a0_bc,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f72a0_d4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f72a0_36
    mov	#0,r7
    mov.l	@(32,r9),r2
    mov	#15,r3
.LFUN_0c1f72a0_60:
    mov	r2,r0
    mov.b	@(r0,r7),r1
    mov	r1,r0
    cmp/eq	#85,r0
    bf	.LFUN_0c1f72a0_a0
    add	#1,r7
    cmp/gt	r3,r7
    bf	.LFUN_0c1f72a0_60
    mov.l	.LFUN_0c1f72a0_d8,r1
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bf	.LFUN_0c1f72a0_ac
    mov	#0,r0
    bra	.LFUN_0c1f72a0_ae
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
.LFUN_0c1f72a0_a0:
    mov	r9,r1
    add	#11,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
.LFUN_0c1f72a0_ac:
    mov.w	.LFUN_0c1f72a0_c0,r0
.LFUN_0c1f72a0_ae:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f72a0_bc:
    .short	0x0148
.LFUN_0c1f72a0_be:
    .short	0xff01
.LFUN_0c1f72a0_c0:
    .short	0xff03
    nop
.LFUN_0c1f72a0_c4:
    .long	_DAT_0c303044
.LFUN_0c1f72a0_c8:
    .long	FUN_8c2076c0
.LFUN_0c1f72a0_cc:
    .long	FUN_0c1f4940
.LFUN_0c1f72a0_d0:
    .long	FUN_0c1fe320
.LFUN_0c1f72a0_d4:
    .long	_DAT_0c30304c
.LFUN_0c1f72a0_d8:
    .long	_DAT_0c303a88
    .balign 32
    .size FUN_0c1f72a0,.-FUN_0c1f72a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7380,"ax",@progbits
    .align 5
    .global FUN_0c1f7380
    .type FUN_0c1f7380,@function
FUN_0c1f7380:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_0c1f7380_94,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f7380_9c,r2
    mov	r1,r10
    add	r2,r10
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f7380_3a
    mov.l	.LFUN_0c1f7380_a0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f7380_40
    mov.l	.LFUN_0c1f7380_a4,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f7380_3a:
    mov.w	.LFUN_0c1f7380_96,r0
    bra	.LFUN_0c1f7380_84
    nop
.LFUN_0c1f7380_40:
    mov.l	.LFUN_0c1f7380_a8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f7380_3a
    mov.w	.LFUN_0c1f7380_94,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f7380_ac,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f7380_3a
    mov.l	.LFUN_0c1f7380_b0,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f7380_6c
    mov.w	.LFUN_0c1f7380_98,r0
    bra	.LFUN_0c1f7380_84
    nop
.LFUN_0c1f7380_6c:
    mov	#0,r2
    mov	#31,r3
.LFUN_0c1f7380_70:
    mov.l	@(32,r10),r1
    add	r2,r1
    add	#16,r1
    mov.b	@r1,r1
    mov.b	r1,@r9
    add	#1,r9
    add	#1,r2
    cmp/gt	r3,r2
    bf	.LFUN_0c1f7380_70
    mov	#0,r0
.LFUN_0c1f7380_84:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f7380_94:
    .short	0x0148
.LFUN_0c1f7380_96:
    .short	0xff01
.LFUN_0c1f7380_98:
    .short	0xff03
    nop
.LFUN_0c1f7380_9c:
    .long	_DAT_0c303044
.LFUN_0c1f7380_a0:
    .long	FUN_8c2076c0
.LFUN_0c1f7380_a4:
    .long	FUN_0c1f4940
.LFUN_0c1f7380_a8:
    .long	FUN_0c1fe320
.LFUN_0c1f7380_ac:
    .long	_DAT_0c30304c
.LFUN_0c1f7380_b0:
    .long	_buIsFormat
    .balign 32
    .size FUN_0c1f7380,.-FUN_0c1f7380
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7440,"ax",@progbits
    .align 5
    .global FUN_0c1f7440
    .type FUN_0c1f7440,@function
FUN_0c1f7440:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r10
    mov.w	.LFUN_0c1f7440_ac,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f7440_b4,r2
    mov	r1,r9
    add	r2,r9
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f7440_3a
    mov.l	.LFUN_0c1f7440_b8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f7440_40
    mov.l	.LFUN_0c1f7440_bc,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f7440_3a:
    mov.w	.LFUN_0c1f7440_ae,r0
    bra	.LFUN_0c1f7440_9c
    nop
.LFUN_0c1f7440_40:
    mov.l	.LFUN_0c1f7440_c0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f7440_3a
    mov.w	.LFUN_0c1f7440_ac,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f7440_c4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f7440_3a
    mov.l	.LFUN_0c1f7440_c8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f7440_6c
    mov.w	.LFUN_0c1f7440_b0,r0
    bra	.LFUN_0c1f7440_9c
    nop
.LFUN_0c1f7440_6c:
    mov	#0,r3
    mov	#31,r2
    mov	#0,r7
.LFUN_0c1f7440_72:
    mov.l	@(32,r9),r1
    add	r3,r1
    add	#16,r1
    mov.b	r7,@r1
    add	#1,r3
    cmp/gt	r2,r3
    bf	.LFUN_0c1f7440_72
    mov	#0,r3
    mov	#31,r7
.LFUN_0c1f7440_84:
    mov.l	@(32,r9),r1
    add	r3,r1
    add	#16,r1
    mov.b	@r10+,r2
    mov.b	r2,@r1
    add	#1,r3
    cmp/gt	r7,r3
    bf	.LFUN_0c1f7440_84
    mov.l	.LFUN_0c1f7440_cc,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f7440_9c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f7440_ac:
    .short	0x0148
.LFUN_0c1f7440_ae:
    .short	0xff01
.LFUN_0c1f7440_b0:
    .short	0xff03
    nop
.LFUN_0c1f7440_b4:
    .long	_DAT_0c303044
.LFUN_0c1f7440_b8:
    .long	FUN_8c2076c0
.LFUN_0c1f7440_bc:
    .long	FUN_0c1f4940
.LFUN_0c1f7440_c0:
    .long	FUN_0c1fe320
.LFUN_0c1f7440_c4:
    .long	_DAT_0c30304c
.LFUN_0c1f7440_c8:
    .long	_buIsFormat
.LFUN_0c1f7440_cc:
    .long	FUN_0c1f8040
    .balign 32
    .size FUN_0c1f7440,.-FUN_0c1f7440
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7540,"ax",@progbits
    .align 5
    .global FUN_0c1f7540
    .type FUN_0c1f7540,@function
FUN_0c1f7540:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f7540_68,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f7540_6c,r1
    mov	r2,r9
    add	r1,r9
    mov	#0,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f7540_52
    mov.l	.LFUN_0c1f7540_70,r12
    mov.l	.LFUN_0c1f7540_74,r11
    mov.l	.LFUN_0c1f7540_78,r10
.LFUN_0c1f7540_2c:
    mov.l	@r12,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r9),r4
    jsr	@r1
    nop
    cmp/eq	r11,r0
    bt	.LFUN_0c1f7540_48
    cmp/eq	r10,r0
    bt	.LFUN_0c1f7540_48
    mov	r8,r0
    bra	.LFUN_0c1f7540_54
    nop
.LFUN_0c1f7540_48:
    add	#1,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f7540_2c
.LFUN_0c1f7540_52:
    mov	#-1,r0
.LFUN_0c1f7540_54:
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
.LFUN_0c1f7540_68:
    .short	0x0148
    nop
.LFUN_0c1f7540_6c:
    .long	_DAT_0c303044
.LFUN_0c1f7540_70:
    .long	_DAT_0c303a84
.LFUN_0c1f7540_74:
    .long	0x0000fffc
.LFUN_0c1f7540_78:
    .long	0x0000ffff
    .balign 32
    .size FUN_0c1f7540,.-FUN_0c1f7540
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f75c0,"ax",@progbits
    .align 5
    .global FUN_0c1f75c0
    .type FUN_0c1f75c0,@function
FUN_0c1f75c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r10
    mov.w	.LFUN_0c1f75c0_62,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f75c0_64,r1
    mov	r2,r9
    add	r1,r9
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    mov	r1,r8
    add	#-1,r8
    cmp/ge	r10,r8
    bf	.LFUN_0c1f75c0_4c
    mov.l	.LFUN_0c1f75c0_68,r12
    mov.l	.LFUN_0c1f75c0_6c,r11
.LFUN_0c1f75c0_2e:
    mov.l	@r12,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r9),r4
    jsr	@r1
    nop
    cmp/eq	r11,r0
    bf	.LFUN_0c1f75c0_46
    mov	r8,r0
    bra	.LFUN_0c1f75c0_4e
    nop
.LFUN_0c1f75c0_46:
    add	#-1,r8
    cmp/ge	r10,r8
    bt	.LFUN_0c1f75c0_2e
.LFUN_0c1f75c0_4c:
    mov	#-1,r0
.LFUN_0c1f75c0_4e:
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
.LFUN_0c1f75c0_62:
    .short	0x0148
.LFUN_0c1f75c0_64:
    .long	_DAT_0c303044
.LFUN_0c1f75c0_68:
    .long	_DAT_0c303a84
.LFUN_0c1f75c0_6c:
    .long	0x0000fffc
    .balign 32
    .size FUN_0c1f75c0,.-FUN_0c1f75c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7640,"ax",@progbits
    .align 5
    .global FUN_0c1f7640
    .type FUN_0c1f7640,@function
FUN_0c1f7640:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r11
    mov.w	.LFUN_0c1f7640_6a,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f7640_6c,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(40,r10),r8
    mov	#0,r9
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bt	.LFUN_0c1f7640_54
    mov.l	.LFUN_0c1f7640_70,r12
.LFUN_0c1f7640_2c:
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_0c1f7640_48
    mov.l	@r12,r1
    mov.l	@(12,r1),r1
    mov	r8,r4
    mov	#2,r5
    jsr	@r1
    nop
    cmp/eq	r11,r0
    bf	.LFUN_0c1f7640_48
    mov	r8,r0
    bra	.LFUN_0c1f7640_56
    nop
.LFUN_0c1f7640_48:
    add	#1,r9
    add	#32,r8
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bf	.LFUN_0c1f7640_2c
.LFUN_0c1f7640_54:
    mov	#0,r0
.LFUN_0c1f7640_56:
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
.LFUN_0c1f7640_6a:
    .short	0x0148
.LFUN_0c1f7640_6c:
    .long	_DAT_0c303044
.LFUN_0c1f7640_70:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_0c1f7640,.-FUN_0c1f7640
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f76c0,"ax",@progbits
    .align 5
    .global FUN_0c1f76c0
    .type FUN_0c1f76c0,@function
FUN_0c1f76c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_0c1f76c0_84,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_0c1f76c0_88,r1
    mov	r2,r8
    add	r1,r8
    mov	#0,r9
    mov.l	@(28,r8),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r9
    bt	.LFUN_0c1f76c0_6e
    mov.l	.LFUN_0c1f76c0_8c,r12
    mov.l	.LFUN_0c1f76c0_90,r11
.LFUN_0c1f76c0_2e:
    mov	r10,r4
    mov	r9,r5
    jsr	@r12
    nop
    cmp/eq	r11,r0
    bt	.LFUN_0c1f76c0_62
    cmp/gt	r11,r0
    bt	.LFUN_0c1f76c0_44
    mov.l	.LFUN_0c1f76c0_94,r1
    bra	.LFUN_0c1f76c0_46
    nop
.LFUN_0c1f76c0_44:
    mov.l	.LFUN_0c1f76c0_98,r1
.LFUN_0c1f76c0_46:
    cmp/eq	r1,r0
    bt	.LFUN_0c1f76c0_62
    mov.l	@(28,r8),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bf	.LFUN_0c1f76c0_58
    mov.l	@(28,r8),r1
    mov.l	@r1,r1
    add	#1,r1
.LFUN_0c1f76c0_58:
    cmp/ge	r1,r0
    bf	.LFUN_0c1f76c0_62
    mov	#-1,r0
    bra	.LFUN_0c1f76c0_70
    nop
.LFUN_0c1f76c0_62:
    add	#1,r9
    mov.l	@(28,r8),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r9
    bf	.LFUN_0c1f76c0_2e
.LFUN_0c1f76c0_6e:
    mov	#0,r0
.LFUN_0c1f76c0_70:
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
.LFUN_0c1f76c0_84:
    .short	0x0148
    nop
.LFUN_0c1f76c0_88:
    .long	_DAT_0c303044
.LFUN_0c1f76c0_8c:
    .long	FUN_0c1f85a0
.LFUN_0c1f76c0_90:
    .long	0x0000fffc
.LFUN_0c1f76c0_94:
    .long	0x0000fffa
.LFUN_0c1f76c0_98:
    .long	0x0000ffff
    .balign 32
    .size FUN_0c1f76c0,.-FUN_0c1f76c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7760,"ax",@progbits
    .align 5
    .global FUN_0c1f7760
    .type FUN_0c1f7760,@function
FUN_0c1f7760:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r12
    mov.w	.LFUN_0c1f7760_196,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f7760_1a0,r2
    mov	r1,r13
    add	r2,r13
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f7760_42
    mov.l	.LFUN_0c1f7760_1a4,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f7760_60
    mov.l	.LFUN_0c1f7760_1a8,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f7760_42:
    mov.w	.LFUN_0c1f7760_198,r0
    bra	.LFUN_0c1f7760_17e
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
.LFUN_0c1f7760_60:
    mov.l	.LFUN_0c1f7760_1ac,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f7760_42
    mov.w	.LFUN_0c1f7760_196,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f7760_1b0,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f7760_42
    mov.l	.LFUN_0c1f7760_1b4,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f7760_8c
    mov.w	.LFUN_0c1f7760_19a,r0
    bra	.LFUN_0c1f7760_17e
    nop
.LFUN_0c1f7760_8c:
    mov.l	@(28,r13),r1
    mov.l	@(56,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f7760_ae
    mov.l	.LFUN_0c1f7760_1b8,r1
    mov	r8,r4
    mov	r14,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f7760_ae
    mov.l	.LFUN_0c1f7760_1bc,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f7760_b4
.LFUN_0c1f7760_ae:
    mov.w	.LFUN_0c1f7760_19c,r0
    bra	.LFUN_0c1f7760_17e
    nop
.LFUN_0c1f7760_b4:
    mov.l	.LFUN_0c1f7760_1c0,r11
    bra	.LFUN_0c1f7760_138
    nop
    nop
    nop
    nop
.LFUN_0c1f7760_c0:
    mov	r8,r4
    mov	r9,r5
    mov	r12,r6
    mov.l	.LFUN_0c1f7760_1c4,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f7760_17e
    mov	r8,r4
    mov	r10,r5
    mov	r12,r6
    mov.l	.LFUN_0c1f7760_1c8,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f7760_17e
    extu.w	r9,r5
    mov.l	.LFUN_0c1f7760_1cc,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pl	r0
    bf	.LFUN_0c1f7760_100
    extu.w	r10,r6
    mov	r8,r4
    mov	r0,r5
    jsr	@r11
    nop
    bra	.LFUN_0c1f7760_11a
    nop
    nop
    nop
.LFUN_0c1f7760_100:
    mov.l	.LFUN_0c1f7760_1d0,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f7760_1d4,r1
    mov.l	@r1,r1
    extu.w	r10,r6
    mov.l	@(16,r1),r1
    mov	r0,r4
    mov	#2,r5
    jsr	@r1
    nop
.LFUN_0c1f7760_11a:
    mov.l	.LFUN_0c1f7760_1d8,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r8,r4
    mov	r10,r5
    mov	r0,r6
    jsr	@r11
    nop
    mov	r8,r4
    mov	r9,r5
    mov.l	.LFUN_0c1f7760_1dc,r6
    jsr	@r11
    nop
.LFUN_0c1f7760_138:
    mov.l	.LFUN_0c1f7760_1e0,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r9
    cmp/pz	r9
    bf	.LFUN_0c1f7760_158
    mov	r9,r5
    add	#1,r5
    mov	r8,r4
    mov.l	.LFUN_0c1f7760_1e4,r1
    jsr	@r1
    nop
    mov	r0,r10
    cmp/pz	r10
    bt	.LFUN_0c1f7760_c0
.LFUN_0c1f7760_158:
    mov	#0,r0
    mov.w	.LFUN_0c1f7760_19e,r2
    mov	r13,r1
    add	#72,r1
    mov	#1,r3
.LFUN_0c1f7760_162:
    mov.b	r3,@(r0,r1)
    add	#1,r0
    cmp/gt	r2,r0
    bf	.LFUN_0c1f7760_162
    mov.l	.LFUN_0c1f7760_1e8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f7760_17e
    mov.l	.LFUN_0c1f7760_1ec,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f7760_17e:
    add	#16,r14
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
.LFUN_0c1f7760_196:
    .short	0x0148
.LFUN_0c1f7760_198:
    .short	0xff01
.LFUN_0c1f7760_19a:
    .short	0xff03
.LFUN_0c1f7760_19c:
    .short	0xff0b
.LFUN_0c1f7760_19e:
    .short	0x00ff
.LFUN_0c1f7760_1a0:
    .long	_DAT_0c303044
.LFUN_0c1f7760_1a4:
    .long	FUN_8c2076c0
.LFUN_0c1f7760_1a8:
    .long	FUN_0c1f4940
.LFUN_0c1f7760_1ac:
    .long	FUN_0c1fe320
.LFUN_0c1f7760_1b0:
    .long	_DAT_0c30304c
.LFUN_0c1f7760_1b4:
    .long	_buIsFormat
.LFUN_0c1f7760_1b8:
    .long	FUN_0c1f71c0
.LFUN_0c1f7760_1bc:
    .long	FUN_0c1f76c0
.LFUN_0c1f7760_1c0:
    .long	FUN_0c1f8560
.LFUN_0c1f7760_1c4:
    .long	FUN_0c1fd880
.LFUN_0c1f7760_1c8:
    .long	FUN_0c1fd980
.LFUN_0c1f7760_1cc:
    .long	FUN_0c1f83a0
.LFUN_0c1f7760_1d0:
    .long	FUN_0c1f7640
.LFUN_0c1f7760_1d4:
    .long	_DAT_0c303a84
.LFUN_0c1f7760_1d8:
    .long	FUN_0c1f85a0
.LFUN_0c1f7760_1dc:
    .long	0x0000fffc
.LFUN_0c1f7760_1e0:
    .long	FUN_0c1f7540
.LFUN_0c1f7760_1e4:
    .long	FUN_0c1f75c0
.LFUN_0c1f7760_1e8:
    .long	FUN_0c1f7b80
.LFUN_0c1f7760_1ec:
    .long	FUN_0c1f82a0
    .balign 32
    .size FUN_0c1f7760,.-FUN_0c1f7760
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7960,"ax",@progbits
    .align 5
    .global FUN_0c1f7960
    .type FUN_0c1f7960,@function
FUN_0c1f7960:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_0c1f7960_78,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_0c1f7960_7c,r1
    mov	r2,r12
    add	r1,r12
    mov.l	@(28,r12),r1
    mov.l	@(24,r1),r11
    add	#20,r1
    mov.w	@r1,r1
    extu.w	r1,r8
    mov	#0,r9
    cmp/ge	r11,r9
    bt	.LFUN_0c1f7960_60
    mov.l	.LFUN_0c1f7960_80,r13
.LFUN_0c1f7960_32:
    mov	r9,r6
    shll8	r6
    add	r6,r6
    mov.l	@(40,r12),r1
    add	r1,r6
    mov	r10,r4
    mov	r8,r5
    mov.l	.LFUN_0c1f7960_84,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f7960_62
    mov	r10,r4
    mov	r8,r5
    mov.l	.LFUN_0c1f7960_88,r1
    jsr	@r1
    nop
    cmp/eq	r13,r0
    bt	.LFUN_0c1f7960_60
    mov	r0,r8
    add	#1,r9
    cmp/ge	r11,r9
    bf	.LFUN_0c1f7960_32
.LFUN_0c1f7960_60:
    mov	#0,r0
.LFUN_0c1f7960_62:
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
.LFUN_0c1f7960_78:
    .short	0x0148
    nop
.LFUN_0c1f7960_7c:
    .long	_DAT_0c303044
.LFUN_0c1f7960_80:
    .long	0x0000fffa
.LFUN_0c1f7960_84:
    .long	FUN_0c1fd880
.LFUN_0c1f7960_88:
    .long	FUN_0c1f85a0
    .balign 32
    .size FUN_0c1f7960,.-FUN_0c1f7960
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7a00,"ax",@progbits
    .align 5
    .global FUN_0c1f7a00
    .type FUN_0c1f7a00,@function
FUN_0c1f7a00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_0c1f7a00_134,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_0c1f7a00_138,r1
    add	r1,r2
    mov.l	r2,@(4,r14)
    mov.l	@(28,r2),r2
    mov	r2,r1
    add	#20,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    mov.l	r1,@r14
    mov.l	@(24,r2),r13
    mov	r1,r9
    mov	#0,r12
    bra	.LFUN_0c1f7a00_44
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f7a00_40:
    mov	r8,r9
    add	#1,r12
.LFUN_0c1f7a00_44:
    cmp/ge	r13,r12
    bt	.LFUN_0c1f7a00_6c
    mov	r10,r4
    mov	r9,r5
    mov.l	.LFUN_0c1f7a00_13c,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_0c1f7a00_140,r11
    mov	r10,r4
    mov	r9,r5
    mov	r11,r6
    mov.l	.LFUN_0c1f7a00_144,r2
    jsr	@r2
    nop
    mov.l	.LFUN_0c1f7a00_148,r0
    cmp/eq	r0,r8
    bt	.LFUN_0c1f7a00_6c
    cmp/eq	r11,r8
    bf	.LFUN_0c1f7a00_40
.LFUN_0c1f7a00_6c:
    mov.l	@r14,r9
    mov	#0,r12
    cmp/ge	r13,r12
    bt	.LFUN_0c1f7a00_ec
.LFUN_0c1f7a00_74:
    mov	r12,r8
    shll8	r8
    add	r8,r8
    bra	.LFUN_0c1f7a00_9e
    nop
    nop
.LFUN_0c1f7a00_80:
    mov.w	.LFUN_0c1f7a00_136,r1
    cmp/eq	r1,r0
    bt	.LFUN_0c1f7a00_11c
    mov	r10,r4
    mov	r9,r5
    mov.l	.LFUN_0c1f7a00_14c,r6
    mov.l	.LFUN_0c1f7a00_144,r1
    jsr	@r1
    nop
    mov	r10,r4
    mov.l	.LFUN_0c1f7a00_140,r5
    mov.l	.LFUN_0c1f7a00_150,r2
    jsr	@r2
    nop
    extu.w	r0,r9
.LFUN_0c1f7a00_9e:
    mov.l	@(4,r14),r0
    mov.l	@(40,r0),r1
    mov	r8,r6
    add	r1,r6
    mov	r10,r4
    mov	r9,r5
    mov.l	.LFUN_0c1f7a00_154,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f7a00_80
    tst	r12,r12
    bf	.LFUN_0c1f7a00_ba
    mov.l	r9,@r14
.LFUN_0c1f7a00_ba:
    mov.l	.LFUN_0c1f7a00_144,r11
    mov	r10,r4
    mov	r9,r5
    mov.l	.LFUN_0c1f7a00_148,r6
    jsr	@r11
    nop
    mov	r13,r1
    add	#-1,r1
    cmp/eq	r1,r12
    bt	.LFUN_0c1f7a00_e6
    mov	r10,r4
    mov.l	.LFUN_0c1f7a00_140,r5
    mov.l	.LFUN_0c1f7a00_150,r2
    jsr	@r2
    nop
    extu.w	r0,r8
    mov	r10,r4
    mov	r9,r5
    mov	r8,r6
    jsr	@r11
    nop
    mov	r8,r9
.LFUN_0c1f7a00_e6:
    add	#1,r12
    cmp/ge	r13,r12
    bf	.LFUN_0c1f7a00_74
.LFUN_0c1f7a00_ec:
    mov.l	@(4,r14),r0
    mov.l	@(28,r0),r1
    mov.l	@(20,r1),r1
    mov.l	@r14,r0
    cmp/eq	r1,r0
    bt	.LFUN_0c1f7a00_11a
    mov.l	.LFUN_0c1f7a00_158,r1
    mov.l	@r1,r1
    mov.l	@(16,r1),r1
    mov.l	@(4,r14),r2
    mov.l	@(32,r2),r4
    mov	#74,r5
    mov	r0,r6
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f7a00_15c,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f7a00_160,r1
    mov	r10,r4
    jsr	@r1
    nop
.LFUN_0c1f7a00_11a:
    mov	#0,r0
.LFUN_0c1f7a00_11c:
    add	#8,r14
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
.LFUN_0c1f7a00_134:
    .short	0x0148
.LFUN_0c1f7a00_136:
    .short	0xff01
.LFUN_0c1f7a00_138:
    .long	_DAT_0c303044
.LFUN_0c1f7a00_13c:
    .long	FUN_0c1f85a0
.LFUN_0c1f7a00_140:
    .long	0x0000fffc
.LFUN_0c1f7a00_144:
    .long	FUN_0c1f8560
.LFUN_0c1f7a00_148:
    .long	0x0000fffa
.LFUN_0c1f7a00_14c:
    .long	0x0000ffff
.LFUN_0c1f7a00_150:
    .long	FUN_0c1f4f60
.LFUN_0c1f7a00_154:
    .long	FUN_0c1fd980
.LFUN_0c1f7a00_158:
    .long	_DAT_0c303a84
.LFUN_0c1f7a00_15c:
    .long	FUN_0c1f82a0
.LFUN_0c1f7a00_160:
    .long	FUN_0c1f8040
    .balign 32
    .size FUN_0c1f7a00,.-FUN_0c1f7a00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7b80,"ax",@progbits
    .align 5
    .global FUN_0c1f7b80
    .type FUN_0c1f7b80,@function
FUN_0c1f7b80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-20,r15
    mov	r15,r14
    mov	r4,r11
    mov.w	.LFUN_0c1f7b80_17a,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1f7b80_180,r1
    add	r1,r2
    mov.l	r2,@(8,r14)
    mov.l	@(28,r2),r2
    mov	r2,r1
    add	#20,r1
    mov.w	@r1,r1
    mov.l	@(24,r2),r2
    mov.l	r2,@r14
    extu.w	r1,r10
    mov	#0,r0
    mov.l	r0,@(4,r14)
    mov	#0,r13
    cmp/ge	r2,r0
    bt	.LFUN_0c1f7b80_118
    mov.l	@(8,r14),r1
    add	#72,r1
    mov.l	r1,@(12,r14)
.LFUN_0c1f7b80_40:
    mov.l	@(12,r14),r0
    mov.b	@(r0,r13),r1
    tst	r1,r1
    bt	.LFUN_0c1f7b80_100
    mov	r13,r1
    shll8	r1
    add	r1,r1
    mov.l	r1,@(16,r14)
    bra	.LFUN_0c1f7b80_d0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f7b80_60:
    mov.w	.LFUN_0c1f7b80_17c,r1
    cmp/eq	r1,r0
    bt	.LFUN_0c1f7b80_136
    mov	#1,r2
    mov.l	r2,@(4,r14)
    mov	r11,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f7b80_184,r1
    jsr	@r1
    nop
    mov	r0,r9
    mov	r11,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f7b80_188,r6
    mov.l	.LFUN_0c1f7b80_18c,r2
    jsr	@r2
    nop
    mov	r11,r4
    mov.l	.LFUN_0c1f7b80_190,r5
    mov.l	.LFUN_0c1f7b80_194,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f7b80_140
    extu.w	r9,r6
    mov	r11,r4
    mov	r8,r5
    mov.l	.LFUN_0c1f7b80_18c,r2
    jsr	@r2
    nop
    tst	r13,r13
    bf	.LFUN_0c1f7b80_c0
    mov.l	.LFUN_0c1f7b80_198,r1
    mov.l	@r1,r1
    extu.w	r8,r6
    mov.l	@(16,r1),r1
    mov.l	@(8,r14),r0
    mov.l	@(32,r0),r4
    mov	#74,r5
    jsr	@r1
    nop
    bra	.LFUN_0c1f7b80_cc
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f7b80_c0:
    extu.w	r8,r6
    mov	r11,r4
    mov	r12,r5
    mov.l	.LFUN_0c1f7b80_18c,r1
    jsr	@r1
    nop
.LFUN_0c1f7b80_cc:
    mov	r10,r12
    mov	r8,r10
.LFUN_0c1f7b80_d0:
    mov.l	@(8,r14),r2
    mov.l	@(40,r2),r1
    mov.l	@(16,r14),r6
    add	r1,r6
    mov	r11,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f7b80_19c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f7b80_60
    mov	r11,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f7b80_184,r2
    jsr	@r2
    nop
    mov	r0,r9
    mov	r10,r12
    mov	r9,r10
    mov	#0,r1
    mov.l	@(12,r14),r0
    mov.b	r1,@(r0,r13)
    bra	.LFUN_0c1f7b80_110
    nop
.LFUN_0c1f7b80_100:
    mov	r11,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f7b80_184,r1
    jsr	@r1
    nop
    mov	r0,r9
    mov	r10,r12
    mov	r9,r10
.LFUN_0c1f7b80_110:
    add	#1,r13
    mov.l	@r14,r2
    cmp/ge	r2,r13
    bf	.LFUN_0c1f7b80_40
.LFUN_0c1f7b80_118:
    mov.l	@(4,r14),r0
    tst	r0,r0
    bt	.LFUN_0c1f7b80_160
    mov.l	.LFUN_0c1f7b80_1a0,r1
    mov	r11,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f7b80_162
    mov.l	.LFUN_0c1f7b80_1a4,r1
    mov	r11,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f7b80_160
.LFUN_0c1f7b80_136:
    bra	.LFUN_0c1f7b80_162
    nop
    nop
    nop
    nop
.LFUN_0c1f7b80_140:
    mov.w	.LFUN_0c1f7b80_17e,r0
    bra	.LFUN_0c1f7b80_162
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
.LFUN_0c1f7b80_160:
    mov	#0,r0
.LFUN_0c1f7b80_162:
    add	#20,r14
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
.LFUN_0c1f7b80_17a:
    .short	0x0148
.LFUN_0c1f7b80_17c:
    .short	0xff01
.LFUN_0c1f7b80_17e:
    .short	0xff04
.LFUN_0c1f7b80_180:
    .long	_DAT_0c303044
.LFUN_0c1f7b80_184:
    .long	FUN_0c1f85a0
.LFUN_0c1f7b80_188:
    .long	0x0000ffff
.LFUN_0c1f7b80_18c:
    .long	FUN_0c1f8560
.LFUN_0c1f7b80_190:
    .long	0x0000fffc
.LFUN_0c1f7b80_194:
    .long	FUN_0c1f4f60
.LFUN_0c1f7b80_198:
    .long	_DAT_0c303a84
.LFUN_0c1f7b80_19c:
    .long	FUN_0c1fd980
.LFUN_0c1f7b80_1a0:
    .long	FUN_0c1f82a0
.LFUN_0c1f7b80_1a4:
    .long	FUN_0c1f8040
    .balign 32
    .size FUN_0c1f7b80,.-FUN_0c1f7b80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7e80,"ax",@progbits
    .align 5
    .global FUN_0c1f7e80
    .type FUN_0c1f7e80,@function
FUN_0c1f7e80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r11
    mov	r6,r12
    mov.w	.LFUN_0c1f7e80_a4,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f7e80_a8,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(40,r10),r8
    mov	#0,r9
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bt	.LFUN_0c1f7e80_8c
    mov.l	.LFUN_0c1f7e80_ac,r13
.LFUN_0c1f7e80_30:
    mov.b	@r8,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_0c1f7e80_44
    mov	#51,r1
    cmp/gt	r1,r0
    bf	.LFUN_0c1f7e80_80
    mov.w	.LFUN_0c1f7e80_a6,r1
    cmp/eq	r1,r0
    bf	.LFUN_0c1f7e80_80
.LFUN_0c1f7e80_44:
    mov	r8,r5
    add	#4,r5
    mov	r11,r4
    jsr	@r13
    nop
    tst	r0,r0
    bt	.LFUN_0c1f7e80_80
    mov	r8,r4
    mov	r12,r5
    mov.l	.LFUN_0c1f7e80_b0,r1
    jsr	@r1
    nop
    mov	r9,r0
    bra	.LFUN_0c1f7e80_8e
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
.LFUN_0c1f7e80_80:
    add	#1,r9
    add	#32,r8
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bf	.LFUN_0c1f7e80_30
.LFUN_0c1f7e80_8c:
    mov	#-1,r0
.LFUN_0c1f7e80_8e:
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
.LFUN_0c1f7e80_a4:
    .short	0x0148
.LFUN_0c1f7e80_a6:
    .short	0x00cc
.LFUN_0c1f7e80_a8:
    .long	_DAT_0c303044
.LFUN_0c1f7e80_ac:
    .long	FUN_0c1f7d80
.LFUN_0c1f7e80_b0:
    .long	FUN_8c2020c0
    .balign 32
    .size FUN_0c1f7e80,.-FUN_0c1f7e80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7f40,"ax",@progbits
    .align 5
    .global FUN_0c1f7f40
    .type FUN_0c1f7f40,@function
FUN_0c1f7f40:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f7f40_5a,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f7f40_60,r1
    add	r1,r2
    mov.l	@(40,r2),r4
    mov	#0,r8
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f7f40_4c
    mov.w	.LFUN_0c1f7f40_5c,r3
    mov.l	.LFUN_0c1f7f40_64,r7
.LFUN_0c1f7f40_22:
    mov.b	@r4,r1
    extu.b	r1,r1
    cmp/eq	r3,r1
    bf	.LFUN_0c1f7f40_40
    jsr	@r7
    nop
    mov	r8,r0
    bra	.LFUN_0c1f7f40_4e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f7f40_40:
    add	#1,r8
    add	#32,r4
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f7f40_22
.LFUN_0c1f7f40_4c:
    mov	#-1,r0
.LFUN_0c1f7f40_4e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f7f40_5a:
    .short	0x0148
.LFUN_0c1f7f40_5c:
    .short	0x00cc
    nop
.LFUN_0c1f7f40_60:
    .long	_DAT_0c303044
.LFUN_0c1f7f40_64:
    .long	FUN_8c2020c0
    .balign 32
    .size FUN_0c1f7f40,.-FUN_0c1f7f40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f7fc0,"ax",@progbits
    .align 5
    .global FUN_0c1f7fc0
    .type FUN_0c1f7fc0,@function
FUN_0c1f7fc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f7fc0_36,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f7fc0_38,r1
    add	r1,r2
    mov.l	@(40,r2),r3
    mov	#0,r0
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r0
    bt	.LFUN_0c1f7fc0_2c
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r2
.LFUN_0c1f7fc0_1e:
    mov.b	@r3,r1
    tst	r1,r1
    bt	.LFUN_0c1f7fc0_2e
    add	#1,r0
    add	#32,r3
    cmp/ge	r2,r0
    bf	.LFUN_0c1f7fc0_1e
.LFUN_0c1f7fc0_2c:
    mov	#-1,r0
.LFUN_0c1f7fc0_2e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f7fc0_36:
    .short	0x0148
.LFUN_0c1f7fc0_38:
    .long	_DAT_0c303044
    .balign 32
    .size FUN_0c1f7fc0,.-FUN_0c1f7fc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8000,"ax",@progbits
    .align 5
    .global FUN_0c1f8000
    .type FUN_0c1f8000,@function
FUN_0c1f8000:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f8000_26,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_0c1f8000_28,r2
    add	r2,r1
    mov.l	@(28,r1),r2
    mov.l	@(8,r2),r5
    mov.l	@(32,r1),r6
    mov.l	.LFUN_0c1f8000_2c,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f8000_26:
    .short	0x0148
.LFUN_0c1f8000_28:
    .long	_DAT_0c303044
.LFUN_0c1f8000_2c:
    .long	FUN_0c1fd880
    .balign 32
    .size FUN_0c1f8000,.-FUN_0c1f8000
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8040,"ax",@progbits
    .align 5
    .global FUN_0c1f8040
    .type FUN_0c1f8040,@function
FUN_0c1f8040:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f8040_26,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_0c1f8040_28,r2
    add	r2,r1
    mov.l	@(28,r1),r2
    mov.l	@(8,r2),r5
    mov.l	@(32,r1),r6
    mov.l	.LFUN_0c1f8040_2c,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f8040_26:
    .short	0x0148
.LFUN_0c1f8040_28:
    .long	_DAT_0c303044
.LFUN_0c1f8040_2c:
    .long	FUN_0c1fd980
    .balign 32
    .size FUN_0c1f8040,.-FUN_0c1f8040
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8080,"ax",@progbits
    .align 5
    .global FUN_0c1f8080
    .type FUN_0c1f8080,@function
FUN_0c1f8080:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov.w	.LFUN_0c1f8080_62,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1f8080_64,r1
    mov	r2,r9
    add	r1,r9
    mov.l	@(28,r9),r1
    mov.l	@(16,r1),r10
    mov	#0,r8
    cmp/ge	r10,r8
    bt	.LFUN_0c1f8080_4c
    mov.l	.LFUN_0c1f8080_68,r12
.LFUN_0c1f8080_2a:
    mov.l	@(28,r9),r1
    mov.l	@(12,r1),r1
    mov	r8,r5
    add	r1,r5
    mov	r8,r6
    shll8	r6
    add	r6,r6
    mov.l	@(36,r9),r1
    add	r1,r6
    mov	r11,r4
    jsr	@r12
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f8080_4e
    add	#1,r8
    cmp/ge	r10,r8
    bf	.LFUN_0c1f8080_2a
.LFUN_0c1f8080_4c:
    mov	#0,r0
.LFUN_0c1f8080_4e:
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
.LFUN_0c1f8080_62:
    .short	0x0148
.LFUN_0c1f8080_64:
    .long	_DAT_0c303044
.LFUN_0c1f8080_68:
    .long	FUN_0c1fd880
    .balign 32
    .size FUN_0c1f8080,.-FUN_0c1f8080
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8100,"ax",@progbits
    .align 5
    .global FUN_0c1f8100
    .type FUN_0c1f8100,@function
FUN_0c1f8100:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov.w	.LFUN_0c1f8100_ae,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1f8100_b0,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(28,r10),r1
    mov.l	@(16,r1),r12
    mov	#0,r9
    cmp/ge	r12,r9
    bt	.LFUN_0c1f8100_96
    mov.l	.LFUN_0c1f8100_b4,r13
.LFUN_0c1f8100_2c:
    mov.l	@(28,r10),r1
    mov.l	@(12,r1),r1
    mov	r9,r5
    add	r1,r5
    mov	r9,r6
    shll8	r6
    add	r6,r6
    mov.l	@(36,r10),r1
    add	r1,r6
    mov	r11,r4
    mov.l	.LFUN_0c1f8100_b8,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.LFUN_0c1f8100_80
    mov.l	@(28,r10),r1
    mov.l	@(12,r1),r1
    mov	r9,r5
    add	r1,r5
    mov	r11,r4
    mov.l	.LFUN_0c1f8100_bc,r6
    jsr	@r13
    nop
    mov	r8,r0
    bra	.LFUN_0c1f8100_98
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
.LFUN_0c1f8100_80:
    mov.l	@(28,r10),r1
    mov.l	@(12,r1),r1
    mov	r9,r5
    add	r1,r5
    mov	r11,r4
    mov.l	.LFUN_0c1f8100_c0,r6
    jsr	@r13
    nop
    add	#1,r9
    cmp/ge	r12,r9
    bf	.LFUN_0c1f8100_2c
.LFUN_0c1f8100_96:
    mov	#0,r0
.LFUN_0c1f8100_98:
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
.LFUN_0c1f8100_ae:
    .short	0x0148
.LFUN_0c1f8100_b0:
    .long	_DAT_0c303044
.LFUN_0c1f8100_b4:
    .long	FUN_0c1f8560
.LFUN_0c1f8100_b8:
    .long	FUN_0c1fd980
.LFUN_0c1f8100_bc:
    .long	0x0000ffff
.LFUN_0c1f8100_c0:
    .long	0x0000fffa
    .balign 32
    .size FUN_0c1f8100,.-FUN_0c1f8100
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f81e0,"ax",@progbits
    .align 5
    .global FUN_0c1f81e0
    .type FUN_0c1f81e0,@function
FUN_0c1f81e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	r4,@r14
    mov.w	.LFUN_0c1f81e0_a0,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_0c1f81e0_a4,r2
    add	r2,r1
    mov.l	@(28,r1),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(4,r14)
    mov.l	@(32,r2),r1
    mov.l	@(4,r14),r12
    add	r1,r12
    add	#-1,r12
    mov.l	@(16,r2),r11
.LFUN_0c1f81e0_30:
    mov.l	@r14,r4
    mov.l	.LFUN_0c1f81e0_a8,r5
    mov.l	@(4,r14),r6
    mov	r12,r7
    mov.l	.LFUN_0c1f81e0_ac,r2
    jsr	@r2
    nop
    mov	r0,r10
    cmp/pz	r10
    bt	.LFUN_0c1f81e0_4a
    mov	#-1,r0
    bra	.LFUN_0c1f81e0_88
    nop
.LFUN_0c1f81e0_4a:
    mov	#0,r9
    mov.l	.LFUN_0c1f81e0_a8,r13
    bra	.LFUN_0c1f81e0_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f81e0_60:
    add	#1,r9
.LFUN_0c1f81e0_62:
    cmp/ge	r11,r9
    bt	.LFUN_0c1f81e0_7c
    mov	r10,r8
    sub	r9,r8
    mov.l	@r14,r4
    mov	r8,r5
    mov.l	.LFUN_0c1f81e0_b0,r1
    jsr	@r1
    nop
    cmp/eq	r13,r0
    bt	.LFUN_0c1f81e0_60
    mov	r8,r12
    add	#-1,r12
.LFUN_0c1f81e0_7c:
    cmp/eq	r11,r9
    bf	.LFUN_0c1f81e0_30
    mov	r10,r1
    sub	r11,r1
    mov	r1,r0
    add	#1,r0
.LFUN_0c1f81e0_88:
    add	#8,r14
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
.LFUN_0c1f81e0_a0:
    .short	0x0148
    nop
.LFUN_0c1f81e0_a4:
    .long	_DAT_0c303044
.LFUN_0c1f81e0_a8:
    .long	0x0000fffc
.LFUN_0c1f81e0_ac:
    .long	FUN_0c1f4fe0
.LFUN_0c1f81e0_b0:
    .long	FUN_0c1f85a0
    .balign 32
    .size FUN_0c1f81e0,.-FUN_0c1f81e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f82a0,"ax",@progbits
    .align 5
    .global FUN_0c1f82a0
    .type FUN_0c1f82a0,@function
FUN_0c1f82a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_0c1f82a0_c4,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_0c1f82a0_cc,r1
    mov	r2,r9
    add	r1,r9
    mov	#0,r8
    mov.l	.LFUN_0c1f82a0_d0,r13
    mov.w	.LFUN_0c1f82a0_c6,r12
.LFUN_0c1f82a0_26:
    mov	r10,r4
    jsr	@r13
    nop
    cmp/eq	r12,r0
    bt	.LFUN_0c1f82a0_40
    cmp/gt	r12,r0
    bt	.LFUN_0c1f82a0_a0
    mov.w	.LFUN_0c1f82a0_c8,r1
    cmp/eq	r1,r0
    bf	.LFUN_0c1f82a0_a0
    mov.w	.LFUN_0c1f82a0_c8,r0
    bra	.LFUN_0c1f82a0_ae
    nop
.LFUN_0c1f82a0_40:
    mov.l	.LFUN_0c1f82a0_d4,r1
    mov	r10,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f82a0_52
    mov.w	.LFUN_0c1f82a0_c6,r0
    bra	.LFUN_0c1f82a0_ae
    nop
.LFUN_0c1f82a0_52:
    mov.l	@(28,r9),r1
    mov.l	r0,@(12,r1)
    mov.l	.LFUN_0c1f82a0_d8,r1
    mov.l	@r1,r1
    extu.w	r0,r6
    mov.l	@(16,r1),r1
    mov.l	@(32,r9),r4
    mov	#70,r5
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r9),r1
    mov	r1,r2
    mov.l	@(16,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f82a0_8c
    mov.l	.LFUN_0c1f82a0_dc,r11
.LFUN_0c1f82a0_74:
    mov.l	@(12,r2),r1
    mov	r8,r5
    add	r1,r5
    mov	r10,r4
    mov.l	.LFUN_0c1f82a0_e0,r6
    jsr	@r11
    nop
    add	#1,r8
    mov.l	@(28,r9),r2
    mov.l	@(16,r2),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f82a0_74
.LFUN_0c1f82a0_8c:
    mov	#1,r8
    bra	.LFUN_0c1f82a0_26
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f82a0_a0:
    tst	r8,r8
    bt	.LFUN_0c1f82a0_ac
    mov.l	.LFUN_0c1f82a0_e4,r1
    mov	r10,r4
    jsr	@r1
    nop
.LFUN_0c1f82a0_ac:
    mov	#0,r0
.LFUN_0c1f82a0_ae:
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
.LFUN_0c1f82a0_c4:
    .short	0x0148
.LFUN_0c1f82a0_c6:
    .short	0xff40
.LFUN_0c1f82a0_c8:
    .short	0xff01
    nop
.LFUN_0c1f82a0_cc:
    .long	_DAT_0c303044
.LFUN_0c1f82a0_d0:
    .long	FUN_0c1f8100
.LFUN_0c1f82a0_d4:
    .long	FUN_0c1f81e0
.LFUN_0c1f82a0_d8:
    .long	_DAT_0c303a84
.LFUN_0c1f82a0_dc:
    .long	FUN_0c1f8560
.LFUN_0c1f82a0_e0:
    .long	0x0000fffa
.LFUN_0c1f82a0_e4:
    .long	FUN_0c1f8040
    .balign 32
    .size FUN_0c1f82a0,.-FUN_0c1f82a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f83a0,"ax",@progbits
    .align 5
    .global FUN_0c1f83a0
    .type FUN_0c1f83a0,@function
FUN_0c1f83a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    extu.w	r5,r10
    mov.w	.LFUN_0c1f83a0_5c,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f83a0_60,r1
    mov	r2,r9
    add	r1,r9
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    mov	r1,r8
    add	#-1,r8
    cmp/pz	r8
    bf	.LFUN_0c1f83a0_48
    mov.l	.LFUN_0c1f83a0_64,r11
.LFUN_0c1f83a0_2a:
    mov.l	@r11,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r9),r4
    jsr	@r1
    nop
    cmp/eq	r10,r0
    bf	.LFUN_0c1f83a0_42
    mov	r8,r0
    bra	.LFUN_0c1f83a0_4a
    nop
.LFUN_0c1f83a0_42:
    add	#-1,r8
    cmp/pz	r8
    bt	.LFUN_0c1f83a0_2a
.LFUN_0c1f83a0_48:
    mov	#-1,r0
.LFUN_0c1f83a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f83a0_5c:
    .short	0x0148
    nop
.LFUN_0c1f83a0_60:
    .long	_DAT_0c303044
.LFUN_0c1f83a0_64:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_0c1f83a0,.-FUN_0c1f83a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f84c0,"ax",@progbits
    .align 5
    .global FUN_0c1f84c0
    .type FUN_0c1f84c0,@function
FUN_0c1f84c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    extu.w	r5,r10
    mov.w	.LFUN_0c1f84c0_80,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1f84c0_84,r1
    mov	r2,r9
    add	r1,r9
    mov	#0,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f84c0_68
    mov.l	.LFUN_0c1f84c0_88,r13
    mov.w	.LFUN_0c1f84c0_82,r12
.LFUN_0c1f84c0_30:
    mov	r11,r4
    mov	r8,r5
    jsr	@r13
    nop
    mov	r0,r2
    mov.b	@r2,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_0c1f84c0_46
    cmp/eq	r12,r0
    bf	.LFUN_0c1f84c0_5e
.LFUN_0c1f84c0_46:
    mov.l	.LFUN_0c1f84c0_8c,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    mov	r2,r4
    mov	#2,r5
    jsr	@r1
    nop
    cmp/eq	r0,r10
    bf	.LFUN_0c1f84c0_5e
    mov	#-1,r0
    bra	.LFUN_0c1f84c0_6a
    nop
.LFUN_0c1f84c0_5e:
    add	#1,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f84c0_30
.LFUN_0c1f84c0_68:
    mov	r10,r0
.LFUN_0c1f84c0_6a:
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
.LFUN_0c1f84c0_80:
    .short	0x0148
.LFUN_0c1f84c0_82:
    .short	0x00cc
.LFUN_0c1f84c0_84:
    .long	_DAT_0c303044
.LFUN_0c1f84c0_88:
    .long	FUN_0c1f86e0
.LFUN_0c1f84c0_8c:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_0c1f84c0,.-FUN_0c1f84c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8560,"ax",@progbits
    .align 5
    .global FUN_0c1f8560
    .type FUN_0c1f8560,@function
FUN_0c1f8560:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    extu.w	r6,r6
    mov.w	.LFUN_0c1f8560_32,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f8560_34,r1
    add	r1,r2
    mov.l	@(28,r2),r1
    mov.l	@r1,r1
    cmp/gt	r1,r5
    bt	.LFUN_0c1f8560_28
    mov.l	.LFUN_0c1f8560_38,r1
    mov.l	@r1,r1
    add	r5,r5
    mov.l	@(16,r1),r1
    mov.l	@(36,r2),r4
    jsr	@r1
    nop
.LFUN_0c1f8560_28:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f8560_32:
    .short	0x0148
.LFUN_0c1f8560_34:
    .long	_DAT_0c303044
.LFUN_0c1f8560_38:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_0c1f8560,.-FUN_0c1f8560
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f85a0,"ax",@progbits
    .align 5
    .global FUN_0c1f85a0
    .type FUN_0c1f85a0,@function
FUN_0c1f85a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f85a0_28,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f85a0_2c,r1
    add	r1,r2
    mov.l	.LFUN_0c1f85a0_30,r1
    mov.l	@r1,r1
    add	r5,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r2),r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f85a0_28:
    .short	0x0148
    nop
.LFUN_0c1f85a0_2c:
    .long	_DAT_0c303044
.LFUN_0c1f85a0_30:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_0c1f85a0,.-FUN_0c1f85a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f85e0,"ax",@progbits
    .align 5
    .global FUN_0c1f85e0
    .type FUN_0c1f85e0,@function
FUN_0c1f85e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.w	.LFUN_0c1f85e0_e0,r1
    mul.l	r1,r8
    sts	macl,r2
    mov.l	.LFUN_0c1f85e0_e4,r1
    mov	r2,r9
    add	r1,r9
    mov.l	.LFUN_0c1f85e0_e8,r2
    mov	r8,r0
    shll2	r0
    mov	#0,r1
    mov.l	r1,@(r0,r2)
    mov	r9,r1
    add	#10,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_0c1f85e0_36
    mov.l	.LFUN_0c1f85e0_ec,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f85e0_d2
.LFUN_0c1f85e0_36:
    mov.l	.LFUN_0c1f85e0_f0,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f85e0_d0
    mov	r9,r1
    add	#11,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_0c1f85e0_80
    mov.l	.LFUN_0c1f85e0_f4,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f85e0_80
    mov.l	.LFUN_0c1f85e0_f8,r1
    cmp/eq	r1,r0
    bf	.LFUN_0c1f85e0_d2
    mov.l	.LFUN_0c1f85e0_e8,r2
    mov	r8,r0
    shll2	r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    bra	.LFUN_0c1f85e0_d0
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
.LFUN_0c1f85e0_80:
    mov	r9,r1
    add	#12,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_0c1f85e0_c0
    mov.l	.LFUN_0c1f85e0_fc,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f85e0_c0
    mov.l	.LFUN_0c1f85e0_f8,r1
    cmp/eq	r1,r0
    bf	.LFUN_0c1f85e0_d2
    mov.l	.LFUN_0c1f85e0_e8,r2
    mov	r8,r0
    shll2	r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    bra	.LFUN_0c1f85e0_d0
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
.LFUN_0c1f85e0_c0:
    mov	r9,r1
    add	#10,r1
    mov	#1,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
.LFUN_0c1f85e0_d0:
    mov	#0,r0
.LFUN_0c1f85e0_d2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f85e0_e0:
    .short	0x0148
    nop
.LFUN_0c1f85e0_e4:
    .long	_DAT_0c303044
.LFUN_0c1f85e0_e8:
    .long	_DAT_0c303a88
.LFUN_0c1f85e0_ec:
    .long	FUN_0c1f8000
.LFUN_0c1f85e0_f0:
    .long	FUN_0c1f72a0
.LFUN_0c1f85e0_f4:
    .long	FUN_0c1f8080
.LFUN_0c1f85e0_f8:
    .long	0xffff0000
.LFUN_0c1f85e0_fc:
    .long	FUN_0c1f7960
    .size FUN_0c1f85e0,.-FUN_0c1f85e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f86e0,"ax",@progbits
    .align 5
    .global FUN_0c1f86e0
    .type FUN_0c1f86e0,@function
FUN_0c1f86e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f86e0_22,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f86e0_24,r1
    add	r1,r2
    mov	#32,r1
    mul.l	r1,r5
    sts	macl,r3
    mov.l	@(40,r2),r1
    mov	r3,r0
    add	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f86e0_22:
    .short	0x0148
.LFUN_0c1f86e0_24:
    .long	_DAT_0c303044
    .balign 32
    .size FUN_0c1f86e0,.-FUN_0c1f86e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8720,"ax",@progbits
    .align 5
    .global FUN_0c1f8720
    .type FUN_0c1f8720,@function
FUN_0c1f8720:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f8720_20,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f8720_24,r3
    mov	#-4,r1
    mov	r5,r0
    shad	r1,r0
    add	r3,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f8720_20:
    .short	0x0148
    nop
.LFUN_0c1f8720_24:
    .long	_DAT_0c30308c
    .balign 32
    .size FUN_0c1f8720,.-FUN_0c1f8720
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8800,"ax",@progbits
    .align 5
    .global FUN_0c1f8800
    .type FUN_0c1f8800,@function
FUN_0c1f8800:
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
    mov	r4,r10
    mov.w	.LFUN_0c1f8800_c0,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_0c1f8800_c8,r1
    mov	r2,r12
    add	r1,r12
    mov.l	.LFUN_0c1f8800_cc,r1
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f8800_34
    mov.w	.LFUN_0c1f8800_c2,r0
    bra	.LFUN_0c1f8800_a8
    nop
.LFUN_0c1f8800_34:
    mov.l	.LFUN_0c1f8800_d0,r1
    mov	r10,r4
    mov	r0,r5
    jsr	@r1
    nop
    mov.l	@(12,r14),r8
    mov.l	@(28,r12),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f8800_4e
.LFUN_0c1f8800_48:
    mov.w	.LFUN_0c1f8800_c4,r0
    bra	.LFUN_0c1f8800_a8
    nop
.LFUN_0c1f8800_4e:
    mov	#0,r9
    mov.l	@(40,r14),r1
    cmp/ge	r1,r9
    bt	.LFUN_0c1f8800_a6
    mov.l	.LFUN_0c1f8800_d4,r13
    mov.l	.LFUN_0c1f8800_d8,r11
.LFUN_0c1f8800_5a:
    mov	r10,r4
    mov	r8,r5
    jsr	@r13
    nop
    mov.l	@(40,r14),r1
    add	#-1,r1
    cmp/eq	r1,r9
    bf	.LFUN_0c1f8800_80
    cmp/eq	r11,r0
    bt	.LFUN_0c1f8800_9c
    bra	.LFUN_0c1f8800_48
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f8800_80:
    cmp/eq	r8,r0
    bt	.LFUN_0c1f8800_48
    cmp/eq	r11,r0
    bt	.LFUN_0c1f8800_48
    mov.l	.LFUN_0c1f8800_dc,r1
    cmp/eq	r1,r0
    bt	.LFUN_0c1f8800_48
    add	#3,r1
    cmp/eq	r1,r0
    bt	.LFUN_0c1f8800_48
    mov.l	@(28,r12),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r0
    bt	.LFUN_0c1f8800_48
.LFUN_0c1f8800_9c:
    mov	r0,r8
    add	#1,r9
    mov.l	@(40,r14),r1
    cmp/ge	r1,r9
    bf	.LFUN_0c1f8800_5a
.LFUN_0c1f8800_a6:
    mov	#0,r0
.LFUN_0c1f8800_a8:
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
.LFUN_0c1f8800_c0:
    .short	0x0148
.LFUN_0c1f8800_c2:
    .short	0xff05
.LFUN_0c1f8800_c4:
    .short	0xff41
    nop
.LFUN_0c1f8800_c8:
    .long	_DAT_0c303044
.LFUN_0c1f8800_cc:
    .long	FUN_0c1f7e80
.LFUN_0c1f8800_d0:
    .long	FUN_0c1f86e0
.LFUN_0c1f8800_d4:
    .long	FUN_0c1f85a0
.LFUN_0c1f8800_d8:
    .long	0x0000fffa
.LFUN_0c1f8800_dc:
    .long	0x0000fffc
    .size FUN_0c1f8800,.-FUN_0c1f8800
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8c20,"ax",@progbits
    .align 5
    .global FUN_0c1f8c20
    .type FUN_0c1f8c20,@function
FUN_0c1f8c20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_0c1f8c20_7c,r2
    mul.l	r2,r10
    sts	macl,r1
    mov.l	.LFUN_0c1f8c20_80,r3
    mov	r1,r11
    add	r3,r11
    mov	r5,r9
    sts	macl,r2
    add	r3,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f8c20_84,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f8c20_64
    mov.l	.LFUN_0c1f8c20_88,r13
    mov.w	.LFUN_0c1f8c20_7e,r12
.LFUN_0c1f8c20_48:
    mov	r10,r4
    mov	r8,r5
    mov	r9,r6
    jsr	@r13
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f8c20_66
    add	r12,r9
    add	#1,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f8c20_48
.LFUN_0c1f8c20_64:
    mov	#0,r0
.LFUN_0c1f8c20_66:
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
.LFUN_0c1f8c20_7c:
    .short	0x0148
.LFUN_0c1f8c20_7e:
    .short	0x0200
.LFUN_0c1f8c20_80:
    .long	_DAT_0c303044
.LFUN_0c1f8c20_84:
    .long	_DAT_0c25a774
.LFUN_0c1f8c20_88:
    .long	FUN_0c1fd880
    .balign 32
    .size FUN_0c1f8c20,.-FUN_0c1f8c20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8cc0,"ax",@progbits
    .align 5
    .global FUN_0c1f8cc0
    .type FUN_0c1f8cc0,@function
FUN_0c1f8cc0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_0c1f8cc0_7c,r2
    mul.l	r2,r10
    sts	macl,r1
    mov.l	.LFUN_0c1f8cc0_80,r3
    mov	r1,r11
    add	r3,r11
    mov	r5,r9
    sts	macl,r2
    add	r3,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f8cc0_84,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f8cc0_64
    mov.l	.LFUN_0c1f8cc0_88,r13
    mov.w	.LFUN_0c1f8cc0_7e,r12
.LFUN_0c1f8cc0_48:
    mov	r10,r4
    mov	r8,r5
    mov	r9,r6
    jsr	@r13
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f8cc0_66
    add	r12,r9
    add	#1,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f8cc0_48
.LFUN_0c1f8cc0_64:
    mov	#0,r0
.LFUN_0c1f8cc0_66:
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
.LFUN_0c1f8cc0_7c:
    .short	0x0148
.LFUN_0c1f8cc0_7e:
    .short	0x0200
.LFUN_0c1f8cc0_80:
    .long	_DAT_0c303044
.LFUN_0c1f8cc0_84:
    .long	_DAT_0c25a778
.LFUN_0c1f8cc0_88:
    .long	FUN_0c1fd980
    .balign 32
    .size FUN_0c1f8cc0,.-FUN_0c1f8cc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8d60,"ax",@progbits
    .align 5
    .global FUN_0c1f8d60
    .type FUN_0c1f8d60,@function
FUN_0c1f8d60:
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
    mov	r5,r8
    mov	r6,r10
    mov	r7,r11
    tst	r11,r11
    bf	.LFUN_0c1f8d60_2c
    mov.l	.LFUN_0c1f8d60_98,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f8d60_7c
    mov	r0,r11
.LFUN_0c1f8d60_2c:
    mov	r14,r6
    mov.l	.LFUN_0c1f8d60_9c,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f8d60_7c
    mov.w	.LFUN_0c1f8d60_94,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f8d60_a0,r2
    add	r2,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	r11,@(52,r1)
    mov	#0,r9
    cmp/hs	r11,r9
    bt	.LFUN_0c1f8d60_6e
    mov.l	.LFUN_0c1f8d60_a4,r13
    mov.w	.LFUN_0c1f8d60_96,r12
.LFUN_0c1f8d60_58:
    mov.l	@r14,r4
    mov	r10,r5
    jsr	@r13
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f8d60_70
    add	r12,r10
    add	#1,r9
    cmp/hs	r11,r9
    bf	.LFUN_0c1f8d60_58
.LFUN_0c1f8d60_6e:
    mov	#0,r8
.LFUN_0c1f8d60_70:
    mov.l	.LFUN_0c1f8d60_a8,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r8,r0
.LFUN_0c1f8d60_7c:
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
.LFUN_0c1f8d60_94:
    .short	0x0148
.LFUN_0c1f8d60_96:
    .short	0x0200
.LFUN_0c1f8d60_98:
    .long	FUN_0c1f70e0
.LFUN_0c1f8d60_9c:
    .long	FUN_0c1f54a0
.LFUN_0c1f8d60_a0:
    .long	_DAT_0c303044
.LFUN_0c1f8d60_a4:
    .long	FUN_0c1f60a0
.LFUN_0c1f8d60_a8:
    .long	FUN_0c1f5a80
    .balign 32
    .size FUN_0c1f8d60,.-FUN_0c1f8d60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8e20,"ax",@progbits
    .align 5
    .global FUN_0c1f8e20
    .type FUN_0c1f8e20,@function
FUN_0c1f8e20:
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
    mov	r7,r11
    mov.l	@(40,r14),r12
    mov.l	.LFUN_0c1f8e20_108,r1
    mov	#0,r5
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_0c1f8e20_10c,r1
    mov	r9,r4
    mov	r10,r5
    jsr	@r1
    nop
    cmp/pl	r0
    bf	.LFUN_0c1f8e20_38
    add	r0,r8
.LFUN_0c1f8e20_38:
    cmp/pz	r8
    bf	.LFUN_0c1f8e20_e6
    cmp/hs	r11,r8
    bt	.LFUN_0c1f8e20_46
    mov.w	.LFUN_0c1f8e20_100,r0
    bra	.LFUN_0c1f8e20_e8
    nop
.LFUN_0c1f8e20_46:
    cmp/pz	r12
    bt	.LFUN_0c1f8e20_80
    add	#-8,r15
    mov.l	@(36,r14),r1
    mov.l	r1,@r15
    mov.l	r12,@(4,r15)
    mov.l	.LFUN_0c1f8e20_110,r1
    mov	r9,r4
    mov	r10,r5
    mov	r13,r6
    mov	r11,r7
    jsr	@r1
    nop
    bra	.LFUN_0c1f8e20_e8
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
.LFUN_0c1f8e20_80:
    mov	r14,r7
    mov.l	.LFUN_0c1f8e20_114,r1
    mov	r9,r4
    mov	r10,r5
    mov.l	@(36,r14),r6
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f8e20_e8
    mov.l	@r14,r1
    add	#1,r1
    mov.b	r12,@r1
    mov	r13,r10
    mov.w	.LFUN_0c1f8e20_102,r1
    mul.l	r1,r9
    sts	macl,r2
    mov.l	.LFUN_0c1f8e20_118,r1
    add	r1,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f8e20_11c,r1
    mov.l	@(r0,r1),r1
    add	r11,r1
    mov.l	r1,@(52,r2)
    mov	#0,r9
    cmp/hs	r11,r9
    bt	.LFUN_0c1f8e20_da
    mov.l	.LFUN_0c1f8e20_120,r13
    mov.w	.LFUN_0c1f8e20_104,r12
.LFUN_0c1f8e20_c4:
    mov.l	@r14,r4
    mov	r10,r5
    jsr	@r13
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f8e20_dc
    add	r12,r10
    add	#1,r9
    cmp/hs	r11,r9
    bf	.LFUN_0c1f8e20_c4
.LFUN_0c1f8e20_da:
    mov	#0,r8
.LFUN_0c1f8e20_dc:
    mov.l	.LFUN_0c1f8e20_124,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
.LFUN_0c1f8e20_e6:
    mov	r8,r0
.LFUN_0c1f8e20_e8:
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
.LFUN_0c1f8e20_100:
    .short	0xff04
.LFUN_0c1f8e20_102:
    .short	0x0148
.LFUN_0c1f8e20_104:
    .short	0x0200
    nop
.LFUN_0c1f8e20_108:
    .long	FUN_0c1f5240
.LFUN_0c1f8e20_10c:
    .long	FUN_0c1f70e0
.LFUN_0c1f8e20_110:
    .long	FUN_0c1f8f60
.LFUN_0c1f8e20_114:
    .long	FUN_0c1f5800
.LFUN_0c1f8e20_118:
    .long	_DAT_0c303044
.LFUN_0c1f8e20_11c:
    .long	_DAT_0c25a768
.LFUN_0c1f8e20_120:
    .long	FUN_0c1f5d60
.LFUN_0c1f8e20_124:
    .long	FUN_0c1f5a80
    .balign 32
    .size FUN_0c1f8e20,.-FUN_0c1f8e20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f8f60,"ax",@progbits
    .align 5
    .global FUN_0c1f8f60
    .type FUN_0c1f8f60,@function
FUN_0c1f8f60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r15,r14
    mov	r4,r11
    mov.l	r5,@(4,r14)
    mov.l	r6,@(8,r14)
    mov	r7,r12
    mov.l	@(44,r14),r6
    mov	r14,r7
    mov.l	.LFUN_0c1f8f60_12c,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f8f60_10a
    mov.l	@r14,r1
    add	#1,r1
    mov.l	@(48,r14),r2
    mov.b	r2,@r1
    mov.l	@(8,r14),r10
    mov.w	.LFUN_0c1f8f60_122,r1
    mul.l	r1,r11
    sts	macl,r7
    mov.l	.LFUN_0c1f8f60_130,r1
    add	r1,r7
    mov	#1,r1
    mov.l	r1,@(48,r7)
    mov	r12,r2
    add	r12,r2
    mov.l	@(4,r7),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f8f60_134,r1
    mov.l	@(r0,r1),r1
    add	r1,r2
    mov.l	r2,@(52,r7)
    mov	#0,r9
    cmp/hs	r12,r9
    bt	.LFUN_0c1f8f60_78
    mov.w	.LFUN_0c1f8f60_124,r13
.LFUN_0c1f8f60_60:
    mov.l	@r14,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f8f60_138,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f8f60_fe
    add	r13,r10
    add	#1,r9
    cmp/hs	r12,r9
    bf	.LFUN_0c1f8f60_60
.LFUN_0c1f8f60_78:
    mov.l	.LFUN_0c1f8f60_13c,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r14,r6
    mov.l	.LFUN_0c1f8f60_140,r1
    mov	r11,r4
    mov.l	@(4,r14),r5
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.LFUN_0c1f8f60_c0
    bra	.LFUN_0c1f8f60_10a
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f8f60_a0:
    mov.w	.LFUN_0c1f8f60_126,r8
    bra	.LFUN_0c1f8f60_fe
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
.LFUN_0c1f8f60_c0:
    mov.l	@(8,r14),r10
    mov	#0,r9
    cmp/hs	r12,r9
    bt	.LFUN_0c1f8f60_fc
    mov.w	.LFUN_0c1f8f60_128,r1
    mul.l	r1,r11
    sts	macl,r11
    mov.l	.LFUN_0c1f8f60_144,r13
.LFUN_0c1f8f60_d0:
    mov.l	@r14,r4
    mov	r11,r5
    add	r13,r5
    mov.l	.LFUN_0c1f8f60_148,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f8f60_fe
    mov	r11,r4
    add	r13,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f8f60_14c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f8f60_a0
    mov.w	.LFUN_0c1f8f60_124,r1
    add	r1,r10
    add	#1,r9
    cmp/hs	r12,r9
    bf	.LFUN_0c1f8f60_d0
.LFUN_0c1f8f60_fc:
    mov	#0,r8
.LFUN_0c1f8f60_fe:
    mov.l	.LFUN_0c1f8f60_13c,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r8,r0
.LFUN_0c1f8f60_10a:
    add	#12,r14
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
.LFUN_0c1f8f60_122:
    .short	0x0148
.LFUN_0c1f8f60_124:
    .short	0x0200
.LFUN_0c1f8f60_126:
    .short	0xff10
.LFUN_0c1f8f60_128:
    .short	0x0800
    nop
.LFUN_0c1f8f60_12c:
    .long	FUN_0c1f5800
.LFUN_0c1f8f60_130:
    .long	_DAT_0c303044
.LFUN_0c1f8f60_134:
    .long	_DAT_0c25a768
.LFUN_0c1f8f60_138:
    .long	FUN_0c1f5d60
.LFUN_0c1f8f60_13c:
    .long	FUN_0c1f5a80
.LFUN_0c1f8f60_140:
    .long	FUN_0c1f54a0
.LFUN_0c1f8f60_144:
    .long	_DAT_0c2ff030
.LFUN_0c1f8f60_148:
    .long	FUN_0c1f60a0
.LFUN_0c1f8f60_14c:
    .long	FUN_8c207680
    .balign 32
    .size FUN_0c1f8f60,.-FUN_0c1f8f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f91e0,"ax",@progbits
    .align 5
    .global FUN_0c1f91e0
    .type FUN_0c1f91e0,@function
FUN_0c1f91e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r15,r14
    mov	r4,r11
    mov.l	r5,@(4,r14)
    mov.l	r6,@(8,r14)
    mov	r7,r12
    mov.l	@(44,r14),r6
    mov	r14,r7
    mov.l	.LFUN_0c1f91e0_12c,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f91e0_10a
    mov.l	@r14,r1
    add	#1,r1
    mov.l	@(48,r14),r2
    mov.b	r2,@r1
    mov.l	@(8,r14),r10
    mov.w	.LFUN_0c1f91e0_122,r1
    mul.l	r1,r11
    sts	macl,r7
    mov.l	.LFUN_0c1f91e0_130,r1
    add	r1,r7
    mov	#1,r1
    mov.l	r1,@(48,r7)
    mov	r12,r2
    add	r12,r2
    mov.l	@(4,r7),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f91e0_134,r1
    mov.l	@(r0,r1),r1
    add	r1,r2
    mov.l	r2,@(52,r7)
    mov	#0,r9
    cmp/hs	r12,r9
    bt	.LFUN_0c1f91e0_78
    mov.w	.LFUN_0c1f91e0_124,r13
.LFUN_0c1f91e0_60:
    mov.l	@r14,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f91e0_138,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f91e0_fe
    add	r13,r10
    add	#1,r9
    cmp/hs	r12,r9
    bf	.LFUN_0c1f91e0_60
.LFUN_0c1f91e0_78:
    mov.l	.LFUN_0c1f91e0_13c,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r14,r6
    mov.l	.LFUN_0c1f91e0_140,r1
    mov	r11,r4
    mov.l	@(4,r14),r5
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.LFUN_0c1f91e0_c0
    bra	.LFUN_0c1f91e0_10a
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f91e0_a0:
    mov.w	.LFUN_0c1f91e0_126,r8
    bra	.LFUN_0c1f91e0_fe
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
.LFUN_0c1f91e0_c0:
    mov.l	@(8,r14),r10
    mov	#0,r9
    cmp/hs	r12,r9
    bt	.LFUN_0c1f91e0_fc
    mov.w	.LFUN_0c1f91e0_128,r1
    mul.l	r1,r11
    sts	macl,r11
    mov.l	.LFUN_0c1f91e0_144,r13
.LFUN_0c1f91e0_d0:
    mov.l	@r14,r4
    mov	r11,r5
    add	r13,r5
    mov.l	.LFUN_0c1f91e0_148,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f91e0_fe
    mov	r11,r4
    add	r13,r4
    mov	r10,r5
    mov.l	.LFUN_0c1f91e0_14c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f91e0_a0
    mov.w	.LFUN_0c1f91e0_124,r1
    add	r1,r10
    add	#1,r9
    cmp/hs	r12,r9
    bf	.LFUN_0c1f91e0_d0
.LFUN_0c1f91e0_fc:
    mov	#0,r8
.LFUN_0c1f91e0_fe:
    mov.l	.LFUN_0c1f91e0_13c,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r8,r0
.LFUN_0c1f91e0_10a:
    add	#12,r14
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
.LFUN_0c1f91e0_122:
    .short	0x0148
.LFUN_0c1f91e0_124:
    .short	0x0200
.LFUN_0c1f91e0_126:
    .short	0xff10
.LFUN_0c1f91e0_128:
    .short	0x0800
    nop
.LFUN_0c1f91e0_12c:
    .long	FUN_0c1f5620
.LFUN_0c1f91e0_130:
    .long	_DAT_0c303044
.LFUN_0c1f91e0_134:
    .long	_DAT_0c25a768
.LFUN_0c1f91e0_138:
    .long	FUN_0c1f5ec0
.LFUN_0c1f91e0_13c:
    .long	FUN_0c1f5a80
.LFUN_0c1f91e0_140:
    .long	FUN_0c1f54a0
.LFUN_0c1f91e0_144:
    .long	_DAT_0c2ff030
.LFUN_0c1f91e0_148:
    .long	FUN_0c1f60a0
.LFUN_0c1f91e0_14c:
    .long	FUN_8c207680
    .balign 32
    .size FUN_0c1f91e0,.-FUN_0c1f91e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f90c0,"ax",@progbits
    .align 5
    .global FUN_0c1f90c0
    .type FUN_0c1f90c0,@function
FUN_0c1f90c0:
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
    mov	r5,r8
    mov	r6,r12
    mov	r7,r11
    mov.l	@(36,r14),r13
    mov.l	@(40,r14),r10
    mov.l	.LFUN_0c1f90c0_e8,r1
    mov	#1,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f90c0_c8
    cmp/hs	r11,r0
    bt	.LFUN_0c1f90c0_36
    mov.w	.LFUN_0c1f90c0_e0,r0
    bra	.LFUN_0c1f90c0_c8
    nop
.LFUN_0c1f90c0_36:
    cmp/pz	r10
    bt	.LFUN_0c1f90c0_60
    add	#-8,r15
    mov.l	r13,@r15
    mov.l	r10,@(4,r15)
    mov.l	.LFUN_0c1f90c0_ec,r1
    mov	r9,r4
    mov	r8,r5
    mov	r12,r6
    mov	r11,r7
    jsr	@r1
    nop
    bra	.LFUN_0c1f90c0_c8
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f90c0_60:
    mov	r14,r7
    mov.l	.LFUN_0c1f90c0_f0,r1
    mov	r9,r4
    mov	r8,r5
    mov	r13,r6
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f90c0_c8
    mov.l	@r14,r1
    add	#1,r1
    mov.b	r10,@r1
    mov	r12,r10
    mov.w	.LFUN_0c1f90c0_e2,r1
    mul.l	r1,r9
    sts	macl,r2
    mov.l	.LFUN_0c1f90c0_f4,r1
    add	r1,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f90c0_f8,r1
    mov.l	@(r0,r1),r1
    add	r11,r1
    mov.l	r1,@(52,r2)
    mov	#0,r9
    cmp/hs	r11,r9
    bt	.LFUN_0c1f90c0_ba
    mov.l	.LFUN_0c1f90c0_fc,r13
    mov.w	.LFUN_0c1f90c0_e4,r12
.LFUN_0c1f90c0_a4:
    mov.l	@r14,r4
    mov	r10,r5
    jsr	@r13
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f90c0_bc
    add	r12,r10
    add	#1,r9
    cmp/hs	r11,r9
    bf	.LFUN_0c1f90c0_a4
.LFUN_0c1f90c0_ba:
    mov	#0,r8
.LFUN_0c1f90c0_bc:
    mov.l	.LFUN_0c1f90c0_100,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r8,r0
.LFUN_0c1f90c0_c8:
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
.LFUN_0c1f90c0_e0:
    .short	0xff04
.LFUN_0c1f90c0_e2:
    .short	0x0148
.LFUN_0c1f90c0_e4:
    .short	0x0200
    nop
.LFUN_0c1f90c0_e8:
    .long	FUN_0c1f5240
.LFUN_0c1f90c0_ec:
    .long	FUN_0c1f91e0
.LFUN_0c1f90c0_f0:
    .long	FUN_0c1f5620
.LFUN_0c1f90c0_f4:
    .long	_DAT_0c303044
.LFUN_0c1f90c0_f8:
    .long	_DAT_0c25a768
.LFUN_0c1f90c0_fc:
    .long	FUN_0c1f5ec0
.LFUN_0c1f90c0_100:
    .long	FUN_0c1f5a80
    .balign 32
    .size FUN_0c1f90c0,.-FUN_0c1f90c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f93e0,"ax",@progbits
    .align 5
    .global FUN_0c1f93e0
    .type FUN_0c1f93e0,@function
FUN_0c1f93e0:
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
    mov	r5,r8
    mov	r6,r10
    mov	r7,r12
    mov.l	@(36,r14),r11
    tst	r11,r11
    bf	.LFUN_0c1f93e0_30
    mov.l	.LFUN_0c1f93e0_a8,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f93e0_8c
    mov	r0,r11
    sub	r12,r11
.LFUN_0c1f93e0_30:
    mov	r14,r6
    mov.l	.LFUN_0c1f93e0_ac,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f93e0_8c
    mov.w	.LFUN_0c1f93e0_a4,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f93e0_b0,r2
    add	r2,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	r11,@(52,r1)
    mov.l	.LFUN_0c1f93e0_b4,r1
    mov.l	@r14,r4
    mov	r12,r5
    mov	#0,r6
    jsr	@r1
    nop
    mov	#0,r9
    cmp/hs	r11,r9
    bt	.LFUN_0c1f93e0_7e
    mov.l	.LFUN_0c1f93e0_b8,r13
    mov.w	.LFUN_0c1f93e0_a6,r12
.LFUN_0c1f93e0_68:
    mov.l	@r14,r4
    mov	r10,r5
    jsr	@r13
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f93e0_80
    add	r12,r10
    add	#1,r9
    cmp/hs	r11,r9
    bf	.LFUN_0c1f93e0_68
.LFUN_0c1f93e0_7e:
    mov	#0,r8
.LFUN_0c1f93e0_80:
    mov.l	.LFUN_0c1f93e0_bc,r1
    mov.l	@r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r8,r0
.LFUN_0c1f93e0_8c:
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
.LFUN_0c1f93e0_a4:
    .short	0x0148
.LFUN_0c1f93e0_a6:
    .short	0x0200
.LFUN_0c1f93e0_a8:
    .long	FUN_0c1f70e0
.LFUN_0c1f93e0_ac:
    .long	FUN_0c1f54a0
.LFUN_0c1f93e0_b0:
    .long	_DAT_0c303044
.LFUN_0c1f93e0_b4:
    .long	FUN_8c2036e0
.LFUN_0c1f93e0_b8:
    .long	FUN_0c1f60a0
.LFUN_0c1f93e0_bc:
    .long	FUN_0c1f5a80
    .size FUN_0c1f93e0,.-FUN_0c1f93e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f94a0,"ax",@progbits
    .align 5
    .global FUN_0c1f94a0
    .type FUN_0c1f94a0,@function
FUN_0c1f94a0:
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
    mov	r4,r10
    mov	r5,r13
    mov	r6,r8
    mov.l	.LFUN_0c1f94a0_88,r1
    mov	r14,r6
    jsr	@r1
    nop
    mov	r0,r11
    cmp/pz	r11
    bt	.LFUN_0c1f94a0_2e
    mov.w	.LFUN_0c1f94a0_84,r0
    bra	.LFUN_0c1f94a0_6c
    nop
.LFUN_0c1f94a0_2e:
    mov.l	.LFUN_0c1f94a0_8c,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov.l	@(12,r14),r0
    mov.w	r0,@r8
    add	#2,r8
    mov	#0,r9
    mov.l	@(40,r14),r1
    cmp/ge	r1,r9
    bt	.LFUN_0c1f94a0_5c
    mov.l	.LFUN_0c1f94a0_90,r12
.LFUN_0c1f94a0_48:
    mov	r10,r4
    mov	r0,r5
    jsr	@r12
    nop
    mov.w	r0,@r8
    add	#2,r8
    add	#1,r9
    mov.l	@(40,r14),r1
    cmp/ge	r1,r9
    bf	.LFUN_0c1f94a0_48
.LFUN_0c1f94a0_5c:
    mov.l	.LFUN_0c1f94a0_94,r1
    mov	r10,r4
    mov	r13,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f94a0_6c
    mov	r11,r0
.LFUN_0c1f94a0_6c:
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
.LFUN_0c1f94a0_84:
    .short	0xff05
    nop
.LFUN_0c1f94a0_88:
    .long	FUN_0c1f7e80
.LFUN_0c1f94a0_8c:
    .long	FUN_0c1f86e0
.LFUN_0c1f94a0_90:
    .long	FUN_0c1f85a0
.LFUN_0c1f94a0_94:
    .long	FUN_0c1f8800
    .balign 32
    .size FUN_0c1f94a0,.-FUN_0c1f94a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f9540,"ax",@progbits
    .align 5
    .global FUN_0c1f9540
    .type FUN_0c1f9540,@function
FUN_0c1f9540:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-20,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r8
    mov	r7,r11
    mov.l	@(52,r14),r13
    mov.w	.LFUN_0c1f9540_c4,r1
    mov.l	.LFUN_0c1f9540_cc,r2
    mov	r6,r9
    mul.l	r1,r10
    sts	macl,r1
    add	r2,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	r13,@(52,r1)
    mov.l	.LFUN_0c1f9540_d0,r1
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f9540_ac
    mov	r14,r1
    add	#6,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#1,r0
    bt	.LFUN_0c1f9540_4c
    mov.w	.LFUN_0c1f9540_c6,r0
    bra	.LFUN_0c1f9540_ac
    nop
.LFUN_0c1f9540_4c:
    mov	r14,r1
    add	#4,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    cmp/hs	r1,r11
    bt	.LFUN_0c1f9540_74
    mov	r14,r1
    add	#4,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    cmp/hi	r1,r13
    bt	.LFUN_0c1f9540_74
    mov	r11,r2
    add	r13,r2
    mov	r14,r1
    add	#4,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    cmp/hi	r1,r2
    bf	.LFUN_0c1f9540_7a
.LFUN_0c1f9540_74:
    mov.w	.LFUN_0c1f9540_c8,r0
    bra	.LFUN_0c1f9540_ac
    nop
.LFUN_0c1f9540_7a:
    mov.l	.LFUN_0c1f9540_d4,r1
    mov	r10,r4
    mov	r8,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f9540_ac
    mov	#0,r8
    cmp/hs	r13,r8
    bt	.LFUN_0c1f9540_aa
    mov.w	.LFUN_0c1f9540_ca,r12
.LFUN_0c1f9540_90:
    mov	r11,r5
    add	r8,r5
    mov	r10,r4
    mov	r9,r6
    mov.l	.LFUN_0c1f9540_d8,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f9540_ac
    add	r12,r9
    add	#1,r8
    cmp/hs	r13,r8
    bf	.LFUN_0c1f9540_90
.LFUN_0c1f9540_aa:
    mov	#0,r0
.LFUN_0c1f9540_ac:
    add	#20,r14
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
.LFUN_0c1f9540_c4:
    .short	0x0148
.LFUN_0c1f9540_c6:
    .short	0xff0b
.LFUN_0c1f9540_c8:
    .short	0xff00
.LFUN_0c1f9540_ca:
    .short	0x0200
.LFUN_0c1f9540_cc:
    .long	_DAT_0c303044
.LFUN_0c1f9540_d0:
    .long	FUN_0c1f49a0
.LFUN_0c1f9540_d4:
    .long	FUN_0c1f8800
.LFUN_0c1f9540_d8:
    .long	FUN_0c1fd980
    .balign 32, 0
    .size FUN_0c1f9540,.-FUN_0c1f9540
#endif

#endif
