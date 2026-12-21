#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20a1e0,"ax",@progbits
    .align 5
    .global FUN_8c20a1e0
    .type FUN_8c20a1e0,@function
FUN_8c20a1e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.w	.LFUN_8c20a1e0_120,r3
    sub	r3,r15
    mov	r15,r14
    mov	r4,r10
    mov	r7,r8
    mov.w	.LFUN_8c20a1e0_122,r0
    mov.l	@(r0,r14),r9
    add	#-48,r0
    mov	r14,r2
    add	r0,r2
    mov	#1,r1
    mov.l	r1,@(r0,r14)
    mov.l	r1,@(4,r2)
    mov.l	r1,@(8,r2)
    mov.l	r1,@(12,r2)
    mov	#2,r1
    mov.l	r1,@(16,r2)
    mov	#3,r1
    mov.l	r1,@(20,r2)
    mov.l	.LFUN_8c20a1e0_12c,r2
    mov.l	.LFUN_8c20a1e0_130,r7
    mov.l	@r7,r3
    mov	r3,r0
    shll2	r0
    shll2	r0
    mov	r2,r1
    add	#28,r1
    mov.l	r10,@(r0,r1)
    add	#4,r1
    mov.l	r5,@(r0,r1)
    add	#4,r1
    mov.l	r6,@(r0,r1)
    mov.l	r8,@(24,r2)
    add	#4,r1
    mov.l	r9,@(r0,r1)
    mov	r3,r0
    add	#1,r0
    and	#1,r0
    mov.l	r0,@r7
    mov.l	.LFUN_8c20a1e0_134,r1
    mov.l	r8,@(56,r1)
    add	#64,r2
    mov.l	@(20,r2),r1
    tst	r1,r1
    bt	.LFUN_8c20a1e0_70
    mov.l	.LFUN_8c20a1e0_138,r1
    mov.w	.LFUN_8c20a1e0_124,r4
    mov	r8,r5
    jsr	@r1
    nop
.LFUN_8c20a1e0_70:
    mov.l	.LFUN_8c20a1e0_13c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c20a1e0_140,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a1e0_100
    mov.l	.LFUN_8c20a1e0_144,r1
    mov.l	.LFUN_8c20a1e0_148,r2
    mov.l	@(32,r1),r4
    mov	r10,r5
    jsr	@r2
    nop
    tst	r0,r0
    bf	.LFUN_8c20a1e0_10a
    mov	#1,r1
    mov.l	r1,@r10
    mov.w	.LFUN_8c20a1e0_126,r1
    mov	r14,r3
    add	r1,r3
    mov.l	.LFUN_8c20a1e0_134,r2
    mov.l	@(40,r2),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r3),r1
    mov.l	r1,@(4,r10)
    mov.l	@(40,r2),r1
    mov.l	r1,@(8,r10)
    mov.l	.LFUN_8c20a1e0_144,r2
    mov.l	@(8,r2),r1
    mov.l	r1,@(12,r10)
    mov.l	@(12,r2),r1
    mov.l	r1,@(16,r10)
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20a1e0_bc
    mov.l	r8,@(24,r10)
    bra	.LFUN_8c20a1e0_c0
    nop
.LFUN_8c20a1e0_bc:
    mov	#0,r1
    mov.l	r1,@(24,r10)
.LFUN_8c20a1e0_c0:
    mov	r9,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20a1e0_108
    mov	#0,r1
    mov.w	.LFUN_8c20a1e0_128,r2
    mov	#0,r3
.LFUN_8c20a1e0_cc:
    mov	r1,r0
    shll2	r0
    mov.l	r3,@(r0,r14)
    add	#1,r1
    cmp/hi	r2,r1
    bf	.LFUN_8c20a1e0_cc
    mov	#0,r8
    mov.l	@(20,r10),r1
    cmp/hs	r1,r8
    bt	.LFUN_8c20a1e0_108
    mov.w	.LFUN_8c20a1e0_126,r9
    mov.l	.LFUN_8c20a1e0_14c,r11
.LFUN_8c20a1e0_e4:
    mov.l	@(28,r10),r1
    mov	r8,r4
    add	r1,r4
    mov	r14,r5
    mov	r9,r6
    jsr	@r11
    nop
    add	r9,r8
    mov.l	@(20,r10),r1
    cmp/hs	r1,r8
    bf	.LFUN_8c20a1e0_e4
    bra	.LFUN_8c20a1e0_108
    nop
    nop
.LFUN_8c20a1e0_100:
    mov.l	.LFUN_8c20a1e0_150,r1
    mov.w	.LFUN_8c20a1e0_12a,r4
    jsr	@r1
    nop
.LFUN_8c20a1e0_108:
    mov	#0,r0
.LFUN_8c20a1e0_10a:
    mov.w	.LFUN_8c20a1e0_120,r7
    add	r7,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20a1e0_120:
    .short	0x0a18
.LFUN_8c20a1e0_122:
    .short	0x0a30
.LFUN_8c20a1e0_124:
    .short	0x00ff
.LFUN_8c20a1e0_126:
    .short	0x0a00
.LFUN_8c20a1e0_128:
    .short	0x027f
.LFUN_8c20a1e0_12a:
    .short	0x0200
.LFUN_8c20a1e0_12c:
    .long	_DAT_8c317e50
.LFUN_8c20a1e0_130:
    .long	_DAT_8c265bac
.LFUN_8c20a1e0_134:
    .long	_kmiDeviceExtension
.LFUN_8c20a1e0_138:
    .long	FUN_8c20a340
.LFUN_8c20a1e0_13c:
    .long	FUN_8c20d580
.LFUN_8c20a1e0_140:
    .long	0x80000000
.LFUN_8c20a1e0_144:
    .long	_DAT_8c317e90
.LFUN_8c20a1e0_148:
    .long	FUN_8c2117e0
.LFUN_8c20a1e0_14c:
    .long	FUN_8c217920
.LFUN_8c20a1e0_150:
    .long	FUN_8c20d540
    .balign 32
    .size FUN_8c20a1e0,.-FUN_8c20a1e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20a340,"ax",@progbits
    .align 5
    .global FUN_8c20a340
    .type FUN_8c20a340,@function
FUN_8c20a340:
    mov.l	r14,@-r15
    add	#-24,r15
    mov	r15,r14
    mov	r6,r7
    mov	#16,r1
    mov.l	r1,@r14
    mov.l	r1,@(4,r14)
    mov.l	r1,@(8,r14)
    mov.l	r1,@(12,r14)
    mov	#24,r1
    mov.l	r1,@(16,r14)
    mov	#32,r1
    mov.l	r1,@(20,r14)
    mov.l	.LFUN_8c20a340_134,r1
    mov.l	@(32,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c20a340_2e
    mov.l	.LFUN_8c20a340_134,r1
    mov.l	@(36,r1),r0
    and	#16,r0
    tst	r0,r0
    mov.w	.LFUN_8c20a340_128,r6
    bt	.LFUN_8c20a340_30
.LFUN_8c20a340_2e:
    mov.w	.LFUN_8c20a340_12a,r6
.LFUN_8c20a340_30:
    mov	r5,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20a340_60
    add	#31,r7
    mov	#-32,r1
    and	r1,r7
    mov.l	.LFUN_8c20a340_138,r3
    mov.l	@(16,r3),r1
    mov.l	.LFUN_8c20a340_13c,r2
    and	r2,r1
    mov	#22,r2
    shld	r2,r5
    mov	r5,r2
    or	r2,r1
    mov	r7,r0
    shlr2	r0
    and	#248,r0
    shll16	r0
    shlr2	r0
    shlr	r0
    or	r0,r1
    mov.l	r1,@(16,r3)
    bra	.LFUN_8c20a340_e8
    nop
.LFUN_8c20a340_60:
    mov.l	.LFUN_8c20a340_134,r1
    mov.l	@(32,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20a340_6e
.LFUN_8c20a340_68:
    mov.w	.LFUN_8c20a340_12c,r7
    bra	.LFUN_8c20a340_e8
    nop
.LFUN_8c20a340_6e:
    mov.l	.LFUN_8c20a340_134,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c20a340_80
    mov.l	@(36,r1),r0
    and	#44,r0
    cmp/eq	#32,r0
    bt	.LFUN_8c20a340_e6
.LFUN_8c20a340_80:
    mov.l	.LFUN_8c20a340_134,r2
    mov.l	@(36,r2),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c20a340_c0
    mov.l	@(36,r2),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c20a340_68
    mov.l	@(52,r2),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LFUN_8c20a340_12e,r1
    add	r2,r1
    mov.l	@(r0,r1),r7
    bra	.LFUN_8c20a340_e8
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20a340_c0:
    mov.l	.LFUN_8c20a340_134,r2
    mov.l	@(36,r2),r0
    and	#98,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c20a340_e6
    mov.l	@(52,r2),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LFUN_8c20a340_12e,r1
    add	r2,r1
    mov.l	@(r0,r1),r1
    mov	r1,r2
    shll	r2
    subc	r2,r2
    sub	r2,r1
    mov	r1,r7
    shar	r7
    bra	.LFUN_8c20a340_e8
    nop
.LFUN_8c20a340_e6:
    mov.w	.LFUN_8c20a340_130,r7
.LFUN_8c20a340_e8:
    mov.l	.LFUN_8c20a340_140,r2
    mov.l	r6,@(8,r2)
    mov.l	r7,@(12,r2)
    mov.w	.LFUN_8c20a340_132,r1
    cmp/eq	r1,r4
    bt	.LFUN_8c20a340_fa
    mov	r4,r0
    bra	.LFUN_8c20a340_102
    nop
.LFUN_8c20a340_fa:
    mov.l	.LFUN_8c20a340_140,r2
    mov.l	.LFUN_8c20a340_134,r1
    mov.l	@(40,r1),r1
    mov	r1,r0
.LFUN_8c20a340_102:
    shll2	r0
    mov.l	@(r0,r14),r1
    shlr2	r1
    shlr	r1
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c20a340_140,r2
    mov.l	@(8,r2),r3
    mov.l	@(12,r2),r1
    mul.l	r1,r3
    sts	macl,r3
    mov.l	@(16,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    mov.l	r1,@(32,r2)
    add	#24,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20a340_128:
    .short	0x0140
.LFUN_8c20a340_12a:
    .short	0x0280
.LFUN_8c20a340_12c:
    .short	0x01e0
.LFUN_8c20a340_12e:
    .short	0x04dc
.LFUN_8c20a340_130:
    .short	0x00f0
.LFUN_8c20a340_132:
    .short	0x00ff
.LFUN_8c20a340_134:
    .long	_kmiDeviceExtension
.LFUN_8c20a340_138:
    .long	_DAT_8c31818c
.LFUN_8c20a340_13c:
    .long	0xffa0ffff
.LFUN_8c20a340_140:
    .long	_DAT_8c317e90
    .balign 32, 0
    .size FUN_8c20a340,.-FUN_8c20a340
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20a520,"ax",@progbits
    .align 5
    .global FUN_8c20a520
    .type FUN_8c20a520,@function
FUN_8c20a520:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20a520_8c,r5
    mov.l	.LFUN_8c20a520_90,r6
    mov.l	.LFUN_8c20a520_94,r7
    mov.l	.LFUN_8c20a520_98,r4
    mov.l	@r4,r3
    mov	r3,r0
    shlr16	r0
    shlr8	r0
    and	#32,r0
    mov.l	.LFUN_8c20a520_9c,r1
    and	r3,r1
    mov	#-20,r2
    shld	r2,r1
    mov	r0,r2
    or	r1,r2
    mov	#64,r1
    and	r3,r1
    shlr2	r1
    shlr	r1
    or	r1,r2
    mov	#32,r1
    and	r3,r1
    shlr2	r1
    shlr	r1
    or	r1,r2
    mov	#16,r1
    and	r3,r1
    shlr2	r1
    shlr	r1
    or	r1,r2
    mov	#4,r1
    and	r3,r1
    shlr2	r1
    or	r1,r2
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r7),r2
    mov.l	r2,@r6
    mov.l	r3,@r5
    add	#4,r5
    mov.l	.LFUN_8c20a520_a0,r1
    mov	r3,r0
    shlr16	r0
    shlr8	r0
    and	#7,r0
    mov.l	r0,@r1
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c20a520_6a
    bra	.LFUN_8c20a520_280
    nop
.LFUN_8c20a520_6a:
    mov.l	@(16,r4),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(20,r4),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(24,r4),r1
    mov.l	r1,@r5
    add	#4,r5
    mov	#16,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c20a520_e2
    mova	.LFUN_8c20a520_a4,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
.LFUN_8c20a520_8c:
    .long	_kmiGlobalWork
.LFUN_8c20a520_90:
    .long	_DAT_8c2c1790+112
.LFUN_8c20a520_94:
    .long	_kmiGlobalWork+64
.LFUN_8c20a520_98:
    .long	_DAT_8c2c1790
.LFUN_8c20a520_9c:
    .long	0x01000000
.LFUN_8c20a520_a0:
    .long	_DAT_8c317e4c
.LFUN_8c20a520_a4:
    .long	0x00740054
    .long	0x00d40094
    .long	0x01fc00f4
    .long	0x01fc01fc
    .long	0x01fc01fc
    .long	0x01fc01fc
    .long	0x01fc01fc
    .long	0x01fc01fc
    .long	0x00090154
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .short	0x7510
.LFUN_8c20a520_e2:
    bra	.LFUN_8c20a520_288
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c20a520_2a0,r2
    mov.l	@r2,r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(4,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(8,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(12,r2),r1
    bra	.LFUN_8c20a520_1cc
    nop
    nop
    nop
    nop
    add	#16,r5
    mov.l	.LFUN_8c20a520_2a0,r2
    mov.l	@r2,r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(4,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(8,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(12,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(16,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(20,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(24,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(28,r2),r1
    bra	.LFUN_8c20a520_1cc
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c20a520_2a4,r1
    mov.l	@(4,r1),r2
    mov.l	r2,@r5
    add	#4,r5
    mov.l	@(8,r1),r1
    mov.l	r1,@r5
    add	#12,r5
    bra	.LFUN_8c20a520_288
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c20a520_2a8,r2
    mov	r2,r3
    add	#64,r3
    mov.l	@(4,r3),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(8,r3),r1
    mov.l	r1,@r5
    add	#12,r5
    mov.l	@(32,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(36,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(40,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov.l	@(44,r2),r1
    mov.l	r1,@r5
    add	#4,r5
    mov	r2,r1
    add	#80,r1
    mov.l	@r1,r1
    mov.l	r1,@r5
    add	#4,r5
    mov	r2,r1
    add	#84,r1
    mov.l	@r1,r1
    mov.l	r1,@r5
    add	#4,r5
    mov	r2,r1
    add	#88,r1
    mov.l	@r1,r1
    mov.l	r1,@r5
    add	#4,r5
    add	#92,r2
    mov.l	@r2,r1
.LFUN_8c20a520_1cc:
    mov.l	r1,@r5
    add	#4,r5
    bra	.LFUN_8c20a520_288
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c20a520_2a8,r3
    mov	r3,r1
    add	#32,r1
    fmov	@r1,fr1
    mova	.LFUN_8c20a520_2ac,r0
    fmov	@r0,fr2
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r2
    shll16	r2
    shll8	r2
    add	#4,r1
    fmov	@r1,fr1
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    shll16	r1
    or	r1,r2
    mov	r3,r1
    add	#40,r1
    fmov	@r1,fr1
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    shll8	r1
    or	r1,r2
    mov	r3,r1
    add	#44,r1
    fmov	@r1,fr1
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    or	r1,r2
    mov.l	r2,@r5
    add	#4,r5
    mov	r3,r1
    add	#48,r1
    fmov	@r1,fr1
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r2
    shll16	r2
    shll8	r2
    add	#4,r1
    fmov	@r1,fr1
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    shll16	r1
    or	r1,r2
    mov	r3,r1
    add	#56,r1
    fmov	@r1,fr1
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    shll8	r1
    or	r1,r2
    add	#60,r3
    fmov	@r3,fr1
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r1
    or	r1,r2
    mov.l	r2,@r5
    add	#12,r5
    bra	.LFUN_8c20a520_288
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20a520_280:
    mov.l	.LFUN_8c20a520_2a4,r1
    mov.l	@(0,r1),r1
    mov.l	r1,@r5
    add	#28,r5
.LFUN_8c20a520_288:
    mov.l	.LFUN_8c20a520_2b0,r2
    mov.l	.LFUN_8c20a520_2b4,r1
    mov.l	@r1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c20a520_2b8,r1
    sub	r1,r5
    mov	r5,r1
    mov.l	r1,@(4,r2)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20a520_2a0:
    .long	_DAT_8c2c1790+32
.LFUN_8c20a520_2a4:
    .long	_DAT_8c2c1790+64
.LFUN_8c20a520_2a8:
    .long	_DAT_8c2c1790
.LFUN_8c20a520_2ac:
    .long	0x437f0000
.LFUN_8c20a520_2b0:
    .long	_DAT_8c317ebc
.LFUN_8c20a520_2b4:
    .long	_DAT_8c317e4c
.LFUN_8c20a520_2b8:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20a520,.-FUN_8c20a520
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.kmProcessVertexRenderState,"ax",@progbits
    .align 5
    .global _kmProcessVertexRenderState
    .type _kmProcessVertexRenderState,@function
_kmProcessVertexRenderState:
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
    mov	r11,r1
    add	#124,r1
    mov.l	@(24,r1),r12
    mov.l	@(28,r1),r9
    mov.l	@(32,r1),r0
    mov.l	r0,@(16,r14)
    mov.l	@(20,r1),r10
    mov	#0,r1
    mov.l	r1,@r14
    mov	#2,r1
    mov.l	r1,@(4,r14)
    mov	#1,r1
    mov.l	r1,@(8,r14)
    mov	#3,r1
    mov.l	r1,@(12,r14)
    mov.l	@r11,r13
    mov	#1,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_4a
    mov.l	.LkmProcessVertexRenderState_108,r1
    and	r1,r12
    mov.l	@(20,r11),r1
    mov	#29,r2
    shld	r2,r1
    or	r1,r12
.LkmProcessVertexRenderState_4a:
    mov	#2,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_5e
    mov.l	.LkmProcessVertexRenderState_10c,r1
    and	r1,r12
    mov.l	@(24,r11),r1
    mov	#27,r2
    shld	r2,r1
    or	r1,r12
.LkmProcessVertexRenderState_5e:
    mov	#32,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_78
    mov.l	@(40,r11),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_74
    mov.l	.LkmProcessVertexRenderState_110,r1
    or	r1,r12
    bra	.LkmProcessVertexRenderState_78
    nop
.LkmProcessVertexRenderState_74:
    mov.l	.LkmProcessVertexRenderState_114,r1
    and	r1,r12
.LkmProcessVertexRenderState_78:
    mov	#8,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_8e
    mov.l	.LkmProcessVertexRenderState_118,r1
    and	r1,r12
    mov.l	@(32,r11),r0
    and	#254,r0
    shll16	r0
    shll8	r0
    or	r0,r12
.LkmProcessVertexRenderState_8e:
    mov.w	.LkmProcessVertexRenderState_104,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_a4
    mov.l	.LkmProcessVertexRenderState_11c,r1
    and	r1,r12
    mov	r11,r1
    add	#64,r1
    mov.l	@(0,r1),r1
    shll16	r1
    shll8	r1
    or	r1,r12
.LkmProcessVertexRenderState_a4:
    mov	#8,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_bc
    mov.l	.LkmProcessVertexRenderState_120,r1
    and	r1,r12
    mov.l	@(32,r11),r0
    and	#1,r0
    mov	#23,r1
    shld	r1,r0
    mov	r0,r1
    or	r1,r12
.LkmProcessVertexRenderState_bc:
    mov.l	.LkmProcessVertexRenderState_124,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_ce
    mov.l	.LkmProcessVertexRenderState_128,r1
    and	r1,r12
    mov.l	@(16,r11),r1
    mov	#22,r2
    shld	r2,r1
    or	r1,r12
.LkmProcessVertexRenderState_ce:
    mov.l	.LkmProcessVertexRenderState_110,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_ea
    mov	r11,r1
    add	#124,r1
    mov.l	@(56,r1),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_e6
    mov.l	.LkmProcessVertexRenderState_12c,r1
    or	r1,r12
    bra	.LkmProcessVertexRenderState_ea
    nop
.LkmProcessVertexRenderState_e6:
    mov.l	.LkmProcessVertexRenderState_130,r1
    and	r1,r12
.LkmProcessVertexRenderState_ea:
    mov	#64,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_170
    mov.l	@(44,r11),r2
    mov	#11,r1
    cmp/hi	r1,r2
    bt	.LkmProcessVertexRenderState_170
    mova	.LkmProcessVertexRenderState_134,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
.LkmProcessVertexRenderState_104:
    .short	0x0200
    nop
.LkmProcessVertexRenderState_108:
    .long	0x1fffffff
.LkmProcessVertexRenderState_10c:
    .long	0xe7ffffff
.LkmProcessVertexRenderState_110:
    .long	0x04000000
.LkmProcessVertexRenderState_114:
    .long	0xfbffffff
.LkmProcessVertexRenderState_118:
    .long	0xfdffffff
.LkmProcessVertexRenderState_11c:
    .long	0xfeffffff
.LkmProcessVertexRenderState_120:
    .long	0xff7fffff
.LkmProcessVertexRenderState_124:
    .long	0x00800000
.LkmProcessVertexRenderState_128:
    .long	0xffbfffff
.LkmProcessVertexRenderState_12c:
    .long	0x00100000
.LkmProcessVertexRenderState_130:
    .long	0xffefffff
.LkmProcessVertexRenderState_134:
    .long	0x007c005c
    .long	0x00bc009c
    .long	0x00fc00dc
    .long	0x0180011c
    .long	0x0180013c
    .long	0x017c015c
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x2919d14f
    .long	0x291bd14f
    .long	0x2919d14f
    .long	0x291bd14f
.LkmProcessVertexRenderState_170:
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2b0,r1
    or	r1,r9
    mov.l	.LkmProcessVertexRenderState_2a8,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2b4,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2b8,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2bc,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2c0,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2c4,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2a4,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_2b0,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
    add	#1,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_284
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_2a0,r1
    and	r1,r9
.LkmProcessVertexRenderState_284:
    mov.w	.LkmProcessVertexRenderState_29e,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_328
    mov.l	@(48,r11),r2
    mov	#11,r1
    cmp/hi	r1,r2
    bt	.LkmProcessVertexRenderState_328
    mova	.LkmProcessVertexRenderState_2c8,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
.LkmProcessVertexRenderState_29e:
    .short	0x0080
.LkmProcessVertexRenderState_2a0:
    .long	0x1fffffff
.LkmProcessVertexRenderState_2a4:
    .long	0xa0000000
.LkmProcessVertexRenderState_2a8:
    .short	0xffff
.LkmProcessVertexRenderState_2aa:
    .short	0xe3ff
.LkmProcessVertexRenderState_2ac:
    .long	0x10000000
.LkmProcessVertexRenderState_2b0:
    .long	0x80000000
.LkmProcessVertexRenderState_2b4:
    .long	0x14000000
.LkmProcessVertexRenderState_2b8:
    .long	0xc0000000
.LkmProcessVertexRenderState_2bc:
    .long	0x40000000
.LkmProcessVertexRenderState_2c0:
    .long	0xe0000000
.LkmProcessVertexRenderState_2c4:
    .long	0x60000000
.LkmProcessVertexRenderState_2c8:
    .long	0x00620042
    .long	0x01660082
    .long	0x016600a2
    .long	0x00e200c2
    .long	0x01220102
    .long	0x01620142
    .long	0x2919d18a
    .long	0x291bd18a
    .long	0x0009a05a
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x2919d182
    .long	0x291bd183
    .long	0x0009a02a
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x2919d17d
    .long	0x291bd17d
.LkmProcessVertexRenderState_328:
    bra	.LkmProcessVertexRenderState_404
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_518,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_520,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_404
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmProcessVertexRenderState_360:
    mov.l	.LkmProcessVertexRenderState_518,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_524,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_404
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_518,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_528,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_404
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmProcessVertexRenderState_3a0:
    mov.l	.LkmProcessVertexRenderState_518,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_52c,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_404
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_518,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_530,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_404
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_518,r1
    and	r1,r9
    mov.l	.LkmProcessVertexRenderState_534,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_404
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LkmProcessVertexRenderState_518,r1
    and	r1,r9
.LkmProcessVertexRenderState_404:
    mov.l	.LkmProcessVertexRenderState_538,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_41c
    mov.l	@(52,r11),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_418
    mov.l	.LkmProcessVertexRenderState_53c,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_41c
    nop
.LkmProcessVertexRenderState_418:
    mov.l	.LkmProcessVertexRenderState_540,r1
    and	r1,r9
.LkmProcessVertexRenderState_41c:
    mov.l	.LkmProcessVertexRenderState_53c,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_434
    mov.l	@(56,r11),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_430
    mov.l	.LkmProcessVertexRenderState_538,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_434
    nop
.LkmProcessVertexRenderState_430:
    mov.l	.LkmProcessVertexRenderState_544,r1
    and	r1,r9
.LkmProcessVertexRenderState_434:
    mov.w	.LkmProcessVertexRenderState_4fe,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_44a
    mov.l	@(60,r11),r0
    and	#3,r0
    mov.l	.LkmProcessVertexRenderState_548,r1
    and	r1,r9
    mov	#22,r1
    shld	r1,r0
    mov	r0,r1
    or	r1,r9
.LkmProcessVertexRenderState_44a:
    mov.l	.LkmProcessVertexRenderState_54c,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_466
    mov	r11,r1
    add	#64,r1
    mov.l	@(36,r1),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_462
    mov.l	.LkmProcessVertexRenderState_550,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_466
    nop
.LkmProcessVertexRenderState_462:
    mov.l	.LkmProcessVertexRenderState_554,r1
    and	r1,r9
.LkmProcessVertexRenderState_466:
    mov.w	.LkmProcessVertexRenderState_500,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_482
    mov	r11,r1
    add	#64,r1
    mov.l	@(4,r1),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_47e
    mov.l	.LkmProcessVertexRenderState_558,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_482
    nop
.LkmProcessVertexRenderState_47e:
    mov.l	.LkmProcessVertexRenderState_55c,r1
    and	r1,r9
.LkmProcessVertexRenderState_482:
    mov.w	.LkmProcessVertexRenderState_502,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_49e
    mov	r11,r1
    add	#64,r1
    mov.l	@(8,r1),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_49a
    mov.l	.LkmProcessVertexRenderState_560,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_49e
    nop
.LkmProcessVertexRenderState_49a:
    mov.l	.LkmProcessVertexRenderState_564,r1
    and	r1,r9
.LkmProcessVertexRenderState_49e:
    mov.w	.LkmProcessVertexRenderState_504,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_4b4
    mov.l	.LkmProcessVertexRenderState_568,r1
    and	r1,r9
    mov	r11,r1
    add	#64,r1
    mov.l	@(12,r1),r1
    mov	#15,r2
    shld	r2,r1
    or	r1,r9
.LkmProcessVertexRenderState_4b4:
    mov.w	.LkmProcessVertexRenderState_506,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_4ca
    mov.l	.LkmProcessVertexRenderState_56c,r1
    and	r1,r9
    mov	r11,r1
    add	#64,r1
    mov.l	@(16,r1),r1
    shll16	r1
    add	r1,r1
    or	r1,r9
.LkmProcessVertexRenderState_4ca:
    mov.w	.LkmProcessVertexRenderState_508,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_4e6
    mov	r11,r1
    add	#64,r1
    mov.l	@(20,r1),r0
    shll2	r0
    mov.l	@(r0,r14),r0
    mov.w	.LkmProcessVertexRenderState_50a,r1
    and	r1,r9
    mov	#13,r1
    shld	r1,r0
    mov	r0,r1
    or	r1,r9
.LkmProcessVertexRenderState_4e6:
    mov.l	.LkmProcessVertexRenderState_570,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_584
    mov	r11,r1
    add	#64,r1
    mov.l	@(24,r1),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_580
    mov.w	.LkmProcessVertexRenderState_504,r1
    or	r1,r9
    bra	.LkmProcessVertexRenderState_584
    nop
.LkmProcessVertexRenderState_4fe:
    .short	0x0100
.LkmProcessVertexRenderState_500:
    .short	0x0400
.LkmProcessVertexRenderState_502:
    .short	0x0800
.LkmProcessVertexRenderState_504:
    .short	0x1000
.LkmProcessVertexRenderState_506:
    .short	0x2000
.LkmProcessVertexRenderState_508:
    .short	0x4000
.LkmProcessVertexRenderState_50a:
    .short	0x9fff
.LkmProcessVertexRenderState_50c:
    .long	0x1fffffff
.LkmProcessVertexRenderState_510:
    .long	0xa0000000
.LkmProcessVertexRenderState_514:
    .short	0x0000
.LkmProcessVertexRenderState_516:
    .short	0x8000
.LkmProcessVertexRenderState_518:
    .long	0xe3ffffff
.LkmProcessVertexRenderState_51c:
    .long	0x18000000
.LkmProcessVertexRenderState_520:
    .long	0x1c000000
.LkmProcessVertexRenderState_524:
    .long	0x14000000
.LkmProcessVertexRenderState_528:
    .long	0x0c000000
.LkmProcessVertexRenderState_52c:
    .long	0x10000000
.LkmProcessVertexRenderState_530:
    .long	0x08000000
.LkmProcessVertexRenderState_534:
    .long	0x04000000
.LkmProcessVertexRenderState_538:
    .long	0x01000000
.LkmProcessVertexRenderState_53c:
    .long	0x02000000
.LkmProcessVertexRenderState_540:
    .long	0xfdffffff
.LkmProcessVertexRenderState_544:
    .long	0xfeffffff
.LkmProcessVertexRenderState_548:
    .long	0xff3fffff
.LkmProcessVertexRenderState_54c:
    .long	0x00040000
.LkmProcessVertexRenderState_550:
    .long	0x00200000
.LkmProcessVertexRenderState_554:
    .long	0xffdfffff
.LkmProcessVertexRenderState_558:
    .long	0x00100000
.LkmProcessVertexRenderState_55c:
    .long	0xffefffff
.LkmProcessVertexRenderState_560:
    .long	0x00080000
.LkmProcessVertexRenderState_564:
    .long	0xfff7ffff
.LkmProcessVertexRenderState_568:
    .long	0xfffe7fff
.LkmProcessVertexRenderState_56c:
    .long	0xfff9ffff
.LkmProcessVertexRenderState_570:
    .long	0x00008000
    nop
    nop
    nop
    nop
    nop
    nop
.LkmProcessVertexRenderState_580:
    mov.w	.LkmProcessVertexRenderState_708,r1
    and	r1,r9
.LkmProcessVertexRenderState_584:
    mov.l	.LkmProcessVertexRenderState_710,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_5a2
    mov	r11,r1
    add	#64,r1
    mov.l	@(28,r1),r0
    and	#15,r0
    tst	r0,r0
    bf	.LkmProcessVertexRenderState_598
    mov	#4,r0
.LkmProcessVertexRenderState_598:
    mov.w	.LkmProcessVertexRenderState_70a,r1
    and	r1,r9
    mov	r0,r1
    shll8	r1
    or	r1,r9
.LkmProcessVertexRenderState_5a2:
    mov.l	.LkmProcessVertexRenderState_714,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_5bc
    mov	r11,r1
    add	#64,r1
    mov.l	@(32,r1),r0
    and	#3,r0
    mov.w	.LkmProcessVertexRenderState_70c,r1
    and	r1,r9
    mov	#6,r1
    shld	r1,r0
    mov	r0,r1
    or	r1,r9
.LkmProcessVertexRenderState_5bc:
    mov.l	@(32,r11),r1
    mov	r1,r0
    shlr	r0
    cmp/eq	#1,r0
    bf	.LkmProcessVertexRenderState_5f4
    mov	r11,r8
    add	#64,r8
    mov.l	@(44,r8),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_5f4
    mov.l	@(12,r1),r4
    mov.l	.LkmProcessVertexRenderState_718,r1
    jsr	@r1
    nop
    mov	#-57,r1
    and	r1,r9
    mov	r0,r1
    shll2	r1
    add	r1,r1
    or	r1,r9
    mov.l	@(44,r8),r1
    mov.l	@(16,r1),r4
    mov.l	.LkmProcessVertexRenderState_718,r2
    jsr	@r2
    nop
    mov	#-8,r1
    and	r1,r9
    or	r0,r9
.LkmProcessVertexRenderState_5f4:
    mov.l	@(32,r11),r1
    mov	r1,r0
    shlr	r0
    cmp/eq	#1,r0
    bf	.LkmProcessVertexRenderState_6b2
    mov	r11,r1
    add	#64,r1
    mov.l	@(44,r1),r2
    tst	r2,r2
    bt	.LkmProcessVertexRenderState_6b2
    mov.l	.LkmProcessVertexRenderState_71c,r1
    mov.l	@(16,r14),r3
    and	r1,r3
    mov.l	r3,@(16,r14)
    mov.l	@(24,r2),r0
    mov	#31,r1
    mov	r0,r3
    shld	r1,r3
    mov	r3,r1
    mov.l	@(16,r14),r3
    or	r1,r3
    mov.l	.LkmProcessVertexRenderState_720,r1
    and	r1,r3
    and	#8,r0
    shll16	r0
    shll8	r0
    add	r0,r0
    shll2	r0
    or	r0,r3
    mov.l	.LkmProcessVertexRenderState_724,r1
    and	r1,r3
    mov.l	@(8,r2),r1
    mov.l	.LkmProcessVertexRenderState_728,r2
    and	r2,r1
    or	r1,r3
    mov.l	r3,@(16,r14)
    and	r3,r2
    mov.l	.LkmProcessVertexRenderState_72c,r1
    cmp/eq	r1,r2
    bt	.LkmProcessVertexRenderState_64a
    mov.l	.LkmProcessVertexRenderState_730,r1
    cmp/eq	r1,r2
    bf	.LkmProcessVertexRenderState_668
.LkmProcessVertexRenderState_64a:
    mov.l	.LkmProcessVertexRenderState_734,r1
    mov.l	@(16,r14),r0
    and	r1,r0
    mov	r11,r1
    add	#64,r1
    mov.l	@(40,r1),r1
    shll2	r1
    extu.b	r1,r1
    shll16	r1
    add	r1,r1
    shll2	r1
    or	r1,r0
    mov.l	r0,@(16,r14)
    bra	.LkmProcessVertexRenderState_69c
    nop
.LkmProcessVertexRenderState_668:
    mov.l	.LkmProcessVertexRenderState_738,r1
    mov.l	@(16,r14),r2
    and	r1,r2
    mov.l	r2,@(16,r14)
    mov	r11,r1
    add	#64,r1
    mov.l	@(44,r1),r1
    mov.l	@(24,r1),r2
    mov	#4,r1
    and	r2,r1
    not	r1,r0
    and	#4,r0
    shll16	r0
    shll8	r0
    mov.l	@(16,r14),r3
    or	r0,r3
    mov.l	.LkmProcessVertexRenderState_73c,r1
    and	r1,r3
    mov	r2,r0
    and	#16,r0
    shll16	r0
    shll2	r0
    add	r0,r0
    shll2	r0
    or	r0,r3
    mov.l	r3,@(16,r14)
.LkmProcessVertexRenderState_69c:
    mov.l	.LkmProcessVertexRenderState_740,r1
    mov.l	@(16,r14),r0
    and	r1,r0
    mov	r11,r1
    add	#64,r1
    mov.l	@(44,r1),r1
    mov.l	@(28,r1),r1
    shlr2	r1
    shlr	r1
    or	r1,r0
    mov.l	r0,@(16,r14)
.LkmProcessVertexRenderState_6b2:
    mov.l	.LkmProcessVertexRenderState_744,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_6de
    mov.l	@(4,r11),r0
    tst	r0,r0
    bf	.LkmProcessVertexRenderState_6c6
    mov.l	.LkmProcessVertexRenderState_748,r1
    and	r1,r10
    mov.l	.LkmProcessVertexRenderState_74c,r1
    or	r1,r10
.LkmProcessVertexRenderState_6c6:
    cmp/eq	#1,r0
    bf	.LkmProcessVertexRenderState_6d2
    mov.l	.LkmProcessVertexRenderState_748,r1
    and	r1,r10
    mov.l	.LkmProcessVertexRenderState_74c,r1
    or	r1,r10
.LkmProcessVertexRenderState_6d2:
    cmp/eq	#2,r0
    bf	.LkmProcessVertexRenderState_6de
    mov.l	.LkmProcessVertexRenderState_748,r1
    and	r1,r10
    mov.l	.LkmProcessVertexRenderState_750,r1
    or	r1,r10
.LkmProcessVertexRenderState_6de:
    mov.l	.LkmProcessVertexRenderState_754,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_6f0
    mov.l	.LkmProcessVertexRenderState_758,r1
    and	r1,r10
    mov.l	@(8,r11),r1
    shll16	r1
    shll8	r1
    or	r1,r10
.LkmProcessVertexRenderState_6f0:
    mov.l	.LkmProcessVertexRenderState_75c,r1
    or	r1,r10
    mov.l	.LkmProcessVertexRenderState_760,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_780
    mov.l	.LkmProcessVertexRenderState_764,r1
    and	r1,r10
    mov	r11,r1
    add	#124,r1
    mov.l	@(60,r1),r1
    bra	.LkmProcessVertexRenderState_788
    nop
.LkmProcessVertexRenderState_708:
    .short	0xefff
.LkmProcessVertexRenderState_70a:
    .short	0xf0ff
.LkmProcessVertexRenderState_70c:
    .short	0xff3f
    nop
.LkmProcessVertexRenderState_710:
    .long	0x00010000
.LkmProcessVertexRenderState_714:
    .long	0x00020000
.LkmProcessVertexRenderState_718:
    .long	FUN_8c20a4a0
.LkmProcessVertexRenderState_71c:
    .long	0x7fffffff
.LkmProcessVertexRenderState_720:
    .long	0xbfffffff
.LkmProcessVertexRenderState_724:
    .long	0xc7ffffff
.LkmProcessVertexRenderState_728:
    .long	0x38000000
.LkmProcessVertexRenderState_72c:
    .long	0x28000000
.LkmProcessVertexRenderState_730:
    .long	0x30000000
.LkmProcessVertexRenderState_734:
    .long	0xf81fffff
.LkmProcessVertexRenderState_738:
    .long	0xfbffffff
.LkmProcessVertexRenderState_73c:
    .long	0xfdffffff
.LkmProcessVertexRenderState_740:
    .long	0xffe00000
.LkmProcessVertexRenderState_744:
    .long	0x00100000
.LkmProcessVertexRenderState_748:
    .long	0x1fffffff
.LkmProcessVertexRenderState_74c:
    .long	0x80000000
.LkmProcessVertexRenderState_750:
    .long	0xa0000000
.LkmProcessVertexRenderState_754:
    .short	0x0000
.LkmProcessVertexRenderState_756:
    .short	0x0020
.LkmProcessVertexRenderState_758:
    .long	0xf8ffffff
.LkmProcessVertexRenderState_75c:
    .long	0x00800000
.LkmProcessVertexRenderState_760:
    .long	0x08000000
.LkmProcessVertexRenderState_764:
    .long	0xfff3ffff
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmProcessVertexRenderState_780:
    mov.l	.LkmProcessVertexRenderState_890,r1
    and	r1,r10
    mov.l	.LkmProcessVertexRenderState_894,r1
    mov.l	@(36,r1),r1
.LkmProcessVertexRenderState_788:
    shll16	r1
    shll2	r1
    or	r1,r10
    mov.l	.LkmProcessVertexRenderState_898,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_7a0
    mov.l	.LkmProcessVertexRenderState_89c,r1
    and	r1,r10
    mov.w	.LkmProcessVertexRenderState_888,r0
    mov.l	@(r0,r11),r1
    shll16	r1
    or	r1,r10
.LkmProcessVertexRenderState_7a0:
    mov	r11,r1
    add	#124,r1
    mov.l	@(36,r1),r2
    mov.l	.LkmProcessVertexRenderState_8a0,r1
    tst	r1,r2
    bt	.LkmProcessVertexRenderState_7c0
    mov.l	@(8,r11),r0
    and	#1,r0
    tst	r0,r0
    bt	.LkmProcessVertexRenderState_7c0
    mov.w	.LkmProcessVertexRenderState_88a,r1
    and	r1,r10
    mov	#64,r1
    or	r1,r10
    bra	.LkmProcessVertexRenderState_7c4
    nop
.LkmProcessVertexRenderState_7c0:
    mov.w	.LkmProcessVertexRenderState_88a,r1
    and	r1,r10
.LkmProcessVertexRenderState_7c4:
    mov	#16,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_7f0
    mov.l	@(36,r11),r2
    mov	#1,r1
    and	r2,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_7f0
    mov.w	.LkmProcessVertexRenderState_88c,r1
    and	r1,r10
    mov	#7,r1
    shld	r1,r2
    mov	r2,r1
    or	r1,r10
    mov	#-65,r1
    and	r1,r10
    mov.l	.LkmProcessVertexRenderState_8a4,r1
    mov.l	@r1,r1
    mov	#6,r2
    shld	r2,r1
    or	r1,r10
.LkmProcessVertexRenderState_7f0:
    mov.l	.LkmProcessVertexRenderState_8a8,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_802
    mov	#-49,r1
    and	r1,r10
    mov.l	@(12,r11),r1
    shll2	r1
    shll2	r1
    or	r1,r10
.LkmProcessVertexRenderState_802:
    mov	#8,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_818
    mov	#-9,r1
    and	r1,r10
    mov.l	@(32,r11),r1
    shlr	r1
    shll2	r1
    add	r1,r1
    or	r1,r10
.LkmProcessVertexRenderState_818:
    mov	#8,r1
    and	r13,r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_82e
    mov	#-3,r1
    and	r1,r10
    mov.l	@(32,r11),r0
    and	#1,r0
    mov	r0,r1
    add	r1,r1
    or	r1,r10
.LkmProcessVertexRenderState_82e:
    mov.w	.LkmProcessVertexRenderState_88e,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_84a
    mov	r11,r1
    add	#64,r1
    mov.l	@(0,r1),r1
    tst	r1,r1
    bt	.LkmProcessVertexRenderState_846
    mov	#4,r2
    or	r2,r10
    bra	.LkmProcessVertexRenderState_84a
    nop
.LkmProcessVertexRenderState_846:
    mov	#-5,r1
    and	r1,r10
.LkmProcessVertexRenderState_84a:
    mov.l	.LkmProcessVertexRenderState_8ac,r1
    tst	r1,r13
    bt	.LkmProcessVertexRenderState_858
    mov	#-2,r1
    and	r1,r10
    mov.l	@(16,r11),r1
    or	r1,r10
.LkmProcessVertexRenderState_858:
    mov.l	.LkmProcessVertexRenderState_8b0,r1
    and	r1,r10
    mov.l	.LkmProcessVertexRenderState_8b4,r1
    and	r1,r12
    mov	r11,r1
    add	#124,r1
    mov.l	r12,@(24,r1)
    mov.l	r9,@(28,r1)
    mov.l	@(16,r14),r3
    mov.l	r3,@(32,r1)
    mov.l	r10,@(20,r1)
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
.LkmProcessVertexRenderState_888:
    .short	0x00bc
.LkmProcessVertexRenderState_88a:
    .short	0xff3f
.LkmProcessVertexRenderState_88c:
    .short	0xff7f
.LkmProcessVertexRenderState_88e:
    .short	0x0200
.LkmProcessVertexRenderState_890:
    .long	0xfff3ffff
.LkmProcessVertexRenderState_894:
    .long	_DAT_8c31808c
.LkmProcessVertexRenderState_898:
    .long	0x10000000
.LkmProcessVertexRenderState_89c:
    .long	0xfffcffff
.LkmProcessVertexRenderState_8a0:
    .long	0x60000000
.LkmProcessVertexRenderState_8a4:
    .long	_DAT_8c265bb0
.LkmProcessVertexRenderState_8a8:
    .long	0x00400000
.LkmProcessVertexRenderState_8ac:
    .long	0x00800000
.LkmProcessVertexRenderState_8b0:
    .long	0xe78f00ff
.LkmProcessVertexRenderState_8b4:
    .long	0xffd00000
    .balign 32
    .size _kmProcessVertexRenderState,.-_kmProcessVertexRenderState
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.kmSetVertexRenderState,"ax",@progbits
    .align 5
    .global _kmSetVertexRenderState
    .type _kmSetVertexRenderState,@function
_kmSetVertexRenderState:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LkmSetVertexRenderState_98,r7
    mov	r4,r1
    add	#124,r1
    mov.l	@(20,r1),r3
    mov.l	r3,@r7
    mov.l	@(24,r1),r2
    mov.l	r2,@(16,r7)
    mov.l	@(28,r1),r2
    mov.l	r2,@(20,r7)
    mov	r3,r0
    shlr16	r0
    shlr8	r0
    and	#7,r0
    tst	r0,r0
    bf	.LkmSetVertexRenderState_2e
    mov.l	.LkmSetVertexRenderState_9c,r1
    and	r2,r1
    mov.l	.LkmSetVertexRenderState_a0,r2
    or	r2,r1
    mov.l	r1,@(20,r7)
.LkmSetVertexRenderState_2e:
    mov.l	.LkmSetVertexRenderState_98,r2
    mov	r4,r7
    add	#124,r7
    mov.l	@(32,r7),r1
    mov.l	r1,@(24,r2)
    mov	r2,r3
    add	#32,r3
    mov	r4,r1
    add	#112,r1
    fmov	@r1,fr1
    fmov	fr1,@r3
    add	#4,r3
    add	#4,r1
    fmov	@r1,fr1
    fmov	fr1,@r3
    add	#4,r3
    add	#4,r1
    fmov	@r1,fr1
    fmov	fr1,@r3
    mov	r2,r1
    add	#44,r1
    fmov	@r7,fr1
    fmov	fr1,@r1
    add	#4,r1
    mov.w	.LkmSetVertexRenderState_94,r0
    fmov	@(r0,r4),fr1
    fmov	fr1,@r1
    add	#4,r1
    add	#4,r0
    fmov	@(r0,r4),fr1
    fmov	fr1,@r1
    add	#4,r1
    add	#4,r0
    fmov	@(r0,r4),fr1
    fmov	fr1,@r1
    add	#4,r1
    add	#4,r0
    fmov	@(r0,r4),fr1
    fmov	fr1,@r1
    add	#64,r2
    mov.l	@(36,r7),r1
    mov.l	r1,@(0,r2)
    mov.l	.LkmSetVertexRenderState_a4,r1
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LkmSetVertexRenderState_94:
    .short	0x0080
    nop
.LkmSetVertexRenderState_98:
    .long	_DAT_8c2c1790
.LkmSetVertexRenderState_9c:
    .long	0x03ffffff
.LkmSetVertexRenderState_a0:
    .long	0x20000000
.LkmSetVertexRenderState_a4:
    .long	FUN_8c20a520
    .balign 32
    .size _kmSetVertexRenderState,.-_kmSetVertexRenderState
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b160,"ax",@progbits
    .align 5
    .global FUN_8c20b160
    .type FUN_8c20b160,@function
FUN_8c20b160:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b160_4c,r2
    mov	r2,r3
    add	#64,r3
    mov	r4,r7
    add	#124,r7
    mov.l	@(28,r7),r1
    mov.l	r1,@(4,r3)
    mov.l	@(32,r7),r1
    mov.l	r1,@(8,r3)
    add	#16,r3
    mov	r4,r1
    add	#112,r1
    fmov	@r1,fr1
    fmov	fr1,@r3
    add	#4,r3
    add	#4,r1
    fmov	@r1,fr1
    fmov	fr1,@r3
    mov	r2,r1
    add	#88,r1
    add	#120,r4
    fmov	@r4,fr1
    fmov	fr1,@r1
    add	#92,r2
    fmov	@r7,fr1
    fmov	fr1,@r2
    mov.l	.LFUN_8c20b160_50,r1
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b160_4c:
    .long	_DAT_8c2c1790
.LFUN_8c20b160_50:
    .long	FUN_8c20a520
    .balign 32
    .size FUN_8c20b160,.-FUN_8c20b160
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b1c0,"ax",@progbits
    .align 5
    .global FUN_8c20b1c0
    .type FUN_8c20b1c0,@function
FUN_8c20b1c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b1c0_14,r1
    mov.l	r4,@(36,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b1c0_14:
    .long	_DAT_8c31808c
    .balign 32
    .size FUN_8c20b1c0,.-FUN_8c20b1c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.kmSetCheapShadowMode,"ax",@progbits
    .align 5
    .global _kmSetCheapShadowMode
    .type _kmSetCheapShadowMode,@function
_kmSetCheapShadowMode:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    cmp/pz	r4
    bt	.LkmSetCheapShadowMode_12
    mov.l	.LkmSetCheapShadowMode_3c,r2
    mov	#1,r1
    bra	.LkmSetCheapShadowMode_16
    nop
.LkmSetCheapShadowMode_12:
    mov.l	.LkmSetCheapShadowMode_3c,r2
    mov	#0,r1
.LkmSetCheapShadowMode_16:
    mov.l	r1,@r2
    mov.l	.LkmSetCheapShadowMode_3c,r1
    mov.l	@r1,r5
    neg	r5,r5
    add	#1,r5
    shll8	r5
    extu.b	r4,r1
    or	r1,r5
    mov.l	.LkmSetCheapShadowMode_40,r1
    mov	#116,r4
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LkmSetCheapShadowMode_3c:
    .long	_DAT_8c265bb0
.LkmSetCheapShadowMode_40:
    .long	FUN_8c2178a0
    .balign 32
    .size _kmSetCheapShadowMode,.-_kmSetCheapShadowMode
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b240,"ax",@progbits
    .align 5
    .global FUN_8c20b240
    .type FUN_8c20b240,@function
FUN_8c20b240:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b240_4c,r8
    mov.l	.LFUN_8c20b240_50,r2
    mov.l	.LFUN_8c20b240_54,r1
    mov.l	@r1,r1
    mov	r1,r3
    shll2	r3
    mov.l	@r2,r0
    mov	r3,r1
    add	r0,r1
    mov.l	r1,@r8
    mov.l	.LFUN_8c20b240_58,r5
    mov.l	.LFUN_8c20b240_5c,r9
    mov.l	@r9,r6
    shll2	r6
    mov.l	.LFUN_8c20b240_60,r1
    mov.l	@(r0,r3),r4
    jsr	@r1
    nop
    mov.l	@r8,r3
    mov.l	@r9,r1
    shll2	r1
    mov.l	@r3,r2
    add	r2,r1
    mov.l	r1,@r3
    mov.l	@r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c20b240_4c:
    .long	_kmiDstVertexBuffer
.LFUN_8c20b240_50:
    .long	_kmiCurrentVertexBuff
.LFUN_8c20b240_54:
    .long	_DAT_8c317e4c
.LFUN_8c20b240_58:
    .long	_kmiGlobalWork
.LFUN_8c20b240_5c:
    .long	_kmiGlobalNum
.LFUN_8c20b240_60:
    .long	_kmyMemCopy
    .balign 32
    .size FUN_8c20b240,.-FUN_8c20b240
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b2c0,"ax",@progbits
    .align 5
    .global FUN_8c20b2c0
    .type FUN_8c20b2c0,@function
FUN_8c20b2c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b2c0_24,r3
    mov.l	@r3,r1
    mov	#-49,r2
    and	r2,r1
    shll2	r4
    shll2	r4
    or	r4,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c20b2c0_28,r2
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b2c0_24:
    .long	_DAT_8c2c1790
.LFUN_8c20b2c0_28:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b2c0,.-FUN_8c20b2c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b300,"ax",@progbits
    .align 5
    .global FUN_8c20b300
    .type FUN_8c20b300,@function
FUN_8c20b300:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b300_24,r3
    mov.l	@(16,r3),r2
    mov.l	.LFUN_8c20b300_28,r1
    and	r1,r2
    mov	#29,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(16,r3)
    mov.l	.LFUN_8c20b300_2c,r1
    mov.l	r2,@(4,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b300_24:
    .long	_DAT_8c2c1790
.LFUN_8c20b300_28:
    .long	0x1fffffff
.LFUN_8c20b300_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b300,.-FUN_8c20b300
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b340,"ax",@progbits
    .align 5
    .global FUN_8c20b340
    .type FUN_8c20b340,@function
FUN_8c20b340:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b340_24,r3
    mov.l	@(16,r3),r2
    mov.l	.LFUN_8c20b340_28,r1
    and	r1,r2
    mov	#27,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(16,r3)
    mov.l	.LFUN_8c20b340_2c,r1
    mov.l	r2,@(4,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b340_24:
    .long	_DAT_8c2c1790
.LFUN_8c20b340_28:
    .long	0xe7ffffff
.LFUN_8c20b340_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b340,.-FUN_8c20b340
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b380,"ax",@progbits
    .align 5
    .global FUN_8c20b380
    .type FUN_8c20b380,@function
FUN_8c20b380:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LFUN_8c20b380_14
    mov.l	.LFUN_8c20b380_30,r1
    mov.l	@(16,r1),r2
    mov.l	.LFUN_8c20b380_34,r3
    or	r3,r2
    bra	.LFUN_8c20b380_1c
    nop
.LFUN_8c20b380_14:
    mov.l	.LFUN_8c20b380_30,r1
    mov.l	@(16,r1),r2
    mov.l	.LFUN_8c20b380_38,r3
    and	r3,r2
.LFUN_8c20b380_1c:
    mov.l	r2,@(16,r1)
    mov.l	.LFUN_8c20b380_3c,r1
    mov.l	.LFUN_8c20b380_30,r2
    mov.l	@(16,r2),r2
    mov.l	r2,@(4,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b380_30:
    .long	_DAT_8c2c1790
.LFUN_8c20b380_34:
    .long	0x04000000
.LFUN_8c20b380_38:
    .long	0xfbffffff
.LFUN_8c20b380_3c:
    .long	_kmiGlobalWork
    .size FUN_8c20b380,.-FUN_8c20b380
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b3c0,"ax",@progbits
    .align 5
    .global FUN_8c20b3c0
    .type FUN_8c20b3c0,@function
FUN_8c20b3c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#11,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c20b3c0_e
    bra	.LFUN_8c20b3c0_16a
    nop
.LFUN_8c20b3c0_e:
    mova	.LFUN_8c20b3c0_18,r0
    add	r4,r4
    mov.w	@(r0,r4),r1
    braf	r1
    nop
.LFUN_8c20b3c0_18:
    .long	0x00480028
    .long	0x00880068
    .long	0x00c800a8
    .long	0x015200e8
    .long	0x01520108
    .long	0x01480128
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d34e
    .long	0x2129d24e
    .long	0x212bd24e
    .long	0x2129d24e
    .long	0xa07ad24e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d346
    .long	0x2129d246
    .long	0x212bd249
    .long	0x2129d246
    .long	0xa06ad248
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d33e
    .long	0x2129d23e
    .long	0xa05ed243
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d336
    .long	0x2129d236
    .long	0xa04ed23c
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d32e
    .long	0x2129d22e
    .long	0xa03ed235
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d326
    .long	0x2129d226
    .long	0xa02ed22e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d31e
    .long	0x2129d21e
    .long	0xa01ed21e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d316
    .long	0x2129d216
    .long	0xa00ed219
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d30e
    .long	0x2129d20e
    .short	0x7201
.LFUN_8c20b3c0_14a:
    or	r2,r1
    mov.l	r1,@(20,r3)
    bra	.LFUN_8c20b3c0_16a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c20b3c0_17c,r1
    mov.l	@(20,r1),r2
    mov.l	.LFUN_8c20b3c0_180,r3
    and	r3,r2
    mov.l	r2,@(20,r1)
.LFUN_8c20b3c0_16a:
    mov.l	.LFUN_8c20b3c0_1a8,r1
    mov.l	.LFUN_8c20b3c0_17c,r2
    mov.l	@(20,r2),r2
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b3c0_17c:
    .long	_DAT_8c2c1790
.LFUN_8c20b3c0_180:
    .long	0x1fffffff
.LFUN_8c20b3c0_184:
    .long	0xa0000000
.LFUN_8c20b3c0_188:
    .short	0xffff
.LFUN_8c20b3c0_18a:
    .short	0xe3ff
.LFUN_8c20b3c0_18c:
    .long	0x10000000
.LFUN_8c20b3c0_190:
    .long	0x80000000
.LFUN_8c20b3c0_194:
    .long	0x14000000
.LFUN_8c20b3c0_198:
    .long	0xc0000000
.LFUN_8c20b3c0_19c:
    .long	0x40000000
.LFUN_8c20b3c0_1a0:
    .long	0xe0000000
.LFUN_8c20b3c0_1a4:
    .long	0x60000000
.LFUN_8c20b3c0_1a8:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b3c0,.-FUN_8c20b3c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b580,"ax",@progbits
    .align 5
    .global FUN_8c20b580
    .type FUN_8c20b580,@function
FUN_8c20b580:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#11,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c20b580_e
    bra	.LFUN_8c20b580_16a
    nop
.LFUN_8c20b580_e:
    mova	.LFUN_8c20b580_18,r0
    add	r4,r4
    mov.w	@(r0,r4),r1
    braf	r1
    nop
.LFUN_8c20b580_18:
    .long	0x00480028
    .long	0x01520068
    .long	0x01520088
    .long	0x00c800a8
    .long	0x010800e8
    .long	0x01480128
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d34e
    .long	0x2129d24e
    .long	0x212bd24e
    .long	0x2129d24e
    .long	0xa07ad24e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d346
    .long	0x2129d246
    .long	0x212bd249
    .long	0x2129d246
    .long	0xa06ad248
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d33e
    .long	0x2129d240
    .long	0xa05ed243
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d336
    .long	0x2129d238
    .long	0xa04ed23c
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d32e
    .long	0x2129d230
    .long	0xa03ed232
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d326
    .long	0x2129d228
    .long	0xa02ed22d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d31e
    .long	0x2129d220
    .long	0xa01ed220
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d316
    .long	0x2129d218
    .long	0xa00ed21e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5135d30e
    .long	0x2129d210
    .short	0xd217
.LFUN_8c20b580_14a:
    or	r2,r1
    mov.l	r1,@(20,r3)
    bra	.LFUN_8c20b580_16a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c20b580_17c,r1
    mov.l	@(20,r1),r2
    mov.l	.LFUN_8c20b580_188,r3
    and	r3,r2
    mov.l	r2,@(20,r1)
.LFUN_8c20b580_16a:
    mov.l	.LFUN_8c20b580_1ac,r1
    mov.l	.LFUN_8c20b580_17c,r2
    mov.l	@(20,r2),r2
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b580_17c:
    .long	_DAT_8c2c1790
.LFUN_8c20b580_180:
    .long	0x1fffffff
.LFUN_8c20b580_184:
    .long	0xa0000000
.LFUN_8c20b580_188:
    .short	0xffff
.LFUN_8c20b580_18a:
    .short	0xe3ff
.LFUN_8c20b580_18c:
    .long	0x10000000
.LFUN_8c20b580_190:
    .long	0x80000000
.LFUN_8c20b580_194:
    .long	0x14000000
.LFUN_8c20b580_198:
    .long	0x18000000
.LFUN_8c20b580_19c:
    .long	0x1c000000
.LFUN_8c20b580_1a0:
    .long	0x0c000000
.LFUN_8c20b580_1a4:
    .long	0x08000000
.LFUN_8c20b580_1a8:
    .long	0x04000000
.LFUN_8c20b580_1ac:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b580,.-FUN_8c20b580
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b740,"ax",@progbits
    .align 5
    .global FUN_8c20b740
    .type FUN_8c20b740,@function
FUN_8c20b740:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b740_24,r3
    mov.l	@(20,r3),r2
    mov.l	.LFUN_8c20b740_28,r1
    and	r1,r2
    mov	#22,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(20,r3)
    mov.l	.LFUN_8c20b740_2c,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b740_24:
    .long	_DAT_8c2c1790
.LFUN_8c20b740_28:
    .long	0xff3fffff
.LFUN_8c20b740_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b740,.-FUN_8c20b740
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.kmChangeContextDSTBlendMode,"ax",@progbits
    .align 5
    .global _kmChangeContextDSTBlendMode
    .type _kmChangeContextDSTBlendMode,@function
_kmChangeContextDSTBlendMode:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextDSTBlendMode_24,r3
    mov.l	@(20,r3),r1
    mov.l	.LkmChangeContextDSTBlendMode_28,r2
    and	r2,r1
    shll16	r4
    add	r4,r4
    or	r4,r1
    mov.l	r1,@(20,r3)
    mov.l	.LkmChangeContextDSTBlendMode_2c,r2
    mov.l	r1,@(8,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LkmChangeContextDSTBlendMode_24:
    .long	_DAT_8c2c1790
.LkmChangeContextDSTBlendMode_28:
    .long	0xfff9ffff
.LkmChangeContextDSTBlendMode_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextDSTBlendMode,.-_kmChangeContextDSTBlendMode
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b7c0,"ax",@progbits
    .align 5
    .global FUN_8c20b7c0
    .type FUN_8c20b7c0,@function
FUN_8c20b7c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b7c0_24,r3
    mov.l	@(20,r3),r2
    mov.l	.LFUN_8c20b7c0_28,r1
    and	r1,r2
    mov	#15,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(20,r3)
    mov.l	.LFUN_8c20b7c0_2c,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b7c0_24:
    .long	_DAT_8c2c1790
.LFUN_8c20b7c0_28:
    .long	0xfffe7fff
.LFUN_8c20b7c0_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b7c0,.-FUN_8c20b7c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b800,"ax",@progbits
    .align 5
    .global FUN_8c20b800
    .type FUN_8c20b800,@function
FUN_8c20b800:
    mov.l	r14,@-r15
    add	#-16,r15
    mov	r15,r14
    mov	#0,r1
    mov.l	r1,@r14
    mov	#2,r1
    mov.l	r1,@(4,r14)
    mov	#1,r1
    mov.l	r1,@(8,r14)
    mov	#3,r1
    mov.l	r1,@(12,r14)
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r14),r4
    mov.l	.LFUN_8c20b800_40,r3
    mov.l	@(20,r3),r2
    mov.w	.LFUN_8c20b800_3e,r1
    and	r1,r2
    mov	#13,r1
    shld	r1,r4
    mov	r4,r1
    or	r1,r2
    mov.l	r2,@(20,r3)
    mov.l	.LFUN_8c20b800_44,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    add	#16,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b800_3e:
    .short	0x9fff
.LFUN_8c20b800_40:
    .long	_DAT_8c2c1790
.LFUN_8c20b800_44:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b800,.-FUN_8c20b800
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b860,"ax",@progbits
    .align 5
    .global FUN_8c20b860
    .type FUN_8c20b860,@function
FUN_8c20b860:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LFUN_8c20b860_14
    mov.l	.LFUN_8c20b860_34,r1
    mov.l	@(20,r1),r2
    mov.w	.LFUN_8c20b860_30,r3
    or	r3,r2
    bra	.LFUN_8c20b860_1c
    nop
.LFUN_8c20b860_14:
    mov.l	.LFUN_8c20b860_34,r1
    mov.l	@(20,r1),r2
    mov.w	.LFUN_8c20b860_32,r3
    and	r3,r2
.LFUN_8c20b860_1c:
    mov.l	r2,@(20,r1)
    mov.l	.LFUN_8c20b860_38,r1
    mov.l	.LFUN_8c20b860_34,r2
    mov.l	@(20,r2),r2
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b860_30:
    .short	0x1000
.LFUN_8c20b860_32:
    .short	0xefff
.LFUN_8c20b860_34:
    .long	_DAT_8c2c1790
.LFUN_8c20b860_38:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b860,.-FUN_8c20b860
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b8a0,"ax",@progbits
    .align 5
    .global FUN_8c20b8a0
    .type FUN_8c20b8a0,@function
FUN_8c20b8a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b8a0_24,r3
    mov.l	@(20,r3),r2
    mov.w	.LFUN_8c20b8a0_22,r1
    and	r1,r2
    mov	#6,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(20,r3)
    mov.l	.LFUN_8c20b8a0_28,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b8a0_22:
    .short	0xff3f
.LFUN_8c20b8a0_24:
    .long	_DAT_8c2c1790
.LFUN_8c20b8a0_28:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b8a0,.-FUN_8c20b8a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b8e0,"ax",@progbits
    .align 5
    .global FUN_8c20b8e0
    .type FUN_8c20b8e0,@function
FUN_8c20b8e0:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LFUN_8c20b8e0_14
    mov.l	.LFUN_8c20b8e0_30,r1
    mov.l	@(20,r1),r2
    mov.l	.LFUN_8c20b8e0_34,r3
    or	r3,r2
    bra	.LFUN_8c20b8e0_1c
    nop
.LFUN_8c20b8e0_14:
    mov.l	.LFUN_8c20b8e0_30,r1
    mov.l	@(20,r1),r2
    mov.l	.LFUN_8c20b8e0_38,r3
    and	r3,r2
.LFUN_8c20b8e0_1c:
    mov.l	r2,@(20,r1)
    mov.l	.LFUN_8c20b8e0_3c,r1
    mov.l	.LFUN_8c20b8e0_30,r2
    mov.l	@(20,r2),r2
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b8e0_30:
    .long	_DAT_8c2c1790
.LFUN_8c20b8e0_34:
    .long	0x00200000
.LFUN_8c20b8e0_38:
    .long	0xffdfffff
.LFUN_8c20b8e0_3c:
    .long	_kmiGlobalWork
    .size FUN_8c20b8e0,.-FUN_8c20b8e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b920,"ax",@progbits
    .align 5
    .global FUN_8c20b920
    .type FUN_8c20b920,@function
FUN_8c20b920:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b920_40,r1
    mov.l	@(24,r1),r2
    mov.l	.LFUN_8c20b920_44,r1
    and	r1,r2
    mov.l	.LFUN_8c20b920_48,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20b920_18
    mov.l	.LFUN_8c20b920_4c,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20b920_34
.LFUN_8c20b920_18:
    mov.l	.LFUN_8c20b920_40,r3
    mov.l	@(24,r3),r1
    mov.l	.LFUN_8c20b920_50,r2
    and	r2,r1
    mov	r4,r2
    shll2	r2
    extu.b	r2,r2
    shll16	r2
    add	r2,r2
    shll2	r2
    or	r2,r1
    mov.l	r1,@(24,r3)
    mov.l	.LFUN_8c20b920_54,r2
    mov.l	r1,@(12,r2)
.LFUN_8c20b920_34:
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b920_40:
    .long	_DAT_8c2c1790
.LFUN_8c20b920_44:
    .long	0x38000000
.LFUN_8c20b920_48:
    .long	0x28000000
.LFUN_8c20b920_4c:
    .long	0x30000000
.LFUN_8c20b920_50:
    .long	0xf81fffff
.LFUN_8c20b920_54:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b920,.-FUN_8c20b920
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b980,"ax",@progbits
    .align 5
    .global FUN_8c20b980
    .type FUN_8c20b980,@function
FUN_8c20b980:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b980_28,r3
    mov.l	@r3,r1
    mov.l	.LFUN_8c20b980_2c,r2
    and	r2,r1
    shll16	r4
    shll2	r4
    or	r4,r1
    mov.l	.LFUN_8c20b980_30,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c20b980_34,r2
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20b980_28:
    .long	_DAT_8c2c1790
.LFUN_8c20b980_2c:
    .long	0xfff3ffff
.LFUN_8c20b980_30:
    .long	0x00800000
.LFUN_8c20b980_34:
    .long	_kmiGlobalWork
    .balign 32
    .size FUN_8c20b980,.-FUN_8c20b980
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20b9c0,"ax",@progbits
    .align 5
    .global FUN_8c20b9c0
    .type FUN_8c20b9c0,@function
FUN_8c20b9c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20b9c0_24,r3
    mov.l	@r3,r1
    mov.l	.LFUN_8c20b9c0_28,r2
    and	r2,r1
    shll16	r4
    or	r4,r1
    mov.l	.LFUN_8c20b9c0_2c,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c20b9c0_30,r2
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20b9c0_24:
    .long	_DAT_8c2c1790
.LFUN_8c20b9c0_28:
    .long	0xfffcffff
.LFUN_8c20b9c0_2c:
    .long	0x00800000
.LFUN_8c20b9c0_30:
    .long	_kmiGlobalWork
    .balign 32, 0
    .size FUN_8c20b9c0,.-FUN_8c20b9c0
#endif

#endif
