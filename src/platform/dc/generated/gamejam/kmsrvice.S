#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c208c80,"ax",@progbits
    .align 5
    .global FUN_0c208c80
    .type FUN_0c208c80,@function
FUN_0c208c80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    mov	r6,r12
    exts.w	r4,r11
    mov	#31,r1
    and	r9,r1
    tst	r1,r1
    bt	.LFUN_0c208c80_3c
    mov	r9,r3
    add	#32,r3
    mov	r9,r2
    cmp/pz	r9
    bt	.LFUN_0c208c80_2a
    add	#31,r2
.LFUN_0c208c80_2a:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r9
    mov	r9,r1
    mov	r3,r9
    sub	r1,r9
.LFUN_0c208c80_3c:
    mov	#0,r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r0
    mov.l	.LFUN_0c208c80_168,r1
    mov.l	@(r0,r1),r3
    tst	r3,r3
    bt	.LFUN_0c208c80_64
    mov.l	.LFUN_0c208c80_16c,r1
    mov.l	@r1,r1
.LFUN_0c208c80_50:
    mov.l	@(16,r3),r2
    cmp/ge	r9,r2
    bf	.LFUN_0c208c80_5e
    cmp/gt	r2,r1
    bf	.LFUN_0c208c80_5e
    mov	r3,r10
    mov	r2,r1
.LFUN_0c208c80_5e:
    mov.l	@(8,r3),r3
    tst	r3,r3
    bf	.LFUN_0c208c80_50
.LFUN_0c208c80_64:
    tst	r10,r10
    bt	.LFUN_0c208c80_ec
    mov.l	@(16,r10),r1
    cmp/eq	r9,r1
    bf	.LFUN_0c208c80_e0
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r9
    mov.l	.LFUN_0c208c80_168,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_0c208c80_170,r1
    mov	r10,r6
    jsr	@r1
    nop
    lds	r9,macl
    sts	macl,r4
    mov	r8,r2
    add	#-8,r2
    sts	macl,r5
    add	#-4,r8
    add	r8,r5
    mov.l	.LFUN_0c208c80_174,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	r1,@(28,r12)
    mov.l	r12,@(20,r10)
    mov	#1,r1
    mov.w	r1,@r10
    tst	r11,r11
    bf	.LFUN_0c208c80_b4
    mov	#33,r1
    mov.w	r1,@r10
    bra	.LFUN_0c208c80_ba
    nop
.LFUN_0c208c80_b4:
    mov.w	@r10,r0
    or	#64,r0
    mov.w	r0,@r10
.LFUN_0c208c80_ba:
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_0c208c80_178,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
    bra	.LFUN_0c208c80_14a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c208c80_e0:
    mov.l	.LFUN_0c208c80_17c,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_0c208c80_f2
.LFUN_0c208c80_ec:
    mov	#3,r0
    bra	.LFUN_0c208c80_152
    nop
.LFUN_0c208c80_f2:
    mov.l	@(12,r10),r1
    mov.l	r1,@(12,r8)
    mov.l	r9,@(16,r8)
    mov.l	@(16,r10),r1
    sub	r9,r1
    mov.l	r1,@(16,r10)
    mov.l	@(12,r10),r1
    add	r9,r1
    mov.l	r1,@(12,r10)
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r4
    mov.l	.LFUN_0c208c80_180,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_0c208c80_174,r1
    add	r2,r4
    mov	r8,r6
    jsr	@r1
    nop
    mov.l	@(12,r8),r1
    mov.l	r1,@(28,r12)
    mov.l	r12,@(20,r8)
    tst	r11,r11
    bf	.LFUN_0c208c80_130
    mov.w	@r8,r0
    or	#32,r0
    bra	.LFUN_0c208c80_134
    nop
.LFUN_0c208c80_130:
    mov.w	@r8,r0
    or	#64,r0
.LFUN_0c208c80_134:
    mov.w	r0,@r8
    mov.w	@r8,r0
    or	#4,r0
    mov.w	r0,@r8
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_0c208c80_178,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r8),r2
.LFUN_0c208c80_14a:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_0c208c80_152:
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
.LFUN_0c208c80_168:
    .long	_DAT_0c25adb0
.LFUN_0c208c80_16c:
    .long	_DAT_0c25ad9c
.LFUN_0c208c80_170:
    .long	FUN_8c2137a0
.LFUN_0c208c80_174:
    .long	FUN_8c213720
.LFUN_0c208c80_178:
    .long	_DAT_0c25adb8
.LFUN_0c208c80_17c:
    .long	FUN_8c2136a0
.LFUN_0c208c80_180:
    .long	_DAT_0c25ada8
    .balign 32
    .size FUN_0c208c80,.-FUN_0c208c80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c208e20,"ax",@progbits
    .align 5
    .global FUN_0c208e20
    .type FUN_0c208e20,@function
FUN_0c208e20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    mov	r6,r12
    exts.w	r4,r11
    mov	#0,r6
    mov	#31,r1
    and	r9,r1
    tst	r1,r1
    bt	.LFUN_0c208e20_40
    mov	r9,r3
    add	#32,r3
    mov	r9,r2
    cmp/pz	r9
    bt	.LFUN_0c208e20_2e
    add	#31,r2
.LFUN_0c208e20_2e:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r9
    mov	r9,r1
    mov	r3,r9
    sub	r1,r9
.LFUN_0c208e20_40:
    mov	#0,r5
    mov	#0,r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r0
    mov.l	.LFUN_0c208e20_1d8,r1
    mov.l	@(r0,r1),r2
    tst	r2,r2
    bt	.LFUN_0c208e20_c6
    mov.w	.LFUN_0c208e20_1d0,r8
    mov.w	.LFUN_0c208e20_1d2,r0
    mov.w	.LFUN_0c208e20_1d4,r4
.LFUN_0c208e20_58:
    mov.l	@(16,r2),r1
    cmp/ge	r9,r1
    bf	.LFUN_0c208e20_c0
    tst	r5,r5
    bf	.LFUN_0c208e20_64
    mov	r2,r5
.LFUN_0c208e20_64:
    mov.l	@(12,r2),r3
    tst	r8,r3
    bt	.LFUN_0c208e20_a0
    mov	r3,r1
    add	r0,r1
    mov	r1,r7
    and	r4,r7
    mov.l	@(16,r2),r1
    add	r1,r3
    cmp/ge	r3,r7
    bt	.LFUN_0c208e20_a2
    mov.l	@(12,r2),r1
    mov	r7,r13
    sub	r1,r13
    mov	r13,r1
    cmp/ge	r9,r1
    bt	.LFUN_0c208e20_a2
    mov	r3,r1
    sub	r7,r1
    cmp/ge	r9,r1
    bf	.LFUN_0c208e20_c0
    mov	#2,r6
    bra	.LFUN_0c208e20_a4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c208e20_a0:
    mov.l	@(12,r2),r7
.LFUN_0c208e20_a2:
    mov	#1,r6
.LFUN_0c208e20_a4:
    mov	r2,r10
    mov	#0,r2
    bra	.LFUN_0c208e20_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c208e20_c0:
    mov.l	@(8,r2),r2
.LFUN_0c208e20_c2:
    tst	r2,r2
    bf	.LFUN_0c208e20_58
.LFUN_0c208e20_c6:
    tst	r6,r6
    bf	.LFUN_0c208e20_d2
    tst	r5,r5
    bt	.LFUN_0c208e20_d2
    mov	#1,r6
    mov	r5,r10
.LFUN_0c208e20_d2:
    tst	r10,r10
    bt	.LFUN_0c208e20_18c
    mov	r6,r0
    cmp/eq	#2,r0
    bf	.LFUN_0c208e20_100
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov	#1,r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_0c208e20_1dc,r1
    mov	r11,r4
    mov	r7,r5
    mov	r9,r6
    mov	r12,r7
    jsr	@r1
    nop
    bra	.LFUN_0c208e20_222
    nop
    nop
    nop
    nop
    nop
.LFUN_0c208e20_100:
    mov.l	@(16,r10),r1
    cmp/eq	r9,r1
    bf	.LFUN_0c208e20_180
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r9
    mov.l	.LFUN_0c208e20_1d8,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_0c208e20_1e0,r1
    mov	r10,r6
    jsr	@r1
    nop
    lds	r9,macl
    sts	macl,r4
    mov	r8,r2
    add	#-8,r2
    sts	macl,r5
    add	#-4,r8
    add	r8,r5
    mov.l	.LFUN_0c208e20_1e4,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	r1,@(28,r12)
    mov.l	r12,@(20,r10)
    mov	#1,r1
    mov.w	r1,@r10
    tst	r11,r11
    bf	.LFUN_0c208e20_14c
    mov	#33,r1
    mov.w	r1,@r10
    bra	.LFUN_0c208e20_152
    nop
.LFUN_0c208e20_14c:
    mov.w	@r10,r0
    or	#64,r0
    mov.w	r0,@r10
.LFUN_0c208e20_152:
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_0c208e20_1e8,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
    bra	.LFUN_0c208e20_21a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c208e20_180:
    mov.l	.LFUN_0c208e20_1ec,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_0c208e20_192
.LFUN_0c208e20_18c:
    mov	#3,r0
    bra	.LFUN_0c208e20_222
    nop
.LFUN_0c208e20_192:
    mov.l	@(12,r10),r1
    mov.l	r1,@(12,r8)
    mov.l	r9,@(16,r8)
    mov.l	@(16,r10),r1
    sub	r9,r1
    mov.l	r1,@(16,r10)
    mov.l	@(12,r10),r1
    add	r9,r1
    mov.l	r1,@(12,r10)
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r4
    mov.l	.LFUN_0c208e20_1f0,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_0c208e20_1e4,r1
    add	r2,r4
    mov	r8,r6
    jsr	@r1
    nop
    mov.l	@(12,r8),r1
    mov.l	r1,@(28,r12)
    mov.l	r12,@(20,r8)
    tst	r11,r11
    bf	.LFUN_0c208e20_200
    mov.w	@r8,r0
    or	#32,r0
    bra	.LFUN_0c208e20_204
    nop
.LFUN_0c208e20_1d0:
    .short	0x07ff
.LFUN_0c208e20_1d2:
    .short	0x0800
.LFUN_0c208e20_1d4:
    .short	0xf800
    nop
.LFUN_0c208e20_1d8:
    .long	_DAT_0c25adb0
.LFUN_0c208e20_1dc:
    .long	FUN_8c212800
.LFUN_0c208e20_1e0:
    .long	FUN_8c2137a0
.LFUN_0c208e20_1e4:
    .long	FUN_8c213720
.LFUN_0c208e20_1e8:
    .long	_DAT_0c25adb8
.LFUN_0c208e20_1ec:
    .long	FUN_8c2136a0
.LFUN_0c208e20_1f0:
    .long	_DAT_0c25ada8
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c208e20_200:
    mov.w	@r8,r0
    or	#64,r0
.LFUN_0c208e20_204:
    mov.w	r0,@r8
    mov.w	@r8,r0
    or	#4,r0
    mov.w	r0,@r8
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_0c208e20_238,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r8),r2
.LFUN_0c208e20_21a:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_0c208e20_222:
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
.LFUN_0c208e20_238:
    .long	_DAT_0c25adb8
    .balign 32
    .size FUN_0c208e20,.-FUN_0c208e20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c20d480,"ax",@progbits
    .align 5
    .global FUN_0c20d480
    .type FUN_0c20d480,@function
FUN_0c20d480:
.LFUN_0c20d480_0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c20d480_2c,r2
    mov	#2,r1
    mov.l	r1,@r2
    mov.l	.LFUN_0c20d480_30,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_0c20d480_1a
    mov.l	.LFUN_0c20d480_34,r1
    mov.l	@(56,r1),r0
    or	#16,r0
    mov.l	r0,@(56,r1)
.LFUN_0c20d480_1a:
    mov.l	.LFUN_0c20d480_30,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c20d480_2c:
    .long	0xa05f6908
.LFUN_0c20d480_30:
    .long	_DAT_0c2c976c
.LFUN_0c20d480_34:
    .long	_DAT_0c303e30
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
    mov.l	.LFUN_0c20d480_1f8,r1
    mov.l	@r1,r8
    mov	#8,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_0c20d480_6e
    mov.l	.LFUN_0c20d480_1fc,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_6e
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_6e:
    mov	#32,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_0c20d480_88
    mov.l	.LFUN_0c20d480_204,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_88
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_88:
    mov	#4,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_0c20d480_a2
    mov.l	.LFUN_0c20d480_208,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_a2
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_a2:
    mov.l	.LFUN_0c20d480_20c,r1
    tst	r1,r8
    bt	.LFUN_0c20d480_ba
    mov.l	.LFUN_0c20d480_210,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_ba
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_ba:
    mov	#64,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_0c20d480_d4
    mov.l	.LFUN_0c20d480_214,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_d4
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_d4:
    mov.w	.LFUN_0c20d480_1f0,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_0c20d480_ee
    mov.l	.LFUN_0c20d480_218,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_ee
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_ee:
    mov.w	.LFUN_0c20d480_1f2,r1
.LFUN_0c20d480_f0:
    tst	r1,r8
    bt	.LFUN_0c20d480_106
    mov.l	.LFUN_0c20d480_21c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_106
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_106:
    mov.w	.LFUN_0c20d480_1f4,r1
    tst	r1,r8
    bt	.LFUN_0c20d480_11e
.LFUN_0c20d480_10c:
    .short	0xd144
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_11e
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_11e:
    mov.w	.LFUN_0c20d480_1f6,r1
    tst	r1,r8
    bt	.LFUN_0c20d480_136
    mov.l	.LFUN_0c20d480_224,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_136
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_136:
    mov.l	.LFUN_0c20d480_228,r1
    tst	r1,r8
    bt	.LFUN_0c20d480_14e
    mov.l	.LFUN_0c20d480_22c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_14e
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_14e:
    mov.l	.LFUN_0c20d480_230,r1
    mov.l	@r1,r8
    mov	#4,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_0c20d480_16c
    mov.l	.LFUN_0c20d480_234,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_16c
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_16c:
    mov	#8,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_0c20d480_186
    mov.l	.LFUN_0c20d480_238,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_186
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_186:
    mov	r8,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_0c20d480_1a0
    mov.l	.LFUN_0c20d480_23c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c20d480_1a0
    mov.l	.LFUN_0c20d480_200,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_0c20d480_1a0:
    mov	#0,r8
    mov.l	.LFUN_0c20d480_240,r9
    mov.l	.LFUN_0c20d480_244,r10
    mov	r10,r11
    add	#60,r11
    mov.l	.LFUN_0c20d480_248,r12
.LFUN_0c20d480_1ac:
    mov	#1,r1
    mov	r1,r2
    shld	r8,r2
    mov.l	@(56,r9),r1
    tst	r1,r2
    bt	.LFUN_0c20d480_1d2
    not	r2,r1
    mov.l	@(56,r9),r2
    and	r2,r1
    mov.l	r1,@(56,r9)
    mov	r8,r0
    shll2	r0
    add	r0,r0
    mov	r10,r1
    add	#56,r1
    mov.l	@(r0,r1),r4
    mov.l	@(r0,r11),r5
    jsr	@r12
    nop
.LFUN_0c20d480_1d2:
    add	#1,r8
    mov	#9,r1
    cmp/gt	r1,r8
    bf	.LFUN_0c20d480_1ac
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
.LFUN_0c20d480_1f0:
    .short	0x0080
.LFUN_0c20d480_1f2:
    .short	0x0100
.LFUN_0c20d480_1f4:
    .short	0x0200
.LFUN_0c20d480_1f6:
    .short	0x0400
.LFUN_0c20d480_1f8:
    .long	0xa05f6900
.LFUN_0c20d480_1fc:
    .long	FUN_8c217220
.LFUN_0c20d480_200:
    .long	FUN_8c2114e0
.LFUN_0c20d480_204:
    .long	FUN_8c216760
.LFUN_0c20d480_208:
    .long	FUN_8c2166a0
.LFUN_0c20d480_20c:
    .long	0x00080000
.LFUN_0c20d480_210:
    .long	FUN_0c20c500
.LFUN_0c20d480_214:
    .long	FUN_8c2168e0
.LFUN_0c20d480_218:
    .long	FUN_8c2167a0
.LFUN_0c20d480_21c:
    .long	FUN_0c20c680
.LFUN_0c20d480_220:
    .long	FUN_8c216820
.LFUN_0c20d480_224:
    .long	FUN_8c216860
.LFUN_0c20d480_228:
    .long	0x00200000
.LFUN_0c20d480_22c:
    .long	FUN_0c20c740
.LFUN_0c20d480_230:
    .long	0xa05f6908
.LFUN_0c20d480_234:
    .long	FUN_0c20d3c0
.LFUN_0c20d480_238:
    .long	FUN_0c20d420
.LFUN_0c20d480_23c:
    .long	.LFUN_0c20d480_0
.LFUN_0c20d480_240:
    .long	_DAT_0c303e30
.LFUN_0c20d480_244:
    .long	_DAT_0c303db0
.LFUN_0c20d480_248:
    .long	FUN_0c210154
    .balign 32
    .size FUN_0c20d480,.-FUN_0c20d480
#endif

#endif
