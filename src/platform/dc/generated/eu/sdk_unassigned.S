#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c30c83c
.LFUN_8c1e1f60_74:
    .long	_DAT_8c2c1e1c
.LFUN_8c1e1f60_78:
    .long	_DAT_8c2c1e44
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
    .long	_DAT_8c30c834
.LFUN_8c1e1f60_98:
    .long	_DAT_8c30c8c8
    .balign 32
    .size FUN_8c1e1f60,.-FUN_8c1e1f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c2385c4
    .balign 32
    .size FUN_8c1ee9a0,.-FUN_8c1ee9a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1eea20,"ax",@progbits
    .align 5
    .global FUN_8c1eea20
    .type FUN_8c1eea20,@function
FUN_8c1eea20:
.LFUN_8c1eea20_0:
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
    .long	_DAT_8c26110c
.LFUN_8c1eea20_c4:
    .long	FUN_8c1f0b20
.LFUN_8c1eea20_c8:
    .long	FUN_8c1edb20
.LFUN_8c1eea20_cc:
    .long	FUN_8c1ee9a0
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
    mov.l	.LFUN_8c1eea20_f8,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1eea20_f8:
    .long	.LFUN_8c1eea20_0
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r6
    mov.l	.LFUN_8c1eea20_180,r1
    cmp/gt	r1,r6
    bt	.LFUN_8c1eea20_140
    mov.l	.LFUN_8c1eea20_184,r1
    mov	#-32,r4
    bra	.LFUN_8c1eea20_16a
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eea20_120:
    mov.w	.LFUN_8c1eea20_17c,r1
    mul.l	r1,r5
    sts	macl,r7
    mov.l	.LFUN_8c1eea20_188,r1
    mov	r8,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1eea20_184,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r8,r0
    bra	.LFUN_8c1eea20_170
    nop
    nop
.LFUN_8c1eea20_140:
    mov	#0,r2
    mov.l	.LFUN_8c1eea20_18c,r1
    mov.l	@r1,r1
    mov.l	@(24,r1),r8
    mov.l	@r1,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c1eea20_166
    mov.l	.LFUN_8c1eea20_18c,r1
    mov.l	@r1,r1
    mov.l	@r1,r3
.LFUN_8c1eea20_154:
    mov	r8,r1
    add	#76,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eea20_120
    add	#1,r2
    add	#96,r8
    cmp/ge	r3,r2
    bf	.LFUN_8c1eea20_154
.LFUN_8c1eea20_166:
    mov.l	.LFUN_8c1eea20_184,r1
    mov	#-9,r4
.LFUN_8c1eea20_16a:
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_8c1eea20_170:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eea20_17c:
    .short	0x0800
    nop
.LFUN_8c1eea20_180:
    .long	0x0000b05d
.LFUN_8c1eea20_184:
    .long	FUN_8c1edb20
.LFUN_8c1eea20_188:
    .long	FUN_8c1ee9a0
.LFUN_8c1eea20_18c:
    .long	_DAT_8c26110c
    .balign 32
    .size FUN_8c1eea20,.-FUN_8c1eea20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c26110c
.LFUN_8c1eec60_98:
    .long	FUN_8c1efe20
.LFUN_8c1eec60_9c:
    .long	FUN_8c1efcc0
    .size FUN_8c1eec60,.-FUN_8c1eec60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c26110c
    .balign 32
    .size FUN_8c1eed00,.-FUN_8c1eed00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c1f7ee0
.LFUN_8c1f2120_74:
    .long	0xa0000000
.LFUN_8c1f2120_78:
    .short	0x31e0
.LFUN_8c1f2120_7a:
    .short	0x8c1f
.LFUN_8c1f2120_7c:
    .long	0x0000c000
.LFUN_8c1f2120_80:
    .long	FUN_8c1f5360
.LFUN_8c1f2120_84:
    .long	FUN_8c1f1f60
.LFUN_8c1f2120_88:
    .long	_DAT_8c311f70
    .balign 32
    .size FUN_8c1f2120,.-FUN_8c1f2120
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c1f7ee0
.LFUN_8c1f21c0_80:
    .long	0xa0000000
.LFUN_8c1f21c0_84:
    .short	0x31e0
.LFUN_8c1f21c0_86:
    .short	0x8c1f
.LFUN_8c1f21c0_88:
    .long	FUN_8c1f4280
.LFUN_8c1f21c0_8c:
    .long	FUN_8c1f1f60
.LFUN_8c1f21c0_90:
    .long	_DAT_8c311f70
    .balign 32
    .size FUN_8c1f21c0,.-FUN_8c1f21c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c311c24
.LFUN_8c1f27a0_80:
    .long	_syChainDeleteHandler
.LFUN_8c1f27a0_84:
    .long	FUN_8c1f5bc0
.LFUN_8c1f27a0_88:
    .long	_memset
.LFUN_8c1f27a0_8c:
    .long	_DAT_8c311c38
    .balign 32
    .size FUN_8c1f27a0,.-FUN_8c1f27a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f3ec0,"ax",@progbits
    .align 5
    .global FUN_8c1f3ec0
    .type FUN_8c1f3ec0,@function
FUN_8c1f3ec0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3ec0_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f3ec0_18:
    .long	FUN_8c1f5e20
    .balign 32
    .size FUN_8c1f3ec0,.-FUN_8c1f3ec0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f3ee0,"ax",@progbits
    .align 5
    .global FUN_8c1f3ee0
    .type FUN_8c1f3ee0,@function
FUN_8c1f3ee0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3ee0_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f3ee0_18:
    .long	FUN_8c1f4c60
    .balign 32
    .size FUN_8c1f3ee0,.-FUN_8c1f3ee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f40e0,"ax",@progbits
    .align 5
    .global FUN_8c1f40e0
    .type FUN_8c1f40e0,@function
FUN_8c1f40e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f40e0_90,r1
    mov	r5,r4
    mov	#4,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f40e0_80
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
    bra	.LFUN_8c1f40e0_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f40e0_80:
    mov	#-1,r0
.LFUN_8c1f40e0_82:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f40e0_90:
    .long	FUN_8c1f2d00
    .balign 32
    .size FUN_8c1f40e0,.-FUN_8c1f40e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f8860,"ax",@progbits
    .align 5
    .global FUN_8c1f8860
    .type FUN_8c1f8860,@function
FUN_8c1f8860:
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
    bt	.LFUN_8c1f8860_2e
    mov	r14,r4
    mov.l	.LFUN_8c1f8860_80,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c1f8860_2e
    mov	#0,r1
    mov.l	r1,@(4,r8)
    mov.l	r1,@r8
    bra	.LFUN_8c1f8860_6e
    nop
.LFUN_8c1f8860_2e:
    mov.l	.LFUN_8c1f8860_84,r1
    mov	#5,r4
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c1f8860_60
    mov.l	.LFUN_8c1f8860_88,r1
    mov.l	@r14,r4
    jsr	@r1
    nop
    mov.l	r0,@(4,r8)
    bra	.LFUN_8c1f8860_64
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f8860_60:
    mov.l	@r14,r1
    mov.l	r1,@(4,r8)
.LFUN_8c1f8860_64:
    mov.l	@(4,r8),r1
    mov.l	r1,@r8
    mov	r9,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f8860_6e:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f8860_80:
    .long	FUN_8c1f2d40
.LFUN_8c1f8860_84:
    .long	FUN_8c1f2ee0
.LFUN_8c1f8860_88:
    .long	FUN_8c1f8820
    .balign 32
    .size FUN_8c1f8860,.-FUN_8c1f8860
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c31c33c
.LFUN_8c20df60_80:
    .long	FUN_8c218aa0
.LFUN_8c20df60_84:
    .long	_DAT_8c31c37c
.LFUN_8c20df60_88:
    .long	_DAT_8c31c3bc
    .balign 32
    .size FUN_8c20df60,.-FUN_8c20df60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c31c3fc
    .balign 32
    .size FUN_8c20e000,.-FUN_8c20e000
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c31c37c
.LFUN_8c20e500_7c:
    .long	FUN_8c218aa0
.LFUN_8c20e500_80:
    .long	_DAT_8c31c3bc
.LFUN_8c20e500_84:
    .long	_kmiDiscardRenderPipeline
.LFUN_8c20e500_88:
    .long	FUN_8c215140
.LFUN_8c20e500_8c:
    .long	FUN_8c20e000
.LFUN_8c20e500_90:
    .long	_DAT_8c31c33c
    .balign 32
    .size FUN_8c20e500,.-FUN_8c20e500
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	FUN_8c218aa0
.LFUN_8c20e5a0_1b0:
    .long	_DAT_8c31c100
.LFUN_8c20e5a0_1b4:
    .long	0xfff003ff
    .balign 32, 0
    .size FUN_8c20e5a0,.-FUN_8c20e5a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c210ba0,"ax",@progbits
    .align 5
    .global FUN_8c210ba0
    .type FUN_8c210ba0,@function
FUN_8c210ba0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r3
    mov	#0,r8
    mov.l	.LFUN_8c210ba0_190,r1
    mov	r7,r2
    and	r1,r2
    extu.b	r7,r7
    mov.w	.LFUN_8c210ba0_182,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_20
    mov.w	.LFUN_8c210ba0_184,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_26
.LFUN_8c210ba0_20:
    mov	#3,r1
    bra	.LFUN_8c210ba0_28
    nop
.LFUN_8c210ba0_26:
    mov	#2,r1
.LFUN_8c210ba0_28:
    mov.l	r1,@r4
    mov.w	.LFUN_8c210ba0_186,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_36
    mov.w	.LFUN_8c210ba0_188,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_60
.LFUN_8c210ba0_36:
    mov.l	.LFUN_8c210ba0_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c210ba0_48
    mov.l	r0,@(4,r4)
    bra	.LFUN_8c210ba0_4c
    nop
.LFUN_8c210ba0_48:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_8c210ba0_4c:
    mov.l	.LFUN_8c210ba0_198,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_8c210ba0_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_60:
    mov.w	.LFUN_8c210ba0_18a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_6c
    mov.w	.LFUN_8c210ba0_18c,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_a0
.LFUN_8c210ba0_6c:
    mov.l	.LFUN_8c210ba0_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c210ba0_7e
    mov.l	r0,@(4,r4)
    bra	.LFUN_8c210ba0_82
    nop
.LFUN_8c210ba0_7e:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_8c210ba0_82:
    mov.l	.LFUN_8c210ba0_19c,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_8c210ba0_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_a0:
    mov	#1,r1
    mov.l	r1,@(4,r4)
    mov	#4,r1
    cmp/hi	r1,r7
    bt	.LFUN_8c210ba0_160
    mova	.LFUN_8c210ba0_b4,r0
    mov.b	@(r0,r7),r1
    extu.b	r1,r1
    braf	r1
    nop
.LFUN_8c210ba0_b4:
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
.LFUN_8c210ba0_160:
    mov	#4,r8
.LFUN_8c210ba0_162:
    mov.l	r5,@(12,r4)
    mov.l	r3,@(16,r4)
    mov	r5,r0
    cmp/eq	#64,r0
    bt	.LFUN_8c210ba0_1fe
    mov	#64,r1
    cmp/gt	r1,r5
    bt	.LFUN_8c210ba0_1e0
    cmp/eq	#16,r0
    bt	.LFUN_8c210ba0_1fe
    mov	#16,r1
    cmp/gt	r1,r5
    bt	.LFUN_8c210ba0_1c0
    cmp/eq	#8,r0
    bra	.LFUN_8c210ba0_1fa
    nop
.LFUN_8c210ba0_182:
    .short	0x1000
.LFUN_8c210ba0_184:
    .short	0x1100
.LFUN_8c210ba0_186:
    .short	0x0500
.LFUN_8c210ba0_188:
    .short	0x0600
.LFUN_8c210ba0_18a:
    .short	0x0700
.LFUN_8c210ba0_18c:
    .short	0x0800
    nop
.LFUN_8c210ba0_190:
    .long	0x0000ff00
.LFUN_8c210ba0_194:
    .long	_kmiHardwareResource
.LFUN_8c210ba0_198:
    .long	0x28000000
.LFUN_8c210ba0_19c:
    .long	0x30000000
.LFUN_8c210ba0_1a0:
    .long	0x08000000
.LFUN_8c210ba0_1a4:
    .long	0x10000000
.LFUN_8c210ba0_1a8:
    .long	0x18000000
.LFUN_8c210ba0_1ac:
    .long	0x20000000
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_1c0:
    mov	r5,r0
    cmp/eq	#32,r0
    bra	.LFUN_8c210ba0_1fa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_1e0:
    mov.w	.LFUN_8c210ba0_250,r1
    cmp/eq	r1,r5
    bt	.LFUN_8c210ba0_1fe
    cmp/gt	r1,r5
    bt	.LFUN_8c210ba0_1f0
    add	#-128,r1
    bra	.LFUN_8c210ba0_1f8
    nop
.LFUN_8c210ba0_1f0:
    mov.w	.LFUN_8c210ba0_252,r1
    cmp/eq	r1,r5
    bt	.LFUN_8c210ba0_1fe
    mov.w	.LFUN_8c210ba0_254,r1
.LFUN_8c210ba0_1f8:
    cmp/eq	r1,r5
.LFUN_8c210ba0_1fa:
    bt	.LFUN_8c210ba0_1fe
    mov	#4,r8
.LFUN_8c210ba0_1fe:
    mov	r3,r0
    cmp/eq	#64,r0
    bt	.LFUN_8c210ba0_26e
    mov	#64,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c210ba0_240
    cmp/eq	#16,r0
    bt	.LFUN_8c210ba0_26e
    mov	#16,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c210ba0_21a
    cmp/eq	#8,r0
    bra	.LFUN_8c210ba0_26a
    nop
.LFUN_8c210ba0_21a:
    mov	r3,r0
    cmp/eq	#32,r0
    bra	.LFUN_8c210ba0_26a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_240:
    mov.w	.LFUN_8c210ba0_250,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c210ba0_26e
    cmp/gt	r1,r3
    bt	.LFUN_8c210ba0_260
    add	#-128,r1
    bra	.LFUN_8c210ba0_268
    nop
.LFUN_8c210ba0_250:
    .short	0x0100
.LFUN_8c210ba0_252:
    .short	0x0200
.LFUN_8c210ba0_254:
    .short	0x0400
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210ba0_260:
    mov.w	.LFUN_8c210ba0_340,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c210ba0_26e
    mov.w	.LFUN_8c210ba0_342,r1
.LFUN_8c210ba0_268:
    cmp/eq	r1,r3
.LFUN_8c210ba0_26a:
    bt	.LFUN_8c210ba0_26e
    mov	#4,r8
.LFUN_8c210ba0_26e:
    mov.w	.LFUN_8c210ba0_344,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_292
    mov.w	.LFUN_8c210ba0_346,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_292
    mov.w	.LFUN_8c210ba0_348,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_292
    mov.w	.LFUN_8c210ba0_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_292
    mov.w	.LFUN_8c210ba0_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_292
    cmp/eq	r3,r5
    bt	.LFUN_8c210ba0_292
    mov	#4,r8
.LFUN_8c210ba0_292:
    mov	#0,r1
    mov.l	r1,@(24,r4)
    mov.w	.LFUN_8c210ba0_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2ba
    mov.w	.LFUN_8c210ba0_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2ba
    mov.w	.LFUN_8c210ba0_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2ba
    mov.w	.LFUN_8c210ba0_350,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2ba
    mov.w	.LFUN_8c210ba0_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2ba
    mov.w	.LFUN_8c210ba0_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_2c0
.LFUN_8c210ba0_2ba:
    mov.l	@(24,r4),r0
    or	#1,r0
    mov.l	r0,@(24,r4)
.LFUN_8c210ba0_2c0:
    mov.w	.LFUN_8c210ba0_356,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2de
    mov.w	.LFUN_8c210ba0_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2de
    mov.w	.LFUN_8c210ba0_358,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2de
    mov.w	.LFUN_8c210ba0_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2de
    mov.w	.LFUN_8c210ba0_348,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_2e4
.LFUN_8c210ba0_2de:
    mov.l	@(24,r4),r0
    or	#4,r0
    mov.l	r0,@(24,r4)
.LFUN_8c210ba0_2e4:
    mov.w	.LFUN_8c210ba0_35a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2fc
    mov.w	.LFUN_8c210ba0_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2fc
    mov.w	.LFUN_8c210ba0_35c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_2fc
    mov.w	.LFUN_8c210ba0_350,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_302
.LFUN_8c210ba0_2fc:
    mov.l	@(24,r4),r0
    or	#12,r0
    mov.l	r0,@(24,r4)
.LFUN_8c210ba0_302:
    mov.w	.LFUN_8c210ba0_346,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_30e
    mov.l	@(24,r4),r0
    or	#16,r0
    mov.l	r0,@(24,r4)
.LFUN_8c210ba0_30e:
    mov.w	.LFUN_8c210ba0_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_326
    mov.w	.LFUN_8c210ba0_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_326
    mov.w	.LFUN_8c210ba0_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c210ba0_326
    mov.w	.LFUN_8c210ba0_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c210ba0_32c
.LFUN_8c210ba0_326:
    mov.l	@(24,r4),r0
    or	#36,r0
    mov.l	r0,@(24,r4)
.LFUN_8c210ba0_32c:
    mov.l	.LFUN_8c210ba0_360,r1
    jsr	@r1
    nop
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210ba0_340:
    .short	0x0200
.LFUN_8c210ba0_342:
    .short	0x0400
.LFUN_8c210ba0_344:
    .short	0x0900
.LFUN_8c210ba0_346:
    .short	0x0b00
.LFUN_8c210ba0_348:
    .short	0x0d00
.LFUN_8c210ba0_34a:
    .short	0x0500
.LFUN_8c210ba0_34c:
    .short	0x0700
.LFUN_8c210ba0_34e:
    .short	0x0f00
.LFUN_8c210ba0_350:
    .short	0x1100
.LFUN_8c210ba0_352:
    .short	0x0600
.LFUN_8c210ba0_354:
    .short	0x0800
.LFUN_8c210ba0_356:
    .short	0x0e00
.LFUN_8c210ba0_358:
    .short	0x0100
.LFUN_8c210ba0_35a:
    .short	0x0300
.LFUN_8c210ba0_35c:
    .short	0x1000
    nop
.LFUN_8c210ba0_360:
    .long	FUN_8c20ff20
    .balign 32
    .size FUN_8c210ba0,.-FUN_8c210ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	_DAT_8c2395ac+112
.LFUN_8c210160_a8:
    .long	_DAT_8c2395ac+84
.LFUN_8c210160_ac:
    .short	0x0009
    .balign 32
    .size FUN_8c210160,.-FUN_8c210160
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	FUN_8c1f6160
    .balign 32
    .size FUN_8c1f2c00,.-FUN_8c1f2c00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	FUN_8c1f4a20
.LFUN_8c1f2ee0_19c:
    .long	FUN_8c1f4e20
.LFUN_8c1f2ee0_1a0:
    .long	FUN_8c1f4d20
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
    .long	_DAT_8c311e84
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
    .long	_DAT_8c311f48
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
    .long	_DAT_8c311ec0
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
    .long	_DAT_8c311f50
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
    .long	_DAT_8c311f6c
    .balign 32
    .size FUN_8c1f2ee0,.-FUN_8c1f2ee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c20fea0,"ax",@progbits
    .align 5
    .global FUN_8c20fea0
    .type FUN_8c20fea0,@function
FUN_8c20fea0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    add	#4,r8
    mov.l	.LFUN_8c20fea0_3c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c20fea0_40,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    add	#4,r6
    mov.l	.LFUN_8c20fea0_44,r1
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
.LFUN_8c20fea0_3c:
    .long	FUN_8c20fd20
.LFUN_8c20fea0_40:
    .long	_DAT_8c2395ac+228
.LFUN_8c20fea0_44:
    .long	FUN_8c218ba0
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    add	#4,r8
    mov.l	.LFUN_8c20fea0_98,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c20fea0_9c,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov.l	.LFUN_8c20fea0_a0,r1
    mov	r9,r4
.LFUN_8c20fea0_84:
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
.LFUN_8c20fea0_98:
    .long	FUN_8c20fd20
.LFUN_8c20fea0_9c:
    .long	_DAT_8c2395ac+228
.LFUN_8c20fea0_a0:
    .long	FUN_8c217ac0
    nop
    nop
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_8c20fea0_134,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c20fea0_fc
    mov.l	.LFUN_8c20fea0_138,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c20fea0_12e,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_8c20fea0_112
    nop
.LFUN_8c20fea0_fc:
    mov.l	.LFUN_8c20fea0_13c,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c20fea0_130,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c20fea0_112
    add	#16,r6
.LFUN_8c20fea0_112:
    mov.l	.LFUN_8c20fea0_140,r1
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
.LFUN_8c20fea0_12e:
    .short	0x080a
.LFUN_8c20fea0_130:
    .short	0x0800
    nop
.LFUN_8c20fea0_134:
    .long	FUN_8c20fd20
.LFUN_8c20fea0_138:
    .long	_DAT_8c239714
.LFUN_8c20fea0_13c:
    .long	_DAT_8c2396e8
.LFUN_8c20fea0_140:
    .long	FUN_8c218ba0
    nop
    nop
    nop
    nop
    nop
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
.LFUN_8c20fea0_164:
    .short	0x2fa6
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_8c20fea0_1d4,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c20fea0_19c
    mov.l	.LFUN_8c20fea0_1d8,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c20fea0_1ce,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_8c20fea0_1b2
    nop
.LFUN_8c20fea0_19c:
    mov.l	.LFUN_8c20fea0_1dc,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c20fea0_1d0,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c20fea0_1b2
    add	#16,r6
.LFUN_8c20fea0_1b2:
    mov.l	.LFUN_8c20fea0_1e0,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
.LFUN_8c20fea0_1c0:
    .short	0x6ef6
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20fea0_1ce:
    .short	0x080a
.LFUN_8c20fea0_1d0:
    .short	0x0800
    nop
.LFUN_8c20fea0_1d4:
    .long	FUN_8c20fd20
.LFUN_8c20fea0_1d8:
    .long	_DAT_8c239714
.LFUN_8c20fea0_1dc:
    .long	_DAT_8c2396e8
.LFUN_8c20fea0_1e0:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c20fea0,.-FUN_8c20fea0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c220fc0,"ax",@progbits
    .align 3
    .global FUN_8c220fc0
    .type FUN_8c220fc0,@function
FUN_8c220fc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r7
    mov	r7,r2
    mov	r6,r0
    cmp/hs	r7,r5
    bt	.LFUN_8c220fc0_40
    mov	r5,r1
    add	r0,r1
    cmp/hs	r1,r7
    bt	.LFUN_8c220fc0_40
    mov	r1,r5
    add	r0,r2
    add	#-1,r0
    cmp/eq	#-1,r0
    bt	.LFUN_8c220fc0_ac
.LFUN_8c220fc0_20:
    add	#-1,r5
    mov.b	@r5,r1
    mov.b	r1,@-r2
    add	#-1,r0
    cmp/eq	#-1,r0
    bf	.LFUN_8c220fc0_20
    bra	.LFUN_8c220fc0_ac
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c220fc0_40:
    mov	#15,r1
    mov	r1,r3
    cmp/hi	r1,r0
    bf	.LFUN_8c220fc0_a6
    mov	r5,r1
    or	r2,r1
    mov	#3,r6
    and	r6,r1
    tst	r1,r1
    bf	.LFUN_8c220fc0_a6
.LFUN_8c220fc0_54:
    mov.l	@r5+,r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@r5+,r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@r5+,r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@r5+,r1
    mov.l	r1,@r2
    add	#4,r2
    add	#-16,r0
    cmp/hi	r3,r0
    bt	.LFUN_8c220fc0_54
    mov	#3,r1
    mov	r1,r3
    cmp/hi	r1,r0
    bf	.LFUN_8c220fc0_a6
.LFUN_8c220fc0_7a:
    mov.l	@r5+,r1
    mov.l	r1,@r2
    add	#4,r2
    add	#-4,r0
    cmp/hi	r3,r0
    bt	.LFUN_8c220fc0_7a
    bra	.LFUN_8c220fc0_a6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c220fc0_a0:
    mov.b	@r5+,r1
    mov.b	r1,@r2
    add	#1,r2
.LFUN_8c220fc0_a6:
    add	#-1,r0
    cmp/eq	#-1,r0
    bf	.LFUN_8c220fc0_a0
.LFUN_8c220fc0_ac:
    mov	r7,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 8, 0
    .size FUN_8c220fc0,.-FUN_8c220fc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.strncat,"ax",@progbits
    .align 5
    .global _strncat
    .type _strncat,@function
_strncat:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r6,r0
    mov	r4,r7
    mov	#3,r1
    and	r7,r1
    tst	r1,r1
    bf	.Lstrncat_42
    mov.l	.Lstrncat_84,r2
    mov	r2,r6
    mov.l	@r7,r1
    add	r1,r2
    not	r1,r1
    and	r1,r2
    mov.l	.Lstrncat_88,r1
    mov	r1,r3
    tst	r1,r2
    bf	.Lstrncat_42
.Lstrncat_24:
    add	#4,r4
    mov.l	@r4,r1
    mov	r1,r2
    add	r6,r2
    not	r1,r1
    and	r1,r2
    tst	r3,r2
    bt	.Lstrncat_24
    bra	.Lstrncat_42
    nop
    nop
    nop
    nop
    nop
.Lstrncat_40:
    add	#1,r4
.Lstrncat_42:
    mov.b	@r4,r1
    tst	r1,r1
    bf	.Lstrncat_40
    bra	.Lstrncat_66
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.Lstrncat_60:
    tst	r0,r0
    bf	.Lstrncat_66
    mov.b	r0,@r4
.Lstrncat_66:
    add	#-1,r0
    cmp/eq	#-1,r0
    bt	.Lstrncat_78
    mov.b	@r5+,r1
    mov.b	r1,@r4
    exts.b	r1,r1
    add	#1,r4
    tst	r1,r1
    bf	.Lstrncat_60
.Lstrncat_78:
    mov	r7,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.Lstrncat_84:
    .long	0xfefefeff
.Lstrncat_88:
    .long	0x80808080
    .balign 32, 0
    .size _strncat,.-_strncat
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2216c0,"ax",@progbits
    .align 5
    .global FUN_8c2216c0
    .type FUN_8c2216c0,@function
FUN_8c2216c0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2216c0_18,r6
    mov.l	.LFUN_8c2216c0_1c,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2216c0_18:
    .long	_DAT_8c2e4c94
.LFUN_8c2216c0_1c:
    .long	FUN_8c2216e0
    .size FUN_8c2216c0,.-FUN_8c2216c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2216e0,"ax",@progbits
    .align 5
    .global FUN_8c2216e0
    .type FUN_8c2216e0,@function
FUN_8c2216e0:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bf	.LFUN_8c2216e0_14
    mov.l	@r6,r4
    tst	r4,r4
    bf	.LFUN_8c2216e0_14
    mov	#0,r0
    bra	.LFUN_8c2216e0_80
    nop
.LFUN_8c2216e0_14:
    mov.b	@r4+,r3
    mov	r5,r2
    bra	.LFUN_8c2216e0_24
    nop
    nop
    nop
.LFUN_8c2216e0_20:
    cmp/eq	r1,r3
    bt	.LFUN_8c2216e0_14
.LFUN_8c2216e0_24:
    mov.b	@r2+,r1
    tst	r1,r1
    bf	.LFUN_8c2216e0_20
    tst	r3,r3
    bf	.LFUN_8c2216e0_36
    mov.l	r3,@r6
    mov	#0,r0
    bra	.LFUN_8c2216e0_80
    nop
.LFUN_8c2216e0_36:
    mov	r4,r0
    add	#-1,r0
.LFUN_8c2216e0_3a:
    mov.b	@r4+,r3
    mov	r5,r2
    mov	#0,r7
.LFUN_8c2216e0_40:
    mov.b	@r2+,r1
    cmp/eq	r3,r1
    bf	.LFUN_8c2216e0_60
    tst	r1,r1
    bf	.LFUN_8c2216e0_50
    mov	#0,r4
    bra	.LFUN_8c2216e0_56
    nop
.LFUN_8c2216e0_50:
    mov	r4,r1
    add	#-1,r1
    mov.b	r7,@r1
.LFUN_8c2216e0_56:
    mov.l	r4,@r6
    bra	.LFUN_8c2216e0_80
    nop
    nop
    nop
.LFUN_8c2216e0_60:
    tst	r1,r1
    bf	.LFUN_8c2216e0_40
    bra	.LFUN_8c2216e0_3a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2216e0_80:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32, 0
    .size FUN_8c2216e0,.-FUN_8c2216e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c221780,"ax",@progbits
    .align 5
    .global FUN_8c221780
    .type FUN_8c221780,@function
FUN_8c221780:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r12
    mov	r5,r13
    mov	r12,r8
    mov	#0,r11
    mov.l	.LFUN_8c221780_150,r1
.LFUN_8c221780_1c:
    mov.b	@r8+,r3
    mov	r3,r0
    mov.b	@(r0,r1),r2
    mov	r2,r0
    and	#8,r0
    tst	r0,r0
    bf	.LFUN_8c221780_1c
    mov	r3,r0
    cmp/eq	#45,r0
    bf	.LFUN_8c221780_36
    mov	#1,r11
    bra	.LFUN_8c221780_3c
    nop
.LFUN_8c221780_36:
    mov	r3,r0
    cmp/eq	#43,r0
    bf	.LFUN_8c221780_3e
.LFUN_8c221780_3c:
    mov.b	@r8+,r3
.LFUN_8c221780_3e:
    tst	r6,r6
    bt	.LFUN_8c221780_48
    mov	r6,r0
    cmp/eq	#16,r0
    bf	.LFUN_8c221780_62
.LFUN_8c221780_48:
    mov	r3,r0
    cmp/eq	#48,r0
    bf	.LFUN_8c221780_62
    mov.b	@r8,r0
    cmp/eq	#120,r0
    bt	.LFUN_8c221780_58
    cmp/eq	#88,r0
    bf	.LFUN_8c221780_62
.LFUN_8c221780_58:
    mov	r8,r1
    add	#1,r1
    mov.b	@r1,r3
    add	#2,r8
    mov	#16,r6
.LFUN_8c221780_62:
    tst	r6,r6
    bf	.LFUN_8c221780_70
    mov	r3,r0
    cmp/eq	#48,r0
    mov	#10,r6
    bf	.LFUN_8c221780_70
    mov	#8,r6
.LFUN_8c221780_70:
    tst	r11,r11
    mov.l	.LFUN_8c221780_154,r9
    bt	.LFUN_8c221780_78
    add	#1,r9
.LFUN_8c221780_78:
    mov	r9,r4
    mov	r6,r5
    mov.l	.LFUN_8c221780_158,r2
    jsr	@r2
    nop
    sts	fpul,r7
    mul.l	r6,r7
    sts	macl,r1
    mov	r9,r10
    sub	r1,r10
    mov	r9,r4
    mov	r6,r5
    jsr	@r2
    nop
    sts	fpul,r9
    mov	#0,r7
    mov	#0,r5
    mov.l	.LFUN_8c221780_150,r2
    bra	.LFUN_8c221780_c4
    nop
.LFUN_8c221780_a0:
    cmp/ge	r6,r3
    bt	.LFUN_8c221780_100
    cmp/pz	r5
    bf	.LFUN_8c221780_b4
    cmp/hi	r9,r7
    bt	.LFUN_8c221780_b4
    cmp/eq	r9,r7
    bf	.LFUN_8c221780_ba
    cmp/gt	r10,r3
    bf	.LFUN_8c221780_ba
.LFUN_8c221780_b4:
    mov	#-1,r5
    bra	.LFUN_8c221780_c2
    nop
.LFUN_8c221780_ba:
    mov	#1,r5
    mul.l	r6,r7
    sts	macl,r7
    add	r3,r7
.LFUN_8c221780_c2:
    mov.b	@r8+,r3
.LFUN_8c221780_c4:
    mov	r3,r0
    mov.b	@(r0,r2),r1
    mov	r1,r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c221780_d6
    add	#-48,r3
    bra	.LFUN_8c221780_a0
    nop
.LFUN_8c221780_d6:
    mov	r3,r0
    mov.b	@(r0,r2),r4
    mov	#3,r1
    and	r4,r1
    tst	r1,r1
    bt	.LFUN_8c221780_100
    mov	r4,r0
    and	#1,r0
    tst	r0,r0
    mov	r3,r1
    add	#-87,r1
    bt	.LFUN_8c221780_f0
    add	#32,r1
.LFUN_8c221780_f0:
    mov	r1,r3
    bra	.LFUN_8c221780_a0
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221780_100:
    cmp/pz	r5
    bt	.LFUN_8c221780_120
    tst	r11,r11
    mov.l	.LFUN_8c221780_154,r7
    bt	.LFUN_8c221780_10c
    add	#1,r7
.LFUN_8c221780_10c:
    mov.l	.LFUN_8c221780_15c,r2
    mov	#34,r1
    mov.l	r1,@r2
    bra	.LFUN_8c221780_126
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221780_120:
    tst	r11,r11
    bt	.LFUN_8c221780_126
    neg	r7,r7
.LFUN_8c221780_126:
    tst	r13,r13
    bt	.LFUN_8c221780_136
    tst	r5,r5
    mov	r12,r4
    bt	.LFUN_8c221780_134
    mov	r8,r4
    add	#-1,r4
.LFUN_8c221780_134:
    mov.l	r4,@r13
.LFUN_8c221780_136:
    mov	r7,r0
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
.LFUN_8c221780_150:
    .long	__ctype_+1
.LFUN_8c221780_154:
    .long	0x7fffffff
.LFUN_8c221780_158:
    .long	___udivsi3_i4
.LFUN_8c221780_15c:
    .long	_DAT_8c31c624
    .size FUN_8c221780,.-FUN_8c221780
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2218e0,"ax",@progbits
    .align 5
    .global FUN_8c2218e0
    .type FUN_8c2218e0,@function
FUN_8c2218e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mova	.LFUN_8c2218e0_44,r0
    fmov	@r0+,fr1
    fcmp/gt	fr1,fr4
    bt	.LFUN_8c2218e0_12
    fmov	@r0,fr1
    fcmp/gt	fr4,fr1
    bf	.LFUN_8c2218e0_30
.LFUN_8c2218e0_12:
    mova	.LFUN_8c2218e0_4c,r0
    fmov	@r0,fr1
    fmul	fr4,fr1
    ftrc	fr1,fpul
    float	fpul,fr2
    mova	.LFUN_8c2218e0_44,r0
    fmov	@r0,fr1
    fmul	fr1,fr2
    fmov	fr4,fr1
    fsub	fr2,fr1
    ftrc	fr1,fpul
    float	fpul,fr0
    fadd	fr2,fr0
    bra	.LFUN_8c2218e0_34
    nop
.LFUN_8c2218e0_30:
    ftrc	fr4,fpul
    float	fpul,fr0
.LFUN_8c2218e0_34:
    fmov	fr0,@r4
    fsub	fr0,fr4
    fmov	fr4,fr0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2218e0_44:
    .long	0x4f000000
    .long	0xcf000000
.LFUN_8c2218e0_4c:
    .long	0x30000000
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .size FUN_8c2218e0,.-FUN_8c2218e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c221940,"ax",@progbits
    .align 5
    .global FUN_8c221940
    .type FUN_8c221940,@function
FUN_8c221940:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    fmov	fr15,@-r15
    sts.l	pr,@-r15
    add	#-32,r15
    mov	r15,r14
    flds	fr4,fpul
    mov	r4,r10
    mov.l	r5,@(12,r14)
    mov.l	r6,@(16,r14)
    mov	#64,r0
    add	r14,r0
    mov.l	@(16,r0),r12
    mov.l	@(20,r0),r13
    exts.b	r7,r7
    mov.l	r7,@(20,r14)
    sts	fpul,r3
    mov	#-23,r1
    mov	r3,r2
    shld	r1,r2
    mov	r2,r1
    extu.b	r1,r1
    mov.w	.LFUN_8c221940_f2,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c221940_80
    mov.l	.LFUN_8c221940_f4,r1
    tst	r1,r3
    bf	.LFUN_8c221940_60
    cmp/pz	r3
    mov.l	.LFUN_8c221940_f8,r5
    bt	.LFUN_8c221940_50
    mov.l	.LFUN_8c221940_fc,r5
.LFUN_8c221940_50:
    mov.l	.LFUN_8c221940_100,r1
    mov	r12,r4
    jsr	@r1
    nop
    bra	.LFUN_8c221940_6c
    nop
    nop
    nop
.LFUN_8c221940_60:
    mov.l	.LFUN_8c221940_104,r5
    mov	#5,r6
    mov.l	.LFUN_8c221940_108,r1
    mov	r12,r4
    jsr	@r1
    nop
.LFUN_8c221940_6c:
    mov.l	.LFUN_8c221940_10c,r1
    mov	r12,r4
    jsr	@r1
    nop
    bra	.LFUN_8c221940_59c
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221940_80:
    add	#1,r12
    mov	r12,r8
    mov	#0,r0
    mov.l	r0,@(24,r14)
    mov.l	r0,@(8,r14)
    fsts	fpul,fr4
    mov	r14,r4
    mov.l	.LFUN_8c221940_110,r1
    jsr	@r1
    nop
    fmov	fr0,fr12
    mov	r13,r9
    add	#-1,r9
    fldi0	fr2
    fmov	@r14,fr1
    fmov	fr1,fr4
    fcmp/eq	fr2,fr1
    bt	.LFUN_8c221940_da
    mova	.LFUN_8c221940_114,r0
    fmov	@r0+,fr13
    mov.l	r14,@(28,r14)
    mov	r14,r11
    add	#4,r11
    fmov	@r0,fr15
    fmov	fr2,fr14
.LFUN_8c221940_b2:
    fdiv	fr13,fr4
    mov.l	@(28,r14),r4
    mov.l	.LFUN_8c221940_110,r1
    jsr	@r1
    nop
    fmov	fr0,@r11
    fmov	fr0,fr1
    fadd	fr15,fr1
    fmul	fr13,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    add	#48,r1
    mov.b	r1,@r9
    add	#-1,r9
    mov.l	@(8,r14),r1
    add	#1,r1
    mov.l	r1,@(8,r14)
    fmov	@r14,fr4
    fcmp/eq	fr14,fr4
    bf	.LFUN_8c221940_b2
.LFUN_8c221940_da:
    mov	#34,r1
    mov.l	@(20,r14),r2
    add	#-69,r2
    cmp/hi	r1,r2
    bf	.LFUN_8c221940_e8
    bra	.LFUN_8c221940_598
    nop
.LFUN_8c221940_e8:
    mova	.LFUN_8c221940_11c,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
.LFUN_8c221940_f2:
    .short	0x00ff
.LFUN_8c221940_f4:
    .long	0x003fffff
.LFUN_8c221940_f8:
    .long	_DAT_8c2399c8
.LFUN_8c221940_fc:
    .long	_DAT_8c2399c0
.LFUN_8c221940_100:
    .long	_strcpy
.LFUN_8c221940_104:
    .long	_DAT_8c2399c8+12
.LFUN_8c221940_108:
    .long	_memcpy
.LFUN_8c221940_10c:
    .long	_strlen
.LFUN_8c221940_110:
    .long	FUN_8c2218e0
.LFUN_8c221940_114:
    .long	0x41200000
    .long	0x3c23d70a
.LFUN_8c221940_11c:
    .long	0x04a6014e
    .long	0x04a6032e
    .long	0x04a604a6
    .long	0x04a604a6
    .long	0x04a604a6
    .long	0x04a604a6
    .long	0x04a604a6
    .long	0x04a604a6
    .long	0x04a604a6
    .long	0x04a604a6
.LFUN_8c221940_144:
    .long	0x04a604a6
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	r10,@(r0,r4)
    mov.l	@(r0,r4),r1
    mov.l	@(r0,r8),r0
    mov.l	@(r0,r2),r3
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	@(8,r14),r1
    tst	r1,r1
    bt	.LFUN_8c221940_1a0
    add	#1,r9
    cmp/hs	r13,r9
    bt	.LFUN_8c221940_1a6
.LFUN_8c221940_18c:
    mov.b	@r9+,r1
    mov.b	r1,@r8
    add	#1,r8
    cmp/hs	r13,r9
    bf	.LFUN_8c221940_18c
    bra	.LFUN_8c221940_1a6
    nop
    nop
    nop
    nop
.LFUN_8c221940_1a0:
    mov	#48,r1
    mov.b	r1,@r8
    add	#1,r8
.LFUN_8c221940_1a6:
    tst	r10,r10
    bf	.LFUN_8c221940_1b2
    mov.l	@(12,r14),r0
    and	#8,r0
    tst	r0,r0
    bt	.LFUN_8c221940_1b8
.LFUN_8c221940_1b2:
    mov	#46,r1
    mov.b	r1,@r8
    add	#1,r8
.LFUN_8c221940_1b8:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_210
    tst	r10,r10
    bt	.LFUN_8c221940_1f0
    mova	.LFUN_8c221940_4a0,r0
    fmov	@r0,fr14
    mov.l	.LFUN_8c221940_4a4,r11
    mov	r14,r9
    add	#4,r9
    fmov	fr1,fr13
.LFUN_8c221940_1ce:
    fmov	fr12,fr4
    fmul	fr14,fr4
    mov	r14,r4
    add	#4,r4
    jsr	@r11
    nop
    fmov	fr0,fr12
    fmov	@r9,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    add	#48,r1
    mov.b	r1,@r8
    add	#1,r8
    dt	r10
    bt	.LFUN_8c221940_1f0
    fcmp/eq	fr13,fr12
    bf	.LFUN_8c221940_1ce
.LFUN_8c221940_1f0:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_210
    add	#-4,r15
    mov	r8,r6
    add	#-1,r6
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c221940_4a8,r1
    fmov	fr12,fr4
    mov	#0,r4
    mov	r12,r5
    mov	#0,r7
    jsr	@r1
    nop
    mov	r0,r12
.LFUN_8c221940_210:
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bt	.LFUN_8c221940_226
    mov	#48,r1
.LFUN_8c221940_21a:
    mov.b	r1,@r8
    add	#1,r8
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bf	.LFUN_8c221940_21a
.LFUN_8c221940_226:
    bra	.LFUN_8c221940_598
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221940_240:
    mov.l	@(8,r14),r1
    tst	r1,r1
    bt	.LFUN_8c221940_2e0
    add	#1,r9
    mov.b	@r9,r1
    mov.b	r1,@r8
    add	#1,r8
    tst	r10,r10
    bf	.LFUN_8c221940_25c
    mov.l	@(12,r14),r1
    mov	#8,r2
    and	r2,r1
    tst	r1,r1
    bt	.LFUN_8c221940_262
.LFUN_8c221940_25c:
    mov	#46,r1
    mov.b	r1,@r8
    add	#1,r8
.LFUN_8c221940_262:
    tst	r10,r10
    bra	.LFUN_8c221940_288
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221940_280:
    .short	0x6190
    mov.b	r1,@r8
    add	#1,r8
    dt	r10
.LFUN_8c221940_288:
    bt	.LFUN_8c221940_290
    add	#1,r9
.LFUN_8c221940_28c:
    .short	0x39d2
    bf	.LFUN_8c221940_280
.LFUN_8c221940_290:
    tst	r10,r10
    bf	.LFUN_8c221940_2ba
    add	#1,r9
    cmp/hs	r13,r9
    bt	.LFUN_8c221940_2ba
    fldi0	fr12
    add	#-4,r15
    mov	r14,r4
    add	#8,r4
    mov	r8,r6
    add	#-1,r6
    mov.b	@r9,r7
    mov.l	@(16,r14),r0
    mov.l	r0,@r15
    mov.l	.LFUN_8c221940_4a8,r1
    fmov	fr12,fr4
.LFUN_8c221940_2b0:
    .short	0x65c3
    jsr	@r1
    nop
    mov	r0,r12
    add	#4,r15
.LFUN_8c221940_2ba:
    mov.l	@(8,r14),r1
    add	#-1,r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c221940_35a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221940_2e0:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_340
    mov	#-1,r1
    mov.l	r1,@(8,r14)
    mova	.LFUN_8c221940_4a0,r0
    fmov	@r0,fr14
    mov.l	.LFUN_8c221940_4a4,r11
    fmov	fr1,fr13
    mov	r14,r9
    add	#4,r9
    bra	.LFUN_8c221940_306
    nop
    nop
    nop
    nop
.LFUN_8c221940_300:
    mov.l	@(8,r14),r1
    add	#-1,r1
    mov.l	r1,@(8,r14)
.LFUN_8c221940_306:
    fmov	fr12,fr4
    fmul	fr14,fr4
    mov	r14,r4
    add	#4,r4
    jsr	@r11
    nop
    fmov	fr0,fr12
    fmov	@r9,fr1
    fcmp/eq	fr13,fr1
    bt	.LFUN_8c221940_300
    mov	r14,r1
    add	#4,r1
    fmov	@r1,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    add	#48,r1
    mov.b	r1,@r8
    add	#1,r8
    tst	r10,r10
    bf	.LFUN_8c221940_354
    mov.l	@(12,r14),r1
    mov	#8,r2
    and	r2,r1
    bra	.LFUN_8c221940_350
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221940_340:
    mov	#48,r1
    mov.b	r1,@r8
    add	#1,r8
    tst	r10,r10
    bf	.LFUN_8c221940_354
    mov.l	@(12,r14),r1
    mov	#8,r0
    and	r0,r1
.LFUN_8c221940_350:
    tst	r1,r1
    bt	.LFUN_8c221940_35a
.LFUN_8c221940_354:
    mov	#46,r1
    mov.b	r1,@r8
    add	#1,r8
.LFUN_8c221940_35a:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_3b6
    tst	r10,r10
    bt	.LFUN_8c221940_392
    mova	.LFUN_8c221940_4a0,r0
    fmov	@r0,fr14
    mov.l	.LFUN_8c221940_4a4,r11
    mov	r14,r9
    add	#4,r9
    fmov	fr1,fr13
.LFUN_8c221940_370:
    fmov	fr12,fr4
    fmul	fr14,fr4
    mov	r14,r4
    add	#4,r4
    jsr	@r11
    nop
    fmov	fr0,fr12
    fmov	@r9,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    add	#48,r1
    mov.b	r1,@r8
    add	#1,r8
    dt	r10
    bt	.LFUN_8c221940_392
    fcmp/eq	fr13,fr12
    bf	.LFUN_8c221940_370
.LFUN_8c221940_392:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_3b6
    add	#-4,r15
    mov	r14,r4
    add	#8,r4
    mov	r8,r6
    add	#-1,r6
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c221940_4a8,r1
    fmov	fr12,fr4
    mov	r12,r5
    mov	#0,r7
    jsr	@r1
    nop
    mov	r0,r12
    add	#4,r15
.LFUN_8c221940_3b6:
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bt	.LFUN_8c221940_3cc
    mov	#48,r1
.LFUN_8c221940_3c0:
    mov.b	r1,@r8
    add	#1,r8
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bf	.LFUN_8c221940_3c0
.LFUN_8c221940_3cc:
    mov.l	@(24,r14),r1
    tst	r1,r1
    bt	.LFUN_8c221940_3f0
    mov.l	@(12,r14),r0
    and	#8,r0
    tst	r0,r0
    bf	.LFUN_8c221940_3f0
.LFUN_8c221940_3da:
    cmp/hi	r12,r8
    bf	.LFUN_8c221940_3e6
    add	#-1,r8
    mov.b	@r8,r0
    cmp/eq	#48,r0
    bt	.LFUN_8c221940_3da
.LFUN_8c221940_3e6:
    mov.b	@r8,r0
    cmp/eq	#46,r0
    bf	.LFUN_8c221940_3ee
    add	#-1,r8
.LFUN_8c221940_3ee:
    add	#1,r8
.LFUN_8c221940_3f0:
    mov.l	@(8,r14),r5
    mov.l	.LFUN_8c221940_4ac,r1
    mov	r8,r4
    mov.l	@(20,r14),r6
    jsr	@r1
    nop
    mov	r0,r8
    bra	.LFUN_8c221940_598
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    tst	r10,r10
    bf	.LFUN_8c221940_426
    mov	#1,r10
.LFUN_8c221940_426:
    mov.l	@(8,r14),r1
    cmp/gt	r10,r1
    bt	.LFUN_8c221940_43e
    tst	r1,r1
    bf	.LFUN_8c221940_450
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_450
    mova	.LFUN_8c221940_4b0,r0
    fmov	@r0,fr1
    fcmp/gt	fr12,fr1
    bf	.LFUN_8c221940_450
.LFUN_8c221940_43e:
    add	#-1,r10
    mov.l	@(20,r14),r1
    add	#-2,r1
    exts.b	r1,r1
    mov.l	r1,@(20,r14)
    mov	#1,r1
    mov.l	r1,@(24,r14)
    bra	.LFUN_8c221940_240
    nop
.LFUN_8c221940_450:
    mov.l	@(8,r14),r1
    tst	r1,r1
    bt	.LFUN_8c221940_480
    add	#1,r9
    cmp/hs	r13,r9
    bt	.LFUN_8c221940_486
.LFUN_8c221940_45c:
    mov.b	@r9+,r1
    mov.b	r1,@r8
    add	#1,r8
    add	#-1,r10
    cmp/hs	r13,r9
    bf	.LFUN_8c221940_45c
    bra	.LFUN_8c221940_486
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221940_480:
    mov	#48,r1
    mov.b	r1,@r8
    add	#1,r8
.LFUN_8c221940_486:
    tst	r10,r10
    bf	.LFUN_8c221940_494
    mov.l	@(12,r14),r1
    mov	#8,r2
    and	r2,r1
    tst	r1,r1
    bt	.LFUN_8c221940_4c0
.LFUN_8c221940_494:
    mov	#1,r13
    mov	#46,r1
    mov.b	r1,@r8
    add	#1,r8
    bra	.LFUN_8c221940_4c2
    nop
.LFUN_8c221940_4a0:
    .long	0x41200000
.LFUN_8c221940_4a4:
    .long	FUN_8c2218e0
.LFUN_8c221940_4a8:
    .long	FUN_8c221f20
.LFUN_8c221940_4ac:
    .long	FUN_8c222020
.LFUN_8c221940_4b0:
    .long	0x38d1b717
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c221940_4c0:
    mov	#0,r13
.LFUN_8c221940_4c2:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_550
    tst	r10,r10
    bt	.LFUN_8c221940_530
    mova	.LFUN_8c221940_5bc,r0
    fmov	@r0,fr14
    mov.l	.LFUN_8c221940_5c0,r11
    mov	r14,r9
    add	#4,r9
    fmov	fr1,fr13
.LFUN_8c221940_4d8:
    fmov	fr12,fr4
    fmul	fr14,fr4
    mov	r14,r4
    add	#4,r4
    jsr	@r11
    nop
    fmov	fr0,fr12
    fmov	@r9,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    add	#48,r1
    mov.b	r1,@r8
    add	#1,r8
    fmov	@r9,fr1
    fcmp/eq	fr13,fr1
    bt	.LFUN_8c221940_4d8
    dt	r10
    bt	.LFUN_8c221940_530
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_530
    mova	.LFUN_8c221940_5bc,r0
    fmov	@r0,fr14
    mov.l	.LFUN_8c221940_5c0,r11
    mov	r14,r9
    add	#4,r9
    fmov	fr1,fr13
.LFUN_8c221940_50e:
    fmov	fr12,fr4
    fmul	fr14,fr4
    mov	r14,r4
    add	#4,r4
    jsr	@r11
    nop
    fmov	fr0,fr12
    fmov	@r9,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    add	#48,r1
    mov.b	r1,@r8
    add	#1,r8
    dt	r10
    bt	.LFUN_8c221940_530
    fcmp/eq	fr13,fr12
    bf	.LFUN_8c221940_50e
.LFUN_8c221940_530:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c221940_550
    add	#-4,r15
    mov	r8,r6
    add	#-1,r6
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c221940_5c4,r1
    fmov	fr12,fr4
    mov	#0,r4
    mov	r12,r5
    mov	#0,r7
    jsr	@r1
    nop
    mov	r0,r12
.LFUN_8c221940_550:
    mov.l	@(12,r14),r0
    and	#8,r0
    tst	r0,r0
    bt	.LFUN_8c221940_580
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bt	.LFUN_8c221940_598
    mov	#48,r1
.LFUN_8c221940_562:
    mov.b	r1,@r8
    add	#1,r8
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bf	.LFUN_8c221940_562
    bra	.LFUN_8c221940_598
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221940_580:
    tst	r13,r13
    bt	.LFUN_8c221940_598
.LFUN_8c221940_584:
    cmp/hi	r12,r8
    bf	.LFUN_8c221940_590
    add	#-1,r8
    mov.b	@r8,r0
    cmp/eq	#48,r0
    bt	.LFUN_8c221940_584
.LFUN_8c221940_590:
    mov.b	@r8,r0
    cmp/eq	#46,r0
    bt	.LFUN_8c221940_598
    add	#1,r8
.LFUN_8c221940_598:
    mov	r8,r0
    sub	r12,r0
.LFUN_8c221940_59c:
    add	#32,r14
    mov	r14,r15
    lds.l	@r15+,pr
    fmov	@r15+,fr15
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c221940_5bc:
    .long	0x41200000
.LFUN_8c221940_5c0:
    .long	FUN_8c2218e0
.LFUN_8c221940_5c4:
    .long	FUN_8c221f20
    .balign 32
    .size FUN_8c221940,.-FUN_8c221940
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c221f20,"ax",@progbits
    .align 5
    .global FUN_8c221f20
    .type FUN_8c221f20,@function
FUN_8c221f20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r9
    mov	r6,r8
    mov.l	@(28,r14),r11
    exts.b	r7,r1
    fldi0	fr1
    fcmp/eq	fr1,fr4
    bt	.LFUN_8c221f20_40
    mova	.LFUN_8c221f20_ec,r0
    fmov	@r0,fr1
    fmul	fr1,fr4
    mov	r14,r4
    mov.l	.LFUN_8c221f20_f0,r1
    jsr	@r1
    nop
    bra	.LFUN_8c221f20_48
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221f20_40:
    add	#-48,r1
    lds	r1,fpul
    float	fpul,fr1
    fmov	fr1,@r14
.LFUN_8c221f20_48:
    fmov	@r14,fr2
    mova	.LFUN_8c221f20_f4,r0
    fmov	@r0,fr1
    fcmp/gt	fr1,fr2
    bf	.LFUN_8c221f20_a0
    mov	#57,r3
    mov	#48,r2
    mov	#49,r7
    bra	.LFUN_8c221f20_62
    nop
    nop
    nop
.LFUN_8c221f20_60:
    add	#-1,r8
.LFUN_8c221f20_62:
    mov.b	@r8,r0
    cmp/eq	#46,r0
    bf	.LFUN_8c221f20_6a
    add	#-1,r8
.LFUN_8c221f20_6a:
    mov.b	@r8,r1
    add	#1,r1
    mov.b	r1,@r8
    exts.b	r1,r1
    cmp/gt	r3,r1
    bf	.LFUN_8c221f20_d6
    mov.b	r2,@r8
    cmp/eq	r9,r8
    bf	.LFUN_8c221f20_60
    tst	r10,r10
    bf	.LFUN_8c221f20_8a
    add	#-1,r8
    mov.b	r7,@r8
    add	#-1,r9
    bra	.LFUN_8c221f20_d6
    nop
.LFUN_8c221f20_8a:
    mov	#49,r1
    mov.b	r1,@r9
    mov.l	@r10,r1
    add	#1,r1
    mov.l	r1,@r10
    bra	.LFUN_8c221f20_d6
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221f20_a0:
    mov.b	@r11,r0
    cmp/eq	#45,r0
    bf	.LFUN_8c221f20_d6
    mov	#0,r1
    bra	.LFUN_8c221f20_c8
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221f20_c0:
    cmp/eq	r9,r8
    bf	.LFUN_8c221f20_c6
    mov.b	r1,@r11
.LFUN_8c221f20_c6:
    add	#-1,r8
.LFUN_8c221f20_c8:
    mov.b	@r8,r0
    cmp/eq	#46,r0
    bf	.LFUN_8c221f20_d0
    add	#-1,r8
.LFUN_8c221f20_d0:
    mov.b	@r8,r0
    cmp/eq	#48,r0
    bt	.LFUN_8c221f20_c0
.LFUN_8c221f20_d6:
    mov	r9,r0
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c221f20_ec:
    .long	0x41200000
.LFUN_8c221f20_f0:
    .long	FUN_8c2218e0
.LFUN_8c221f20_f4:
    .long	0x40800000
    .long	0x00090009
    .long	0x00090009
    .size FUN_8c221f20,.-FUN_8c221f20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c222020,"ax",@progbits
    .align 5
    .global FUN_8c222020
    .type FUN_8c222020,@function
FUN_8c222020:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.w	.LFUN_8c222020_a2,r3
    sub	r3,r15
    mov	r15,r14
    mov	r4,r0
    mov	r5,r7
    mov.b	r6,@r0
    add	#1,r0
    cmp/pz	r7
    bt	.LFUN_8c222020_24
    neg	r7,r7
    mov	#45,r1
    bra	.LFUN_8c222020_26
    nop
.LFUN_8c222020_24:
    mov	#43,r1
.LFUN_8c222020_26:
    mov.b	r1,@r0
    add	#1,r0
    mov.w	.LFUN_8c222020_a2,r1
    mov	r14,r6
    add	r1,r6
    mov	#9,r1
    cmp/gt	r1,r7
    bf	.LFUN_8c222020_80
    mov.l	.LFUN_8c222020_a4,r10
    mov	#10,r9
    mov	#9,r8
.LFUN_8c222020_3c:
    mov	r7,r4
    mov	#10,r5
    jsr	@r10
    nop
    sts	fpul,r3
    mul.l	r9,r3
    sts	macl,r1
    sub	r1,r7
    mov	r7,r1
    add	#48,r1
    mov.b	r1,@-r6
    mov	r3,r7
    cmp/gt	r8,r7
    bt	.LFUN_8c222020_3c
    mov	r7,r1
    add	#48,r1
    mov.b	r1,@-r6
    mov.w	.LFUN_8c222020_a2,r1
    add	r14,r1
    cmp/hs	r1,r6
    bt	.LFUN_8c222020_8e
    mov.w	.LFUN_8c222020_a2,r1
    mov	r14,r2
    add	r1,r2
.LFUN_8c222020_6c:
    mov.b	@r6+,r1
    mov.b	r1,@r0
    add	#1,r0
    cmp/hs	r2,r6
    bf	.LFUN_8c222020_6c
    bra	.LFUN_8c222020_8e
    nop
    nop
    nop
    nop
.LFUN_8c222020_80:
    mov	#48,r1
    mov.b	r1,@r0
    add	#1,r0
    mov	r7,r1
    add	#48,r1
    mov.b	r1,@r0
    add	#1,r0
.LFUN_8c222020_8e:
    mov.w	.LFUN_8c222020_a2,r7
    add	r7,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c222020_a2:
    .short	0x0134
.LFUN_8c222020_a4:
    .long	___sdivsi3_i4
    .balign 32
    .size FUN_8c222020,.-FUN_8c222020
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c223300,"ax",@progbits
    .align 5
    .global FUN_8c223300
    .type FUN_8c223300,@function
FUN_8c223300:
    mov.l	r14,@-r15
    add	#-4,r15
    mov	r15,r14
    fmov	fr4,fr0
    flds	fr0,fpul
    sts	fpul,r1
    mov	r1,r3
    mov.l	.LFUN_8c223300_64,r1
    mov	r3,r7
    and	r1,r7
    mov	#0,r1
    mov.l	r1,@r4
    mov.l	.LFUN_8c223300_68,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c223300_58
    tst	r7,r7
    bt	.LFUN_8c223300_58
    mov.l	.LFUN_8c223300_6c,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c223300_3c
    mova	.LFUN_8c223300_70,r0
    fmov	@r0,fr1
    fmul	fr1,fr0
    fmov	fr0,@r14
    mov.l	@r14,r3
    mov.l	.LFUN_8c223300_64,r1
    mov	r3,r7
    and	r1,r7
    mov	#-25,r1
    mov.l	r1,@r4
.LFUN_8c223300_3c:
    mov.l	@r4,r1
    add	#-126,r1
    mov	#-23,r2
    shad	r2,r7
    mov	r7,r2
    add	r2,r1
    mov.l	r1,@r4
    mov.l	.LFUN_8c223300_74,r1
    and	r1,r3
    mov.l	.LFUN_8c223300_78,r1
    or	r1,r3
    lds	r3,fpul
    fsts	fpul,fr1
    fmov	fr1,fr0
.LFUN_8c223300_58:
    add	#4,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c223300_64:
    .long	0x7fffffff
.LFUN_8c223300_68:
    .long	0x7f7fffff
.LFUN_8c223300_6c:
    .long	0x007fffff
.LFUN_8c223300_70:
    .long	0x4c000000
.LFUN_8c223300_74:
    .long	0x807fffff
.LFUN_8c223300_78:
    .long	0x3f000000
    .balign 32
    .size FUN_8c223300,.-FUN_8c223300
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c223420,"ax",@progbits
    .align 5
    .global FUN_8c223420
    .type FUN_8c223420,@function
FUN_8c223420:
    mov.l	r14,@-r15
    mov	r15,r14
    fmov	fr4,fr7
    flds	fr7,fpul
    sts	fpul,r1
    mov.l	.LFUN_8c223420_a4,r2
    and	r1,r2
    mov.l	.LFUN_8c223420_a8,r1
    cmp/gt	r1,r2
    bt	.LFUN_8c223420_22
    ftrc	fr7,fpul
    sts	fpul,r1
    tst	r1,r1
    bf	.LFUN_8c223420_22
    fldi1	fr0
    bra	.LFUN_8c223420_9c
    nop
.LFUN_8c223420_22:
    fmov	fr7,fr6
    fmul	fr7,fr6
    mova	.LFUN_8c223420_ac,r0
    fmov	@r0+,fr2
    fmov	@r0+,fr1
    fmov	fr6,fr0
    fmac	fr0,fr2,fr1
    fmov	@r0+,fr2
    fmac	fr0,fr1,fr2
    fmov	@r0+,fr1
    fmac	fr0,fr2,fr1
    fmov	@r0+,fr2
    fmac	fr0,fr1,fr2
    fmov	@r0,fr1
    fmac	fr0,fr2,fr1
    fmov	fr6,fr0
    fmul	fr1,fr0
    mov.l	.LFUN_8c223420_c4,r1
    cmp/gt	r1,r2
    bt	.LFUN_8c223420_66
    mova	.LFUN_8c223420_c8,r0
    fmov	@r0,fr1
    fmov	fr6,fr3
    fmul	fr1,fr3
    fmov	fr6,fr1
    fmul	fr0,fr1
    fmov	fr7,fr2
    fmul	fr5,fr2
    fsub	fr2,fr1
    fsub	fr1,fr3
    fldi1	fr1
    fmov	fr1,fr0
    bra	.LFUN_8c223420_9a
    nop
.LFUN_8c223420_66:
    mov.l	.LFUN_8c223420_cc,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c223420_74
    mova	.LFUN_8c223420_d0,r0
    fmov	@r0,fr2
    bra	.LFUN_8c223420_7e
    nop
.LFUN_8c223420_74:
    mov.l	.LFUN_8c223420_d4,r1
    add	r2,r1
    lds	r1,fpul
    fsts	fpul,fr1
    fmov	fr1,fr2
.LFUN_8c223420_7e:
    mova	.LFUN_8c223420_c8,r0
    fmov	@r0,fr1
    fmov	fr6,fr3
    fmul	fr1,fr3
    fsub	fr2,fr3
    fldi1	fr4
    fsub	fr2,fr4
    fmov	fr6,fr1
    fmul	fr0,fr1
    fmov	fr7,fr2
    fmul	fr5,fr2
    fsub	fr2,fr1
    fsub	fr1,fr3
    fmov	fr4,fr0
.LFUN_8c223420_9a:
    fsub	fr3,fr0
.LFUN_8c223420_9c:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c223420_a4:
    .long	0x7fffffff
.LFUN_8c223420_a8:
    .long	0x31ffffff
.LFUN_8c223420_ac:
    .long	0xad47d74e
    .long	0x310f74f6
    .long	0xb493f27c
    .long	0x37d00d01
    .long	0xbab60b61
    .long	0x3d2aaaab
.LFUN_8c223420_c4:
    .long	0x3e999999
.LFUN_8c223420_c8:
    .long	0x3f000000
.LFUN_8c223420_cc:
    .long	0x3f480000
.LFUN_8c223420_d0:
    .long	0x3e900000
.LFUN_8c223420_d4:
    .long	0xff000000
    .balign 32, 0
    .size FUN_8c223420,.-FUN_8c223420
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c223500,"ax",@progbits
    .align 5
    .global FUN_8c223500
    .type FUN_8c223500,@function
FUN_8c223500:
    mov.l	r14,@-r15
    mov	r15,r14
    fmov	fr4,fr6
    flds	fr6,fpul
    sts	fpul,r1
    mov.l	.LFUN_8c223500_78,r2
    and	r2,r1
    mov.l	.LFUN_8c223500_7c,r2
    cmp/gt	r2,r1
    bt	.LFUN_8c223500_22
    ftrc	fr6,fpul
    sts	fpul,r1
    tst	r1,r1
    bf	.LFUN_8c223500_22
    fmov	fr6,fr0
    bra	.LFUN_8c223500_6e
    nop
.LFUN_8c223500_22:
    fmov	fr6,fr3
    fmul	fr6,fr3
    fmov	fr3,fr4
    fmul	fr6,fr4
    mova	.LFUN_8c223500_80,r0
    fmov	@r0+,fr2
    fmov	@r0+,fr1
    fmov	fr3,fr0
    fmac	fr0,fr2,fr1
    fmov	@r0+,fr2
    fmac	fr0,fr1,fr2
    fmov	@r0+,fr1
    fmac	fr0,fr2,fr1
    fmov	@r0+,fr2
    fmac	fr0,fr1,fr2
    tst	r4,r4
    bt	.LFUN_8c223500_5e
    fmov	@r0+,fr1
    fmul	fr5,fr1
    fmul	fr4,fr2
    fsub	fr2,fr1
    fmul	fr3,fr1
    fsub	fr5,fr1
    fmov	@r0,fr2
    fmul	fr4,fr2
    fsub	fr2,fr1
    fmov	fr6,fr0
    fsub	fr1,fr0
    bra	.LFUN_8c223500_6e
    nop
.LFUN_8c223500_5e:
    mova	.LFUN_8c223500_98,r0
    fmov	@r0,fr1
    fmov	fr3,fr0
    fmac	fr0,fr2,fr1
    fmov	fr4,fr0
    fmac	fr0,fr1,fr6
    fmov	fr6,fr1
    fmov	fr1,fr0
.LFUN_8c223500_6e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c223500_78:
    .long	0x7fffffff
.LFUN_8c223500_7c:
    .long	0x31ffffff
.LFUN_8c223500_80:
    .long	0x2f2ec9d3
    .long	0xb2d72f34
    .long	0x3638ef1b
    .long	0xb9500d01
    .long	0x3c088889
    .long	0x3f000000
.LFUN_8c223500_98:
    .long	0xbe2aaaab
    .long	0x00000000
    .long	0x6ef32fe6
    .long	0xf01df04c
    .long	0x6713015a
    .long	0x025af51d
    .long	0x6473d159
    .long	0x274a2419
    .long	0x221971ff
    .long	0x89052228
    .long	0x3717d156
    .long	0x71018902
    .long	0x8b033217
.LFUN_8c223500_cc:
    fmul	fr5,fr0
    fdiv	fr0,fr0
.LFUN_8c223500_d0:
    bra	.LFUN_8c223500_210
    nop
.LFUN_8c223500_d4:
    cmp/ge	r2,r7
    bf	.LFUN_8c223500_d0
    cmp/eq	r2,r7
    bf	.LFUN_8c223500_e0
    bra	.LFUN_8c223500_1e0
    nop
.LFUN_8c223500_e0:
    mov.l	.LFUN_8c223500_220,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c223500_100
    mov	#-126,r5
    mov	r7,r1
    shll8	r1
    cmp/pl	r1
    bf	.LFUN_8c223500_108
.LFUN_8c223500_f0:
    add	#-1,r5
    add	r1,r1
    cmp/pl	r1
    bt	.LFUN_8c223500_f0
    bra	.LFUN_8c223500_108
    nop
    nop
    nop
.LFUN_8c223500_100:
    mov	#-23,r1
    mov	r7,r5
    shad	r1,r5
    add	#-127,r5
.LFUN_8c223500_108:
    mov.l	.LFUN_8c223500_220,r1
    cmp/gt	r1,r2
    bt	.LFUN_8c223500_140
    mov	#-126,r6
    mov	r2,r1
    shll8	r1
    cmp/pz	r1
    bf	.LFUN_8c223500_148
.LFUN_8c223500_118:
    add	#-1,r6
    add	r1,r1
    cmp/pz	r1
    bt	.LFUN_8c223500_118
    bra	.LFUN_8c223500_148
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223500_140:
    mov	#-23,r1
    mov	r2,r6
    shad	r1,r6
    add	#-127,r6
.LFUN_8c223500_148:
    mov	#-126,r1
    cmp/ge	r1,r5
    bf	.LFUN_8c223500_15a
    mov.l	.LFUN_8c223500_220,r1
    and	r1,r7
    add	#1,r1
    or	r1,r7
    bra	.LFUN_8c223500_160
    nop
.LFUN_8c223500_15a:
    neg	r5,r3
    add	#-126,r3
    shld	r3,r7
.LFUN_8c223500_160:
    mov	#-126,r1
    cmp/ge	r1,r6
    bf	.LFUN_8c223500_172
    mov.l	.LFUN_8c223500_220,r1
    and	r1,r2
    add	#1,r1
    or	r1,r2
    bra	.LFUN_8c223500_178
    nop
.LFUN_8c223500_172:
    neg	r6,r3
    add	#-126,r3
    shld	r3,r2
.LFUN_8c223500_178:
    mov	r5,r3
    sub	r6,r3
    bra	.LFUN_8c223500_196
    nop
.LFUN_8c223500_180:
    mov	r7,r1
    sub	r2,r1
    cmp/pz	r1
    bt	.LFUN_8c223500_18e
    add	r7,r7
    bra	.LFUN_8c223500_196
    nop
.LFUN_8c223500_18e:
    tst	r1,r1
    bt	.LFUN_8c223500_1e0
    mov	r1,r7
    add	r1,r7
.LFUN_8c223500_196:
    mov	r3,r1
    add	#-1,r3
    tst	r1,r1
    bf	.LFUN_8c223500_180
    mov	r7,r1
    sub	r2,r1
    cmp/pz	r1
    bf	.LFUN_8c223500_1a8
    mov	r1,r7
.LFUN_8c223500_1a8:
    tst	r7,r7
    bt	.LFUN_8c223500_1e0
    mov.l	.LFUN_8c223500_220,r1
    mov	r1,r2
    cmp/gt	r1,r7
    bt	.LFUN_8c223500_1bc
.LFUN_8c223500_1b4:
    add	r7,r7
    add	#-1,r6
    cmp/gt	r2,r7
    bf	.LFUN_8c223500_1b4
.LFUN_8c223500_1bc:
    mov	#-126,r1
    cmp/ge	r1,r6
    bf	.LFUN_8c223500_200
    mov.l	.LFUN_8c223500_224,r1
    add	r1,r7
    mov	r6,r1
    add	#127,r1
    mov	#23,r2
    shld	r2,r1
    or	r1,r7
    bra	.LFUN_8c223500_206
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223500_1e0:
    mov.l	.LFUN_8c223500_228,r1
    mov	#-31,r2
    shld	r2,r4
    mov	r4,r2
    mov	r2,r0
    shll2	r0
    fmov	@(r0,r1),fr0
    bra	.LFUN_8c223500_210
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223500_200:
    mov	r6,r1
    add	#126,r1
    shad	r1,r7
.LFUN_8c223500_206:
    mov	r7,r1
    or	r4,r1
    lds	r1,fpul
    fsts	fpul,fr1
    fmov	fr1,fr0
.LFUN_8c223500_210:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c223500_218:
    .long	0x80000000
.LFUN_8c223500_21c:
    .long	0x7f7fffff
.LFUN_8c223500_220:
    .long	0x007fffff
.LFUN_8c223500_224:
    .long	0xff800000
.LFUN_8c223500_228:
    .long	_DAT_8c239b60
    .balign 32, 0
    .size FUN_8c223500,.-FUN_8c223500
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c223740,"ax",@progbits
    .align 5
    .global FUN_8c223740
    .type FUN_8c223740,@function
FUN_8c223740:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r15,r14
    mov	r4,r8
    flds	fr4,fpul
    sts	fpul,r1
    mov	r1,r9
    mov.l	.LFUN_8c223740_278,r1
    mov	r9,r7
    and	r1,r7
    mov.l	.LFUN_8c223740_27c,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c223740_30
    fmov	fr4,@r8
    mov	r8,r1
    add	#4,r1
    fldi0	fr1
    fmov	fr1,@r1
    mov	#0,r0
    bra	.LFUN_8c223740_264
    nop
.LFUN_8c223740_30:
    mov.l	.LFUN_8c223740_280,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c223740_c0
    cmp/pl	r9
    bf	.LFUN_8c223740_80
    mova	.LFUN_8c223740_284,r0
    fmov	@r0,fr1
    fsub	fr1,fr4
    mov	#-16,r1
    mov	r7,r2
    and	r1,r2
    mov.l	.LFUN_8c223740_288,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c223740_54
    mova	.LFUN_8c223740_28c,r0
    fmov	@r0,fr2
    bra	.LFUN_8c223740_5c
    nop
.LFUN_8c223740_54:
    mova	.LFUN_8c223740_290,r0
    fmov	@r0+,fr1
    fsub	fr1,fr4
    fmov	@r0,fr2
.LFUN_8c223740_5c:
    fmov	fr4,fr1
    fsub	fr2,fr1
    fmov	fr1,@r8
    mov	r8,r1
    add	#4,r1
    fsub	fr1,fr4
    fmov	fr4,fr1
    fsub	fr2,fr1
    fmov	fr1,@r1
    mov	#1,r0
    bra	.LFUN_8c223740_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223740_80:
    mova	.LFUN_8c223740_284,r0
    fmov	@r0,fr1
    fadd	fr1,fr4
    mov	#-16,r1
    mov	r7,r2
    and	r1,r2
    mov.l	.LFUN_8c223740_288,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c223740_9a
    mova	.LFUN_8c223740_28c,r0
    fmov	@r0,fr2
    bra	.LFUN_8c223740_a2
    nop
.LFUN_8c223740_9a:
    mova	.LFUN_8c223740_290,r0
    fmov	@r0+,fr1
    fadd	fr1,fr4
    fmov	@r0,fr2
.LFUN_8c223740_a2:
    fmov	fr4,fr1
    fadd	fr2,fr1
    fmov	fr1,@r8
    mov	r8,r1
    add	#4,r1
    fsub	fr1,fr4
    fmov	fr4,fr1
    fadd	fr2,fr1
    fmov	fr1,@r1
    mov	#-1,r0
    bra	.LFUN_8c223740_264
    nop
    nop
    nop
    nop
.LFUN_8c223740_c0:
    mov.l	.LFUN_8c223740_298,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c223740_1c0
    fmov	fr4,fr5
    fabs	fr5
    mova	.LFUN_8c223740_29c,r0
    fmov	@r0+,fr2
    fmov	@r0,fr1
    fmov	fr5,fr0
    fmac	fr0,fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r6
    float	fpul,fr6
    mova	.LFUN_8c223740_284,r0
    fmov	@r0,fr1
    fmul	fr6,fr1
    fmov	fr5,fr3
    fsub	fr1,fr3
    mova	.LFUN_8c223740_28c,r0
    fmov	@r0,fr1
    fmov	fr6,fr4
    fmul	fr1,fr4
    mov	#31,r1
    cmp/gt	r1,r6
    bt	.LFUN_8c223740_108
    mov.w	.LFUN_8c223740_274,r1
    mov	r7,r3
    and	r1,r3
    mov.l	.LFUN_8c223740_2a4,r2
    mov	r6,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    cmp/eq	r1,r3
    bf	.LFUN_8c223740_17a
.LFUN_8c223740_108:
    mov	#-23,r1
    mov	r7,r3
    shad	r1,r3
    fmov	fr3,fr1
    fsub	fr4,fr1
    fmov	fr1,@r8
    flds	fr1,fpul
    sts	fpul,r1
    mov	#-23,r2
    shld	r2,r1
    extu.b	r1,r1
    mov	r3,r2
    sub	r1,r2
    mov	#8,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c223740_180
    fmov	fr3,fr5
    mova	.LFUN_8c223740_290,r0
    fmov	@r0+,fr1
    fmov	fr6,fr4
    fmul	fr1,fr4
    fsub	fr4,fr3
    fmov	@r0,fr1
    fmov	fr6,fr2
    fmul	fr1,fr2
    fmov	fr5,fr1
    fsub	fr3,fr1
    fsub	fr4,fr1
    fmov	fr2,fr4
    fsub	fr1,fr4
    fmov	fr3,fr1
    fsub	fr4,fr1
    fmov	fr1,@r8
    flds	fr1,fpul
    sts	fpul,r1
    mov	#-23,r2
    shld	r2,r1
    extu.b	r1,r1
    mov	r3,r2
    sub	r1,r2
    mov	#25,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c223740_180
    fmov	fr3,fr5
    mova	.LFUN_8c223740_2a8,r0
    fmov	@r0+,fr1
    fmov	fr6,fr4
    fmul	fr1,fr4
    fsub	fr4,fr3
    fmov	@r0,fr1
    fmov	fr6,fr2
    fmul	fr1,fr2
    fmov	fr5,fr1
    fsub	fr3,fr1
    fsub	fr4,fr1
    fmov	fr2,fr4
    fsub	fr1,fr4
.LFUN_8c223740_17a:
    fmov	fr3,fr1
    fsub	fr4,fr1
    fmov	fr1,@r8
.LFUN_8c223740_180:
    mov	r8,r1
    add	#4,r1
    fmov	@r8,fr1
    fsub	fr1,fr3
    fmov	fr3,fr1
    fsub	fr4,fr1
    fmov	fr1,@r1
    cmp/pz	r9
    bt	.LFUN_8c223740_19c
    fmov	@r8,fr1
    fneg	fr1
    fmov	fr1,@r8
    bra	.LFUN_8c223740_25c
    nop
.LFUN_8c223740_19c:
    mov	r6,r0
    bra	.LFUN_8c223740_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223740_1c0:
    mov.l	.LFUN_8c223740_2b0,r1
    cmp/gt	r1,r7
    bf	.LFUN_8c223740_1d8
    mov	r8,r1
    add	#4,r1
    fmov	fr4,fr1
    fsub	fr4,fr1
    fmov	fr1,@r1
    fmov	fr1,@r8
    mov	#0,r0
    bra	.LFUN_8c223740_264
    nop
.LFUN_8c223740_1d8:
    mov	#-23,r1
    mov	r7,r6
    shad	r1,r6
    add	#-111,r1
    add	r1,r6
    mov	#23,r1
    mov	r6,r2
    shld	r1,r2
    mov	r2,r1
    sub	r1,r7
    mov	r7,r1
    lds	r1,fpul
    fsts	fpul,fr0
    fmov	fr0,fr4
    mov	#0,r2
    mov	#1,r1
    mova	.LFUN_8c223740_2b4,r0
    fmov	@r0,fr2
.LFUN_8c223740_1fc:
    mov	r2,r0
    shll2	r0
    ftrc	fr4,fpul
    float	fpul,fr1
    fmov	fr1,@(r0,r14)
    fsub	fr1,fr4
    fmov	fr4,fr1
    fmov	fr1,fr4
    fmul	fr2,fr4
    add	#1,r2
    cmp/gt	r1,r2
    bf	.LFUN_8c223740_1fc
    mov	r14,r1
    add	#8,r1
    fmov	fr4,@r1
    mov	#3,r7
    mov	#8,r0
    fldi0	fr2
    fmov	fr2,fr3
    fmov	@(r0,r14),fr1
    fcmp/eq	fr2,fr1
    bf	.LFUN_8c223740_238
.LFUN_8c223740_228:
    add	#-1,r7
    mov	r7,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    fmov	@(r0,r14),fr1
    fcmp/eq	fr3,fr1
    bt	.LFUN_8c223740_228
.LFUN_8c223740_238:
    add	#-8,r15
    mov	#2,r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c223740_2b8,r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c223740_2bc,r1
    mov	r14,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r6
    cmp/pz	r9
    bt	.LFUN_8c223740_264
    fmov	@r8,fr1
    fneg	fr1
    fmov	fr1,@r8
    mov	r8,r1
    add	#4,r1
.LFUN_8c223740_25c:
    fmov	@r1,fr1
    fneg	fr1
    fmov	fr1,@r1
    neg	r6,r0
.LFUN_8c223740_264:
    add	#12,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c223740_274:
    .short	0xff00
    nop
.LFUN_8c223740_278:
    .long	0x7fffffff
.LFUN_8c223740_27c:
    .long	0x3f490fd8
.LFUN_8c223740_280:
    .long	0x4016cbe3
.LFUN_8c223740_284:
    .long	0x3fc90f80
.LFUN_8c223740_288:
    .long	0x3fc90fd0
.LFUN_8c223740_28c:
    .long	0x37354443
.LFUN_8c223740_290:
    .long	0x37354400
    .long	0x2e85a308
.LFUN_8c223740_298:
    .long	0x43490f80
.LFUN_8c223740_29c:
    .long	0x3f22f984
    .long	0x3f000000
.LFUN_8c223740_2a4:
    .long	_DAT_8c239e80
.LFUN_8c223740_2a8:
    .long	0x2e85a300
    .long	0x248d3132
.LFUN_8c223740_2b0:
    .long	0x7f7fffff
.LFUN_8c223740_2b4:
    .long	0x43800000
.LFUN_8c223740_2b8:
    .long	_binary_debug_screen_font_bin_end
.LFUN_8c223740_2bc:
    .long	FUN_8c223a00
    .size FUN_8c223740,.-FUN_8c223740
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c223a00,"ax",@progbits
    .align 5
    .global FUN_8c223a00
    .type FUN_8c223a00,@function
FUN_8c223a00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    fmov	fr12,@-r15
    sts.l	pr,@-r15
    mov.w	.LFUN_8c223a00_196,r3
    sub	r3,r15
    mov	r15,r14
    mov.w	.LFUN_8c223a00_198,r0
    add	r14,r0
    mov.l	r4,@(4,r0)
    mov.l	r5,@(8,r0)
    mov.l	.LFUN_8c223a00_1a4,r1
    mov.w	.LFUN_8c223a00_19a,r0
    mov.l	@(r0,r14),r0
    shll2	r0
    mov.l	@(r0,r1),r1
    mov.w	.LFUN_8c223a00_19c,r0
    mov.l	r1,@(r0,r14)
    mov	r1,r11
    mov	r7,r9
    add	#-1,r9
    mov	r6,r12
    add	#-3,r12
    mov	r12,r3
    cmp/pz	r12
    bt	.LFUN_8c223a00_42
    mov	r6,r3
    add	#4,r3
.LFUN_8c223a00_42:
    mov	#-3,r1
    mov	r3,r12
    shad	r1,r12
    cmp/pz	r12
    bt	.LFUN_8c223a00_4e
    mov	#0,r12
.LFUN_8c223a00_4e:
    mov	r12,r1
    add	#1,r1
    shll2	r1
    add	r1,r1
    mov	r6,r10
    sub	r1,r10
    mov	r12,r2
    sub	r9,r2
    mov	r9,r5
    add	r11,r5
    mov	#0,r7
    cmp/gt	r5,r7
    bt	.LFUN_8c223a00_98
    mov	r14,r6
    add	#80,r6
    fldi0	fr2
.LFUN_8c223a00_6e:
    mov	r7,r3
    shll2	r3
    cmp/pz	r2
    bf	.LFUN_8c223a00_8c
    mov	r2,r1
    shll2	r1
    mov.w	.LFUN_8c223a00_19e,r0
    mov.l	@(r0,r14),r0
    mov.l	@(r0,r1),r1
    lds	r1,fpul
    float	fpul,fr1
    mov	r6,r0
    fmov	fr1,@(r0,r3)
    bra	.LFUN_8c223a00_90
    nop
.LFUN_8c223a00_8c:
    mov	r6,r0
    fmov	fr2,@(r0,r3)
.LFUN_8c223a00_90:
    add	#1,r7
    add	#1,r2
    cmp/gt	r5,r7
    bf	.LFUN_8c223a00_6e
.LFUN_8c223a00_98:
    mov	#0,r7
    cmp/gt	r11,r7
    bt	.LFUN_8c223a00_de
    mov.w	.LFUN_8c223a00_1a0,r1
    mov	r14,r4
    add	r1,r4
.LFUN_8c223a00_a4:
    mov	#0,r2
    fldi0	fr5
    cmp/gt	r9,r2
    bt	.LFUN_8c223a00_d2
    mov	r14,r5
    add	#80,r5
    mov	r9,r6
    add	r7,r6
.LFUN_8c223a00_b4:
    mov	r2,r3
    shll2	r3
    mov	r6,r1
    sub	r2,r1
    shll2	r1
    mov.w	.LFUN_8c223a00_1a2,r0
    mov.l	@(r0,r14),r0
    fmov	@(r0,r3),fr2
    mov	r5,r0
    fmov	@(r0,r1),fr1
    fmov	fr2,fr0
    fmac	fr0,fr1,fr5
    add	#1,r2
    cmp/gt	r9,r2
    bf	.LFUN_8c223a00_b4
.LFUN_8c223a00_d2:
    mov	r7,r0
    shll2	r0
    fmov	fr5,@(r0,r4)
    add	#1,r7
    cmp/gt	r11,r7
    bf	.LFUN_8c223a00_a4
.LFUN_8c223a00_de:
    mov	r11,r8
.LFUN_8c223a00_e0:
    mov	#0,r7
    mov	r8,r2
    mov.w	.LFUN_8c223a00_1a0,r1
    add	r14,r1
    mov	r8,r0
    shll2	r0
    fmov	@(r0,r1),fr12
    cmp/pl	r8
    bf	.LFUN_8c223a00_12e
    mova	.LFUN_8c223a00_1a8,r0
    fmov	@r0+,fr3
    fmov	@r0,fr2
    mov.w	.LFUN_8c223a00_1a0,r1
    mov	r14,r3
    add	r1,r3
.LFUN_8c223a00_fe:
    fmov	fr12,fr1
    fmul	fr3,fr1
    ftrc	fr1,fpul
    float	fpul,fr5
    mov	r7,r0
    shll2	r0
    fmov	fr5,fr1
    fmul	fr2,fr1
    fsub	fr1,fr12
    fmov	fr12,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    mov.l	r1,@(r0,r14)
    mov	r2,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    fmov	@(r0,r3),fr1
    fmov	fr5,fr12
    fadd	fr1,fr12
    add	#1,r7
    mov	r1,r2
    cmp/pl	r2
    bt	.LFUN_8c223a00_fe
.LFUN_8c223a00_12e:
    mov.l	.LFUN_8c223a00_1b0,r1
    fmov	fr12,fr4
    mov	r10,r4
    jsr	@r1
.LFUN_8c223a00_136:
    nop
    fmov	fr0,fr12
    mova	.LFUN_8c223a00_1b4,r0
    fmov	@r0,fr1
    fmov	fr12,fr4
    fmul	fr1,fr4
    mov.l	.LFUN_8c223a00_1b8,r1
    jsr	@r1
    nop
    mova	.LFUN_8c223a00_1bc,r0
    fmov	@r0,fr1
    fmul	fr0,fr1
    fsub	fr1,fr12
    ftrc	fr12,fpul
    sts	fpul,r2
    mov.w	.LFUN_8c223a00_198,r1
    add	r14,r1
    mov.l	r2,@(16,r1)
    float	fpul,fr1
    fsub	fr1,fr12
    mov	#0,r13
    cmp/pl	r10
    bf	.LFUN_8c223a00_1c0
    mov	r8,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    neg	r10,r2
    add	#8,r2
    mov.l	@(r0,r14),r3
    neg	r2,r1
    mov	r3,r7
    shad	r1,r7
    mov.w	.LFUN_8c223a00_198,r6
    add	r14,r6
    mov.l	@(16,r6),r1
    add	r7,r1
    mov.l	r1,@(16,r6)
    mov	r7,r1
    shld	r2,r1
    sub	r1,r3
    mov.l	r3,@(r0,r14)
    mov	r10,r1
    add	#-7,r1
    mov	r3,r13
    shad	r1,r13
    bra	.LFUN_8c223a00_1e2
    nop
.LFUN_8c223a00_196:
    .short	0x0158
.LFUN_8c223a00_198:
    .short	0x013c
.LFUN_8c223a00_19a:
    .short	0x017c
.LFUN_8c223a00_19c:
    .short	0x0148
.LFUN_8c223a00_19e:
    .short	0x0180
.LFUN_8c223a00_1a0:
    .short	0x00f0
.LFUN_8c223a00_1a2:
    .short	0x0140
.LFUN_8c223a00_1a4:
    .long	_DAT_8c239f28
.LFUN_8c223a00_1a8:
    .long	0x3b800000
    .long	0x43800000
.LFUN_8c223a00_1b0:
    .long	_scalbnf
.LFUN_8c223a00_1b4:
    .long	0x3e000000
.LFUN_8c223a00_1b8:
    .long	FUN_8c224080
.LFUN_8c223a00_1bc:
    .long	0x41000000
.LFUN_8c223a00_1c0:
    tst	r10,r10
    bf	.LFUN_8c223a00_1d8
    mov	r8,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r14),r2
    mov	#-8,r1
    mov	r2,r13
    shad	r1,r13
    bra	.LFUN_8c223a00_1e2
    nop
.LFUN_8c223a00_1d8:
    mova	.LFUN_8c223a00_384,r0
    fmov	@r0,fr1
    fcmp/gt	fr12,fr1
    bt	.LFUN_8c223a00_1e2
    mov	#2,r13
.LFUN_8c223a00_1e2:
    cmp/pl	r13
    bf	.LFUN_8c223a00_2ac
    mov.w	.LFUN_8c223a00_372,r0
    mov.l	@(r0,r14),r2
    add	#1,r2
    mov.l	r2,@(r0,r14)
    mov	#0,r3
    mov	#0,r7
    cmp/ge	r8,r7
    bt	.LFUN_8c223a00_230
    mov.w	.LFUN_8c223a00_374,r5
.LFUN_8c223a00_1f8:
    .short	0x96bd
.LFUN_8c223a00_1fa:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r14),r2
    tst	r3,r3
    bf	.LFUN_8c223a00_220
    tst	r2,r2
    bt	.LFUN_8c223a00_22a
    mov	#1,r3
    mov	r5,r1
    bra	.LFUN_8c223a00_226
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223a00_220:
    mov	r7,r0
    shll2	r0
    mov	r6,r1
.LFUN_8c223a00_226:
    sub	r2,r1
    mov.l	r1,@(r0,r14)
.LFUN_8c223a00_22a:
    add	#1,r7
    cmp/ge	r8,r7
    bf	.LFUN_8c223a00_1fa
.LFUN_8c223a00_230:
    cmp/pl	r10
    bf	.LFUN_8c223a00_290
    mov	r10,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c223a00_260
    cmp/eq	#2,r0
    bt	.LFUN_8c223a00_280
    bra	.LFUN_8c223a00_290
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223a00_260:
    mov	r8,r1
    add	#-1,r1
    shll2	r1
    mov	r14,r0
    mov.l	@(r0,r1),r2
    mov	#127,r6
    bra	.LFUN_8c223a00_28c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223a00_280:
    mov	r8,r1
    add	#-1,r1
    shll2	r1
    mov	r14,r0
    mov.l	@(r0,r1),r2
    mov	#63,r6
.LFUN_8c223a00_28c:
    and	r6,r2
    mov.l	r2,@(r0,r1)
.LFUN_8c223a00_290:
    mov	r13,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c223a00_2ac
    fldi1	fr4
    fmov	fr4,fr0
    fsub	fr12,fr0
    fmov	fr0,fr12
    tst	r3,r3
    bt	.LFUN_8c223a00_2ac
    mov.l	.LFUN_8c223a00_388,r1
    mov	r10,r4
    jsr	@r1
    nop
    fsub	fr0,fr12
.LFUN_8c223a00_2ac:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bt	.LFUN_8c223a00_2b6
    bra	.LFUN_8c223a00_3a0
    nop
.LFUN_8c223a00_2b6:
    mov	#0,r2
    mov	r8,r7
    bra	.LFUN_8c223a00_2c8
    nop
    nop
.LFUN_8c223a00_2c0:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    or	r1,r2
.LFUN_8c223a00_2c8:
    add	#-1,r7
    cmp/ge	r11,r7
    bt	.LFUN_8c223a00_2c0
    tst	r2,r2
    bf	.LFUN_8c223a00_3a0
    mov	#1,r6
    mov	r11,r1
    add	#-1,r1
    bra	.LFUN_8c223a00_2e6
    nop
    nop
    nop
.LFUN_8c223a00_2e0:
    add	#1,r6
    mov	r11,r1
    sub	r6,r1
.LFUN_8c223a00_2e6:
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    tst	r1,r1
    bt	.LFUN_8c223a00_2e0
    mov	r8,r7
    add	#1,r7
    mov	r8,r1
    add	r6,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c223a00_36c
    mov	r14,r1
    add	#80,r1
    mov.w	.LFUN_8c223a00_378,r0
    add	r14,r0
    mov.l	r1,@(20,r0)
    mov.w	.LFUN_8c223a00_37a,r1
    add	r14,r1
    mov.l	r1,@(24,r0)
    mov	r8,r13
    add	r6,r13
.LFUN_8c223a00_310:
    mov	r9,r1
    add	r7,r1
    mov	r1,r2
    shll2	r2
    mov	r12,r1
    add	r7,r1
    shll2	r1
    mov.w	.LFUN_8c223a00_37c,r0
    mov.l	@(r0,r14),r0
    mov.l	@(r0,r1),r1
    lds	r1,fpul
    float	fpul,fr1
    mov.w	.LFUN_8c223a00_37e,r0
    mov.l	@(r0,r14),r0
    fmov	fr1,@(r0,r2)
    mov	#0,r2
    fldi0	fr5
    cmp/gt	r9,r2
    bt	.LFUN_8c223a00_35c
    mov	r14,r4
    add	#80,r4
    mov	r9,r5
    add	r7,r5
.LFUN_8c223a00_33e:
    mov	r2,r3
    shll2	r3
    mov	r5,r1
    sub	r2,r1
    shll2	r1
    mov.w	.LFUN_8c223a00_380,r0
    mov.l	@(r0,r14),r0
    fmov	@(r0,r3),fr2
    mov	r4,r0
    fmov	@(r0,r1),fr1
    fmov	fr2,fr0
    fmac	fr0,fr1,fr5
    add	#1,r2
    cmp/gt	r9,r2
    bf	.LFUN_8c223a00_33e
.LFUN_8c223a00_35c:
    mov	r7,r1
    shll2	r1
    mov.w	.LFUN_8c223a00_382,r0
    mov.l	@(r0,r14),r0
    fmov	fr5,@(r0,r1)
    add	#1,r7
    cmp/gt	r13,r7
    bf	.LFUN_8c223a00_310
.LFUN_8c223a00_36c:
    add	r6,r8
    bra	.LFUN_8c223a00_e0
    nop
.LFUN_8c223a00_372:
    .short	0x014c
.LFUN_8c223a00_374:
    .short	0x0100
.LFUN_8c223a00_376:
    .short	0x00ff
.LFUN_8c223a00_378:
    .short	0x013c
.LFUN_8c223a00_37a:
    .short	0x00f0
.LFUN_8c223a00_37c:
    .short	0x0180
.LFUN_8c223a00_37e:
    .short	0x0150
.LFUN_8c223a00_380:
    .short	0x0140
.LFUN_8c223a00_382:
    .short	0x0154
.LFUN_8c223a00_384:
    .long	0x3f000000
.LFUN_8c223a00_388:
    .long	_scalbnf
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223a00_3a0:
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bf	.LFUN_8c223a00_3e0
    add	#-1,r8
    add	#-8,r10
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    tst	r1,r1
    bf	.LFUN_8c223a00_42a
.LFUN_8c223a00_3b4:
    add	#-1,r8
    add	#-8,r10
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    tst	r1,r1
    bt	.LFUN_8c223a00_3b4
    bra	.LFUN_8c223a00_42a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223a00_3e0:
    neg	r10,r4
    mov.l	.LFUN_8c223a00_568,r1
    fmov	fr12,fr4
    jsr	@r1
    nop
    fmov	fr0,fr12
    mova	.LFUN_8c223a00_56c,r0
    fmov	@r0+,fr2
    fcmp/gt	fr12,fr2
    bt	.LFUN_8c223a00_420
    fmov	@r0,fr1
    fmul	fr12,fr1
    ftrc	fr1,fpul
    float	fpul,fr5
    mov	r8,r0
    shll2	r0
    fmov	fr5,fr1
    fmul	fr2,fr1
    fsub	fr1,fr12
    fmov	fr12,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    mov.l	r1,@(r0,r14)
    add	#1,r8
    add	#8,r10
    mov	r8,r0
    shll2	r0
    ftrc	fr5,fpul
    bra	.LFUN_8c223a00_426
    nop
    nop
    nop
.LFUN_8c223a00_420:
    mov	r8,r0
    shll2	r0
    ftrc	fr12,fpul
.LFUN_8c223a00_426:
    sts	fpul,r1
    mov.l	r1,@(r0,r14)
.LFUN_8c223a00_42a:
    fldi1	fr4
    mov.l	.LFUN_8c223a00_568,r1
    mov	r10,r4
    jsr	@r1
    nop
    fmov	fr0,fr5
    mov	r8,r7
    cmp/pz	r7
    bf	.LFUN_8c223a00_45c
    mov.w	.LFUN_8c223a00_55e,r1
    mov	r14,r2
    add	r1,r2
    mova	.LFUN_8c223a00_570,r0
    fmov	@r0,fr2
.LFUN_8c223a00_446:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    lds	r1,fpul
    float	fpul,fr1
    fmul	fr5,fr1
    fmov	fr1,@(r0,r2)
    fmul	fr2,fr5
    add	#-1,r7
    cmp/pz	r7
    bt	.LFUN_8c223a00_446
.LFUN_8c223a00_45c:
    mov	r8,r7
    cmp/pz	r7
    bf	.LFUN_8c223a00_4ba
    mov.w	.LFUN_8c223a00_560,r1
    mov	r14,r9
    add	r1,r9
.LFUN_8c223a00_468:
    fldi0	fr5
    mov	#0,r6
    mov.w	.LFUN_8c223a00_562,r0
    mov.l	@(r0,r14),r1
    cmp/gt	r1,r6
    bt	.LFUN_8c223a00_4aa
    mov	r8,r1
    sub	r7,r1
    mov	r1,r5
    cmp/gt	r1,r6
    bt	.LFUN_8c223a00_4aa
    mov.l	.LFUN_8c223a00_574,r4
    mov.w	.LFUN_8c223a00_55e,r1
    mov	r14,r3
    add	r1,r3
.LFUN_8c223a00_486:
    mov	r6,r2
    shll2	r2
    mov	r7,r1
    add	r6,r1
    shll2	r1
    mov	r4,r0
    fmov	@(r0,r2),fr2
    mov	r3,r0
    fmov	@(r0,r1),fr1
    fmov	fr2,fr0
    fmac	fr0,fr1,fr5
    add	#1,r6
    mov.w	.LFUN_8c223a00_562,r0
    mov.l	@(r0,r14),r0
    cmp/gt	r0,r6
    bt	.LFUN_8c223a00_4aa
    cmp/gt	r5,r6
    bf	.LFUN_8c223a00_486
.LFUN_8c223a00_4aa:
    mov	r8,r1
    sub	r7,r1
    mov	r1,r0
    shll2	r0
    fmov	fr5,@(r0,r9)
    add	#-1,r7
    cmp/pz	r7
    bt	.LFUN_8c223a00_468
.LFUN_8c223a00_4ba:
    mov	#3,r1
    mov.w	.LFUN_8c223a00_564,r2
    add	r14,r2
    mov.l	@(0,r2),r2
    cmp/hi	r1,r2
    bt	.LFUN_8c223a00_556
    mov	r2,r1
    mova	.LFUN_8c223a00_4d4,r0
    mov.b	@(r0,r1),r1
    extu.b	r1,r1
    braf	r1
    nop
    nop
.LFUN_8c223a00_4d4:
    .long	0xae2e2e06
    .long	0x6783f58d
    .long	0x8b084711
    .long	0x31ec913e
.LFUN_8c223a00_4e4:
    mov	r7,r0
    shll2	r0
    fmov	@(r0,r1),fr1
    fadd	fr1,fr5
    add	#-1,r7
    cmp/pz	r7
    bt	.LFUN_8c223a00_4e4
.LFUN_8c223a00_4f2:
    mov.w	.LFUN_8c223a00_566,r0
    mov.l	@(r0,r14),r1
    fmov	fr5,@r1
    tst	r13,r13
    bt	.LFUN_8c223a00_556
    bra	.LFUN_8c223a00_644
    nop
    fldi0	fr5
    mov	r8,r7
    cmp/pz	r7
    bf	.LFUN_8c223a00_51a
    mov.w	.LFUN_8c223a00_560,r1
    add	r14,r1
.LFUN_8c223a00_50c:
    mov	r7,r0
    shll2	r0
    fmov	@(r0,r1),fr1
    fadd	fr1,fr5
    add	#-1,r7
    cmp/pz	r7
    bt	.LFUN_8c223a00_50c
.LFUN_8c223a00_51a:
    mov.w	.LFUN_8c223a00_566,r0
    mov.l	@(r0,r14),r3
    fmov	fr5,@r3
    tst	r13,r13
    bt	.LFUN_8c223a00_52a
    fmov	fr5,fr1
    fneg	fr1
    fmov	fr1,@r3
.LFUN_8c223a00_52a:
    mov.w	.LFUN_8c223a00_560,r0
    fmov	@(r0,r14),fr1
    fsub	fr5,fr1
    fmov	fr1,fr5
    mov	#1,r7
    cmp/gt	r8,r7
    bt	.LFUN_8c223a00_54a
    mov	r0,r1
    add	r14,r1
.LFUN_8c223a00_53c:
    mov	r7,r0
    shll2	r0
    fmov	@(r0,r1),fr1
    fadd	fr1,fr5
    add	#1,r7
    cmp/gt	r8,r7
    bf	.LFUN_8c223a00_53c
.LFUN_8c223a00_54a:
    mov.w	.LFUN_8c223a00_566,r0
    mov.l	@(r0,r14),r1
    add	#4,r1
    fmov	fr5,@r1
    tst	r13,r13
    bf	.LFUN_8c223a00_55a
.LFUN_8c223a00_556:
    bra	.LFUN_8c223a00_64a
    nop
.LFUN_8c223a00_55a:
    bra	.LFUN_8c223a00_644
    nop
.LFUN_8c223a00_55e:
    .short	0x00f0
.LFUN_8c223a00_560:
    .short	0x00a0
.LFUN_8c223a00_562:
    .short	0x0148
.LFUN_8c223a00_564:
    .short	0x017c
.LFUN_8c223a00_566:
    .short	0x0144
.LFUN_8c223a00_568:
    .long	_scalbnf
.LFUN_8c223a00_56c:
    .long	0x43800000
.LFUN_8c223a00_570:
    .long	0x3b800000
.LFUN_8c223a00_574:
    .long	_DAT_8c239f34
    nop
    nop
    nop
    nop
    mov	r8,r7
    cmp/pl	r7
    bf	.LFUN_8c223a00_5ae
    mov.w	.LFUN_8c223a00_66c,r1
    mov	r14,r2
    add	r1,r2
.LFUN_8c223a00_58c:
    mov	r7,r1
    add	#-1,r1
    mov	r1,r3
    shll2	r3
    shll2	r7
    mov	r2,r0
    fmov	@(r0,r3),fr1
    fmov	@(r0,r7),fr2
    fmov	fr1,fr5
    fadd	fr2,fr5
    fsub	fr5,fr1
    fadd	fr2,fr1
    fmov	fr1,@(r0,r7)
    fmov	fr5,@(r0,r3)
    mov	r1,r7
    cmp/pl	r7
    bt	.LFUN_8c223a00_58c
.LFUN_8c223a00_5ae:
    mov	r8,r7
    mov	#1,r1
    mov	r1,r6
    cmp/gt	r1,r7
    bf	.LFUN_8c223a00_5e0
    mov.w	.LFUN_8c223a00_66c,r1
    mov	r14,r2
    add	r1,r2
.LFUN_8c223a00_5be:
    mov	r7,r1
    add	#-1,r1
    mov	r1,r3
    shll2	r3
    shll2	r7
    mov	r2,r0
    fmov	@(r0,r3),fr1
    fmov	@(r0,r7),fr2
    fmov	fr1,fr5
    fadd	fr2,fr5
    fsub	fr5,fr1
    fadd	fr2,fr1
    fmov	fr1,@(r0,r7)
    fmov	fr5,@(r0,r3)
    mov	r1,r7
    cmp/gt	r6,r7
    bt	.LFUN_8c223a00_5be
.LFUN_8c223a00_5e0:
    .short	0xf58d
    mov	r8,r7
    mov	#1,r1
    mov	r1,r2
    cmp/gt	r1,r7
    bf	.LFUN_8c223a00_5fe
    mov.w	.LFUN_8c223a00_66c,r1
    add	r14,r1
.LFUN_8c223a00_5f0:
    mov	r7,r0
    shll2	r0
    fmov	@(r0,r1),fr1
    fadd	fr1,fr5
    add	#-1,r7
    cmp/gt	r2,r7
    bt	.LFUN_8c223a00_5f0
.LFUN_8c223a00_5fe:
    tst	r13,r13
    bf	.LFUN_8c223a00_624
    mov.w	.LFUN_8c223a00_66c,r0
    mov	r14,r1
    add	r0,r1
    fmov	@(r0,r14),fr1
    mov.w	.LFUN_8c223a00_66e,r0
    mov.l	@(r0,r14),r2
    fmov	fr1,@r2
    mov.l	@(r0,r14),r2
    add	#4,r2
    add	#4,r1
    fmov	@r1,fr1
    fmov	fr1,@r2
    mov.l	@(r0,r14),r1
    add	#8,r1
    fmov	fr5,@r1
    bra	.LFUN_8c223a00_64a
    nop
.LFUN_8c223a00_624:
    mov.w	.LFUN_8c223a00_66c,r0
    mov	r14,r1
    add	r0,r1
    fmov	@(r0,r14),fr1
    fneg	fr1
    mov.w	.LFUN_8c223a00_66e,r0
    mov.l	@(r0,r14),r6
    fmov	fr1,@r6
    mov	r6,r2
    add	#4,r2
    add	#4,r1
    fmov	@r1,fr1
    fneg	fr1
    fmov	fr1,@r2
    mov	r6,r1
    add	#8,r1
.LFUN_8c223a00_644:
    fmov	fr5,fr1
    fneg	fr1
    fmov	fr1,@r1
.LFUN_8c223a00_64a:
    mov.w	.LFUN_8c223a00_670,r0
    mov.l	@(r0,r14),r0
    and	#7,r0
    mov.w	.LFUN_8c223a00_672,r7
    add	r7,r14
    mov	r14,r15
    lds.l	@r15+,pr
    fmov	@r15+,fr12
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c223a00_66c:
    .short	0x00a0
.LFUN_8c223a00_66e:
    .short	0x0144
.LFUN_8c223a00_670:
    .short	0x014c
.LFUN_8c223a00_672:
    .short	0x0158
    .balign 32, 0
    .size FUN_8c223a00,.-FUN_8c223a00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c224080,"ax",@progbits
    .align 5
    .global FUN_8c224080
    .type FUN_8c224080,@function
FUN_8c224080:
.LFUN_8c224080_0:
    mov.l	r14,@-r15
    mov	r15,r14
    fmov	fr4,fr0
    flds	fr0,fpul
    sts	fpul,r1
    mov	r1,r7
    mov	#-23,r1
    mov	r7,r3
    shad	r1,r3
    extu.b	r3,r3
    add	#-127,r3
    mov	#22,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c224080_a0
    cmp/pz	r3
    bt	.LFUN_8c224080_60
    mova	.LFUN_8c224080_d0,r0
    fmov	@r0,fr1
    fmov	fr0,fr2
    fadd	fr1,fr2
    fldi0	fr1
    fcmp/gt	fr1,fr2
    bf	.LFUN_8c224080_c0
    cmp/pz	r7
    bf	.LFUN_8c224080_38
    mov	#0,r7
    bra	.LFUN_8c224080_c0
    nop
.LFUN_8c224080_38:
    mov.l	.LFUN_8c224080_d4,r1
    tst	r1,r7
    bt	.LFUN_8c224080_c0
    mov.l	.LFUN_8c224080_d8,r7
    bra	.LFUN_8c224080_c0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c224080_60:
    mov.l	.LFUN_8c224080_dc,r2
    neg	r3,r1
    mov	r2,r6
    shad	r1,r6
    tst	r6,r7
    bt	.LFUN_8c224080_c6
    mova	.LFUN_8c224080_d0,r0
    fmov	@r0,fr1
    fmov	fr0,fr2
    fadd	fr1,fr2
    fldi0	fr1
    fcmp/gt	fr1,fr2
    bf	.LFUN_8c224080_c0
    cmp/pz	r7
    bt	.LFUN_8c224080_86
    mov.l	.LFUN_8c224080_e0,r1
    neg	r3,r2
    shad	r2,r1
    add	r1,r7
.LFUN_8c224080_86:
    not	r6,r1
    and	r1,r7
    bra	.LFUN_8c224080_c0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c224080_a0:
    mov.w	.LFUN_8c224080_ce,r1
    cmp/eq	r1,r3
    bf	.LFUN_8c224080_c6
    fadd	fr0,fr0
    bra	.LFUN_8c224080_c6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c224080_c0:
    lds	r7,fpul
    fsts	fpul,fr1
    fmov	fr1,fr0
.LFUN_8c224080_c6:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c224080_ce:
    .short	0x0080
.LFUN_8c224080_d0:
    .long	0x7149f2ca
.LFUN_8c224080_d4:
    .long	0x7fffffff
.LFUN_8c224080_d8:
    .long	0xbf800000
.LFUN_8c224080_dc:
    .long	0x007fffff
.LFUN_8c224080_e0:
    .long	0x00800000
    nop
    nop
    nop
    nop
    nop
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
    mov.l	.LFUN_8c224080_118,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c224080_118:
    .long	.LFUN_8c224080_0
    .balign 32, 0
    .size FUN_8c224080,.-FUN_8c224080
#endif

#endif
