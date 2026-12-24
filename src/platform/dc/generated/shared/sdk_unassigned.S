#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fac20,"ax",@progbits
    .align 5
    .global FUN_8c1fac20
    .type FUN_8c1fac20,@function
FUN_8c1fac20:
    nop
    nop
    nop
    nop
    nop
    mov.l	r1,@-r15
    mov	r0,r1
    mova	.LFUN_8c1fac20_2c,r0
    mov.l	r1,@r0
    mov	#-1,r1
    shll16	r1
    shll8	r1
    add	#36,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1fac20_28,r0
    mov.l	r1,@r0
    mov.l	.LFUN_8c1fac20_34,r1
    mov.l	.LFUN_8c1fac20_2c,r0
    jmp	@r1
    nop
.LFUN_8c1fac20_28:
    .long	.LFUN_8c1fac20_3b8
.LFUN_8c1fac20_2c:
    .long	0x00000000
    .long	0xac004000
.LFUN_8c1fac20_34:
    .long	.LFUN_8c1fac20_b8
    nop
    nop
    nop
    nop
    bra	.LFUN_8c1fac20_5e
    nop
    sts.l	pr,@-r15
    mov.l	r0,@-r15
    mov.l	r4,@-r15
    mov.l	r5,@-r15
    mov.w	.LFUN_8c1fac20_7c,r4
    mov.l	.LFUN_8c1fac20_88,r0
    mov	#2,r5
    jsr	@r0
    nop
    mov.l	@r15+,r5
    mov.l	@r15+,r4
    mov.l	@r15+,r0
    lds.l	@r15+,pr
.LFUN_8c1fac20_5e:
    mov.l	r1,@-r15
    mov	r0,r1
    mova	.LFUN_8c1fac20_84,r0
    mov.l	r1,@r0
    mov	#-1,r1
    shll16	r1
    shll8	r1
    add	#40,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1fac20_80,r0
    mov.l	r1,@r0
    mov.l	.LFUN_8c1fac20_8c,r1
    mov.l	.LFUN_8c1fac20_84,r0
    jmp	@r1
    nop
.LFUN_8c1fac20_7c:
    .short	0x0200
    nop
.LFUN_8c1fac20_80:
    .long	.LFUN_8c1fac20_3b8
.LFUN_8c1fac20_84:
    .long	0x00000000
.LFUN_8c1fac20_88:
    .long	0xac004000
.LFUN_8c1fac20_8c:
    .long	.LFUN_8c1fac20_b8
    rte
    nop
    sts.l	pr,@-r15
    mov.l	r0,@-r15
    mov.l	r4,@-r15
    mov.l	r5,@-r15
    mov.w	.LFUN_8c1fac20_b2,r4
    mov.l	.LFUN_8c1fac20_b4,r0
    mov	#3,r5
    jsr	@r0
    nop
    mov.l	@r15+,r5
    mov.l	@r15+,r4
    mov.l	@r15+,r0
    lds.l	@r15+,pr
    rte
    nop
.LFUN_8c1fac20_b2:
    .short	0x0200
.LFUN_8c1fac20_b4:
    .long	0xac004000
.LFUN_8c1fac20_b8:
    mov.l	@r15+,r1
    stc.l	ssr,@-r15
    stc.l	spc,@-r15
    sts.l	pr,@-r15
    stc.l	gbr,@-r15
    stc.l	vbr,@-r15
    sts.l	mach,@-r15
    sts.l	macl,@-r15
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.l	r7,@-r15
    mov.l	r6,@-r15
    mov.l	r5,@-r15
    mov.l	r4,@-r15
    mov.l	r3,@-r15
    mov.l	r2,@-r15
    mov.l	r1,@-r15
    mov.l	r0,@-r15
    stc.l	sr,@-r15
    sts.l	fpul,@-r15
    sts.l	fpscr,@-r15
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    stc	sr,r0
    mov.l	.LFUN_8c1fac20_210,r1
    and	r1,r0
    or	#240,r0
    ldc	r0,sr
    mov	#-2,r3
    shll8	r3
    stc	vbr,r14
    mov.l	.LFUN_8c1fac20_218,r4
    mov.l	@r4,r4
    mov	r4,r2
    add	r3,r2
    mov	#2,r0
    shll8	r0
    shar	r2
    shar	r2
    shar	r2
    add	r2,r14
    mov.l	@(r0,r14),r14
    tst	r14,r14
    bt	.LFUN_8c1fac20_170
    jsr	@r14
    nop
    mov.l	.LFUN_8c1fac20_214,r0
    stc	sr,r1
    or	r0,r1
    ldc	r1,sr
.LFUN_8c1fac20_170:
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    lds.l	@r15+,fpscr
    lds.l	@r15+,fpul
    ldc.l	@r15+,sr
    mov.l	@r15+,r0
    mov.l	@r15+,r1
    mov.l	@r15+,r2
    mov.l	@r15+,r3
    mov.l	@r15+,r4
    mov.l	@r15+,r5
    mov.l	@r15+,r6
    mov.l	@r15+,r7
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    mov.l	@r15+,r14
    lds.l	@r15+,macl
    lds.l	@r15+,mach
    ldc.l	@r15+,vbr
    ldc.l	@r15+,gbr
    lds.l	@r15+,pr
    ldc.l	@r15+,spc
    ldc.l	@r15+,ssr
    mov.l	r0,@-r15
    mov.l	r1,@-r15
    mov.l	.LFUN_8c1fac20_218,r1
    mov	#2,r0
    mov.l	@r1,r1
    shll8	r0
    cmp/ge	r0,r1
    bf.s	.LFUN_8c1fac20_208
    mov.l	@r15+,r1
    stc	vbr,r0
    jmp	@r0
    mov.l	@r15+,r0
.LFUN_8c1fac20_208:
    mov.l	@r15+,r0
    rte
    nop
    nop
.LFUN_8c1fac20_210:
    .long	0xefffffff
.LFUN_8c1fac20_214:
    .long	0x10000000
.LFUN_8c1fac20_218:
    .long	.LFUN_8c1fac20_3b8
    mov	r0,r1
    mova	.LFUN_8c1fac20_3c4,r0
    mov.l	r1,@-r0
    add	#-4,r0
    mov.l	@r0,r1
    add	#1,r1
    mov.l	r1,@r0
    add	#4,r0
    dt	r1
    mov.l	@r0,r0
    bf.s	.LFUN_8c1fac20_242
    mov.l	@r15+,r1
    mov.l	r0,@-r15
    mova	.LFUN_8c1fac20_3b0,r0
    add	#4,r15
    mov.l	r15,@r0
    add	#-4,r15
    mov.l	@r15+,r0
    mov.l	.LFUN_8c1fac20_3b4,r15
.LFUN_8c1fac20_242:
    stc.l	ssr,@-r15
    stc.l	spc,@-r15
    sts.l	pr,@-r15
    stc.l	gbr,@-r15
    stc.l	vbr,@-r15
    sts.l	mach,@-r15
    sts.l	macl,@-r15
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.l	r7,@-r15
    mov.l	r6,@-r15
    mov.l	r5,@-r15
    mov.l	r4,@-r15
    mov.l	r3,@-r15
    mov.l	r2,@-r15
    mov.l	r1,@-r15
    mov.l	r0,@-r15
    stc.l	sr,@-r15
    sts.l	fpul,@-r15
    sts.l	fpscr,@-r15
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    stc	sr,r0
    mov.l	.LFUN_8c1fac20_3a4,r1
    and	r1,r0
    or	#240,r0
    ldc	r0,sr
    mov	#-2,r3
    shll8	r3
    stc	vbr,r14
    mova	.LFUN_8c1fac20_3b8,r0
    mov.l	@r0,r4
    mov	r4,r2
    add	r3,r2
    mov	#2,r0
    shll8	r0
    shar	r2
    shar	r2
    shar	r2
    add	r2,r14
    mov.l	@(r0,r14),r14
    tst	r14,r14
    bt	.LFUN_8c1fac20_2f0
    jsr	@r14
    nop
.LFUN_8c1fac20_2f0:
    mov.l	.LFUN_8c1fac20_3a8,r0
    stc	sr,r1
    or	r0,r1
    ldc	r1,sr
    mova	.LFUN_8c1fac20_3bc,r0
    mov.l	@r0,r1
    add	#-1,r1
    mov.l	r1,@r0
    tst	r1,r1
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    lds.l	@r15+,fpscr
    lds.l	@r15+,fpul
    mov.l	@r15+,r4
    mov.l	@r15+,r0
    mov.l	@r15+,r1
    mov.l	@r15+,r2
    mov.l	@r15+,r3
    mov.l	@r15+,r4
    mov.l	@r15+,r5
    mov.l	@r15+,r6
    mov.l	@r15+,r7
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    mov.l	@r15+,r14
    lds.l	@r15+,macl
    lds.l	@r15+,mach
    ldc.l	@r15+,vbr
    ldc.l	@r15+,gbr
    lds.l	@r15+,pr
    ldc.l	@r15+,spc
    ldc.l	@r15+,ssr
    bf	.LFUN_8c1fac20_386
    mov.l	.LFUN_8c1fac20_3b0,r15
.LFUN_8c1fac20_386:
    mov.l	r0,@-r15
    mov.l	r1,@-r15
    mov.l	.LFUN_8c1fac20_3ac,r1
    mov	#2,r0
    mov.l	@r1,r1
    shll8	r0
    cmp/ge	r0,r1
    bf.s	.LFUN_8c1fac20_39e
    mov.l	@r15+,r1
    stc	vbr,r0
    jmp	@r0
    mov.l	@r15+,r0
.LFUN_8c1fac20_39e:
    mov.l	@r15+,r0
    rte
    nop
.LFUN_8c1fac20_3a4:
    .long	0xefffffff
.LFUN_8c1fac20_3a8:
    .long	0x30000000
.LFUN_8c1fac20_3ac:
    .long	.LFUN_8c1fac20_3b8
    .global _syIntLastStack
_syIntLastStack:
.LFUN_8c1fac20_3b0:
    .long	0x00000000
    .global _syIntIntStack
_syIntIntStack:
.LFUN_8c1fac20_3b4:
    .long	0x00000000
.LFUN_8c1fac20_3b8:
    .long	0x00000000
    .global _syIntNestCount
_syIntNestCount:
.LFUN_8c1fac20_3bc:
    .long	0x00000000
    .long	0x00000000
.LFUN_8c1fac20_3c4:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .size FUN_8c1fac20,.-FUN_8c1fac20
#endif

#endif
