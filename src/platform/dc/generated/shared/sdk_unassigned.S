#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1ee000,"ax",@progbits
    .align 5
    .global FUN_8c1ee000
    .type FUN_8c1ee000,@function
FUN_8c1ee000:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LFUN_8c1ee000_14
    mov.l	@r4,r2
    mov	#1,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1ee000_14
    mov.l	@(16,r4),r1
    mov.l	r1,@(60,r4)
.LFUN_8c1ee000_14:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1ee000,.-FUN_8c1ee000

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1eeb00,"ax",@progbits
    .align 5
    .global FUN_8c1eeb00
    .type FUN_8c1eeb00,@function
FUN_8c1eeb00:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1eeb00_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1eeb00_18:
    .long	FUN_8c1eea20
    .balign 32
    .size FUN_8c1eeb00,.-FUN_8c1eeb00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f0260,"ax",@progbits
    .align 5
    .global FUN_8c1f0260
    .type FUN_8c1f0260,@function
FUN_8c1f0260:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    tst	r8,r8
    bt	.LFUN_8c1f0260_20
    mov	r8,r1
    add	#76,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f0260_26
.LFUN_8c1f0260_20:
    mov	#-10,r0
    bra	.LFUN_8c1f0260_de
    nop
.LFUN_8c1f0260_26:
    mov.l	@r8,r1
    mov.l	@(28,r1),r1
    tst	r1,r1
    bf	.LFUN_8c1f0260_60
    mov.l	@(8,r8),r1
    mov.l	@(20,r8),r2
    mov	r1,r4
    add	r2,r4
    mov.l	@(16,r8),r2
    add	r1,r2
    cmp/ge	r2,r4
    bf	.LFUN_8c1f0260_46
    mov	#0,r1
    mov.l	r1,@(24,r8)
    bra	.LFUN_8c1f0260_58
    nop
.LFUN_8c1f0260_46:
    mov	r4,r1
    add	r9,r1
    cmp/gt	r2,r1
    bf	.LFUN_8c1f0260_52
    mov	r2,r9
    sub	r4,r9
.LFUN_8c1f0260_52:
    tst	r9,r9
    bf	.LFUN_8c1f0260_66
    mov.l	r9,@(24,r8)
.LFUN_8c1f0260_58:
    mov	r8,r2
    add	#80,r2
    mov	#1,r1
    mov.w	r1,@r2
.LFUN_8c1f0260_60:
    mov	#0,r0
    bra	.LFUN_8c1f0260_de
    nop
.LFUN_8c1f0260_66:
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov.l	@(4,r1),r1
    mov	r9,r5
    mov	#0,r7
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bt	.LFUN_8c1f0260_c0
    mov.l	r10,@(60,r8)
    mov.l	r9,@(28,r8)
    mov	r8,r2
    add	#80,r2
    mov	#2,r1
    mov.w	r1,@r2
    mov	r8,r1
    add	#74,r1
    mov	#1,r2
    mov.w	r2,@r1
    add	#-2,r1
    mov.w	r2,@r1
    mov	#0,r1
    mov.l	r1,@(24,r8)
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
    bra	.LFUN_8c1f0260_c8
    nop
    nop
    nop
    nop
.LFUN_8c1f0260_c0:
    mov	r8,r2
    add	#80,r2
    mov	#1,r1
    mov.w	r1,@r2
.LFUN_8c1f0260_c8:
    stc	sr,r1
    mov.w	.LFUN_8c1f0260_f0,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r10,r10
    bt	.LFUN_8c1f0260_60
    mov	r9,r0
.LFUN_8c1f0260_de:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f0260_f0:
    .short	0xff0f
    .balign 32
    .size FUN_8c1f0260,.-FUN_8c1f0260
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f2d00,"ax",@progbits
    .align 5
    .global FUN_8c1f2d00
    .type FUN_8c1f2d00,@function
FUN_8c1f2d00:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r7
    mov	r4,r0
    add	#4,r0
    mov.l	@r4,r6
    mov	#0,r3
    mov.l	.LFUN_8c1f2d00_3c,r2
    mov	#31,r8
.LFUN_8c1f2d00_14:
    tst	r2,r6
    bt	.LFUN_8c1f2d00_28
    cmp/eq	r2,r5
    bt	.LFUN_8c1f2d00_32
    add	#1,r7
    mov	r7,r1
    shll2	r1
    add	#4,r1
    mov	r4,r0
    add	r1,r0
.LFUN_8c1f2d00_28:
    add	#1,r3
    shlr	r2
    cmp/gt	r8,r3
    bf	.LFUN_8c1f2d00_14
    mov	#0,r0
.LFUN_8c1f2d00_32:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2d00_3c:
    .long	0x80000000
    .size FUN_8c1f2d00,.-FUN_8c1f2d00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f2d40,"ax",@progbits
    .align 5
    .global FUN_8c1f2d40
    .type FUN_8c1f2d40,@function
FUN_8c1f2d40:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f2d40_70,r1
    mov	r5,r4
    mov	#1,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2d40_60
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
    bra	.LFUN_8c1f2d40_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f2d40_60:
    mov	#-1,r0
.LFUN_8c1f2d40_62:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f2d40_70:
    .long	FUN_8c1f2d00
    .balign 32
    .size FUN_8c1f2d40,.-FUN_8c1f2d40
#endif

    .section .text.FUN_8c1f7700,"ax",@progbits
    .align 5
    .global FUN_8c1f7700
    .type FUN_8c1f7700,@function
FUN_8c1f7700:
    mov.l	r14,@-r15
    mov	r15,r14
    add	#4,r6
    mov.b	@r6,r1
    extu.b	r1,r0
    mov	#6,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c1f7700_20
    mov	#5,r1
    cmp/ge	r1,r0
    bt	.LFUN_8c1f7700_80
    tst	r0,r0
    bt	.LFUN_8c1f7700_80
    bra	.LFUN_8c1f7700_a0
    nop
    nop
.LFUN_8c1f7700_20:
    mov.w	.LFUN_8c1f7700_aa,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c1f7700_60
    cmp/gt	r1,r0
    bt	.LFUN_8c1f7700_40
    cmp/eq	#8,r0
    bt	.LFUN_8c1f7700_80
    bra	.LFUN_8c1f7700_a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f7700_40:
    mov.w	.LFUN_8c1f7700_ac,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c1f7700_80
    bra	.LFUN_8c1f7700_a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f7700_60:
    mov.l	.LFUN_8c1f7700_b0,r0
    bra	.LFUN_8c1f7700_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f7700_80:
    mov	#0,r0
    bra	.LFUN_8c1f7700_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f7700_a0:
    mov.l	.LFUN_8c1f7700_b4,r0
.LFUN_8c1f7700_a2:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f7700_aa:
    .short	0x00fc
.LFUN_8c1f7700_ac:
    .short	0x00ff
    nop
.LFUN_8c1f7700_b0:
    .long	0xff0000fc
.LFUN_8c1f7700_b4:
    .long	0xff000000
    .balign 32
    .size FUN_8c1f7700,.-FUN_8c1f7700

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
.LFUN_8c1fac20_3b0:
    .long	0x00000000
.LFUN_8c1fac20_3b4:
    .long	0x00000000
.LFUN_8c1fac20_3b8:
    .long	0x00000000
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

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2084c0,"ax",@progbits
    .align 5
    .global FUN_8c2084c0
    .type FUN_8c2084c0,@function
FUN_8c2084c0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(8,r14),r1
    mov.l	@(12,r14),r2
    add	#-8,r15
    extu.b	r5,r5
    mov.l	r1,@r15
    mov.l	r2,@(4,r15)
    mov.l	.LFUN_8c2084c0_24,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2084c0_24:
    .long	FUN_8c1f5340
    .balign 32, 0
    .size FUN_8c2084c0,.-FUN_8c2084c0
#endif

    .section .text.FUN_8c20fd20,"ax",@progbits
    .align 5
    .global FUN_8c20fd20
    .type FUN_8c20fd20,@function
FUN_8c20fd20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r5,r0
    cmp/gt	r4,r0
    bf	.LFUN_8c20fd20_c
    mov	r4,r0
.LFUN_8c20fd20_c:
    cmp/eq	#32,r0
    bf	.LFUN_8c20fd20_14
    bra	.LFUN_8c20fd20_120
    nop
.LFUN_8c20fd20_14:
    mov	#32,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c20fd20_60
    cmp/eq	#4,r0
    bt	.LFUN_8c20fd20_e0
    mov	#4,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c20fd20_40
    cmp/eq	#1,r0
    bt	.LFUN_8c20fd20_a0
    cmp/eq	#2,r0
    bt	.LFUN_8c20fd20_c0
.LFUN_8c20fd20_2c:
    bra	.LFUN_8c20fd20_1e0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_40:
    cmp/eq	#8,r0
    bt	.LFUN_8c20fd20_2c
    cmp/eq	#16,r0
    bt	.LFUN_8c20fd20_100
    bra	.LFUN_8c20fd20_1e0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_60:
    mov.w	.LFUN_8c20fd20_1ea,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20fd20_6a
    bra	.LFUN_8c20fd20_180
    nop
.LFUN_8c20fd20_6a:
    cmp/gt	r1,r0
    bt	.LFUN_8c20fd20_80
    cmp/eq	#64,r0
    bt	.LFUN_8c20fd20_140
    add	#-128,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20fd20_7c
    bra	.LFUN_8c20fd20_160
    nop
.LFUN_8c20fd20_7c:
    bra	.LFUN_8c20fd20_1e0
    nop
.LFUN_8c20fd20_80:
    mov.w	.LFUN_8c20fd20_1ec,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20fd20_8a
    bra	.LFUN_8c20fd20_1a0
    nop
.LFUN_8c20fd20_8a:
    mov.w	.LFUN_8c20fd20_1ee,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20fd20_94
    bra	.LFUN_8c20fd20_1c0
    nop
.LFUN_8c20fd20_94:
    bra	.LFUN_8c20fd20_1e0
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_a0:
    mov	#0,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_c0:
    mov	#1,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_e0:
    mov	#2,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_100:
    mov	#4,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_120:
    mov	#5,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_140:
    mov	#6,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_160:
    mov	#7,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_180:
    mov	#8,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_1a0:
    mov	#9,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_1c0:
    mov	#10,r0
    bra	.LFUN_8c20fd20_1e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20fd20_1e0:
    mov	#3,r0
.LFUN_8c20fd20_1e2:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20fd20_1ea:
    .short	0x0100
.LFUN_8c20fd20_1ec:
    .short	0x0200
.LFUN_8c20fd20_1ee:
    .short	0x0400
    .balign 32
    .size FUN_8c20fd20,.-FUN_8c20fd20

    .section .text.FUN_8c20ff20,"ax",@progbits
    .align 5
    .global FUN_8c20ff20
    .type FUN_8c20ff20,@function
FUN_8c20ff20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	@r8,r1
    extu.w	r1,r0
    cmp/eq	#3,r0
    bf	.LFUN_8c20ff20_20
    mov.l	.LFUN_8c20ff20_78,r1
    jsr	@r1
    nop
    bra	.LFUN_8c20ff20_68
    nop
    nop
    nop
.LFUN_8c20ff20_20:
    mov.l	@(24,r8),r0
    and	#8,r0
    tst	r0,r0
    bt	.LFUN_8c20ff20_2e
    mov.l	.LFUN_8c20ff20_7c,r1
    bra	.LFUN_8c20ff20_38
    nop
.LFUN_8c20ff20_2e:
    mov.l	@(24,r8),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c20ff20_60
    mov.l	.LFUN_8c20ff20_80,r1
.LFUN_8c20ff20_38:
    mov	r8,r4
    jsr	@r1
    nop
    bra	.LFUN_8c20ff20_68
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20ff20_60:
    mov.l	.LFUN_8c20ff20_84,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c20ff20_68:
    mov.l	r0,@(20,r8)
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c20ff20_78:
    .long	FUN_8c210160
.LFUN_8c20ff20_7c:
    .long	FUN_8c210040
.LFUN_8c20ff20_80:
    .long	FUN_8c2100e0
.LFUN_8c20ff20_84:
    .long	FUN_8c20ffc0
    .balign 32
    .size FUN_8c20ff20,.-FUN_8c20ff20

    .section .text.FUN_8c20ffc0,"ax",@progbits
    .align 5
    .global FUN_8c20ffc0
    .type FUN_8c20ffc0,@function
FUN_8c20ffc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(12,r4),r7
    mov.l	@(16,r4),r3
    mul.l	r3,r7
    sts	macl,r5
    mov.l	@(24,r4),r1
    mov	#1,r0
    and	r0,r1
    tst	r1,r1
    bt	.LFUN_8c20ffc0_4a
    shlr	r7
    shlr	r3
    mov	r3,r2
    cmp/hi	r7,r3
    bf	.LFUN_8c20ffc0_22
    mov	r7,r2
.LFUN_8c20ffc0_22:
    mov	#1,r1
    mov	r1,r6
    cmp/hi	r1,r2
    bf	.LFUN_8c20ffc0_3a
.LFUN_8c20ffc0_2a:
    mul.l	r3,r7
    sts	macl,r1
    add	r1,r5
    shlr	r7
    shlr	r3
    shlr	r2
    cmp/hi	r6,r2
    bt	.LFUN_8c20ffc0_2a
.LFUN_8c20ffc0_3a:
    cmp/eq	r3,r7
    bf	.LFUN_8c20ffc0_44
    add	#4,r5
    bra	.LFUN_8c20ffc0_4a
    nop
.LFUN_8c20ffc0_44:
    mul.l	r3,r7
    sts	macl,r1
    add	r1,r5
.LFUN_8c20ffc0_4a:
    mov.l	@(4,r4),r1
    mov	r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20ffc0_58
    add	r5,r5
    bra	.LFUN_8c20ffc0_5a
    nop
.LFUN_8c20ffc0_58:
    shll2	r5
.LFUN_8c20ffc0_5a:
    mov	r5,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c20ffc0,.-FUN_8c20ffc0

    .section .text.FUN_8c210040,"ax",@progbits
    .align 5
    .global FUN_8c210040
    .type FUN_8c210040,@function
FUN_8c210040:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(12,r4),r6
    mov	r6,r7
    shlr	r7
    mov.l	@(16,r4),r3
    mov	r3,r2
    shlr	r2
    mul.l	r2,r7
    sts	macl,r5
    mov.l	@(24,r4),r1
    mov	#1,r0
    and	r0,r1
    tst	r1,r1
    bt	.LFUN_8c210040_60
    mov	r6,r7
    shlr2	r7
    mov	r3,r2
    shlr2	r2
    mov	r2,r3
    cmp/hi	r7,r2
    bf	.LFUN_8c210040_2e
    mov	r7,r3
.LFUN_8c210040_2e:
    mov	#1,r1
    mov	r1,r6
    cmp/hi	r1,r3
    bf	.LFUN_8c210040_46
.LFUN_8c210040_36:
    mul.l	r2,r7
    sts	macl,r1
    add	r1,r5
    shlr	r7
    shlr	r2
    shlr	r3
    cmp/hi	r6,r3
    bt	.LFUN_8c210040_36
.LFUN_8c210040_46:
    cmp/eq	r2,r7
    bf	.LFUN_8c210040_50
    add	#2,r5
    bra	.LFUN_8c210040_56
    nop
.LFUN_8c210040_50:
    mul.l	r2,r7
    sts	macl,r1
    add	r1,r5
.LFUN_8c210040_56:
    add	#10,r5
    bra	.LFUN_8c210040_72
    nop
    nop
    nop
.LFUN_8c210040_60:
    mov.l	@(12,r4),r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c210040_72
    mov.l	@(16,r4),r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c210040_72
    add	#16,r5
.LFUN_8c210040_72:
    mov.w	.LFUN_8c210040_80,r1
    add	r1,r5
    mov	r5,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c210040_80:
    .short	0x0800
    .balign 32
    .size FUN_8c210040,.-FUN_8c210040

    .section .text.FUN_8c2100e0,"ax",@progbits
    .align 5
    .global FUN_8c2100e0
    .type FUN_8c2100e0,@function
FUN_8c2100e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(12,r4),r7
    mov.l	@(16,r4),r3
    mul.l	r3,r7
    sts	macl,r0
    mov.l	@(24,r4),r1
    mov	#1,r2
    and	r2,r1
    tst	r1,r1
    bt	.LFUN_8c2100e0_5a
    shlr	r7
    shlr	r3
    mov	r3,r2
    cmp/hi	r7,r3
    bf	.LFUN_8c2100e0_22
    mov	r7,r2
.LFUN_8c2100e0_22:
    mov	#1,r1
    mov	r1,r6
    cmp/hi	r1,r2
    bf	.LFUN_8c2100e0_3a
.LFUN_8c2100e0_2a:
    mul.l	r3,r7
    sts	macl,r1
    add	r1,r0
    shlr	r7
    shlr	r3
    shlr	r2
    cmp/hi	r6,r2
    bt	.LFUN_8c2100e0_2a
.LFUN_8c2100e0_3a:
    cmp/eq	r3,r7
    bf	.LFUN_8c2100e0_44
    add	#1,r0
    bra	.LFUN_8c2100e0_4a
    nop
.LFUN_8c2100e0_44:
    mul.l	r3,r7
    sts	macl,r1
    add	r1,r0
.LFUN_8c2100e0_4a:
    mov.l	@(8,r4),r2
    mov.l	.LFUN_8c2100e0_70,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c2100e0_58
    add	#43,r0
    bra	.LFUN_8c2100e0_5a
    nop
.LFUN_8c2100e0_58:
    add	#11,r0
.LFUN_8c2100e0_5a:
    mov.l	@(8,r4),r2
    mov.l	.LFUN_8c2100e0_70,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c2100e0_68
    cmp/eq	#1,r0
    bt	.LFUN_8c2100e0_68
    shlr	r0
.LFUN_8c2100e0_68:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2100e0_70:
    .long	0x28000000
    .balign 32
    .size FUN_8c2100e0,.-FUN_8c2100e0

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2200e0,"ax",@progbits
    .align 3
    .global FUN_8c2200e0
    .type FUN_8c2200e0,@function
FUN_8c2200e0:
    mov.l	r14,@-r15
    mov	r4,r7
    mov	r5,r3
    mov	r6,r0
    cmp/hs	r3,r7
    mov	r15,r14
    bf.s	.LFUN_8c2200e0_40
    mov	r7,r2
    mov	r0,r1
    tst	r1,r1
    bt.s	.LFUN_8c2200e0_6e
    add	#-1,r0
.LFUN_8c2200e0_18:
    mov.b	@(r0,r5),r1
    mov.b	r1,@(r0,r7)
    mov	r0,r1
    tst	r1,r1
    bf.s	.LFUN_8c2200e0_18
    add	#-1,r0
    bra	.LFUN_8c2200e0_70
    mov	r7,r0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2200e0_40:
    bra	.LFUN_8c2200e0_68
    mov	r0,r1
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2200e0_60:
    mov.b	@r3+,r1
    mov.b	r1,@r2
    mov	r0,r1
    add	#1,r2
.LFUN_8c2200e0_68:
    tst	r1,r1
    bf.s	.LFUN_8c2200e0_60
    add	#-1,r0
.LFUN_8c2200e0_6e:
    mov	r7,r0
.LFUN_8c2200e0_70:
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    .balign 8, 0
    .size FUN_8c2200e0,.-FUN_8c2200e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.strncat,"ax",@progbits
    .align 5
    .global _strncat
    .type _strncat,@function
_strncat:
    mov	r4,r2
    mov.l	r14,@-r15
    mov	r4,r0
    mov	r6,r3
    and	#3,r0
    tst	r0,r0
    bt.s	.Lstrncat_3a
    mov	r15,r14
    mov.l	@r4,r2
    mov.l	.Lstrncat_80,r6
    mov	r2,r1
    mov.l	.Lstrncat_84,r7
    not	r2,r2
    add	r6,r1
    and	r2,r1
    tst	r7,r1
    bf.s	.Lstrncat_38
    mov	r4,r0
    add	#4,r0
.Lstrncat_26:
    mov.l	@r0,r2
    mov	r2,r1
    add	r6,r1
    not	r2,r2
    and	r2,r1
    tst	r7,r1
    bt.s	.Lstrncat_26
    add	#4,r0
    add	#-4,r0
.Lstrncat_38:
    mov	r0,r2
.Lstrncat_3a:
    mov.b	@r2,r1
    mov	r3,r0
    tst	r1,r1
    bt.s	.Lstrncat_50
    add	#-1,r0
    add	#1,r2
.Lstrncat_46:
    mov.b	@r2,r1
    tst	r1,r1
    bf.s	.Lstrncat_46
    add	#1,r2
    add	#-1,r2
.Lstrncat_50:
    bra	.Lstrncat_6a
    mov	r0,r3
    nop
    nop
    nop
    nop
    nop
    nop
.Lstrncat_60:
    tst	r3,r3
    bf	.Lstrncat_66
    mov.b	r3,@r2
.Lstrncat_66:
    add	#-1,r3
    mov	r3,r0
.Lstrncat_6a:
    cmp/eq	#-1,r0
    bt	.Lstrncat_78
    mov.b	@r5+,r1
    mov.b	r1,@r2
    tst	r1,r1
    bf.s	.Lstrncat_60
    add	#1,r2
.Lstrncat_78:
    mov	r4,r0
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.Lstrncat_80:
    .long	0xfefefeff
.Lstrncat_84:
    .long	0x80808080
    .balign 32, 0
    .size _strncat,.-_strncat
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2209a0,"ax",@progbits
    .align 5
    .global FUN_8c2209a0
    .type FUN_8c2209a0,@function
FUN_8c2209a0:
    mov	r4,r0
    mov.l	r14,@-r15
    tst	r0,r0
    bf.s	.LFUN_8c2209a0_16
    mov	r15,r14
    mov.l	@r6,r0
    tst	r0,r0
    bf	.LFUN_8c2209a0_16
    mov	#0,r0
    bra	.LFUN_8c2209a0_80
    nop
.LFUN_8c2209a0_16:
    mov	r5,r2
    mov.b	@r2+,r1
    tst	r1,r1
    bt.s	.LFUN_8c2209a0_2c
    mov.b	@r0+,r3
    cmp/eq	r1,r3
.LFUN_8c2209a0_22:
    bt	.LFUN_8c2209a0_16
    mov.b	@r2+,r1
    tst	r1,r1
    bf.s	.LFUN_8c2209a0_22
    cmp/eq	r1,r3
.LFUN_8c2209a0_2c:
    tst	r3,r3
    bf	.LFUN_8c2209a0_36
    mov.l	r3,@r6
    bra	.LFUN_8c2209a0_80
    mov	#0,r0
.LFUN_8c2209a0_36:
    mov	r0,r7
    add	#-1,r7
    mov.b	@r0+,r3
    mov	r5,r2
.LFUN_8c2209a0_3e:
    mov	#0,r4
.LFUN_8c2209a0_40:
    mov.b	@r2+,r1
    cmp/eq	r3,r1
    bf.s	.LFUN_8c2209a0_60
    tst	r1,r1
    bf	.LFUN_8c2209a0_50
    mov	#0,r0
    bra	.LFUN_8c2209a0_56
    mov.l	r0,@r6
.LFUN_8c2209a0_50:
    mov.b	r4,@-r0
    add	#1,r0
    mov.l	r0,@r6
.LFUN_8c2209a0_56:
    bra	.LFUN_8c2209a0_80
    mov	r7,r0
    nop
    nop
    nop
.LFUN_8c2209a0_60:
    bf	.LFUN_8c2209a0_40
    mov.b	@r0+,r3
    bra	.LFUN_8c2209a0_3e
    mov	r5,r2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2209a0_80:
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    .balign 32, 0
    .size FUN_8c2209a0,.-FUN_8c2209a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c220ba0,"ax",@progbits
    .align 5
    .global FUN_8c220ba0
    .type FUN_8c220ba0,@function
FUN_8c220ba0:
    mova	.LFUN_8c220ba0_3c,r0
    fmov	@r0+,fr2
    fmov	fr4,fr3
    mov.l	r14,@-r15
    fcmp/gt	fr2,fr3
    bt.s	.LFUN_8c220ba0_16
    mov	r15,r14
    fmov	@r0,fr1
    fcmp/gt	fr3,fr1
    bf.s	.LFUN_8c220ba0_2e
    ftrc	fr3,fpul
.LFUN_8c220ba0_16:
    mova	.LFUN_8c220ba0_44,r0
    fmov	@r0,fr1
    fmul	fr3,fr1
    ftrc	fr1,fpul
    float	fpul,fr1
    fmul	fr2,fr1
    fmov	fr3,fr0
    fsub	fr1,fr0
    ftrc	fr0,fpul
    float	fpul,fr2
    bra	.LFUN_8c220ba0_30
    fadd	fr1,fr2
.LFUN_8c220ba0_2e:
    float	fpul,fr2
.LFUN_8c220ba0_30:
    fsub	fr2,fr3
    fmov	fr2,@r4
    fmov	fr3,fr0
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c220ba0_3c:
    .long	0x4f000000
    .long	0xcf000000
.LFUN_8c220ba0_44:
    .long	0x30000000
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .size FUN_8c220ba0,.-FUN_8c220ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2211e0,"ax",@progbits
    .align 5
    .global FUN_8c2211e0
    .type FUN_8c2211e0,@function
FUN_8c2211e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    exts.b	r7,r7
    fldi0	fr1
    add	#-4,r15
    mov	r6,r8
    mov	r15,r14
    fcmp/eq	fr1,fr4
    mov.l	@(28,r14),r11
    mov	r5,r9
    bt.s	.LFUN_8c2211e0_40
    mov	r4,r10
    mov.l	.LFUN_8c2211e0_10c,r1
    mova	.LFUN_8c2211e0_110,r0
    fmov	@r0,fr1
    mov	r14,r4
    jsr	@r1
    fmul	fr1,fr4
    bra	.LFUN_8c2211e0_4a
    fmov	@r14,fr2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2211e0_40:
    add	#-48,r7
    lds	r7,fpul
    float	fpul,fr1
    fmov	fr1,@r14
    fmov	@r14,fr2
.LFUN_8c2211e0_4a:
    mova	.LFUN_8c2211e0_114,r0
    fmov	@r0,fr1
    fcmp/gt	fr1,fr2
    bf.s	.LFUN_8c2211e0_c0
    mov	#57,r3
    mov	#48,r2
    bra	.LFUN_8c2211e0_82
    mov	#49,r7
    nop
    nop
    nop
.LFUN_8c2211e0_60:
    bf.s	.LFUN_8c2211e0_80
    mov.b	r2,@r8
    tst	r10,r10
    bf.s	.LFUN_8c2211e0_a0
    mov	r9,r8
    add	#-1,r8
    mov.b	r7,@r8
    bra	.LFUN_8c2211e0_f6
    mov	r8,r9
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2211e0_80:
    add	#-1,r8
.LFUN_8c2211e0_82:
    mov.b	@r8,r0
    cmp/eq	#46,r0
    bf	.LFUN_8c2211e0_8a
    add	#-1,r8
.LFUN_8c2211e0_8a:
    mov.b	@r8,r1
    add	#1,r1
    mov.b	r1,@r8
    exts.b	r1,r1
    cmp/gt	r3,r1
    bt.s	.LFUN_8c2211e0_60
    cmp/eq	r9,r8
    bra	.LFUN_8c2211e0_f8
    mov	r9,r0
    nop
    nop
.LFUN_8c2211e0_a0:
    mov	#49,r1
    mov.b	r1,@r9
    mov.l	@r10,r1
    add	#1,r1
    bra	.LFUN_8c2211e0_f6
    mov.l	r1,@r10
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2211e0_c0:
    mov.b	@r11,r0
    cmp/eq	#45,r0
    bf.s	.LFUN_8c2211e0_f6
    mov	#0,r1
    bra	.LFUN_8c2211e0_e8
    mov.b	@r8,r0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2211e0_e0:
    bf	.LFUN_8c2211e0_e4
    mov.b	r1,@r11
.LFUN_8c2211e0_e4:
    add	#-1,r8
    mov.b	@r8,r0
.LFUN_8c2211e0_e8:
    cmp/eq	#46,r0
    bf	.LFUN_8c2211e0_ee
    add	#-1,r8
.LFUN_8c2211e0_ee:
    mov.b	@r8,r0
    cmp/eq	#48,r0
    bt.s	.LFUN_8c2211e0_e0
    cmp/eq	r9,r8
.LFUN_8c2211e0_f6:
    mov	r9,r0
.LFUN_8c2211e0_f8:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
    nop
.LFUN_8c2211e0_10c:
    .long	FUN_8c220ba0
.LFUN_8c2211e0_110:
    .long	0x41200000
.LFUN_8c2211e0_114:
    .long	0x40800000
    .long	0x00090009
    .long	0x00090009
    .size FUN_8c2211e0,.-FUN_8c2211e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c221300,"ax",@progbits
    .align 5
    .global FUN_8c221300
    .type FUN_8c221300,@function
FUN_8c221300:
    mov.l	r8,@-r15
    mov.w	.LFUN_8c221300_9e,r3
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r4,r0
    sub	r3,r15
    mov.b	r6,@r0
    mov	r15,r14
    mov	r5,r3
    cmp/pz	r3
    bt.s	.LFUN_8c221300_22
    add	#1,r0
    mov	#45,r1
    bra	.LFUN_8c221300_24
    neg	r3,r3
.LFUN_8c221300_22:
    mov	#43,r1
.LFUN_8c221300_24:
    mov.b	r1,@r0
    add	#1,r0
    mov.w	.LFUN_8c221300_9e,r6
    mov	#9,r1
    cmp/gt	r1,r3
    bf.s	.LFUN_8c221300_80
    add	r14,r6
    mov.l	.LFUN_8c221300_a0,r10
    mov	#10,r9
    mov	r1,r8
.LFUN_8c221300_38:
    mov	r3,r4
    jsr	@r10
    mov	#10,r5
    sts	fpul,r7
    mul.l	r9,r7
    sts	macl,r1
    sub	r1,r3
    add	#48,r3
    mov.b	r3,@-r6
    mov	r7,r3
    cmp/gt	r8,r3
    bt	.LFUN_8c221300_38
    add	#48,r3
    mov.w	.LFUN_8c221300_9e,r1
    mov.b	r3,@-r6
    add	r14,r1
    cmp/hs	r1,r6
    bt.s	.LFUN_8c221300_8c
    mov	r1,r2
.LFUN_8c221300_5e:
    mov.b	@r6+,r1
    mov.b	r1,@r0
    cmp/hs	r2,r6
    bf.s	.LFUN_8c221300_5e
    add	#1,r0
    bra	.LFUN_8c221300_8c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c221300_80:
    mov	#48,r1
    add	#48,r3
    mov.b	r1,@r0
    add	#1,r0
    mov.b	r3,@r0
    add	#1,r0
.LFUN_8c221300_8c:
    mov.w	.LFUN_8c221300_9e,r7
    add	r7,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.LFUN_8c221300_9e:
    .short	0x0134
.LFUN_8c221300_a0:
    .long	___sdivsi3_i4
    .balign 32
    .size FUN_8c221300,.-FUN_8c221300
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2220c0,"ax",@progbits
    .align 5
    .global FUN_8c2220c0
    .type FUN_8c2220c0,@function
FUN_8c2220c0:
    mov.l	r8,@-r15
    mov	r4,r0
    mov	r6,r7
    mov.l	r9,@-r15
    mov	#3,r3
    mov.l	r10,@-r15
    cmp/hi	r3,r7
    mov.l	r14,@-r15
    mov	r0,r2
    bf.s	.LFUN_8c2220c0_1e
    mov	r15,r14
    and	#3,r0
    tst	r0,r0
    bt.s	.LFUN_8c2220c0_60
    mov	r2,r0
.LFUN_8c2220c0_1e:
    add	#-1,r7
    mov	r7,r0
    cmp/eq	#-1,r0
    bt.s	.LFUN_8c2220c0_ca
    mov	#0,r0
.LFUN_8c2220c0_28:
    mov.b	@r2,r1
    extu.b	r1,r1
    cmp/eq	r5,r1
    bt.s	.LFUN_8c2220c0_40
    add	#-1,r7
    mov	r7,r0
    cmp/eq	#-1,r0
    bf.s	.LFUN_8c2220c0_28
    add	#1,r2
    bra	.LFUN_8c2220c0_ca
    mov	#0,r0
    nop
.LFUN_8c2220c0_40:
    bra	.LFUN_8c2220c0_ca
    mov	r2,r0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2220c0_60:
    mov	#0,r4
    mov	#0,r1
    mov	r3,r2
.LFUN_8c2220c0_66:
    add	#1,r1
    shll8	r4
    cmp/hi	r2,r1
    bf.s	.LFUN_8c2220c0_66
    add	r5,r4
    mov	#4,r1
    cmp/hi	r1,r7
    bf	.LFUN_8c2220c0_aa
    mov	r1,r8
    mov.l	.LFUN_8c2220c0_d8,r10
    mov.l	.LFUN_8c2220c0_dc,r9
.LFUN_8c2220c0_7c:
    mov.l	@r0,r2
    xor	r4,r2
    mov	r2,r1
    add	r10,r1
    not	r2,r2
    and	r2,r1
    tst	r9,r1
    bt.s	.LFUN_8c2220c0_a2
    mov	r0,r2
    mov	#0,r3
    mov	#3,r6
.LFUN_8c2220c0_92:
    mov.b	@r2,r1
    extu.b	r1,r1
    cmp/eq	r5,r1
    bt.s	.LFUN_8c2220c0_40
    add	#1,r3
    cmp/hi	r6,r3
    bf.s	.LFUN_8c2220c0_92
    add	#1,r2
.LFUN_8c2220c0_a2:
    add	#-4,r7
    cmp/hi	r8,r7
    bt.s	.LFUN_8c2220c0_7c
    add	#4,r0
.LFUN_8c2220c0_aa:
    add	#-1,r7
    mov	r0,r2
    mov	r7,r0
    cmp/eq	#-1,r0
    bt.s	.LFUN_8c2220c0_ca
    mov	#0,r0
.LFUN_8c2220c0_b6:
    mov.b	@r2,r1
    extu.b	r1,r1
    cmp/eq	r5,r1
    bt.s	.LFUN_8c2220c0_40
    add	#-1,r7
    mov	r7,r0
    cmp/eq	#-1,r0
    bf.s	.LFUN_8c2220c0_b6
    add	#1,r2
    mov	#0,r0
.LFUN_8c2220c0_ca:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
    nop
.LFUN_8c2220c0_d8:
    .long	0xfefefeff
.LFUN_8c2220c0_dc:
    .long	0x80808080
    .size FUN_8c2220c0,.-FUN_8c2220c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c222400,"ax",@progbits
    .align 5
    .global FUN_8c222400
    .type FUN_8c222400,@function
FUN_8c222400:
    mov.l	r14,@-r15
    fmov	fr4,fr0
    flds	fr0,fpul
    sts	fpul,r1
    mov	r1,r7
    mov.l	.LFUN_8c222400_5c,r2
    mov	#0,r1
    mov.l	r1,@r4
    mov.l	.LFUN_8c222400_60,r1
    mov	r7,r3
    and	r2,r3
    cmp/gt	r1,r3
    bt.s	.LFUN_8c222400_54
    mov	r15,r14
    tst	r3,r3
    bt	.LFUN_8c222400_54
    mov.l	.LFUN_8c222400_64,r1
    cmp/gt	r1,r3
    bt.s	.LFUN_8c222400_3a
    mov	#-25,r1
    mova	.LFUN_8c222400_68,r0
    fmov	@r0,fr1
    fmul	fr0,fr1
    flds	fr1,fpul
    sts	fpul,r0
    mov	r0,r7
    mov	r0,r3
    and	r2,r3
    mov.l	r1,@r4
.LFUN_8c222400_3a:
    mov	#-23,r2
    mov.l	@r4,r1
    shad	r2,r3
    add	#-126,r1
    add	r3,r1
    mov.l	r1,@r4
    mov.l	.LFUN_8c222400_6c,r1
    and	r1,r7
    mov.l	.LFUN_8c222400_70,r1
    or	r1,r7
    lds	r7,fpul
    fsts	fpul,fr1
    fmov	fr1,fr0
.LFUN_8c222400_54:
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    nop
.LFUN_8c222400_5c:
    .long	0x7fffffff
.LFUN_8c222400_60:
    .long	0x7f7fffff
.LFUN_8c222400_64:
    .long	0x007fffff
.LFUN_8c222400_68:
    .long	0x4c000000
.LFUN_8c222400_6c:
    .long	0x807fffff
.LFUN_8c222400_70:
    .long	0x3f000000
    .balign 32
    .size FUN_8c222400,.-FUN_8c222400
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c222500,"ax",@progbits
    .align 5
    .global FUN_8c222500
    .type FUN_8c222500,@function
FUN_8c222500:
    mov.l	r14,@-r15
    add	#8,r4
    fmov	@r4,fr1
    fcmp/eq	fr1,fr1
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    .balign 32, 0
    .size FUN_8c222500,.-FUN_8c222500
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c223100,"ax",@progbits
    .align 5
    .global FUN_8c223100
    .type FUN_8c223100,@function
FUN_8c223100:
.LFUN_8c223100_0:
    mov.l	r14,@-r15
    fmov	fr4,fr0
    flds	fr0,fpul
    sts	fpul,r1
    mov	r1,r3
    mov	#-23,r2
    shad	r2,r1
    extu.b	r1,r2
    add	#-127,r2
    mov	#22,r1
    cmp/gt	r1,r2
    bt.s	.LFUN_8c223100_a0
    mov	r15,r14
    cmp/pz	r2
    bt.s	.LFUN_8c223100_60
    fldi0	fr2
    mova	.LFUN_8c223100_d0,r0
    fmov	@r0,fr1
    fadd	fr0,fr1
    fcmp/gt	fr2,fr1
    bf.s	.LFUN_8c223100_c0
    cmp/pz	r3
    bf	.LFUN_8c223100_34
    mov	#0,r3
    bra	.LFUN_8c223100_c2
    lds	r3,fpul
.LFUN_8c223100_34:
    mov.l	.LFUN_8c223100_d4,r1
    tst	r1,r3
    bt.s	.LFUN_8c223100_c2
    lds	r3,fpul
    mov.l	.LFUN_8c223100_d8,r3
    bra	.LFUN_8c223100_c2
    lds	r3,fpul
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223100_60:
    mov.l	.LFUN_8c223100_dc,r7
    neg	r2,r2
    shad	r2,r7
    tst	r7,r3
    bt.s	.LFUN_8c223100_c6
    fldi0	fr2
    mova	.LFUN_8c223100_d0,r0
    fmov	@r0,fr1
    fadd	fr0,fr1
    fcmp/gt	fr2,fr1
    bf.s	.LFUN_8c223100_c0
    cmp/pz	r3
    bt.s	.LFUN_8c223100_84
    not	r7,r1
    mov.l	.LFUN_8c223100_e0,r1
    shad	r2,r1
    add	r1,r3
    not	r7,r1
.LFUN_8c223100_84:
    bra	.LFUN_8c223100_c0
    and	r1,r3
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223100_a0:
    mov.w	.LFUN_8c223100_cc,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c223100_c6
    fadd	fr0,fr0
    bra	.LFUN_8c223100_c6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c223100_c0:
    lds	r3,fpul
.LFUN_8c223100_c2:
    fsts	fpul,fr1
    fmov	fr1,fr0
.LFUN_8c223100_c6:
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c223100_cc:
    .short	0x0080
    nop
.LFUN_8c223100_d0:
    .long	0x7149f2ca
.LFUN_8c223100_d4:
    .long	0x7fffffff
.LFUN_8c223100_d8:
    .long	0xbf800000
.LFUN_8c223100_dc:
    .long	0x007fffff
.LFUN_8c223100_e0:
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
    mov.l	.LFUN_8c223100_114,r1
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    jsr	@r1
    mov	r15,r14
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    nop
.LFUN_8c223100_114:
    .long	.LFUN_8c223100_0
    .balign 32, 0
    .size FUN_8c223100,.-FUN_8c223100
#endif

#endif
