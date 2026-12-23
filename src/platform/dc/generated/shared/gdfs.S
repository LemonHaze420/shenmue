#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define _DAT_8c2658d4 _DAT_0c25a6cc
#define _DAT_8c2be1a8 _DAT_0c2a6ea8
#define _DAT_8c2be1ac _DAT_0c2a6eac
#define _DAT_8c2be1b0 _DAT_0c2a6eb0
#define _DAT_8c2be1b4 _DAT_0c2a6eb4
#define _DAT_8c2be1b8 _DAT_0c2a6eb8
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1eed40,"ax",@progbits
    .align 5
    .global FUN_8c1eed40
    .type FUN_8c1eed40,@function
FUN_8c1eed40:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1eed40_a0,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eed40_a4,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eed40_88
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eed40_a0,r10
    mov.l	@r10,r6
    mov.l	@(12,r6),r1
    add	#64,r6
    mov.l	@(60,r1),r1
    mov	#1,r4
    mov	#14,r5
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1eed40_6e
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    add	#-8,r2
    mov	#10,r1
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eed40_6e:
    stc	sr,r1
    mov.w	.LFUN_8c1eed40_9c,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1eed40_88
    mov	#0,r0
    bra	.LFUN_8c1eed40_8a
    nop
.LFUN_8c1eed40_88:
    mov	#-13,r0
.LFUN_8c1eed40_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eed40_9c:
    .short	0xff0f
    nop
.LFUN_8c1eed40_a0:
    .long	_DAT_8c2658d4
.LFUN_8c1eed40_a4:
    .long	FUN_8c1efe20
    .balign 32
    .size FUN_8c1eed40,.-FUN_8c1eed40

    .section .text.FUN_8c1eee00,"ax",@progbits
    .align 5
    .global FUN_8c1eee00
    .type FUN_8c1eee00,@function
FUN_8c1eee00:
    mov.l	r14,@-r15
    mov	r15,r14
    stc	sr,r0
    and	#240,r0
    mov	r0,r3
    shlr2	r3
    shlr2	r3
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eee00_34,r1
    mov.l	@r1,r1
    mov.l	r4,@(36,r1)
    mov.l	r5,@(40,r1)
    stc	sr,r1
    mov.w	.LFUN_8c1eee00_32,r2
    and	r2,r1
    shll2	r3
    shll2	r3
    or	r3,r1
    ldc	r1,sr
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1eee00_32:
    .short	0xff0f
.LFUN_8c1eee00_34:
    .long	_DAT_8c2658d4
    .balign 32
    .size FUN_8c1eee00,.-FUN_8c1eee00

    .section .text.FUN_8c1eee40,"ax",@progbits
    .align 5
    .global FUN_8c1eee40
    .type FUN_8c1eee40,@function
FUN_8c1eee40:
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
    mov.l	.LFUN_8c1eee40_110,r1
    mov.l	@r1,r1
    mov.w	@r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1eee40_30
    add	#-4,r9
    add	#2,r1
    mov.w	@r1,r1
    add	r1,r9
    add	#-4,r10
    add	r1,r10
.LFUN_8c1eee40_30:
    mov	#2,r1
    cmp/gt	r1,r9
    bf	.LFUN_8c1eee40_f4
    mov.l	.LFUN_8c1eee40_114,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eee40_118,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eee40_f4
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov.l	r0,@r14
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eee40_114,r12
    mov.l	@r12,r1
    mov.l	@(12,r1),r1
    mov.l	@(40,r1),r1
    mov	r9,r4
    mov	r10,r5
    mov	r13,r6
    jsr	@r1
    nop
    mov	r0,r11
    tst	r11,r11
    bt	.LFUN_8c1eee40_da
    mov.l	r11,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r12,r3
    mov.l	@(44,r3),r2
    mov.l	.LFUN_8c1eee40_11c,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1eee40_c0
    mov	r3,r2
    add	#58,r2
    mov	#1,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1eee40_120,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1eee40_124,r1
    mov.l	r9,@r1
    mov.l	.LFUN_8c1eee40_128,r1
    mov.l	r10,@r1
    mov.l	.LFUN_8c1eee40_12c,r1
    mov.l	r13,@r1
    mov.l	.LFUN_8c1eee40_130,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1eee40_c6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eee40_c0:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1eee40_c6:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1eee40_114,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eee40_da:
    stc	sr,r1
    mov.w	.LFUN_8c1eee40_10e,r2
    and	r2,r1
    mov.l	@r14,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r11,r11
    bt	.LFUN_8c1eee40_f4
    mov	#0,r0
    bra	.LFUN_8c1eee40_f6
    nop
.LFUN_8c1eee40_f4:
    mov	#-13,r0
.LFUN_8c1eee40_f6:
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
.LFUN_8c1eee40_10e:
    .short	0xff0f
.LFUN_8c1eee40_110:
    .long	_DAT_8c2be1a8
.LFUN_8c1eee40_114:
    .long	_DAT_8c2658d4
.LFUN_8c1eee40_118:
    .long	FUN_8c1efe20
.LFUN_8c1eee40_11c:
    .long	0x00010000
.LFUN_8c1eee40_120:
    .long	_DAT_8c2be1ac
.LFUN_8c1eee40_124:
    .long	_DAT_8c2be1b0
.LFUN_8c1eee40_128:
    .long	_DAT_8c2be1b4
.LFUN_8c1eee40_12c:
    .long	_DAT_8c2be1b8
.LFUN_8c1eee40_130:
    .long	_DAT_8c2be1b8+4
    .balign 32
    .size FUN_8c1eee40,.-FUN_8c1eee40

    .section .text.FUN_8c1eef80,"ax",@progbits
    .align 5
    .global FUN_8c1eef80
    .type FUN_8c1eef80,@function
FUN_8c1eef80:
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
    mov	r4,r10
    mov	r5,r12
    mov	r6,r13
    mov.l	.LFUN_8c1eef80_f0,r1
    cmp/gt	r1,r10
    bf	.LFUN_8c1eef80_d4
    mov.l	.LFUN_8c1eef80_f4,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1eef80_f8,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1eef80_d4
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov.l	r0,@r14
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1eef80_f4,r11
    mov.l	@r11,r1
    mov.l	@(12,r1),r1
    mov.l	@(44,r1),r1
    mov	r10,r4
    mov	r12,r5
    mov	r13,r6
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1eef80_ba
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r11,r3
    mov.l	@(44,r3),r2
    mov.l	.LFUN_8c1eef80_fc,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1eef80_a0
    mov	r3,r2
    add	#58,r2
    mov	#1,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1eef80_100,r2
    mov	#2,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1eef80_104,r1
    mov.l	r10,@r1
    mov.l	.LFUN_8c1eef80_108,r1
    mov.l	r12,@r1
    mov.l	.LFUN_8c1eef80_10c,r1
    mov.l	r13,@r1
    mov.l	.LFUN_8c1eef80_110,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1eef80_a6
    nop
    nop
    nop
.LFUN_8c1eef80_a0:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1eef80_a6:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1eef80_f4,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1eef80_ba:
    stc	sr,r1
    mov.w	.LFUN_8c1eef80_ee,r2
    and	r2,r1
    mov.l	@r14,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1eef80_d4
    mov	#0,r0
    bra	.LFUN_8c1eef80_d6
    nop
.LFUN_8c1eef80_d4:
    mov	#-13,r0
.LFUN_8c1eef80_d6:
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
.LFUN_8c1eef80_ee:
    .short	0xff0f
.LFUN_8c1eef80_f0:
    .long	0x0000b05d
.LFUN_8c1eef80_f4:
    .long	_DAT_8c2658d4
.LFUN_8c1eef80_f8:
    .long	FUN_8c1efe20
.LFUN_8c1eef80_fc:
    .long	0x00010000
.LFUN_8c1eef80_100:
    .long	_DAT_8c2be1ac
.LFUN_8c1eef80_104:
    .long	_DAT_8c2be1b0
.LFUN_8c1eef80_108:
    .long	_DAT_8c2be1b4
.LFUN_8c1eef80_10c:
    .long	_DAT_8c2be1b8
.LFUN_8c1eef80_110:
    .long	_DAT_8c2be1b8+4
    .balign 32
    .size FUN_8c1eef80,.-FUN_8c1eef80

    .section .text.FUN_8c1ef0a0,"ax",@progbits
    .align 5
    .global FUN_8c1ef0a0
    .type FUN_8c1ef0a0,@function
FUN_8c1ef0a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1ef0a0_c0,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1ef0a0_c4,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1ef0a0_a8
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1ef0a0_c0,r10
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    mov.l	@(48,r1),r1
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1ef0a0_8e
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r10,r2
    mov	r2,r1
    add	#58,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1ef0a0_74
    mov.l	@(44,r2),r2
    mov.l	.LFUN_8c1ef0a0_c8,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1ef0a0_74
    mov.l	.LFUN_8c1ef0a0_cc,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1ef0a0_7a
    nop
.LFUN_8c1ef0a0_74:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1ef0a0_7a:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1ef0a0_c0,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1ef0a0_8e:
    stc	sr,r1
    mov.w	.LFUN_8c1ef0a0_bc,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1ef0a0_a8
    mov	#0,r0
    bra	.LFUN_8c1ef0a0_aa
    nop
.LFUN_8c1ef0a0_a8:
    mov	#-13,r0
.LFUN_8c1ef0a0_aa:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1ef0a0_bc:
    .short	0xff0f
    nop
.LFUN_8c1ef0a0_c0:
    .long	_DAT_8c2658d4
.LFUN_8c1ef0a0_c4:
    .long	FUN_8c1efe20
.LFUN_8c1ef0a0_c8:
    .long	0x00010000
.LFUN_8c1ef0a0_cc:
    .long	_DAT_8c2be1b8+8
    .balign 32
    .size FUN_8c1ef0a0,.-FUN_8c1ef0a0

    .section .text.FUN_8c1ef180_jp,"ax",@progbits
    .align 5
    .global FUN_8c1ef180_jp
    .type FUN_8c1ef180_jp,@function
FUN_8c1ef180_jp:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1ef180_jp_c0,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1ef180_jp_c4,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1ef180_jp_a8
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1ef180_jp_c0,r10
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    mov.l	@(48,r1),r1
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1ef180_jp_8e
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	@r10,r2
    mov	r2,r1
    add	#58,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1ef180_jp_74
    mov.l	@(44,r2),r2
    mov.l	.LFUN_8c1ef180_jp_c8,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1ef180_jp_74
    mov.l	.LFUN_8c1ef180_jp_cc,r1
    mov.l	r1,@(4,r8)
    mov	r8,r2
    add	#72,r2
    mov	#8,r1
    bra	.LFUN_8c1ef180_jp_7a
    nop
.LFUN_8c1ef180_jp_74:
    mov	r8,r2
    add	#72,r2
    mov	#6,r1
.LFUN_8c1ef180_jp_7a:
    mov.w	r1,@r2
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	.LFUN_8c1ef180_jp_c0,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1ef180_jp_8e:
    stc	sr,r1
    mov.w	.LFUN_8c1ef180_jp_bc,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1ef180_jp_a8
    mov	#0,r0
    bra	.LFUN_8c1ef180_jp_aa
    nop
.LFUN_8c1ef180_jp_a8:
    mov	#-13,r0
.LFUN_8c1ef180_jp_aa:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1ef180_jp_bc:
    .short	0xff0f
    nop
.LFUN_8c1ef180_jp_c0:
    .long	_DAT_8c2658d4
.LFUN_8c1ef180_jp_c4:
    .long	FUN_8c1efe20
.LFUN_8c1ef180_jp_c8:
    .long	0x00010000
.LFUN_8c1ef180_jp_cc:
    .long	_DAT_8c2be1b8+8
    .balign 32
    .size FUN_8c1ef180_jp,.-FUN_8c1ef180_jp

    .section .text.FUN_8c1ef260,"ax",@progbits
    .align 5
    .global FUN_8c1ef260
    .type FUN_8c1ef260,@function
FUN_8c1ef260:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1ef260_144,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1ef260_148,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r9
    tst	r9,r9
    bf	.LFUN_8c1ef260_2c
    bra	.LFUN_8c1ef260_12e
    nop
.LFUN_8c1ef260_2c:
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1ef260_144,r1
    mov.l	@r1,r1
    mov	r1,r7
    add	#58,r7
    mov.w	@r7,r1
    tst	r1,r1
    bt	.LFUN_8c1ef260_5a
    mov.l	.LFUN_8c1ef260_14c,r1
    mov.l	.LFUN_8c1ef260_150,r2
    mov.l	@r1,r3
    mov.l	@r2,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c1ef260_5a
    mov	#0,r1
    mov.w	r1,@r7
.LFUN_8c1ef260_5a:
    mov.l	.LFUN_8c1ef260_144,r1
    mov.l	@r1,r3
    mov	r3,r1
    add	#58,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1ef260_e0
    mov.l	@(44,r3),r2
    mov.l	.LFUN_8c1ef260_154,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c1ef260_e0
    mov.l	.LFUN_8c1ef260_158,r1
    mov.l	@r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1ef260_8a
    mov.l	@(12,r3),r2
    mov.l	.LFUN_8c1ef260_15c,r3
    mov.l	.LFUN_8c1ef260_160,r1
    mov.l	@r1,r5
    mov.l	.LFUN_8c1ef260_164,r1
    mov.l	@r1,r6
    mov.l	@(40,r2),r1
    bra	.LFUN_8c1ef260_9c
    nop
.LFUN_8c1ef260_8a:
    mov.l	.LFUN_8c1ef260_144,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r2
    mov.l	.LFUN_8c1ef260_15c,r3
    mov.l	.LFUN_8c1ef260_160,r1
    mov.l	@r1,r5
    mov.l	.LFUN_8c1ef260_164,r1
    mov.l	@r1,r6
    mov.l	@(44,r2),r1
.LFUN_8c1ef260_9c:
    mov.l	@r3,r4
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1ef260_114
    mov.l	r8,@(60,r9)
    mov	r9,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1ef260_14c,r1
    mov.l	r1,@(4,r9)
    add	#-8,r2
    mov	#8,r1
    mov.w	r1,@r2
    mov.l	@r9,r1
    mov.l	r9,@(28,r1)
    mov.l	.LFUN_8c1ef260_144,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
    bra	.LFUN_8c1ef260_114
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1ef260_e0:
    mov.l	.LFUN_8c1ef260_144,r10
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    mov.l	@(52,r1),r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1ef260_114
    mov.l	r8,@(60,r9)
    mov	r9,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    add	#-8,r2
    mov	#6,r1
    mov.w	r1,@r2
    mov.l	@r9,r1
    mov.l	r9,@(28,r1)
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1ef260_114:
    stc	sr,r1
    mov.w	.LFUN_8c1ef260_142,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r8,r8
    bt	.LFUN_8c1ef260_12e
    mov	#0,r0
    bra	.LFUN_8c1ef260_130
    nop
.LFUN_8c1ef260_12e:
    mov	#-13,r0
.LFUN_8c1ef260_130:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1ef260_142:
    .short	0xff0f
.LFUN_8c1ef260_144:
    .long	_DAT_8c2658d4
.LFUN_8c1ef260_148:
    .long	FUN_8c1efe20
.LFUN_8c1ef260_14c:
    .long	_DAT_8c2be1b8+4
.LFUN_8c1ef260_150:
    .long	_DAT_8c2be1b8+8
.LFUN_8c1ef260_154:
    .long	0x00010000
.LFUN_8c1ef260_158:
    .long	_DAT_8c2be1ac
.LFUN_8c1ef260_15c:
    .long	_DAT_8c2be1b0
.LFUN_8c1ef260_160:
    .long	_DAT_8c2be1b4
.LFUN_8c1ef260_164:
    .long	_DAT_8c2be1b8
    .balign 32
    .size FUN_8c1ef260,.-FUN_8c1ef260

    .section .text.FUN_8c1ef3e0,"ax",@progbits
    .align 5
    .global FUN_8c1ef3e0
    .type FUN_8c1ef3e0,@function
FUN_8c1ef3e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r12
    mov.l	.LFUN_8c1ef3e0_a8,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1ef3e0_ac,r2
    mov.l	@(20,r1),r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r2
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c1ef3e0_8e
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1ef3e0_a8,r10
    mov.l	@r10,r6
    mov.l	@(12,r6),r1
    add	#64,r6
    mov.l	@(60,r1),r1
    mov	#0,r4
    mov	#100,r5
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bt	.LFUN_8c1ef3e0_74
    mov.l	r9,@(60,r8)
    mov	r8,r2
    add	#80,r2
    mov	#4,r1
    mov.w	r1,@r2
    add	#-8,r2
    mov	#7,r1
    mov.w	r1,@r2
    mov.l	r12,@(8,r8)
    mov.l	@r8,r1
    mov.l	r8,@(28,r1)
    mov.l	@r10,r1
    mov.l	@(12,r1),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    jsr	@r1
    nop
.LFUN_8c1ef3e0_74:
    stc	sr,r1
    mov.w	.LFUN_8c1ef3e0_a4,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    tst	r9,r9
    bt	.LFUN_8c1ef3e0_8e
    mov	#0,r0
    bra	.LFUN_8c1ef3e0_90
    nop
.LFUN_8c1ef3e0_8e:
    mov	#-13,r0
.LFUN_8c1ef3e0_90:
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
.LFUN_8c1ef3e0_a4:
    .short	0xff0f
    nop
.LFUN_8c1ef3e0_a8:
    .long	_DAT_8c2658d4
.LFUN_8c1ef3e0_ac:
    .long	FUN_8c1efe20
    .balign 32
    .size FUN_8c1ef3e0,.-FUN_8c1ef3e0

    .section .text.FUN_8c1ef4a0,"ax",@progbits
    .align 5
    .global FUN_8c1ef4a0
    .type FUN_8c1ef4a0,@function
FUN_8c1ef4a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1ef4a0_3c,r1
    mov.l	@r1,r1
    mov.l	@(52,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c1ef4a0_32
    mov.l	.LFUN_8c1ef4a0_40,r1
    jsr	@r1
    nop
    cmp/eq	#6,r0
    bf	.LFUN_8c1ef4a0_26
    mov.l	.LFUN_8c1ef4a0_3c,r1
    mov.l	@r1,r1
    mov	#1,r0
    mov.l	r0,@(52,r1)
    bra	.LFUN_8c1ef4a0_32
    nop
.LFUN_8c1ef4a0_26:
    tst	r0,r0
    bf	.LFUN_8c1ef4a0_30
    mov.l	.LFUN_8c1ef4a0_44,r1
    jsr	@r1
    nop
.LFUN_8c1ef4a0_30:
    mov	#0,r0
.LFUN_8c1ef4a0_32:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1ef4a0_3c:
    .long	_DAT_8c2658d4
.LFUN_8c1ef4a0_40:
    .long	FUN_8c1eed00
.LFUN_8c1ef4a0_44:
    .long	FUN_8c1eed40
    .balign 32, 0
    .size FUN_8c1ef4a0,.-FUN_8c1ef4a0
#endif

    .section .text.FUN_8c1ef500,"ax",@progbits
    .align 5
    .global FUN_8c1ef500
    .type FUN_8c1ef500,@function
FUN_8c1ef500:
    mov.l	r14,@-r15
    mov	r15,r14
    exts.b	r4,r0
    mov	r0,r1
    add	#-97,r1
    extu.b	r1,r1
    mov	#25,r2
    cmp/hi	r2,r1
    bt	.LFUN_8c1ef500_18
    mov	r0,r1
    add	#-32,r1
    exts.b	r1,r0
.LFUN_8c1ef500_18:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .size FUN_8c1ef500,.-FUN_8c1ef500

    .section .text.FUN_8c1ef520,"ax",@progbits
    .align 5
    .global FUN_8c1ef520
    .type FUN_8c1ef520,@function
FUN_8c1ef520:
    mov.l	r14,@-r15
    mov	r15,r14
    cmp/pl	r6
    bf	.LFUN_8c1ef520_14
.LFUN_8c1ef520_8:
    mov.b	@r4+,r1
    mov.b	r1,@r5
    add	#1,r5
    add	#-1,r6
    cmp/pl	r6
    bt	.LFUN_8c1ef520_8
.LFUN_8c1ef520_14:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1ef520,.-FUN_8c1ef520

    .section .text.FUN_8c1ef540,"ax",@progbits
    .align 5
    .global FUN_8c1ef540
    .type FUN_8c1ef540,@function
FUN_8c1ef540:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r11
    mov	r6,r9
    cmp/pl	r9
    bf	.LFUN_8c1ef540_66
    mov.l	.LFUN_8c1ef540_7c,r12
.LFUN_8c1ef540_1c:
    mov.b	@r10,r4
    tst	r4,r4
    bt	.LFUN_8c1ef540_40
    add	#1,r10
    jsr	@r12
    nop
    mov	r0,r8
    mov.b	@r11+,r4
    jsr	@r12
    nop
    cmp/eq	r0,r8
    bt	.LFUN_8c1ef540_60
.LFUN_8c1ef540_34:
    mov	#0,r0
    bra	.LFUN_8c1ef540_68
    nop
    nop
    nop
    nop
.LFUN_8c1ef540_40:
    mov.b	@r11,r1
    tst	r1,r1
    bt	.LFUN_8c1ef540_66
    bra	.LFUN_8c1ef540_34
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1ef540_60:
    add	#-1,r9
    cmp/pl	r9
    bt	.LFUN_8c1ef540_1c
.LFUN_8c1ef540_66:
    mov	#1,r0
.LFUN_8c1ef540_68:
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
.LFUN_8c1ef540_7c:
    .long	FUN_8c1ef500
    .size FUN_8c1ef540,.-FUN_8c1ef540

#endif
