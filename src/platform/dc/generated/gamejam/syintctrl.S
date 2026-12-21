#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205040,"ax",@progbits
    .align 5
    .global FUN_8c205040
    .type FUN_8c205040,@function
FUN_8c205040:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c205040_b8,r10
    mov	#0,r0
    mov.l	@r10,r1
    tst	r1,r1
    bt	.LFUN_8c205040_3a
    mov.w	.LFUN_8c205040_a8,r3
    mov	#1,r2
.LFUN_8c205040_2c:
    add	#1,r0
    add	r3,r10
    cmp/gt	r2,r0
    bt	.LFUN_8c205040_3a
    mov.l	@r10,r1
    tst	r1,r1
    bf	.LFUN_8c205040_2c
.LFUN_8c205040_3a:
    cmp/eq	#2,r0
    bf	.LFUN_8c205040_44
    mov	#0,r10
    bra	.LFUN_8c205040_84
    nop
.LFUN_8c205040_44:
    mov.w	.LFUN_8c205040_aa,r1
    add	r10,r1
    mov.l	r4,@(12,r1)
    mov	#0,r2
    mov.l	r2,@(16,r1)
    mov.l	r2,@(8,r1)
    mov.w	.LFUN_8c205040_ac,r1
    mov.w	.LFUN_8c205040_ae,r6
    mov.l	.LFUN_8c205040_bc,r9
    mov	r10,r4
    add	r1,r4
    mov	#0,r5
    jsr	@r9
    nop
    mov.w	.LFUN_8c205040_b0,r1
    mov	r10,r8
    add	r1,r8
    mov.w	.LFUN_8c205040_b2,r6
    mov	r8,r4
    mov	#0,r5
    jsr	@r9
    nop
    mov.l	.LFUN_8c205040_c0,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	#1,r1
    mov.l	r1,@r10
    mov.l	.LFUN_8c205040_c4,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
.LFUN_8c205040_84:
    stc	sr,r1
    mov.w	.LFUN_8c205040_b4,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    mov	r10,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c205040_a8:
    .short	0x0d7c
.LFUN_8c205040_aa:
    .short	0x01fc
.LFUN_8c205040_ac:
    .short	0x0210
.LFUN_8c205040_ae:
    .short	0x0b68
.LFUN_8c205040_b0:
    .short	0x0104
.LFUN_8c205040_b2:
    .short	0x0100
.LFUN_8c205040_b4:
    .short	0xff0f
    nop
.LFUN_8c205040_b8:
    .long	_DAT_0c2a8938
.LFUN_8c205040_bc:
    .long	_memset
.LFUN_8c205040_c0:
    .long	_setjmp
.LFUN_8c205040_c4:
    .long	_DAT_0c2aa438
    .balign 32
    .size FUN_8c205040,.-FUN_8c205040
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fb3e0,"ax",@progbits
    .align 5
    .global FUN_0c1fb3e0
    .type FUN_0c1fb3e0,@function
FUN_0c1fb3e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-80,r15
    add	#-76,r15
    mov	r15,r14
    mov	r4,r9
    mov.w	.LFUN_0c1fb3e0_c8,r0
    mov.l	r5,@(r0,r14)
    mov	r6,r13
    mov	r7,r11
    mov.w	.LFUN_0c1fb3e0_c8,r6
    mov.l	.LFUN_0c1fb3e0_d8,r1
    mov	r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.w	.LFUN_0c1fb3e0_ca,r1
    add	r9,r1
    mov.l	@(16,r1),r2
    mov.l	@(12,r1),r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1fb3e0_3e
    mov	#-1,r0
    bra	.LFUN_0c1fb3e0_ae
    nop
.LFUN_0c1fb3e0_3e:
    mov	#0,r12
    mov.w	.LFUN_0c1fb3e0_cc,r1
    mov	r9,r10
    add	r1,r10
    mov.l	@(12,r10),r1
    tst	r1,r1
    bt	.LFUN_0c1fb3e0_58
    mov.w	.LFUN_0c1fb3e0_ce,r2
.LFUN_0c1fb3e0_4e:
    add	r2,r10
    add	#1,r12
    mov.l	@(12,r10),r1
    tst	r1,r1
    bf	.LFUN_0c1fb3e0_4e
.LFUN_0c1fb3e0_58:
    mov	#0,r2
    mov.l	r2,@(8,r10)
    shlr2	r11
    mov	#1,r1
    mov.l	r1,@(12,r10)
    mov.w	.LFUN_0c1fb3e0_d0,r0
    mov.l	@(r0,r9),r1
    mov.l	r1,@(20,r10)
    mov.l	r13,@r10
    mov.l	r11,@(4,r10)
    mov.w	.LFUN_0c1fb3e0_d2,r1
    add	r10,r1
    mov.l	r2,@(28,r1)
    mov.l	r2,@(16,r10)
    mov.l	r2,@(32,r1)
    mov	r10,r8
    add	#24,r8
    mov.w	.LFUN_0c1fb3e0_d4,r1
    mov	r9,r5
    add	r1,r5
    mov.l	.LFUN_0c1fb3e0_dc,r9
    mov	r8,r4
    mov	#31,r6
    jsr	@r9
    nop
    mov.l	.LFUN_0c1fb3e0_e0,r1
    mov	r14,r4
    jsr	@r1
    nop
    mov	r8,r4
    mov	r14,r5
    mov	#31,r6
    jsr	@r9
    nop
    mov	r11,r1
    shll2	r1
    add	#-4,r1
    add	r13,r1
    mov.l	r1,@(24,r10)
    mov.w	.LFUN_0c1fb3e0_c8,r0
    mov.l	@(r0,r14),r2
    mov.l	r2,@(32,r10)
    mov	r12,r0
.LFUN_0c1fb3e0_ae:
    add	#76,r14
    add	#80,r14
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
.LFUN_0c1fb3e0_c8:
    .short	0x0098
.LFUN_0c1fb3e0_ca:
    .short	0x01fc
.LFUN_0c1fb3e0_cc:
    .short	0x0210
.LFUN_0c1fb3e0_ce:
    .short	0x0124
.LFUN_0c1fb3e0_d0:
    .short	0x0204
.LFUN_0c1fb3e0_d2:
    .short	0x00fc
.LFUN_0c1fb3e0_d4:
    .short	0x0104
    nop
.LFUN_0c1fb3e0_d8:
    .long	_memset
.LFUN_0c1fb3e0_dc:
    .long	___movstr_i4_even
.LFUN_0c1fb3e0_e0:
    .long	_setjmp
    .balign 32
    .size FUN_0c1fb3e0,.-FUN_0c1fb3e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205260,"ax",@progbits
    .align 5
    .global FUN_8c205260
    .type FUN_8c205260,@function
FUN_8c205260:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c205260_44,r8
    mov	#0,r9
    mov.l	.LFUN_8c205260_48,r12
    mov.w	.LFUN_8c205260_42,r11
    mov	#1,r10
.LFUN_8c205260_1a:
    mov.l	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c205260_26
    mov	r8,r4
    jsr	@r12
    nop
.LFUN_8c205260_26:
    add	#1,r9
    add	r11,r8
    cmp/gt	r10,r9
    bf	.LFUN_8c205260_1a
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
.LFUN_8c205260_42:
    .short	0x0d7c
.LFUN_8c205260_44:
    .long	_DAT_0c2a8938
.LFUN_8c205260_48:
    .long	FUN_8c2052c0
    .balign 32
    .size FUN_8c205260,.-FUN_8c205260
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205340,"ax",@progbits
    .align 5
    .global FUN_8c205340
    .type FUN_8c205340,@function
FUN_8c205340:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c205340_28,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c205340_24,r0
    mov.l	@(r0,r1),r2
    mov	#3,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c205340_2c,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205340_24:
    .short	0x0d78
    nop
.LFUN_8c205340_28:
    .long	_DAT_0c2aa430
.LFUN_8c205340_2c:
    .long	FUN_8c2054a0
    .balign 32
    .size FUN_8c205340,.-FUN_8c205340
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2054a0,"ax",@progbits
    .align 5
    .global FUN_8c2054a0
    .type FUN_8c2054a0,@function
FUN_8c2054a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2054a0_54,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c2054a0_4e,r0
    mov.l	@(r0,r1),r2
    cmp/pz	r4
    bf	.LFUN_8c2054a0_1e
    mov.w	.LFUN_8c2054a0_50,r0
    mov.l	@(r0,r1),r1
    add	r4,r1
    bra	.LFUN_8c2054a0_20
    nop
.LFUN_8c2054a0_1e:
    mov.l	.LFUN_8c2054a0_58,r1
.LFUN_8c2054a0_20:
    mov.l	r1,@(20,r2)
    mov.l	.LFUN_8c2054a0_54,r8
    mov.l	@r8,r1
    mov.w	.LFUN_8c2054a0_4e,r0
    mov.l	@(r0,r1),r4
    mov.l	.LFUN_8c2054a0_5c,r1
    add	#24,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c2054a0_42
    mov.l	@r8,r4
    mov.l	.LFUN_8c2054a0_60,r1
    add	#4,r4
    mov	#1,r5
    jsr	@r1
    nop
.LFUN_8c2054a0_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2054a0_4e:
    .short	0x0d78
.LFUN_8c2054a0_50:
    .short	0x0204
    nop
.LFUN_8c2054a0_54:
    .long	_DAT_0c2aa430
.LFUN_8c2054a0_58:
    .long	0x7fffffff
.LFUN_8c2054a0_5c:
    .long	_setjmp
.LFUN_8c2054a0_60:
    .long	_longjmp
    .balign 32
    .size FUN_8c2054a0,.-FUN_8c2054a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205540,"ax",@progbits
    .align 5
    .global FUN_8c205540
    .type FUN_8c205540,@function
FUN_8c205540:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c205540_ec,r3
    mov.l	.LFUN_8c205540_f0,r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	r9,@r2
    mov.w	.LFUN_8c205540_de,r1
    mov	r9,r8
    add	r1,r8
    mov	#0,r10
    sts	fpscr,r11
    mov.l	.LFUN_8c205540_f4,r1
    lds	r1,fpscr
    mov.l	.LFUN_8c205540_f8,r1
    mov	r9,r4
    add	#4,r4
    jsr	@r1
    nop
    bra	.LFUN_8c205540_ae
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c205540_40:
    mov.w	.LFUN_8c205540_e0,r0
    mov.l	r8,@(r0,r9)
    mov.l	@(12,r8),r2
    mov	#3,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c205540_a8
    mova	.LFUN_8c205540_54,r0
    mov.b	@(r0,r2),r1
    braf	r1
    nop
.LFUN_8c205540_54:
    .long	0x044c2c54
    .long	0x6493d128
    .long	0x410b6583
    .long	0xa0210009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5285902f
    .long	0x3216019e
    .long	0xd11d890e
    .long	0x74186483
    .long	0x410be501
    .long	0xa0070009
    .long	0x00090009
    .long	0x00090009
    .long	0x1813e103
    .long	0x1818d117
.LFUN_8c205540_a8:
    add	#1,r10
    mov.w	.LFUN_8c205540_e4,r1
    add	r1,r8
.LFUN_8c205540_ae:
    mov.w	.LFUN_8c205540_e6,r0
    mov.l	@(r0,r9),r1
    cmp/ge	r1,r10
    bf	.LFUN_8c205540_40
    mov.w	.LFUN_8c205540_e8,r1
    mov	r9,r2
    add	r1,r2
    mov.l	@(8,r2),r1
    add	#1,r1
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_8c205540_f0,r2
    mov.l	.LFUN_8c205540_ec,r1
    mov.l	@r1,r1
    mov.l	r1,@r2
    lds	r11,fpscr
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c205540_de:
    .short	0x0210
.LFUN_8c205540_e0:
    .short	0x0d78
.LFUN_8c205540_e2:
    .short	0x0204
.LFUN_8c205540_e4:
    .short	0x0124
.LFUN_8c205540_e6:
    .short	0x0208
.LFUN_8c205540_e8:
    .short	0x01fc
    nop
.LFUN_8c205540_ec:
    .long	_DAT_0c2aa434
.LFUN_8c205540_f0:
    .long	_DAT_0c2aa430
.LFUN_8c205540_f4:
    .long	0x00040000
.LFUN_8c205540_f8:
    .long	_setjmp
.LFUN_8c205540_fc:
    .long	FUN_8c205220
.LFUN_8c205540_100:
    .long	_longjmp
.LFUN_8c205540_104:
    .long	FUN_8c205340
    .balign 32, 0
    .size FUN_8c205540,.-FUN_8c205540
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205ba0,"ax",@progbits
    .align 5
    .global FUN_8c205ba0
    .type FUN_8c205ba0,@function
FUN_8c205ba0:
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
    extu.w	r4,r4
    mov.l	r4,@r14
    mov.w	.LFUN_8c205ba0_1b2,r1
    mov	r4,r0
    cmp/eq	r1,r0
    bt	.LFUN_8c205ba0_4e
    cmp/gt	r1,r0
    bt	.LFUN_8c205ba0_40
    add	#-64,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c205ba0_4e
.LFUN_8c205ba0_2a:
    bra	.LFUN_8c205ba0_25e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c205ba0_40:
    mov.w	.LFUN_8c205ba0_1b4,r1
    mov.l	@r14,r0
    cmp/eq	r1,r0
    bt	.LFUN_8c205ba0_4e
    add	#64,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c205ba0_2a
.LFUN_8c205ba0_4e:
    mov.l	.LFUN_8c205ba0_1bc,r10
    mov.l	r5,@r10
    mov.l	.LFUN_8c205ba0_1c0,r1
    jsr	@r1
    nop
    mov.l	r0,@(4,r14)
    mov.l	.LFUN_8c205ba0_1c4,r12
    mov.l	.LFUN_8c205ba0_1c8,r4
    jsr	@r12
    nop
    mov.l	.LFUN_8c205ba0_1cc,r8
    mov.l	.LFUN_8c205ba0_1d0,r4
    mov	#10,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c205ba0_1d4,r4
    mov	#18,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c205ba0_1d8,r4
    mov	#26,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c205ba0_1dc,r4
    mov	#34,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c205ba0_1e0,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	#124,r1
    mov.l	.LFUN_8c205ba0_1e4,r9
    mov.l	@(44,r1),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_1e8,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	#124,r1
    mov.l	@(48,r1),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_1ec,r4
    mov	#45,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	@r10,r1
    mov.w	.LFUN_8c205ba0_1b6,r11
    mov	r1,r2
    add	r11,r2
    mov.l	@(52,r2),r13
    mov.l	@(4,r1),r1
    mov.l	r1,@(52,r2)
    mov.l	.LFUN_8c205ba0_1f0,r4
    mov	#53,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	r13,@(52,r1)
    mov.l	.LFUN_8c205ba0_1f4,r4
    mov	#2,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c205ba0_1f8,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	@(52,r1),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_1fc,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	@(56,r1),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_200,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	@(60,r1),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_204,r4
    jsr	@r12
    nop
    mov.l	@r10,r0
    mov.w	.LFUN_8c205ba0_1b8,r8
    mov.l	@(r0,r8),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_208,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    mov.l	@r1,r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_20c,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r8,r1
    mov.l	@(4,r1),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_210,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r8,r1
    mov.l	@(8,r1),r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c205ba0_214,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r8,r1
    mov.l	@(12,r1),r4
    jsr	@r9
    nop
    mov	#0,r9
    mov	r12,r10
    mov.l	.LFUN_8c205ba0_218,r12
    mov.l	.LFUN_8c205ba0_1e4,r11
.LFUN_8c205ba0_166:
    mov	#3,r1
    and	r9,r1
    tst	r1,r1
    bf	.LFUN_8c205ba0_174
    mov.l	.LFUN_8c205ba0_21c,r4
    jsr	@r10
    nop
.LFUN_8c205ba0_174:
    mov	r9,r0
    shll2	r0
    mov.l	@(r0,r12),r8
    mov	r8,r4
    jsr	@r11
    nop
    mov.l	.LFUN_8c205ba0_220,r4
    jsr	@r10
    nop
    mov.l	@r8,r4
    jsr	@r11
    nop
    mov.l	.LFUN_8c205ba0_224,r4
    jsr	@r10
    nop
    add	#1,r9
    mov	#68,r1
    cmp/gt	r1,r9
    bf	.LFUN_8c205ba0_166
    mov.l	.LFUN_8c205ba0_1c4,r8
    mov.l	.LFUN_8c205ba0_21c,r4
    jsr	@r8
    nop
    mov.l	@(4,r14),r1
    tst	r1,r1
    bf	.LFUN_8c205ba0_240
    mov.l	.LFUN_8c205ba0_228,r4
    jsr	@r8
    nop
    bra	.LFUN_8c205ba0_248
    nop
.LFUN_8c205ba0_1b2:
    .short	0x0340
.LFUN_8c205ba0_1b4:
    .short	0x0380
.LFUN_8c205ba0_1b6:
    .short	0x00bc
.LFUN_8c205ba0_1b8:
    .short	0x00fc
    nop
.LFUN_8c205ba0_1bc:
    .long	_DAT_0c2aa450
.LFUN_8c205ba0_1c0:
    .long	FUN_8c205ec0
.LFUN_8c205ba0_1c4:
    .long	FUN_0c1fd040
.LFUN_8c205ba0_1c8:
    .long	_DAT_0c2306d0
.LFUN_8c205ba0_1cc:
    .long	FUN_8c205e40
.LFUN_8c205ba0_1d0:
    .long	_DAT_0c2306f4
.LFUN_8c205ba0_1d4:
    .long	_DAT_0c230700
.LFUN_8c205ba0_1d8:
    .long	_DAT_0c23070c
.LFUN_8c205ba0_1dc:
    .long	_DAT_0c230718
.LFUN_8c205ba0_1e0:
    .long	_DAT_0c230718+12
.LFUN_8c205ba0_1e4:
    .long	FUN_8c206220
.LFUN_8c205ba0_1e8:
    .long	_DAT_0c230718+20
.LFUN_8c205ba0_1ec:
    .long	_DAT_0c230718+32
.LFUN_8c205ba0_1f0:
    .long	_DAT_0c230718+48
.LFUN_8c205ba0_1f4:
    .long	_DAT_0c230718+60
.LFUN_8c205ba0_1f8:
    .long	_DAT_0c230718+76
.LFUN_8c205ba0_1fc:
    .long	_DAT_0c230718+84
.LFUN_8c205ba0_200:
    .long	_DAT_0c230718+92
.LFUN_8c205ba0_204:
    .long	_DAT_0c230718+100
.LFUN_8c205ba0_208:
    .long	_DAT_0c230718+108
.LFUN_8c205ba0_20c:
    .long	_DAT_0c230718+116
.LFUN_8c205ba0_210:
    .long	_DAT_0c230718+124
.LFUN_8c205ba0_214:
    .long	_DAT_0c230718+132
.LFUN_8c205ba0_218:
    .long	_sygIntAdrChk_adress
.LFUN_8c205ba0_21c:
    .long	_DAT_0c2307a4
.LFUN_8c205ba0_220:
    .long	_DAT_0c2307a4+4
.LFUN_8c205ba0_224:
    .long	_DAT_0c2307ac
.LFUN_8c205ba0_228:
    .long	_DAT_0c2307ac+4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c205ba0_240:
    mov.l	.LFUN_8c205ba0_278,r1
    mov.l	.LFUN_8c205ba0_27c,r4
    jsr	@r1
    nop
.LFUN_8c205ba0_248:
    mov.l	.LFUN_8c205ba0_280,r8
.LFUN_8c205ba0_24a:
    jsr	@r8
    nop
    cmp/eq	#13,r0
    bf	.LFUN_8c205ba0_24a
    mov.l	.LFUN_8c205ba0_284,r1
    mov.l	@r14,r2
    mov.l	r2,@r1
    mov.l	.LFUN_8c205ba0_288,r1
    jsr	@r1
    nop
.LFUN_8c205ba0_25e:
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
    nop
.LFUN_8c205ba0_278:
    .long	FUN_0c1fd040
.LFUN_8c205ba0_27c:
    .long	_DAT_0c2307ac+80
.LFUN_8c205ba0_280:
    .long	FUN_8c2060e0
.LFUN_8c205ba0_284:
    .long	0xff000024
.LFUN_8c205ba0_288:
    .long	FUN_8c206160
    .balign 32
    .size FUN_8c205ba0,.-FUN_8c205ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205e40,"ax",@progbits
    .align 5
    .global FUN_8c205e40
    .type FUN_8c205e40,@function
FUN_8c205e40:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r10
    mov	r6,r9
    mov.l	.LFUN_8c205e40_64,r1
    jsr	@r1
    nop
    mov	r10,r8
    mov	r8,r1
    add	r9,r1
    cmp/ge	r1,r8
    bt	.LFUN_8c205e40_46
    mov.l	.LFUN_8c205e40_68,r13
    mov.l	.LFUN_8c205e40_6c,r12
    mov.l	.LFUN_8c205e40_64,r11
    add	r10,r9
.LFUN_8c205e40_2e:
    mov.l	@r13,r1
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r1),r4
    jsr	@r12
    nop
    mov.l	.LFUN_8c205e40_70,r4
    jsr	@r11
    nop
    add	#1,r8
    cmp/ge	r9,r8
    bf	.LFUN_8c205e40_2e
.LFUN_8c205e40_46:
    mov.l	.LFUN_8c205e40_64,r1
    mov.l	.LFUN_8c205e40_74,r4
    jsr	@r1
    nop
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
.LFUN_8c205e40_64:
    .long	FUN_0c1fd040
.LFUN_8c205e40_68:
    .long	_DAT_0c2aa450
.LFUN_8c205e40_6c:
    .long	FUN_8c206220
.LFUN_8c205e40_70:
    .long	_DAT_0c2307ac
.LFUN_8c205e40_74:
    .long	_DAT_0c2307a4
    .balign 32, 0
    .size FUN_8c205e40,.-FUN_8c205e40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205ec0,"ax",@progbits
    .align 5
    .global FUN_8c205ec0
    .type FUN_8c205ec0,@function
FUN_8c205ec0:
    mov.l	r14,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	.LFUN_8c205ec0_128,r1
    mov.b	@r1,r0
    and	#254,r0
    mov.b	r0,@r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	r1,@r14
    mov	#0,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c205ec0_12c,r2
    bra	.LFUN_8c205ec0_26
    nop
    nop
.LFUN_8c205ec0_20:
    mov.l	@r14,r1
    add	#1,r1
    mov.l	r1,@r14
.LFUN_8c205ec0_26:
    mov.l	@r14,r1
    cmp/gt	r2,r1
    bf	.LFUN_8c205ec0_20
    mov.l	.LFUN_8c205ec0_130,r1
    mov.l	@r1,r1
    add	#28,r1
    mov.b	@r1,r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c205ec0_42
    mov.l	.LFUN_8c205ec0_134,r2
    mov	#0,r1
    bra	.LFUN_8c205ec0_46
    nop
.LFUN_8c205ec0_42:
    mov.l	.LFUN_8c205ec0_134,r2
    mov	#1,r1
.LFUN_8c205ec0_46:
    mov.l	r1,@r2
    mov.l	.LFUN_8c205ec0_134,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c205ec0_c0
    mov.l	.LFUN_8c205ec0_138,r3
    mov.l	.LFUN_8c205ec0_13c,r1
    mov.l	r1,@r3
    add	#8,r1
    mov	#0,r7
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#24,r1
    mov	#6,r2
    mov.w	r2,@r1
    mov.l	@r3,r1
    add	#8,r1
    mov.w	r7,@r1
    mov.l	@r3,r1
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#4,r1
    mov	#40,r2
    mov.b	r2,@r1
    mov	#0,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c205ec0_140,r2
    bra	.LFUN_8c205ec0_86
    nop
.LFUN_8c205ec0_80:
    mov.l	@r14,r1
    add	#1,r1
    mov.l	r1,@r14
.LFUN_8c205ec0_86:
    mov.l	@r14,r1
    cmp/gt	r2,r1
    bf	.LFUN_8c205ec0_80
    mov.l	.LFUN_8c205ec0_138,r3
    mov.l	@r3,r1
    add	#24,r1
    mov.w	.LFUN_8c205ec0_124,r2
    mov.w	r2,@r1
    mov.l	@r3,r1
    add	#8,r1
    mov	#48,r2
    mov.w	r2,@r1
    bra	.LFUN_8c205ec0_116
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c205ec0_c0:
    mov.l	.LFUN_8c205ec0_130,r3
    mov.l	.LFUN_8c205ec0_144,r1
    mov.l	r1,@r3
    add	#8,r1
    mov	#0,r2
    mov.b	r2,@r1
    mov.l	@r3,r1
    add	#8,r1
    mov.b	r2,@r1
    mov.l	@r3,r1
    mov.b	r2,@r1
    mov.l	@r3,r1
    add	#4,r1
    mov	#40,r2
    mov.b	r2,@r1
    mov	#0,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c205ec0_140,r2
    bra	.LFUN_8c205ec0_106
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c205ec0_100:
    mov.l	@r14,r1
    add	#1,r1
    mov.l	r1,@r14
.LFUN_8c205ec0_106:
    mov.l	@r14,r1
    cmp/gt	r2,r1
    bf	.LFUN_8c205ec0_100
    mov.l	.LFUN_8c205ec0_130,r1
    mov.l	@r1,r1
    add	#8,r1
    mov	#48,r2
    mov.b	r2,@r1
.LFUN_8c205ec0_116:
    mov.l	.LFUN_8c205ec0_134,r1
    mov.l	@r1,r0
    add	#4,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205ec0_124:
    .short	0x0308
    nop
.LFUN_8c205ec0_128:
    .long	0xffc00004
.LFUN_8c205ec0_12c:
    .long	0x0004ffff
.LFUN_8c205ec0_130:
    .long	_DAT_0c2aa454
.LFUN_8c205ec0_134:
    .long	_DAT_0c2aa45c
.LFUN_8c205ec0_138:
    .long	_DAT_0c2aa458
.LFUN_8c205ec0_13c:
    .long	0xffe80000
.LFUN_8c205ec0_140:
    .long	0x0007ffff
.LFUN_8c205ec0_144:
    .long	0xffe00000
    .balign 32
    .size FUN_8c205ec0,.-FUN_8c205ec0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c206020,"ax",@progbits
    .align 5
    .global FUN_8c206020
    .type FUN_8c206020,@function
FUN_8c206020:
    mov.l	r14,@-r15
    mov	r15,r14
    exts.b	r4,r4
    mov.l	.LFUN_8c206020_98,r1
    mov.l	@r1,r0
    tst	r0,r0
    bt	.LFUN_8c206020_20
    cmp/eq	#1,r0
    bt	.LFUN_8c206020_60
    bra	.LFUN_8c206020_8e
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c206020_20:
    mov.l	.LFUN_8c206020_9c,r1
    mov.l	@r1,r1
    add	#16,r1
.LFUN_8c206020_26:
    mov.w	@r1,r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c206020_26
    mov.l	.LFUN_8c206020_9c,r7
    mov.l	@r7,r1
    add	#12,r1
    mov.b	r4,@r1
    mov.l	@r7,r2
    add	#16,r2
    mov.w	@r2,r1
    mov.l	.LFUN_8c206020_a0,r3
    and	r3,r1
    mov.w	r1,@r2
    mov.l	@r7,r2
    add	#16,r2
    mov.w	@r2,r1
    add	#-32,r3
    and	r3,r1
    mov.w	r1,@r2
    mov	r7,r1
    mov.l	@r1,r1
    add	#16,r1
.LFUN_8c206020_54:
    mov.w	@r1,r0
    and	#64,r0
    tst	r0,r0
    bt	.LFUN_8c206020_54
    bra	.LFUN_8c206020_8e
    nop
.LFUN_8c206020_60:
    mov.l	.LFUN_8c206020_a4,r1
    mov.l	@r1,r1
    mov	r1,r2
    add	#16,r2
.LFUN_8c206020_68:
    mov.b	@r2,r1
    cmp/pz	r1
    bt	.LFUN_8c206020_68
    mov.l	.LFUN_8c206020_a4,r2
    mov.l	@r2,r1
    add	#12,r1
    mov.b	r4,@r1
    mov.l	@r2,r1
    add	#16,r1
    mov.b	@r1,r0
    and	#127,r0
    mov.b	r0,@r1
    mov	r2,r1
    mov.l	@r1,r1
    add	#16,r1
.LFUN_8c206020_86:
    mov.b	@r1,r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c206020_86
.LFUN_8c206020_8e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c206020_98:
    .long	_DAT_0c2aa45c
.LFUN_8c206020_9c:
    .long	_DAT_0c2aa458
.LFUN_8c206020_a0:
    .long	0x0000ffdf
.LFUN_8c206020_a4:
    .long	_DAT_0c2aa454
    .balign 32
    .size FUN_8c206020,.-FUN_8c206020
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2060e0,"ax",@progbits
    .align 5
    .global FUN_8c2060e0
    .type FUN_8c2060e0,@function
FUN_8c2060e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2060e0_5c,r1
    mov.l	@r1,r0
    tst	r0,r0
    bt	.LFUN_8c2060e0_20
    cmp/eq	#1,r0
    bt	.LFUN_8c2060e0_40
    bra	.LFUN_8c2060e0_50
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2060e0_20:
    mov.l	.LFUN_8c2060e0_60,r1
    mov.l	@r1,r1
    mov	r1,r2
    add	#28,r2
.LFUN_8c2060e0_28:
    mov.w	@r2,r1
    extu.b	r1,r1
    tst	r1,r1
    bt	.LFUN_8c2060e0_28
    mov.l	.LFUN_8c2060e0_60,r1
    mov.l	@r1,r1
    add	#20,r1
    mov.b	@r1,r1
    exts.b	r1,r2
    bra	.LFUN_8c2060e0_50
    nop
    nop
.LFUN_8c2060e0_40:
    mov.l	.LFUN_8c2060e0_64,r1
    mov.l	@r1,r1
    add	#28,r1
    mov.b	@r1,r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c2060e0_50
    mov	#13,r2
.LFUN_8c2060e0_50:
    mov	r2,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2060e0_5c:
    .long	_DAT_0c2aa45c
.LFUN_8c2060e0_60:
    .long	_DAT_0c2aa458
.LFUN_8c2060e0_64:
    .long	_DAT_0c2aa454
    .balign 32
    .size FUN_8c2060e0,.-FUN_8c2060e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c206160,"ax",@progbits
    .align 5
    .global FUN_8c206160
    .type FUN_8c206160,@function
FUN_8c206160:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c206160_58,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c206160_48
    mov.l	.LFUN_8c206160_5c,r3
    mov.l	@r3,r1
    add	#8,r1
    mov	#0,r7
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#24,r1
    mov	#6,r2
    mov.w	r2,@r1
    mov.l	@r3,r1
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#4,r1
    mov	#-1,r2
    mov.b	r2,@r1
    mov.l	@r3,r1
    add	#8,r1
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#16,r1
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#24,r1
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#32,r1
    mov.w	r7,@r1
    mov.l	@r3,r1
    add	#36,r1
    mov.w	r7,@r1
.LFUN_8c206160_48:
    mov.l	.LFUN_8c206160_60,r1
    mov.b	@r1,r0
    or	#1,r0
    mov.b	r0,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c206160_58:
    .long	_DAT_0c2aa45c
.LFUN_8c206160_5c:
    .long	_DAT_0c2aa458
.LFUN_8c206160_60:
    .long	0xffc00004
    .balign 32
    .size FUN_8c206160,.-FUN_8c206160
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fd040,"ax",@progbits
    .align 5
    .global FUN_0c1fd040
    .type FUN_0c1fd040,@function
FUN_0c1fd040:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_0c1fd040_20
    mov.l	.LFUN_0c1fd040_30,r9
.LFUN_0c1fd040_14:
    mov.b	@r8+,r4
    jsr	@r9
    nop
    mov.b	@r8,r1
    tst	r1,r1
    bf	.LFUN_0c1fd040_14
.LFUN_0c1fd040_20:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1fd040_30:
    .long	FUN_8c206020
    .balign 32
    .size FUN_0c1fd040,.-FUN_0c1fd040
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c206900,"ax",@progbits
    .align 5
    .global FUN_8c206900
    .type FUN_8c206900,@function
FUN_8c206900:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov.l	.LFUN_8c206900_14,r1
    mov.l	r0,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c206900_14:
    .long	_DAT_0c303b0c
    .balign 32
    .size FUN_8c206900,.-FUN_8c206900
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c206f00,"ax",@progbits
    .align 5
    .global FUN_8c206f00
    .type FUN_8c206f00,@function
FUN_8c206f00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c206f00_14,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c206f00_14:
    .long	_DAT_0c25a8d0
    .balign 32
    .size FUN_8c206f00,.-FUN_8c206f00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fdb20,"ax",@progbits
    .align 5
    .global FUN_0c1fdb20
    .type FUN_0c1fdb20,@function
FUN_0c1fdb20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c1fdb20,.-FUN_0c1fdb20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ff020,"ax",@progbits
    .align 5
    .global FUN_0c1ff020
    .type FUN_0c1ff020,@function
FUN_0c1ff020:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c1ff020,.-FUN_0c1ff020
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203c20,"ax",@progbits
    .align 5
    .global FUN_0c203c20
    .type FUN_0c203c20,@function
FUN_0c203c20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203c20,.-FUN_0c203c20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203c40,"ax",@progbits
    .align 5
    .global FUN_0c203c40
    .type FUN_0c203c40,@function
FUN_0c203c40:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203c40,.-FUN_0c203c40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203c60,"ax",@progbits
    .align 5
    .global FUN_0c203c60
    .type FUN_0c203c60,@function
FUN_0c203c60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203c60,.-FUN_0c203c60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203c80,"ax",@progbits
    .align 5
    .global FUN_0c203c80
    .type FUN_0c203c80,@function
FUN_0c203c80:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203c80,.-FUN_0c203c80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203ca0,"ax",@progbits
    .align 5
    .global FUN_0c203ca0
    .type FUN_0c203ca0,@function
FUN_0c203ca0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203ca0,.-FUN_0c203ca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203cc0,"ax",@progbits
    .align 5
    .global FUN_0c203cc0
    .type FUN_0c203cc0,@function
FUN_0c203cc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203cc0,.-FUN_0c203cc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203ce0,"ax",@progbits
    .align 5
    .global FUN_0c203ce0
    .type FUN_0c203ce0,@function
FUN_0c203ce0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203ce0,.-FUN_0c203ce0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c203d00,"ax",@progbits
    .align 5
    .global FUN_0c203d00
    .type FUN_0c203d00,@function
FUN_0c203d00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c203d00,.-FUN_0c203d00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c20b020,"ax",@progbits
    .align 5
    .global FUN_0c20b020
    .type FUN_0c20b020,@function
FUN_0c20b020:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c20b020,.-FUN_0c20b020
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c20bbe0,"ax",@progbits
    .align 5
    .global FUN_0c20bbe0
    .type FUN_0c20bbe0,@function
FUN_0c20bbe0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c20bbe0,.-FUN_0c20bbe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c20d720,"ax",@progbits
    .align 5
    .global FUN_0c20d720
    .type FUN_0c20d720,@function
FUN_0c20d720:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c20d720,.-FUN_0c20d720
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c2100c0,"ax",@progbits
    .align 5
    .global FUN_0c2100c0
    .type FUN_0c2100c0,@function
FUN_0c2100c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c2100c0,.-FUN_0c2100c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c2100e0,"ax",@progbits
    .align 5
    .global FUN_0c2100e0
    .type FUN_0c2100e0,@function
FUN_0c2100e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_0c2100e0,.-FUN_0c2100e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c206f40,"ax",@progbits
    .align 5
    .global FUN_8c206f40
    .type FUN_8c206f40,@function
FUN_8c206f40:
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
    mov	r5,r10
    mov.l	.LFUN_8c206f40_22c,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r11
    mov.l	.LFUN_8c206f40_230,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c206f40_234,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c206f40_3e
    mov.l	@r0,r0
    and	#2,r0
    tst	r0,r0
    bf	.LFUN_8c206f40_42
.LFUN_8c206f40_3e:
    bra	.LFUN_8c206f40_200
    nop
.LFUN_8c206f40_42:
    mov.l	.LFUN_8c206f40_238,r1
    mov	r11,r4
    jsr	@r1
    nop
.LFUN_8c206f40_4a:
    mov.l	.LFUN_8c206f40_230,r13
    mov.l	.LFUN_8c206f40_23c,r12
    mov.l	.LFUN_8c206f40_240,r9
    bra	.LFUN_8c206f40_64
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c206f40_60:
    jsr	@r9
    nop
.LFUN_8c206f40_64:
    mov	r11,r4
    jsr	@r13
    nop
    mov	r11,r4
    mov	#2,r5
    mov	#0,r6
    jsr	@r12
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_8c206f40_60
    mov.l	.LFUN_8c206f40_244,r12
    mov.l	.LFUN_8c206f40_240,r9
    bra	.LFUN_8c206f40_a4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c206f40_a0:
    jsr	@r9
    nop
.LFUN_8c206f40_a4:
    mov	r11,r4
    mov	r8,r5
    jsr	@r12
    nop
    tst	r0,r0
    bt	.LFUN_8c206f40_a0
    mov.l	.LFUN_8c206f40_230,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c206f40_248,r1
    mov	r11,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c206f40_e0
    mov.l	.LFUN_8c206f40_240,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c206f40_220,r0
    bra	.LFUN_8c206f40_208
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c206f40_e0:
    mov.l	@(8,r8),r1
    mov	r1,r9
    add	#8,r9
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    cmp/eq	#8,r0
    bt	.LFUN_8c206f40_100
    mov.w	.LFUN_8c206f40_222,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c206f40_4a
    bra	.LFUN_8c206f40_206
    nop
    nop
    nop
.LFUN_8c206f40_100:
    mov.l	.LFUN_8c206f40_24c,r8
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	r0,@r10
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#2,r5
    jsr	@r1
    nop
    mov.l	r0,@(4,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#4,r5
    jsr	@r1
    nop
    mov.l	r0,@(8,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#6,r5
    jsr	@r1
    nop
    mov.l	r0,@(12,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#8,r5
    jsr	@r1
    nop
    mov.l	r0,@(16,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#10,r5
    jsr	@r1
    nop
    mov.l	r0,@(20,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#12,r5
    jsr	@r1
    nop
    mov.l	r0,@(24,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#16,r5
    jsr	@r1
    nop
    mov.l	r0,@(28,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#18,r5
    jsr	@r1
    nop
    mov.l	r0,@(32,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#20,r5
    jsr	@r1
    nop
    mov.l	r0,@(52,r10)
    mov.w	.LFUN_8c206f40_224,r1
    mov.l	r1,@(56,r10)
    mov	r9,r1
    add	#14,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	r1,@(36,r10)
    mov	r9,r1
    add	#15,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	r1,@(40,r10)
    mov.w	.LFUN_8c206f40_226,r1
    mov.l	r1,@(44,r10)
    mov.l	.LFUN_8c206f40_234,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c206f40_250,r1
    mov	r14,r4
    mov	r0,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_8c206f40_200
    mov	r14,r1
    add	#6,r1
    mov.w	@r1,r5
    extu.w	r5,r5
    mov.l	r5,@(60,r10)
    mov	r10,r3
    add	#64,r3
    add	#-2,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    mov.l	r1,@(0,r3)
    mov.w	.LFUN_8c206f40_228,r4
    mov.l	.LFUN_8c206f40_254,r7
    jsr	@r7
    nop
    sts	fpul,r6
    mov.l	r6,@(4,r3)
    mov	r1,r5
    jsr	@r7
    nop
    sts	fpul,r1
    mov.l	r1,@(8,r3)
    mov	#0,r0
    bra	.LFUN_8c206f40_208
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c206f40_200:
    mov.l	.LFUN_8c206f40_240,r1
    jsr	@r1
    nop
.LFUN_8c206f40_206:
    mov.w	.LFUN_8c206f40_22a,r0
.LFUN_8c206f40_208:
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
.LFUN_8c206f40_220:
    .short	0xff30
.LFUN_8c206f40_222:
    .short	0x00fc
.LFUN_8c206f40_224:
    .short	0x0080
.LFUN_8c206f40_226:
    .short	0x01ff
.LFUN_8c206f40_228:
    .short	0x0200
.LFUN_8c206f40_22a:
    .short	0xff01
.LFUN_8c206f40_22c:
    .long	_DAT_0c2308d4
.LFUN_8c206f40_230:
    .long	_kdGetDevice
.LFUN_8c206f40_234:
    .long	_kdGetPortStatus
.LFUN_8c206f40_238:
    .long	FUN_8c1eeb00
.LFUN_8c206f40_23c:
    .long	_kdSetBlockWrite+40
.LFUN_8c206f40_240:
    .long	FUN_0c1f3d60_gamejam
.LFUN_8c206f40_244:
    .long	_kdGetStatus+50
.LFUN_8c206f40_248:
    .long	_kdDevGetLCDInfo+82
.LFUN_8c206f40_24c:
    .long	_DAT_0c303a84
.LFUN_8c206f40_250:
    .long	_kdSetDriverMode+42
.LFUN_8c206f40_254:
    .long	___sdivsi3_i4
    .balign 32
    .size FUN_8c206f40,.-FUN_8c206f40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2076c0,"ax",@progbits
    .align 5
    .global FUN_8c2076c0
    .type FUN_8c2076c0,@function
FUN_8c2076c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2076c0_48,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r8
    mov.l	.LFUN_8c2076c0_4c,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c2076c0_50,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov.b	@r9,r1
    tst	r1,r1
    bt	.LFUN_8c2076c0_38
    mov.l	@r0,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c2076c0_38
    mov	#1,r0
    bra	.LFUN_8c2076c0_3a
    nop
.LFUN_8c2076c0_38:
    mov	#0,r0
.LFUN_8c2076c0_3a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2076c0_48:
    .long	_DAT_0c2308d4
.LFUN_8c2076c0_4c:
    .long	_kdGetDevice
.LFUN_8c2076c0_50:
    .long	_kdGetPortStatus
    .balign 32
    .size FUN_8c2076c0,.-FUN_8c2076c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fd780,"ax",@progbits
    .align 5
    .global FUN_0c1fd780
    .type FUN_0c1fd780,@function
FUN_0c1fd780:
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
    mov	r5,r12
    mov.l	.LFUN_0c1fd780_e0,r1
    mov.l	@r1,r10
    mov.w	.LFUN_0c1fd780_d8,r13
    mov.w	.LFUN_0c1fd780_da,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1fd780_e4,r1
    mov	r2,r9
    add	r1,r9
.LFUN_0c1fd780_28:
    mov	r11,r4
    mov	r12,r5
    mov.l	.LFUN_0c1fd780_e8,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_0c1fd780_52
    cmp/eq	r13,r8
    bt	.LFUN_0c1fd780_a0
    mov.l	@(52,r9),r1
    add	#1,r1
    mov.l	r1,@(52,r9)
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bf	.LFUN_0c1fd780_28
    mov.l	.LFUN_0c1fd780_e0,r1
    mov.l	@r1,r0
    cmp/eq	#-1,r0
    bt	.LFUN_0c1fd780_28
.LFUN_0c1fd780_52:
    mov.w	.LFUN_0c1fd780_da,r1
    mul.l	r1,r11
    sts	macl,r3
    mov.l	.LFUN_0c1fd780_e4,r1
    add	r1,r3
    mov.w	.LFUN_0c1fd780_dc,r1
    mul.l	r1,r11
    sts	macl,r1
    mov.l	.LFUN_0c1fd780_ec,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.LFUN_0c1fd780_f0,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.w	.LFUN_0c1fd780_de,r1
    cmp/eq	r1,r8
    bt	.LFUN_0c1fd780_a0
    tst	r8,r8
    bf	.LFUN_0c1fd780_c0
    mov	#0,r0
    bra	.LFUN_0c1fd780_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd780_a0:
    mov.w	.LFUN_0c1fd780_de,r0
    bra	.LFUN_0c1fd780_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd780_c0:
    mov.l	.LFUN_0c1fd780_f4,r0
.LFUN_0c1fd780_c2:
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
.LFUN_0c1fd780_d8:
    .short	0xff30
.LFUN_0c1fd780_da:
    .short	0x0148
.LFUN_0c1fd780_dc:
    .short	0x0080
.LFUN_0c1fd780_de:
    .short	0xff01
.LFUN_0c1fd780_e0:
    .long	_DAT_0c303b0c
.LFUN_0c1fd780_e4:
    .long	_DAT_0c303044
.LFUN_0c1fd780_e8:
    .long	FUN_8c206f40
.LFUN_0c1fd780_ec:
    .long	_DAT_0c2fcc10
.LFUN_0c1fd780_f0:
    .long	FUN_0c1f39e0
.LFUN_0c1fd780_f4:
    .long	0xffff0000
    .balign 32
    .size FUN_0c1fd780,.-FUN_0c1fd780
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fd880,"ax",@progbits
    .align 5
    .global FUN_0c1fd880
    .type FUN_0c1fd880,@function
FUN_0c1fd880:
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
    mov	r5,r13
    mov	r6,r12
    mov.l	.LFUN_0c1fd880_e0,r1
    mov.l	@r1,r9
    mov.w	.LFUN_0c1fd880_d8,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1fd880_e4,r1
    mov	r2,r10
    add	r1,r10
.LFUN_0c1fd880_28:
    mov	r11,r4
    mov	r13,r5
    mov	r12,r6
    mov.l	.LFUN_0c1fd880_e8,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_0c1fd880_56
    mov.w	.LFUN_0c1fd880_da,r0
    cmp/eq	r0,r8
    bt	.LFUN_0c1fd880_a0
    mov.l	@(52,r10),r1
    add	#1,r1
    mov.l	r1,@(52,r10)
    add	#-1,r9
    mov	r9,r0
    cmp/eq	#-1,r0
    bf	.LFUN_0c1fd880_28
    mov.l	.LFUN_0c1fd880_e0,r1
    mov.l	@r1,r0
    cmp/eq	#-1,r0
    bt	.LFUN_0c1fd880_28
.LFUN_0c1fd880_56:
    mov.w	.LFUN_0c1fd880_d8,r1
    mul.l	r1,r11
    sts	macl,r3
    mov.l	.LFUN_0c1fd880_e4,r1
    add	r1,r3
    mov.w	.LFUN_0c1fd880_dc,r1
    mul.l	r1,r11
    sts	macl,r1
    mov.l	.LFUN_0c1fd880_ec,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.LFUN_0c1fd880_f0,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.w	.LFUN_0c1fd880_de,r1
    cmp/eq	r1,r8
    bt	.LFUN_0c1fd880_a0
    tst	r8,r8
    bf	.LFUN_0c1fd880_c0
    mov	#0,r0
    bra	.LFUN_0c1fd880_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd880_a0:
    mov.w	.LFUN_0c1fd880_de,r0
    bra	.LFUN_0c1fd880_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd880_c0:
    mov.l	.LFUN_0c1fd880_f4,r0
.LFUN_0c1fd880_c2:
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
.LFUN_0c1fd880_d8:
    .short	0x0148
.LFUN_0c1fd880_da:
    .short	0xff30
.LFUN_0c1fd880_dc:
    .short	0x0080
.LFUN_0c1fd880_de:
    .short	0xff01
.LFUN_0c1fd880_e0:
    .long	_DAT_0c303b0c
.LFUN_0c1fd880_e4:
    .long	_DAT_0c303044
.LFUN_0c1fd880_e8:
    .long	FUN_0c1fdda0
.LFUN_0c1fd880_ec:
    .long	_DAT_0c2fcc10
.LFUN_0c1fd880_f0:
    .long	FUN_0c1f39e0
.LFUN_0c1fd880_f4:
    .long	0xffff0000
    .balign 32
    .size FUN_0c1fd880,.-FUN_0c1fd880
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fd980,"ax",@progbits
    .align 2
    .global FUN_0c1fd980
    .type FUN_0c1fd980,@function
FUN_0c1fd980:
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
    mov	r5,r13
    mov	r6,r12
    mov.l	.LFUN_0c1fd980_124,r1
    mov.l	@r1,r9
    mov.w	.LFUN_0c1fd980_118,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1fd980_128,r1
    mov	r2,r10
    add	r1,r10
.LFUN_0c1fd980_28:
    mov	r11,r4
    mov	r13,r5
    mov	r12,r6
    mov.l	.LFUN_0c1fd980_12c,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_0c1fd980_56
    mov.w	.LFUN_0c1fd980_11a,r0
    cmp/eq	r0,r8
    bt	.LFUN_0c1fd980_e0
    mov.l	@(52,r10),r1
    add	#1,r1
    mov.l	r1,@(52,r10)
    add	#-1,r9
    mov	r9,r0
    cmp/eq	#-1,r0
    bf	.LFUN_0c1fd980_28
    mov.l	.LFUN_0c1fd980_124,r1
    mov.l	@r1,r0
    cmp/eq	#-1,r0
    bt	.LFUN_0c1fd980_28
.LFUN_0c1fd980_56:
    mov.w	.LFUN_0c1fd980_118,r1
    mul.l	r1,r11
    sts	macl,r3
    mov.l	.LFUN_0c1fd980_128,r1
    add	r1,r3
    mov.w	.LFUN_0c1fd980_11c,r1
    mul.l	r1,r11
    sts	macl,r1
    mov.l	.LFUN_0c1fd980_130,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.LFUN_0c1fd980_134,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.w	.LFUN_0c1fd980_11e,r1
    cmp/eq	r1,r8
    bt	.LFUN_0c1fd980_c0
    cmp/gt	r1,r8
    bt	.LFUN_0c1fd980_a0
    add	#-63,r1
    cmp/eq	r1,r8
    bt	.LFUN_0c1fd980_e0
    bra	.LFUN_0c1fd980_100
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd980_a0:
    tst	r8,r8
    bf	.LFUN_0c1fd980_100
    mov	#0,r0
    bra	.LFUN_0c1fd980_102
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd980_c0:
    mov.w	.LFUN_0c1fd980_11e,r0
    bra	.LFUN_0c1fd980_102
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd980_e0:
    mov.w	.LFUN_0c1fd980_120,r0
    bra	.LFUN_0c1fd980_102
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1fd980_100:
    mov.l	.LFUN_0c1fd980_138,r0
.LFUN_0c1fd980_102:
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
.LFUN_0c1fd980_118:
    .short	0x0148
.LFUN_0c1fd980_11a:
    .short	0xff30
.LFUN_0c1fd980_11c:
    .short	0x0080
.LFUN_0c1fd980_11e:
    .short	0xff40
.LFUN_0c1fd980_120:
    .short	0xff01
    nop
.LFUN_0c1fd980_124:
    .long	_DAT_0c303b0c
.LFUN_0c1fd980_128:
    .long	_DAT_0c303044
.LFUN_0c1fd980_12c:
    .long	FUN_0c1fdfa0
.LFUN_0c1fd980_130:
    .long	_DAT_0c2fcc10
.LFUN_0c1fd980_134:
    .long	FUN_0c1f39e0
.LFUN_0c1fd980_138:
    .long	0xffff0000
    .size FUN_0c1fd980,.-FUN_0c1fd980
#endif

#endif
