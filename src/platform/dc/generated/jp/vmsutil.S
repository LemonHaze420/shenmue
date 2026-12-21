#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c201360,"ax",@progbits
    .align 5
    .global FUN_8c201360
    .type FUN_8c201360,@function
FUN_8c201360:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_8c201360_a8,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c201360_b4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c201360_32
    mov.l	.LFUN_8c201360_b8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c201360_40
    mov.l	.LFUN_8c201360_bc,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c201360_32:
    mov.w	.LFUN_8c201360_aa,r0
    bra	.LFUN_8c201360_98
    nop
    nop
    nop
    nop
    nop
.LFUN_8c201360_40:
    mov.l	.LFUN_8c201360_c0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c201360_32
    mov.w	.LFUN_8c201360_a8,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c201360_c4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c201360_32
    mov.l	.LFUN_8c201360_c8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c201360_6c
    mov.w	.LFUN_8c201360_ac,r0
    bra	.LFUN_8c201360_98
    nop
.LFUN_8c201360_6c:
    mov.l	.LFUN_8c201360_cc,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c201360_80
    mov.w	.LFUN_8c201360_ae,r0
    bra	.LFUN_8c201360_98
    nop
.LFUN_8c201360_80:
    mov.l	.LFUN_8c201360_d0,r1
    mov	r8,r4
    mov	r9,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_8c201360_96
    mov.l	@(40,r14),r0
    bra	.LFUN_8c201360_98
    nop
.LFUN_8c201360_96:
    mov.w	.LFUN_8c201360_b0,r0
.LFUN_8c201360_98:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c201360_a8:
    .short	0x0154
.LFUN_8c201360_aa:
    .short	0xff01
.LFUN_8c201360_ac:
    .short	0xff03
.LFUN_8c201360_ae:
    .short	0xff0b
.LFUN_8c201360_b0:
    .short	0xff05
    nop
.LFUN_8c201360_b4:
    .long	_DAT_8c317302
.LFUN_8c201360_b8:
    .long	FUN_8c2076c0
.LFUN_8c201360_bc:
    .long	FUN_8c1feb00
.LFUN_8c201360_c0:
    .long	FUN_8c207720
.LFUN_8c201360_c4:
    .long	_DAT_8c317308
.LFUN_8c201360_c8:
    .long	_buIsFormat
.LFUN_8c201360_cc:
    .long	FUN_8c202ac0_jp
.LFUN_8c201360_d0:
    .long	FUN_8c202160
    .balign 32
    .size FUN_8c201360,.-FUN_8c201360
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c201440,"ax",@progbits
    .align 5
    .global FUN_8c201440
    .type FUN_8c201440,@function
FUN_8c201440:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_8c201440_ac,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c201440_b4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c201440_32
    mov.l	.LFUN_8c201440_b8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c201440_40
    mov.l	.LFUN_8c201440_bc,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c201440_32:
    mov.w	.LFUN_8c201440_ae,r0
    bra	.LFUN_8c201440_9c
    nop
    nop
    nop
    nop
    nop
.LFUN_8c201440_40:
    mov.l	.LFUN_8c201440_c0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c201440_32
    mov.w	.LFUN_8c201440_ac,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c201440_c4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c201440_32
    mov.l	.LFUN_8c201440_c8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c201440_6c
    mov.w	.LFUN_8c201440_b0,r0
    bra	.LFUN_8c201440_9c
    nop
.LFUN_8c201440_6c:
    mov.l	.LFUN_8c201440_cc,r1
    mov	r8,r4
    mov	r14,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c201440_80
    mov.w	.LFUN_8c201440_b2,r0
    bra	.LFUN_8c201440_9c
    nop
.LFUN_8c201440_80:
    mov	#0,r0
    mov	#11,r3
    mov	r14,r2
    add	#16,r2
.LFUN_8c201440_88:
    mov.b	@(r0,r2),r1
    mov.b	r1,@(r0,r9)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c201440_88
    mov	r9,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	#0,r0
.LFUN_8c201440_9c:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c201440_ac:
    .short	0x0154
.LFUN_8c201440_ae:
    .short	0xff01
.LFUN_8c201440_b0:
    .short	0xff03
.LFUN_8c201440_b2:
    .short	0xff05
.LFUN_8c201440_b4:
    .long	_DAT_8c317302
.LFUN_8c201440_b8:
    .long	FUN_8c2076c0
.LFUN_8c201440_bc:
    .long	FUN_8c1feb00
.LFUN_8c201440_c0:
    .long	FUN_8c207720
.LFUN_8c201440_c4:
    .long	_DAT_8c317308
.LFUN_8c201440_c8:
    .long	_buIsFormat
.LFUN_8c201440_cc:
    .long	FUN_8c202220
    .balign 32
    .size FUN_8c201440,.-FUN_8c201440
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202ac0_jp,"ax",@progbits
    .align 5
    .global FUN_8c202ac0_jp
    .type FUN_8c202ac0_jp,@function
FUN_8c202ac0_jp:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c202ac0_jp,.-FUN_8c202ac0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2110c0_jp,"ax",@progbits
    .align 5
    .global FUN_8c2110c0_jp
    .type FUN_8c2110c0_jp,@function
FUN_8c2110c0_jp:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2110c0_jp,.-FUN_8c2110c0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2017c0,"ax",@progbits
    .align 5
    .global FUN_8c2017c0
    .type FUN_8c2017c0,@function
FUN_8c2017c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c2017c0_68,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c2017c0_6c,r1
    mov	r2,r9
    add	r1,r9
    mov	#0,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_8c2017c0_52
    mov.l	.LFUN_8c2017c0_70,r12
    mov.l	.LFUN_8c2017c0_74,r11
    mov.l	.LFUN_8c2017c0_78,r10
.LFUN_8c2017c0_2c:
    mov.l	@r12,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r9),r4
    jsr	@r1
    nop
    cmp/eq	r11,r0
    bt	.LFUN_8c2017c0_48
    cmp/eq	r10,r0
    bt	.LFUN_8c2017c0_48
    mov	r8,r0
    bra	.LFUN_8c2017c0_54
    nop
.LFUN_8c2017c0_48:
    add	#1,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_8c2017c0_2c
.LFUN_8c2017c0_52:
    mov	#-1,r0
.LFUN_8c2017c0_54:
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
.LFUN_8c2017c0_68:
    .short	0x0154
    nop
.LFUN_8c2017c0_6c:
    .long	_DAT_8c317300
.LFUN_8c2017c0_70:
    .long	_DAT_8c317da0
.LFUN_8c2017c0_74:
    .long	0x0000fffc
.LFUN_8c2017c0_78:
    .long	0x0000ffff
    .balign 32
    .size FUN_8c2017c0,.-FUN_8c2017c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c201840,"ax",@progbits
    .align 5
    .global FUN_8c201840
    .type FUN_8c201840,@function
FUN_8c201840:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r10
    mov.w	.LFUN_8c201840_62,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c201840_64,r1
    mov	r2,r9
    add	r1,r9
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    mov	r1,r8
    add	#-1,r8
    cmp/ge	r10,r8
    bf	.LFUN_8c201840_4c
    mov.l	.LFUN_8c201840_68,r12
    mov.l	.LFUN_8c201840_6c,r11
.LFUN_8c201840_2e:
    mov.l	@r12,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r9),r4
    jsr	@r1
    nop
    cmp/eq	r11,r0
    bf	.LFUN_8c201840_46
    mov	r8,r0
    bra	.LFUN_8c201840_4e
    nop
.LFUN_8c201840_46:
    add	#-1,r8
    cmp/ge	r10,r8
    bt	.LFUN_8c201840_2e
.LFUN_8c201840_4c:
    mov	#-1,r0
.LFUN_8c201840_4e:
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
.LFUN_8c201840_62:
    .short	0x0154
.LFUN_8c201840_64:
    .long	_DAT_8c317300
.LFUN_8c201840_68:
    .long	_DAT_8c317da0
.LFUN_8c201840_6c:
    .long	0x0000fffc
    .balign 32
    .size FUN_8c201840,.-FUN_8c201840
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2018c0,"ax",@progbits
    .align 5
    .global FUN_8c2018c0
    .type FUN_8c2018c0,@function
FUN_8c2018c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r11
    mov.w	.LFUN_8c2018c0_6a,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c2018c0_6c,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(40,r10),r8
    mov	#0,r9
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bt	.LFUN_8c2018c0_54
    mov.l	.LFUN_8c2018c0_70,r12
.LFUN_8c2018c0_2c:
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c2018c0_48
    mov.l	@r12,r1
    mov.l	@(12,r1),r1
    mov	r8,r4
    mov	#2,r5
    jsr	@r1
    nop
    cmp/eq	r11,r0
    bf	.LFUN_8c2018c0_48
    mov	r8,r0
    bra	.LFUN_8c2018c0_56
    nop
.LFUN_8c2018c0_48:
    add	#1,r9
    add	#32,r8
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bf	.LFUN_8c2018c0_2c
.LFUN_8c2018c0_54:
    mov	#0,r0
.LFUN_8c2018c0_56:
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
.LFUN_8c2018c0_6a:
    .short	0x0154
.LFUN_8c2018c0_6c:
    .long	_DAT_8c317300
.LFUN_8c2018c0_70:
    .long	_DAT_8c317da0
    .balign 32
    .size FUN_8c2018c0,.-FUN_8c2018c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c201940,"ax",@progbits
    .align 5
    .global FUN_8c201940
    .type FUN_8c201940,@function
FUN_8c201940:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_8c201940_84,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_8c201940_88,r1
    mov	r2,r8
    add	r1,r8
    mov	#0,r9
    mov.l	@(28,r8),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r9
    bt	.LFUN_8c201940_6e
    mov.l	.LFUN_8c201940_8c,r12
    mov.l	.LFUN_8c201940_90,r11
.LFUN_8c201940_2e:
    mov	r10,r4
    mov	r9,r5
    jsr	@r12
    nop
    cmp/eq	r11,r0
    bt	.LFUN_8c201940_62
    cmp/gt	r11,r0
    bt	.LFUN_8c201940_44
    mov.l	.LFUN_8c201940_94,r1
    bra	.LFUN_8c201940_46
    nop
.LFUN_8c201940_44:
    mov.l	.LFUN_8c201940_98,r1
.LFUN_8c201940_46:
    cmp/eq	r1,r0
    bt	.LFUN_8c201940_62
    mov.l	@(28,r8),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bf	.LFUN_8c201940_58
    mov.l	@(28,r8),r1
    mov.l	@r1,r1
    add	#1,r1
.LFUN_8c201940_58:
    cmp/ge	r1,r0
    bf	.LFUN_8c201940_62
    mov	#-1,r0
    bra	.LFUN_8c201940_70
    nop
.LFUN_8c201940_62:
    add	#1,r9
    mov.l	@(28,r8),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r9
    bf	.LFUN_8c201940_2e
.LFUN_8c201940_6e:
    mov	#0,r0
.LFUN_8c201940_70:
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
.LFUN_8c201940_84:
    .short	0x0154
    nop
.LFUN_8c201940_88:
    .long	_DAT_8c317300
.LFUN_8c201940_8c:
    .long	FUN_8c202880
.LFUN_8c201940_90:
    .long	0x0000fffc
.LFUN_8c201940_94:
    .long	0x0000fffa
.LFUN_8c201940_98:
    .long	0x0000ffff
    .balign 32
    .size FUN_8c201940,.-FUN_8c201940
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c201c40,"ax",@progbits
    .align 5
    .global FUN_8c201c40
    .type FUN_8c201c40,@function
FUN_8c201c40:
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
    mov.w	.LFUN_8c201c40_78,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_8c201c40_7c,r1
    mov	r2,r12
    add	r1,r12
    mov.l	@(28,r12),r1
    mov.l	@(24,r1),r11
    add	#20,r1
    mov.w	@r1,r1
    extu.w	r1,r8
    mov	#0,r9
    cmp/ge	r11,r9
    bt	.LFUN_8c201c40_60
    mov.l	.LFUN_8c201c40_80,r13
.LFUN_8c201c40_32:
    mov	r9,r6
    shll8	r6
    add	r6,r6
    mov.l	@(40,r12),r1
    add	r1,r6
    mov	r10,r4
    mov	r8,r5
    mov.l	.LFUN_8c201c40_84,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_8c201c40_62
    mov	r10,r4
    mov	r8,r5
    mov.l	.LFUN_8c201c40_88,r1
    jsr	@r1
    nop
    cmp/eq	r13,r0
    bt	.LFUN_8c201c40_60
    mov	r0,r8
    add	#1,r9
    cmp/ge	r11,r9
    bf	.LFUN_8c201c40_32
.LFUN_8c201c40_60:
    mov	#0,r0
.LFUN_8c201c40_62:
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
.LFUN_8c201c40_78:
    .short	0x0154
    nop
.LFUN_8c201c40_7c:
    .long	_DAT_8c317300
.LFUN_8c201c40_80:
    .long	0x0000fffa
.LFUN_8c201c40_84:
    .long	FUN_8c206a20
.LFUN_8c201c40_88:
    .long	FUN_8c202880
    .balign 32
    .size FUN_8c201c40,.-FUN_8c201c40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202060,"ax",@progbits
    .align 5
    .global FUN_8c202060
    .type FUN_8c202060,@function
FUN_8c202060:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r10
    mov.l	.LFUN_8c202060_54,r8
    jsr	@r8
    nop
    mov	r0,r9
    mov	r10,r4
    jsr	@r8
    nop
    cmp/eq	r0,r9
    bt	.LFUN_8c202060_2a
.LFUN_8c202060_24:
    mov	#0,r0
    bra	.LFUN_8c202060_40
    nop
.LFUN_8c202060_2a:
    mov	#0,r0
    cmp/ge	r9,r0
    bt	.LFUN_8c202060_3e
.LFUN_8c202060_30:
    mov.b	@(r0,r11),r2
    mov.b	@(r0,r10),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c202060_24
    add	#1,r0
    cmp/ge	r9,r0
    bf	.LFUN_8c202060_30
.LFUN_8c202060_3e:
    mov	#1,r0
.LFUN_8c202060_40:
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
.LFUN_8c202060_54:
    .long	FUN_8c202020
    .balign 32
    .size FUN_8c202060,.-FUN_8c202060
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2020c0,"ax",@progbits
    .align 5
    .global FUN_8c2020c0
    .type FUN_8c2020c0,@function
FUN_8c2020c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.b	@r9,r1
    extu.b	r1,r1
    mov.l	r1,@(4,r10)
    mov	#0,r0
    mov	#11,r3
    mov	r10,r2
    add	#16,r2
.LFUN_8c2020c0_1e:
    mov	r0,r1
    add	r9,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c2020c0_1e
    mov	r10,r2
    add	#28,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	#0,r0
    mov	#7,r3
    add	#4,r2
.LFUN_8c2020c0_3c:
    mov	r0,r1
    add	r9,r1
    add	#16,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c2020c0_3c
    mov.l	.LFUN_8c2020c0_98,r8
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#2,r5
    jsr	@r1
    nop
    mov.l	r0,@(12,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#24,r5
    jsr	@r1
    nop
    mov.l	r0,@(40,r10)
    mov	r10,r2
    add	#10,r2
    mov	r9,r1
    add	#1,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#26,r5
    jsr	@r1
    nop
    mov	r10,r1
    add	#8,r1
    mov.w	r0,@r1
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2020c0_98:
    .long	_DAT_8c317da0
    .balign 32
    .size FUN_8c2020c0,.-FUN_8c2020c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202160,"ax",@progbits
    .align 5
    .global FUN_8c202160
    .type FUN_8c202160,@function
FUN_8c202160:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r11
    mov	r6,r12
    mov.w	.LFUN_8c202160_a4,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c202160_a8,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(40,r10),r8
    mov	#0,r9
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bt	.LFUN_8c202160_8c
    mov.l	.LFUN_8c202160_ac,r13
.LFUN_8c202160_30:
    mov.b	@r8,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_8c202160_44
    mov	#51,r1
    cmp/gt	r1,r0
    bf	.LFUN_8c202160_80
    mov.w	.LFUN_8c202160_a6,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c202160_80
.LFUN_8c202160_44:
    mov	r8,r5
    add	#4,r5
    mov	r11,r4
    jsr	@r13
    nop
    tst	r0,r0
    bt	.LFUN_8c202160_80
    mov	r8,r4
    mov	r12,r5
    mov.l	.LFUN_8c202160_b0,r1
    jsr	@r1
    nop
    mov	r9,r0
    bra	.LFUN_8c202160_8e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202160_80:
    add	#1,r9
    add	#32,r8
    mov.l	@(28,r10),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r9
    bf	.LFUN_8c202160_30
.LFUN_8c202160_8c:
    mov	#-1,r0
.LFUN_8c202160_8e:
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
.LFUN_8c202160_a4:
    .short	0x0154
.LFUN_8c202160_a6:
    .short	0x00cc
.LFUN_8c202160_a8:
    .long	_DAT_8c317300
.LFUN_8c202160_ac:
    .long	FUN_8c202060
.LFUN_8c202160_b0:
    .long	FUN_8c2020c0
    .balign 32
    .size FUN_8c202160,.-FUN_8c202160
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202220,"ax",@progbits
    .align 5
    .global FUN_8c202220
    .type FUN_8c202220,@function
FUN_8c202220:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c202220_5a,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c202220_60,r1
    add	r1,r2
    mov.l	@(40,r2),r4
    mov	#0,r8
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_8c202220_4c
    mov.w	.LFUN_8c202220_5c,r3
    mov.l	.LFUN_8c202220_64,r7
.LFUN_8c202220_22:
    mov.b	@r4,r1
    extu.b	r1,r1
    cmp/eq	r3,r1
    bf	.LFUN_8c202220_40
    jsr	@r7
    nop
    mov	r8,r0
    bra	.LFUN_8c202220_4e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202220_40:
    add	#1,r8
    add	#32,r4
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_8c202220_22
.LFUN_8c202220_4c:
    mov	#-1,r0
.LFUN_8c202220_4e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c202220_5a:
    .short	0x0154
.LFUN_8c202220_5c:
    .short	0x00cc
    nop
.LFUN_8c202220_60:
    .long	_DAT_8c317300
.LFUN_8c202220_64:
    .long	FUN_8c2020c0
    .balign 32
    .size FUN_8c202220,.-FUN_8c202220
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2022a0,"ax",@progbits
    .align 5
    .global FUN_8c2022a0
    .type FUN_8c2022a0,@function
FUN_8c2022a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c2022a0_36,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c2022a0_38,r1
    add	r1,r2
    mov.l	@(40,r2),r3
    mov	#0,r0
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r0
    bt	.LFUN_8c2022a0_2c
    mov.l	@(28,r2),r1
    mov.l	@(48,r1),r2
.LFUN_8c2022a0_1e:
    mov.b	@r3,r1
    tst	r1,r1
    bt	.LFUN_8c2022a0_2e
    add	#1,r0
    add	#32,r3
    cmp/ge	r2,r0
    bf	.LFUN_8c2022a0_1e
.LFUN_8c2022a0_2c:
    mov	#-1,r0
.LFUN_8c2022a0_2e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2022a0_36:
    .short	0x0154
.LFUN_8c2022a0_38:
    .long	_DAT_8c317300
    .balign 32
    .size FUN_8c2022a0,.-FUN_8c2022a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2022e0,"ax",@progbits
    .align 5
    .global FUN_8c2022e0
    .type FUN_8c2022e0,@function
FUN_8c2022e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c2022e0_26,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_8c2022e0_28,r2
    add	r2,r1
    mov.l	@(28,r1),r2
    mov.l	@(8,r2),r5
    mov.l	@(32,r1),r6
    mov.l	.LFUN_8c2022e0_2c,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2022e0_26:
    .short	0x0154
.LFUN_8c2022e0_28:
    .long	_DAT_8c317300
.LFUN_8c2022e0_2c:
    .long	FUN_8c206a20
    .balign 32
    .size FUN_8c2022e0,.-FUN_8c2022e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202360,"ax",@progbits
    .align 5
    .global FUN_8c202360
    .type FUN_8c202360,@function
FUN_8c202360:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov.w	.LFUN_8c202360_62,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_8c202360_64,r1
    mov	r2,r9
    add	r1,r9
    mov.l	@(28,r9),r1
    mov.l	@(16,r1),r10
    mov	#0,r8
    cmp/ge	r10,r8
    bt	.LFUN_8c202360_4c
    mov.l	.LFUN_8c202360_68,r12
.LFUN_8c202360_2a:
    mov.l	@(28,r9),r1
    mov.l	@(12,r1),r1
    mov	r8,r5
    add	r1,r5
    mov	r8,r6
    shll8	r6
    add	r6,r6
    mov.l	@(36,r9),r1
    add	r1,r6
    mov	r11,r4
    jsr	@r12
    nop
    cmp/pz	r0
    bf	.LFUN_8c202360_4e
    add	#1,r8
    cmp/ge	r10,r8
    bf	.LFUN_8c202360_2a
.LFUN_8c202360_4c:
    mov	#0,r0
.LFUN_8c202360_4e:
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
.LFUN_8c202360_62:
    .short	0x0154
.LFUN_8c202360_64:
    .long	_DAT_8c317300
.LFUN_8c202360_68:
    .long	FUN_8c206a20
    .balign 32
    .size FUN_8c202360,.-FUN_8c202360
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2024c0,"ax",@progbits
    .align 5
    .global FUN_8c2024c0
    .type FUN_8c2024c0,@function
FUN_8c2024c0:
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
    mov.l	r4,@r14
    mov.w	.LFUN_8c2024c0_a0,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_8c2024c0_a4,r2
    add	r2,r1
    mov.l	@(28,r1),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(4,r14)
    mov.l	@(32,r2),r1
    mov.l	@(4,r14),r12
    add	r1,r12
    add	#-1,r12
    mov.l	@(16,r2),r11
.LFUN_8c2024c0_30:
    mov.l	@r14,r4
    mov.l	.LFUN_8c2024c0_a8,r5
    mov.l	@(4,r14),r6
    mov	r12,r7
    mov.l	.LFUN_8c2024c0_ac,r2
    jsr	@r2
    nop
    mov	r0,r10
    cmp/pz	r10
    bt	.LFUN_8c2024c0_4a
    mov	#-1,r0
    bra	.LFUN_8c2024c0_88
    nop
.LFUN_8c2024c0_4a:
    mov	#0,r9
    mov.l	.LFUN_8c2024c0_a8,r13
    bra	.LFUN_8c2024c0_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2024c0_60:
    add	#1,r9
.LFUN_8c2024c0_62:
    cmp/ge	r11,r9
    bt	.LFUN_8c2024c0_7c
    mov	r10,r8
    sub	r9,r8
    mov.l	@r14,r4
    mov	r8,r5
    mov.l	.LFUN_8c2024c0_b0,r1
    jsr	@r1
    nop
    cmp/eq	r13,r0
    bt	.LFUN_8c2024c0_60
    mov	r8,r12
    add	#-1,r12
.LFUN_8c2024c0_7c:
    cmp/eq	r11,r9
    bf	.LFUN_8c2024c0_30
    mov	r10,r1
    sub	r11,r1
    mov	r1,r0
    add	#1,r0
.LFUN_8c2024c0_88:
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
.LFUN_8c2024c0_a0:
    .short	0x0154
    nop
.LFUN_8c2024c0_a4:
    .long	_DAT_8c317300
.LFUN_8c2024c0_a8:
    .long	0x0000fffc
.LFUN_8c2024c0_ac:
    .long	FUN_8c1ff1e0
.LFUN_8c2024c0_b0:
    .long	FUN_8c202880
    .balign 32
    .size FUN_8c2024c0,.-FUN_8c2024c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202680,"ax",@progbits
    .align 5
    .global FUN_8c202680
    .type FUN_8c202680,@function
FUN_8c202680:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    extu.w	r5,r10
    mov.w	.LFUN_8c202680_5c,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c202680_60,r1
    mov	r2,r9
    add	r1,r9
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    mov	r1,r8
    add	#-1,r8
    cmp/pz	r8
    bf	.LFUN_8c202680_48
    mov.l	.LFUN_8c202680_64,r11
.LFUN_8c202680_2a:
    mov.l	@r11,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r9),r4
    jsr	@r1
    nop
    cmp/eq	r10,r0
    bf	.LFUN_8c202680_42
    mov	r8,r0
    bra	.LFUN_8c202680_4a
    nop
.LFUN_8c202680_42:
    add	#-1,r8
    cmp/pz	r8
    bt	.LFUN_8c202680_2a
.LFUN_8c202680_48:
    mov	#-1,r0
.LFUN_8c202680_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c202680_5c:
    .short	0x0154
    nop
.LFUN_8c202680_60:
    .long	_DAT_8c317300
.LFUN_8c202680_64:
    .long	_DAT_8c317da0
    .balign 32
    .size FUN_8c202680,.-FUN_8c202680
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202700,"ax",@progbits
    .align 5
    .global FUN_8c202700
    .type FUN_8c202700,@function
FUN_8c202700:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c202700_78,r12
    mov.l	.LFUN_8c202700_7c,r11
    mov.l	.LFUN_8c202700_80,r10
.LFUN_8c202700_18:
    mov	r9,r4
    mov.l	.LFUN_8c202700_84,r5
    jsr	@r12
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.LFUN_8c202700_2c
    mov	#-1,r0
    bra	.LFUN_8c202700_62
    nop
.LFUN_8c202700_2c:
    extu.w	r8,r5
    mov	r9,r4
    jsr	@r11
    nop
    cmp/pz	r0
    bt	.LFUN_8c202700_60
    mov	r9,r4
    mov	r8,r5
    mov.l	.LFUN_8c202700_88,r6
    jsr	@r10
    nop
    bra	.LFUN_8c202700_18
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202700_60:
    mov	r8,r0
.LFUN_8c202700_62:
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
    nop
.LFUN_8c202700_78:
    .long	FUN_8c202680
.LFUN_8c202700_7c:
    .long	FUN_8c2027a0
.LFUN_8c202700_80:
    .long	FUN_8c202840
.LFUN_8c202700_84:
    .long	0x0000fffc
.LFUN_8c202700_88:
    .long	0x0000fffa
    .balign 32
    .size FUN_8c202700,.-FUN_8c202700
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2027a0,"ax",@progbits
    .align 5
    .global FUN_8c2027a0
    .type FUN_8c2027a0,@function
FUN_8c2027a0:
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
    extu.w	r5,r10
    mov.w	.LFUN_8c2027a0_80,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_8c2027a0_84,r1
    mov	r2,r9
    add	r1,r9
    mov	#0,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_8c2027a0_68
    mov.l	.LFUN_8c2027a0_88,r13
    mov.w	.LFUN_8c2027a0_82,r12
.LFUN_8c2027a0_30:
    mov	r11,r4
    mov	r8,r5
    jsr	@r13
    nop
    mov	r0,r2
    mov.b	@r2,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_8c2027a0_46
    cmp/eq	r12,r0
    bf	.LFUN_8c2027a0_5e
.LFUN_8c2027a0_46:
    mov.l	.LFUN_8c2027a0_8c,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    mov	r2,r4
    mov	#2,r5
    jsr	@r1
    nop
    cmp/eq	r0,r10
    bf	.LFUN_8c2027a0_5e
    mov	#-1,r0
    bra	.LFUN_8c2027a0_6a
    nop
.LFUN_8c2027a0_5e:
    add	#1,r8
    mov.l	@(28,r9),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_8c2027a0_30
.LFUN_8c2027a0_68:
    mov	r10,r0
.LFUN_8c2027a0_6a:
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
.LFUN_8c2027a0_80:
    .short	0x0154
.LFUN_8c2027a0_82:
    .short	0x00cc
.LFUN_8c2027a0_84:
    .long	_DAT_8c317300
.LFUN_8c2027a0_88:
    .long	FUN_8c2029c0
.LFUN_8c2027a0_8c:
    .long	_DAT_8c317da0
    .balign 32
    .size FUN_8c2027a0,.-FUN_8c2027a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202840,"ax",@progbits
    .align 5
    .global FUN_8c202840
    .type FUN_8c202840,@function
FUN_8c202840:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    extu.w	r6,r6
    mov.w	.LFUN_8c202840_32,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c202840_34,r1
    add	r1,r2
    mov.l	@(28,r2),r1
    mov.l	@r1,r1
    cmp/gt	r1,r5
    bt	.LFUN_8c202840_28
    mov.l	.LFUN_8c202840_38,r1
    mov.l	@r1,r1
    add	r5,r5
    mov.l	@(16,r1),r1
    mov.l	@(36,r2),r4
    jsr	@r1
    nop
.LFUN_8c202840_28:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202840_32:
    .short	0x0154
.LFUN_8c202840_34:
    .long	_DAT_8c317300
.LFUN_8c202840_38:
    .long	_DAT_8c317da0
    .balign 32
    .size FUN_8c202840,.-FUN_8c202840
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202880,"ax",@progbits
    .align 5
    .global FUN_8c202880
    .type FUN_8c202880,@function
FUN_8c202880:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c202880_28,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c202880_2c,r1
    add	r1,r2
    mov.l	.LFUN_8c202880_30,r1
    mov.l	@r1,r1
    add	r5,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r2),r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202880_28:
    .short	0x0154
    nop
.LFUN_8c202880_2c:
    .long	_DAT_8c317300
.LFUN_8c202880_30:
    .long	_DAT_8c317da0
    .balign 32
    .size FUN_8c202880,.-FUN_8c202880
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2029c0,"ax",@progbits
    .align 5
    .global FUN_8c2029c0
    .type FUN_8c2029c0,@function
FUN_8c2029c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c2029c0_22,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c2029c0_24,r1
    add	r1,r2
    mov	#32,r1
    mul.l	r1,r5
    sts	macl,r3
    mov.l	@(40,r2),r1
    mov	r3,r0
    add	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2029c0_22:
    .short	0x0154
.LFUN_8c2029c0_24:
    .long	_DAT_8c317300
    .balign 32
    .size FUN_8c2029c0,.-FUN_8c2029c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202a00,"ax",@progbits
    .align 5
    .global FUN_8c202a00
    .type FUN_8c202a00,@function
FUN_8c202a00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c202a00_20,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c202a00_24,r3
    mov	#-4,r1
    mov	r5,r0
    shad	r1,r0
    add	r3,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202a00_20:
    .short	0x0154
    nop
.LFUN_8c202a00_24:
    .long	_DAT_8c317348
    .balign 32
    .size FUN_8c202a00,.-FUN_8c202a00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202a40,"ax",@progbits
    .align 5
    .global FUN_8c202a40
    .type FUN_8c202a40,@function
FUN_8c202a40:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c202a40_40,r0
    mov	#0,r2
    mov.l	.LFUN_8c202a40_44,r1
    mov.l	@r1,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c202a40_2c
    mov	#1,r7
    mov.l	.LFUN_8c202a40_44,r1
    mov.l	@r1,r3
.LFUN_8c202a40_16:
    mov.b	@r0,r1
    tst	r1,r1
    bf	.LFUN_8c202a40_24
    mov.b	r7,@r0
    mov.l	r2,@(12,r0)
    bra	.LFUN_8c202a40_34
    nop
.LFUN_8c202a40_24:
    add	#1,r2
    add	#72,r0
    cmp/ge	r3,r2
    bf	.LFUN_8c202a40_16
.LFUN_8c202a40_2c:
    mov.l	.LFUN_8c202a40_48,r2
    mov.w	.LFUN_8c202a40_3c,r1
    mov.l	r1,@r2
    mov	#0,r0
.LFUN_8c202a40_34:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202a40_3c:
    .short	0xff07
    nop
.LFUN_8c202a40_40:
    .long	_DAT_8c2be7bc
.LFUN_8c202a40_44:
    .long	_DAT_8c2be9fc
.LFUN_8c202a40_48:
    .long	_DAT_8c2bea00
    .balign 32
    .size FUN_8c202a40,.-FUN_8c202a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202ae0,"ax",@progbits
    .align 5
    .global FUN_8c202ae0
    .type FUN_8c202ae0,@function
FUN_8c202ae0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r10
    mov.w	.LFUN_8c202ae0_c0,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_8c202ae0_c8,r1
    mov	r2,r12
    add	r1,r12
    mov.l	.LFUN_8c202ae0_cc,r1
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c202ae0_34
    mov.w	.LFUN_8c202ae0_c2,r0
    bra	.LFUN_8c202ae0_a8
    nop
.LFUN_8c202ae0_34:
    mov.l	.LFUN_8c202ae0_d0,r1
    mov	r10,r4
    mov	r0,r5
    jsr	@r1
    nop
    mov.l	@(12,r14),r8
    mov.l	@(28,r12),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_8c202ae0_4e
.LFUN_8c202ae0_48:
    mov.w	.LFUN_8c202ae0_c4,r0
    bra	.LFUN_8c202ae0_a8
    nop
.LFUN_8c202ae0_4e:
    mov	#0,r9
    mov.l	@(40,r14),r1
    cmp/ge	r1,r9
    bt	.LFUN_8c202ae0_a6
    mov.l	.LFUN_8c202ae0_d4,r13
    mov.l	.LFUN_8c202ae0_d8,r11
.LFUN_8c202ae0_5a:
    mov	r10,r4
    mov	r8,r5
    jsr	@r13
    nop
    mov.l	@(40,r14),r1
    add	#-1,r1
    cmp/eq	r1,r9
    bf	.LFUN_8c202ae0_80
    cmp/eq	r11,r0
    bt	.LFUN_8c202ae0_9c
    bra	.LFUN_8c202ae0_48
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202ae0_80:
    cmp/eq	r8,r0
    bt	.LFUN_8c202ae0_48
    cmp/eq	r11,r0
    bt	.LFUN_8c202ae0_48
    mov.l	.LFUN_8c202ae0_dc,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c202ae0_48
    add	#3,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c202ae0_48
    mov.l	@(28,r12),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r0
    bt	.LFUN_8c202ae0_48
.LFUN_8c202ae0_9c:
    mov	r0,r8
    add	#1,r9
    mov.l	@(40,r14),r1
    cmp/ge	r1,r9
    bf	.LFUN_8c202ae0_5a
.LFUN_8c202ae0_a6:
    mov	#0,r0
.LFUN_8c202ae0_a8:
    add	#44,r14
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
.LFUN_8c202ae0_c0:
    .short	0x0154
.LFUN_8c202ae0_c2:
    .short	0xff05
.LFUN_8c202ae0_c4:
    .short	0xff41
    nop
.LFUN_8c202ae0_c8:
    .long	_DAT_8c317300
.LFUN_8c202ae0_cc:
    .long	FUN_8c202160
.LFUN_8c202ae0_d0:
    .long	FUN_8c2029c0
.LFUN_8c202ae0_d4:
    .long	FUN_8c202880
.LFUN_8c202ae0_d8:
    .long	0x0000fffa
.LFUN_8c202ae0_dc:
    .long	0x0000fffc
    .size FUN_8c202ae0,.-FUN_8c202ae0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202bc0,"ax",@progbits
    .align 5
    .global FUN_8c202bc0
    .type FUN_8c202bc0,@function
FUN_8c202bc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c202bc0_28,r1
    mov.l	@r1,r1
    dmulu.l	r1,r4
    sts	mach,r1
    shlr2	r1
    shlr	r1
    mov	#10,r2
    mul.l	r2,r1
    sts	macl,r2
    sub	r2,r4
    shll2	r1
    shll2	r1
    add	r4,r1
    extu.b	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202bc0_28:
    .long	_DAT_8c23cc48+16
    .balign 32
    .size FUN_8c202bc0,.-FUN_8c202bc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202c20,"ax",@progbits
    .align 5
    .global FUN_8c202c20
    .type FUN_8c202c20,@function
FUN_8c202c20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	@r9,r4
    extu.w	r4,r4
    mov	#100,r5
    mov.l	.LFUN_8c202c20_bc,r11
    jsr	@r11
    nop
    sts	fpul,r2
    mov.l	.LFUN_8c202c20_c0,r10
    extu.w	r2,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r12
    mov.w	@r12+,r2
    extu.w	r2,r2
    mov	r2,r4
    mov	#100,r5
    jsr	@r11
    nop
    sts	fpul,r3
    mov	#100,r1
    mul.l	r1,r3
    sts	macl,r1
    sub	r1,r2
    extu.w	r2,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov.b	@r12,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#3,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#4,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#5,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov	r9,r1
    add	#6,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r10
    nop
    mov.b	r0,@r8
    add	#1,r8
    mov.l	.LFUN_8c202c20_c4,r1
    add	#7,r9
    mov.b	@r9,r0
    and	#7,r0
    mov.b	@(r0,r1),r1
    mov.b	r1,@r8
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
.LFUN_8c202c20_bc:
    .long	___udivsi3_i4
.LFUN_8c202c20_c0:
    .long	FUN_8c202bc0
.LFUN_8c202c20_c4:
    .long	_DAT_8c23cc48+20
    .balign 32
    .size FUN_8c202c20,.-FUN_8c202c20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202d00,"ax",@progbits
    .align 5
    .global FUN_8c202d00
    .type FUN_8c202d00,@function
FUN_8c202d00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r8
    mov	r8,r11
    mov.b	@r11+,r4
    mov.l	.LFUN_8c202d00_b0,r9
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r0,r12
    mov.b	@r11,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	#100,r1
    mulu.w	r1,r12
    sts	macl,r1
    add	r0,r1
    mov.w	r1,@r10
    mov	r8,r1
    add	#2,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#2,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#3,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#3,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#4,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#5,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#5,r1
    mov.b	r0,@r1
    mov	r8,r1
    add	#6,r1
    mov.b	@r1,r4
    extu.b	r4,r4
    jsr	@r9
    nop
    mov	r10,r1
    add	#6,r1
    mov.b	r0,@r1
    add	#7,r10
    mov.l	.LFUN_8c202d00_b4,r1
    add	#7,r8
    mov.b	@r8,r0
    and	#7,r0
    mov.b	@(r0,r1),r1
    mov.b	r1,@r10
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
.LFUN_8c202d00_b0:
    .long	FUN_8c202c00
.LFUN_8c202d00_b4:
    .long	_DAT_8c23cc48+28
    .balign 32
    .size FUN_8c202d00,.-FUN_8c202d00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202dc0,"ax",@progbits
    .align 5
    .global FUN_8c202dc0
    .type FUN_8c202dc0,@function
FUN_8c202dc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(28,r4),r3
    mov.l	@r3,r1
    add	#-1,r1
    mov.w	.LFUN_8c202dc0_130,r2
    cmp/hi	r2,r1
    bt	.LFUN_8c202dc0_7c
    mov.l	@r3,r2
    mov.l	@(8,r3),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@(12,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@r3,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c202dc0_7c
    mov.l	@(20,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@r3,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c202dc0_7c
    mov.l	@(52,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_7c
    mov.l	@r3,r1
    cmp/gt	r1,r2
    bt	.LFUN_8c202dc0_7c
    mov.l	@(56,r3),r2
    cmp/pz	r2
    bf	.LFUN_8c202dc0_120
    mov.l	@r3,r1
    cmp/gt	r1,r2
    bt	.LFUN_8c202dc0_120
    mov.l	.LFUN_8c202dc0_13c,r1
    mov.l	@r1,r1
    mov.l	@(8,r1),r1
    tst	r1,r1
    bf	.LFUN_8c202dc0_6a
    mov	r4,r1
    add	#16,r1
    mov.w	@r1,r2
    mov.l	@(16,r3),r1
    cmp/ge	r1,r2
    bf	.LFUN_8c202dc0_120
    mov	r4,r1
    add	#18,r1
    mov.w	@r1,r2
    mov.l	@(24,r3),r1
    cmp/ge	r1,r2
    bf	.LFUN_8c202dc0_120
.LFUN_8c202dc0_6a:
    mov.l	@r3,r2
    mov.w	.LFUN_8c202dc0_132,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_c0
    cmp/gt	r1,r2
    bt	.LFUN_8c202dc0_80
    mov.w	.LFUN_8c202dc0_134,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_a0
.LFUN_8c202dc0_7c:
    bra	.LFUN_8c202dc0_120
    nop
.LFUN_8c202dc0_80:
    mov.w	.LFUN_8c202dc0_136,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_e0
    mov.w	.LFUN_8c202dc0_138,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c202dc0_100
    bra	.LFUN_8c202dc0_120
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202dc0_a0:
    mov	#0,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202dc0_c0:
    mov	#1,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202dc0_e0:
    mov	#2,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202dc0_100:
    mov	#3,r1
    mov.l	r1,@(4,r4)
    bra	.LFUN_8c202dc0_126
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c202dc0_120:
    mov	#-1,r0
    bra	.LFUN_8c202dc0_128
    nop
.LFUN_8c202dc0_126:
    mov	#0,r0
.LFUN_8c202dc0_128:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c202dc0_130:
    .short	0x07fe
.LFUN_8c202dc0_132:
    .short	0x01ff
.LFUN_8c202dc0_134:
    .short	0x00ff
.LFUN_8c202dc0_136:
    .short	0x03ff
.LFUN_8c202dc0_138:
    .short	0x07ff
    nop
.LFUN_8c202dc0_13c:
    .long	_DAT_8c317da0
    .size FUN_8c202dc0,.-FUN_8c202dc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c202f00,"ax",@progbits
    .align 5
    .global FUN_8c202f00
    .type FUN_8c202f00,@function
FUN_8c202f00:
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
    mov.w	.LFUN_8c202f00_7c,r2
    mul.l	r2,r10
    sts	macl,r1
    mov.l	.LFUN_8c202f00_80,r3
    mov	r1,r11
    add	r3,r11
    mov	r5,r9
    sts	macl,r2
    add	r3,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#96,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_8c202f00_84,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r8
    bt	.LFUN_8c202f00_64
    mov.l	.LFUN_8c202f00_88,r13
    mov.w	.LFUN_8c202f00_7e,r12
.LFUN_8c202f00_48:
    mov	r10,r4
    mov	r8,r5
    mov	r9,r6
    jsr	@r13
    nop
    cmp/pz	r0
    bf	.LFUN_8c202f00_66
    add	r12,r9
    add	#1,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    add	#1,r1
    cmp/ge	r1,r8
    bf	.LFUN_8c202f00_48
.LFUN_8c202f00_64:
    mov	#0,r0
.LFUN_8c202f00_66:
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
.LFUN_8c202f00_7c:
    .short	0x0154
.LFUN_8c202f00_7e:
    .short	0x0200
.LFUN_8c202f00_80:
    .long	_DAT_8c317300
.LFUN_8c202f00_84:
    .long	_DAT_8c265980
.LFUN_8c202f00_88:
    .long	FUN_8c206a20
    .balign 32
    .size FUN_8c202f00,.-FUN_8c202f00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2036e0,"ax",@progbits
    .align 5
    .global FUN_8c2036e0
    .type FUN_8c2036e0,@function
FUN_8c2036e0:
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
    mov	r5,r11
    mov.l	@(40,r8),r12
    mov	r8,r2
    add	#64,r2
    mov.l	@(56,r8),r1
    mov.l	r1,@(0,r2)
    mov	#0,r10
    cmp/hs	r11,r10
    bt	.LFUN_8c2036e0_62
    mov	r8,r9
    add	#64,r9
    mov.l	.LFUN_8c2036e0_7c,r13
.LFUN_8c2036e0_2c:
    mov.l	@(0,r9),r1
    mov.l	.LFUN_8c2036e0_80,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c2036e0_40
    mov.l	@(52,r8),r1
    tst	r1,r1
    bf	.LFUN_8c2036e0_46
    mov	#0,r0
    bra	.LFUN_8c2036e0_64
    nop
.LFUN_8c2036e0_40:
    mov.l	@(52,r8),r1
    tst	r1,r1
    bf	.LFUN_8c2036e0_4c
.LFUN_8c2036e0_46:
    mov.l	.LFUN_8c2036e0_84,r0
    bra	.LFUN_8c2036e0_64
    nop
.LFUN_8c2036e0_4c:
    mov.l	@(0,r9),r5
    mov	r12,r4
    jsr	@r13
    nop
    mov.l	r0,@(0,r9)
    mov.l	@(52,r8),r1
    add	#-1,r1
    mov.l	r1,@(52,r8)
    add	#1,r10
    cmp/hs	r11,r10
    bf	.LFUN_8c2036e0_2c
.LFUN_8c2036e0_62:
    mov.l	@(52,r8),r0
.LFUN_8c2036e0_64:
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
.LFUN_8c2036e0_7c:
    .long	FUN_8c202880
.LFUN_8c2036e0_80:
    .long	0x0000fffa
.LFUN_8c2036e0_84:
    .long	0xffff0000
    .balign 32
    .size FUN_8c2036e0,.-FUN_8c2036e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c203cc0,"ax",@progbits
    .align 5
    .global FUN_8c203cc0
    .type FUN_8c203cc0,@function
FUN_8c203cc0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov	r6,r10
    mov.w	.LFUN_8c203cc0_72,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c203cc0_78,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c203cc0_60
    mov.l	.LFUN_8c203cc0_7c,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c203cc0_60
    mov.w	.LFUN_8c203cc0_72,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c203cc0_80,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c203cc0_60
    mov.l	.LFUN_8c203cc0_84,r1
    mov	r8,r4
    mov	r9,r5
    mov	r10,r6
    mov	#0,r7
    jsr	@r1
    nop
    bra	.LFUN_8c203cc0_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c203cc0_60:
    mov.w	.LFUN_8c203cc0_74,r0
.LFUN_8c203cc0_62:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c203cc0_72:
    .short	0x0154
.LFUN_8c203cc0_74:
    .short	0xff01
    nop
.LFUN_8c203cc0_78:
    .long	_DAT_8c317302
.LFUN_8c203cc0_7c:
    .long	FUN_8c207720
.LFUN_8c203cc0_80:
    .long	_DAT_8c317308
.LFUN_8c203cc0_84:
    .long	FUN_8c206e20
    .balign 32
    .size FUN_8c203cc0,.-FUN_8c203cc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c203de0,"ax",@progbits
    .align 5
    .global FUN_8c203de0
    .type FUN_8c203de0,@function
FUN_8c203de0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_8c203de0_70,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c203de0_74,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c203de0_60
    mov.l	.LFUN_8c203de0_78,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c203de0_60
    mov.w	.LFUN_8c203de0_70,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_8c203de0_7c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c203de0_60
    mov.l	.LFUN_8c203de0_80,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    bra	.LFUN_8c203de0_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c203de0_60:
    mov.w	.LFUN_8c203de0_72,r0
.LFUN_8c203de0_62:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c203de0_70:
    .short	0x0154
.LFUN_8c203de0_72:
    .short	0xff01
.LFUN_8c203de0_74:
    .long	_DAT_8c317302
.LFUN_8c203de0_78:
    .long	FUN_8c207720
.LFUN_8c203de0_7c:
    .long	_DAT_8c317308
.LFUN_8c203de0_80:
    .long	FUN_8c206d60
    .balign 32, 0
    .size FUN_8c203de0,.-FUN_8c203de0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c204300,"ax",@progbits
    .align 5
    .global FUN_8c204300
    .type FUN_8c204300,@function
FUN_8c204300:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	#0,r0
    mov	#0,r3
    cmp/hs	r5,r0
    bt	.LFUN_8c204300_3c
    mov.l	.LFUN_8c204300_4c,r4
    mov.w	.LFUN_8c204300_48,r6
    mov	#7,r7
.LFUN_8c204300_16:
    mov.b	@r8+,r1
    shll8	r1
    xor	r1,r0
    mov	#0,r2
.LFUN_8c204300_1e:
    tst	r4,r0
    bt	.LFUN_8c204300_2e
    mov	r0,r1
    add	r1,r1
    mov	r1,r0
    xor	r6,r0
    bra	.LFUN_8c204300_30
    nop
.LFUN_8c204300_2e:
    add	r0,r0
.LFUN_8c204300_30:
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c204300_1e
    add	#1,r3
    cmp/hs	r5,r3
    bf	.LFUN_8c204300_16
.LFUN_8c204300_3c:
    extu.w	r0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c204300_48:
    .short	0x1021
    nop
.LFUN_8c204300_4c:
    .long	0x00008000
    .balign 32, 0
    .size FUN_8c204300,.-FUN_8c204300
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c204420,"ax",@progbits
    .align 5
    .global FUN_8c204420
    .type FUN_8c204420,@function
FUN_8c204420:
    mov.l	r14,@-r15
    mov	r15,r14
    cmp/pl	r5
    bf	.LFUN_8c204420_14
    mov	#-1,r1
.LFUN_8c204420_a:
    mov.b	r1,@r4
    add	#1,r4
    add	#-1,r5
    cmp/pl	r5
    bt	.LFUN_8c204420_a
.LFUN_8c204420_14:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c204420,.-FUN_8c204420
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c204500,"ax",@progbits
    .align 5
    .global FUN_8c204500
    .type FUN_8c204500,@function
FUN_8c204500:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r8
    mov	r8,r2
    add	#2,r2
    mov	#60,r3
    mov.w	.LFUN_8c204500_5c,r7
.LFUN_8c204500_12:
    mov.b	@r2+,r1
    extu.b	r1,r1
    cmp/eq	r7,r1
    bf	.LFUN_8c204500_38
    add	#-1,r3
    cmp/pl	r3
    bt	.LFUN_8c204500_12
    mov.l	.LFUN_8c204500_60,r1
    mov	#62,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r8,r1
    add	#62,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    extu.w	r0,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c204500_3e
.LFUN_8c204500_38:
    mov	#0,r0
    bra	.LFUN_8c204500_50
    nop
.LFUN_8c204500_3e:
    mov	r8,r2
    mov	#64,r3
    mov	#-1,r1
.LFUN_8c204500_44:
    mov.b	r1,@r2
    add	#1,r2
    add	#-1,r3
    cmp/pl	r3
    bt	.LFUN_8c204500_44
    mov	#1,r0
.LFUN_8c204500_50:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c204500_5c:
    .short	0x00ff
    nop
.LFUN_8c204500_60:
    .long	FUN_8c204ec0
    .balign 32
    .size FUN_8c204500,.-FUN_8c204500
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c204580,"ax",@progbits
    .align 5
    .global FUN_8c204580
    .type FUN_8c204580,@function
FUN_8c204580:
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
    mov.l	@(4,r11),r8
    mov.l	@(12,r11),r12
    mov.l	.LFUN_8c204580_f8,r1
    mov	r8,r4
    mov	r12,r5
    mov	#64,r6
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bt	.LFUN_8c204580_e2
    mov.l	@(20,r11),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r1
    shld	r1,r9
    mov	r12,r5
    add	r9,r5
    mov.l	@(24,r11),r6
    shld	r1,r6
    mov.l	.LFUN_8c204580_f8,r1
    mov	r8,r4
    add	r9,r4
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bt	.LFUN_8c204580_e2
    mov.l	@(24,r11),r5
    mov.l	.LFUN_8c204580_fc,r1
    mov	r12,r4
    add	r9,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	r10,@(16,r11)
    mov	r8,r9
    add	#64,r9
    mov	r11,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c204580_e0
    mov	r11,r8
    add	#52,r8
    mov.l	.LFUN_8c204580_100,r13
    bra	.LFUN_8c204580_ba
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204580_80:
    mov	#62,r4
    mov	r8,r5
    mov.l	.LFUN_8c204580_104,r1
    jsr	@r1
    nop
    mov	r8,r1
    add	#62,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    extu.w	r0,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c204580_b6
    mov.w	@r8,r1
    extu.w	r1,r2
    mov.l	@(20,r11),r1
    cmp/ge	r1,r2
    bt	.LFUN_8c204580_b6
    mov	r2,r1
    add	#1,r1
    mov	#6,r2
    shld	r2,r1
    mov	r12,r5
    add	r1,r5
    mov	r8,r4
    mov	#64,r6
    jsr	@r13
    nop
.LFUN_8c204580_b6:
    add	#64,r9
    add	#-1,r10
.LFUN_8c204580_ba:
    cmp/pl	r10
    bf	.LFUN_8c204580_d8
    mov	r9,r4
    mov	r8,r5
    mov	#64,r6
    mov.l	.LFUN_8c204580_f8,r1
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bt	.LFUN_8c204580_e2
    mov.w	@r8,r1
    extu.w	r1,r1
    mov.l	.LFUN_8c204580_108,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c204580_80
.LFUN_8c204580_d8:
    mov	#0,r0
    bra	.LFUN_8c204580_e2
    nop
    nop
.LFUN_8c204580_e0:
    mov	#-6,r0
.LFUN_8c204580_e2:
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
.LFUN_8c204580_f8:
    .long	_syBtFlRead
.LFUN_8c204580_fc:
    .long	FUN_8c204440
.LFUN_8c204580_100:
    .long	FUN_8c2043a0
.LFUN_8c204580_104:
    .long	FUN_8c204ec0
.LFUN_8c204580_108:
    .long	0x0000ffff
    .balign 32
    .size FUN_8c204580,.-FUN_8c204580
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2046a0,"ax",@progbits
    .align 5
    .global FUN_8c2046a0
    .type FUN_8c2046a0,@function
FUN_8c2046a0:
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
    mov.l	@(4,r11),r12
    mov	r11,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2046a0_c0
    mov.l	@(12,r11),r10
    mov	r12,r9
    mov	r10,r5
    add	#64,r10
    mov.l	.LFUN_8c2046a0_d8,r1
    mov	r12,r4
    mov	#64,r6
    jsr	@r1
    nop
    cmp/eq	#64,r0
    bf	.LFUN_8c2046a0_a8
    add	#64,r9
    mov	#0,r13
    mov.l	@(20,r11),r8
    cmp/pl	r8
    bf	.LFUN_8c2046a0_74
.LFUN_8c2046a0_40:
    mov.w	@r10,r1
    extu.w	r1,r1
    mov.l	.LFUN_8c2046a0_dc,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c2046a0_6c
    mov	r11,r4
    mov	r10,r5
    mov.l	.LFUN_8c2046a0_e0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c2046a0_6c
    mov	r9,r4
    mov	r10,r5
    mov	#64,r6
    mov.l	.LFUN_8c2046a0_d8,r2
    jsr	@r2
    nop
    cmp/eq	#64,r0
    bf	.LFUN_8c2046a0_a8
    add	#64,r9
    add	#1,r13
.LFUN_8c2046a0_6c:
    add	#64,r10
    add	#-1,r8
    cmp/pl	r8
    bt	.LFUN_8c2046a0_40
.LFUN_8c2046a0_74:
    mov.l	@(20,r11),r8
    add	#1,r8
    mov	#6,r9
    shld	r9,r8
    mov.l	@(24,r11),r6
    mov.l	.LFUN_8c2046a0_e4,r1
    mov	r13,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	@(24,r11),r6
    shld	r9,r6
    mov.l	.LFUN_8c2046a0_d8,r1
    mov	r12,r4
    add	r8,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	@(24,r11),r1
    shld	r9,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c2046a0_a8
    mov.l	r13,@(16,r11)
    mov	#0,r0
    bra	.LFUN_8c2046a0_c2
    nop
.LFUN_8c2046a0_a8:
    mov	#-2,r0
    bra	.LFUN_8c2046a0_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2046a0_c0:
    mov	#-6,r0
.LFUN_8c2046a0_c2:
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
.LFUN_8c2046a0_d8:
    .long	_syBtFlWrite
.LFUN_8c2046a0_dc:
    .long	0x0000ffff
.LFUN_8c2046a0_e0:
    .long	FUN_8c204500
.LFUN_8c2046a0_e4:
    .long	FUN_8c204480
    .balign 32
    .size FUN_8c2046a0,.-FUN_8c2046a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2047a0,"ax",@progbits
    .align 5
    .global FUN_8c2047a0
    .type FUN_8c2047a0,@function
FUN_8c2047a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r10,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2047a0_e0
    mov	r10,r11
    add	#52,r11
    mov	r10,r1
    add	#40,r1
    mov.w	@r1,r1
    mov.w	r1,@r11
    mov	r10,r5
    add	#54,r5
    mov.l	.LFUN_8c2047a0_f4,r1
    mov.l	@(48,r10),r4
    mov	#60,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c2047a0_f8,r1
    mov	#62,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r10,r1
    add	#114,r1
    mov.w	r0,@r1
    mov.l	@(40,r10),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r1
    shld	r1,r9
    mov.l	@(12,r10),r1
    mov	r9,r5
    add	r1,r5
    mov.l	.LFUN_8c2047a0_fc,r1
    mov	r11,r4
    mov	#64,r6
    jsr	@r1
    nop
    mov.l	@(16,r10),r2
    mov.l	@(20,r10),r1
    cmp/ge	r1,r2
    bf	.LFUN_8c2047a0_6c
    mov	#-10,r0
    bra	.LFUN_8c2047a0_e2
    nop
.LFUN_8c2047a0_6c:
    mov.l	@(20,r10),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r8
    shld	r8,r9
    mov.l	@(16,r10),r4
    mov.l	@(12,r10),r1
    mov	r9,r5
    add	r1,r5
    mov.l	@(24,r10),r6
    mov.l	.LFUN_8c2047a0_100,r1
    add	#1,r4
    jsr	@r1
    nop
    mov.l	@(4,r10),r2
    mov.l	@(12,r10),r1
    mov	r9,r5
    add	r1,r5
    mov.l	@(24,r10),r6
    shld	r8,r6
    mov.l	.LFUN_8c2047a0_104,r1
    mov	r9,r4
    add	r2,r4
    jsr	@r1
    nop
    mov.l	@(24,r10),r1
    shld	r8,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c2047a0_c8
    mov.l	@(16,r10),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r2
    shld	r2,r9
    add	#1,r1
    mov.l	r1,@(16,r10)
    mov.l	@(4,r10),r1
    mov.l	.LFUN_8c2047a0_104,r2
    mov	r9,r4
    add	r1,r4
    mov	r11,r5
    mov	#64,r6
    jsr	@r2
    nop
    cmp/eq	#64,r0
    bt	.LFUN_8c2047a0_ce
.LFUN_8c2047a0_c8:
    mov	#-2,r0
    bra	.LFUN_8c2047a0_e2
    nop
.LFUN_8c2047a0_ce:
    mov	#0,r0
    bra	.LFUN_8c2047a0_e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2047a0_e0:
    mov	#-6,r0
.LFUN_8c2047a0_e2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2047a0_f4:
    .long	FUN_8c2043e0
.LFUN_8c2047a0_f8:
    .long	FUN_8c204ec0
.LFUN_8c2047a0_fc:
    .long	FUN_8c2043a0
.LFUN_8c2047a0_100:
    .long	FUN_8c204480
.LFUN_8c2047a0_104:
    .long	_syBtFlWrite
    .balign 32
    .size FUN_8c2047a0,.-FUN_8c2047a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2048c0,"ax",@progbits
    .align 5
    .global FUN_8c2048c0
    .type FUN_8c2048c0,@function
FUN_8c2048c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2048c0_80
    mov.l	@(40,r4),r1
    add	#1,r1
    mov	#6,r2
    mov	r1,r10
    shld	r2,r10
    mov.l	@(12,r4),r9
    mov	r10,r8
    add	r9,r8
    mov.l	@(48,r4),r5
    mov.l	.LFUN_8c2048c0_94,r1
    mov	r8,r4
    add	#2,r4
    mov	#60,r6
    jsr	@r1
    nop
    mov	r10,r0
    mov.w	@(r0,r9),r1
    extu.w	r1,r1
    mov.l	.LFUN_8c2048c0_98,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c2048c0_5e
    mov.l	.LFUN_8c2048c0_9c,r1
    mov	#62,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r8,r1
    add	#62,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    extu.w	r0,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c2048c0_5e
    mov	#-4,r0
    bra	.LFUN_8c2048c0_82
    nop
.LFUN_8c2048c0_5e:
    mov	#0,r0
    bra	.LFUN_8c2048c0_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2048c0_80:
    mov	#-6,r0
.LFUN_8c2048c0_82:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2048c0_94:
    .long	FUN_8c2043e0
.LFUN_8c2048c0_98:
    .long	0x0000ffff
.LFUN_8c2048c0_9c:
    .long	FUN_8c204ec0
    .size FUN_8c2048c0,.-FUN_8c2048c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c204960,"ax",@progbits
    .align 5
    .global FUN_8c204960
    .type FUN_8c204960,@function
FUN_8c204960:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	@(36,r8),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c204960_60
    mov	#1,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c204960_20
    tst	r0,r0
    bt	.LFUN_8c204960_40
    bra	.LFUN_8c204960_a0
    nop
    nop
.LFUN_8c204960_20:
    cmp/eq	#2,r0
    bt	.LFUN_8c204960_80
    bra	.LFUN_8c204960_a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204960_40:
    mov.l	.LFUN_8c204960_b0,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/eq	#-10,r0
    bf	.LFUN_8c204960_a2
    mov	#1,r1
    mov.l	r1,@(36,r8)
    mov	r1,r0
    bra	.LFUN_8c204960_a2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204960_60:
    mov.l	.LFUN_8c204960_b4,r1
    mov.l	@(4,r8),r4
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bf	.LFUN_8c204960_72
    mov	#-3,r0
    bra	.LFUN_8c204960_a2
    nop
.LFUN_8c204960_72:
    mov	#2,r1
    mov.l	r1,@(36,r8)
    mov	#1,r0
    bra	.LFUN_8c204960_a2
    nop
    nop
    nop
.LFUN_8c204960_80:
    mov.l	.LFUN_8c204960_b8,r1
    mov	r8,r4
    jsr	@r1
    nop
    bra	.LFUN_8c204960_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204960_a0:
    mov	#-2,r0
.LFUN_8c204960_a2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c204960_b0:
    .long	FUN_8c2047a0
.LFUN_8c204960_b4:
    .long	_syBtFlDeleteSct
.LFUN_8c204960_b8:
    .long	FUN_8c2046a0
    .balign 32
    .size FUN_8c204960,.-FUN_8c204960
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c204ec0,"ax",@progbits
    .align 5
    .global FUN_8c204ec0
    .type FUN_8c204ec0,@function
FUN_8c204ec0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c204ec0_38,r0
    add	#-1,r4
    cmp/pz	r4
    bf	.LFUN_8c204ec0_2c
    mov.l	.LFUN_8c204ec0_3c,r7
.LFUN_8c204ec0_e:
    mov	r0,r3
    shll8	r3
    mov	r0,r2
    shlr8	r2
    mov.b	@r5+,r1
    extu.b	r1,r1
    xor	r1,r2
    mov	r2,r0
    add	r2,r0
    mov.w	@(r0,r7),r1
    xor	r1,r3
    extu.w	r3,r0
    add	#-1,r4
    cmp/pz	r4
    bt	.LFUN_8c204ec0_e
.LFUN_8c204ec0_2c:
    not	r0,r0
    extu.w	r0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c204ec0_38:
    .long	0x0000ffff
.LFUN_8c204ec0_3c:
    .long	_DAT_8c23cc9c+18
    .size FUN_8c204ec0,.-FUN_8c204ec0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c205000,"ax",@progbits
    .align 5
    .global FUN_8c205000
    .type FUN_8c205000,@function
FUN_8c205000:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c205000_2a,r6
    mov.l	.LFUN_8c205000_2c,r1
    mov.l	.LFUN_8c205000_30,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c205000_34,r1
    mov	#0,r2
    mov.l	r2,@r1
    mov.l	.LFUN_8c205000_38,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c205000_3c,r1
    mov.l	r2,@r1
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205000_2a:
    .short	0x1af8
.LFUN_8c205000_2c:
    .long	_memset
.LFUN_8c205000_30:
    .long	_DAT_8c2bfc7c
.LFUN_8c205000_34:
    .long	_DAT_8c2c1774
.LFUN_8c205000_38:
    .long	_DAT_8c2c1778
.LFUN_8c205000_3c:
    .long	_DAT_8c2c177c
    .size FUN_8c205000,.-FUN_8c205000
#endif

#endif
