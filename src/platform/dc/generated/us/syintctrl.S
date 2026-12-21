#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c2be83c
.LFUN_8c205040_bc:
    .long	_memset
.LFUN_8c205040_c0:
    .long	_setjmp
.LFUN_8c205040_c4:
    .long	_DAT_8c2c033c
    .balign 32
    .size FUN_8c205040,.-FUN_8c205040
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c204da0,"ax",@progbits
    .align 5
    .global FUN_8c204da0
    .type FUN_8c204da0,@function
FUN_8c204da0:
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
    mov.w	.LFUN_8c204da0_c8,r0
    mov.l	r5,@(r0,r14)
    mov	r6,r13
    mov	r7,r11
    mov.w	.LFUN_8c204da0_c8,r6
    mov.l	.LFUN_8c204da0_d8,r1
    mov	r14,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.w	.LFUN_8c204da0_ca,r1
    add	r9,r1
    mov.l	@(16,r1),r2
    mov.l	@(12,r1),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c204da0_3e
    mov	#-1,r0
    bra	.LFUN_8c204da0_ae
    nop
.LFUN_8c204da0_3e:
    mov	#0,r12
    mov.w	.LFUN_8c204da0_cc,r1
    mov	r9,r10
    add	r1,r10
    mov.l	@(12,r10),r1
    tst	r1,r1
    bt	.LFUN_8c204da0_58
    mov.w	.LFUN_8c204da0_ce,r2
.LFUN_8c204da0_4e:
    add	r2,r10
    add	#1,r12
    mov.l	@(12,r10),r1
    tst	r1,r1
    bf	.LFUN_8c204da0_4e
.LFUN_8c204da0_58:
    mov	#0,r2
    mov.l	r2,@(8,r10)
    shlr2	r11
    mov	#1,r1
    mov.l	r1,@(12,r10)
    mov.w	.LFUN_8c204da0_d0,r0
    mov.l	@(r0,r9),r1
    mov.l	r1,@(20,r10)
    mov.l	r13,@r10
    mov.l	r11,@(4,r10)
    mov.w	.LFUN_8c204da0_d2,r1
    add	r10,r1
    mov.l	r2,@(28,r1)
    mov.l	r2,@(16,r10)
    mov.l	r2,@(32,r1)
    mov	r10,r8
    add	#24,r8
    mov.w	.LFUN_8c204da0_d4,r1
    mov	r9,r5
    add	r1,r5
    mov.l	.LFUN_8c204da0_dc,r9
    mov	r8,r4
    mov	#31,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c204da0_e0,r1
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
    mov.w	.LFUN_8c204da0_c8,r0
    mov.l	@(r0,r14),r2
    mov.l	r2,@(32,r10)
    mov	r12,r0
.LFUN_8c204da0_ae:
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
.LFUN_8c204da0_c8:
    .short	0x0098
.LFUN_8c204da0_ca:
    .short	0x01fc
.LFUN_8c204da0_cc:
    .short	0x0210
.LFUN_8c204da0_ce:
    .short	0x0124
.LFUN_8c204da0_d0:
    .short	0x0204
.LFUN_8c204da0_d2:
    .short	0x00fc
.LFUN_8c204da0_d4:
    .short	0x0104
    nop
.LFUN_8c204da0_d8:
    .long	_memset
.LFUN_8c204da0_dc:
    .long	___movstr_i4_even
.LFUN_8c204da0_e0:
    .long	_setjmp
    .balign 32
    .size FUN_8c204da0,.-FUN_8c204da0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c2c0334
.LFUN_8c2054a0_58:
    .long	0x7fffffff
.LFUN_8c2054a0_5c:
    .long	_setjmp
.LFUN_8c2054a0_60:
    .long	_longjmp
    .balign 32
    .size FUN_8c2054a0,.-FUN_8c2054a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c2c0340
.LFUN_8c205ba0_1c0:
    .long	FUN_8c205ec0
.LFUN_8c205ba0_1c4:
    .long	FUN_8c205e60
.LFUN_8c205ba0_1c8:
    .long	_DAT_8c23bc38
.LFUN_8c205ba0_1cc:
    .long	FUN_8c205e40
.LFUN_8c205ba0_1d0:
    .long	_DAT_8c23bc5c
.LFUN_8c205ba0_1d4:
    .long	_DAT_8c23bc68
.LFUN_8c205ba0_1d8:
    .long	_DAT_8c23bc74
.LFUN_8c205ba0_1dc:
    .long	_DAT_8c23bc80
.LFUN_8c205ba0_1e0:
    .long	_DAT_8c23bc80+12
.LFUN_8c205ba0_1e4:
    .long	FUN_8c206220
.LFUN_8c205ba0_1e8:
    .long	_DAT_8c23bc80+20
.LFUN_8c205ba0_1ec:
    .long	_DAT_8c23bc80+32
.LFUN_8c205ba0_1f0:
    .long	_DAT_8c23bc80+48
.LFUN_8c205ba0_1f4:
    .long	_DAT_8c23bc80+60
.LFUN_8c205ba0_1f8:
    .long	_DAT_8c23bc80+76
.LFUN_8c205ba0_1fc:
    .long	_DAT_8c23bc80+84
.LFUN_8c205ba0_200:
    .long	_DAT_8c23bc80+92
.LFUN_8c205ba0_204:
    .long	_DAT_8c23bc80+100
.LFUN_8c205ba0_208:
    .long	_DAT_8c23bc80+108
.LFUN_8c205ba0_20c:
    .long	_DAT_8c23bc80+116
.LFUN_8c205ba0_210:
    .long	_DAT_8c23bc80+124
.LFUN_8c205ba0_214:
    .long	_DAT_8c23bc80+132
.LFUN_8c205ba0_218:
    .long	_sygIntAdrChk_adress
.LFUN_8c205ba0_21c:
    .long	_DAT_8c23bd0c
.LFUN_8c205ba0_220:
    .long	_DAT_8c23bd0c+4
.LFUN_8c205ba0_224:
    .long	_DAT_8c23bd14
.LFUN_8c205ba0_228:
    .long	_DAT_8c23bd14+4
    nop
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
    .long	FUN_8c205e60
.LFUN_8c205ba0_27c:
    .long	_DAT_8c23bd14+80
.LFUN_8c205ba0_280:
    .long	FUN_8c2060e0
.LFUN_8c205ba0_284:
    .long	0xff000024
.LFUN_8c205ba0_288:
    .long	FUN_8c206160
    .balign 32
    .size FUN_8c205ba0,.-FUN_8c205ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	FUN_8c205e60
.LFUN_8c205e40_68:
    .long	_DAT_8c2c0340
.LFUN_8c205e40_6c:
    .long	FUN_8c206220
.LFUN_8c205e40_70:
    .long	_DAT_8c23bd14
.LFUN_8c205e40_74:
    .long	_DAT_8c23bd0c
    .balign 32, 0
    .size FUN_8c205e40,.-FUN_8c205e40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c2c0344
.LFUN_8c205ec0_134:
    .long	_DAT_8c2c034c
.LFUN_8c205ec0_138:
    .long	_DAT_8c2c0348
.LFUN_8c205ec0_13c:
    .long	0xffe80000
.LFUN_8c205ec0_140:
    .long	0x0007ffff
.LFUN_8c205ec0_144:
    .long	0xffe00000
    .balign 32
    .size FUN_8c205ec0,.-FUN_8c205ec0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c2c034c
.LFUN_8c206020_9c:
    .long	_DAT_8c2c0348
.LFUN_8c206020_a0:
    .long	0x0000ffdf
.LFUN_8c206020_a4:
    .long	_DAT_8c2c0344
    .balign 32
    .size FUN_8c206020,.-FUN_8c206020
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c2c034c
.LFUN_8c2060e0_60:
    .long	_DAT_8c2c0348
.LFUN_8c2060e0_64:
    .long	_DAT_8c2c0344
    .balign 32
    .size FUN_8c2060e0,.-FUN_8c2060e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c2c034c
.LFUN_8c206160_5c:
    .long	_DAT_8c2c0348
.LFUN_8c206160_60:
    .long	0xffc00004
    .balign 32
    .size FUN_8c206160,.-FUN_8c206160
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c205e60,"ax",@progbits
    .align 5
    .global FUN_8c205e60
    .type FUN_8c205e60,@function
FUN_8c205e60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c205e60_20
    mov.l	.LFUN_8c205e60_30,r9
.LFUN_8c205e60_14:
    mov.b	@r8+,r4
    jsr	@r9
    nop
    mov.b	@r8,r1
    tst	r1,r1
    bf	.LFUN_8c205e60_14
.LFUN_8c205e60_20:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c205e60_30:
    .long	FUN_8c206020
    .balign 32
    .size FUN_8c205e60,.-FUN_8c205e60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c3169e8
    .balign 32
    .size FUN_8c206900,.-FUN_8c206900
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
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
    .long	_DAT_8c264770
    .balign 32
    .size FUN_8c206f00,.-FUN_8c206f00
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c206ba0,"ax",@progbits
    .align 5
    .global FUN_8c206ba0
    .type FUN_8c206ba0,@function
FUN_8c206ba0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c206ba0,.-FUN_8c206ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c208e00,"ax",@progbits
    .align 5
    .global FUN_8c208e00
    .type FUN_8c208e00,@function
FUN_8c208e00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c208e00,.-FUN_8c208e00
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217500,"ax",@progbits
    .align 5
    .global FUN_8c217500
    .type FUN_8c217500,@function
FUN_8c217500:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c217500,.-FUN_8c217500
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c204ea0,"ax",@progbits
    .align 5
    .global FUN_8c204ea0
    .type FUN_8c204ea0,@function
FUN_8c204ea0:
.LFUN_8c204ea0_0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c204ea0_2a,r1
    add	r1,r4
    mov.l	@(16,r4),r1
    add	#-1,r1
    mov.l	r1,@(16,r4)
    mov	#0,r1
    mov.l	r1,@(12,r5)
    mov.w	.LFUN_8c204ea0_2c,r0
    mov.l	@(r0,r5),r1
    tst	r1,r1
    bt	.LFUN_8c204ea0_20
    jsr	@r1
    nop
.LFUN_8c204ea0_20:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c204ea0_2a:
    .short	0x01fc
.LFUN_8c204ea0_2c:
    .short	0x0118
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c204ea0_84,r8
    mov	#0,r9
    mov.l	.LFUN_8c204ea0_88,r12
    mov.w	.LFUN_8c204ea0_82,r11
    mov	#1,r10
.LFUN_8c204ea0_5a:
    mov.l	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c204ea0_66
    mov	r8,r4
    jsr	@r12
    nop
.LFUN_8c204ea0_66:
    add	#1,r9
    add	r11,r8
    cmp/gt	r10,r9
    bf	.LFUN_8c204ea0_5a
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
.LFUN_8c204ea0_82:
    .short	0x0d7c
.LFUN_8c204ea0_84:
    .long	_DAT_8c2be83c
.LFUN_8c204ea0_88:
    .long	.LFUN_8c204ea0_a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204ea0_a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	#0,r10
    mov.w	.LFUN_8c204ea0_108,r1
    mov	r9,r8
    add	r1,r8
    mov.w	.LFUN_8c204ea0_10a,r0
    mov.l	@(r0,r9),r1
    cmp/ge	r1,r10
    bt	.LFUN_8c204ea0_e6
    mov.l	.LFUN_8c204ea0_114,r13
    mov.w	.LFUN_8c204ea0_10c,r12
    mov.w	.LFUN_8c204ea0_10e,r1
    mov	r9,r11
    add	r1,r11
.LFUN_8c204ea0_ce:
    mov.l	@(12,r8),r1
    tst	r1,r1
    bt	.LFUN_8c204ea0_dc
    mov	r9,r4
    mov	r8,r5
    jsr	@r13
    nop
.LFUN_8c204ea0_dc:
    add	#1,r10
    add	r12,r8
    mov.l	@(12,r11),r1
    cmp/ge	r1,r10
    bf	.LFUN_8c204ea0_ce
.LFUN_8c204ea0_e6:
    mov.w	.LFUN_8c204ea0_110,r6
    mov.l	.LFUN_8c204ea0_118,r1
    mov	r9,r4
    mov	#0,r5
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
.LFUN_8c204ea0_108:
    .short	0x0210
.LFUN_8c204ea0_10a:
    .short	0x0208
.LFUN_8c204ea0_10c:
    .short	0x0124
.LFUN_8c204ea0_10e:
    .short	0x01fc
.LFUN_8c204ea0_110:
    .short	0x0d7c
    nop
.LFUN_8c204ea0_114:
    .long	.LFUN_8c204ea0_0
.LFUN_8c204ea0_118:
    .long	_memset
    nop
    nop
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c204ea0_148,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c204ea0_144,r0
    mov.l	@(r0,r1),r2
    mov	#3,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c204ea0_14c,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c204ea0_144:
    .short	0x0d78
    nop
.LFUN_8c204ea0_148:
    .long	_DAT_8c2c0334
.LFUN_8c204ea0_14c:
    .long	FUN_8c2054a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204ea0_160:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c204ea0_19a,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.w	.LFUN_8c204ea0_19c,r2
    add	r2,r1
    mov	r4,r8
    add	r1,r8
    mov.l	@(12,r8),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c204ea0_182
    mov	#-1,r0
    bra	.LFUN_8c204ea0_18e
    nop
.LFUN_8c204ea0_182:
    mov.l	.LFUN_8c204ea0_1a0,r1
    jsr	@r1
    nop
    mov	#2,r1
    mov.l	r1,@(12,r8)
    mov	#0,r0
.LFUN_8c204ea0_18e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c204ea0_19a:
    .short	0x0124
.LFUN_8c204ea0_19c:
    .short	0x0210
    nop
.LFUN_8c204ea0_1a0:
    .long	.LFUN_8c204ea0_240
    nop
    nop
    nop
    nop
    nop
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
    mov	r15,r14
    mov	r4,r10
    mov	r5,r12
    mov	#0,r9
    mov.w	.LFUN_8c204ea0_224,r1
    mov	r10,r8
    add	r1,r8
    mov.w	.LFUN_8c204ea0_226,r0
    mov.l	@(r0,r10),r1
    cmp/ge	r1,r9
    bt	.LFUN_8c204ea0_20e
    mov.w	.LFUN_8c204ea0_228,r13
    mov.w	.LFUN_8c204ea0_22a,r1
    mov	r10,r11
    add	r1,r11
.LFUN_8c204ea0_1ee:
    mov.l	@(12,r8),r1
    tst	r1,r1
    bt	.LFUN_8c204ea0_204
    mov.l	@(16,r8),r1
    cmp/gt	r12,r1
    bt	.LFUN_8c204ea0_204
    mov	r10,r4
    mov	r9,r5
    mov.l	.LFUN_8c204ea0_22c,r1
    jsr	@r1
    nop
.LFUN_8c204ea0_204:
    add	#1,r9
    add	r13,r8
    mov.l	@(12,r11),r1
    cmp/ge	r1,r9
    bf	.LFUN_8c204ea0_1ee
.LFUN_8c204ea0_20e:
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
.LFUN_8c204ea0_224:
    .short	0x0210
.LFUN_8c204ea0_226:
    .short	0x0208
.LFUN_8c204ea0_228:
    .short	0x0124
.LFUN_8c204ea0_22a:
    .short	0x01fc
.LFUN_8c204ea0_22c:
    .long	.LFUN_8c204ea0_160
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204ea0_240:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c204ea0_266,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.w	.LFUN_8c204ea0_268,r2
    add	r2,r1
    mov	r4,r2
    add	r1,r2
    mov.l	@(12,r2),r1
    tst	r1,r1
    bt	.LFUN_8c204ea0_25e
    mov.w	.LFUN_8c204ea0_26a,r0
    mov.l	@(r0,r4),r1
    mov.l	r1,@(20,r2)
.LFUN_8c204ea0_25e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c204ea0_266:
    .short	0x0124
.LFUN_8c204ea0_268:
    .short	0x0210
.LFUN_8c204ea0_26a:
    .short	0x0204
    .balign 32
    .size FUN_8c204ea0,.-FUN_8c204ea0
#endif

#endif
