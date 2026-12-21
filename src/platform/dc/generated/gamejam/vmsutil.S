#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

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
    .section .text.FUN_0c1f87e0,"ax",@progbits
    .align 5
    .global FUN_0c1f87e0
    .type FUN_0c1f87e0,@function
FUN_0c1f87e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c1f87e0,.-FUN_0c1f87e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c206f60,"ax",@progbits
    .align 5
    .global FUN_0c206f60
    .type FUN_0c206f60,@function
FUN_0c206f60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c206f60,.-FUN_0c206f60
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

#endif
