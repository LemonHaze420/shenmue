#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1ef5c0,"ax",@progbits
    .align 5
    .global FUN_8c1ef5c0
    .type FUN_8c1ef5c0,@function
FUN_8c1ef5c0:
    mov.l	r14,@-r15
    mov	r15,r14
    bra	.LFUN_8c1ef5c0_28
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
.LFUN_8c1ef5c0_20:
    mov.b	@r4+,r2
    mov.b	@r5+,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c1ef5c0_3a
.LFUN_8c1ef5c0_28:
    mov.b	@r4,r1
    tst	r1,r1
    bf	.LFUN_8c1ef5c0_20
    mov.b	@r5,r1
    tst	r1,r1
    bf	.LFUN_8c1ef5c0_3a
    mov	#1,r0
    bra	.LFUN_8c1ef5c0_3c
    nop
.LFUN_8c1ef5c0_3a:
    mov	#0,r0
.LFUN_8c1ef5c0_3c:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1ef5c0,.-FUN_8c1ef5c0

    .section .text.FUN_8c1ef620,"ax",@progbits
    .align 5
    .global FUN_8c1ef620
    .type FUN_8c1ef620,@function
FUN_8c1ef620:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.b	@r9,r1
    tst	r1,r1
    bt	.LFUN_8c1ef620_32
    mov.l	.LFUN_8c1ef620_54,r11
.LFUN_8c1ef620_1a:
    mov.b	@r9+,r4
    jsr	@r11
    nop
    mov	r0,r8
    mov.b	@r10+,r4
    jsr	@r11
    nop
    cmp/eq	r0,r8
    bf	.LFUN_8c1ef620_3e
    mov.b	@r9,r1
    tst	r1,r1
    bf	.LFUN_8c1ef620_1a
.LFUN_8c1ef620_32:
    mov.b	@r10,r1
    tst	r1,r1
    bf	.LFUN_8c1ef620_3e
    mov	#1,r0
    bra	.LFUN_8c1ef620_40
    nop
.LFUN_8c1ef620_3e:
    mov	#0,r0
.LFUN_8c1ef620_40:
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
.LFUN_8c1ef620_54:
    .long	FUN_8c1ef500
    .balign 32
    .size FUN_8c1ef620,.-FUN_8c1ef620

    .section .text.FUN_8c1ef680,"ax",@progbits
    .align 5
    .global FUN_8c1ef680
    .type FUN_8c1ef680,@function
FUN_8c1ef680:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov.b	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c1ef680_2e
.LFUN_8c1ef680_c:
    mov	r5,r2
    mov.b	@r2,r1
    tst	r1,r1
    bt	.LFUN_8c1ef680_24
    mov.b	@r4,r3
.LFUN_8c1ef680_16:
    mov.b	@r2,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c1ef680_2e
    add	#1,r2
    mov.b	@r2,r1
    tst	r1,r1
    bf	.LFUN_8c1ef680_16
.LFUN_8c1ef680_24:
    add	#1,r4
    add	#1,r0
    mov.b	@r4,r1
    tst	r1,r1
    bf	.LFUN_8c1ef680_c
.LFUN_8c1ef680_2e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1ef680,.-FUN_8c1ef680

    .section .text.FUN_8c1ef6c0,"ax",@progbits
    .align 5
    .global FUN_8c1ef6c0
    .type FUN_8c1ef6c0,@function
FUN_8c1ef6c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.w	.LFUN_8c1ef6c0_3e,r9
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c1ef6c0_28
    mov.l	.LFUN_8c1ef6c0_40,r10
.LFUN_8c1ef6c0_18:
    mov.b	@r8+,r4
    jsr	@r10
    nop
    extu.b	r0,r1
    add	r1,r9
    mov.b	@r8,r1
    tst	r1,r1
    bf	.LFUN_8c1ef6c0_18
.LFUN_8c1ef6c0_28:
    mov	r9,r0
    shlr2	r0
    extu.b	r0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1ef6c0_3e:
    .short	0x00da
.LFUN_8c1ef6c0_40:
    .long	FUN_8c1ef500
    .balign 32
    .size FUN_8c1ef6c0,.-FUN_8c1ef6c0

    .section .text.FUN_8c1ef720,"ax",@progbits
    .align 5
    .global FUN_8c1ef720
    .type FUN_8c1ef720,@function
FUN_8c1ef720:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r10
    mov	r4,r11
    mov.b	@r11,r2
    mov	#33,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c1ef720_20
    mov	#0,r0
    bra	.LFUN_8c1ef720_b6
    nop
.LFUN_8c1ef720_20:
    mov.l	.LFUN_8c1ef720_c8,r8
    mov	r11,r4
    add	#2,r4
    mov	r10,r5
    mov	#4,r6
    jsr	@r8
    nop
    mov	r10,r5
    add	#4,r5
    mov	r11,r4
    add	#10,r4
    mov	#4,r6
    jsr	@r8
    nop
    mov	r10,r2
    add	#8,r2
    mov	r11,r1
    add	#25,r1
    mov.b	@r1,r0
    mov.b	r0,@r2
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r8
    and	#2,r0
    tst	r0,r0
    bf	.LFUN_8c1ef720_56
    add	#-2,r8
.LFUN_8c1ef720_56:
    mov	r10,r9
    add	#10,r9
    mov.l	.LFUN_8c1ef720_c8,r1
    mov	r11,r4
    add	#33,r4
    mov	r9,r5
    mov	r8,r6
    jsr	@r1
    nop
    mov	#0,r1
    mov	r9,r0
    mov.b	r1,@(r0,r8)
    mov	r10,r1
    add	#8,r1
    mov.b	@r1,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c1ef720_a2
    mov.b	@r9,r1
    tst	r1,r1
    bf	.LFUN_8c1ef720_88
    mov	#46,r1
    mov.b	r1,@r9
    bra	.LFUN_8c1ef720_a2
    nop
.LFUN_8c1ef720_88:
    mov	r10,r1
    add	#10,r1
    mov.b	@r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1ef720_a2
    mov	#46,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    mov	r10,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
.LFUN_8c1ef720_a2:
    mov.l	.LFUN_8c1ef720_cc,r1
    mov	r10,r4
    add	#10,r4
    jsr	@r1
    nop
    mov	r10,r1
    add	#9,r1
    mov.b	r0,@r1
    mov.b	@r11,r1
    extu.b	r1,r0
.LFUN_8c1ef720_b6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1ef720_c8:
    .long	FUN_8c1ef520
.LFUN_8c1ef720_cc:
    .long	FUN_8c1ef6c0
    .balign 32
    .size FUN_8c1ef720,.-FUN_8c1ef720

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1efcc0,"ax",@progbits
    .align 5
    .global FUN_8c1efcc0
    .type FUN_8c1efcc0,@function
FUN_8c1efcc0:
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
    mov.l	@(24,r8),r10
    mov.l	.LFUN_8c1efcc0_150,r1
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c1efcc0_154,r13
    mov.l	.LFUN_8c1efcc0_150,r11
    mov.l	.LFUN_8c1efcc0_158,r12
.LFUN_8c1efcc0_24:
    mov.l	@r8,r1
    mov.l	@(60,r1),r1
    add	#64,r1
    mov.l	@(8,r1),r1
    jsr	@r1
    nop
    mov	r8,r4
    jsr	@r13
    nop
    mov	#4,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c1efcc0_60
    mov	#2,r1
    cmp/ge	r1,r0
    bt	.LFUN_8c1efcc0_c0
    tst	r0,r0
    bt	.LFUN_8c1efcc0_80
    cmp/eq	#1,r0
    bt	.LFUN_8c1efcc0_a0
    bra	.LFUN_8c1efcc0_100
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
.LFUN_8c1efcc0_60:
    cmp/eq	#5,r0
    bt	.LFUN_8c1efcc0_e0
    cmp/eq	#64,r0
    bt	.LFUN_8c1efcc0_e0
    bra	.LFUN_8c1efcc0_100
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
.LFUN_8c1efcc0_80:
    mov	#-32,r0
    bra	.LFUN_8c1efcc0_138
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
.LFUN_8c1efcc0_a0:
    mov	#0,r0
    bra	.LFUN_8c1efcc0_138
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
.LFUN_8c1efcc0_c0:
    mov.l	@(24,r8),r1
    cmp/eq	r1,r10
    bt	.LFUN_8c1efcc0_120
    jsr	@r11
    nop
    mov	r0,r9
    mov.l	@(24,r8),r10
    bra	.LFUN_8c1efcc0_120
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1efcc0_e0:
    mov	r8,r1
    add	#82,r1
    mov.w	@r1,r0
    bra	.LFUN_8c1efcc0_138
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
.LFUN_8c1efcc0_100:
    mov	#-25,r0
    bra	.LFUN_8c1efcc0_138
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
.LFUN_8c1efcc0_120:
    jsr	@r11
    nop
    mov	r9,r4
    mov	r0,r5
    jsr	@r12
    nop
    mov.l	.LFUN_8c1efcc0_15c,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c1efcc0_136
    bra	.LFUN_8c1efcc0_24
    nop
.LFUN_8c1efcc0_136:
    mov	#-21,r0
.LFUN_8c1efcc0_138:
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
.LFUN_8c1efcc0_150:
    .long	_syTmrGetCount
.LFUN_8c1efcc0_154:
    .long	_gdFsGetStat
.LFUN_8c1efcc0_158:
    .long	_syTmrDiffCount
.LFUN_8c1efcc0_15c:
    .long	0x00ee6b28
    .size FUN_8c1efcc0,.-FUN_8c1efcc0
#endif

    .section .text.FUN_8c1efe20,"ax",@progbits
    .align 5
    .global FUN_8c1efe20
    .type FUN_8c1efe20,@function
FUN_8c1efe20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    tst	r0,r0
    bt	.LFUN_8c1efe20_60
    mov.l	@r0,r1
    mov.l	@(28,r1),r1
    cmp/eq	r0,r1
    bt	.LFUN_8c1efe20_60
    mov.l	r5,@(4,r0)
    mov.l	r6,@(8,r0)
    mov.l	r7,@(12,r0)
    mov.w	.LFUN_8c1efe20_6a,r1
    add	r7,r1
    mov	#-11,r2
    shad	r2,r1
    mov.l	r1,@(16,r0)
    mov	#0,r2
    mov.l	r2,@(20,r0)
    mov.l	r2,@(24,r0)
    mov.l	r2,@(28,r0)
    mov.l	r2,@(32,r0)
    mov.l	r2,@(60,r0)
    mov	r0,r1
    add	#64,r1
    mov.l	r2,@(4,r1)
    add	#8,r1
    mov.w	r2,@r1
    add	#2,r1
    mov.w	r2,@r1
    mov	r0,r3
    add	#76,r3
    mov	#1,r1
    mov.w	r1,@r3
    mov	r0,r1
    add	#80,r1
    mov.w	r2,@r1
    add	#2,r1
    mov.w	r2,@r1
    bra	.LFUN_8c1efe20_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1efe20_60:
    mov	#0,r0
.LFUN_8c1efe20_62:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1efe20_6a:
    .short	0x07ff
    .balign 32
    .size FUN_8c1efe20,.-FUN_8c1efe20

#endif
