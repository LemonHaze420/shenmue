#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1e1f60,"ax",@progbits
    .align 5
    .global FUN_8c1e1f60
    .type FUN_8c1e1f60,@function
FUN_8c1e1f60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1e1f60_6c,r1
    mov	#96,r2
    mov.l	r2,@r1
    mov	#0,r7
    mov.l	r7,@(4,r1)
    mov.l	.LFUN_8c1e1f60_70,r3
    mov.l	.LFUN_8c1e1f60_74,r2
    mov.l	r2,@r3
    mov.l	.LFUN_8c1e1f60_78,r2
    mov.l	r2,@(4,r3)
    mov.l	r3,@(8,r1)
    mov	#2,r2
    mov.l	r2,@(12,r1)
    mov.w	.LFUN_8c1e1f60_68,r2
    mov.l	r2,@(16,r1)
    mov.l	r7,@(20,r1)
    mov.l	r7,@(24,r1)
    mov.l	r4,@(28,r1)
    mov.l	.LFUN_8c1e1f60_7c,r2
    mov.l	r2,@(32,r1)
    mov.l	.LFUN_8c1e1f60_80,r2
    mov.l	r2,@(36,r1)
    mov.l	.LFUN_8c1e1f60_84,r2
    mov.l	r2,@(40,r1)
    mov	r1,r2
    add	#44,r2
    mova	.LFUN_8c1e1f60_88,r0
    fmov	@r0+,fr1
    fmov	fr1,@r2
    add	#4,r2
    fmov	@r0+,fr1
    fmov	fr1,@r2
    add	#4,r2
    fmov	@r0,fr1
    fmov	fr1,@r2
    add	#4,r2
    fldi0	fr1
    fmov	fr1,@r2
    add	#4,r2
    fmov	fr1,@r2
    add	#64,r1
    mov.l	r7,@(28,r1)
    mov.l	.LFUN_8c1e1f60_94,r2
    mov	#3,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1e1f60_98,r1
    mov.l	r7,@r1
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e1f60_68:
    .short	0x0280
    nop
.LFUN_8c1e1f60_6c:
    .long	__nj_SystemConfigStruct_
.LFUN_8c1e1f60_70:
    .long	_DAT_8c30720c
.LFUN_8c1e1f60_74:
    .long	_DAT_8c2bc7fc
.LFUN_8c1e1f60_78:
    .long	_DAT_8c2bc824
.LFUN_8c1e1f60_7c:
    .long	__nj_vertex_buffer_
.LFUN_8c1e1f60_80:
    .long	0xacc00000
.LFUN_8c1e1f60_84:
    .long	0x00100000
.LFUN_8c1e1f60_88:
    .long	0x428c0000
    .long	0x40a00000
    .long	0x41c80000
.LFUN_8c1e1f60_94:
    .long	_DAT_8c307204
.LFUN_8c1e1f60_98:
    .long	_DAT_8c307298
    .balign 32
    .size FUN_8c1e1f60,.-FUN_8c1e1f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1ee9a0,"ax",@progbits
    .align 5
    .global FUN_8c1ee9a0
    .type FUN_8c1ee9a0,@function
FUN_8c1ee9a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    add	#76,r4
    mov.w	@r4,r3
    tst	r3,r3
    bf	.LFUN_8c1ee9a0_60
    mov.l	r5,@(4,r0)
    mov.l	r6,@(8,r0)
    mov.l	r7,@(12,r0)
    mov.w	.LFUN_8c1ee9a0_6a,r1
    add	r7,r1
    mov	#-11,r2
    shad	r2,r1
    mov.l	r1,@(16,r0)
    mov.l	r3,@(20,r0)
    mov.l	r3,@(24,r0)
    mov.l	r3,@(28,r0)
    mov.l	r3,@(32,r0)
    mov.l	r3,@(36,r0)
    mov.l	r3,@(44,r0)
    mov.l	r3,@(52,r0)
    mov.l	r3,@(60,r0)
    mov	r0,r1
    add	#64,r1
    mov.l	r3,@(0,r1)
    mov.l	r3,@(4,r1)
    add	#8,r1
    mov.w	r3,@r1
    add	#2,r1
    mov.w	r3,@r1
    mov	#1,r1
    mov.w	r1,@r4
    mov	r0,r2
    add	#78,r2
    mov.l	.LFUN_8c1ee9a0_6c,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov	r0,r1
    add	#80,r1
    mov.w	r3,@r1
    add	#2,r1
    mov.w	r3,@r1
    bra	.LFUN_8c1ee9a0_62
    nop
    nop
    nop
    nop
.LFUN_8c1ee9a0_60:
    mov	#0,r0
.LFUN_8c1ee9a0_62:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1ee9a0_6a:
    .short	0x07ff
.LFUN_8c1ee9a0_6c:
    .long	_DAT_8c23af04
    .balign 32
    .size FUN_8c1ee9a0,.-FUN_8c1ee9a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1eea20,"ax",@progbits
    .align 5
    .global FUN_8c1eea20
    .type FUN_8c1eea20,@function
FUN_8c1eea20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    tst	r9,r9
    bf	.LFUN_8c1eea20_16
    mov.l	.LFUN_8c1eea20_c0,r1
    mov.l	@r1,r1
    mov.l	@(16,r1),r9
.LFUN_8c1eea20_16:
    mov.l	.LFUN_8c1eea20_c4,r1
    mov	r9,r5
    mov	#0,r6
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1eea20_80
    mov.l	.LFUN_8c1eea20_c8,r1
    mov	#-8,r4
    bra	.LFUN_8c1eea20_aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eea20_40:
    mov	#44,r1
    mul.l	r1,r0
    sts	macl,r1
    add	r9,r1
    add	#-28,r1
    mov.w	.LFUN_8c1eea20_be,r2
    mov.l	@r1,r6
    add	r2,r6
    mov.l	@(4,r1),r7
    mov.l	.LFUN_8c1eea20_cc,r1
    mov	r8,r4
    mov	r0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1eea20_c8,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r8,r0
    bra	.LFUN_8c1eea20_b0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eea20_80:
    mov	#0,r2
    mov.l	.LFUN_8c1eea20_c0,r1
    mov.l	@r1,r1
    mov.l	@(24,r1),r8
    mov.l	@r1,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c1eea20_a6
    mov.l	.LFUN_8c1eea20_c0,r1
    mov.l	@r1,r1
    mov.l	@r1,r3
.LFUN_8c1eea20_94:
    mov	r8,r1
    add	#76,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eea20_40
    add	#1,r2
    add	#96,r8
    cmp/ge	r3,r2
    bf	.LFUN_8c1eea20_94
.LFUN_8c1eea20_a6:
    mov.l	.LFUN_8c1eea20_c8,r1
    mov	#-9,r4
.LFUN_8c1eea20_aa:
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_8c1eea20_b0:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eea20_be:
    .short	0x0096
.LFUN_8c1eea20_c0:
    .long	_DAT_8c26452c
.LFUN_8c1eea20_c4:
    .long	FUN_8c1ef5a0
.LFUN_8c1eea20_c8:
    .long	FUN_8c1edb20
.LFUN_8c1eea20_cc:
    .long	FUN_8c1ee9a0
    .balign 32
    .size FUN_8c1eea20,.-FUN_8c1eea20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f24e0_us,"ax",@progbits
    .align 5
    .global FUN_8c1f24e0_us
    .type FUN_8c1f24e0_us,@function
FUN_8c1f24e0_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f24e0_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f24e0_us_18:
    .long	FUN_8c1f4800
    .balign 32
    .size FUN_8c1f24e0_us,.-FUN_8c1f24e0_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2500_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2500_us
    .type FUN_8c1f2500_us,@function
FUN_8c1f2500_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2500_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2500_us_18:
    .long	FUN_8c1f4840
    .balign 32
    .size FUN_8c1f2500_us,.-FUN_8c1f2500_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2520_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2520_us
    .type FUN_8c1f2520_us,@function
FUN_8c1f2520_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2520_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2520_us_18:
    .long	FUN_8c1f4860
    .balign 32
    .size FUN_8c1f2520_us,.-FUN_8c1f2520_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2940_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2940_us
    .type FUN_8c1f2940_us,@function
FUN_8c1f2940_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2940_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2940_us_18:
    .long	FUN_8c1f48a0
    .balign 32
    .size FUN_8c1f2940_us,.-FUN_8c1f2940_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2960_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2960_us
    .type FUN_8c1f2960_us,@function
FUN_8c1f2960_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2960_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2960_us_18:
    .long	FUN_8c1f48e0
    .balign 32
    .size FUN_8c1f2960_us,.-FUN_8c1f2960_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f67e0_us,"ax",@progbits
    .align 5
    .global FUN_8c1f67e0_us
    .type FUN_8c1f67e0_us,@function
FUN_8c1f67e0_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f67e0_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f67e0_us_18:
    .long	FUN_8c1f6800_us
    .balign 32
    .size FUN_8c1f67e0_us,.-FUN_8c1f67e0_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6800_us,"ax",@progbits
    .align 5
    .global FUN_8c1f6800_us
    .type FUN_8c1f6800_us,@function
FUN_8c1f6800_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6800_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6800_us_18:
    .long	FUN_8c1f5800
    .balign 32
    .size FUN_8c1f6800_us,.-FUN_8c1f6800_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1fb960_us,"ax",@progbits
    .align 5
    .global FUN_8c1fb960_us
    .type FUN_8c1fb960_us,@function
FUN_8c1fb960_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fb960_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1fb960_us_18:
    .long	_buExit+96
    .balign 32
    .size FUN_8c1fb960_us,.-FUN_8c1fb960_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1fdba0_us,"ax",@progbits
    .align 5
    .global FUN_8c1fdba0_us
    .type FUN_8c1fdba0_us,@function
FUN_8c1fdba0_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fdba0_us_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1fdba0_us_18:
    .long	FUN_8c2051a0_us
    .balign 32
    .size FUN_8c1fdba0_us,.-FUN_8c1fdba0_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1eeb20,"ax",@progbits
    .align 5
    .global FUN_8c1eeb20
    .type FUN_8c1eeb20,@function
FUN_8c1eeb20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r6
    mov.l	.LFUN_8c1eeb20_80,r1
    cmp/gt	r1,r6
    bt	.LFUN_8c1eeb20_40
    mov.l	.LFUN_8c1eeb20_84,r1
    mov	#-32,r4
    bra	.LFUN_8c1eeb20_6a
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eeb20_20:
    mov.w	.LFUN_8c1eeb20_7c,r1
    mul.l	r1,r5
    sts	macl,r7
    mov.l	.LFUN_8c1eeb20_88,r1
    mov	r8,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1eeb20_84,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r8,r0
    bra	.LFUN_8c1eeb20_70
    nop
    nop
.LFUN_8c1eeb20_40:
    mov	#0,r2
    mov.l	.LFUN_8c1eeb20_8c,r1
    mov.l	@r1,r1
    mov.l	@(24,r1),r8
    mov.l	@r1,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c1eeb20_66
    mov.l	.LFUN_8c1eeb20_8c,r1
    mov.l	@r1,r1
    mov.l	@r1,r3
.LFUN_8c1eeb20_54:
    mov	r8,r1
    add	#76,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eeb20_20
    add	#1,r2
    add	#96,r8
    cmp/ge	r3,r2
    bf	.LFUN_8c1eeb20_54
.LFUN_8c1eeb20_66:
    mov.l	.LFUN_8c1eeb20_84,r1
    mov	#-9,r4
.LFUN_8c1eeb20_6a:
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_8c1eeb20_70:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eeb20_7c:
    .short	0x0800
    nop
.LFUN_8c1eeb20_80:
    .long	0x0000b05d
.LFUN_8c1eeb20_84:
    .long	FUN_8c1edb20
.LFUN_8c1eeb20_88:
    .long	FUN_8c1ee9a0
.LFUN_8c1eeb20_8c:
    .long	_DAT_8c26452c
    .balign 32
    .size FUN_8c1eeb20,.-FUN_8c1eeb20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1eec60,"ax",@progbits
    .align 5
    .global FUN_8c1eec60
    .type FUN_8c1eec60,@function
FUN_8c1eec60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r11
    mov.l	.LFUN_8c1eec60_94,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eec60_98,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eec60_70
    stc	sr,r0
    and	#240,r0
    mov	r0,r9
    shlr2	r9
    shlr2	r9
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eec60_94,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    mov.l	@(56,r1),r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1eec60_5c
    mov.l	r0,@(60,r8)
    mov	r8,r1
    add	#80,r1
    mov	#4,r2
    mov.w	r2,@r1
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
.LFUN_8c1eec60_5c:
    stc	sr,r1
    mov.w	.LFUN_8c1eec60_90,r2
    and	r2,r1
    mov	r9,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r0,r0
    bf	.LFUN_8c1eec60_76
.LFUN_8c1eec60_70:
    mov	#-13,r0
    bra	.LFUN_8c1eec60_7e
    nop
.LFUN_8c1eec60_76:
    mov.l	.LFUN_8c1eec60_9c,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c1eec60_7e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eec60_90:
    .short	0xff0f
    nop
.LFUN_8c1eec60_94:
    .long	_DAT_8c26452c
.LFUN_8c1eec60_98:
    .long	FUN_8c1efe20
.LFUN_8c1eec60_9c:
    .long	FUN_8c1efcc0
    .size FUN_8c1eec60,.-FUN_8c1eec60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1eed00,"ax",@progbits
    .align 5
    .global FUN_8c1eed00
    .type FUN_8c1eed00,@function
FUN_8c1eed00:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	.LFUN_8c1eed00_30,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    mov	r14,r4
    mov.l	@(32,r1),r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1eed00_20
    mov.l	@r14,r0
    bra	.LFUN_8c1eed00_22
    nop
.LFUN_8c1eed00_20:
    mov	#-1,r0
.LFUN_8c1eed00_22:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1eed00_30:
    .long	_DAT_8c26452c
    .balign 32
    .size FUN_8c1eed00,.-FUN_8c1eed00
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2120,"ax",@progbits
    .align 5
    .global FUN_8c1f2120
    .type FUN_8c1f2120,@function
FUN_8c1f2120:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r9
    stc	sr,r0
    and	#240,r0
    mov	r0,r8
    shlr2	r8
    shlr2	r8
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f2120_70,r3
    mov.l	@r3,r1
    mov.l	.LFUN_8c1f2120_74,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c1f2120_78,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2120_7c,r7
    mov.l	.LFUN_8c1f2120_80,r1
    mov	r9,r4
    mov	r7,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c1f2120_84,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2120_88,r2
    mov	#1,r1
    mov.l	r1,@r2
    stc	sr,r1
    mov.w	.LFUN_8c1f2120_6c,r2
    and	r2,r1
    shll2	r8
    shll2	r8
    or	r8,r1
    ldc	r1,sr
    mov	r9,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2120_6c:
    .short	0xff0f
    nop
.LFUN_8c1f2120_70:
    .long	_DAT_8c1f6960
.LFUN_8c1f2120_74:
    .long	0xa0000000
.LFUN_8c1f2120_78:
    .short	0x1c60
.LFUN_8c1f2120_7a:
    .short	0x8c1f
.LFUN_8c1f2120_7c:
    .long	0x0000c000
.LFUN_8c1f2120_80:
    .long	FUN_8c1f3de0
.LFUN_8c1f2120_84:
    .long	FUN_8c1f1f60
.LFUN_8c1f2120_88:
    .long	_DAT_8c30c940
    .balign 32
    .size FUN_8c1f2120,.-FUN_8c1f2120
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f21c0,"ax",@progbits
    .align 5
    .global FUN_8c1f21c0
    .type FUN_8c1f21c0,@function
FUN_8c1f21c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov	r6,r11
    mov	r7,r12
    stc	sr,r0
    and	#240,r0
    mov	r0,r8
    shlr2	r8
    shlr2	r8
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f21c0_7c,r3
    mov.l	@r3,r1
    mov.l	.LFUN_8c1f21c0_80,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c1f21c0_84,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f21c0_88,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c1f21c0_8c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f21c0_90,r2
    mov	#1,r1
    mov.l	r1,@r2
    stc	sr,r1
    mov.w	.LFUN_8c1f21c0_78,r2
    and	r2,r1
    shll2	r8
    shll2	r8
    or	r8,r1
    ldc	r1,sr
    mov	r9,r0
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
.LFUN_8c1f21c0_78:
    .short	0xff0f
    nop
.LFUN_8c1f21c0_7c:
    .long	_DAT_8c1f6960
.LFUN_8c1f21c0_80:
    .long	0xa0000000
.LFUN_8c1f21c0_84:
    .short	0x1c60
.LFUN_8c1f21c0_86:
    .short	0x8c1f
.LFUN_8c1f21c0_88:
    .long	FUN_8c1f4280
.LFUN_8c1f21c0_8c:
    .long	FUN_8c1f1f60
.LFUN_8c1f21c0_90:
    .long	_DAT_8c30c940
    .balign 32
    .size FUN_8c1f21c0,.-FUN_8c1f21c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2260,"ax",@progbits
    .align 5
    .global FUN_8c1f2260
    .type FUN_8c1f2260,@function
FUN_8c1f2260:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2260_1b0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f2260_1a
    mov	#0,r0
    bra	.LFUN_8c1f2260_22c
    nop
.LFUN_8c1f2260_1a:
    mov.l	.LFUN_8c1f2260_1b4,r3
    mov.l	.LFUN_8c1f2260_1b8,r2
    mov.l	@r2,r1
    add	#-1,r1
    mov.l	r1,@r3
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_1bc,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_46
    mov.l	.LFUN_8c1f2260_1c0,r7
    mov.l	.LFUN_8c1f2260_1c4,r2
    mov.l	@r2,r1
    mov.w	.LFUN_8c1f2260_1a4,r3
    and	r3,r1
    mov.l	r1,@r7
    mov.l	@r2,r1
    swap.w	r1,r1
    exts.w	r1,r1
    and	r3,r1
    mov.l	r1,@(4,r7)
.LFUN_8c1f2260_46:
    mov.l	.LFUN_8c1f2260_1bc,r1
    mov	#0,r6
    mov.l	r6,@r1
    mov.l	.LFUN_8c1f2260_1c8,r7
    mov.l	@r7,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_68
    mov.l	.LFUN_8c1f2260_1cc,r2
    mov.l	.LFUN_8c1f2260_1d0,r1
    mov.l	@r1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_1d4,r3
    mov.l	@r3,r1
    mov	#-9,r2
    and	r2,r1
    mov.l	r1,@r3
    mov.l	r6,@r7
.LFUN_8c1f2260_68:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1a6,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_160
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1a8,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_96
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(28,r2),r1
    add	#1,r1
    mov.l	r1,@(28,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_96
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-2,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_96:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1aa,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_bc
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(32,r2),r1
    add	#1,r1
    mov.l	r1,@(32,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_bc
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-3,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_bc:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1ac,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_e2
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(36,r2),r1
    add	#1,r1
    mov.l	r1,@(36,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_e2
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-4,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_e2:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1ae,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_108
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(40,r2),r1
    add	#1,r1
    mov.l	r1,@(40,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_108
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-5,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_108:
    mov.l	.LFUN_8c1f2260_1d8,r2
    mov.w	.LFUN_8c1f2260_1a6,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_1e4,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2260_1e8,r1
    jsr	@r1
    nop
    mov	r0,r10
    cmp/pz	r10
    bf	.LFUN_8c1f2260_140
    mov.l	.LFUN_8c1f2260_1ec,r1
    jsr	@r1
    nop
.LFUN_8c1f2260_126:
    bra	.LFUN_8c1f2260_22a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f2260_140:
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r2
    tst	r2,r2
    bt	.LFUN_8c1f2260_126
    mov.l	.LFUN_8c1f2260_1dc,r1
    mov.l	@(8,r1),r6
    mov	#1,r4
    mov	#-6,r5
    mov	r10,r7
    jsr	@r2
    nop
    bra	.LFUN_8c1f2260_22a
    nop
    nop
    nop
    nop
.LFUN_8c1f2260_160:
    mov.l	.LFUN_8c1f2260_1e8,r1
    jsr	@r1
    nop
    mov	r0,r10
    cmp/pz	r10
    bf	.LFUN_8c1f2260_200
    mov.l	.LFUN_8c1f2260_1f0,r1
    mov	#0,r9
    mov.l	r9,@r1
    mov.l	.LFUN_8c1f2260_1dc,r8
    mov.l	.LFUN_8c1f2260_1f4,r1
    mov.l	@r1,r1
    mov	r1,r0
    add	r1,r0
    mov	r8,r1
    add	#52,r1
    mov.w	r9,@(r0,r1)
    mov	r8,r3
    add	#44,r3
    mov.l	.LFUN_8c1f2260_1f8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2260_1a4,r2
    and	r2,r1
    mov.w	r1,@(r0,r3)
    mov.l	.LFUN_8c1f2260_1ec,r1
    jsr	@r1
    nop
    mov.l	@r8,r1
    add	#1,r1
    mov.l	r1,@r8
    mov.l	.LFUN_8c1f2260_1fc,r1
    mov.l	r9,@r1
    bra	.LFUN_8c1f2260_22a
    nop
.LFUN_8c1f2260_1a4:
    .short	0x03ff
.LFUN_8c1f2260_1a6:
    .short	0x0f00
.LFUN_8c1f2260_1a8:
    .short	0x0800
.LFUN_8c1f2260_1aa:
    .short	0x0400
.LFUN_8c1f2260_1ac:
    .short	0x0200
.LFUN_8c1f2260_1ae:
    .short	0x0100
.LFUN_8c1f2260_1b0:
    .long	_DAT_8c30c940
.LFUN_8c1f2260_1b4:
    .long	_DAT_8c30c890
.LFUN_8c1f2260_1b8:
    .long	_DAT_8c30c894
.LFUN_8c1f2260_1bc:
    .long	_DAT_8c30c920
.LFUN_8c1f2260_1c0:
    .long	_DAT_8c30c918
.LFUN_8c1f2260_1c4:
    .long	0xa05f80c4
.LFUN_8c1f2260_1c8:
    .long	_DAT_8c30c920+8
.LFUN_8c1f2260_1cc:
    .long	0xa05f8040
.LFUN_8c1f2260_1d0:
    .long	_DAT_8c30c920+20
.LFUN_8c1f2260_1d4:
    .long	0xa05f80e8
.LFUN_8c1f2260_1d8:
    .long	0xa05f6908
.LFUN_8c1f2260_1dc:
    .long	_DAT_8c30c854
.LFUN_8c1f2260_1e0:
    .long	_DAT_8c30c920+4
.LFUN_8c1f2260_1e4:
    .long	FUN_8c1f25a0
.LFUN_8c1f2260_1e8:
    .long	FUN_8c1f4680
.LFUN_8c1f2260_1ec:
    .long	FUN_8c1f1f60
.LFUN_8c1f2260_1f0:
    .long	_DAT_8c30c848
.LFUN_8c1f2260_1f4:
    .long	_DAT_8c30c88c
.LFUN_8c1f2260_1f8:
    .long	0xa05f810c
.LFUN_8c1f2260_1fc:
    .long	_DAT_8c30c84c
.LFUN_8c1f2260_200:
    mov.l	.LFUN_8c1f2260_23c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2260_240,r3
    mov.l	@(16,r3),r1
    add	#1,r1
    mov.l	r1,@(16,r3)
    mov.l	.LFUN_8c1f2260_244,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_248,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_22a
    mov.l	@(8,r3),r6
    mov	#1,r4
    mov	#-7,r5
    mov	r10,r7
    jsr	@r1
    nop
.LFUN_8c1f2260_22a:
    mov	r10,r0
.LFUN_8c1f2260_22c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2260_23c:
    .long	FUN_8c1f25a0
.LFUN_8c1f2260_240:
    .long	_DAT_8c30c854
.LFUN_8c1f2260_244:
    .long	_DAT_8c30c84c
.LFUN_8c1f2260_248:
    .long	_DAT_8c30c920+4
    .balign 32
    .size FUN_8c1f2260,.-FUN_8c1f2260
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f24c0,"ax",@progbits
    .align 5
    .global FUN_8c1f24c0
    .type FUN_8c1f24c0,@function
FUN_8c1f24c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f24c0_b8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f24c0_b4,r0
    mov.b	@(r0,r1),r1
    extu.b	r1,r11
    mov	#0,r10
    mov.l	.LFUN_8c1f24c0_bc,r13
    mov.l	.LFUN_8c1f24c0_c0,r12
.LFUN_8c1f24c0_22:
    neg	r10,r1
    mov	r11,r0
    shad	r1,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f24c0_94
    mov.l	.LFUN_8c1f24c0_c4,r1
    mov	r1,r0
    mov.b	@(r0,r10),r8
    extu.b	r8,r8
    mov	r8,r4
    mov.l	.LFUN_8c1f24c0_c8,r1
    jsr	@r1
    nop
    mov	r0,r9
    mov	r8,r4
    jsr	@r13
    nop
    mov	r0,r1
    mov.l	.LFUN_8c1f24c0_cc,r3
    mov	r3,r0
    mov.b	@(r0,r10),r2
    mov	r12,r0
    mov.b	r2,@(r0,r10)
    mov.l	@r1,r0
    and	#128,r0
    tst	r0,r0
    bt	.LFUN_8c1f24c0_94
    mov	r9,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f24c0_94
    mov	r9,r1
    add	#4,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c1f24c0_94
    mov.l	@(8,r9),r1
    add	#8,r1
    mov.b	@r1,r0
    mov	#4,r7
    and	r0,r7
    mov	r3,r0
    mov.b	r7,@(r0,r10)
    mov	r7,r1
    xor	r2,r1
    extu.b	r1,r1
    tst	r7,r7
    bf	.LFUN_8c1f24c0_94
    tst	r1,r1
    bt	.LFUN_8c1f24c0_94
    mov	r10,r0
    add	#1,r0
    bra	.LFUN_8c1f24c0_9e
    nop
.LFUN_8c1f24c0_94:
    add	#1,r10
    mov	#3,r1
    cmp/gt	r1,r10
    bf	.LFUN_8c1f24c0_22
    mov	#0,r0
.LFUN_8c1f24c0_9e:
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
.LFUN_8c1f24c0_b4:
    .short	0x0fb0
    nop
.LFUN_8c1f24c0_b8:
    .long	_DAT_8c30cf84
.LFUN_8c1f24c0_bc:
    .long	FUN_8c1f24e0_us
.LFUN_8c1f24c0_c0:
    .long	_DAT_8c30c604
.LFUN_8c1f24c0_c4:
    .long	_DAT_8c23b1a0+4
.LFUN_8c1f24c0_c8:
    .long	_kdGetDevice
.LFUN_8c1f24c0_cc:
    .long	_DAT_8c30c850
    .balign 32
    .size FUN_8c1f24c0,.-FUN_8c1f24c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f25a0,"ax",@progbits
    .align 5
    .global FUN_8c1f25a0
    .type FUN_8c1f25a0,@function
FUN_8c1f25a0:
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
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov.l	r0,@(4,r14)
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f25a0_1a8,r1
    jsr	@r1
    nop
    mov.l	r0,@r14
    cmp/eq	#-2,r0
    bf	.LFUN_8c1f25a0_4e
    mov.l	.LFUN_8c1f25a0_1ac,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f25a0_1a0,r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    stc	sr,r1
    mov.w	.LFUN_8c1f25a0_1a2,r2
    and	r2,r1
    mov.l	@(4,r14),r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    bra	.LFUN_8c1f25a0_186
    nop
.LFUN_8c1f25a0_4e:
    mov.l	@r14,r0
    cmp/pz	r0
    bt	.LFUN_8c1f25a0_58
    bra	.LFUN_8c1f25a0_160
    nop
.LFUN_8c1f25a0_58:
    mov.l	.LFUN_8c1f25a0_1b0,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f25a0_1b4,r2
    mov.l	.LFUN_8c1f25a0_1b8,r1
    mov.l	@r1,r1
    mov	r1,r0
    add	r1,r0
    mov	r2,r6
    add	#48,r6
    mov.l	.LFUN_8c1f25a0_1bc,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f25a0_1a4,r7
    and	r7,r3
    add	#52,r2
    mov.w	@(r0,r2),r2
    extu.w	r2,r2
    add	#-48,r1
    mov.l	@r1,r1
    and	r7,r1
    mul.l	r1,r2
    sts	macl,r1
    add	r1,r3
    mov.w	r3,@(r0,r6)
    mov.l	.LFUN_8c1f25a0_1c0,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f25a0_1c4,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f25a0_1c8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f25a0_ec
    mov.l	.LFUN_8c1f25a0_1cc,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f25a0_ae
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f25a0_b8
.LFUN_8c1f25a0_ae:
    mov.l	.LFUN_8c1f25a0_1d0,r8
    mov.l	.LFUN_8c1f25a0_1d4,r1
    jsr	@r1
    nop
    mov.l	r0,@r8
.LFUN_8c1f25a0_b8:
    mov.l	.LFUN_8c1f25a0_1ac,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f25a0_1a6,r0
    mov.l	@(r0,r1),r7
    tst	r7,r7
    bt	.LFUN_8c1f25a0_ec
    mov.l	.LFUN_8c1f25a0_1d0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f25a0_ec
    mov.l	.LFUN_8c1f25a0_1d8,r3
    mov.l	.LFUN_8c1f25a0_1dc,r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	r7,@r2
    mov.l	.LFUN_8c1f25a0_1e0,r1
    mov.l	@r1,r0
    or	#8,r0
    mov.l	r0,@r1
    mov.l	.LFUN_8c1f25a0_1e4,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f25a0_1e8,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
.LFUN_8c1f25a0_ec:
    mov.l	.LFUN_8c1f25a0_1ec,r11
    mov	#0,r13
.LFUN_8c1f25a0_f0:
    mov.l	@(8,r11),r1
    tst	r1,r1
    bt	.LFUN_8c1f25a0_12c
    mov.l	@(4,r11),r5
    mov.l	@r11,r4
    mov.l	.LFUN_8c1f25a0_1f0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f25a0_12c
    mov.l	@(8,r11),r10
    mov	#0,r1
    mov.l	r1,@(8,r11)
    mov.l	@r11,r8
    mov.l	@(4,r11),r9
    mov	r8,r4
    mov.l	.LFUN_8c1f25a0_1f4,r1
    jsr	@r1
    nop
    mov	r0,r12
    mov.l	@r11,r4
    mov.l	.LFUN_8c1f25a0_1f8,r1
    jsr	@r1
    nop
    mov	r8,r4
    mov	r9,r5
    mov	r12,r6
    mov	r0,r7
    jsr	@r10
    nop
.LFUN_8c1f25a0_12c:
    add	#1,r13
    add	#12,r11
    mov	#47,r1
    cmp/gt	r1,r13
    bf	.LFUN_8c1f25a0_f0
    mov.l	.LFUN_8c1f25a0_1ac,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f25a0_1a0,r0
    mov	#0,r1
    mov.l	r1,@(r0,r2)
    mov.l	.LFUN_8c1f25a0_1b8,r1
    mov.l	@r1,r0
    xor	#1,r0
    mov.l	r0,@r1
    mov.l	.LFUN_8c1f25a0_1b4,r2
    mov.l	@(4,r2),r1
    add	#1,r1
    mov.l	r1,@(4,r2)
    bra	.LFUN_8c1f25a0_176
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f25a0_160:
    mov.l	.LFUN_8c1f25a0_1fc,r1
    mov.l	@r1,r2
    tst	r2,r2
    bt	.LFUN_8c1f25a0_176
    mov.l	.LFUN_8c1f25a0_1b4,r1
    mov.l	@(8,r1),r6
    mov	#2,r4
    mov	#-8,r5
    mov.l	@r14,r7
    jsr	@r2
    nop
.LFUN_8c1f25a0_176:
    stc	sr,r1
    mov.w	.LFUN_8c1f25a0_1a2,r2
    and	r2,r1
    mov.l	@(4,r14),r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
.LFUN_8c1f25a0_186:
    mov.l	@r14,r0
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
.LFUN_8c1f25a0_1a0:
    .short	0x10e8
.LFUN_8c1f25a0_1a2:
    .short	0xff0f
.LFUN_8c1f25a0_1a4:
    .short	0x03ff
.LFUN_8c1f25a0_1a6:
    .short	0x0fbc
.LFUN_8c1f25a0_1a8:
    .long	FUN_8c1f44e0
.LFUN_8c1f25a0_1ac:
    .long	_DAT_8c30cf84
.LFUN_8c1f25a0_1b0:
    .long	FUN_8c1f45a0
.LFUN_8c1f25a0_1b4:
    .long	_DAT_8c30c854
.LFUN_8c1f25a0_1b8:
    .long	_DAT_8c30c88c
.LFUN_8c1f25a0_1bc:
    .long	0xa05f810c
.LFUN_8c1f25a0_1c0:
    .long	FUN_8c1f1f60
.LFUN_8c1f25a0_1c4:
    .long	FUN_8c1f4560
.LFUN_8c1f25a0_1c8:
    .long	FUN_8c1f4f40
.LFUN_8c1f25a0_1cc:
    .long	_DAT_8c30c93c
.LFUN_8c1f25a0_1d0:
    .long	_DAT_8c30c920
.LFUN_8c1f25a0_1d4:
    .long	FUN_8c1f24c0
.LFUN_8c1f25a0_1d8:
    .long	_DAT_8c30c920+20
.LFUN_8c1f25a0_1dc:
    .long	0xa05f8040
.LFUN_8c1f25a0_1e0:
    .long	0xa05f80e8
.LFUN_8c1f25a0_1e4:
    .long	_DAT_8c30c920+8
.LFUN_8c1f25a0_1e8:
    .long	_DAT_8c30c3ac
.LFUN_8c1f25a0_1ec:
    .long	_DAT_8c30c3b0
.LFUN_8c1f25a0_1f0:
    .long	FUN_8c1f2520_us
.LFUN_8c1f25a0_1f4:
    .long	_kdGetDevice
.LFUN_8c1f25a0_1f8:
    .long	FUN_8c1f24e0_us
.LFUN_8c1f25a0_1fc:
    .long	_DAT_8c30c920+4
    .size FUN_8c1f25a0,.-FUN_8c1f25a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f27a0,"ax",@progbits
    .align 5
    .global FUN_8c1f27a0
    .type FUN_8c1f27a0,@function
FUN_8c1f27a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    stc	sr,r0
    and	#240,r0
    mov	r0,r10
    shlr2	r10
    shlr2	r10
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f27a0_78,r3
    mov.l	@r3,r1
    mov.w	.LFUN_8c1f27a0_72,r2
    and	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c1f27a0_7c,r8
    mov.l	.LFUN_8c1f27a0_80,r9
    mov.l	@(12,r8),r4
    jsr	@r9
    nop
    mov.l	@(16,r8),r4
    jsr	@r9
    nop
    mov.l	@(8,r8),r4
    jsr	@r9
    nop
    mov.l	@(4,r8),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c1f27a0_84,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c1f27a0_74,r6
    mov.l	.LFUN_8c1f27a0_88,r1
    mov.l	.LFUN_8c1f27a0_8c,r4
    mov	#0,r5
    jsr	@r1
    nop
    stc	sr,r1
    mov.w	.LFUN_8c1f27a0_76,r2
    and	r2,r1
    shll2	r10
    shll2	r10
    or	r10,r1
    ldc	r1,sr
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f27a0_72:
    .short	0xcfff
.LFUN_8c1f27a0_74:
    .short	0x0240
.LFUN_8c1f27a0_76:
    .short	0xff0f
.LFUN_8c1f27a0_78:
    .long	0xa05f6920
.LFUN_8c1f27a0_7c:
    .long	_DAT_8c30c5f4
.LFUN_8c1f27a0_80:
    .long	_syChainDeleteHandler
.LFUN_8c1f27a0_84:
    .long	FUN_8c1f4640
.LFUN_8c1f27a0_88:
    .long	_memset
.LFUN_8c1f27a0_8c:
    .long	_DAT_8c30c608
    .balign 32
    .size FUN_8c1f27a0,.-FUN_8c1f27a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f28c0,"ax",@progbits
    .align 5
    .global FUN_8c1f28c0
    .type FUN_8c1f28c0,@function
FUN_8c1f28c0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f28c0_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f28c0_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f28c0_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f28c0_22
    mov.l	.LFUN_8c1f28c0_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f28c0_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f28c0_30:
    .short	0x10e8
    nop
.LFUN_8c1f28c0_34:
    .long	FUN_8c1f5ee0
.LFUN_8c1f28c0_38:
    .long	_DAT_8c30cf84
.LFUN_8c1f28c0_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f28c0,.-FUN_8c1f28c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2580_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2580_us
    .type FUN_8c1f2580_us,@function
FUN_8c1f2580_us:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2580_us_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2580_us_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2580_us_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2580_us_22
    mov.l	.LFUN_8c1f2580_us_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2580_us_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2580_us_30:
    .short	0x10e8
    nop
.LFUN_8c1f2580_us_34:
    .long	FUN_8c1f6120
.LFUN_8c1f2580_us_38:
    .long	_DAT_8c30cf84
.LFUN_8c1f2580_us_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2580_us,.-FUN_8c1f2580_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f25c0_us,"ax",@progbits
    .align 5
    .global FUN_8c1f25c0_us
    .type FUN_8c1f25c0_us,@function
FUN_8c1f25c0_us:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f25c0_us_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f25c0_us_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f25c0_us_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f25c0_us_22
    mov.l	.LFUN_8c1f25c0_us_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f25c0_us_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f25c0_us_30:
    .short	0x10e8
    nop
.LFUN_8c1f25c0_us_34:
    .long	FUN_8c1f6060
.LFUN_8c1f25c0_us_38:
    .long	_DAT_8c30cf84
.LFUN_8c1f25c0_us_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f25c0_us,.-FUN_8c1f25c0_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2600_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2600_us
    .type FUN_8c1f2600_us,@function
FUN_8c1f2600_us:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2600_us_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2600_us_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2600_us_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2600_us_22
    mov.l	.LFUN_8c1f2600_us_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2600_us_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2600_us_30:
    .short	0x10e8
    nop
.LFUN_8c1f2600_us_34:
    .long	FUN_8c1f5fa0
.LFUN_8c1f2600_us_38:
    .long	_DAT_8c30cf84
.LFUN_8c1f2600_us_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2600_us,.-FUN_8c1f2600_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2640_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2640_us
    .type FUN_8c1f2640_us,@function
FUN_8c1f2640_us:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2640_us_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2640_us_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2640_us_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2640_us_22
    mov.l	.LFUN_8c1f2640_us_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2640_us_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2640_us_30:
    .short	0x10e8
    nop
.LFUN_8c1f2640_us_34:
    .long	FUN_8c1f5e20
.LFUN_8c1f2640_us_38:
    .long	_DAT_8c30cf84
.LFUN_8c1f2640_us_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2640_us,.-FUN_8c1f2640_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2680_us,"ax",@progbits
    .align 5
    .global FUN_8c1f2680_us
    .type FUN_8c1f2680_us,@function
FUN_8c1f2680_us:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2680_us_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2680_us_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2680_us_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2680_us_22
    mov.l	.LFUN_8c1f2680_us_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2680_us_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2680_us_30:
    .short	0x10e8
    nop
.LFUN_8c1f2680_us_34:
    .long	FUN_8c1f61e0
.LFUN_8c1f2680_us_38:
    .long	_DAT_8c30cf84
.LFUN_8c1f2680_us_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2680_us,.-FUN_8c1f2680_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c207a40_us,"ax",@progbits
    .align 5
    .global FUN_8c207a40_us
    .type FUN_8c207a40_us,@function
FUN_8c207a40_us:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207a40_us_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207a40_us_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207a40_us_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207a40_us_22
    mov.l	.LFUN_8c207a40_us_3c,r1
    jsr	@r1
    nop
.LFUN_8c207a40_us_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207a40_us_30:
    .short	0x10e8
    nop
.LFUN_8c207a40_us_34:
    .long	FUN_8c207e80
.LFUN_8c207a40_us_38:
    .long	_DAT_8c30cf84
.LFUN_8c207a40_us_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c207a40_us,.-FUN_8c207a40_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c207b40_us,"ax",@progbits
    .align 5
    .global FUN_8c207b40_us
    .type FUN_8c207b40_us,@function
FUN_8c207b40_us:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207b40_us_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207b40_us_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207b40_us_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207b40_us_22
    mov.l	.LFUN_8c207b40_us_3c,r1
    jsr	@r1
    nop
.LFUN_8c207b40_us_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207b40_us_30:
    .short	0x10e8
    nop
.LFUN_8c207b40_us_34:
    .long	FUN_8c207f40
.LFUN_8c207b40_us_38:
    .long	_DAT_8c30cf84
.LFUN_8c207b40_us_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c207b40_us,.-FUN_8c207b40_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f26c0,"ax",@progbits
    .align 5
    .global FUN_8c1f26c0
    .type FUN_8c1f26c0,@function
FUN_8c1f26c0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    add	#-4,r15
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f26c0_3c,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f26c0_40,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f26c0_38,r0
    add	#4,r15
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f26c0_2a
    mov.l	.LFUN_8c1f26c0_44,r1
    jsr	@r1
    nop
.LFUN_8c1f26c0_2a:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f26c0_38:
    .short	0x10e8
    nop
.LFUN_8c1f26c0_3c:
    .long	FUN_8c1f62a0
.LFUN_8c1f26c0_40:
    .long	_DAT_8c30cf84
.LFUN_8c1f26c0_44:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f26c0,.-FUN_8c1f26c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2aa0,"ax",@progbits
    .align 5
    .global FUN_8c1f2aa0
    .type FUN_8c1f2aa0,@function
FUN_8c1f2aa0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    mov.l	@(16,r14),r2
    mov.l	@(20,r14),r3
    add	#-12,r15
    mov.l	r1,@r15
    mov.l	r2,@(4,r15)
    mov.l	r3,@(8,r15)
    mov.l	.LFUN_8c1f2aa0_44,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2aa0_48,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2aa0_40,r0
    add	#12,r15
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2aa0_32
    mov.l	.LFUN_8c1f2aa0_4c,r1
    jsr	@r1
    nop
.LFUN_8c1f2aa0_32:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2aa0_40:
    .short	0x10e8
    nop
.LFUN_8c1f2aa0_44:
    .long	FUN_8c1f6360
.LFUN_8c1f2aa0_48:
    .long	_DAT_8c30cf84
.LFUN_8c1f2aa0_4c:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f2aa0,.-FUN_8c1f2aa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2b60,"ax",@progbits
    .align 5
    .global FUN_8c1f2b60
    .type FUN_8c1f2b60,@function
FUN_8c1f2b60:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f2b60_90,r1
    mov	r5,r4
    mov	#4,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2b60_80
    mov	r0,r2
    mov.b	@r2+,r1
    extu.b	r1,r1
    add	#1,r1
    mov.w	r1,@r8
    mov	r8,r3
    add	#2,r3
    mov.b	@r2,r1
    extu.b	r1,r1
    add	#1,r1
    mov	#32,r2
    mul.l	r2,r1
    sts	macl,r1
    mov.w	r1,@r3
    mov	r8,r2
    add	#4,r2
    mov	r0,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shlr2	r1
    shlr2	r1
    mov.w	r1,@r2
    mov	r8,r7
    add	#6,r7
    mov	r0,r3
    add	#3,r3
    mov.b	@r3,r1
    extu.b	r1,r1
    mov	#-6,r2
    mov	r1,r0
    shld	r2,r0
    and	#3,r0
    mov.b	r0,@r7
    add	#1,r7
    mov.b	@r3,r1
    extu.b	r1,r1
    mov	#-5,r2
    mov	r1,r0
    shld	r2,r0
    and	#1,r0
    mov.b	r0,@r7
    mov	#0,r0
    bra	.LFUN_8c1f2b60_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f2b60_80:
    mov	#-1,r0
.LFUN_8c1f2b60_82:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f2b60_90:
    .long	FUN_8c1f2d00
    .balign 32
    .size FUN_8c1f2b60,.-FUN_8c1f2b60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f4020,"ax",@progbits
    .align 5
    .global FUN_8c1f4020
    .type FUN_8c1f4020,@function
FUN_8c1f4020:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4020_74,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f4020_78,r1
    mov	r14,r4
    mov	r8,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_8c1f4020_60
    mov.l	@r8,r0
    cmp/eq	#14,r0
    bf	.LFUN_8c1f4020_60
    mov.w	@r14,r1
    mov	r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#2,r1
    mov.w	@r1,r2
    mov.w	.LFUN_8c1f4020_70,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#4,r1
    mov.w	@r1,r1
    mov	r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#6,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#7,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f4020_60
    mov	#1,r0
    bra	.LFUN_8c1f4020_62
    nop
.LFUN_8c1f4020_60:
    mov	#0,r0
.LFUN_8c1f4020_62:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4020_70:
    .short	0x00c0
    nop
.LFUN_8c1f4020_74:
    .long	FUN_8c1f24e0_us
.LFUN_8c1f4020_78:
    .long	FUN_8c1f2b60
    .balign 32
    .size FUN_8c1f4020,.-FUN_8c1f4020
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f70e0,"ax",@progbits
    .align 5
    .global FUN_8c1f70e0
    .type FUN_8c1f70e0,@function
FUN_8c1f70e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r6,r0
    mov.l	@(8,r5),r6
    add	#8,r6
    mov	r6,r2
    mov.b	@r2+,r1
    extu.b	r1,r7
    mov.b	@r2,r1
    extu.b	r1,r1
    shll8	r1
    mov.l	.LFUN_8c1f70e0_174,r2
    or	r2,r1
    or	r1,r7
    mov	r6,r1
    add	#3,r1
    mov.l	.LFUN_8c1f70e0_178,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_8c1f70e0_3c
    mov.l	.LFUN_8c1f70e0_17c,r1
    and	r1,r7
    mov.l	.LFUN_8c1f70e0_180,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f70e0_66
    nop
.LFUN_8c1f70e0_3c:
    mov	r6,r1
    add	#3,r1
    mov.l	.LFUN_8c1f70e0_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c1f70e0_5a
    mov.l	.LFUN_8c1f70e0_188,r1
    or	r1,r7
    mov.l	.LFUN_8c1f70e0_180,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f70e0_66
    nop
.LFUN_8c1f70e0_5a:
    mov.l	.LFUN_8c1f70e0_180,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f70e0_66
    mov.l	.LFUN_8c1f70e0_17c,r1
    and	r1,r7
.LFUN_8c1f70e0_66:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_8c1f70e0_178,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_8c1f70e0_86
    mov.l	.LFUN_8c1f70e0_18c,r1
    and	r1,r7
    mov.l	.LFUN_8c1f70e0_190,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f70e0_b0
    nop
.LFUN_8c1f70e0_86:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_8c1f70e0_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c1f70e0_a4
    mov.l	.LFUN_8c1f70e0_194,r1
    or	r1,r7
    mov.l	.LFUN_8c1f70e0_190,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f70e0_b0
    nop
.LFUN_8c1f70e0_a4:
    mov.l	.LFUN_8c1f70e0_190,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f70e0_b0
    mov.l	.LFUN_8c1f70e0_18c,r1
    and	r1,r7
.LFUN_8c1f70e0_b0:
    mov.l	.LFUN_8c1f70e0_198,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f70e0_ba
    not	r7,r7
.LFUN_8c1f70e0_ba:
    mov.l	r7,@(8,r4)
    mov	r4,r3
    add	#24,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f70e0_194,r1
    tst	r1,r2
    bt	.LFUN_8c1f70e0_d4
    mov	r6,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_8c1f70e0_d6
    nop
.LFUN_8c1f70e0_d4:
    mov	#0,r1
.LFUN_8c1f70e0_d6:
    mov.w	r1,@r3
    mov	r4,r3
    add	#26,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f70e0_188,r1
    tst	r1,r2
    bt	.LFUN_8c1f70e0_f0
    mov	r6,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_8c1f70e0_f2
    nop
.LFUN_8c1f70e0_f0:
    mov	#0,r1
.LFUN_8c1f70e0_f2:
    mov.w	r1,@r3
    mov	r4,r3
    add	#28,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f70e0_19c,r1
    tst	r1,r2
    bt	.LFUN_8c1f70e0_10e
    mov	r6,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f70e0_110
    nop
.LFUN_8c1f70e0_10e:
    mov	#0,r1
.LFUN_8c1f70e0_110:
    mov.w	r1,@r3
    mov	r4,r3
    add	#30,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f70e0_1a0,r1
    tst	r1,r2
    bt	.LFUN_8c1f70e0_12c
    mov	r6,r1
    add	#5,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f70e0_12e
    nop
.LFUN_8c1f70e0_12c:
    mov	#0,r1
.LFUN_8c1f70e0_12e:
    mov.w	r1,@r3
    mov	r4,r3
    add	#32,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f70e0_1a4,r1
    tst	r1,r2
    bt	.LFUN_8c1f70e0_14a
    mov	r6,r1
    add	#6,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f70e0_14c
    nop
.LFUN_8c1f70e0_14a:
    mov	#0,r1
.LFUN_8c1f70e0_14c:
    mov.w	r1,@r3
    mov	r4,r3
    add	#34,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f70e0_1a8,r1
    tst	r1,r2
    bt	.LFUN_8c1f70e0_168
    mov	r6,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f70e0_16a
    nop
.LFUN_8c1f70e0_168:
    mov	#0,r1
.LFUN_8c1f70e0_16a:
    mov.w	r1,@r3
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f70e0_174:
    .long	0xffff0000
.LFUN_8c1f70e0_178:
    .long	_DAT_8c30e5c9
.LFUN_8c1f70e0_17c:
    .long	0xfffdffff
.LFUN_8c1f70e0_180:
    .long	_DAT_8c2bceb4
.LFUN_8c1f70e0_184:
    .long	_DAT_8c30e5c8
.LFUN_8c1f70e0_188:
    .long	0x00020000
.LFUN_8c1f70e0_18c:
    .long	0xfffeffff
.LFUN_8c1f70e0_190:
    .long	_DAT_8c2bcecc
.LFUN_8c1f70e0_194:
    .long	0x00010000
.LFUN_8c1f70e0_198:
    .long	_DAT_8c30e5d0
.LFUN_8c1f70e0_19c:
    .long	0x00040000
.LFUN_8c1f70e0_1a0:
    .long	0x00080000
.LFUN_8c1f70e0_1a4:
    .long	0x00100000
.LFUN_8c1f70e0_1a8:
    .long	0x00200000
    .balign 32
    .size FUN_8c1f70e0,.-FUN_8c1f70e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f72e0,"ax",@progbits
    .align 5
    .global FUN_8c1f72e0
    .type FUN_8c1f72e0,@function
FUN_8c1f72e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.l	@r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f72e0_2e
    mov	r14,r4
    mov.l	.LFUN_8c1f72e0_80,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c1f72e0_2e
    mov	#0,r1
    mov.l	r1,@(4,r8)
    mov.l	r1,@r8
    bra	.LFUN_8c1f72e0_6e
    nop
.LFUN_8c1f72e0_2e:
    mov.l	.LFUN_8c1f72e0_84,r1
    mov	#5,r4
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c1f72e0_60
    mov.l	.LFUN_8c1f72e0_88,r1
    mov.l	@r14,r4
    jsr	@r1
    nop
    mov.l	r0,@(4,r8)
    bra	.LFUN_8c1f72e0_64
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f72e0_60:
    mov.l	@r14,r1
    mov.l	r1,@(4,r8)
.LFUN_8c1f72e0_64:
    mov.l	@(4,r8),r1
    mov.l	r1,@r8
    mov	r9,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f72e0_6e:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f72e0_80:
    .long	FUN_8c1f2d40
.LFUN_8c1f72e0_84:
    .long	FUN_8c1f2ee0
.LFUN_8c1f72e0_88:
    .long	FUN_8c1f72a0
    .balign 32
    .size FUN_8c1f72e0,.-FUN_8c1f72e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f7460,"ax",@progbits
    .align 5
    .global FUN_8c1f7460
    .type FUN_8c1f7460,@function
FUN_8c1f7460:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#0,r11
    mov.l	.LFUN_8c1f7460_128,r13
    mov.l	.LFUN_8c1f7460_12c,r12
.LFUN_8c1f7460_18:
    mov.l	.LFUN_8c1f7460_130,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	.LFUN_8c1f7460_134,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov	#52,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_8c1f7460_138,r1
    mov	r2,r8
    add	r1,r8
    mov.l	r9,@(48,r8)
    mov.l	@(8,r8),r1
    mov.l	r1,@(44,r8)
    mov	r8,r4
    mov	r9,r5
    mov	r10,r6
    jsr	@r13
    nop
    mov	r0,r2
    mov.l	.LFUN_8c1f7460_13c,r1
    mov	r11,r0
    shll2	r0
    mov.l	r2,@(r0,r1)
    mov	r11,r4
    mov	#6,r5
    mov.l	.LFUN_8c1f7460_140,r1
    jsr	@r1
    nop
    sts	fpul,r3
    mov	#6,r1
    mul.l	r1,r3
    sts	macl,r1
    cmp/eq	r1,r11
    bf	.LFUN_8c1f7460_100
    mov.l	@r9,r0
    tst	#33,r0
    bt	.LFUN_8c1f7460_a0
    mov	r10,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f7460_a0
    mov	r10,r1
    add	#4,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c1f7460_a0
    mov.l	.LFUN_8c1f7460_144,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r8,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r12
    nop
    bra	.LFUN_8c1f7460_a8
    nop
    nop
    nop
.LFUN_8c1f7460_a0:
    mov.l	.LFUN_8c1f7460_148,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c1f7460_a8:
    mov.l	@(8,r8),r7
    not	r7,r2
    mov.l	r2,@(12,r8)
    mov.l	.LFUN_8c1f7460_14c,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f7460_cc
    mov.l	@(44,r8),r1
    mov	r7,r3
    xor	r1,r3
    mov	r3,r1
    and	r7,r1
    mov.l	r1,@(16,r8)
    mov	r3,r1
    and	r2,r1
    mov.l	r1,@(20,r8)
    bra	.LFUN_8c1f7460_106
    nop
.LFUN_8c1f7460_cc:
    mov.l	@(8,r8),r2
    mov.l	@(44,r8),r1
    mov	r2,r3
    xor	r1,r3
    not	r3,r3
    mov	r3,r1
    or	r2,r1
    mov.l	r1,@(16,r8)
    mov.l	@(12,r8),r1
    or	r3,r1
    mov.l	r1,@(20,r8)
    bra	.LFUN_8c1f7460_106
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f7460_100:
    mov	r9,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f7460_106:
    add	#1,r11
    mov	#23,r1
    cmp/gt	r1,r11
    bt	.LFUN_8c1f7460_112
    bra	.LFUN_8c1f7460_18
    nop
.LFUN_8c1f7460_112:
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
.LFUN_8c1f7460_128:
    .long	FUN_8c1f7700
.LFUN_8c1f7460_12c:
    .long	FUN_8c1f70e0
.LFUN_8c1f7460_130:
    .long	_kdGetDevice
.LFUN_8c1f7460_134:
    .long	FUN_8c1f24e0_us
.LFUN_8c1f7460_138:
    .long	_DAT_8c30e0e8
.LFUN_8c1f7460_13c:
    .long	_DAT_8c30e088
.LFUN_8c1f7460_140:
    .long	___sdivsi3_i4
.LFUN_8c1f7460_144:
    .long	FUN_8c1f72e0
.LFUN_8c1f7460_148:
    .long	FUN_8c1f7060
.LFUN_8c1f7460_14c:
    .long	_DAT_8c30e5d0
    .balign 32
    .size FUN_8c1f7460,.-FUN_8c1f7460
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c20df60,"ax",@progbits
    .align 5
    .global FUN_8c20df60
    .type FUN_8c20df60,@function
FUN_8c20df60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20df60_7c,r1
    mov.l	@(60,r1),r5
    mov.l	.LFUN_8c20df60_80,r8
    mov	#104,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c20df60_84,r9
    mov.l	@(0,r9),r5
    mov	#108,r4
    jsr	@r8
    nop
    mov.l	@(8,r9),r5
    mov	#92,r4
    jsr	@r8
    nop
    mov.l	@(12,r9),r5
    mov	#76,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c20df60_88,r10
    mov.l	@(4,r10),r5
    mov.w	.LFUN_8c20df60_74,r4
    jsr	@r8
    nop
    mov.l	@(8,r10),r5
    mov.w	.LFUN_8c20df60_76,r4
    jsr	@r8
    nop
    mov.l	@(20,r9),r5
    mov	#72,r4
    jsr	@r8
    nop
    mov.l	@(16,r9),r5
    mov	#-2,r1
    and	r1,r5
    mov	#68,r4
    jsr	@r8
    nop
    mov.l	@(12,r10),r0
    or	#8,r0
    mov.w	.LFUN_8c20df60_78,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20df60_74:
    .short	0x0118
.LFUN_8c20df60_76:
    .short	0x00f4
.LFUN_8c20df60_78:
    .short	0x00e8
    nop
.LFUN_8c20df60_7c:
    .long	_DAT_8c316d0c
.LFUN_8c20df60_80:
    .long	FUN_8c217520
.LFUN_8c20df60_84:
    .long	_DAT_8c316d4c
.LFUN_8c20df60_88:
    .long	_DAT_8c316d8c
    .balign 32
    .size FUN_8c20df60,.-FUN_8c20df60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c20e000,"ax",@progbits
    .align 5
    .global FUN_8c20e000
    .type FUN_8c20e000,@function
FUN_8c20e000:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20e000_18,r1
    mov.l	@(56,r1),r2
    mov	r1,r3
.LFUN_8c20e000_a:
    mov.l	@(56,r3),r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20e000_a
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20e000_18:
    .long	_DAT_8c316dcc
    .balign 32
    .size FUN_8c20e000,.-FUN_8c20e000
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c20e500,"ax",@progbits
    .align 5
    .global FUN_8c20e500
    .type FUN_8c20e500,@function
FUN_8c20e500:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20e500_78,r12
    mov.l	@(16,r12),r5
    mov	#-2,r10
    and	r10,r5
    mov.l	.LFUN_8c20e500_7c,r8
    mov	#68,r4
    jsr	@r8
    nop
    mov.w	.LFUN_8c20e500_74,r11
    mov.l	.LFUN_8c20e500_80,r9
    mov.l	@(12,r9),r0
    or	#8,r0
    mov	r11,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c20e500_84,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c20e500_88,r1
    jsr	@r1
    nop
    mov.l	@(16,r12),r5
    and	r10,r5
    mov	#68,r4
    jsr	@r8
    nop
    mov.l	@(12,r9),r0
    or	#8,r0
    mov	r11,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c20e500_8c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c20e500_90,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov	#0,r0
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
.LFUN_8c20e500_74:
    .short	0x00e8
    nop
.LFUN_8c20e500_78:
    .long	_DAT_8c316d4c
.LFUN_8c20e500_7c:
    .long	FUN_8c217520
.LFUN_8c20e500_80:
    .long	_DAT_8c316d8c
.LFUN_8c20e500_84:
    .long	_kmiDiscardRenderPipeline
.LFUN_8c20e500_88:
    .long	FUN_8c215140
.LFUN_8c20e500_8c:
    .long	FUN_8c20e000
.LFUN_8c20e500_90:
    .long	_DAT_8c316d0c
    .balign 32
    .size FUN_8c20e500,.-FUN_8c20e500
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c20e5a0,"ax",@progbits
    .align 5
    .global FUN_8c20e5a0
    .type FUN_8c20e5a0,@function
FUN_8c20e5a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    mov	#0,r11
    mov.l	.LFUN_8c20e5a0_1a8,r3
    mov	r3,r7
    add	#64,r7
    mov.l	@(28,r7),r1
    mov	r4,r2
    add	r1,r2
    mov	#10,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c20e5a0_60
    mov.l	@(20,r7),r1
    cmp/eq	r4,r1
    bt	.LFUN_8c20e5a0_62
    mov.l	r4,@(20,r7)
    mov.w	.LFUN_8c20e5a0_196,r1
    add	r1,r3
    mov.l	@(28,r7),r1
    mov.l	@(20,r7),r2
    add	r2,r1
    mov.l	r1,@(16,r3)
    mov.l	@(16,r3),r5
    mov.l	.LFUN_8c20e5a0_1ac,r1
    mov.w	.LFUN_8c20e5a0_198,r4
    jsr	@r1
    nop
    bra	.LFUN_8c20e5a0_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20e5a0_60:
    mov	#18,r11
.LFUN_8c20e5a0_62:
    mov.l	.LFUN_8c20e5a0_1b0,r2
    mov.l	@(32,r2),r1
    add	r9,r1
    cmp/pl	r1
    bt	.LFUN_8c20e5a0_78
    mov.l	@(36,r2),r1
    add	r9,r1
    cmp/pl	r1
    bt	.LFUN_8c20e5a0_78
    bra	.LFUN_8c20e5a0_180
    nop
.LFUN_8c20e5a0_78:
    mov.l	.LFUN_8c20e5a0_1a8,r10
    mov	r10,r8
    add	#64,r8
    mov.l	@(24,r8),r1
    cmp/eq	r9,r1
    bt	.LFUN_8c20e5a0_170
    mov.w	.LFUN_8c20e5a0_196,r1
    mov	r10,r3
    add	r1,r3
    mov.l	@(32,r8),r1
    mov	r9,r2
    add	r1,r2
    mov.l	@(36,r8),r1
    add	r9,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(20,r3)
    mov.l	@(20,r3),r5
    mov.l	.LFUN_8c20e5a0_1ac,r1
    mov.w	.LFUN_8c20e5a0_19a,r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c20e5a0_19c,r0
    mov.l	@(r0,r10),r2
    mov.l	.LFUN_8c20e5a0_1b4,r1
    mov	r2,r3
    and	r1,r3
    cmp/pl	r9
    bf	.LFUN_8c20e5a0_100
    mov.l	@(8,r8),r7
    mov.l	@(0,r8),r1
    cmp/ge	r9,r1
    bt	.LFUN_8c20e5a0_c0
    sub	r9,r7
    bra	.LFUN_8c20e5a0_c6
    nop
.LFUN_8c20e5a0_c0:
    mov.l	.LFUN_8c20e5a0_1b0,r1
    mov.l	@(0,r1),r1
    sub	r1,r7
.LFUN_8c20e5a0_c6:
    mov	r7,r2
    add	r9,r2
    mov.l	.LFUN_8c20e5a0_1b0,r6
    mov.l	@(8,r6),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c20e5a0_da
    mov.l	@(8,r6),r2
    mov.l	@(0,r6),r1
    mov	r2,r7
    sub	r1,r7
.LFUN_8c20e5a0_da:
    mov.l	.LFUN_8c20e5a0_1b0,r2
    mov.l	@(8,r2),r1
    cmp/hs	r7,r1
    bt	.LFUN_8c20e5a0_13a
    mov.l	r7,@(8,r2)
    bra	.LFUN_8c20e5a0_13a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20e5a0_100:
    mov.l	.LFUN_8c20e5a0_1a8,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c20e5a0_110
    mov.w	.LFUN_8c20e5a0_19e,r7
    bra	.LFUN_8c20e5a0_13a
    nop
.LFUN_8c20e5a0_110:
    mov.l	.LFUN_8c20e5a0_1a8,r2
    mov.l	@(36,r2),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c20e5a0_138
    mov.l	@(52,r2),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LFUN_8c20e5a0_1a0,r1
    add	r2,r1
    mov.l	@(r0,r1),r1
    mov	r1,r2
    shll	r2
    subc	r2,r2
    sub	r2,r1
    mov	r1,r7
    shar	r7
    add	#-2,r7
    bra	.LFUN_8c20e5a0_13a
    nop
.LFUN_8c20e5a0_138:
    mov.w	.LFUN_8c20e5a0_1a2,r7
.LFUN_8c20e5a0_13a:
    mov.l	.LFUN_8c20e5a0_1a8,r8
    mov	r8,r1
    add	#64,r1
    mov.l	r9,@(24,r1)
    mov.w	.LFUN_8c20e5a0_1a4,r1
    add	r1,r8
    mov.w	.LFUN_8c20e5a0_1a6,r1
    and	r7,r1
    shll8	r1
    shll2	r1
    or	r3,r1
    mov.l	r1,@(8,r8)
    mov.l	@(16,r8),r5
    mov	#-2,r1
    and	r1,r5
    mov.l	.LFUN_8c20e5a0_1ac,r9
    mov	#68,r4
    jsr	@r9
    nop
    mov.l	@(8,r8),r5
    mov	#92,r4
    jsr	@r9
    nop
    mov.l	@(16,r8),r5
    mov	#68,r4
    jsr	@r9
    nop
.LFUN_8c20e5a0_170:
    bra	.LFUN_8c20e5a0_182
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20e5a0_180:
    mov	#18,r11
.LFUN_8c20e5a0_182:
    mov	r11,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20e5a0_196:
    .short	0x02fc
.LFUN_8c20e5a0_198:
    .short	0x00ec
.LFUN_8c20e5a0_19a:
    .short	0x00f0
.LFUN_8c20e5a0_19c:
    .short	0x02c4
.LFUN_8c20e5a0_19e:
    .short	0x01de
.LFUN_8c20e5a0_1a0:
    .short	0x04dc
.LFUN_8c20e5a0_1a2:
    .short	0x00ee
.LFUN_8c20e5a0_1a4:
    .short	0x02bc
.LFUN_8c20e5a0_1a6:
    .short	0x03ff
.LFUN_8c20e5a0_1a8:
    .long	_kmiDeviceExtension
.LFUN_8c20e5a0_1ac:
    .long	FUN_8c217520
.LFUN_8c20e5a0_1b0:
    .long	_DAT_8c316ad0
.LFUN_8c20e5a0_1b4:
    .long	0xfff003ff
    .balign 32, 0
    .size FUN_8c20e5a0,.-FUN_8c20e5a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c20f620,"ax",@progbits
    .align 5
    .global FUN_8c20f620
    .type FUN_8c20f620,@function
FUN_8c20f620:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r3
    mov	#0,r8
    mov.l	.LFUN_8c20f620_190,r1
    mov	r7,r2
    and	r1,r2
    extu.b	r7,r7
    mov.w	.LFUN_8c20f620_182,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_20
    mov.w	.LFUN_8c20f620_184,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_26
.LFUN_8c20f620_20:
    mov	#3,r1
    bra	.LFUN_8c20f620_28
    nop
.LFUN_8c20f620_26:
    mov	#2,r1
.LFUN_8c20f620_28:
    mov.l	r1,@r4
    mov.w	.LFUN_8c20f620_186,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_36
    mov.w	.LFUN_8c20f620_188,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_60
.LFUN_8c20f620_36:
    mov.l	.LFUN_8c20f620_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c20f620_48
    mov.l	r0,@(4,r4)
    bra	.LFUN_8c20f620_4c
    nop
.LFUN_8c20f620_48:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_8c20f620_4c:
    mov.l	.LFUN_8c20f620_198,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_8c20f620_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f620_60:
    mov.w	.LFUN_8c20f620_18a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_6c
    mov.w	.LFUN_8c20f620_18c,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_a0
.LFUN_8c20f620_6c:
    mov.l	.LFUN_8c20f620_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c20f620_7e
    mov.l	r0,@(4,r4)
    bra	.LFUN_8c20f620_82
    nop
.LFUN_8c20f620_7e:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_8c20f620_82:
    mov.l	.LFUN_8c20f620_19c,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_8c20f620_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f620_a0:
    mov	#1,r1
    mov.l	r1,@(4,r4)
    mov	#4,r1
    cmp/hi	r1,r7
    bt	.LFUN_8c20f620_160
    mova	.LFUN_8c20f620_b4,r0
    mov.b	@(r0,r7),r1
    extu.b	r1,r1
    braf	r1
    nop
.LFUN_8c20f620_b4:
    .long	0x6c4c2c06
    .long	0xe100008c
    .long	0xa0501412
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d12f
    .long	0x0009a03d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d128
    .long	0x0009a02d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d121
    .long	0x0009a01d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d11a
    .long	0x0009a00d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c20f620_160:
    mov	#4,r8
.LFUN_8c20f620_162:
    mov.l	r5,@(12,r4)
    mov.l	r3,@(16,r4)
    mov	r5,r0
    cmp/eq	#64,r0
    bt	.LFUN_8c20f620_1fe
    mov	#64,r1
    cmp/gt	r1,r5
    bt	.LFUN_8c20f620_1e0
    cmp/eq	#16,r0
    bt	.LFUN_8c20f620_1fe
    mov	#16,r1
    cmp/gt	r1,r5
    bt	.LFUN_8c20f620_1c0
    cmp/eq	#8,r0
    bra	.LFUN_8c20f620_1fa
    nop
.LFUN_8c20f620_182:
    .short	0x1000
.LFUN_8c20f620_184:
    .short	0x1100
.LFUN_8c20f620_186:
    .short	0x0500
.LFUN_8c20f620_188:
    .short	0x0600
.LFUN_8c20f620_18a:
    .short	0x0700
.LFUN_8c20f620_18c:
    .short	0x0800
    nop
.LFUN_8c20f620_190:
    .long	0x0000ff00
.LFUN_8c20f620_194:
    .long	_kmiHardwareResource
.LFUN_8c20f620_198:
    .long	0x28000000
.LFUN_8c20f620_19c:
    .long	0x30000000
.LFUN_8c20f620_1a0:
    .long	0x08000000
.LFUN_8c20f620_1a4:
    .long	0x10000000
.LFUN_8c20f620_1a8:
    .long	0x18000000
.LFUN_8c20f620_1ac:
    .long	0x20000000
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f620_1c0:
    mov	r5,r0
    cmp/eq	#32,r0
    bra	.LFUN_8c20f620_1fa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f620_1e0:
    mov.w	.LFUN_8c20f620_250,r1
    cmp/eq	r1,r5
    bt	.LFUN_8c20f620_1fe
    cmp/gt	r1,r5
    bt	.LFUN_8c20f620_1f0
    add	#-128,r1
    bra	.LFUN_8c20f620_1f8
    nop
.LFUN_8c20f620_1f0:
    mov.w	.LFUN_8c20f620_252,r1
    cmp/eq	r1,r5
    bt	.LFUN_8c20f620_1fe
    mov.w	.LFUN_8c20f620_254,r1
.LFUN_8c20f620_1f8:
    cmp/eq	r1,r5
.LFUN_8c20f620_1fa:
    bt	.LFUN_8c20f620_1fe
    mov	#4,r8
.LFUN_8c20f620_1fe:
    mov	r3,r0
    cmp/eq	#64,r0
    bt	.LFUN_8c20f620_26e
    mov	#64,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c20f620_240
    cmp/eq	#16,r0
    bt	.LFUN_8c20f620_26e
    mov	#16,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c20f620_21a
    cmp/eq	#8,r0
    bra	.LFUN_8c20f620_26a
    nop
.LFUN_8c20f620_21a:
    mov	r3,r0
    cmp/eq	#32,r0
    bra	.LFUN_8c20f620_26a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f620_240:
    mov.w	.LFUN_8c20f620_250,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c20f620_26e
    cmp/gt	r1,r3
    bt	.LFUN_8c20f620_260
    add	#-128,r1
    bra	.LFUN_8c20f620_268
    nop
.LFUN_8c20f620_250:
    .short	0x0100
.LFUN_8c20f620_252:
    .short	0x0200
.LFUN_8c20f620_254:
    .short	0x0400
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f620_260:
    mov.w	.LFUN_8c20f620_340,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c20f620_26e
    mov.w	.LFUN_8c20f620_342,r1
.LFUN_8c20f620_268:
    cmp/eq	r1,r3
.LFUN_8c20f620_26a:
    bt	.LFUN_8c20f620_26e
    mov	#4,r8
.LFUN_8c20f620_26e:
    mov.w	.LFUN_8c20f620_344,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_292
    mov.w	.LFUN_8c20f620_346,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_292
    mov.w	.LFUN_8c20f620_348,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_292
    mov.w	.LFUN_8c20f620_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_292
    mov.w	.LFUN_8c20f620_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_292
    cmp/eq	r3,r5
    bt	.LFUN_8c20f620_292
    mov	#4,r8
.LFUN_8c20f620_292:
    mov	#0,r1
    mov.l	r1,@(24,r4)
    mov.w	.LFUN_8c20f620_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2ba
    mov.w	.LFUN_8c20f620_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2ba
    mov.w	.LFUN_8c20f620_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2ba
    mov.w	.LFUN_8c20f620_350,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2ba
    mov.w	.LFUN_8c20f620_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2ba
    mov.w	.LFUN_8c20f620_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_2c0
.LFUN_8c20f620_2ba:
    mov.l	@(24,r4),r0
    or	#1,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f620_2c0:
    mov.w	.LFUN_8c20f620_356,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2de
    mov.w	.LFUN_8c20f620_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2de
    mov.w	.LFUN_8c20f620_358,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2de
    mov.w	.LFUN_8c20f620_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2de
    mov.w	.LFUN_8c20f620_348,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_2e4
.LFUN_8c20f620_2de:
    mov.l	@(24,r4),r0
    or	#4,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f620_2e4:
    mov.w	.LFUN_8c20f620_35a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2fc
    mov.w	.LFUN_8c20f620_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2fc
    mov.w	.LFUN_8c20f620_35c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_2fc
    mov.w	.LFUN_8c20f620_350,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_302
.LFUN_8c20f620_2fc:
    mov.l	@(24,r4),r0
    or	#12,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f620_302:
    mov.w	.LFUN_8c20f620_346,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_30e
    mov.l	@(24,r4),r0
    or	#16,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f620_30e:
    mov.w	.LFUN_8c20f620_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_326
    mov.w	.LFUN_8c20f620_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_326
    mov.w	.LFUN_8c20f620_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f620_326
    mov.w	.LFUN_8c20f620_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f620_32c
.LFUN_8c20f620_326:
    mov.l	@(24,r4),r0
    or	#36,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f620_32c:
    mov.l	.LFUN_8c20f620_360,r1
    jsr	@r1
    nop
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20f620_340:
    .short	0x0200
.LFUN_8c20f620_342:
    .short	0x0400
.LFUN_8c20f620_344:
    .short	0x0900
.LFUN_8c20f620_346:
    .short	0x0b00
.LFUN_8c20f620_348:
    .short	0x0d00
.LFUN_8c20f620_34a:
    .short	0x0500
.LFUN_8c20f620_34c:
    .short	0x0700
.LFUN_8c20f620_34e:
    .short	0x0f00
.LFUN_8c20f620_350:
    .short	0x1100
.LFUN_8c20f620_352:
    .short	0x0600
.LFUN_8c20f620_354:
    .short	0x0800
.LFUN_8c20f620_356:
    .short	0x0e00
.LFUN_8c20f620_358:
    .short	0x0100
.LFUN_8c20f620_35a:
    .short	0x0300
.LFUN_8c20f620_35c:
    .short	0x1000
    nop
.LFUN_8c20f620_360:
    .long	FUN_8c20ff20
    .balign 32
    .size FUN_8c20f620,.-FUN_8c20f620
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210160,"ax",@progbits
    .align 5
    .global FUN_8c210160
    .type FUN_8c210160,@function
FUN_8c210160:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	@(12,r8),r11
    mov	r11,r7
    shlr	r7
    mov.l	@(16,r8),r10
    mov	r10,r2
    shlr	r2
    mul.l	r2,r7
    sts	macl,r9
    mov.l	.LFUN_8c210160_a0,r1
    mov	r11,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov	r0,r5
    mov.l	@(24,r8),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c210160_80
    mov	r11,r7
    shlr2	r7
    mov	r10,r2
    shlr2	r2
    mov	r2,r3
    cmp/hi	r7,r2
    bf	.LFUN_8c210160_44
    mov	r7,r3
.LFUN_8c210160_44:
    mov	#1,r1
    mov	r1,r6
    cmp/hi	r1,r3
    bf	.LFUN_8c210160_5c
.LFUN_8c210160_4c:
    mul.l	r2,r7
    sts	macl,r1
    add	r1,r9
    shlr	r7
    shlr	r2
    shlr	r3
    cmp/hi	r6,r3
    bt	.LFUN_8c210160_4c
.LFUN_8c210160_5c:
    cmp/eq	r2,r7
    bf	.LFUN_8c210160_66
    add	#2,r9
    bra	.LFUN_8c210160_6c
    nop
.LFUN_8c210160_66:
    mul.l	r2,r7
    sts	macl,r1
    add	r1,r9
.LFUN_8c210160_6c:
    add	#10,r9
    mov.l	.LFUN_8c210160_a4,r1
    bra	.LFUN_8c210160_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210160_80:
    mov.l	.LFUN_8c210160_a8,r1
.LFUN_8c210160_82:
    mov	r5,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    add	r1,r9
    mov	r9,r0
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
.LFUN_8c210160_a0:
    .long	FUN_8c20fd20
.LFUN_8c210160_a4:
    .long	_DAT_8c23beec+112
.LFUN_8c210160_a8:
    .long	_DAT_8c23beec+84
    .balign 32
    .size FUN_8c210160,.-FUN_8c210160
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210220,"ax",@progbits
    .align 5
    .global FUN_8c210220
    .type FUN_8c210220,@function
FUN_8c210220:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    add	#4,r8
    mov.l	.LFUN_8c210220_3c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c210220_40,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    add	#4,r6
    mov.l	.LFUN_8c210220_44,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c210220_3c:
    .long	FUN_8c20fd20
.LFUN_8c210220_40:
    .long	_DAT_8c23beec+228
.LFUN_8c210220_44:
    .long	FUN_8c217620
    .balign 32
    .size FUN_8c210220,.-FUN_8c210220
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210280,"ax",@progbits
    .align 5
    .global FUN_8c210280
    .type FUN_8c210280,@function
FUN_8c210280:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    add	#4,r8
    mov.l	.LFUN_8c210280_38,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c210280_3c,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov.l	.LFUN_8c210280_40,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210280_38:
    .long	FUN_8c20fd20
.LFUN_8c210280_3c:
    .long	_DAT_8c23beec+228
.LFUN_8c210280_40:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c210280,.-FUN_8c210280
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2102e0,"ax",@progbits
    .align 5
    .global FUN_8c2102e0
    .type FUN_8c2102e0,@function
FUN_8c2102e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_8c2102e0_74,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2102e0_3c
    mov.l	.LFUN_8c2102e0_78,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c2102e0_6e,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_8c2102e0_52
    nop
.LFUN_8c2102e0_3c:
    mov.l	.LFUN_8c2102e0_7c,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c2102e0_70,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c2102e0_52
    add	#16,r6
.LFUN_8c2102e0_52:
    mov.l	.LFUN_8c2102e0_80,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2102e0_6e:
    .short	0x080a
.LFUN_8c2102e0_70:
    .short	0x0800
    nop
.LFUN_8c2102e0_74:
    .long	FUN_8c20fd20
.LFUN_8c2102e0_78:
    .long	_DAT_8c23c054
.LFUN_8c2102e0_7c:
    .long	_DAT_8c23c028
.LFUN_8c2102e0_80:
    .long	FUN_8c217620
    .balign 32
    .size FUN_8c2102e0,.-FUN_8c2102e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210000_us,"ax",@progbits
    .align 5
    .global FUN_8c210000_us
    .type FUN_8c210000_us,@function
FUN_8c210000_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_8c210000_us_74,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c210000_us_3c
    mov.l	.LFUN_8c210000_us_78,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c210000_us_6e,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_8c210000_us_52
    nop
.LFUN_8c210000_us_3c:
    mov.l	.LFUN_8c210000_us_7c,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c210000_us_70,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c210000_us_52
    add	#16,r6
.LFUN_8c210000_us_52:
    mov.l	.LFUN_8c210000_us_80,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210000_us_6e:
    .short	0x080a
.LFUN_8c210000_us_70:
    .short	0x0800
    nop
.LFUN_8c210000_us_74:
    .long	FUN_8c20fd20
.LFUN_8c210000_us_78:
    .long	_DAT_8c23c054
.LFUN_8c210000_us_7c:
    .long	_DAT_8c23c028
.LFUN_8c210000_us_80:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c210000_us,.-FUN_8c210000_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210420,"ax",@progbits
    .align 5
    .global FUN_8c210420
    .type FUN_8c210420,@function
FUN_8c210420:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r7,r8
    mov	r5,r10
    mov	r4,r12
    mov.l	.LFUN_8c210420_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c210420_3e
    mov.l	.LFUN_8c210420_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c210420_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c210420_4a
    nop
.LFUN_8c210420_3e:
    mov.l	.LFUN_8c210420_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c210420_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c210420_4a:
    mov.l	.LFUN_8c210420_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    add	r9,r10
    mov.w	.LFUN_8c210420_7a,r1
    mov	r12,r4
    add	r1,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r8
    nop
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
.LFUN_8c210420_7a:
    .short	0x0800
.LFUN_8c210420_7c:
    .long	FUN_8c20fd20
.LFUN_8c210420_80:
    .long	_DAT_8c23beec+112
.LFUN_8c210420_84:
    .long	_DAT_8c23c054
.LFUN_8c210420_88:
    .long	_DAT_8c23beec+84
.LFUN_8c210420_8c:
    .long	_DAT_8c23c028
.LFUN_8c210420_90:
    .long	FUN_8c217620
    .balign 32
    .size FUN_8c210420,.-FUN_8c210420
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2104c0,"ax",@progbits
    .align 5
    .global FUN_8c2104c0
    .type FUN_8c2104c0,@function
FUN_8c2104c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r7,r8
    mov	r5,r10
    mov	r4,r12
    mov.l	.LFUN_8c2104c0_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2104c0_3e
    mov.l	.LFUN_8c2104c0_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2104c0_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c2104c0_4a
    nop
.LFUN_8c2104c0_3e:
    mov.l	.LFUN_8c2104c0_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2104c0_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c2104c0_4a:
    mov.l	.LFUN_8c2104c0_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    mov.w	.LFUN_8c2104c0_7a,r1
    add	r1,r10
    mov	r12,r4
    add	r9,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r8
    nop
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
.LFUN_8c2104c0_7a:
    .short	0x0800
.LFUN_8c2104c0_7c:
    .long	FUN_8c20fd20
.LFUN_8c2104c0_80:
    .long	_DAT_8c23beec+112
.LFUN_8c2104c0_84:
    .long	_DAT_8c23c054
.LFUN_8c2104c0_88:
    .long	_DAT_8c23beec+84
.LFUN_8c2104c0_8c:
    .long	_DAT_8c23c028
.LFUN_8c2104c0_90:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c2104c0,.-FUN_8c2104c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c220a40,"ax",@progbits
    .align 5
    .global FUN_8c220a40
    .type FUN_8c220a40,@function
FUN_8c220a40:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r6,r7
    mov.l	.LFUN_8c220a40_14c,r1
    mov	#0,r10
    mov.l	.LFUN_8c220a40_150,r11
    mov	r4,r12
    mov	r5,r13
    mov	r12,r6
    mov	r15,r14
.LFUN_8c220a40_20:
    mov.b	@r6+,r2
    mov	r2,r0
    mov.b	@(r0,r1),r3
    mov	r3,r0
    and	#8,r0
    tst	r0,r0
    bf.s	.LFUN_8c220a40_20
    mov	r2,r0
    cmp/eq	#45,r0
    bf	.LFUN_8c220a40_3a
    mov.b	@r6+,r2
    bra	.LFUN_8c220a40_42
    mov	#1,r10
.LFUN_8c220a40_3a:
    mov	r2,r0
    cmp/eq	#43,r0
    bf	.LFUN_8c220a40_42
    mov.b	@r6+,r2
.LFUN_8c220a40_42:
    tst	r7,r7
    bt.s	.LFUN_8c220a40_50
    mov	r2,r0
    mov	r7,r0
    cmp/eq	#16,r0
    bf.s	.LFUN_8c220a40_66
    mov	r2,r0
.LFUN_8c220a40_50:
    cmp/eq	#48,r0
    bf	.LFUN_8c220a40_66
    mov.b	@r6,r0
    cmp/eq	#120,r0
    bt.s	.LFUN_8c220a40_60
    cmp/eq	#88,r0
    bf.s	.LFUN_8c220a40_68
    tst	r7,r7
.LFUN_8c220a40_60:
    add	#1,r6
    mov	#16,r7
    mov.b	@r6+,r2
.LFUN_8c220a40_66:
    tst	r7,r7
.LFUN_8c220a40_68:
    bf.s	.LFUN_8c220a40_74
    mov	r2,r0
    cmp/eq	#48,r0
    bf.s	.LFUN_8c220a40_74
    mov	#10,r7
    mov	#8,r7
.LFUN_8c220a40_74:
    mov.l	.LFUN_8c220a40_154,r8
    tst	r10,r10
    bt	.LFUN_8c220a40_7c
    add	#1,r8
.LFUN_8c220a40_7c:
    mov	r8,r4
    jsr	@r11
    mov	r7,r5
    sts	fpul,r3
    mul.l	r7,r3
    mov	r8,r9
    mov	r8,r4
    sts	macl,r1
    mov	r7,r5
    jsr	@r11
    sub	r1,r9
    sts	fpul,r8
    mov.l	.LFUN_8c220a40_14c,r4
    mov	#0,r3
    bra	.LFUN_8c220a40_ca
    mov	#0,r5
    nop
    nop
.LFUN_8c220a40_a0:
    cmp/ge	r7,r2
    bt.s	.LFUN_8c220a40_100
    cmp/pz	r5
    bf.s	.LFUN_8c220a40_b6
    cmp/hi	r8,r3
    bt.s	.LFUN_8c220a40_b6
    cmp/eq	r8,r3
    bf.s	.LFUN_8c220a40_c0
    cmp/gt	r9,r2
    bf.s	.LFUN_8c220a40_c2
    mul.l	r7,r3
.LFUN_8c220a40_b6:
    bra	.LFUN_8c220a40_c8
    mov	#-1,r5
    nop
    nop
    nop
.LFUN_8c220a40_c0:
    mul.l	r7,r3
.LFUN_8c220a40_c2:
    sts	macl,r3
    mov	#1,r5
    add	r2,r3
.LFUN_8c220a40_c8:
    mov.b	@r6+,r2
.LFUN_8c220a40_ca:
    mov	r2,r0
    mov.b	@(r0,r4),r11
    mov	#4,r1
    and	r11,r1
    tst	r1,r1
    bt.s	.LFUN_8c220a40_dc
    mov	#3,r1
    bra	.LFUN_8c220a40_a0
    add	#-48,r2
.LFUN_8c220a40_dc:
    and	r11,r1
    tst	r1,r1
    bt.s	.LFUN_8c220a40_100
    mov	r11,r0
    and	#1,r0
    tst	r0,r0
    mov	r2,r0
    bt.s	.LFUN_8c220a40_f0
    add	#-87,r0
    add	#32,r0
.LFUN_8c220a40_f0:
    bra	.LFUN_8c220a40_a0
    mov	r0,r2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c220a40_100:
    cmp/pz	r5
    bt.s	.LFUN_8c220a40_120
    tst	r10,r10
    mov.l	.LFUN_8c220a40_154,r3
    bt	.LFUN_8c220a40_10c
    add	#1,r3
.LFUN_8c220a40_10c:
    mov.l	.LFUN_8c220a40_158,r2
    mov	#34,r1
    bra	.LFUN_8c220a40_124
    mov.l	r1,@r2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c220a40_120:
    bt	.LFUN_8c220a40_124
    neg	r3,r3
.LFUN_8c220a40_124:
    tst	r13,r13
    bt.s	.LFUN_8c220a40_138
    mov	r3,r0
    tst	r5,r5
    bt.s	.LFUN_8c220a40_134
    mov	r12,r4
    mov	r6,r4
    add	#-1,r4
.LFUN_8c220a40_134:
    mov.l	r4,@r13
    mov	r3,r0
.LFUN_8c220a40_138:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.LFUN_8c220a40_14c:
    .long	__ctype_+1
.LFUN_8c220a40_150:
    .long	___udivsi3_i4
.LFUN_8c220a40_154:
    .long	0x7fffffff
.LFUN_8c220a40_158:
    .long	_DAT_8c316ff4
    .balign 32, 0
    .size FUN_8c220a40,.-FUN_8c220a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2c00,"ax",@progbits
    .align 5
    .global FUN_8c1f2c00
    .type FUN_8c1f2c00,@function
FUN_8c1f2c00:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f2c00_50,r1
    mov	r5,r4
    mov	#8,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2c00_40
    mov	r0,r3
    mov.b	@r3+,r1
    mov.b	r1,@r8
    mov	r8,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r0,r1
    add	#2,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r0,r1
    add	#3,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov	#0,r0
    bra	.LFUN_8c1f2c00_42
    nop
.LFUN_8c1f2c00_40:
    mov	#-1,r0
.LFUN_8c1f2c00_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f2c00_50:
    .long	FUN_8c1f2d00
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
    mov.l	.LFUN_8c1f2c00_d0,r1
    mov	r5,r4
    mov	#32,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2c00_c0
    mov	r0,r1
    mov.b	@r1+,r2
    shll16	r2
    shll8	r2
    mov.b	@r1,r1
    extu.b	r1,r1
    shll16	r1
    or	r1,r2
    mov	r0,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r2
    mov	r0,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    or	r1,r2
    mov.l	r2,@r8
    mov	#0,r0
    bra	.LFUN_8c1f2c00_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f2c00_c0:
    mov	#-1,r0
.LFUN_8c1f2c00_c2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f2c00_d0:
    .long	FUN_8c1f2d00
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
    mov	r5,r4
    mov.w	.LFUN_8c1f2c00_118,r5
    mov.l	.LFUN_8c1f2c00_11c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2c00_10a
    mov.b	@r0+,r1
    extu.b	r1,r1
    mov.l	r1,@r8
    mov.b	@r0,r1
    extu.b	r1,r1
    mov.l	r1,@(4,r8)
    mov	#0,r0
    bra	.LFUN_8c1f2c00_10c
    nop
.LFUN_8c1f2c00_10a:
    mov	#-1,r0
.LFUN_8c1f2c00_10c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2c00_118:
    .short	0x0100
    nop
.LFUN_8c1f2c00_11c:
    .long	FUN_8c1f2d00
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r2
    mov	r5,r4
    mov	#9,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c1f2c00_134
    bra	.LFUN_8c1f2c00_2a0
    nop
.LFUN_8c1f2c00_134:
    mova	.LFUN_8c1f2c00_140,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
    nop
.LFUN_8c1f2c00_140:
    .long	0x002200e2
    .long	0x00820042
    .long	0x00c20062
    .long	0x010200a2
    .long	0x01420122
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd154
    .long	0xa09e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd14d
    .long	0xa08e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd146
    .long	0xa07e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd13f
    .long	0xa06e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd138
    .long	0xa05e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd131
    .long	0xa04e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd12a
    .long	0xa03e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd123
    .long	0xa02e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd11c
    .long	0xa01e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd115
    .long	0xa00e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c1f2c00_2a0:
    mov	#-1,r0
    bra	.LFUN_8c1f2c00_2a8
    nop
.LFUN_8c1f2c00_2a6:
    mov	#0,r0
.LFUN_8c1f2c00_2a8:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2c00_2b4:
    .long	FUN_8c1f4d40
.LFUN_8c1f2c00_2b8:
    .long	FUN_8c1f4ca0
.LFUN_8c1f2c00_2bc:
    .long	FUN_8c1f4e40
.LFUN_8c1f2c00_2c0:
    .long	FUN_8c1f4d80
.LFUN_8c1f2c00_2c4:
    .long	FUN_8c1f4e00
.LFUN_8c1f2c00_2c8:
    .long	FUN_8c1f4ce0
.LFUN_8c1f2c00_2cc:
    .long	FUN_8c1f4e80
.LFUN_8c1f2c00_2d0:
    .long	FUN_8c1f4ee0
.LFUN_8c1f2c00_2d4:
    .long	FUN_8c1f4f20
.LFUN_8c1f2c00_2d8:
    .long	FUN_8c1f4be0
    .balign 32
    .size FUN_8c1f2c00,.-FUN_8c1f2c00
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2ee0,"ax",@progbits
    .align 5
    .global FUN_8c1f2ee0
    .type FUN_8c1f2ee0,@function
FUN_8c1f2ee0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#9,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c1f2ee0_10
    bra	.LFUN_8c1f2ee0_180
    nop
.LFUN_8c1f2ee0_10:
    mova	.LFUN_8c1f2ee0_1c,r0
    add	r4,r4
    mov.w	@(r0,r4),r1
    braf	r1
    nop
    nop
.LFUN_8c1f2ee0_1c:
    .long	0x002600e6
    .long	0x00860046
    .long	0x00c60066
    .long	0x010600a6
    .long	0x01460126
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd152
    .long	0xa09c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd14b
    .long	0xa08c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd144
    .long	0xa07c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd13d
    .long	0xa06c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd136
    .long	0xa05c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd12f
    .long	0xa04c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd128
    .long	0xa03c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd121
    .long	0xa02c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd11a
    .long	0xa01c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd113
    .long	0xa00c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c1f2ee0_180:
    mov	#-1,r0
.LFUN_8c1f2ee0_182:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f2ee0_18c:
    .long	FUN_8c1f4d60
.LFUN_8c1f2ee0_190:
    .long	FUN_8c1f4cc0
.LFUN_8c1f2ee0_194:
    .long	FUN_8c1f4e60
.LFUN_8c1f2ee0_198:
    .long	FUN_8c1f4da0
.LFUN_8c1f2ee0_19c:
    .long	FUN_8c1f4e20
.LFUN_8c1f2ee0_1a0:
    .long	FUN_8c1f49a0
.LFUN_8c1f2ee0_1a4:
    .long	FUN_8c1f4ea0
.LFUN_8c1f2ee0_1a8:
    .long	FUN_8c1f4f00
.LFUN_8c1f2ee0_1ac:
    .long	FUN_8c1f4f40
.LFUN_8c1f2ee0_1b0:
    .long	FUN_8c1f4f80
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2ee0_1d0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2ee0_1d0:
    .long	_DAT_8c30c854
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2ee0_1f8,r2
    mov.l	@r2,r1
    mov.l	r1,@r4
    mov.l	@(4,r2),r1
    mov.l	r1,@r5
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2ee0_1f8:
    .long	_DAT_8c30c918
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2ee0_210,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f2ee0_210:
    .long	_DAT_8c30c890
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2ee0_234,r1
    add	#1,r4
    mov.l	r4,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2ee0_234:
    .long	_DAT_8c30c920
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2ee0_250,r1
    mov.l	r4,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f2ee0_250:
    .long	_DAT_8c30c93c
    .balign 32
    .size FUN_8c1f2ee0,.-FUN_8c1f2ee0
#endif

#endif
