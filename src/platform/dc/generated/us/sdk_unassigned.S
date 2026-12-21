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
    .long	_DAT_8c26452c
.LFUN_8c1eea20_c4:
    .long	FUN_8c1ef5a0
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
    .long	_DAT_8c26452c
    .balign 32
    .size FUN_8c1eea20,.-FUN_8c1eea20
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
    .section .text.FUN_8c1f2940,"ax",@progbits
    .align 5
    .global FUN_8c1f2940
    .type FUN_8c1f2940,@function
FUN_8c1f2940:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2940_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2940_18:
    .long	FUN_8c1f48a0
    .balign 32
    .size FUN_8c1f2940,.-FUN_8c1f2940
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f2960,"ax",@progbits
    .align 5
    .global FUN_8c1f2960
    .type FUN_8c1f2960,@function
FUN_8c1f2960:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2960_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2960_18:
    .long	FUN_8c1f4c60
    .balign 32
    .size FUN_8c1f2960,.-FUN_8c1f2960
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1fb960,"ax",@progbits
    .align 5
    .global FUN_8c1fb960
    .type FUN_8c1fb960,@function
FUN_8c1fb960:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fb960_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1fb960_18:
    .long	_buExit+96
    .balign 32
    .size FUN_8c1fb960,.-FUN_8c1fb960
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

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c23beec+228
.LFUN_8c20fea0_44:
    .long	FUN_8c217620
    nop
    nop
    nop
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
    .long	_DAT_8c23beec+228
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
    .long	_DAT_8c23c054
.LFUN_8c20fea0_13c:
    .long	_DAT_8c23c028
.LFUN_8c20fea0_140:
    .long	FUN_8c217620
    nop
    nop
    nop
    nop
    nop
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
    mov.l	@r15+,r14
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
    .long	_DAT_8c23c054
.LFUN_8c20fea0_1dc:
    .long	_DAT_8c23c028
.LFUN_8c20fea0_1e0:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c20fea0,.-FUN_8c20fea0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2100a0,"ax",@progbits
    .align 5
    .global FUN_8c2100a0
    .type FUN_8c2100a0,@function
FUN_8c2100a0:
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
    mov.l	.LFUN_8c2100a0_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2100a0_3e
    mov.l	.LFUN_8c2100a0_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2100a0_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c2100a0_4a
    nop
.LFUN_8c2100a0_3e:
    mov.l	.LFUN_8c2100a0_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2100a0_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c2100a0_4a:
    mov.l	.LFUN_8c2100a0_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    add	r9,r10
    mov.w	.LFUN_8c2100a0_7a,r1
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
.LFUN_8c2100a0_7a:
    .short	0x0800
.LFUN_8c2100a0_7c:
    .long	FUN_8c20fd20
.LFUN_8c2100a0_80:
    .long	_DAT_8c23beec+112
.LFUN_8c2100a0_84:
    .long	_DAT_8c23c054
.LFUN_8c2100a0_88:
    .long	_DAT_8c23beec+84
.LFUN_8c2100a0_8c:
    .long	_DAT_8c23c028
.LFUN_8c2100a0_90:
    .long	FUN_8c217620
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r7,r8
    mov	r5,r10
    mov	r4,r12
    mov.l	.LFUN_8c2100a0_11c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2100a0_de
    mov.l	.LFUN_8c2100a0_120,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2100a0_124,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c2100a0_ea
    nop
.LFUN_8c2100a0_de:
    mov.l	.LFUN_8c2100a0_128,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2100a0_12c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c2100a0_ea:
    mov.l	.LFUN_8c2100a0_130,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    mov.w	.LFUN_8c2100a0_11a,r1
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
.LFUN_8c2100a0_11a:
    .short	0x0800
.LFUN_8c2100a0_11c:
    .long	FUN_8c20fd20
.LFUN_8c2100a0_120:
    .long	_DAT_8c23beec+112
.LFUN_8c2100a0_124:
    .long	_DAT_8c23c054
.LFUN_8c2100a0_128:
    .long	_DAT_8c23beec+84
.LFUN_8c2100a0_12c:
    .long	_DAT_8c23c028
.LFUN_8c2100a0_130:
    .long	FUN_8c217ac0
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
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
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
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
    add	#-20,r15
    mov	r15,r14
    mov	r4,r10
    mov.l	r5,@(16,r14)
    mov	r6,r8
    mov.l	.LFUN_8c2100a0_33c,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r13
    mov	#4,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c2100a0_240
    mov.l	@(28,r10),r5
    mov.l	.LFUN_8c2100a0_340,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	@(16,r14),r3
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c2100a0_1cc
    mov	r14,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    bra	.LFUN_8c2100a0_212
    nop
.LFUN_8c2100a0_1cc:
    mov	r8,r0
    cmp/eq	#2,r0
.LFUN_8c2100a0_1d0:
    bf	.LFUN_8c2100a0_200
.LFUN_8c2100a0_1d2:
    mov	#0,r2
    mov	#1,r7
.LFUN_8c2100a0_1d6:
    mov	r2,r0
    add	#2,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2100a0_1d6
    bra	.LFUN_8c2100a0_212
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_200:
    mov	#0,r2
    mov	#7,r7
.LFUN_8c2100a0_204:
    mov	r2,r0
    add	#4,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2100a0_204
.LFUN_8c2100a0_212:
    mov.l	@(28,r10),r9
    mov.l	.LFUN_8c2100a0_344,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_348,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
    bra	.LFUN_8c2100a0_320
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_240:
    mov.l	@(28,r10),r5
    add	#-12,r5
    mov.l	.LFUN_8c2100a0_34c,r1
    mov	r13,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    add	r1,r5
    mov.l	.LFUN_8c2100a0_340,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	@(16,r14),r3
    mov	#0,r2
    mov	#3,r7
.LFUN_8c2100a0_25e:
    mov	r2,r0
    add	#12,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2100a0_25e
    mov.l	@(28,r10),r9
    add	#-12,r9
    mov.l	.LFUN_8c2100a0_34c,r1
    mov	r13,r11
    shll2	r11
    mov	r1,r0
    mov.l	@(r0,r11),r12
    add	r12,r9
    mov.l	.LFUN_8c2100a0_344,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_348,r8
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_350,r1
    mov	r1,r0
    mov.l	@(r0,r11),r1
    mov	r1,r0
    cmp/eq	#16,r0
    bt	.LFUN_8c2100a0_2b8
    mov.l	@(28,r10),r9
    add	#4,r9
    mov.l	@(16,r14),r5
    add	#4,r5
    mov	r1,r6
    add	#-16,r6
    mov	r9,r4
    add	r12,r4
    jsr	@r8
    nop
.LFUN_8c2100a0_2b8:
    mov.l	@(28,r10),r5
    add	#-12,r5
    mov.l	.LFUN_8c2100a0_34c,r2
    mov	r13,r1
    add	#1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    add	r1,r5
    mov.l	.LFUN_8c2100a0_340,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c2100a0_350,r1
    mov	r13,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    mov.l	@(16,r14),r3
    add	r1,r3
    add	#-12,r3
    mov	#0,r2
    mov	#11,r7
.LFUN_8c2100a0_2e6:
    mov.b	@r3+,r1
    mov	r14,r0
    mov.b	r1,@(r0,r2)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2100a0_2e6
    mov.l	@(28,r10),r9
    add	#-12,r9
    mov.l	.LFUN_8c2100a0_34c,r2
    mov	r13,r1
    add	#1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    add	r1,r9
    mov.l	.LFUN_8c2100a0_344,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_348,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c2100a0_320:
    mov	#0,r0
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
    nop
.LFUN_8c2100a0_33c:
    .long	FUN_8c20fd20
.LFUN_8c2100a0_340:
    .long	FUN_8c217ac0
.LFUN_8c2100a0_344:
    .long	_kmyPurgeCache
.LFUN_8c2100a0_348:
    .long	FUN_8c217620
.LFUN_8c2100a0_34c:
    .long	_DAT_8c23c0d8
.LFUN_8c2100a0_350:
    .long	_DAT_8c23c0d8+44
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r9
    mov	r6,r8
    mov.l	.LFUN_8c2100a0_40c,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	#2,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c2100a0_3e0
    mov.l	@(28,r10),r5
    mov.l	.LFUN_8c2100a0_410,r1
    mov	r14,r4
    mov	#8,r6
    jsr	@r1
    nop
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c2100a0_3a2
    mov	r14,r2
    add	#3,r2
    mov.b	@r9,r1
    mov.b	r1,@r2
    bra	.LFUN_8c2100a0_3b6
    nop
.LFUN_8c2100a0_3a2:
    mov	r9,r5
.LFUN_8c2100a0_3a4:
    .short	0xe200
    mov	#3,r3
.LFUN_8c2100a0_3a8:
    mov	r2,r0
    add	#4,r0
    mov.b	@r5+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r3,r2
    bf	.LFUN_8c2100a0_3a8
.LFUN_8c2100a0_3b6:
    mov.l	@(28,r10),r9
    mov.l	.LFUN_8c2100a0_414,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_418,r1
    mov	r9,r4
    mov	r14,r5
    mov	#8,r6
    jsr	@r1
    nop
    bra	.LFUN_8c2100a0_3f6
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_3e0:
    mov.l	.LFUN_8c2100a0_41c,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov	r9,r5
    mov.l	.LFUN_8c2100a0_420,r1
    mov.l	@(28,r10),r4
    mov.l	@(r0,r1),r1
    mov.l	.LFUN_8c2100a0_418,r2
    add	r1,r4
    jsr	@r2
    nop
.LFUN_8c2100a0_3f6:
    mov	#0,r0
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2100a0_40c:
    .long	FUN_8c20fd20
.LFUN_8c2100a0_410:
    .long	FUN_8c217ac0
.LFUN_8c2100a0_414:
    .long	_kmyPurgeCache
.LFUN_8c2100a0_418:
    .long	FUN_8c217620
.LFUN_8c2100a0_41c:
    .long	_DAT_8c23c0ac
.LFUN_8c2100a0_420:
    .long	_DAT_8c23c080
    nop
    nop
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r9
    mov	r6,r8
    mov.l	.LFUN_8c2100a0_50c,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	#2,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c2100a0_4e0
    mov.l	@(28,r10),r5
    mov.l	.LFUN_8c2100a0_510,r1
.LFUN_8c2100a0_468:
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r8,r0
    cmp/eq	#1,r0
.LFUN_8c2100a0_474:
    .short	0x8b14
    mov	r9,r5
    mov	#0,r2
    mov	#1,r3
.LFUN_8c2100a0_47c:
    mov	r2,r0
    add	#6,r0
    mov.b	@r5+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r3,r2
    bf	.LFUN_8c2100a0_47c
    bra	.LFUN_8c2100a0_4b4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_4a0:
    mov	r9,r5
    mov	#0,r2
    mov	#7,r3
.LFUN_8c2100a0_4a6:
    mov	r2,r0
    add	#8,r0
    mov.b	@r5+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r3,r2
    bf	.LFUN_8c2100a0_4a6
.LFUN_8c2100a0_4b4:
    mov.l	@(28,r10),r9
    mov.l	.LFUN_8c2100a0_514,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_518,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
    bra	.LFUN_8c2100a0_4f6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_4e0:
    mov.l	.LFUN_8c2100a0_51c,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov	r9,r5
    mov.l	.LFUN_8c2100a0_520,r1
    mov.l	@(28,r10),r4
    mov.l	@(r0,r1),r1
    mov.l	.LFUN_8c2100a0_518,r2
    add	r1,r4
    jsr	@r2
    nop
.LFUN_8c2100a0_4f6:
    mov	#0,r0
    add	#16,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2100a0_50c:
    .long	FUN_8c20fd20
.LFUN_8c2100a0_510:
    .long	FUN_8c217ac0
.LFUN_8c2100a0_514:
    .long	_kmyPurgeCache
.LFUN_8c2100a0_518:
    .long	FUN_8c217620
.LFUN_8c2100a0_51c:
    .long	_DAT_8c23beec+184
.LFUN_8c2100a0_520:
    .long	_DAT_8c23beec+140
    nop
    nop
    nop
    nop
    nop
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
    add	#-16,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r13
    mov	r6,r8
    mov.l	.LFUN_8c2100a0_6e8,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r12
    mov	r8,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c2100a0_5ca
    mov	#4,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c2100a0_5e0
    mov.l	@(28,r10),r5
.LFUN_8c2100a0_574:
    .short	0x91b5
    add	r1,r5
    mov.l	.LFUN_8c2100a0_6ec,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r13,r3
    mov	r8,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c2100a0_596
    mov	r14,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    bra	.LFUN_8c2100a0_5a8
    nop
.LFUN_8c2100a0_596:
    mov	#0,r2
    mov	#3,r7
.LFUN_8c2100a0_59a:
    mov	r2,r0
    add	#2,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2100a0_59a
.LFUN_8c2100a0_5a8:
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2100a0_6e2,r1
    add	r1,r9
    mov.l	.LFUN_8c2100a0_6f0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_6f4,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c2100a0_5ca:
    bra	.LFUN_8c2100a0_6c8
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_5e0:
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c2100a0_6e4,r1
    add	r1,r5
    mov.l	.LFUN_8c2100a0_6f8,r2
    mov	r12,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    add	r1,r5
    mov.l	.LFUN_8c2100a0_6ec,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r13,r3
    mov	#0,r2
    mov	#9,r7
.LFUN_8c2100a0_604:
    mov	r2,r0
    add	#6,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2100a0_604
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2100a0_6e4,r1
    add	r1,r9
    mov.l	.LFUN_8c2100a0_6f8,r2
    mov	r12,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r11
    add	r11,r9
    mov.l	.LFUN_8c2100a0_6f0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_6f4,r8
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_6fc,r1
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r1),r0
    cmp/eq	#16,r0
    bt	.LFUN_8c2100a0_664
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2100a0_6e6,r1
    add	r1,r9
    mov	r13,r5
    add	#10,r5
    mov	r0,r6
    add	#-16,r6
    mov	r9,r4
    add	r11,r4
    jsr	@r8
    nop
.LFUN_8c2100a0_664:
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c2100a0_6e4,r1
    add	r1,r5
    mov.l	.LFUN_8c2100a0_6f8,r1
    mov	r12,r8
    shll2	r8
    mov	r1,r0
    mov.l	@(r0,r8),r1
    add	r1,r5
    mov.l	.LFUN_8c2100a0_6ec,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c2100a0_6fc,r1
    mov	r1,r0
    mov.l	@(r0,r8),r1
    mov	r13,r3
    add	r1,r3
    add	#-6,r3
    mov	#0,r2
    mov	#5,r7
.LFUN_8c2100a0_690:
    mov.b	@r3+,r1
    mov	r14,r0
    mov.b	r1,@(r0,r2)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2100a0_690
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2100a0_6e4,r1
    add	r1,r9
    mov.l	.LFUN_8c2100a0_6f8,r1
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    add	r1,r9
    mov.l	.LFUN_8c2100a0_6f0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2100a0_6f4,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c2100a0_6c8:
    mov	#0,r0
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
.LFUN_8c2100a0_6e2:
    .short	0x0800
.LFUN_8c2100a0_6e4:
    .short	0x07fa
.LFUN_8c2100a0_6e6:
    .short	0x080a
.LFUN_8c2100a0_6e8:
    .long	FUN_8c20fd20
.LFUN_8c2100a0_6ec:
    .long	FUN_8c217ac0
.LFUN_8c2100a0_6f0:
    .long	_kmyPurgeCache
.LFUN_8c2100a0_6f4:
    .long	FUN_8c217620
.LFUN_8c2100a0_6f8:
    .long	_DAT_8c23c054
.LFUN_8c2100a0_6fc:
    .long	_DAT_8c23c028
.LFUN_8c2100a0_700:
    mov.l	r14,@-r15
    mov	r15,r14
    extu.b	r4,r4
    exts.b	r4,r1
    cmp/pz	r1
    mov	#4,r0
    bf	.LFUN_8c2100a0_710
    mov	#3,r0
.LFUN_8c2100a0_710:
    mov	#111,r1
    cmp/hi	r1,r4
    bt	.LFUN_8c2100a0_720
    mov	r4,r1
    add	#16,r1
    mov	#-5,r2
    shad	r2,r1
    extu.b	r1,r0
.LFUN_8c2100a0_720:
    mov.w	.LFUN_8c2100a0_738,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c2100a0_730
    mov	r4,r1
    add	#-15,r1
    mov	#-5,r2
    shad	r2,r1
    extu.b	r1,r0
.LFUN_8c2100a0_730:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2100a0_738:
    .short	0x008f
    nop
    nop
    nop
.LFUN_8c2100a0_740:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    and	#252,r0
    or	#2,r0
    sub	r0,r4
    mov	r4,r0
    mov	r14,r15
.LFUN_8c2100a0_750:
    .short	0x6ef6
    rts
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_760:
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
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_780:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c2100a0_7a0,r1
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
.LFUN_8c2100a0_7a0:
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
    mov.l	.LFUN_8c2100a0_7f8,r1
    extu.b	r8,r4
    jsr	@r1
    nop
    mov	r0,r2
    mov	#5,r1
    shld	r1,r2
    add	#123,r1
    and	r2,r1
    tst	r1,r1
    bf	.LFUN_8c2100a0_7e6
    mov	r8,r0
    bra	.LFUN_8c2100a0_7ea
    nop
.LFUN_8c2100a0_7e6:
    mov	r8,r0
    add	#-31,r0
.LFUN_8c2100a0_7ea:
    sub	r2,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2100a0_7f8:
    .long	.LFUN_8c2100a0_700
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c2100a0_840,r1
    extu.b	r8,r4
    jsr	@r1
    nop
    mov	r0,r4
    shlr	r4
    extu.b	r4,r4
    shll8	r4
    shlr2	r4
    mov.w	.LFUN_8c2100a0_83c,r1
    and	r4,r1
    tst	r1,r1
    bf	.LFUN_8c2100a0_82a
    mov	r8,r0
    bra	.LFUN_8c2100a0_82e
    nop
.LFUN_8c2100a0_82a:
    mov	r8,r0
    add	#-63,r0
.LFUN_8c2100a0_82e:
    sub	r4,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2100a0_83c:
    .short	0x0080
    nop
.LFUN_8c2100a0_840:
    .long	.LFUN_8c2100a0_700
    nop
    nop
    nop
    nop
    nop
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
    mov.w	.LFUN_8c2100a0_a36,r3
    sub	r3,r15
    mov	r15,r14
    mov.w	.LFUN_8c2100a0_a38,r0
    add	r14,r0
    mov.l	r5,@(36,r0)
    mov.l	r7,@(40,r0)
    mov	r5,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c2100a0_8d0
    mov	r6,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c2100a0_8d0
    mov	r14,r11
    add	#32,r11
    mov.w	.LFUN_8c2100a0_a38,r1
    add	r14,r1
    mov.l	@(36,r1),r2
    mov.l	r2,@(44,r1)
    tst	r2,r2
    bt	.LFUN_8c2100a0_8b0
    mov	#0,r1
.LFUN_8c2100a0_89c:
    mov.l	r1,@r11
    mov.l	r1,@(4,r11)
    mov.l	r1,@(8,r11)
    mov.l	r1,@(12,r11)
    add	#16,r11
    mov.w	.LFUN_8c2100a0_a3a,r0
    mov.l	@(r0,r14),r7
    dt	r7
    mov.l	r7,@(r0,r14)
    bf	.LFUN_8c2100a0_89c
.LFUN_8c2100a0_8b0:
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
    mov.w	.LFUN_8c2100a0_a3c,r0
    mov.l	r6,@(r0,r14)
    tst	r6,r6
    bf	.LFUN_8c2100a0_8d4
.LFUN_8c2100a0_8d0:
    bra	.LFUN_8c2100a0_b28
    nop
.LFUN_8c2100a0_8d4:
    mov	r14,r11
    add	#32,r11
    mov.w	.LFUN_8c2100a0_a38,r1
    add	r14,r1
    mov.l	@(36,r1),r2
    mov.l	r2,@(44,r1)
    tst	r2,r2
    bf	.LFUN_8c2100a0_8e8
    bra	.LFUN_8c2100a0_b1a
    nop
.LFUN_8c2100a0_8e8:
    mov	r14,r3
    add	#16,r3
    mov.l	r3,@(52,r1)
.LFUN_8c2100a0_8ee:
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
    bf	.LFUN_8c2100a0_940
    mov	r8,r1
    mov.w	.LFUN_8c2100a0_a3e,r2
    cmp/gt	r2,r8
    bf	.LFUN_8c2100a0_942
    mov	r2,r1
    bra	.LFUN_8c2100a0_942
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_940:
    mov	#0,r1
.LFUN_8c2100a0_942:
    mov	r1,r8
    cmp/pz	r10
    bf	.LFUN_8c2100a0_960
    mov	r10,r1
    mov.w	.LFUN_8c2100a0_a3e,r2
    cmp/gt	r2,r10
    bf	.LFUN_8c2100a0_962
    mov	r2,r1
    bra	.LFUN_8c2100a0_962
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_960:
    mov	#0,r1
.LFUN_8c2100a0_962:
    mov	r1,r10
    cmp/pz	r9
    bf	.LFUN_8c2100a0_980
    mov	r9,r1
    mov.w	.LFUN_8c2100a0_a3e,r2
    cmp/gt	r2,r9
    bf	.LFUN_8c2100a0_982
    mov	r2,r1
    bra	.LFUN_8c2100a0_982
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_980:
    mov	#0,r1
.LFUN_8c2100a0_982:
    mov	r1,r9
    cmp/pz	r12
    bf	.LFUN_8c2100a0_9a0
    mov	r12,r1
    mov.w	.LFUN_8c2100a0_a3e,r2
    cmp/gt	r2,r12
    bf	.LFUN_8c2100a0_9a2
    mov	r2,r1
    bra	.LFUN_8c2100a0_9a2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_9a0:
    mov	#0,r1
.LFUN_8c2100a0_9a2:
    mov	r1,r12
    mov	r13,r1
    add	#3,r1
    mov.b	r8,@r1
    add	#-1,r1
    mov.b	r10,@r1
    add	#-1,r1
    mov.b	r9,@r1
    mov.b	r12,@r13
    mov.l	.LFUN_8c2100a0_a44,r1
    mov.w	.LFUN_8c2100a0_a40,r0
    mov.l	@(r0,r14),r0
    cmp/eq	r1,r0
    bf	.LFUN_8c2100a0_a00
    mov	r8,r4
    mov.l	.LFUN_8c2100a0_a48,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c2100a0_a4c,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c2100a0_a48,r2
    jsr	@r2
    nop
    mov	r0,r9
    mov	#0,r12
    bra	.LFUN_8c2100a0_a86
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_a00:
    mov.l	.LFUN_8c2100a0_a50,r1
    mov.w	.LFUN_8c2100a0_a40,r0
    mov.l	@(r0,r14),r0
    cmp/eq	r1,r0
    bf	.LFUN_8c2100a0_a60
    mov	r8,r4
    mov.l	.LFUN_8c2100a0_a54,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov	r10,r4
    mov.l	.LFUN_8c2100a0_a54,r2
    jsr	@r2
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c2100a0_a54,r3
    jsr	@r3
    nop
    mov	r0,r9
    mov	r12,r4
    mov.l	.LFUN_8c2100a0_a54,r7
    jsr	@r7
    nop
    mov	r0,r12
    bra	.LFUN_8c2100a0_a86
    nop
.LFUN_8c2100a0_a36:
    .short	0x4034
.LFUN_8c2100a0_a38:
    .short	0x3ffc
.LFUN_8c2100a0_a3a:
    .short	0x4028
.LFUN_8c2100a0_a3c:
    .short	0x402c
.LFUN_8c2100a0_a3e:
    .short	0x00ff
.LFUN_8c2100a0_a40:
    .short	0x4024
    nop
.LFUN_8c2100a0_a44:
    .long	0x08000000
.LFUN_8c2100a0_a48:
    .long	.LFUN_8c2100a0_760
.LFUN_8c2100a0_a4c:
    .long	.LFUN_8c2100a0_740
.LFUN_8c2100a0_a50:
    .long	0x10000000
.LFUN_8c2100a0_a54:
    .long	.LFUN_8c2100a0_780
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_a60:
    mov.w	.LFUN_8c2100a0_b42,r0
    mov.l	@(r0,r14),r0
    tst	r0,r0
    bf	.LFUN_8c2100a0_a86
    mov	r8,r4
    mov.l	.LFUN_8c2100a0_b4c,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov	r10,r4
    mov.l	.LFUN_8c2100a0_b4c,r2
    jsr	@r2
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c2100a0_b4c,r3
    jsr	@r3
    nop
    mov	r0,r9
.LFUN_8c2100a0_a86:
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
    mov.w	.LFUN_8c2100a0_b44,r0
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
    mov.w	.LFUN_8c2100a0_b44,r0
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
    bt	.LFUN_8c2100a0_b1a
    bra	.LFUN_8c2100a0_8ee
    nop
.LFUN_8c2100a0_b1a:
    mov.w	.LFUN_8c2100a0_b46,r0
    mov.l	@(r0,r14),r7
    dt	r7
    mov.l	r7,@(r0,r14)
    bt	.LFUN_8c2100a0_b28
    bra	.LFUN_8c2100a0_8d4
    nop
.LFUN_8c2100a0_b28:
    mov.w	.LFUN_8c2100a0_b48,r7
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
.LFUN_8c2100a0_b42:
    .short	0x4024
.LFUN_8c2100a0_b44:
    .short	0x4030
.LFUN_8c2100a0_b46:
    .short	0x402c
.LFUN_8c2100a0_b48:
    .short	0x4034
    nop
.LFUN_8c2100a0_b4c:
    .long	.LFUN_8c2100a0_760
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
    bt	.LFUN_8c2100a0_c5c
.LFUN_8c2100a0_b7c:
    mov	#0,r6
    mov	r10,r3
    mov	r8,r7
    tst	r8,r8
    bt	.LFUN_8c2100a0_c4a
.LFUN_8c2100a0_b86:
    mov.l	.LFUN_8c2100a0_c6c,r1
    cmp/eq	r1,r4
    bf	.LFUN_8c2100a0_baa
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
    bra	.LFUN_8c2100a0_c24
    nop
.LFUN_8c2100a0_baa:
    mov.l	.LFUN_8c2100a0_c70,r1
    cmp/eq	r1,r4
    bf	.LFUN_8c2100a0_c00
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
    bra	.LFUN_8c2100a0_c30
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2100a0_c00:
    tst	r4,r4
    bf	.LFUN_8c2100a0_c32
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
.LFUN_8c2100a0_c24:
    or	r0,r2
    add	#-1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shlr2	r1
    shlr	r1
.LFUN_8c2100a0_c30:
    or	r1,r2
.LFUN_8c2100a0_c32:
    mov	r6,r1
    or	r9,r1
    mov	r1,r0
    add	r1,r0
    mov.w	r2,@(r0,r11)
    add	#4,r3
    mov.l	.LFUN_8c2100a0_c74,r1
    add	r1,r6
    mov.l	.LFUN_8c2100a0_c78,r1
    and	r1,r6
    dt	r7
    bf	.LFUN_8c2100a0_b86
.LFUN_8c2100a0_c4a:
    mov	r8,r1
    shll2	r1
    add	r1,r10
    mov.l	.LFUN_8c2100a0_c7c,r1
    add	r1,r9
    mov.l	.LFUN_8c2100a0_c80,r1
    and	r1,r9
    dt	r5
    bf	.LFUN_8c2100a0_b7c
.LFUN_8c2100a0_c5c:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2100a0_c6c:
    .long	0x08000000
.LFUN_8c2100a0_c70:
    .long	0x10000000
.LFUN_8c2100a0_c74:
    .long	0x55555556
.LFUN_8c2100a0_c78:
    .long	0xaaaaaaaa
.LFUN_8c2100a0_c7c:
    .long	0xaaaaaaab
.LFUN_8c2100a0_c80:
    .long	0x55555555
    .balign 32, 0
    .size FUN_8c2100a0,.-FUN_8c2100a0
#endif

#endif
