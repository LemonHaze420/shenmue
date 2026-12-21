#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2105a0,"ax",@progbits
    .align 5
    .global FUN_8c2105a0
    .type FUN_8c2105a0,@function
FUN_8c2105a0:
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
    mov.l	.LFUN_8c2105a0_1bc,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r13
    mov	#4,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c2105a0_c0
    mov.l	@(28,r10),r5
    mov.l	.LFUN_8c2105a0_1c0,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	@(16,r14),r3
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c2105a0_4c
    mov	r14,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    bra	.LFUN_8c2105a0_92
    nop
.LFUN_8c2105a0_4c:
    mov	r8,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c2105a0_80
    mov	#0,r2
    mov	#1,r7
.LFUN_8c2105a0_56:
    mov	r2,r0
    add	#2,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2105a0_56
    bra	.LFUN_8c2105a0_92
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2105a0_80:
    mov	#0,r2
    mov	#7,r7
.LFUN_8c2105a0_84:
    mov	r2,r0
    add	#4,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2105a0_84
.LFUN_8c2105a0_92:
    mov.l	@(28,r10),r9
    mov.l	.LFUN_8c2105a0_1c4,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105a0_1c8,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
    bra	.LFUN_8c2105a0_1a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2105a0_c0:
    mov.l	@(28,r10),r5
    add	#-12,r5
    mov.l	.LFUN_8c2105a0_1cc,r1
    mov	r13,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    add	r1,r5
    mov.l	.LFUN_8c2105a0_1c0,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	@(16,r14),r3
    mov	#0,r2
    mov	#3,r7
.LFUN_8c2105a0_de:
    mov	r2,r0
    add	#12,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2105a0_de
    mov.l	@(28,r10),r9
    add	#-12,r9
    mov.l	.LFUN_8c2105a0_1cc,r1
    mov	r13,r11
    shll2	r11
    mov	r1,r0
    mov.l	@(r0,r11),r12
    add	r12,r9
    mov.l	.LFUN_8c2105a0_1c4,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105a0_1c8,r8
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105a0_1d0,r1
    mov	r1,r0
    mov.l	@(r0,r11),r1
    mov	r1,r0
    cmp/eq	#16,r0
    bt	.LFUN_8c2105a0_138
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
.LFUN_8c2105a0_138:
    mov.l	@(28,r10),r5
    add	#-12,r5
    mov.l	.LFUN_8c2105a0_1cc,r2
    mov	r13,r1
    add	#1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    add	r1,r5
    mov.l	.LFUN_8c2105a0_1c0,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c2105a0_1d0,r1
    mov	r13,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    mov.l	@(16,r14),r3
    add	r1,r3
    add	#-12,r3
    mov	#0,r2
    mov	#11,r7
.LFUN_8c2105a0_166:
    mov.b	@r3+,r1
    mov	r14,r0
    mov.b	r1,@(r0,r2)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2105a0_166
    mov.l	@(28,r10),r9
    add	#-12,r9
    mov.l	.LFUN_8c2105a0_1cc,r2
    mov	r13,r1
    add	#1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    add	r1,r9
    mov.l	.LFUN_8c2105a0_1c4,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105a0_1c8,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c2105a0_1a0:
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
.LFUN_8c2105a0_1bc:
    .long	FUN_8c20fd20
.LFUN_8c2105a0_1c0:
    .long	FUN_8c217ac0
.LFUN_8c2105a0_1c4:
    .long	_kmyPurgeCache
.LFUN_8c2105a0_1c8:
    .long	FUN_8c217620
.LFUN_8c2105a0_1cc:
    .long	_DAT_8c23c0d8
.LFUN_8c2105a0_1d0:
    .long	_DAT_8c23c0d8+44
    .balign 32
    .size FUN_8c2105a0,.-FUN_8c2105a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210780,"ax",@progbits
    .align 5
    .global FUN_8c210780
    .type FUN_8c210780,@function
FUN_8c210780:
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
    mov.l	.LFUN_8c210780_ac,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	#2,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c210780_80
    mov.l	@(28,r10),r5
    mov.l	.LFUN_8c210780_b0,r1
    mov	r14,r4
    mov	#8,r6
    jsr	@r1
    nop
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c210780_42
    mov	r14,r2
    add	#3,r2
    mov.b	@r9,r1
    mov.b	r1,@r2
    bra	.LFUN_8c210780_56
    nop
.LFUN_8c210780_42:
    mov	r9,r5
    mov	#0,r2
    mov	#3,r3
.LFUN_8c210780_48:
    mov	r2,r0
    add	#4,r0
    mov.b	@r5+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r3,r2
    bf	.LFUN_8c210780_48
.LFUN_8c210780_56:
    mov.l	@(28,r10),r9
    mov.l	.LFUN_8c210780_b4,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c210780_b8,r1
    mov	r9,r4
    mov	r14,r5
    mov	#8,r6
    jsr	@r1
    nop
    bra	.LFUN_8c210780_96
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210780_80:
    mov.l	.LFUN_8c210780_bc,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov	r9,r5
    mov.l	.LFUN_8c210780_c0,r1
    mov.l	@(28,r10),r4
    mov.l	@(r0,r1),r1
    mov.l	.LFUN_8c210780_b8,r2
    add	r1,r4
    jsr	@r2
    nop
.LFUN_8c210780_96:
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
.LFUN_8c210780_ac:
    .long	FUN_8c20fd20
.LFUN_8c210780_b0:
    .long	FUN_8c217ac0
.LFUN_8c210780_b4:
    .long	_kmyPurgeCache
.LFUN_8c210780_b8:
    .long	FUN_8c217620
.LFUN_8c210780_bc:
    .long	_DAT_8c23c0ac
.LFUN_8c210780_c0:
    .long	_DAT_8c23c080
    .balign 32
    .size FUN_8c210780,.-FUN_8c210780
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210860,"ax",@progbits
    .align 5
    .global FUN_8c210860
    .type FUN_8c210860,@function
FUN_8c210860:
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
    mov.l	.LFUN_8c210860_cc,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	#2,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c210860_a0
    mov.l	@(28,r10),r5
    mov.l	.LFUN_8c210860_d0,r1
.LFUN_8c210860_28:
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c210860_60
    mov	r9,r5
    mov	#0,r2
    mov	#1,r3
.LFUN_8c210860_3c:
    mov	r2,r0
    add	#6,r0
    mov.b	@r5+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r3,r2
    bf	.LFUN_8c210860_3c
    bra	.LFUN_8c210860_74
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210860_60:
    mov	r9,r5
    mov	#0,r2
    mov	#7,r3
.LFUN_8c210860_66:
    mov	r2,r0
    add	#8,r0
    mov.b	@r5+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r3,r2
    bf	.LFUN_8c210860_66
.LFUN_8c210860_74:
    mov.l	@(28,r10),r9
    mov.l	.LFUN_8c210860_d4,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c210860_d8,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
    bra	.LFUN_8c210860_b6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210860_a0:
    mov.l	.LFUN_8c210860_dc,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov	r9,r5
    mov.l	.LFUN_8c210860_e0,r1
    mov.l	@(28,r10),r4
    mov.l	@(r0,r1),r1
    mov.l	.LFUN_8c210860_d8,r2
    add	r1,r4
    jsr	@r2
    nop
.LFUN_8c210860_b6:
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
.LFUN_8c210860_cc:
    .long	FUN_8c20fd20
.LFUN_8c210860_d0:
    .long	FUN_8c217ac0
.LFUN_8c210860_d4:
    .long	_kmyPurgeCache
.LFUN_8c210860_d8:
    .long	FUN_8c217620
.LFUN_8c210860_dc:
    .long	_DAT_8c23beec+184
.LFUN_8c210860_e0:
    .long	_DAT_8c23beec+140
    .balign 32
    .size FUN_8c210860,.-FUN_8c210860
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2105e0,"ax",@progbits
    .align 5
    .global FUN_8c2105e0
    .type FUN_8c2105e0,@function
FUN_8c2105e0:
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
    mov.l	.LFUN_8c2105e0_1a8,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r12
    mov	r8,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c2105e0_8a
    mov	#4,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c2105e0_a0
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c2105e0_1a2,r1
    add	r1,r5
    mov.l	.LFUN_8c2105e0_1ac,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r13,r3
    mov	r8,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c2105e0_56
    mov	r14,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    bra	.LFUN_8c2105e0_68
    nop
.LFUN_8c2105e0_56:
    mov	#0,r2
    mov	#3,r7
.LFUN_8c2105e0_5a:
    mov	r2,r0
    add	#2,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2105e0_5a
.LFUN_8c2105e0_68:
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2105e0_1a2,r1
    add	r1,r9
    mov.l	.LFUN_8c2105e0_1b0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105e0_1b4,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c2105e0_8a:
    bra	.LFUN_8c2105e0_188
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2105e0_a0:
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c2105e0_1a4,r1
    add	r1,r5
    mov.l	.LFUN_8c2105e0_1b8,r2
    mov	r12,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    add	r1,r5
    mov.l	.LFUN_8c2105e0_1ac,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r13,r3
    mov	#0,r2
    mov	#9,r7
.LFUN_8c2105e0_c4:
    mov	r2,r0
    add	#6,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2105e0_c4
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2105e0_1a4,r1
    add	r1,r9
    mov.l	.LFUN_8c2105e0_1b8,r2
    mov	r12,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r11
    add	r11,r9
    mov.l	.LFUN_8c2105e0_1b0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105e0_1b4,r8
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105e0_1bc,r1
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r1),r0
    cmp/eq	#16,r0
    bt	.LFUN_8c2105e0_124
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2105e0_1a6,r1
    add	r1,r9
    mov	r13,r5
    add	#10,r5
    mov	r0,r6
    add	#-16,r6
    mov	r9,r4
    add	r11,r4
    jsr	@r8
    nop
.LFUN_8c2105e0_124:
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c2105e0_1a4,r1
    add	r1,r5
    mov.l	.LFUN_8c2105e0_1b8,r1
    mov	r12,r8
    shll2	r8
    mov	r1,r0
    mov.l	@(r0,r8),r1
    add	r1,r5
    mov.l	.LFUN_8c2105e0_1ac,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c2105e0_1bc,r1
    mov	r1,r0
    mov.l	@(r0,r8),r1
    mov	r13,r3
    add	r1,r3
    add	#-6,r3
    mov	#0,r2
    mov	#5,r7
.LFUN_8c2105e0_150:
    mov.b	@r3+,r1
    mov	r14,r0
    mov.b	r1,@(r0,r2)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2105e0_150
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c2105e0_1a4,r1
    add	r1,r9
    mov.l	.LFUN_8c2105e0_1b8,r1
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    add	r1,r9
    mov.l	.LFUN_8c2105e0_1b0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2105e0_1b4,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c2105e0_188:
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
.LFUN_8c2105e0_1a2:
    .short	0x0800
.LFUN_8c2105e0_1a4:
    .short	0x07fa
.LFUN_8c2105e0_1a6:
    .short	0x080a
.LFUN_8c2105e0_1a8:
    .long	FUN_8c20fd20
.LFUN_8c2105e0_1ac:
    .long	FUN_8c217ac0
.LFUN_8c2105e0_1b0:
    .long	_kmyPurgeCache
.LFUN_8c2105e0_1b4:
    .long	FUN_8c217620
.LFUN_8c2105e0_1b8:
    .long	_DAT_8c23c054
.LFUN_8c2105e0_1bc:
    .long	_DAT_8c23c028
    .size FUN_8c2105e0,.-FUN_8c2105e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210820,"ax",@progbits
    .align 5
    .global FUN_8c210820
    .type FUN_8c210820,@function
FUN_8c210820:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c210820_20,r1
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
.LFUN_8c210820_20:
    .short	0x00f0
    .balign 32
    .size FUN_8c210820,.-FUN_8c210820
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c210c80,"ax",@progbits
    .align 5
    .global FUN_8c210c80
    .type FUN_8c210c80,@function
FUN_8c210c80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.w	.LFUN_8c210c80_1d6,r3
    sub	r3,r15
    mov	r15,r14
    mov.w	.LFUN_8c210c80_1d8,r0
    add	r14,r0
    mov.l	r5,@(36,r0)
    mov.l	r7,@(40,r0)
    mov	r5,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c210c80_70
    mov	r6,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c210c80_70
    mov	r14,r11
    add	#32,r11
    mov.w	.LFUN_8c210c80_1d8,r1
    add	r14,r1
    mov.l	@(36,r1),r2
    mov.l	r2,@(44,r1)
    tst	r2,r2
    bt	.LFUN_8c210c80_50
    mov	#0,r1
.LFUN_8c210c80_3c:
    mov.l	r1,@r11
    mov.l	r1,@(4,r11)
    mov.l	r1,@(8,r11)
    mov.l	r1,@(12,r11)
    add	#16,r11
    mov.w	.LFUN_8c210c80_1da,r0
    mov.l	@(r0,r14),r7
    dt	r7
    mov.l	r7,@(r0,r14)
    bf	.LFUN_8c210c80_3c
.LFUN_8c210c80_50:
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
    mov.w	.LFUN_8c210c80_1dc,r0
    mov.l	r6,@(r0,r14)
    tst	r6,r6
    bf	.LFUN_8c210c80_74
.LFUN_8c210c80_70:
    bra	.LFUN_8c210c80_2c8
    nop
.LFUN_8c210c80_74:
    mov	r14,r11
    add	#32,r11
    mov.w	.LFUN_8c210c80_1d8,r1
    add	r14,r1
    mov.l	@(36,r1),r2
    mov.l	r2,@(44,r1)
    tst	r2,r2
    bf	.LFUN_8c210c80_88
    bra	.LFUN_8c210c80_2ba
    nop
.LFUN_8c210c80_88:
    mov	r14,r3
    add	#16,r3
    mov.l	r3,@(52,r1)
.LFUN_8c210c80_8e:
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
    bf	.LFUN_8c210c80_e0
    mov	r8,r1
    mov.w	.LFUN_8c210c80_1de,r2
    cmp/gt	r2,r8
    bf	.LFUN_8c210c80_e2
    mov	r2,r1
    bra	.LFUN_8c210c80_e2
    nop
    nop
    nop
    nop
.LFUN_8c210c80_e0:
    mov	#0,r1
.LFUN_8c210c80_e2:
    mov	r1,r8
    cmp/pz	r10
    bf	.LFUN_8c210c80_100
    mov	r10,r1
    mov.w	.LFUN_8c210c80_1de,r2
    cmp/gt	r2,r10
    bf	.LFUN_8c210c80_102
    mov	r2,r1
    bra	.LFUN_8c210c80_102
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210c80_100:
    mov	#0,r1
.LFUN_8c210c80_102:
    mov	r1,r10
    cmp/pz	r9
    bf	.LFUN_8c210c80_120
    mov	r9,r1
    mov.w	.LFUN_8c210c80_1de,r2
    cmp/gt	r2,r9
    bf	.LFUN_8c210c80_122
    mov	r2,r1
    bra	.LFUN_8c210c80_122
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210c80_120:
    mov	#0,r1
.LFUN_8c210c80_122:
    mov	r1,r9
    cmp/pz	r12
    bf	.LFUN_8c210c80_140
    mov	r12,r1
    mov.w	.LFUN_8c210c80_1de,r2
    cmp/gt	r2,r12
    bf	.LFUN_8c210c80_142
    mov	r2,r1
    bra	.LFUN_8c210c80_142
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210c80_140:
    mov	#0,r1
.LFUN_8c210c80_142:
    mov	r1,r12
    mov	r13,r1
    add	#3,r1
    mov.b	r8,@r1
    add	#-1,r1
    mov.b	r10,@r1
    add	#-1,r1
    mov.b	r9,@r1
    mov.b	r12,@r13
    mov.l	.LFUN_8c210c80_1e4,r1
    mov.w	.LFUN_8c210c80_1e0,r0
    mov.l	@(r0,r14),r0
    cmp/eq	r1,r0
    bf	.LFUN_8c210c80_1a0
    mov	r8,r4
    mov.l	.LFUN_8c210c80_1e8,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c210c80_1ec,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c210c80_1e8,r2
    jsr	@r2
    nop
    mov	r0,r9
    mov	#0,r12
    bra	.LFUN_8c210c80_226
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210c80_1a0:
    mov.l	.LFUN_8c210c80_1f0,r1
    mov.w	.LFUN_8c210c80_1e0,r0
    mov.l	@(r0,r14),r0
    cmp/eq	r1,r0
    bf	.LFUN_8c210c80_200
    mov	r8,r4
    mov.l	.LFUN_8c210c80_1f4,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov	r10,r4
    mov.l	.LFUN_8c210c80_1f4,r2
    jsr	@r2
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c210c80_1f4,r3
    jsr	@r3
    nop
    mov	r0,r9
    mov	r12,r4
    mov.l	.LFUN_8c210c80_1f4,r7
    jsr	@r7
    nop
    mov	r0,r12
    bra	.LFUN_8c210c80_226
    nop
.LFUN_8c210c80_1d6:
    .short	0x4034
.LFUN_8c210c80_1d8:
    .short	0x3ffc
.LFUN_8c210c80_1da:
    .short	0x4028
.LFUN_8c210c80_1dc:
    .short	0x402c
.LFUN_8c210c80_1de:
    .short	0x00ff
.LFUN_8c210c80_1e0:
    .short	0x4024
    nop
.LFUN_8c210c80_1e4:
    .long	0x08000000
.LFUN_8c210c80_1e8:
    .long	FUN_8c210b80
.LFUN_8c210c80_1ec:
    .long	FUN_8c210b60
.LFUN_8c210c80_1f0:
    .long	0x10000000
.LFUN_8c210c80_1f4:
    .long	FUN_8c210820
    nop
    nop
    nop
    nop
.LFUN_8c210c80_200:
    mov.w	.LFUN_8c210c80_2e2,r0
    mov.l	@(r0,r14),r0
    tst	r0,r0
    bf	.LFUN_8c210c80_226
    mov	r8,r4
    mov.l	.LFUN_8c210c80_2ec,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov	r10,r4
    mov.l	.LFUN_8c210c80_2ec,r2
    jsr	@r2
    nop
    mov	r0,r10
    mov	r9,r4
    mov.l	.LFUN_8c210c80_2ec,r3
    jsr	@r3
    nop
    mov	r0,r9
.LFUN_8c210c80_226:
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
    mov.w	.LFUN_8c210c80_2e4,r0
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
    mov.w	.LFUN_8c210c80_2e4,r0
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
    bt	.LFUN_8c210c80_2ba
    bra	.LFUN_8c210c80_8e
    nop
.LFUN_8c210c80_2ba:
    mov.w	.LFUN_8c210c80_2e6,r0
    mov.l	@(r0,r14),r7
    dt	r7
    mov.l	r7,@(r0,r14)
    bt	.LFUN_8c210c80_2c8
    bra	.LFUN_8c210c80_74
    nop
.LFUN_8c210c80_2c8:
    mov.w	.LFUN_8c210c80_2e8,r7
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
.LFUN_8c210c80_2e2:
    .short	0x4024
.LFUN_8c210c80_2e4:
    .short	0x4030
.LFUN_8c210c80_2e6:
    .short	0x402c
.LFUN_8c210c80_2e8:
    .short	0x4034
    nop
.LFUN_8c210c80_2ec:
    .long	FUN_8c210b80
    .balign 32
    .size FUN_8c210c80,.-FUN_8c210c80
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211480,"ax",@progbits
    .align 5
    .global FUN_8c211480
    .type FUN_8c211480,@function
FUN_8c211480:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c211480_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c211480_18:
    .long	FUN_8c217520
    nop
    nop
    mov.l	r14,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	#0,r1
    mov.l	r1,@r14
    mova	.LFUN_8c211480_5c,r0
    fmov	@r0,fr1
    fmul	fr4,fr1
    ftrc	fr1,fpul
    sts	fpul,r2
    mov.l	@r14,r1
    cmp/hs	r2,r1
    bt	.LFUN_8c211480_50
    mova	.LFUN_8c211480_5c,r0
    fmov	@r0,fr1
    fmul	fr4,fr1
.LFUN_8c211480_40:
    mov.l	@r14,r1
    add	#1,r1
    mov.l	r1,@r14
    ftrc	fr1,fpul
    sts	fpul,r2
    mov.l	@r14,r1
    cmp/hs	r2,r1
    bf	.LFUN_8c211480_40
.LFUN_8c211480_50:
    add	#4,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c211480_5c:
    .long	0x44fa0000
    .size FUN_8c211480,.-FUN_8c211480
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2114e0,"ax",@progbits
    .align 5
    .global FUN_8c2114e0
    .type FUN_8c2114e0,@function
FUN_8c2114e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2114e0_18,r1
    mov.l	@(56,r1),r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2114e0_18:
    .long	_DAT_8c316ccc
    .balign 32, 0
    .size FUN_8c2114e0,.-FUN_8c2114e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211500,"ax",@progbits
    .align 5
    .global FUN_8c211500
    .type FUN_8c211500,@function
FUN_8c211500:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c211500_c0,r1
    mov.l	@(8,r1),r4
    tst	r4,r4
    bt	.LFUN_8c211500_20
    mov.l	.LFUN_8c211500_c4,r9
.LFUN_8c211500_14:
    mov.l	@(8,r4),r8
    jsr	@r9
    nop
    mov	r8,r4
    tst	r4,r4
    bf	.LFUN_8c211500_14
.LFUN_8c211500_20:
    mov.l	.LFUN_8c211500_c0,r1
    mov.l	@r1,r4
    tst	r4,r4
    bt	.LFUN_8c211500_36
    mov.l	.LFUN_8c211500_c4,r9
.LFUN_8c211500_2a:
    mov.l	@(8,r4),r8
    jsr	@r9
    nop
    mov	r8,r4
    tst	r4,r4
    bf	.LFUN_8c211500_2a
.LFUN_8c211500_36:
    mov.l	.LFUN_8c211500_c0,r1
    mov.l	@(28,r1),r4
    tst	r4,r4
    bt	.LFUN_8c211500_4c
    mov.l	.LFUN_8c211500_c4,r9
.LFUN_8c211500_40:
    mov.l	@(8,r4),r8
    jsr	@r9
    nop
    mov	r8,r4
    tst	r4,r4
    bf	.LFUN_8c211500_40
.LFUN_8c211500_4c:
    mov.l	.LFUN_8c211500_c0,r1
    mov.l	@(20,r1),r4
    tst	r4,r4
    bt	.LFUN_8c211500_62
    mov.l	.LFUN_8c211500_c4,r9
.LFUN_8c211500_56:
    mov.l	@(8,r4),r8
    jsr	@r9
    nop
    mov	r8,r4
    tst	r4,r4
    bf	.LFUN_8c211500_56
.LFUN_8c211500_62:
    mov	#0,r1
    mov.w	.LFUN_8c211500_bc,r2
    mov.l	.LFUN_8c211500_c8,r6
    mov	#24,r7
    mov	#0,r3
.LFUN_8c211500_6c:
    mul.l	r7,r1
    sts	macl,r0
    mov.w	r3,@(r0,r6)
    add	#1,r1
    cmp/gt	r2,r1
    bf	.LFUN_8c211500_6c
    mov.l	.LFUN_8c211500_c0,r1
    mov	#0,r2
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    mov.l	r2,@(8,r1)
    mov.l	r2,@(12,r1)
    mov.l	r2,@(16,r1)
    mov.l	r2,@(20,r1)
    mov.l	r2,@(24,r1)
    mov.l	r2,@(28,r1)
    mov.l	r2,@(32,r1)
    mov.l	r2,@(36,r1)
    mov.l	.LFUN_8c211500_cc,r1
    mov.l	@r1,r4
    tst	r4,r4
    bt	.LFUN_8c211500_a6
    mov.l	.LFUN_8c211500_d0,r9
.LFUN_8c211500_9a:
    mov.l	@(4,r4),r8
    jsr	@r9
    nop
    mov	r8,r4
    tst	r4,r4
    bf	.LFUN_8c211500_9a
.LFUN_8c211500_a6:
    mov.l	.LFUN_8c211500_cc,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c211500_bc:
    .short	0x07ff
    nop
.LFUN_8c211500_c0:
    .long	_DAT_8c264c48
.LFUN_8c211500_c4:
    .long	FUN_8c213360
.LFUN_8c211500_c8:
    .long	_DAT_8c2c0438
.LFUN_8c211500_cc:
    .long	_DAT_8c264c70
.LFUN_8c211500_d0:
    .long	FUN_8c214220
    .balign 32
    .size FUN_8c211500,.-FUN_8c211500
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2117e0,"ax",@progbits
    .align 5
    .global FUN_8c2117e0
    .type FUN_8c2117e0,@function
FUN_8c2117e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r10
    mov	#31,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2117e0_36
    mov	r8,r3
    add	#32,r3
    mov	r8,r2
    cmp/pz	r8
    bt	.LFUN_8c2117e0_24
    add	#31,r2
.LFUN_8c2117e0_24:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r8
    mov	r8,r1
    mov	r3,r8
    sub	r1,r8
.LFUN_8c2117e0_36:
    mov.l	.LFUN_8c2117e0_cc,r1
    mov.l	@r1,r1
    cmp/eq	r8,r1
    bt	.LFUN_8c2117e0_a0
    mov.l	.LFUN_8c2117e0_d0,r1
    mov.l	@(8,r1),r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c2117e0_5e
    mov.l	.LFUN_8c2117e0_d4,r1
    mov.l	@(16,r1),r2
    mov.l	@(36,r1),r1
    cmp/hs	r1,r2
    bt	.LFUN_8c2117e0_5e
    mov	r8,r5
    add	r8,r5
    mov.l	.LFUN_8c2117e0_d8,r1
    mov	#1,r4
    bra	.LFUN_8c2117e0_66
    nop
.LFUN_8c2117e0_5e:
    mov	r8,r5
    add	r8,r5
    mov.l	.LFUN_8c2117e0_d8,r1
    mov	#0,r4
.LFUN_8c2117e0_66:
    mov	r10,r6
    mov	#8,r7
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bf	.LFUN_8c2117e0_88
    mov.l	.LFUN_8c2117e0_cc,r1
    mov.l	r8,@r1
    mov.l	.LFUN_8c2117e0_dc,r1
    mov.l	@(28,r10),r4
    mov.l	r4,@r1
    mov.l	r8,@(20,r10)
    mov.l	.LFUN_8c2117e0_e0,r1
    jsr	@r1
    nop
    mov.l	r0,@(28,r10)
.LFUN_8c2117e0_88:
    mov	r9,r0
    bra	.LFUN_8c2117e0_ba
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2117e0_a0:
    mov.l	r8,@(20,r10)
    mov.l	.LFUN_8c2117e0_dc,r8
    mov.l	@r8,r4
    mov.l	.LFUN_8c2117e0_e0,r1
    add	#4,r4
    jsr	@r1
    nop
    mov.l	r0,@(28,r10)
    mov.l	.LFUN_8c2117e0_cc,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	r1,@r8
    mov	#0,r0
.LFUN_8c2117e0_ba:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2117e0_cc:
    .long	_DAT_8c264c78
.LFUN_8c2117e0_d0:
    .long	_kmiDeviceExtension
.LFUN_8c2117e0_d4:
    .long	_DAT_8c264c48
.LFUN_8c2117e0_d8:
    .long	FUN_8c212820
.LFUN_8c2117e0_dc:
    .long	_DAT_8c264c74
.LFUN_8c2117e0_e0:
    .long	FUN_8c214440
    .balign 32
    .size FUN_8c2117e0,.-FUN_8c2117e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2118e0,"ax",@progbits
    .align 5
    .global FUN_8c2118e0
    .type FUN_8c2118e0,@function
FUN_8c2118e0:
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
    mov	r6,r13
    mov	#31,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c2118e0_3e
    mov	r10,r3
    add	#32,r3
    mov	r10,r2
    cmp/pz	r10
    bt	.LFUN_8c2118e0_2c
    add	#31,r2
.LFUN_8c2118e0_2c:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r10
    mov	r10,r1
    mov	r3,r10
    sub	r1,r10
.LFUN_8c2118e0_3e:
    mov.l	.LFUN_8c2118e0_a8,r1
    mov.l	@(8,r1),r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c2118e0_5e
    mov.l	.LFUN_8c2118e0_ac,r1
    mov.l	@(16,r1),r2
    mov.l	@(36,r1),r1
    cmp/hi	r1,r2
    bt	.LFUN_8c2118e0_5e
    mov	r10,r5
    add	r10,r5
    mov.l	.LFUN_8c2118e0_b0,r1
    mov	#1,r4
    bra	.LFUN_8c2118e0_66
    nop
.LFUN_8c2118e0_5e:
    mov	r10,r5
    add	r10,r5
    mov.l	.LFUN_8c2118e0_b0,r1
    mov	#0,r4
.LFUN_8c2118e0_66:
    mov	r12,r6
    mov	#8,r7
    jsr	@r1
    nop
    mov	r0,r11
    tst	r11,r11
    bf	.LFUN_8c2118e0_8e
    mov.l	@(28,r12),r9
    mov.l	r10,@(20,r12)
    mov.l	.LFUN_8c2118e0_b4,r8
    mov	r9,r4
    jsr	@r8
    nop
    mov.l	r0,@(28,r12)
    mov.l	r10,@(20,r13)
    mov	r9,r4
    add	#4,r4
    jsr	@r8
    nop
    mov.l	r0,@(28,r13)
.LFUN_8c2118e0_8e:
    mov	r11,r0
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
.LFUN_8c2118e0_a8:
    .long	_kmiDeviceExtension
.LFUN_8c2118e0_ac:
    .long	_DAT_8c264c48
.LFUN_8c2118e0_b0:
    .long	FUN_8c212820
.LFUN_8c2118e0_b4:
    .long	FUN_8c214440
    .balign 32
    .size FUN_8c2118e0,.-FUN_8c2118e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2119a0,"ax",@progbits
    .align 5
    .global FUN_8c2119a0
    .type FUN_8c2119a0,@function
FUN_8c2119a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r10
    mov	r6,r12
    mov	#31,r1
    and	r4,r1
    tst	r1,r1
    bt	.LFUN_8c2119a0_3a
    mov	r4,r3
    add	#32,r3
    mov	r4,r2
    cmp/pz	r4
    bt	.LFUN_8c2119a0_28
    add	#31,r2
.LFUN_8c2119a0_28:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r4
    mov	r4,r1
    mov	r3,r4
    sub	r1,r4
.LFUN_8c2119a0_3a:
    mov	r4,r5
    add	r4,r5
    mov.w	.LFUN_8c2119a0_7c,r7
    mov.l	.LFUN_8c2119a0_80,r1
    mov	#0,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov	r0,r11
    tst	r11,r11
    bf	.LFUN_8c2119a0_66
    mov.l	@r10,r8
    mov.l	.LFUN_8c2119a0_84,r9
    mov	r8,r4
    jsr	@r9
    nop
    mov.l	r0,@r10
    mov	r8,r4
    add	#4,r4
    jsr	@r9
    nop
    mov.l	r0,@r12
.LFUN_8c2119a0_66:
    mov	r11,r0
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
.LFUN_8c2119a0_7c:
    .short	0x2000
    nop
.LFUN_8c2119a0_80:
    .long	FUN_8c212820
.LFUN_8c2119a0_84:
    .long	FUN_8c214440
    .balign 32
    .size FUN_8c2119a0,.-FUN_8c2119a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211760,"ax",@progbits
    .align 5
    .global FUN_8c211760
    .type FUN_8c211760,@function
FUN_8c211760:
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
    mov	r6,r12
    mov.l	.LFUN_8c211760_88,r1
    jsr	@r1
    nop
    mov	r0,r9
    cmp/eq	#-1,r0
    bf	.LFUN_8c211760_28
    mov	#3,r0
    bra	.LFUN_8c211760_72
    nop
.LFUN_8c211760_28:
    add	#-8,r15
    mov	#1,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c211760_8c,r1
    mov	#0,r4
    mov	r9,r5
    mov	r10,r6
    mov	r11,r7
    jsr	@r1
    nop
    mov	r0,r8
    add	#8,r15
    tst	r8,r8
    bf	.LFUN_8c211760_72
    add	#-8,r15
    mov.l	.LFUN_8c211760_90,r1
    mov.l	@r1,r1
    mov	r9,r5
    add	r1,r5
    mov	#1,r4
    mov.l	r4,@r15
    mov.l	r4,@(4,r15)
    mov.l	.LFUN_8c211760_8c,r1
    mov	r10,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov	r0,r8
    add	#8,r15
    tst	r8,r8
    bt	.LFUN_8c211760_70
    mov.l	.LFUN_8c211760_94,r1
    mov.l	@(28,r11),r4
    jsr	@r1
    nop
.LFUN_8c211760_70:
    mov	r8,r0
.LFUN_8c211760_72:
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
.LFUN_8c211760_88:
    .long	FUN_8c212280
.LFUN_8c211760_8c:
    .long	FUN_8c212800
.LFUN_8c211760_90:
    .long	_DAT_8c264c3c
.LFUN_8c211760_94:
    .long	FUN_8c211ae0
    .balign 32
    .size FUN_8c211760,.-FUN_8c211760
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211b80,"ax",@progbits
    .align 5
    .global FUN_8c211b80
    .type FUN_8c211b80,@function
FUN_8c211b80:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r6
    mov	r5,r7
    mov.l	@(28,r7),r5
    mov.l	.LFUN_8c211b80_5c,r1
    mov.l	@r1,r1
    cmp/ge	r1,r5
    bt	.LFUN_8c211b80_40
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov	#1,r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c211b80_60,r1
    mov	#0,r4
    jsr	@r1
    nop
    bra	.LFUN_8c211b80_50
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211b80_40:
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov	#1,r4
    mov.l	r4,@(4,r15)
    mov.l	.LFUN_8c211b80_60,r1
    jsr	@r1
    nop
.LFUN_8c211b80_50:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c211b80_5c:
    .long	_DAT_8c264c40
.LFUN_8c211b80_60:
    .long	FUN_8c212800
    .balign 32
    .size FUN_8c211b80,.-FUN_8c211b80
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211c00,"ax",@progbits
    .align 5
    .global FUN_8c211c00
    .type FUN_8c211c00,@function
FUN_8c211c00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-40,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r10
    mov	#31,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c211c00_3c
    mov	r8,r3
    add	#32,r3
    mov	r8,r2
    cmp/pz	r8
    bt	.LFUN_8c211c00_2a
    add	#31,r2
.LFUN_8c211c00_2a:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r8
    mov	r8,r1
    mov	r3,r8
    sub	r1,r8
.LFUN_8c211c00_3c:
    mov.l	.LFUN_8c211c00_d0,r9
    mov	#0,r4
    mov	r8,r5
    mov	r10,r6
    jsr	@r9
    nop
    tst	r0,r0
    bf	.LFUN_8c211c00_56
    mov	#1,r4
    mov	r8,r5
    mov	r10,r6
    jsr	@r9
    nop
.LFUN_8c211c00_56:
    tst	r0,r0
    bt	.LFUN_8c211c00_6e
    mov.l	@(12,r0),r1
    mov.l	r1,@(28,r10)
    mov.l	r10,@(20,r0)
    mov.w	@r0,r1
    mov	#4,r2
    or	r2,r1
    mov.w	r1,@r0
    mov	#0,r0
    bra	.LFUN_8c211c00_b8
    nop
.LFUN_8c211c00_6e:
    mov.l	.LFUN_8c211c00_d4,r1
    mov	r8,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov	r0,r9
    cmp/eq	#-1,r0
    bf	.LFUN_8c211c00_84
    mov	#3,r0
    bra	.LFUN_8c211c00_b8
    nop
.LFUN_8c211c00_84:
    add	#-8,r15
    mov	#1,r11
    mov.l	r11,@r15
    mov.l	r11,@(4,r15)
    mov.l	.LFUN_8c211c00_d8,r12
    mov	#0,r4
    mov	r9,r5
    mov	r8,r6
    mov	r10,r7
    jsr	@r12
    nop
    add	#8,r15
    tst	r0,r0
    bf	.LFUN_8c211c00_b8
    add	#-8,r15
    mov.l	.LFUN_8c211c00_dc,r1
    mov.l	@r1,r1
    mov	r9,r5
    add	r1,r5
    mov.l	r11,@r15
    mov.l	r0,@(4,r15)
    mov	r11,r4
    mov	r8,r6
    mov	r14,r7
    jsr	@r12
    nop
.LFUN_8c211c00_b8:
    add	#40,r14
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
.LFUN_8c211c00_d0:
    .long	FUN_8c213080
.LFUN_8c211c00_d4:
    .long	FUN_8c212280
.LFUN_8c211c00_d8:
    .long	FUN_8c212800
.LFUN_8c211c00_dc:
    .long	_DAT_8c264c3c
    .size FUN_8c211c00,.-FUN_8c211c00
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211ce0,"ax",@progbits
    .align 5
    .global FUN_8c211ce0
    .type FUN_8c211ce0,@function
FUN_8c211ce0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-28,r15
    mov	r15,r14
    mov	r4,r11
    mov.l	.LFUN_8c211ce0_15c,r1
    mov	r14,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	.LFUN_8c211ce0_160,r1
    mov.l	@r1,r2
    tst	r2,r2
    bt	.LFUN_8c211ce0_6c
    mov.w	.LFUN_8c211ce0_158,r12
    mov.l	@r14,r9
    mov.l	@(16,r14),r5
    mov	r5,r4
.LFUN_8c211ce0_30:
    mov.w	@r2,r1
    and	r12,r1
    extu.w	r1,r1
    cmp/eq	r9,r1
    bf	.LFUN_8c211ce0_62
    mov	#0,r7
    mov	r5,r3
    cmp/hs	r5,r7
    bt	.LFUN_8c211ce0_62
    mov	r4,r6
.LFUN_8c211ce0_44:
    mov	r7,r0
    shll2	r0
    mov	r2,r1
    add	#12,r1
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bf	.LFUN_8c211ce0_5a
    mov	r2,r8
    mov	r7,r10
    mov	r3,r7
    mov	#0,r2
.LFUN_8c211ce0_5a:
    add	#1,r7
    mov	r6,r3
    cmp/hs	r3,r7
    bf	.LFUN_8c211ce0_44
.LFUN_8c211ce0_62:
    tst	r8,r8
    bf	.LFUN_8c211ce0_68
    mov.l	@(4,r2),r2
.LFUN_8c211ce0_68:
    tst	r2,r2
    bf	.LFUN_8c211ce0_30
.LFUN_8c211ce0_6c:
    tst	r8,r8
    bf	.LFUN_8c211ce0_120
    mov.l	.LFUN_8c211ce0_164,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_8c211ce0_82
    mov	#3,r0
    bra	.LFUN_8c211ce0_142
    nop
.LFUN_8c211ce0_82:
    mov	#0,r7
    mov	#15,r2
    mov	r8,r1
    add	#12,r1
    mov	#0,r3
.LFUN_8c211ce0_8c:
    mov	r7,r0
    shll2	r0
    mov.l	r3,@(r0,r1)
    add	#1,r7
    cmp/hi	r2,r7
    bf	.LFUN_8c211ce0_8c
    mov	#0,r10
    mov.l	.LFUN_8c211ce0_168,r1
    mov.l	.LFUN_8c211ce0_160,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov.w	@r8,r1
    mov.w	@r14,r2
    or	r2,r1
    mov.w	r1,@r8
    mov.l	@(12,r14),r9
    mov.l	.LFUN_8c211ce0_16c,r1
    mov.l	@(8,r1),r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c211ce0_100
    mov	r14,r5
    add	#24,r5
    mov.l	.LFUN_8c211ce0_170,r1
    mov	r14,r4
    add	#20,r4
    jsr	@r1
    nop
    mov.l	@(20,r14),r2
    mov.l	@(24,r14),r1
    cmp/ge	r1,r2
    bt	.LFUN_8c211ce0_d6
    mov.l	.LFUN_8c211ce0_174,r1
    mov	#1,r4
    bra	.LFUN_8c211ce0_da
    nop
.LFUN_8c211ce0_d6:
    mov.l	.LFUN_8c211ce0_174,r1
    mov	#0,r4
.LFUN_8c211ce0_da:
    mov	r9,r5
    mov	r8,r6
    jsr	@r1
    nop
    bra	.LFUN_8c211ce0_10c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211ce0_100:
    mov.l	.LFUN_8c211ce0_174,r1
    mov	#1,r4
    mov	r9,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c211ce0_10c:
    tst	r0,r0
    bt	.LFUN_8c211ce0_120
    mov.l	.LFUN_8c211ce0_178,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	#3,r0
    bra	.LFUN_8c211ce0_142
    nop
    nop
.LFUN_8c211ce0_120:
    mov.l	@(4,r14),r1
    shlr2	r1
    mul.l	r1,r10
    sts	macl,r1
    shll2	r1
    mov.l	@(8,r8),r2
    add	r2,r1
    mov.l	r1,@(28,r11)
    mov	r10,r0
    shll2	r0
    mov	r8,r1
    add	#12,r1
    mov.l	r11,@(r0,r1)
    mov.w	@r8,r0
    or	#2,r0
    mov.w	r0,@r8
    mov	#0,r0
.LFUN_8c211ce0_142:
    add	#28,r14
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
.LFUN_8c211ce0_158:
    .short	0xf000
    nop
.LFUN_8c211ce0_15c:
    .long	FUN_8c214040
.LFUN_8c211ce0_160:
    .long	_DAT_8c264c70
.LFUN_8c211ce0_164:
    .long	FUN_8c2141e0
.LFUN_8c211ce0_168:
    .long	FUN_8c214260
.LFUN_8c211ce0_16c:
    .long	_kmiDeviceExtension
.LFUN_8c211ce0_170:
    .long	FUN_8c2123e0
.LFUN_8c211ce0_174:
    .long	FUN_8c212e40
.LFUN_8c211ce0_178:
    .long	FUN_8c214220
    .balign 32
    .size FUN_8c211ce0,.-FUN_8c211ce0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211fc0,"ax",@progbits
    .align 5
    .global FUN_8c211fc0
    .type FUN_8c211fc0,@function
FUN_8c211fc0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r15,r14
    mov	r4,r10
    mov.l	.LFUN_8c211fc0_11c,r1
    mov	r14,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov	#0,r9
    mov.l	.LFUN_8c211fc0_120,r1
    mov.l	@r1,r3
    tst	r3,r3
    bt	.LFUN_8c211fc0_88
    mov.l	@r14,r1
    mov.l	r1,@(20,r14)
    mov.l	@(16,r14),r8
    mov	r8,r13
    mov.l	@(4,r14),r12
.LFUN_8c211fc0_34:
    mov.w	@r3,r1
    mov.l	.LFUN_8c211fc0_124,r2
    and	r2,r1
    extu.w	r1,r1
    mov.l	@(20,r14),r2
    cmp/eq	r2,r1
    bf	.LFUN_8c211fc0_7e
    mov	#0,r7
    mov	r8,r6
    cmp/hs	r8,r7
    bt	.LFUN_8c211fc0_7e
    mov	r12,r4
    shlr2	r4
    mov	r13,r5
.LFUN_8c211fc0_50:
    mov	r7,r0
    shll2	r0
    mov	r3,r1
    add	#12,r1
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c211fc0_76
    mul.l	r4,r7
    sts	macl,r1
    shll2	r1
    mov.l	@(8,r3),r2
    add	r2,r1
    mov.l	@(28,r10),r2
    cmp/eq	r2,r1
    bf	.LFUN_8c211fc0_76
    mov	r3,r9
    mov	r7,r11
    mov	r6,r7
    mov	#0,r3
.LFUN_8c211fc0_76:
    add	#1,r7
    mov	r5,r6
    cmp/hs	r6,r7
    bf	.LFUN_8c211fc0_50
.LFUN_8c211fc0_7e:
    tst	r9,r9
    bf	.LFUN_8c211fc0_84
    mov.l	@(4,r3),r3
.LFUN_8c211fc0_84:
    tst	r3,r3
    bf	.LFUN_8c211fc0_34
.LFUN_8c211fc0_88:
    tst	r9,r9
    bt	.LFUN_8c211fc0_100
    mov	r11,r0
    shll2	r0
    mov	r9,r1
    add	#12,r1
    mov	#0,r2
    mov.l	r2,@(r0,r1)
    mov	#0,r3
    mov	#0,r7
    mov.l	@(16,r14),r1
    cmp/hs	r1,r3
    bt	.LFUN_8c211fc0_ba
    mov	r9,r6
    add	#12,r6
    mov	r1,r2
.LFUN_8c211fc0_a8:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r6),r1
    tst	r1,r1
    bt	.LFUN_8c211fc0_b4
    mov	#1,r3
.LFUN_8c211fc0_b4:
    add	#1,r7
    cmp/hs	r2,r7
    bf	.LFUN_8c211fc0_a8
.LFUN_8c211fc0_ba:
    tst	r3,r3
    bf	.LFUN_8c211fc0_dc
    mov.l	.LFUN_8c211fc0_128,r1
    mov.l	@(8,r9),r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c211fc0_102
    mov.l	.LFUN_8c211fc0_12c,r1
    mov.l	.LFUN_8c211fc0_120,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c211fc0_130,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_8c211fc0_dc:
    mov	#0,r0
    bra	.LFUN_8c211fc0_102
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211fc0_100:
    mov	#7,r0
.LFUN_8c211fc0_102:
    add	#24,r14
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
.LFUN_8c211fc0_11c:
    .long	FUN_8c214040
.LFUN_8c211fc0_120:
    .long	_DAT_8c264c70
.LFUN_8c211fc0_124:
    .long	0x0000f000
.LFUN_8c211fc0_128:
    .long	FUN_8c211ae0
.LFUN_8c211fc0_12c:
    .long	FUN_8c214280
.LFUN_8c211fc0_130:
    .long	FUN_8c214220
    .balign 32
    .size FUN_8c211fc0,.-FUN_8c211fc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211d80,"ax",@progbits
    .align 5
    .global FUN_8c211d80
    .type FUN_8c211d80,@function
FUN_8c211d80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    add	#-20,r15
    mov	r15,r14
    mov.l	r4,@r14
    mov.l	r5,@(4,r14)
    mov.l	r6,@(8,r14)
    mov.l	r7,@(12,r14)
    mov	#0,r1
    mov.l	r1,@(16,r14)
    mov	#0,r12
    mov	#0,r13
    mov	#0,r11
    mov	#0,r4
    mov	#0,r8
    mov	#0,r9
    mov.l	.LFUN_8c211d80_248,r1
    mov.l	@(8,r1),r2
    tst	r2,r2
    bt	.LFUN_8c211d80_44
.LFUN_8c211d80_32:
    mov.l	@(16,r2),r1
    cmp/gt	r8,r1
    bf	.LFUN_8c211d80_3a
    mov	r1,r8
.LFUN_8c211d80_3a:
    mov.l	@(16,r2),r1
    add	r1,r11
    mov.l	@(8,r2),r2
    tst	r2,r2
    bf	.LFUN_8c211d80_32
.LFUN_8c211d80_44:
    mov.l	.LFUN_8c211d80_248,r1
    mov.l	@r1,r2
    tst	r2,r2
    bt	.LFUN_8c211d80_66
.LFUN_8c211d80_4c:
    mov.w	@r2,r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c211d80_60
    mov.l	@(16,r2),r1
    cmp/gt	r8,r1
    bf	.LFUN_8c211d80_5c
    mov	r1,r8
.LFUN_8c211d80_5c:
    mov.l	@(16,r2),r1
    add	r1,r12
.LFUN_8c211d80_60:
    mov.l	@(8,r2),r2
    tst	r2,r2
    bf	.LFUN_8c211d80_4c
.LFUN_8c211d80_66:
    mov.l	.LFUN_8c211d80_248,r1
    mov.l	@(28,r1),r2
    tst	r2,r2
    bt	.LFUN_8c211d80_80
.LFUN_8c211d80_6e:
    mov.l	@(16,r2),r1
    cmp/gt	r4,r1
    bf	.LFUN_8c211d80_76
    mov	r1,r4
.LFUN_8c211d80_76:
    mov.l	@(16,r2),r1
    add	r1,r13
    mov.l	@(8,r2),r2
    tst	r2,r2
    bf	.LFUN_8c211d80_6e
.LFUN_8c211d80_80:
    mov.l	.LFUN_8c211d80_248,r1
    mov.l	@(20,r1),r2
    tst	r2,r2
    bt	.LFUN_8c211d80_a6
.LFUN_8c211d80_88:
    mov.w	@r2,r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c211d80_a0
    mov.l	@(16,r2),r1
    cmp/gt	r4,r1
    bf	.LFUN_8c211d80_98
    mov	r1,r4
.LFUN_8c211d80_98:
    mov.l	@(16,r2),r1
    mov.l	@(16,r14),r3
    add	r1,r3
    mov.l	r3,@(16,r14)
.LFUN_8c211d80_a0:
    mov.l	@(8,r2),r2
    tst	r2,r2
    bf	.LFUN_8c211d80_88
.LFUN_8c211d80_a6:
    mov.l	.LFUN_8c211d80_24c,r1
    mov.l	@r1,r6
    tst	r6,r6
    bf	.LFUN_8c211d80_b2
    bra	.LFUN_8c211d80_28a
    nop
.LFUN_8c211d80_b2:
    mov.w	.LFUN_8c211d80_228,r10
.LFUN_8c211d80_b4:
    mov.w	@r6,r1
    mov.l	.LFUN_8c211d80_250,r2
    and	r2,r1
    extu.w	r1,r2
    cmp/eq	r10,r2
    bt	.LFUN_8c211d80_1a0
    cmp/gt	r10,r2
    bt	.LFUN_8c211d80_100
    mov.w	.LFUN_8c211d80_22a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c211d80_160
    cmp/gt	r1,r2
    bt	.LFUN_8c211d80_e0
    mov.w	.LFUN_8c211d80_22c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c211d80_140
    bra	.LFUN_8c211d80_260
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_e0:
    mov.w	.LFUN_8c211d80_22e,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c211d80_180
    bra	.LFUN_8c211d80_260
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_100:
    mov.w	.LFUN_8c211d80_230,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c211d80_1e0
    cmp/gt	r1,r2
    bt	.LFUN_8c211d80_120
    mov.w	.LFUN_8c211d80_232,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c211d80_1c0
    bra	.LFUN_8c211d80_260
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_120:
    mov.w	.LFUN_8c211d80_234,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c211d80_200
    mov.l	.LFUN_8c211d80_254,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c211d80_130
    bra	.LFUN_8c211d80_220
    nop
.LFUN_8c211d80_130:
    bra	.LFUN_8c211d80_260
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_140:
    mov.w	.LFUN_8c211d80_236,r7
    mov	#16,r5
    bra	.LFUN_8c211d80_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_160:
    mov.w	.LFUN_8c211d80_238,r7
    mov	#16,r5
    bra	.LFUN_8c211d80_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_180:
    mov.w	.LFUN_8c211d80_23a,r7
    mov	#16,r5
    bra	.LFUN_8c211d80_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_1a0:
    mov.w	.LFUN_8c211d80_23c,r7
    mov	#16,r5
    bra	.LFUN_8c211d80_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_1c0:
    mov.w	.LFUN_8c211d80_23e,r7
    mov	#8,r5
    bra	.LFUN_8c211d80_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_1e0:
    mov.w	.LFUN_8c211d80_240,r7
    mov	#4,r5
    bra	.LFUN_8c211d80_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_200:
    mov.w	.LFUN_8c211d80_242,r7
    mov	#2,r5
    bra	.LFUN_8c211d80_264
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211d80_220:
    mov.w	.LFUN_8c211d80_244,r7
    mov	#1,r5
    bra	.LFUN_8c211d80_264
    nop
.LFUN_8c211d80_228:
    .short	0x4000
.LFUN_8c211d80_22a:
    .short	0x2000
.LFUN_8c211d80_22c:
    .short	0x1000
.LFUN_8c211d80_22e:
    .short	0x3000
.LFUN_8c211d80_230:
    .short	0x6000
.LFUN_8c211d80_232:
    .short	0x5000
.LFUN_8c211d80_234:
    .short	0x7000
.LFUN_8c211d80_236:
    .short	0x0090
.LFUN_8c211d80_238:
    .short	0x00a0
.LFUN_8c211d80_23a:
    .short	0x00c0
.LFUN_8c211d80_23c:
    .short	0x00e0
.LFUN_8c211d80_23e:
    .short	0x0200
.LFUN_8c211d80_240:
    .short	0x0360
.LFUN_8c211d80_242:
    .short	0x0800
.LFUN_8c211d80_244:
    .short	0x0d60
    nop
.LFUN_8c211d80_248:
    .long	_DAT_8c264c48
.LFUN_8c211d80_24c:
    .long	_DAT_8c264c70
.LFUN_8c211d80_250:
    .long	0x0000f000
.LFUN_8c211d80_254:
    .long	0x00008000
    nop
    nop
    nop
    nop
.LFUN_8c211d80_260:
    mov	#0,r7
    mov	#0,r5
.LFUN_8c211d80_264:
    mov	#0,r2
    cmp/ge	r5,r2
    bt	.LFUN_8c211d80_280
    mov	r6,r3
    add	#12,r3
.LFUN_8c211d80_26e:
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r3),r1
    tst	r1,r1
    bf	.LFUN_8c211d80_27a
    add	r7,r9
.LFUN_8c211d80_27a:
    add	#1,r2
    cmp/ge	r5,r2
    bf	.LFUN_8c211d80_26e
.LFUN_8c211d80_280:
    mov.l	@(4,r6),r6
    tst	r6,r6
    bt	.LFUN_8c211d80_28a
    bra	.LFUN_8c211d80_b4
    nop
.LFUN_8c211d80_28a:
    mov	r11,r1
    add	r12,r1
    mov.l	@r14,r3
    mov.l	r1,@r3
    mov.l	@(16,r14),r1
    add	r13,r1
    mov.l	@(4,r14),r2
    mov.l	r1,@r2
    mov.l	@(8,r14),r3
    mov.l	r9,@r3
    mov	r8,r1
    cmp/ge	r4,r1
    bt	.LFUN_8c211d80_2a6
    mov	r4,r1
.LFUN_8c211d80_2a6:
    mov.l	@(12,r14),r2
    mov.l	r1,@r2
    mov	#0,r0
    add	#20,r14
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    .balign 32
    .size FUN_8c211d80,.-FUN_8c211d80
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2123e0,"ax",@progbits
    .align 5
    .global FUN_8c2123e0
    .type FUN_8c2123e0,@function
FUN_8c2123e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r7
    mov	#0,r3
    mov.l	.LFUN_8c2123e0_90,r1
    bra	.LFUN_8c2123e0_28
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2123e0_20:
    mov.l	@(16,r1),r2
    cmp/gt	r3,r2
    bf	.LFUN_8c2123e0_28
    mov	r2,r3
.LFUN_8c2123e0_28:
    mov.l	@(8,r1),r1
    tst	r1,r1
    bf	.LFUN_8c2123e0_20
    mov.l	.LFUN_8c2123e0_90,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c2123e0_4c
.LFUN_8c2123e0_36:
    mov.w	@r1,r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c2123e0_46
    mov.l	@(16,r1),r2
    cmp/gt	r3,r2
    bf	.LFUN_8c2123e0_46
    mov	r2,r3
.LFUN_8c2123e0_46:
    mov.l	@(8,r1),r1
    tst	r1,r1
    bf	.LFUN_8c2123e0_36
.LFUN_8c2123e0_4c:
    mov.l	.LFUN_8c2123e0_90,r1
    mov.l	@(28,r1),r1
    tst	r1,r1
    bt	.LFUN_8c2123e0_62
.LFUN_8c2123e0_54:
    mov.l	@(16,r1),r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2123e0_5c
    mov	r2,r7
.LFUN_8c2123e0_5c:
    mov.l	@(8,r1),r1
    tst	r1,r1
    bf	.LFUN_8c2123e0_54
.LFUN_8c2123e0_62:
    mov.l	.LFUN_8c2123e0_90,r1
    mov.l	@(20,r1),r1
    tst	r1,r1
    bt	.LFUN_8c2123e0_80
.LFUN_8c2123e0_6a:
    mov.w	@r1,r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c2123e0_7a
    mov.l	@(16,r1),r2
    cmp/gt	r7,r2
    bf	.LFUN_8c2123e0_7a
    mov	r2,r7
.LFUN_8c2123e0_7a:
    mov.l	@(8,r1),r1
    tst	r1,r1
    bf	.LFUN_8c2123e0_6a
.LFUN_8c2123e0_80:
    mov.l	r3,@r4
    mov.l	r7,@r5
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2123e0_90:
    .long	_DAT_8c264c48
    .balign 32
    .size FUN_8c2123e0,.-FUN_8c2123e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212100,"ax",@progbits
    .align 5
    .global FUN_8c212100
    .type FUN_8c212100,@function
FUN_8c212100:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c212100_4c,r8
    mov	r8,r5
    add	#4,r5
    mov.l	.LFUN_8c212100_50,r9
    mov	r8,r4
    jsr	@r9
    nop
    mov	r8,r5
    add	#24,r5
    mov	r8,r4
    add	#20,r4
    jsr	@r9
    nop
    mov	r8,r5
    add	#12,r5
    mov	r8,r4
    add	#8,r4
    jsr	@r9
    nop
    mov	r8,r5
    add	#32,r5
    mov	r8,r4
    add	#28,r4
    jsr	@r9
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c212100_4c:
    .long	_DAT_8c264c48
.LFUN_8c212100_50:
    .long	FUN_8c2138a0
    .balign 32
    .size FUN_8c212100,.-FUN_8c212100
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2124e0,"ax",@progbits
    .align 5
    .global FUN_8c2124e0
    .type FUN_8c2124e0,@function
FUN_8c2124e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2124e0_48,r8
    mov	r8,r5
    add	#4,r5
    mov	r8,r6
    add	#-8,r6
    mov	r8,r7
    add	#-4,r7
    mov.l	.LFUN_8c2124e0_4c,r9
    mov	r8,r4
    jsr	@r9
    nop
    tst	r0,r0
    bf	.LFUN_8c2124e0_38
    mov	r8,r5
    add	#24,r5
    mov	r8,r6
    add	#12,r6
    mov	r8,r7
    add	#16,r7
    mov	r8,r4
    add	#20,r4
    jsr	@r9
    nop
.LFUN_8c2124e0_38:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2124e0_48:
    .long	_DAT_8c264c50
.LFUN_8c2124e0_4c:
    .long	FUN_8c213600
    .balign 32
    .size FUN_8c2124e0,.-FUN_8c2124e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212780,"ax",@progbits
    .align 5
    .global FUN_8c212780
    .type FUN_8c212780,@function
FUN_8c212780:
    mov.l	r14,@-r15
    mov	r15,r14
    exts.w	r4,r4
    mov	r5,r7
    add	r6,r7
    mov	#31,r1
    and	r6,r1
    tst	r1,r1
    mov	#0,r6
    mov	#20,r1
    muls.w	r1,r4
    sts	macl,r0
    mov.l	.LFUN_8c212780_74,r1
    mov.l	@(r0,r1),r2
.LFUN_8c212780_1c:
    tst	r2,r2
    bt	.LFUN_8c212780_60
    mov.l	@(12,r2),r3
    cmp/gt	r5,r3
    bt	.LFUN_8c212780_3e
    mov.l	@(16,r2),r1
    add	r3,r1
    cmp/gt	r5,r1
    bf	.LFUN_8c212780_3e
    cmp/gt	r7,r3
    bt	.LFUN_8c212780_3e
    cmp/ge	r7,r1
    bf	.LFUN_8c212780_3e
    mov	r2,r6
    mov	#0,r2
    bra	.LFUN_8c212780_1c
    nop
.LFUN_8c212780_3e:
    mov.l	@(8,r2),r2
    bra	.LFUN_8c212780_1c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212780_60:
    tst	r6,r6
    bt	.LFUN_8c212780_6a
    mov	#0,r0
    bra	.LFUN_8c212780_6c
    nop
.LFUN_8c212780_6a:
    mov	#3,r0
.LFUN_8c212780_6c:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c212780_74:
    .long	_DAT_8c264c50
    .balign 32
    .size FUN_8c212780,.-FUN_8c212780
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212800,"ax",@progbits
    .align 5
    .global FUN_8c212800
    .type FUN_8c212800,@function
FUN_8c212800:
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
    mov.l	r5,@(4,r14)
    mov	r6,r11
    mov.l	r7,@(8,r14)
    exts.w	r4,r4
    mov.l	r4,@r14
    mov	r5,r7
    add	r11,r7
    mov	#31,r1
    and	r11,r1
    tst	r1,r1
    bt	.LFUN_8c212800_48
    mov	r11,r3
    add	#32,r3
    mov	r11,r2
    cmp/pz	r11
    bt	.LFUN_8c212800_36
    add	#31,r2
.LFUN_8c212800_36:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r11
    mov	r11,r1
    mov	r3,r11
    sub	r1,r11
.LFUN_8c212800_48:
    mov	#0,r13
    mov	#20,r1
    mov.w	@r14,r0
    muls.w	r1,r0
    sts	macl,r0
    mov.l	.LFUN_8c212800_264,r1
    mov.l	@(r0,r1),r2
.LFUN_8c212800_56:
    tst	r2,r2
    bt	.LFUN_8c212800_a0
    mov.l	@(12,r2),r3
    mov.l	@(4,r14),r1
    cmp/gt	r1,r3
    bt	.LFUN_8c212800_7c
    mov.l	@(16,r2),r1
    add	r3,r1
    mov.l	@(4,r14),r6
    cmp/gt	r6,r1
    bf	.LFUN_8c212800_7c
    cmp/gt	r7,r3
    bt	.LFUN_8c212800_7c
    cmp/ge	r7,r1
    bf	.LFUN_8c212800_7c
    mov	r2,r13
    mov	#0,r2
    bra	.LFUN_8c212800_56
    nop
.LFUN_8c212800_7c:
    mov.l	@(8,r2),r2
    bra	.LFUN_8c212800_56
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212800_a0:
    tst	r13,r13
    bt	.LFUN_8c212800_154
    mov.l	@(16,r13),r1
    cmp/eq	r11,r1
    bf	.LFUN_8c212800_140
    mov	#20,r1
    mov.w	@r14,r0
    muls.w	r1,r0
    sts	macl,r9
    mov.l	.LFUN_8c212800_264,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c212800_268,r1
    mov	r13,r6
    jsr	@r1
    nop
    lds	r9,macl
    sts	macl,r4
    mov	r8,r2
    add	#-8,r2
    sts	macl,r5
    add	#-4,r8
    add	r8,r5
    mov.l	.LFUN_8c212800_26c,r1
    add	r2,r4
    mov	r13,r6
    jsr	@r1
    nop
    mov.l	@(12,r13),r1
    mov.l	@(8,r14),r2
    mov.l	r1,@(28,r2)
    mov.l	r2,@(20,r13)
    mov	#1,r0
    mov.w	r0,@r13
    mov.l	@r14,r6
    tst	r6,r6
    bf	.LFUN_8c212800_f6
    or	#128,r0
    mov.w	r0,@r13
    bra	.LFUN_8c212800_fe
    nop
.LFUN_8c212800_f6:
    mov.w	@r13,r1
    mov.w	.LFUN_8c212800_262,r2
    or	r2,r1
    mov.w	r1,@r13
.LFUN_8c212800_fe:
    mov.l	@(48,r14),r0
    tst	r0,r0
    bt	.LFUN_8c212800_10a
    mov.w	@r13,r0
    or	#2,r0
    mov.w	r0,@r13
.LFUN_8c212800_10a:
    mov.l	@(52,r14),r1
    tst	r1,r1
    bt	.LFUN_8c212800_116
    mov.w	@r13,r0
    or	#4,r0
    mov.w	r0,@r13
.LFUN_8c212800_116:
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
    sts	macl,r7
    mov.l	.LFUN_8c212800_270,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r13),r2
    bra	.LFUN_8c212800_35a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212800_140:
    mov.l	@(12,r13),r1
    mov.l	@(4,r14),r2
    cmp/eq	r2,r1
    bf	.LFUN_8c212800_1e0
    mov.l	.LFUN_8c212800_274,r1
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bf	.LFUN_8c212800_158
.LFUN_8c212800_154:
    bra	.LFUN_8c212800_2a0
    nop
.LFUN_8c212800_158:
    mov.l	@(12,r13),r1
    mov.l	r1,@(12,r10)
    mov.l	r11,@(16,r10)
    mov.l	@(16,r13),r1
    mov	r1,r12
    sub	r11,r12
    mov.l	r12,@(16,r13)
    mov.l	@(12,r13),r1
    add	r11,r1
    mov.l	r1,@(12,r13)
    mov	#20,r1
    mov.w	@r14,r6
    muls.w	r1,r6
    sts	macl,r4
    mov.l	.LFUN_8c212800_278,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c212800_26c,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	@(8,r14),r0
    mov.l	r1,@(28,r0)
    mov.l	r0,@(20,r10)
    mov.l	@r14,r1
    tst	r1,r1
    bf	.LFUN_8c212800_1a0
    mov.w	@r10,r0
    or	#128,r0
    mov.w	r0,@r10
    bra	.LFUN_8c212800_1a8
    nop
.LFUN_8c212800_1a0:
    mov.w	@r10,r1
    mov.w	.LFUN_8c212800_262,r2
    or	r2,r1
    mov.w	r1,@r10
.LFUN_8c212800_1a8:
    mov.l	@(48,r14),r2
    tst	r2,r2
    bt	.LFUN_8c212800_1b4
    mov.w	@r10,r0
    or	#2,r0
    mov.w	r0,@r10
.LFUN_8c212800_1b4:
    mov.l	@(52,r14),r6
    tst	r6,r6
    bt	.LFUN_8c212800_1c0
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
.LFUN_8c212800_1c0:
    mov	#20,r1
    mov.w	@r14,r0
    muls.w	r1,r0
    bra	.LFUN_8c212800_350
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212800_1e0:
    mov.l	@(12,r13),r1
    mov.l	@(16,r13),r2
    add	r2,r1
    cmp/eq	r7,r1
    bf	.LFUN_8c212800_280
    mov.l	.LFUN_8c212800_274,r1
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bt	.LFUN_8c212800_2a0
    mov.l	@(16,r13),r1
    mov	r1,r12
    sub	r11,r12
    mov.l	r12,@(16,r13)
    mov.l	@(4,r14),r1
    mov.l	r1,@(12,r10)
    mov.l	r11,@(16,r10)
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
    sts	macl,r4
    mov.l	.LFUN_8c212800_278,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c212800_26c,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	@(8,r14),r6
    mov.l	r1,@(28,r6)
    mov.l	r6,@(20,r10)
    mov.l	@r14,r0
    tst	r0,r0
    bf	.LFUN_8c212800_238
    mov.w	@r10,r0
    or	#128,r0
    mov.w	r0,@r10
    bra	.LFUN_8c212800_240
    nop
.LFUN_8c212800_238:
    mov.w	@r10,r1
    mov.w	.LFUN_8c212800_262,r2
    or	r2,r1
    mov.w	r1,@r10
.LFUN_8c212800_240:
    mov.l	@(48,r14),r1
    tst	r1,r1
    bt	.LFUN_8c212800_24c
    mov.w	@r10,r0
    or	#2,r0
    mov.w	r0,@r10
.LFUN_8c212800_24c:
    mov.l	@(52,r14),r2
    tst	r2,r2
    bt	.LFUN_8c212800_258
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
.LFUN_8c212800_258:
    mov	#20,r1
    mov.w	@r14,r6
    muls.w	r1,r6
    bra	.LFUN_8c212800_350
    nop
.LFUN_8c212800_262:
    .short	0x0100
.LFUN_8c212800_264:
    .long	_DAT_8c264c50
.LFUN_8c212800_268:
    .long	FUN_8c2137a0
.LFUN_8c212800_26c:
    .long	FUN_8c213720
.LFUN_8c212800_270:
    .long	_DAT_8c264c58
.LFUN_8c212800_274:
    .long	FUN_8c2136a0
.LFUN_8c212800_278:
    .long	_DAT_8c264c48
    nop
    nop
.LFUN_8c212800_280:
    mov.l	.LFUN_8c212800_37c,r1
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bt	.LFUN_8c212800_2a0
    mov.l	.LFUN_8c212800_37c,r1
    jsr	@r1
    nop
    mov.l	r0,@(12,r14)
    tst	r0,r0
    bf	.LFUN_8c212800_2c0
    mov.l	.LFUN_8c212800_380,r1
    mov	r10,r4
    jsr	@r1
    nop
.LFUN_8c212800_2a0:
    mov	#3,r0
    bra	.LFUN_8c212800_362
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212800_2c0:
    mov.l	@(16,r13),r9
    mov.l	@(12,r13),r1
    mov.l	@(4,r14),r12
    sub	r1,r12
    mov.l	r12,@(16,r13)
    mov.l	@(4,r14),r1
    mov.l	r1,@(12,r10)
    mov.l	r11,@(16,r10)
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
    sts	macl,r13
    mov.l	.LFUN_8c212800_384,r8
    sts	macl,r5
    mov	r8,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c212800_388,r1
    mov	r13,r4
    add	r8,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(4,r14),r1
    add	r11,r1
    mov.l	@(12,r14),r6
    mov.l	r1,@(12,r6)
    mov	r12,r1
    add	r11,r1
    sub	r1,r9
    mov.l	r9,@(16,r6)
    mov	r8,r4
    add	r13,r4
    add	#12,r8
    mov	r8,r0
    mov.l	@(r0,r13),r6
    mov.l	.LFUN_8c212800_38c,r1
    add	#12,r4
    mov.l	@(12,r14),r5
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	@(8,r14),r2
    mov.l	r1,@(28,r2)
    mov.l	r2,@(20,r10)
    mov.l	@r14,r6
    tst	r6,r6
    bf	.LFUN_8c212800_32a
    mov.w	@r10,r0
    or	#128,r0
    mov.w	r0,@r10
    bra	.LFUN_8c212800_332
    nop
.LFUN_8c212800_32a:
    mov.w	@r10,r1
    mov.w	.LFUN_8c212800_37a,r2
    or	r2,r1
    mov.w	r1,@r10
.LFUN_8c212800_332:
    mov.l	@(48,r14),r0
    tst	r0,r0
    bt	.LFUN_8c212800_33e
    mov.w	@r10,r0
    or	#2,r0
    mov.w	r0,@r10
.LFUN_8c212800_33e:
    mov.l	@(52,r14),r1
    tst	r1,r1
    bt	.LFUN_8c212800_34a
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
.LFUN_8c212800_34a:
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
.LFUN_8c212800_350:
    sts	macl,r7
    mov.l	.LFUN_8c212800_390,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
.LFUN_8c212800_35a:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_8c212800_362:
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
.LFUN_8c212800_37a:
    .short	0x0100
.LFUN_8c212800_37c:
    .long	FUN_8c2136a0
.LFUN_8c212800_380:
    .long	FUN_8c213360
.LFUN_8c212800_384:
    .long	_DAT_8c264c48
.LFUN_8c212800_388:
    .long	FUN_8c213720
.LFUN_8c212800_38c:
    .long	FUN_8c213760
.LFUN_8c212800_390:
    .long	_DAT_8c264c58
    .balign 32
    .size FUN_8c212800,.-FUN_8c212800
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212820,"ax",@progbits
    .align 5
    .global FUN_8c212820
    .type FUN_8c212820,@function
FUN_8c212820:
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
    mov	r6,r11
    exts.w	r4,r13
    exts.w	r7,r12
    mov	#31,r1
    and	r9,r1
    tst	r1,r1
    bt	.LFUN_8c212820_40
    mov	r9,r3
    add	#32,r3
    mov	r9,r2
    cmp/pz	r9
    bt	.LFUN_8c212820_2e
    add	#31,r2
.LFUN_8c212820_2e:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r9
    mov	r9,r1
    mov	r3,r9
    sub	r1,r9
.LFUN_8c212820_40:
    mov	#0,r10
    mov	#20,r1
    muls.w	r1,r13
    sts	macl,r0
    mov.l	.LFUN_8c212820_21c,r1
    mov.l	@(r0,r1),r2
.LFUN_8c212820_4c:
    tst	r2,r2
    bt	.LFUN_8c212820_80
    mov.l	@(16,r2),r1
    cmp/ge	r9,r1
    bf	.LFUN_8c212820_5e
    mov	r2,r10
    mov	#0,r2
    bra	.LFUN_8c212820_4c
    nop
.LFUN_8c212820_5e:
    mov.l	@(8,r2),r2
    bra	.LFUN_8c212820_4c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212820_80:
    tst	r10,r10
    bt	.LFUN_8c212820_ca
    mov.l	@(16,r10),r1
    cmp/eq	r9,r1
    bf	.LFUN_8c212820_140
    mov	#20,r1
    muls.w	r1,r13
    sts	macl,r9
    mov.l	.LFUN_8c212820_21c,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c212820_220,r1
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
    mov.l	.LFUN_8c212820_224,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov	#1,r1
    mov.w	r1,@r10
    mov	r12,r0
    cmp/eq	#8,r0
    bt	.LFUN_8c212820_e0
    mov.w	.LFUN_8c212820_218,r1
    cmp/eq	r1,r12
    bt	.LFUN_8c212820_100
.LFUN_8c212820_ca:
    bra	.LFUN_8c212820_1e0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212820_e0:
    mov.l	@(12,r10),r1
    mov.l	r1,@(28,r11)
    mov.l	r11,@(20,r10)
    mov.w	@r10,r0
    or	#8,r0
    mov.w	r0,@r10
    bra	.LFUN_8c212820_110
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212820_100:
    mov	r11,r6
    mov.l	@(12,r10),r1
    mov.l	r1,@r6
    mov.l	r6,@(20,r10)
    mov.w	@r10,r1
    mov.w	.LFUN_8c212820_218,r2
    or	r2,r1
    mov.w	r1,@r10
.LFUN_8c212820_110:
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
    mov	#20,r1
    muls.w	r1,r13
    sts	macl,r7
    mov.l	.LFUN_8c212820_228,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
    bra	.LFUN_8c212820_1fa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212820_140:
    mov.l	.LFUN_8c212820_22c,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LFUN_8c212820_1e0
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
    muls.w	r1,r13
    sts	macl,r4
    mov.l	.LFUN_8c212820_230,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c212820_224,r1
    add	r2,r4
    mov	r8,r6
    jsr	@r1
    nop
    mov	r12,r0
    cmp/eq	#8,r0
    bt	.LFUN_8c212820_1a0
    mov.w	.LFUN_8c212820_218,r1
    cmp/eq	r1,r12
    bt	.LFUN_8c212820_1c0
    bra	.LFUN_8c212820_1e0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212820_1a0:
    mov.l	@(12,r8),r1
    mov.l	r1,@(28,r11)
    mov.l	r11,@(20,r8)
    mov.w	@r8,r0
    or	#8,r0
    mov.w	r0,@r8
    bra	.LFUN_8c212820_1e6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212820_1c0:
    mov	r11,r6
    mov.l	@(12,r8),r1
    mov.l	r1,@r6
    mov.l	r6,@(20,r8)
    mov.w	@r8,r1
    mov.w	.LFUN_8c212820_218,r2
    or	r2,r1
    mov.w	r1,@r8
    bra	.LFUN_8c212820_1e6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212820_1e0:
    mov	#3,r0
    bra	.LFUN_8c212820_202
    nop
.LFUN_8c212820_1e6:
    mov.w	@r8,r0
    or	#4,r0
    mov.w	r0,@r8
    mov	#20,r1
    muls.w	r1,r13
    sts	macl,r7
    mov.l	.LFUN_8c212820_228,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r8),r2
.LFUN_8c212820_1fa:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_8c212820_202:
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
.LFUN_8c212820_218:
    .short	0x2000
    nop
.LFUN_8c212820_21c:
    .long	_DAT_8c264c50
.LFUN_8c212820_220:
    .long	FUN_8c2137a0
.LFUN_8c212820_224:
    .long	FUN_8c213720
.LFUN_8c212820_228:
    .long	_DAT_8c264c58
.LFUN_8c212820_22c:
    .long	FUN_8c2136a0
.LFUN_8c212820_230:
    .long	_DAT_8c264c48
    .balign 32
    .size FUN_8c212820,.-FUN_8c212820
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212de0,"ax",@progbits
    .align 5
    .global FUN_8c212de0
    .type FUN_8c212de0,@function
FUN_8c212de0:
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
    bt	.LFUN_8c212de0_3c
    mov	r9,r3
    add	#32,r3
    mov	r9,r2
    cmp/pz	r9
    bt	.LFUN_8c212de0_2a
    add	#31,r2
.LFUN_8c212de0_2a:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r9
    mov	r9,r1
    mov	r3,r9
    sub	r1,r9
.LFUN_8c212de0_3c:
    mov	#0,r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r0
    mov.l	.LFUN_8c212de0_168,r1
    mov.l	@(r0,r1),r3
    tst	r3,r3
    bt	.LFUN_8c212de0_64
    mov.l	.LFUN_8c212de0_16c,r1
    mov.l	@r1,r1
.LFUN_8c212de0_50:
    mov.l	@(16,r3),r2
    cmp/ge	r9,r2
    bf	.LFUN_8c212de0_5e
    cmp/gt	r2,r1
    bf	.LFUN_8c212de0_5e
    mov	r3,r10
    mov	r2,r1
.LFUN_8c212de0_5e:
    mov.l	@(8,r3),r3
    tst	r3,r3
    bf	.LFUN_8c212de0_50
.LFUN_8c212de0_64:
    tst	r10,r10
    bt	.LFUN_8c212de0_ec
    mov.l	@(16,r10),r1
    cmp/eq	r9,r1
    bf	.LFUN_8c212de0_e0
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r9
    mov.l	.LFUN_8c212de0_168,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c212de0_170,r1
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
    mov.l	.LFUN_8c212de0_174,r1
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
    bf	.LFUN_8c212de0_b4
    mov	#33,r1
    mov.w	r1,@r10
    bra	.LFUN_8c212de0_ba
    nop
.LFUN_8c212de0_b4:
    mov.w	@r10,r0
    or	#64,r0
    mov.w	r0,@r10
.LFUN_8c212de0_ba:
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_8c212de0_178,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
    bra	.LFUN_8c212de0_14a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212de0_e0:
    mov.l	.LFUN_8c212de0_17c,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_8c212de0_f2
.LFUN_8c212de0_ec:
    mov	#3,r0
    bra	.LFUN_8c212de0_152
    nop
.LFUN_8c212de0_f2:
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
    mov.l	.LFUN_8c212de0_180,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c212de0_174,r1
    add	r2,r4
    mov	r8,r6
    jsr	@r1
    nop
    mov.l	@(12,r8),r1
    mov.l	r1,@(28,r12)
    mov.l	r12,@(20,r8)
    tst	r11,r11
    bf	.LFUN_8c212de0_130
    mov.w	@r8,r0
    or	#32,r0
    bra	.LFUN_8c212de0_134
    nop
.LFUN_8c212de0_130:
    mov.w	@r8,r0
    or	#64,r0
.LFUN_8c212de0_134:
    mov.w	r0,@r8
    mov.w	@r8,r0
    or	#4,r0
    mov.w	r0,@r8
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_8c212de0_178,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r8),r2
.LFUN_8c212de0_14a:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_8c212de0_152:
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
.LFUN_8c212de0_168:
    .long	_DAT_8c264c50
.LFUN_8c212de0_16c:
    .long	_DAT_8c264c3c
.LFUN_8c212de0_170:
    .long	FUN_8c2137a0
.LFUN_8c212de0_174:
    .long	FUN_8c213720
.LFUN_8c212de0_178:
    .long	_DAT_8c264c58
.LFUN_8c212de0_17c:
    .long	FUN_8c2136a0
.LFUN_8c212de0_180:
    .long	_DAT_8c264c48
    .balign 32
    .size FUN_8c212de0,.-FUN_8c212de0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212f80,"ax",@progbits
    .align 5
    .global FUN_8c212f80
    .type FUN_8c212f80,@function
FUN_8c212f80:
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
    bt	.LFUN_8c212f80_40
    mov	r9,r3
    add	#32,r3
    mov	r9,r2
    cmp/pz	r9
    bt	.LFUN_8c212f80_2e
    add	#31,r2
.LFUN_8c212f80_2e:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r9
    mov	r9,r1
    mov	r3,r9
    sub	r1,r9
.LFUN_8c212f80_40:
    mov	#0,r5
    mov	#0,r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r0
    mov.l	.LFUN_8c212f80_1d8,r1
    mov.l	@(r0,r1),r2
    tst	r2,r2
    bt	.LFUN_8c212f80_c6
    mov.w	.LFUN_8c212f80_1d0,r8
    mov.w	.LFUN_8c212f80_1d2,r0
    mov.w	.LFUN_8c212f80_1d4,r4
.LFUN_8c212f80_58:
    mov.l	@(16,r2),r1
    cmp/ge	r9,r1
    bf	.LFUN_8c212f80_c0
    tst	r5,r5
    bf	.LFUN_8c212f80_64
    mov	r2,r5
.LFUN_8c212f80_64:
    mov.l	@(12,r2),r3
    tst	r8,r3
    bt	.LFUN_8c212f80_a0
    mov	r3,r1
    add	r0,r1
    mov	r1,r7
    and	r4,r7
    mov.l	@(16,r2),r1
    add	r1,r3
    cmp/ge	r3,r7
    bt	.LFUN_8c212f80_a2
    mov.l	@(12,r2),r1
    mov	r7,r13
    sub	r1,r13
    mov	r13,r1
    cmp/ge	r9,r1
    bt	.LFUN_8c212f80_a2
    mov	r3,r1
    sub	r7,r1
    cmp/ge	r9,r1
    bf	.LFUN_8c212f80_c0
    mov	#2,r6
    bra	.LFUN_8c212f80_a4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212f80_a0:
    mov.l	@(12,r2),r7
.LFUN_8c212f80_a2:
    mov	#1,r6
.LFUN_8c212f80_a4:
    mov	r2,r10
    mov	#0,r2
    bra	.LFUN_8c212f80_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212f80_c0:
    mov.l	@(8,r2),r2
.LFUN_8c212f80_c2:
    tst	r2,r2
    bf	.LFUN_8c212f80_58
.LFUN_8c212f80_c6:
    tst	r6,r6
    bf	.LFUN_8c212f80_d2
    tst	r5,r5
    bt	.LFUN_8c212f80_d2
    mov	#1,r6
    mov	r5,r10
.LFUN_8c212f80_d2:
    tst	r10,r10
    bt	.LFUN_8c212f80_18c
    mov	r6,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c212f80_100
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov	#1,r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c212f80_1dc,r1
    mov	r11,r4
    mov	r7,r5
    mov	r9,r6
    mov	r12,r7
    jsr	@r1
    nop
    bra	.LFUN_8c212f80_222
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212f80_100:
    mov.l	@(16,r10),r1
    cmp/eq	r9,r1
    bf	.LFUN_8c212f80_180
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r9
    mov.l	.LFUN_8c212f80_1d8,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c212f80_1e0,r1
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
    mov.l	.LFUN_8c212f80_1e4,r1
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
    bf	.LFUN_8c212f80_14c
    mov	#33,r1
    mov.w	r1,@r10
    bra	.LFUN_8c212f80_152
    nop
.LFUN_8c212f80_14c:
    mov.w	@r10,r0
    or	#64,r0
    mov.w	r0,@r10
.LFUN_8c212f80_152:
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_8c212f80_1e8,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
    bra	.LFUN_8c212f80_21a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212f80_180:
    mov.l	.LFUN_8c212f80_1ec,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_8c212f80_192
.LFUN_8c212f80_18c:
    mov	#3,r0
    bra	.LFUN_8c212f80_222
    nop
.LFUN_8c212f80_192:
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
    mov.l	.LFUN_8c212f80_1f0,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c212f80_1e4,r1
    add	r2,r4
    mov	r8,r6
    jsr	@r1
    nop
    mov.l	@(12,r8),r1
    mov.l	r1,@(28,r12)
    mov.l	r12,@(20,r8)
    tst	r11,r11
    bf	.LFUN_8c212f80_200
    mov.w	@r8,r0
    or	#32,r0
    bra	.LFUN_8c212f80_204
    nop
.LFUN_8c212f80_1d0:
    .short	0x07ff
.LFUN_8c212f80_1d2:
    .short	0x0800
.LFUN_8c212f80_1d4:
    .short	0xf800
    nop
.LFUN_8c212f80_1d8:
    .long	_DAT_8c264c50
.LFUN_8c212f80_1dc:
    .long	FUN_8c212800
.LFUN_8c212f80_1e0:
    .long	FUN_8c2137a0
.LFUN_8c212f80_1e4:
    .long	FUN_8c213720
.LFUN_8c212f80_1e8:
    .long	_DAT_8c264c58
.LFUN_8c212f80_1ec:
    .long	FUN_8c2136a0
.LFUN_8c212f80_1f0:
    .long	_DAT_8c264c48
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212f80_200:
    mov.w	@r8,r0
    or	#64,r0
.LFUN_8c212f80_204:
    mov.w	r0,@r8
    mov.w	@r8,r0
    or	#4,r0
    mov.w	r0,@r8
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_8c212f80_238,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r8),r2
.LFUN_8c212f80_21a:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_8c212f80_222:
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
.LFUN_8c212f80_238:
    .long	_DAT_8c264c58
    .balign 32
    .size FUN_8c212f80,.-FUN_8c212f80
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212e40,"ax",@progbits
    .align 5
    .global FUN_8c212e40
    .type FUN_8c212e40,@function
FUN_8c212e40:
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
    bt	.LFUN_8c212e40_40
    mov	r9,r3
    add	#32,r3
    mov	r9,r2
    cmp/pz	r9
    bt	.LFUN_8c212e40_2e
    add	#31,r2
.LFUN_8c212e40_2e:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r9
    mov	r9,r1
    mov	r3,r9
    sub	r1,r9
.LFUN_8c212e40_40:
    mov	#0,r5
    mov	#0,r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r0
    mov.l	.LFUN_8c212e40_1dc,r1
    mov.l	@(r0,r1),r2
    tst	r2,r2
    bt	.LFUN_8c212e40_c6
    mov.w	.LFUN_8c212e40_1d0,r8
    mov.w	.LFUN_8c212e40_1d2,r0
    mov.w	.LFUN_8c212e40_1d4,r4
.LFUN_8c212e40_58:
    mov.l	@(16,r2),r1
    cmp/ge	r9,r1
    bf	.LFUN_8c212e40_c0
    tst	r5,r5
    bf	.LFUN_8c212e40_64
    mov	r2,r5
.LFUN_8c212e40_64:
    mov.l	@(12,r2),r3
    tst	r8,r3
    bt	.LFUN_8c212e40_a0
    mov	r3,r1
    add	r0,r1
    mov	r1,r7
    and	r4,r7
    mov.l	@(16,r2),r1
    add	r1,r3
    cmp/ge	r3,r7
    bt	.LFUN_8c212e40_a2
    mov.l	@(12,r2),r1
    mov	r7,r13
    sub	r1,r13
    mov	r13,r1
    cmp/ge	r9,r1
    bt	.LFUN_8c212e40_a2
    mov	r3,r1
    sub	r7,r1
    cmp/ge	r9,r1
    bf	.LFUN_8c212e40_c0
    mov	#2,r6
    bra	.LFUN_8c212e40_a4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212e40_a0:
    mov.l	@(12,r2),r7
.LFUN_8c212e40_a2:
    mov	#1,r6
.LFUN_8c212e40_a4:
    mov	r2,r10
    mov	#0,r2
    bra	.LFUN_8c212e40_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212e40_c0:
    mov.l	@(8,r2),r2
.LFUN_8c212e40_c2:
    tst	r2,r2
    bf	.LFUN_8c212e40_58
.LFUN_8c212e40_c6:
    tst	r6,r6
    bf	.LFUN_8c212e40_d2
    tst	r5,r5
    bt	.LFUN_8c212e40_d2
    mov	#1,r6
    mov	r5,r10
.LFUN_8c212e40_d2:
    tst	r10,r10
    bt	.LFUN_8c212e40_18c
    mov	r6,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c212e40_100
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov	#1,r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c212e40_1e0,r1
    mov	r11,r4
    mov	r7,r5
    mov	r9,r6
    mov	r12,r7
    jsr	@r1
    nop
    bra	.LFUN_8c212e40_224
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212e40_100:
    mov.l	@(16,r10),r1
    cmp/eq	r9,r1
    bf	.LFUN_8c212e40_180
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r9
    mov.l	.LFUN_8c212e40_1dc,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c212e40_1e4,r1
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
    mov.l	.LFUN_8c212e40_1e8,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	r1,@(8,r12)
    mov.l	r12,@(20,r10)
    mov	#1,r1
    mov.w	r1,@r10
    tst	r11,r11
    bf	.LFUN_8c212e40_14a
    mov.w	.LFUN_8c212e40_1d6,r1
    bra	.LFUN_8c212e40_150
    nop
.LFUN_8c212e40_14a:
    mov.w	@r10,r1
    mov.w	.LFUN_8c212e40_1d8,r2
    or	r2,r1
.LFUN_8c212e40_150:
    mov.w	r1,@r10
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_8c212e40_1ec,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
    bra	.LFUN_8c212e40_21c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212e40_180:
    mov.l	.LFUN_8c212e40_1f0,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_8c212e40_192
.LFUN_8c212e40_18c:
    mov	#3,r0
    bra	.LFUN_8c212e40_224
    nop
.LFUN_8c212e40_192:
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
    mov.l	.LFUN_8c212e40_1f4,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c212e40_1e8,r1
    add	r2,r4
    mov	r8,r6
    jsr	@r1
    nop
    mov.l	@(12,r8),r1
    mov.l	r1,@(8,r12)
    mov.l	r12,@(20,r8)
    tst	r11,r11
    bf	.LFUN_8c212e40_200
    mov.w	@r8,r1
    mov.w	.LFUN_8c212e40_1da,r2
    bra	.LFUN_8c212e40_204
    nop
.LFUN_8c212e40_1d0:
    .short	0x07ff
.LFUN_8c212e40_1d2:
    .short	0x0800
.LFUN_8c212e40_1d4:
    .short	0xf800
.LFUN_8c212e40_1d6:
    .short	0x0201
.LFUN_8c212e40_1d8:
    .short	0x0400
.LFUN_8c212e40_1da:
    .short	0x0200
.LFUN_8c212e40_1dc:
    .long	_DAT_8c264c50
.LFUN_8c212e40_1e0:
    .long	FUN_8c213bc0
.LFUN_8c212e40_1e4:
    .long	FUN_8c2137a0
.LFUN_8c212e40_1e8:
    .long	FUN_8c213720
.LFUN_8c212e40_1ec:
    .long	_DAT_8c264c58
.LFUN_8c212e40_1f0:
    .long	FUN_8c2136a0
.LFUN_8c212e40_1f4:
    .long	_DAT_8c264c48
    nop
    nop
    nop
    nop
.LFUN_8c212e40_200:
    mov.w	@r8,r1
    mov.w	.LFUN_8c212e40_23a,r2
.LFUN_8c212e40_204:
    or	r2,r1
    mov.w	r1,@r8
    mov.w	@r8,r0
    or	#4,r0
    mov.w	r0,@r8
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r7
    mov.l	.LFUN_8c212e40_23c,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r8),r2
.LFUN_8c212e40_21c:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_8c212e40_224:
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
.LFUN_8c212e40_23a:
    .short	0x0400
.LFUN_8c212e40_23c:
    .long	_DAT_8c264c58
    .size FUN_8c212e40,.-FUN_8c212e40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2134c0,"ax",@progbits
    .align 5
    .global FUN_8c2134c0
    .type FUN_8c2134c0,@function
FUN_8c2134c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2134c0_4c,r1
    mov.l	@r1,r1
    cmp/ge	r1,r4
    bt	.LFUN_8c2134c0_12
    mov	#0,r1
    bra	.LFUN_8c2134c0_14
    nop
.LFUN_8c2134c0_12:
    mov	#1,r1
.LFUN_8c2134c0_14:
    mov.w	r1,@r5
    mov	#0,r7
    mov.l	.LFUN_8c2134c0_50,r3
    mov.w	@r5,r2
    mov	#20,r1
    muls.w	r1,r2
    sts	macl,r0
    mov.l	@(r0,r3),r2
.LFUN_8c2134c0_24:
    tst	r2,r2
    bt	.LFUN_8c2134c0_40
    mov.l	@(12,r2),r1
    cmp/eq	r4,r1
    bf	.LFUN_8c2134c0_36
    mov	r2,r7
    mov	#0,r2
    bra	.LFUN_8c2134c0_24
    nop
.LFUN_8c2134c0_36:
    mov.l	@(8,r2),r2
    bra	.LFUN_8c2134c0_24
    nop
    nop
    nop
.LFUN_8c2134c0_40:
    mov	r7,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2134c0_4c:
    .long	_DAT_8c264c40
.LFUN_8c2134c0_50:
    .long	_DAT_8c264c48
    .balign 32
    .size FUN_8c2134c0,.-FUN_8c2134c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2131a0,"ax",@progbits
    .align 5
    .global FUN_8c2131a0
    .type FUN_8c2131a0,@function
FUN_8c2131a0:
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
    exts.w	r4,r11
    mov.w	@r10,r1
    mov.l	.LFUN_8c2131a0_150,r2
    and	r2,r1
    mov.w	r1,@r10
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r9
    mov.l	.LFUN_8c2131a0_154,r8
    sts	macl,r5
    mov	r8,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c2131a0_158,r1
    mov	r9,r4
    add	r8,r4
    mov	r10,r6
    jsr	@r1
    nop
    lds	r9,macl
    sts	macl,r7
    mov	r8,r3
    add	#16,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
    add	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r9
    sts	macl,r0
    add	#8,r8
    mov.l	@(r0,r8),r4
    tst	r4,r4
    bt	.LFUN_8c2131a0_7e
    mov.l	@(12,r10),r3
    mov.l	@(16,r10),r1
    mov	r3,r7
    add	r1,r7
.LFUN_8c2131a0_62:
    mov.l	@(12,r4),r2
    cmp/eq	r7,r2
    bt	.LFUN_8c2131a0_70
    mov.l	@(16,r4),r1
    add	r2,r1
    cmp/eq	r1,r3
    bf	.LFUN_8c2131a0_78
.LFUN_8c2131a0_70:
    mov	r4,r9
    mov	#0,r4
    bra	.LFUN_8c2131a0_7a
    nop
.LFUN_8c2131a0_78:
    mov.l	@(8,r4),r4
.LFUN_8c2131a0_7a:
    tst	r4,r4
    bf	.LFUN_8c2131a0_62
.LFUN_8c2131a0_7e:
    tst	r9,r9
    bt	.LFUN_8c2131a0_120
    mov.l	.LFUN_8c2131a0_15c,r12
    mov.l	.LFUN_8c2131a0_158,r13
.LFUN_8c2131a0_86:
    mov.l	@(12,r10),r3
    mov.l	@(16,r10),r1
    mov	r3,r2
    add	r1,r2
    mov.l	@(12,r9),r1
    cmp/eq	r2,r1
    bf	.LFUN_8c2131a0_96
    mov.l	r3,@(12,r9)
.LFUN_8c2131a0_96:
    mov.l	@(16,r9),r1
    mov.l	@(16,r10),r2
    add	r2,r1
    mov.l	r1,@(16,r9)
    mov	r10,r4
    mov.l	.LFUN_8c2131a0_160,r1
    jsr	@r1
    nop
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r8
    mov	r8,r4
    add	r12,r4
    mov	r4,r5
    add	#4,r5
    mov	r9,r6
    jsr	@r13
    nop
    mov	r9,r10
    mov	#0,r9
    mov	r12,r0
    mov.l	@(r0,r8),r4
    tst	r4,r4
    bt	.LFUN_8c2131a0_ea
    mov.l	@(12,r10),r3
    mov.l	@(16,r10),r1
    mov	r3,r7
    add	r1,r7
.LFUN_8c2131a0_ce:
    mov.l	@(12,r4),r2
    cmp/eq	r7,r2
    bt	.LFUN_8c2131a0_dc
    mov.l	@(16,r4),r1
    add	r2,r1
    cmp/eq	r1,r3
    bf	.LFUN_8c2131a0_e4
.LFUN_8c2131a0_dc:
    mov	r4,r9
    mov	#0,r4
    bra	.LFUN_8c2131a0_e6
    nop
.LFUN_8c2131a0_e4:
    mov.l	@(8,r4),r4
.LFUN_8c2131a0_e6:
    tst	r4,r4
    bf	.LFUN_8c2131a0_ce
.LFUN_8c2131a0_ea:
    tst	r9,r9
    bf	.LFUN_8c2131a0_86
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r4
    mov.l	.LFUN_8c2131a0_15c,r1
    add	r1,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c2131a0_164,r1
    mov	r10,r6
    jsr	@r1
    nop
    bra	.LFUN_8c2131a0_136
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2131a0_120:
    mov	#20,r1
    muls.w	r1,r11
    sts	macl,r4
    mov.l	.LFUN_8c2131a0_15c,r1
    add	r1,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c2131a0_164,r1
    mov	r10,r6
    jsr	@r1
    nop
.LFUN_8c2131a0_136:
    mov	#0,r0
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
.LFUN_8c2131a0_150:
    .long	0x0000fffb
.LFUN_8c2131a0_154:
    .long	_DAT_8c264c48
.LFUN_8c2131a0_158:
    .long	FUN_8c2137a0
.LFUN_8c2131a0_15c:
    .long	_DAT_8c264c50
.LFUN_8c2131a0_160:
    .long	FUN_8c213360
.LFUN_8c2131a0_164:
    .long	FUN_8c213720
    .balign 32
    .size FUN_8c2131a0,.-FUN_8c2131a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2136a0,"ax",@progbits
    .align 5
    .global FUN_8c2136a0
    .type FUN_8c2136a0,@function
FUN_8c2136a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r1
    mov.l	.LFUN_8c2136a0_3c,r3
    mov	#24,r2
    mov	#1,r6
    mov.w	.LFUN_8c2136a0_38,r7
.LFUN_8c2136a0_e:
    mul.l	r2,r1
    sts	macl,r0
    mov.w	@(r0,r3),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2136a0_28
    sts	macl,r0
    mov.w	r6,@(r0,r3)
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    bra	.LFUN_8c2136a0_30
    nop
.LFUN_8c2136a0_28:
    add	#1,r1
    cmp/gt	r7,r1
    bf	.LFUN_8c2136a0_e
    mov	#0,r0
.LFUN_8c2136a0_30:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2136a0_38:
    .short	0x07ff
    nop
.LFUN_8c2136a0_3c:
    .long	_DAT_8c2c0438
    .size FUN_8c2136a0,.-FUN_8c2136a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c213360,"ax",@progbits
    .align 5
    .global FUN_8c213360
    .type FUN_8c213360,@function
FUN_8c213360:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r3
    mov	#24,r6
    mov.l	.LFUN_8c213360_3c,r7
    mov.w	.LFUN_8c213360_36,r8
    mov.w	.LFUN_8c213360_38,r5
.LFUN_8c213360_10:
    mul.l	r6,r3
    sts	macl,r1
    add	r7,r1
    cmp/eq	r4,r1
    bf	.LFUN_8c213360_26
    sts	macl,r2
    sts	macl,r0
    mov.w	@(r0,r7),r1
    and	r8,r1
    mov	r7,r0
    mov.w	r1,@(r0,r2)
.LFUN_8c213360_26:
    add	#1,r3
    cmp/gt	r5,r3
    bf	.LFUN_8c213360_10
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c213360_36:
    .short	0xfffe
.LFUN_8c213360_38:
    .short	0x07ff
    nop
.LFUN_8c213360_3c:
    .long	_DAT_8c2c0438
    .size FUN_8c213360,.-FUN_8c213360
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2137e0,"ax",@progbits
    .align 5
    .global FUN_8c2137e0
    .type FUN_8c2137e0,@function
FUN_8c2137e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.w	.LFUN_8c2137e0_a4,r3
    sub	r3,r15
    mov	r15,r14
    mov	r4,r13
    mov	r5,r11
    mov	r6,r12
    mov.w	.LFUN_8c2137e0_a4,r1
    cmp/hi	r1,r12
    bf	.LFUN_8c2137e0_5c
    mov	r1,r10
.LFUN_8c2137e0_24:
    mov	r14,r4
    mov	r11,r5
    mov.w	.LFUN_8c2137e0_a4,r6
    mov.l	.LFUN_8c2137e0_a8,r1
    jsr	@r1
    nop
    mov	r14,r8
    mov	#0,r9
.LFUN_8c2137e0_34:
    mov	r8,r4
    mov.l	.LFUN_8c2137e0_ac,r1
    jsr	@r1
    nop
    add	#32,r8
    add	#1,r9
    mov	#63,r1
    cmp/gt	r1,r9
    bf	.LFUN_8c2137e0_34
    mov	r13,r4
    mov	r14,r5
    mov	r10,r6
    mov.l	.LFUN_8c2137e0_b0,r1
    jsr	@r1
    nop
    add	r10,r11
    add	r10,r13
    sub	r10,r12
    cmp/hi	r10,r12
    bt	.LFUN_8c2137e0_24
.LFUN_8c2137e0_5c:
    mov.l	.LFUN_8c2137e0_a8,r1
    mov	r14,r4
    mov	r11,r5
    mov	r12,r6
    jsr	@r1
    nop
    mov	r14,r8
    mov	#0,r9
    mov.l	.LFUN_8c2137e0_ac,r11
    mov	#63,r10
.LFUN_8c2137e0_70:
    mov	r8,r4
    jsr	@r11
    nop
    add	#32,r8
    add	#1,r9
    cmp/gt	r10,r9
    bf	.LFUN_8c2137e0_70
    mov.l	.LFUN_8c2137e0_b0,r1
    mov	r13,r4
    mov	r14,r5
    mov	r12,r6
    jsr	@r1
    nop
    mov.w	.LFUN_8c2137e0_a4,r7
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
.LFUN_8c2137e0_a4:
    .short	0x0800
    nop
.LFUN_8c2137e0_a8:
    .long	FUN_8c217ac0
.LFUN_8c2137e0_ac:
    .long	_kmyPurgeCache
.LFUN_8c2137e0_b0:
    .long	FUN_8c217620
    .balign 32
    .size FUN_8c2137e0,.-FUN_8c2137e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c213600,"ax",@progbits
    .align 5
    .global FUN_8c213600
    .type FUN_8c213600,@function
FUN_8c213600:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r12
    mov	r5,r11
    mov.l	@r12,r10
    mov.l	@r6,r8
    tst	r10,r10
    bf	.LFUN_8c213600_20
    bra	.LFUN_8c213600_224
    nop
.LFUN_8c213600_20:
    tst	r8,r8
    bra	.LFUN_8c213600_21e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213600_40:
    mov	#3,r0
    bra	.LFUN_8c213600_226
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213600_60:
    mov	#0,r9
    mov.l	@r8,r0
    tst	#96,r0
    bf	.LFUN_8c213600_7e
    mov.w	.LFUN_8c213600_1b2,r2
    and	r0,r2
    mov.w	.LFUN_8c213600_1b4,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c213600_7e
    mov.w	.LFUN_8c213600_1b6,r1
    mov	r0,r2
    and	r1,r2
    add	#-2,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213600_80
.LFUN_8c213600_7e:
    mov	#1,r9
.LFUN_8c213600_80:
    mov.w	.LFUN_8c213600_1b8,r1
    mov.l	@r8,r3
    tst	r1,r3
    bf	.LFUN_8c213600_a0
    mov.w	.LFUN_8c213600_1ba,r1
    mov	r3,r2
    and	r1,r2
    add	#-2,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c213600_a0
    mov.w	.LFUN_8c213600_1bc,r1
    mov	r3,r2
    and	r1,r2
    add	#-2,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213600_a2
.LFUN_8c213600_a0:
    mov	#2,r9
.LFUN_8c213600_a2:
    tst	r9,r9
    bf	.LFUN_8c213600_aa
    bra	.LFUN_8c213600_1e0
    nop
.LFUN_8c213600_aa:
    mov.l	@(12,r10),r0
    mov.l	@(16,r10),r1
    mov	r0,r2
    add	r1,r2
    mov.l	@(12,r8),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213600_190
    and	#31,r0
    tst	r0,r0
    bt	.LFUN_8c213600_10a
    mov.l	.LFUN_8c213600_1c0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c213600_40
    mov.l	@(12,r10),r1
    mov.l	r1,@(12,r0)
    mov.l	@(12,r10),r2
    add	#31,r2
    mov	#-32,r1
    and	r1,r2
    mov.l	r2,@(12,r10)
    mov.l	@(12,r0),r1
    sub	r1,r2
    mov.l	r2,@(16,r0)
    mov.l	@(16,r10),r1
    sub	r2,r1
    mov.l	r1,@(16,r10)
    mov.l	@(4,r10),r6
    tst	r6,r6
    bf	.LFUN_8c213600_100
    mov.l	.LFUN_8c213600_1c4,r1
    mov	r12,r4
    mov	r11,r5
    mov	r0,r6
    jsr	@r1
    nop
    bra	.LFUN_8c213600_10a
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213600_100:
    mov.l	.LFUN_8c213600_1c8,r1
    mov	r11,r4
    mov	r0,r5
    jsr	@r1
    nop
.LFUN_8c213600_10a:
    mov.l	@(12,r8),r5
    mov.l	@(16,r8),r6
    mov.l	.LFUN_8c213600_1cc,r1
    mov.l	@(12,r10),r4
    jsr	@r1
    nop
    mov.l	@(12,r8),r2
    mov.l	@(12,r10),r1
    mov	r2,r3
    sub	r1,r3
    mov.l	r1,@(12,r8)
    mov.l	@(12,r10),r1
    mov.l	@(16,r8),r2
    add	r2,r1
    mov.l	r1,@(12,r10)
    mov	r9,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c213600_138
    mov.l	@(20,r8),r2
    mov.l	@(12,r8),r1
    mov.l	r1,@(28,r2)
    bra	.LFUN_8c213600_164
    nop
.LFUN_8c213600_138:
    mov.l	@(20,r8),r1
    mov.l	@(12,r8),r2
    mov.l	r2,@(8,r1)
    mov	#0,r7
    mov	r3,r1
    shlr2	r1
    mov	r1,r2
    shll2	r2
    mov	#15,r6
.LFUN_8c213600_14a:
    mov.l	@(20,r8),r1
    mov	r7,r0
    shll2	r0
    add	#12,r1
    mov.l	@(r0,r1),r3
    tst	r3,r3
    bt	.LFUN_8c213600_15e
    mov.l	@(28,r3),r1
    sub	r2,r1
    mov.l	r1,@(28,r3)
.LFUN_8c213600_15e:
    add	#1,r7
    cmp/gt	r6,r7
    bf	.LFUN_8c213600_14a
.LFUN_8c213600_164:
    mov.l	@(8,r10),r9
    tst	r9,r9
    bt	.LFUN_8c213600_190
    mov.l	@(12,r10),r2
    mov.l	@(16,r10),r3
    add	r3,r2
    mov.l	@(12,r9),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213600_190
    mov.l	@(16,r9),r1
    add	r3,r1
    mov.l	r1,@(16,r10)
    mov.l	.LFUN_8c213600_1d0,r1
    mov	r12,r4
    mov	r11,r5
    mov	r9,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c213600_1d4,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_8c213600_190:
    tst	r8,r8
    bt	.LFUN_8c213600_1aa
    mov.l	@(12,r10),r2
    mov	r2,r3
    mov.l	@(12,r8),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c213600_1aa
.LFUN_8c213600_19e:
    mov.l	@(8,r8),r8
    tst	r8,r8
    bt	.LFUN_8c213600_1aa
    mov.l	@(12,r8),r1
    cmp/gt	r1,r3
    bt	.LFUN_8c213600_19e
.LFUN_8c213600_1aa:
    tst	r8,r8
    bf	.LFUN_8c213600_21c
    bra	.LFUN_8c213600_224
    nop
.LFUN_8c213600_1b2:
    .short	0x0082
.LFUN_8c213600_1b4:
    .short	0x0080
.LFUN_8c213600_1b6:
    .short	0x0102
.LFUN_8c213600_1b8:
    .short	0x0600
.LFUN_8c213600_1ba:
    .short	0x0802
.LFUN_8c213600_1bc:
    .short	0x1002
    nop
.LFUN_8c213600_1c0:
    .long	FUN_8c2136a0
.LFUN_8c213600_1c4:
    .long	FUN_8c213720
.LFUN_8c213600_1c8:
    .long	FUN_8c213760
.LFUN_8c213600_1cc:
    .long	FUN_8c2137e0
.LFUN_8c213600_1d0:
    .long	FUN_8c2137a0
.LFUN_8c213600_1d4:
    .long	FUN_8c213360
    nop
    nop
    nop
    nop
.LFUN_8c213600_1e0:
    tst	r10,r10
    bt	.LFUN_8c213600_1fa
    mov.l	@(12,r10),r2
    mov.l	@(12,r8),r1
    mov	r1,r3
    cmp/ge	r1,r2
    bt	.LFUN_8c213600_1fa
.LFUN_8c213600_1ee:
    mov.l	@(8,r10),r10
    tst	r10,r10
    bt	.LFUN_8c213600_1fa
    mov.l	@(12,r10),r1
    cmp/ge	r3,r1
    bf	.LFUN_8c213600_1ee
.LFUN_8c213600_1fa:
    tst	r10,r10
    bt	.LFUN_8c213600_224
    tst	r8,r8
    bt	.LFUN_8c213600_218
    mov.l	@(12,r10),r2
    mov	r2,r3
    mov.l	@(12,r8),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c213600_218
.LFUN_8c213600_20c:
    mov.l	@(8,r8),r8
    tst	r8,r8
    bt	.LFUN_8c213600_218
    mov.l	@(12,r8),r1
    cmp/gt	r1,r3
    bt	.LFUN_8c213600_20c
.LFUN_8c213600_218:
    tst	r8,r8
    bt	.LFUN_8c213600_224
.LFUN_8c213600_21c:
    tst	r10,r10
.LFUN_8c213600_21e:
    bt	.LFUN_8c213600_224
    bra	.LFUN_8c213600_60
    nop
.LFUN_8c213600_224:
    mov	#0,r0
.LFUN_8c213600_226:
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
    .balign 32
    .size FUN_8c213600,.-FUN_8c213600
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c213bc0,"ax",@progbits
    .align 5
    .global FUN_8c213bc0
    .type FUN_8c213bc0,@function
FUN_8c213bc0:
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
    mov.l	r5,@(4,r14)
    mov	r6,r11
    mov.l	r7,@(8,r14)
    exts.w	r4,r4
    mov.l	r4,@r14
    mov	r5,r7
    add	r11,r7
    mov	#31,r1
    and	r11,r1
    tst	r1,r1
    bt	.LFUN_8c213bc0_48
    mov	r11,r3
    add	#32,r3
    mov	r11,r2
    cmp/pz	r11
    bt	.LFUN_8c213bc0_36
    add	#31,r2
.LFUN_8c213bc0_36:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r11
    mov	r11,r1
    mov	r3,r11
    sub	r1,r11
.LFUN_8c213bc0_48:
    mov	#0,r13
    mov	#20,r1
    mov.w	@r14,r0
    muls.w	r1,r0
    sts	macl,r0
    mov.l	.LFUN_8c213bc0_268,r1
    mov.l	@(r0,r1),r2
.LFUN_8c213bc0_56:
    tst	r2,r2
    bt	.LFUN_8c213bc0_a0
    mov.l	@(12,r2),r3
    mov.l	@(4,r14),r1
    cmp/gt	r1,r3
    bt	.LFUN_8c213bc0_7c
    mov.l	@(16,r2),r1
    add	r3,r1
    mov.l	@(4,r14),r6
    cmp/gt	r6,r1
    bf	.LFUN_8c213bc0_7c
    cmp/gt	r7,r3
    bt	.LFUN_8c213bc0_7c
    cmp/ge	r7,r1
    bf	.LFUN_8c213bc0_7c
    mov	r2,r13
    mov	#0,r2
    bra	.LFUN_8c213bc0_56
    nop
.LFUN_8c213bc0_7c:
    mov.l	@(8,r2),r2
    bra	.LFUN_8c213bc0_56
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213bc0_a0:
    tst	r13,r13
    bt	.LFUN_8c213bc0_154
    mov.l	@(16,r13),r1
    cmp/eq	r11,r1
    bf	.LFUN_8c213bc0_140
    mov	#20,r1
    mov.w	@r14,r0
    muls.w	r1,r0
    sts	macl,r9
    mov.l	.LFUN_8c213bc0_268,r8
    mov	r9,r4
    add	r8,r4
    mov	r4,r5
    add	#4,r5
    mov.l	.LFUN_8c213bc0_26c,r1
    mov	r13,r6
    jsr	@r1
    nop
    lds	r9,macl
    sts	macl,r4
    mov	r8,r2
    add	#-8,r2
    sts	macl,r5
    add	#-4,r8
    add	r8,r5
    mov.l	.LFUN_8c213bc0_270,r1
    add	r2,r4
    mov	r13,r6
    jsr	@r1
    nop
    mov.l	@(12,r13),r1
    mov.l	@(8,r14),r2
    mov.l	r1,@(8,r2)
    mov.l	r2,@(20,r13)
    mov	#1,r1
    mov.w	r1,@r13
    mov.l	@r14,r6
    tst	r6,r6
    bf	.LFUN_8c213bc0_f4
    mov.w	.LFUN_8c213bc0_260,r1
    bra	.LFUN_8c213bc0_fa
    nop
.LFUN_8c213bc0_f4:
    mov.w	@r13,r1
    mov.w	.LFUN_8c213bc0_262,r2
    or	r2,r1
.LFUN_8c213bc0_fa:
    mov.w	r1,@r13
    mov.l	@(48,r14),r0
    tst	r0,r0
    bt	.LFUN_8c213bc0_108
    mov.w	@r13,r0
    or	#2,r0
    mov.w	r0,@r13
.LFUN_8c213bc0_108:
    mov.l	@(52,r14),r1
    tst	r1,r1
    bt	.LFUN_8c213bc0_114
    mov.w	@r13,r0
    or	#4,r0
    mov.w	r0,@r13
.LFUN_8c213bc0_114:
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
    sts	macl,r7
    mov.l	.LFUN_8c213bc0_274,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r13),r2
    bra	.LFUN_8c213bc0_358
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213bc0_140:
    mov.l	@(12,r13),r1
    mov.l	@(4,r14),r2
    cmp/eq	r2,r1
    bf	.LFUN_8c213bc0_1e0
    mov.l	.LFUN_8c213bc0_278,r1
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bf	.LFUN_8c213bc0_158
.LFUN_8c213bc0_154:
    bra	.LFUN_8c213bc0_2a0
    nop
.LFUN_8c213bc0_158:
    mov.l	@(12,r13),r1
    mov.l	r1,@(12,r10)
    mov.l	r11,@(16,r10)
    mov.l	@(16,r13),r1
    mov	r1,r12
    sub	r11,r12
    mov.l	r12,@(16,r13)
    mov.l	@(12,r13),r1
    add	r11,r1
    mov.l	r1,@(12,r13)
    mov	#20,r1
    mov.w	@r14,r6
    muls.w	r1,r6
    sts	macl,r4
    mov.l	.LFUN_8c213bc0_27c,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c213bc0_270,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	@(8,r14),r0
    mov.l	r1,@(8,r0)
    mov.l	r0,@(20,r10)
    mov.l	@r14,r1
    tst	r1,r1
    bf	.LFUN_8c213bc0_19e
    mov.w	@r10,r1
    mov.w	.LFUN_8c213bc0_264,r2
    bra	.LFUN_8c213bc0_1a2
    nop
.LFUN_8c213bc0_19e:
    mov.w	@r10,r1
    mov.w	.LFUN_8c213bc0_262,r2
.LFUN_8c213bc0_1a2:
    or	r2,r1
    mov.w	r1,@r10
    mov.l	@(48,r14),r2
    tst	r2,r2
    bt	.LFUN_8c213bc0_1b2
    mov.w	@r10,r0
    or	#2,r0
    mov.w	r0,@r10
.LFUN_8c213bc0_1b2:
    mov.l	@(52,r14),r6
    tst	r6,r6
    bt	.LFUN_8c213bc0_1be
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
.LFUN_8c213bc0_1be:
    mov	#20,r1
    mov.w	@r14,r0
    muls.w	r1,r0
    bra	.LFUN_8c213bc0_34e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213bc0_1e0:
    mov.l	@(12,r13),r1
    mov.l	@(16,r13),r2
    add	r2,r1
    cmp/eq	r7,r1
    bf	.LFUN_8c213bc0_280
    mov.l	.LFUN_8c213bc0_278,r1
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bt	.LFUN_8c213bc0_2a0
    mov.l	@(16,r13),r1
    mov	r1,r12
    sub	r11,r12
    mov.l	r12,@(16,r13)
    mov.l	@(4,r14),r1
    mov.l	r1,@(12,r10)
    mov.l	r11,@(16,r10)
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
    sts	macl,r4
    mov.l	.LFUN_8c213bc0_27c,r2
    sts	macl,r5
    mov	r2,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c213bc0_270,r1
    add	r2,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	@(8,r14),r6
    mov.l	r1,@(8,r6)
    mov.l	r6,@(20,r10)
    mov.l	@r14,r0
    tst	r0,r0
    bf	.LFUN_8c213bc0_236
    mov.w	@r10,r1
    mov.w	.LFUN_8c213bc0_264,r2
    bra	.LFUN_8c213bc0_23a
    nop
.LFUN_8c213bc0_236:
    mov.w	@r10,r1
    mov.w	.LFUN_8c213bc0_262,r2
.LFUN_8c213bc0_23a:
    or	r2,r1
    mov.w	r1,@r10
    mov.l	@(48,r14),r1
    tst	r1,r1
    bt	.LFUN_8c213bc0_24a
    mov.w	@r10,r0
    or	#2,r0
    mov.w	r0,@r10
.LFUN_8c213bc0_24a:
    mov.l	@(52,r14),r2
    tst	r2,r2
    bt	.LFUN_8c213bc0_256
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
.LFUN_8c213bc0_256:
    mov	#20,r1
    mov.w	@r14,r6
    muls.w	r1,r6
    bra	.LFUN_8c213bc0_34e
    nop
.LFUN_8c213bc0_260:
    .short	0x0801
.LFUN_8c213bc0_262:
    .short	0x1000
.LFUN_8c213bc0_264:
    .short	0x0800
    nop
.LFUN_8c213bc0_268:
    .long	_DAT_8c264c50
.LFUN_8c213bc0_26c:
    .long	FUN_8c2137a0
.LFUN_8c213bc0_270:
    .long	FUN_8c213720
.LFUN_8c213bc0_274:
    .long	_DAT_8c264c58
.LFUN_8c213bc0_278:
    .long	FUN_8c2136a0
.LFUN_8c213bc0_27c:
    .long	_DAT_8c264c48
.LFUN_8c213bc0_280:
    mov.l	.LFUN_8c213bc0_37c,r1
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bt	.LFUN_8c213bc0_2a0
    mov.l	.LFUN_8c213bc0_37c,r1
    jsr	@r1
    nop
    mov.l	r0,@(12,r14)
    tst	r0,r0
    bf	.LFUN_8c213bc0_2c0
    mov.l	.LFUN_8c213bc0_380,r1
    mov	r10,r4
    jsr	@r1
    nop
.LFUN_8c213bc0_2a0:
    mov	#3,r0
    bra	.LFUN_8c213bc0_360
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213bc0_2c0:
    mov.l	@(16,r13),r9
    mov.l	@(12,r13),r1
    mov.l	@(4,r14),r12
    sub	r1,r12
    mov.l	r12,@(16,r13)
    mov.l	@(4,r14),r1
    mov.l	r1,@(12,r10)
    mov.l	r11,@(16,r10)
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
    sts	macl,r13
    mov.l	.LFUN_8c213bc0_384,r8
    sts	macl,r5
    mov	r8,r1
    add	#4,r1
    add	r1,r5
    mov.l	.LFUN_8c213bc0_388,r1
    mov	r13,r4
    add	r8,r4
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@(4,r14),r1
    add	r11,r1
    mov.l	@(12,r14),r6
    mov.l	r1,@(12,r6)
    mov	r12,r1
    add	r11,r1
    sub	r1,r9
    mov.l	r9,@(16,r6)
    mov	r8,r4
    add	r13,r4
    add	#12,r8
    mov	r8,r0
    mov.l	@(r0,r13),r6
    mov.l	.LFUN_8c213bc0_38c,r1
    add	#12,r4
    mov.l	@(12,r14),r5
    jsr	@r1
    nop
    mov.l	@(12,r10),r1
    mov.l	@(8,r14),r2
    mov.l	r1,@(8,r2)
    mov.l	r2,@(20,r10)
    mov.l	@r14,r6
    tst	r6,r6
    bf	.LFUN_8c213bc0_328
    mov.w	@r10,r1
    mov.w	.LFUN_8c213bc0_378,r2
    bra	.LFUN_8c213bc0_32c
    nop
.LFUN_8c213bc0_328:
    mov.w	@r10,r1
    mov.w	.LFUN_8c213bc0_37a,r2
.LFUN_8c213bc0_32c:
    or	r2,r1
    mov.w	r1,@r10
    mov.l	@(48,r14),r0
    tst	r0,r0
    bt	.LFUN_8c213bc0_33c
    mov.w	@r10,r0
    or	#2,r0
    mov.w	r0,@r10
.LFUN_8c213bc0_33c:
    mov.l	@(52,r14),r1
    tst	r1,r1
    bt	.LFUN_8c213bc0_348
    mov.w	@r10,r0
    or	#4,r0
    mov.w	r0,@r10
.LFUN_8c213bc0_348:
    mov	#20,r1
    mov.w	@r14,r2
    muls.w	r1,r2
.LFUN_8c213bc0_34e:
    sts	macl,r7
    mov.l	.LFUN_8c213bc0_390,r3
    sts	macl,r0
    mov.l	@(r0,r3),r1
    mov.l	@(16,r10),r2
.LFUN_8c213bc0_358:
    sub	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r7)
    mov	#0,r0
.LFUN_8c213bc0_360:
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
.LFUN_8c213bc0_378:
    .short	0x0800
.LFUN_8c213bc0_37a:
    .short	0x1000
.LFUN_8c213bc0_37c:
    .long	FUN_8c2136a0
.LFUN_8c213bc0_380:
    .long	FUN_8c213360
.LFUN_8c213bc0_384:
    .long	_DAT_8c264c48
.LFUN_8c213bc0_388:
    .long	FUN_8c213720
.LFUN_8c213bc0_38c:
    .long	FUN_8c213760
.LFUN_8c213bc0_390:
    .long	_DAT_8c264c58
    .balign 32
    .size FUN_8c213bc0,.-FUN_8c213bc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c213f60,"ax",@progbits
    .align 5
    .global FUN_8c213f60
    .type FUN_8c213f60,@function
FUN_8c213f60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-76,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r11
    mov	#31,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c213f60_3c
    mov	r8,r3
    add	#32,r3
    mov	r8,r2
    cmp/pz	r8
    bt	.LFUN_8c213f60_2a
    add	#31,r2
.LFUN_8c213f60_2a:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r8
    mov	r8,r1
    mov	r3,r8
    sub	r1,r8
.LFUN_8c213f60_3c:
    mov.l	.LFUN_8c213f60_cc,r9
    mov	#0,r4
    mov	r8,r5
    mov	r11,r6
    jsr	@r9
    nop
    tst	r0,r0
    bf	.LFUN_8c213f60_56
    mov	#1,r4
    mov	r8,r5
    mov	r11,r6
    jsr	@r9
    nop
.LFUN_8c213f60_56:
    tst	r0,r0
    bt	.LFUN_8c213f60_6e
    mov.l	@(12,r0),r1
    mov.l	r1,@(8,r11)
    mov.l	r11,@(20,r0)
    mov.w	@r0,r1
    mov	#4,r2
    or	r2,r1
    mov.w	r1,@r0
    mov	#0,r0
    bra	.LFUN_8c213f60_b6
    nop
.LFUN_8c213f60_6e:
    mov.l	.LFUN_8c213f60_d0,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r9
    cmp/eq	#-1,r0
    bf	.LFUN_8c213f60_82
    mov	#3,r0
    bra	.LFUN_8c213f60_b6
    nop
.LFUN_8c213f60_82:
    add	#-8,r15
    mov	#1,r10
    mov.l	r10,@r15
    mov.l	r10,@(4,r15)
    mov.l	.LFUN_8c213f60_d4,r12
    mov	#0,r4
    mov	r9,r5
    mov	r8,r6
    mov	r11,r7
    jsr	@r12
    nop
    add	#8,r15
    tst	r0,r0
    bf	.LFUN_8c213f60_b6
    add	#-8,r15
    mov.l	.LFUN_8c213f60_d8,r1
    mov.l	@r1,r1
    mov	r9,r5
    add	r1,r5
    mov.l	r10,@r15
    mov.l	r0,@(4,r15)
    mov	r10,r4
    mov	r8,r6
    mov	r14,r7
    jsr	@r12
    nop
.LFUN_8c213f60_b6:
    add	#76,r14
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
.LFUN_8c213f60_cc:
    .long	FUN_8c213f40
.LFUN_8c213f60_d0:
    .long	FUN_8c214380
.LFUN_8c213f60_d4:
    .long	FUN_8c213bc0
.LFUN_8c213f60_d8:
    .long	_DAT_8c264c3c
    .balign 32
    .size FUN_8c213f60,.-FUN_8c213f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2141e0,"ax",@progbits
    .align 5
    .global FUN_8c2141e0
    .type FUN_8c2141e0,@function
FUN_8c2141e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r1
    mov.l	.LFUN_8c2141e0_3c,r3
    mov	#76,r2
    mov	#1,r6
    mov.w	.LFUN_8c2141e0_38,r7
.LFUN_8c2141e0_e:
    mul.l	r2,r1
    sts	macl,r0
    mov.w	@(r0,r3),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2141e0_28
    sts	macl,r0
    mov.w	r6,@(r0,r3)
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    bra	.LFUN_8c2141e0_30
    nop
.LFUN_8c2141e0_28:
    add	#1,r1
    cmp/gt	r7,r1
    bf	.LFUN_8c2141e0_e
    mov	#0,r0
.LFUN_8c2141e0_30:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2141e0_38:
    .short	0x03ff
    nop
.LFUN_8c2141e0_3c:
    .long	_DAT_8c2cc438
    .size FUN_8c2141e0,.-FUN_8c2141e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c214220,"ax",@progbits
    .align 5
    .global FUN_8c214220
    .type FUN_8c214220,@function
FUN_8c214220:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r3
    mov	#76,r6
    mov.l	.LFUN_8c214220_3c,r7
    mov.w	.LFUN_8c214220_36,r8
    mov.w	.LFUN_8c214220_38,r5
.LFUN_8c214220_10:
    mul.l	r6,r3
    sts	macl,r1
    add	r7,r1
    cmp/eq	r4,r1
    bf	.LFUN_8c214220_26
    sts	macl,r2
    sts	macl,r0
    mov.w	@(r0,r7),r1
    and	r8,r1
    mov	r7,r0
    mov.w	r1,@(r0,r2)
.LFUN_8c214220_26:
    add	#1,r3
    cmp/gt	r5,r3
    bf	.LFUN_8c214220_10
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c214220_36:
    .short	0xfffe
.LFUN_8c214220_38:
    .short	0x03ff
    nop
.LFUN_8c214220_3c:
    .long	_DAT_8c2cc438
    .size FUN_8c214220,.-FUN_8c214220
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c214380,"ax",@progbits
    .align 5
    .global FUN_8c214380
    .type FUN_8c214380,@function
FUN_8c214380:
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
    mov	#31,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c214380_3a
    mov	r10,r3
    add	#32,r3
    mov	r10,r2
    cmp/pz	r10
    bt	.LFUN_8c214380_28
    add	#31,r2
.LFUN_8c214380_28:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r10
    mov	r10,r1
    mov	r3,r10
    sub	r1,r10
.LFUN_8c214380_3a:
    mov.l	.LFUN_8c214380_98,r1
    mov.l	@(8,r1),r9
    tst	r9,r9
    bt	.LFUN_8c214380_7e
.LFUN_8c214380_42:
    mov.l	@(16,r9),r2
    cmp/ge	r10,r2
    bf	.LFUN_8c214380_78
    sub	r10,r2
    mov.l	@(12,r9),r1
    mov	r2,r11
    add	r1,r11
    mov	r1,r8
    cmp/gt	r11,r8
    bt	.LFUN_8c214380_78
    mov.l	.LFUN_8c214380_9c,r13
    mov.l	.LFUN_8c214380_a0,r12
.LFUN_8c214380_5a:
    mov.l	@r13,r1
    mov	r8,r5
    add	r1,r5
    mov	#1,r4
    mov	r10,r6
    jsr	@r12
    nop
    tst	r0,r0
    bf	.LFUN_8c214380_72
    mov	r8,r0
    bra	.LFUN_8c214380_80
    nop
.LFUN_8c214380_72:
    add	#32,r8
    cmp/gt	r11,r8
    bf	.LFUN_8c214380_5a
.LFUN_8c214380_78:
    mov.l	@(8,r9),r9
    tst	r9,r9
    bf	.LFUN_8c214380_42
.LFUN_8c214380_7e:
    mov	#-1,r0
.LFUN_8c214380_80:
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
.LFUN_8c214380_98:
    .long	_DAT_8c264c48
.LFUN_8c214380_9c:
    .long	_DAT_8c264c3c
.LFUN_8c214380_a0:
    .long	FUN_8c212780
    .balign 32
    .size FUN_8c214380,.-FUN_8c214380
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c214a40,"ax",@progbits
    .align 5
    .global FUN_8c214a40
    .type FUN_8c214a40,@function
FUN_8c214a40:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c214a40_70,r3
    mov.l	.LFUN_8c214a40_74,r1
    mov	#0,r2
    mov.l	r2,@r1
    add	#4,r1
    mov.l	r2,@r1
    add	#4,r1
    mov.l	r2,@r1
    mov.w	.LFUN_8c214a40_6c,r1
    mov.l	r1,@r3
    add	#20,r3
    mov.l	.LFUN_8c214a40_78,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c214a40_7c,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c214a40_80,r1
    mov	#16,r3
    mov.l	r3,@r1
    add	#4,r1
    mov.l	r3,@r1
    mov.l	.LFUN_8c214a40_84,r1
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    mov.l	.LFUN_8c214a40_88,r1
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    mov.l	.LFUN_8c214a40_8c,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c214a40_90,r2
    mov	#7,r1
    mov	r1,r6
    mov.l	r1,@r2
    mov.l	.LFUN_8c214a40_94,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov	#0,r1
    mov	#32,r2
    mov.l	.LFUN_8c214a40_98,r4
    mov	#0,r5
    mov.l	.LFUN_8c214a40_9c,r3
    mov	#8,r7
.LFUN_8c214a40_56:
    mul.l	r2,r1
    sts	macl,r0
    mov.l	r5,@(r0,r4)
    mov.l	r7,@(r0,r3)
    add	#1,r1
    cmp/hi	r6,r1
    bf	.LFUN_8c214a40_56
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c214a40_6c:
    .short	0x12c0
    nop
.LFUN_8c214a40_70:
    .long	0xffa0002c
.LFUN_8c214a40_74:
    .long	0xffa00020
.LFUN_8c214a40_78:
    .long	0x00008201
.LFUN_8c214a40_7c:
    .long	0xa05f6884
.LFUN_8c214a40_80:
    .long	0xff000038
.LFUN_8c214a40_84:
    .long	_DAT_8c2df638
.LFUN_8c214a40_88:
    .long	_DAT_8c2df644
.LFUN_8c214a40_8c:
    .long	_DAT_8c2df640
.LFUN_8c214a40_90:
    .long	_DAT_8c2df644+8
.LFUN_8c214a40_94:
    .long	_DAT_8c2df644+12
.LFUN_8c214a40_98:
    .long	_DAT_8c2df450
.LFUN_8c214a40_9c:
    .long	_DAT_8c2df550
    .size FUN_8c214a40,.-FUN_8c214a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c214ae0,"ax",@progbits
    .align 5
    .global FUN_8c214ae0
    .type FUN_8c214ae0,@function
FUN_8c214ae0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c214ae0_70,r1
    mov	#0,r3
    mov.l	r3,@r1
    mov.l	.LFUN_8c214ae0_74,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	r3,@r2
    mov.l	.LFUN_8c214ae0_70,r2
.LFUN_8c214ae0_14:
    mov.l	@r2,r1
    tst	r1,r1
    bf	.LFUN_8c214ae0_14
    mov.l	.LFUN_8c214ae0_78,r2
    mov.l	@r2,r3
    mov	#-2,r1
    and	r3,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c214ae0_74,r3
    mov	#1,r1
    mov.l	r1,@r3
    mov	#0,r2
    mov.l	r2,@r3
    mov.l	.LFUN_8c214ae0_7c,r1
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    mov.l	.LFUN_8c214ae0_80,r1
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    mov.l	.LFUN_8c214ae0_84,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c214ae0_88,r2
    mov	#7,r1
    mov	r1,r7
    mov.l	r1,@r2
    mov.l	.LFUN_8c214ae0_8c,r2
    mov.l	r1,@r2
    mov	#0,r3
    mov	#32,r1
    mov.l	.LFUN_8c214ae0_90,r4
    mov	#0,r5
    mov.l	.LFUN_8c214ae0_94,r2
    mov	#8,r6
.LFUN_8c214ae0_56:
    mul.l	r1,r3
    sts	macl,r0
    mov.l	r5,@(r0,r4)
    mov.l	r6,@(r0,r2)
    add	#1,r3
    cmp/hi	r7,r3
    bf	.LFUN_8c214ae0_56
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c214ae0_70:
    .long	0xa05f6808
.LFUN_8c214ae0_74:
    .long	0xa05f8008
.LFUN_8c214ae0_78:
    .long	0xffa0002c
.LFUN_8c214ae0_7c:
    .long	_DAT_8c2df638
.LFUN_8c214ae0_80:
    .long	_DAT_8c2df644
.LFUN_8c214ae0_84:
    .long	_DAT_8c2df640
.LFUN_8c214ae0_88:
    .long	_DAT_8c2df644+8
.LFUN_8c214ae0_8c:
    .long	_DAT_8c2df644+12
.LFUN_8c214ae0_90:
    .long	_DAT_8c2df450
.LFUN_8c214ae0_94:
    .long	_DAT_8c2df550
    .balign 32
    .size FUN_8c214ae0,.-FUN_8c214ae0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c214800,"ax",@progbits
    .align 5
    .global FUN_8c214800
    .type FUN_8c214800,@function
FUN_8c214800:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r13
    mov	r6,r10
    mov	r7,r8
    stc	sr,r0
    and	#240,r0
    mov	r0,r11
    shlr2	r11
    shlr2	r11
    stc	sr,r0
    mov.w	.LFUN_8c214800_126,r1
    and	r1,r0
    or	#224,r0
    ldc	r0,sr
    tst	r10,r10
    bf	.LFUN_8c214800_44
    stc	sr,r1
    mov.w	.LFUN_8c214800_126,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    mov.w	.LFUN_8c214800_128,r0
    bra	.LFUN_8c214800_250
    nop
.LFUN_8c214800_44:
    mov	r5,r3
    mov.w	.LFUN_8c214800_12a,r12
    mov	#8,r9
    and	r8,r9
    shlr2	r9
    shlr	r9
    mov.l	.LFUN_8c214800_12c,r1
    mov	r9,r0
    shll2	r0
    mov.l	@(r0,r1),r4
    mov	#32,r1
    mul.l	r1,r4
    sts	macl,r2
    mov	r9,r1
    shll8	r1
    mov	r2,r0
    add	r1,r0
    mov.l	.LFUN_8c214800_130,r1
    mov.l	@(r0,r1),r0
    and	#3,r0
    tst	r0,r0
    bf	.LFUN_8c214800_10c
    mov	#31,r1
    and	r3,r1
    tst	r1,r1
    bt	.LFUN_8c214800_7e
    add	#31,r3
    mov	#-32,r1
    and	r1,r3
.LFUN_8c214800_7e:
    mov	#31,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c214800_8c
    add	#31,r10
    mov	#-32,r1
    and	r1,r10
.LFUN_8c214800_8c:
    mov.l	.LFUN_8c214800_134,r6
    mov	#32,r7
    mul.l	r7,r4
    sts	macl,r1
    mov	r9,r2
    shll8	r2
    mov	r1,r0
    add	r2,r0
    mov.l	.LFUN_8c214800_138,r5
    mov.l	@r5,r1
    mov.l	r1,@(r0,r6)
    sts	macl,r1
    mov	r1,r0
    add	r2,r0
    mov	r6,r1
    add	#4,r1
    mov.l	r3,@(r0,r1)
    sts	macl,r1
    mov	r1,r0
    add	r2,r0
    mov	r6,r1
    add	#12,r1
    mov.l	r13,@(r0,r1)
    sts	macl,r1
    mov	r1,r0
    add	r2,r0
    mov	r6,r1
    add	#20,r1
    mov.l	r10,@(r0,r1)
    sts	macl,r1
    mov	r1,r0
    add	r2,r0
    mov	r6,r3
    add	#24,r3
    mov.l	r8,@(r0,r3)
    mov	r1,r8
    add	r2,r8
    mov	r1,r0
    add	r2,r0
    mov.l	@(r0,r3),r0
    mov	#1,r1
    or	r0,r1
    mov	r3,r0
    mov.l	r1,@(r0,r8)
    sts	macl,r1
    add	r6,r1
    add	r1,r2
    mov.l	@(28,r14),r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c214800_12c,r2
    mov	r9,r3
    shll2	r3
    mov	r3,r0
    mov.l	@(r0,r2),r1
    mov	r1,r0
    add	#1,r0
    mov	#7,r1
    and	r0,r1
    mov	r3,r0
    mov.l	r1,@(r0,r2)
    mov.l	@r5,r1
    add	#1,r1
    mov.l	r1,@r5
    mov	#0,r12
.LFUN_8c214800_10c:
    mov.w	.LFUN_8c214800_12a,r1
    cmp/eq	r1,r12
    bf	.LFUN_8c214800_140
    stc	sr,r1
    mov.w	.LFUN_8c214800_126,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    bra	.LFUN_8c214800_24e
    nop
.LFUN_8c214800_126:
    .short	0xff0f
.LFUN_8c214800_128:
    .short	0x0103
.LFUN_8c214800_12a:
    .short	0x0100
.LFUN_8c214800_12c:
    .long	_DAT_8c2df638
.LFUN_8c214800_130:
    .long	_DAT_8c2df450
.LFUN_8c214800_134:
    .long	_DAT_8c2df438
.LFUN_8c214800_138:
    .long	_DAT_8c2df640
    nop
    nop
.LFUN_8c214800_140:
    mov.l	.LFUN_8c214800_26c,r8
    mov.l	.LFUN_8c214800_270,r1
    mov.l	@r1,r1
    mov	#32,r6
    mul.l	r6,r1
    sts	macl,r2
    mov.l	.LFUN_8c214800_274,r1
    mov.l	@r1,r1
    shll8	r1
    mov	r2,r0
    add	r1,r0
    mov	r8,r5
    add	#24,r5
    mov.l	@(r0,r5),r0
    and	#3,r0
    tst	r0,r0
    bf	.LFUN_8c214800_23e
    mul.l	r6,r4
    sts	macl,r1
    mov	r9,r7
    shll8	r7
    mov	r1,r0
    add	r7,r0
    mov.l	@(r0,r5),r0
    and	#3,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c214800_23e
    mov	r1,r3
    add	r7,r3
    mov	r1,r0
    add	r7,r0
    mov.l	@(r0,r5),r2
    mov	#-4,r1
    mov	r2,r0
    and	r1,r0
    mov	#2,r1
    or	r0,r1
    mov	r5,r0
    mov.l	r1,@(r0,r3)
    mov.l	.LFUN_8c214800_278,r2
    sts	macl,r1
    mov	r1,r0
    add	r7,r0
    mov	r8,r1
    add	#4,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c214800_27c,r3
    sts	macl,r1
    mov	r1,r0
    add	r7,r0
    mov	r8,r1
    add	#12,r1
    mov.l	@(r0,r1),r1
    mov.l	.LFUN_8c214800_280,r2
    add	r2,r1
    add	r1,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c214800_284,r2
    mov	#-5,r1
    shld	r1,r10
    mov	r10,r1
    mov.l	r1,@r2
    mov.w	.LFUN_8c214800_264,r3
    sts	macl,r1
    mov	r1,r0
    add	r7,r0
    mov.l	@(r0,r5),r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c214800_1d2
    mov.w	.LFUN_8c214800_266,r1
    or	r1,r3
.LFUN_8c214800_1d2:
    mov	#32,r1
    mul.l	r1,r4
    sts	macl,r2
    mov	r9,r1
    shll8	r1
    mov	r2,r0
    add	r1,r0
    mov.l	.LFUN_8c214800_288,r1
    mov.l	@(r0,r1),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c214800_1ee
    mov.w	.LFUN_8c214800_268,r1
    or	r1,r3
.LFUN_8c214800_1ee:
    mov.l	.LFUN_8c214800_28c,r1
    mov.l	r3,@r1
    mov.l	.LFUN_8c214800_290,r6
    mov.l	.LFUN_8c214800_26c,r2
    mov	#32,r7
    mul.l	r7,r4
    sts	macl,r1
    mov	r9,r3
    shll8	r3
    mov	r1,r0
    add	r3,r0
    mov	r2,r1
    add	#12,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r6
    add	#4,r6
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    add	#20,r2
    mov.l	@(r0,r2),r1
    mov.l	r1,@r6
    mov.l	.LFUN_8c214800_294,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c214800_270,r1
    mov.l	r4,@r1
    mov.l	.LFUN_8c214800_274,r1
    mov.l	r9,@r1
    mov.l	.LFUN_8c214800_298,r2
    mov	r9,r3
    shll2	r3
    mov	r3,r0
    mov.l	@(r0,r2),r1
    mov	r1,r0
    add	#1,r0
    mov	#7,r1
    and	r0,r1
    mov	r3,r0
    mov.l	r1,@(r0,r2)
.LFUN_8c214800_23e:
    stc	sr,r1
    mov.w	.LFUN_8c214800_26a,r2
    and	r2,r1
    mov	r11,r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
.LFUN_8c214800_24e:
    mov	r12,r0
.LFUN_8c214800_250:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c214800_264:
    .short	0x0241
.LFUN_8c214800_266:
    .short	0x0080
.LFUN_8c214800_268:
    .short	0x1000
.LFUN_8c214800_26a:
    .short	0xff0f
.LFUN_8c214800_26c:
    .long	_DAT_8c2df438
.LFUN_8c214800_270:
    .long	_DAT_8c2df644+8
.LFUN_8c214800_274:
    .long	_DAT_8c2df644+12
.LFUN_8c214800_278:
    .long	0xffa00020
.LFUN_8c214800_27c:
    .long	0xffa00024
.LFUN_8c214800_280:
    .long	0xf0000000
.LFUN_8c214800_284:
    .long	0xffa00028
.LFUN_8c214800_288:
    .long	_DAT_8c2df450
.LFUN_8c214800_28c:
    .long	0xffa0002c
.LFUN_8c214800_290:
    .long	0xa05f6800
.LFUN_8c214800_294:
    .long	0xa05f6808
.LFUN_8c214800_298:
    .long	_DAT_8c2df644
    .balign 32
    .size FUN_8c214800,.-FUN_8c214800
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c214aa0,"ax",@progbits
    .align 5
    .global FUN_8c214aa0
    .type FUN_8c214aa0,@function
FUN_8c214aa0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c214aa0_144,r1
    mov.l	@r1,r6
    mov	#32,r7
    mul.l	r7,r6
    sts	macl,r3
    mov.l	.LFUN_8c214aa0_148,r1
    mov.l	@r1,r2
    shll8	r2
    mov	r3,r5
    add	r2,r5
    mov.l	.LFUN_8c214aa0_14c,r3
    sts	macl,r1
    mov	r1,r0
    add	r2,r0
    mov.l	@(r0,r3),r1
    mov	#-4,r2
    and	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r5)
    mov	#0,r2
    mov	#0,r4
    mov.l	.LFUN_8c214aa0_150,r10
    mov	#32,r5
    mov	r0,r8
    mov.l	.LFUN_8c214aa0_154,r13
    mov.l	.LFUN_8c214aa0_158,r11
    mov.l	.LFUN_8c214aa0_15c,r12
    mov	#1,r9
.LFUN_8c214aa0_48:
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r10),r7
    mul.l	r5,r7
    sts	macl,r1
    mov	r4,r3
    shll8	r3
    mov	r1,r0
    add	r3,r0
    mov.l	@(r0,r8),r0
    and	#3,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c214aa0_120
    mov	r1,r6
    add	r3,r6
    mov	r1,r0
    add	r3,r0
    mov.l	@(r0,r8),r2
    mov	#-4,r1
    mov	r2,r0
    and	r1,r0
    mov	#2,r1
    or	r0,r1
    mov	r8,r0
    mov.l	r1,@(r0,r6)
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    mov.l	.LFUN_8c214aa0_160,r1
    add	#4,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r13
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    mov.l	@(r0,r11),r1
    mov.l	.LFUN_8c214aa0_164,r2
    add	r2,r1
    add	r1,r1
    mov.l	.LFUN_8c214aa0_168,r2
    mov.l	r1,@r2
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    mov.l	@(r0,r12),r1
    mov	#-5,r0
    shld	r0,r1
    add	#4,r2
    mov.l	r1,@r2
    mov.w	.LFUN_8c214aa0_13c,r6
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    mov.l	@(r0,r8),r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c214aa0_be
    mov.w	.LFUN_8c214aa0_13e,r3
    or	r3,r6
.LFUN_8c214aa0_be:
    mul.l	r5,r7
    sts	macl,r2
    mov	r4,r1
    shll8	r1
    mov	r2,r0
    add	r1,r0
    mov.l	@(r0,r8),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c214aa0_d6
    mov.w	.LFUN_8c214aa0_140,r1
    or	r1,r6
.LFUN_8c214aa0_d6:
    mov.l	.LFUN_8c214aa0_16c,r1
    mov.l	r6,@r1
    mul.l	r5,r7
    sts	macl,r1
    mov	r4,r2
    shll8	r2
    mov	r1,r0
    add	r2,r0
    mov.l	@(r0,r11),r1
    mov.l	.LFUN_8c214aa0_170,r0
    mov.l	r1,@r0
    sts	macl,r1
    mov	r1,r0
    add	r2,r0
    mov.l	@(r0,r12),r1
    mov.l	.LFUN_8c214aa0_174,r2
    mov.l	r1,@r2
    mov.l	.LFUN_8c214aa0_178,r1
    mov.l	r9,@r1
    mov.l	.LFUN_8c214aa0_144,r1
    mov.l	r7,@r1
    mov.l	.LFUN_8c214aa0_148,r1
    mov.l	r4,@r1
    mov	r4,r2
    shll2	r2
    mov	r2,r0
    mov.l	@(r0,r10),r1
    mov	r1,r0
    add	#1,r0
    mov	#7,r1
    and	r0,r1
    mov	r2,r0
    mov.l	r1,@(r0,r10)
    mov	r9,r2
    bra	.LFUN_8c214aa0_126
    nop
    nop
.LFUN_8c214aa0_120:
    add	#1,r4
    cmp/hi	r9,r4
    bf	.LFUN_8c214aa0_48
.LFUN_8c214aa0_126:
    mov	r2,r0
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c214aa0_13c:
    .short	0x0241
.LFUN_8c214aa0_13e:
    .short	0x0080
.LFUN_8c214aa0_140:
    .short	0x1000
    nop
.LFUN_8c214aa0_144:
    .long	_DAT_8c2df644+8
.LFUN_8c214aa0_148:
    .long	_DAT_8c2df644+12
.LFUN_8c214aa0_14c:
    .long	_DAT_8c2df450
.LFUN_8c214aa0_150:
    .long	_DAT_8c2df644
.LFUN_8c214aa0_154:
    .long	0xffa00020
.LFUN_8c214aa0_158:
    .long	_DAT_8c2df444
.LFUN_8c214aa0_15c:
    .long	_DAT_8c2df44c
.LFUN_8c214aa0_160:
    .long	_DAT_8c2df438
.LFUN_8c214aa0_164:
    .long	0xf0000000
.LFUN_8c214aa0_168:
    .long	0xffa00024
.LFUN_8c214aa0_16c:
    .long	0xffa0002c
.LFUN_8c214aa0_170:
    .long	0xa05f6800
.LFUN_8c214aa0_174:
    .long	0xa05f6804
.LFUN_8c214aa0_178:
    .long	0xa05f6808
    .balign 32
    .size FUN_8c214aa0,.-FUN_8c214aa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c214fa0,"ax",@progbits
    .align 5
    .global FUN_8c214fa0
    .type FUN_8c214fa0,@function
FUN_8c214fa0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r7
    mov.l	.LFUN_8c214fa0_5c,r9
    mov	#32,r6
    mov.l	.LFUN_8c214fa0_60,r8
    mov	#7,r5
    mov	#1,r10
.LFUN_8c214fa0_16:
    mov	#0,r2
    mov	r7,r3
    shll8	r3
.LFUN_8c214fa0_1c:
    mul.l	r6,r2
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    mov.l	@(r0,r9),r1
    cmp/eq	r4,r1
    bf	.LFUN_8c214fa0_3e
    sts	macl,r1
    mov	r1,r0
    add	r3,r0
    mov.l	@(r0,r8),r0
    and	#3,r0
    tst	r0,r0
    bt	.LFUN_8c214fa0_3e
    mov	#0,r0
    bra	.LFUN_8c214fa0_4c
    nop
.LFUN_8c214fa0_3e:
    add	#1,r2
    cmp/hi	r5,r2
    bf	.LFUN_8c214fa0_1c
    add	#1,r7
    cmp/hi	r10,r7
    bf	.LFUN_8c214fa0_16
    mov	#1,r0
.LFUN_8c214fa0_4c:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c214fa0_5c:
    .long	_DAT_8c2df438
.LFUN_8c214fa0_60:
    .long	_DAT_8c2df450
    .balign 32
    .size FUN_8c214fa0,.-FUN_8c214fa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c215140,"ax",@progbits
    .align 5
    .global FUN_8c215140
    .type FUN_8c215140,@function
FUN_8c215140:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c215140_30,r8
    mov	#8,r4
    mov	#3,r5
    jsr	@r8
    nop
    mov	#0,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	#8,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c215140_30:
    .long	FUN_8c217520
    .balign 32
    .size FUN_8c215140,.-FUN_8c215140
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2151a0,"ax",@progbits
    .align 5
    .global FUN_8c2151a0
    .type FUN_8c2151a0,@function
FUN_8c2151a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	.LFUN_8c2151a0_7c,r11
    mov.l	.LFUN_8c2151a0_80,r10
    mov.l	.LFUN_8c2151a0_84,r2
    mov	#0,r1
    mov.l	r1,@(28,r2)
    mov.l	.LFUN_8c2151a0_88,r8
    mov	#0,r4
    jsr	@r8
    nop
    mov	r0,r9
    mov	#4,r4
    jsr	@r8
    nop
    mov	#5,r2
    mov.l	r2,@(4,r10)
    mov.l	.LFUN_8c2151a0_8c,r1
    cmp/eq	r1,r9
    bt	.LFUN_8c2151a0_3c
    mov.l	r2,@(4,r10)
    bra	.LFUN_8c2151a0_60
    nop
.LFUN_8c2151a0_3c:
    cmp/eq	#1,r0
    bf	.LFUN_8c2151a0_4a
    mov.l	.LFUN_8c2151a0_80,r2
    mov	#5,r1
    mov.l	r1,@(4,r2)
    bra	.LFUN_8c2151a0_60
    nop
.LFUN_8c2151a0_4a:
    mov	#16,r1
    cmp/hi	r1,r0
    bf	.LFUN_8c2151a0_60
    mov.l	.LFUN_8c2151a0_80,r2
    mov	#6,r1
    mov.l	r1,@(4,r2)
    mov.w	.LFUN_8c2151a0_78,r1
    add	r1,r2
    mov.l	.LFUN_8c2151a0_90,r1
    mov.l	r1,@(28,r2)
    mov.l	.LFUN_8c2151a0_94,r11
.LFUN_8c2151a0_60:
    mov.l	.LFUN_8c2151a0_98,r1
    mov.l	@r1,r2
    mov	#9,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c2151a0_6e
    bra	.LFUN_8c2151a0_180
    nop
.LFUN_8c2151a0_6e:
    mova	.LFUN_8c2151a0_9c,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
.LFUN_8c2151a0_78:
    .short	0x02fc
    nop
.LFUN_8c2151a0_7c:
    .long	0x0dd18957
.LFUN_8c2151a0_80:
    .long	_kmiDeviceExtension
.LFUN_8c2151a0_84:
    .long	_DAT_8c316d8c
.LFUN_8c2151a0_88:
    .long	FUN_8c217900
.LFUN_8c2151a0_8c:
    .long	0x17fd11db
.LFUN_8c2151a0_90:
    .long	0x00800408
.LFUN_8c2151a0_94:
    .long	0x15d1c951
.LFUN_8c2151a0_98:
    .long	0xa05f689c
.LFUN_8c2151a0_9c:
    .long	0x00680048
    .long	0x01080088
    .long	0x00a800a8
    .long	0x010800a8
    .long	0x00e800c8
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0xe100d2a0
    .long	0x0009a00e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0xe101d298
.LFUN_8c2151a0_e4:
    mov.l	r1,@(8,r2)
    mov	#0,r10
    bra	.LFUN_8c2151a0_188
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c2151a0_344,r2
    mov	#3,r1
    bra	.LFUN_8c2151a0_184
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c2151a0_344,r2
    mov	#127,r1
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_8c2151a0_348,r10
    bra	.LFUN_8c2151a0_188
    nop
    nop
.LFUN_8c2151a0_12e:
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	.LFUN_8c2151a0_344,r2
    mov	#31,r1
    bra	.LFUN_8c2151a0_184
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2151a0_15c:
    nop
    nop
    mov.l	.LFUN_8c2151a0_344,r2
    mov	#15,r1
    bra	.LFUN_8c2151a0_184
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2151a0_180:
    mov.l	.LFUN_8c2151a0_344,r2
    mov.w	.LFUN_8c2151a0_324,r1
.LFUN_8c2151a0_184:
    mov.l	r1,@(8,r2)
    mov.w	.LFUN_8c2151a0_326,r10
.LFUN_8c2151a0_188:
    mov.l	.LFUN_8c2151a0_34c,r8
    mov.w	.LFUN_8c2151a0_328,r4
    mov	r11,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_32a,r4
    mov	#32,r5
    jsr	@r8
    nop
    mov	#8,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_32c,r4
    mov	#3,r5
    jsr	@r8
    nop
    mov	#72,r4
    mov	#9,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_344,r1
    mov.l	@(32,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2151a0_1e0
    mov.l	.LFUN_8c2151a0_350,r5
    mov.l	.LFUN_8c2151a0_354,r1
    mov	#68,r4
    jsr	@r1
    nop
    bra	.LFUN_8c2151a0_1ea
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2151a0_1e0:
    mov.l	.LFUN_8c2151a0_354,r1
    mov	#68,r4
    mov	#0,r5
    jsr	@r1
    nop
.LFUN_8c2151a0_1ea:
    mov.l	.LFUN_8c2151a0_34c,r8
    mov	#92,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_358,r5
    mov	#104,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_35c,r5
    mov	#108,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_344,r9
    mov.l	@(4,r9),r0
    cmp/eq	#6,r0
    bf	.LFUN_8c2151a0_240
    mov.l	.LFUN_8c2151a0_360,r5
    mov.w	.LFUN_8c2151a0_32e,r4
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_330,r0
    mov.l	@(r0,r9),r5
    mov.w	.LFUN_8c2151a0_332,r4
    jsr	@r8
    nop
    bra	.LFUN_8c2151a0_24a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2151a0_240:
    mov.l	.LFUN_8c2151a0_364,r5
    mov.l	.LFUN_8c2151a0_34c,r1
    mov.w	.LFUN_8c2151a0_32e,r4
    jsr	@r1
    nop
.LFUN_8c2151a0_24a:
    mov.w	.LFUN_8c2151a0_32a,r5
    mov.l	.LFUN_8c2151a0_34c,r8
    mov	#76,r4
    jsr	@r8
    nop
    mov	#116,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_368,r5
    mov	#120,r4
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_334,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	#48,r4
    mov	r10,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_36c,r9
    mov.w	.LFUN_8c2151a0_336,r4
    mov	r9,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_338,r4
    mov	r9,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_33a,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_33c,r4
    mov	#-1,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151a0_33e,r4
    mov	#7,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_370,r5
    mov.w	.LFUN_8c2151a0_340,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_374,r5
    mov.w	.LFUN_8c2151a0_342,r4
    jsr	@r8
    nop
    mov	#116,r4
    mov	#1,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151a0_344,r1
    mov.l	@(4,r1),r0
    cmp/eq	#6,r0
    bt	.LFUN_8c2151a0_2c2
.LFUN_8c2151a0_2be:
    bra	.LFUN_8c2151a0_2be
    nop
.LFUN_8c2151a0_2c2:
    mov.l	.LFUN_8c2151a0_344,r1
    mov.l	@(4,r1),r0
    cmp/eq	#6,r0
    bf	.LFUN_8c2151a0_2e0
    mov.l	.LFUN_8c2151a0_378,r5
    mov.l	.LFUN_8c2151a0_34c,r1
    mov	#124,r4
    jsr	@r1
    nop
    bra	.LFUN_8c2151a0_2ea
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2151a0_2e0:
    mov.l	.LFUN_8c2151a0_37c,r5
    mov.l	.LFUN_8c2151a0_34c,r1
    mov	#124,r4
    jsr	@r1
    nop
.LFUN_8c2151a0_2ea:
    mov	#0,r1
    mov.l	r1,@r14
    mov	#0,r8
    mov.l	.LFUN_8c2151a0_380,r12
    mov	r14,r9
    mov.l	.LFUN_8c2151a0_384,r11
    mov.l	.LFUN_8c2151a0_388,r10
.LFUN_8c2151a0_2f8:
    mov	r8,r4
    shll2	r4
    add	r12,r4
    mov	r9,r5
    mov	#4,r6
    jsr	@r11
    nop
    add	#1,r8
    cmp/gt	r10,r8
    bf	.LFUN_8c2151a0_2f8
    mov	#1,r0
    add	#4,r14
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
.LFUN_8c2151a0_324:
    .short	0x008f
.LFUN_8c2151a0_326:
    .short	0x0101
.LFUN_8c2151a0_328:
    .short	0x00a8
.LFUN_8c2151a0_32a:
    .short	0x00a0
.LFUN_8c2151a0_32c:
    .short	0x00e4
.LFUN_8c2151a0_32e:
    .short	0x0110
.LFUN_8c2151a0_330:
    .short	0x0318
.LFUN_8c2151a0_332:
    .short	0x0098
.LFUN_8c2151a0_334:
    .short	0x0084
.LFUN_8c2151a0_336:
    .short	0x00b0
.LFUN_8c2151a0_338:
    .short	0x00b4
.LFUN_8c2151a0_33a:
    .short	0x00c0
.LFUN_8c2151a0_33c:
    .short	0x00bc
.LFUN_8c2151a0_33e:
    .short	0x0080
.LFUN_8c2151a0_340:
    .short	0x0088
.LFUN_8c2151a0_342:
    .short	0x008c
.LFUN_8c2151a0_344:
    .long	_kmiDeviceExtension
.LFUN_8c2151a0_348:
    .long	0x00010101
.LFUN_8c2151a0_34c:
    .long	FUN_8c217520
.LFUN_8c2151a0_350:
    .long	0x00800000
.LFUN_8c2151a0_354:
    .long	FUN_8c211480
.LFUN_8c2151a0_358:
    .long	0x02800000
.LFUN_8c2151a0_35c:
    .long	0x01e00000
.LFUN_8c2151a0_360:
    .long	0x00093f39
.LFUN_8c2151a0_364:
    .long	0x00092039
.LFUN_8c2151a0_368:
    .long	0x3f800000
.LFUN_8c2151a0_36c:
    .long	0x007f7f7f
.LFUN_8c2151a0_370:
    .long	0x3727c5a0
.LFUN_8c2151a0_374:
    .long	0x01203000
.LFUN_8c2151a0_378:
    .long	0x0027df77
.LFUN_8c2151a0_37c:
    .long	0x0007df77
.LFUN_8c2151a0_380:
    .long	0xa5000000
.LFUN_8c2151a0_384:
    .long	_kmiMemCopy4
.LFUN_8c2151a0_388:
    .long	0x001fffff
    .balign 32
    .size FUN_8c2151a0,.-FUN_8c2151a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c215260,"ax",@progbits
    .align 5
    .global FUN_8c215260
    .type FUN_8c215260,@function
FUN_8c215260:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32, 0
    .size FUN_8c215260,.-FUN_8c215260
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c219ee0,"ax",@progbits
    .align 5
    .global FUN_8c219ee0
    .type FUN_8c219ee0,@function
FUN_8c219ee0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32, 0
    .size FUN_8c219ee0,.-FUN_8c219ee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c215600,"ax",@progbits
    .align 5
    .global FUN_8c215600
    .type FUN_8c215600,@function
FUN_8c215600:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c215600_154,r6
    mov	r14,r3
    add	#68,r3
    mov.l	@(24,r3),r2
    mov.w	.LFUN_8c215600_14c,r7
    and	r7,r2
    mov.l	@(20,r3),r1
    and	r7,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(60,r6)
    mov.l	.LFUN_8c215600_158,r5
    mov.l	@(32,r3),r2
    and	r7,r2
    mov.l	@(28,r3),r1
    and	r7,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(0,r5)
    mov.l	@(8,r3),r0
    and	#15,r0
    mov.l	@(12,r3),r1
    shll2	r1
    add	r1,r1
    extu.b	r1,r1
    add	r1,r1
    or	r0,r1
    mov.l	@(16,r3),r0
    and	#15,r0
    shll8	r0
    add	r0,r0
    or	r0,r1
    mov.l	r1,@(4,r5)
    mov.l	.LFUN_8c215600_15c,r7
    mov.l	@(4,r14),r3
    mov.l	r3,@(4,r7)
    mov.l	@(8,r14),r6
    mov.l	r6,@(8,r7)
    mov.l	@(24,r7),r1
    cmp/pl	r1
    bf	.LFUN_8c215600_78
    mov.w	.LFUN_8c215600_14e,r2
    and	r2,r3
    mov.l	@(24,r7),r1
    sub	r1,r6
    mov	r6,r1
    and	r2,r1
    shll8	r1
    shll2	r1
    or	r1,r3
    mov.l	@(12,r14),r1
    and	r2,r1
    mov	#20,r2
    shld	r2,r1
    or	r1,r3
    mov.l	r3,@(8,r5)
    bra	.LFUN_8c215600_96
    nop
.LFUN_8c215600_78:
    mov.l	.LFUN_8c215600_158,r7
    mov.l	@(4,r14),r2
    mov.w	.LFUN_8c215600_14e,r3
    and	r3,r2
    mov.l	@(8,r14),r1
    and	r3,r1
    shll8	r1
    shll2	r1
    or	r1,r2
    mov.l	@(12,r14),r1
    and	r3,r1
    mov	#20,r3
    shld	r3,r1
    or	r1,r2
    mov.l	r2,@(8,r7)
.LFUN_8c215600_96:
    mov.l	.LFUN_8c215600_160,r3
    mov.l	@(24,r14),r2
    extu.b	r2,r2
    mov.l	@(28,r14),r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r2
    mov.l	r2,@(4,r3)
    mov.l	@(20,r14),r1
    extu.w	r1,r1
    mov.l	@(16,r14),r0
    and	#1,r0
    mov	r0,r2
    shll16	r2
    or	r2,r1
    mov.l	@(32,r14),r0
    and	#1,r0
    mov	r0,r2
    shll16	r2
    shll2	r2
    or	r2,r1
    mov.l	r1,@(8,r3)
    mov.l	.LFUN_8c215600_158,r7
    mov	r14,r3
    add	#68,r3
    mov.l	@(4,r3),r1
    mov.w	.LFUN_8c215600_150,r2
    and	r2,r1
    mov.l	r1,@(12,r7)
    mov.l	@(52,r14),r0
    mov	#7,r2
    and	r0,r2
    mov.l	@(48,r14),r0
    and	#1,r0
    mov	r0,r1
    shll2	r1
    add	r1,r1
    or	r1,r2
    mov.l	@(56,r14),r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r2
    mov.l	@(60,r14),r1
    extu.b	r1,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(20,r7)
    mov.l	@(36,r14),r0
    mov	#1,r2
    and	r0,r2
    mov.l	@(44,r14),r0
    and	#1,r0
    mov	r0,r1
    add	r1,r1
    or	r1,r2
    mov	#64,r0
    mov.l	@(r0,r14),r0
    and	#3,r0
    mov	r0,r1
    shll2	r1
    or	r1,r2
    mov.l	@(0,r3),r0
    and	#7,r0
    shll2	r0
    shll2	r0
    or	r0,r2
    mov.l	@(48,r3),r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r2
    mov.l	@(40,r3),r0
    and	#31,r0
    shll16	r0
    or	r0,r2
    mov.l	@(36,r3),r0
    and	#1,r0
    mov	#22,r1
    shld	r1,r0
    mov	r0,r1
    or	r1,r2
    mov.l	@(44,r3),r0
    and	#1,r0
    mov	#23,r1
    shld	r1,r0
    mov	r0,r1
    or	r1,r2
    mov.l	r2,@(16,r7)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c215600_14c:
    .short	0x07ff
.LFUN_8c215600_14e:
    .short	0x03ff
.LFUN_8c215600_150:
    .short	0x01ff
    nop
.LFUN_8c215600_154:
    .long	_DAT_8c316d0c
.LFUN_8c215600_158:
    .long	_DAT_8c316d4c
.LFUN_8c215600_15c:
    .long	_DAT_8c316ad0
.LFUN_8c215600_160:
    .long	_DAT_8c316d8c
    .balign 32
    .size FUN_8c215600,.-FUN_8c215600
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c215780,"ax",@progbits
    .align 5
    .global FUN_8c215780
    .type FUN_8c215780,@function
FUN_8c215780:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-92,r15
    add	#-88,r15
    mov	r15,r14
    mov	r7,r8
    mov.w	.LFUN_8c215780_16a,r0
    mov.l	@(r0,r14),r11
    mov	r14,r3
    add	#116,r3
    mov	#16,r1
    mov.l	r1,@r3
    mov.l	r1,@(4,r3)
    mov.l	r1,@(8,r3)
    mov.l	r1,@(12,r3)
    mov	#24,r1
    mov.l	r1,@(16,r3)
    mov	#32,r1
    mov.l	r1,@(20,r3)
    add	#-72,r0
    mov	r14,r2
    add	r0,r2
    mov.w	.LFUN_8c215780_16c,r1
    mov.l	r1,@(r0,r14)
    add	#-31,r1
    mov.l	r1,@(4,r2)
    add	#-29,r1
    mov.l	r1,@(8,r2)
    add	#-27,r1
    mov.l	r1,@(12,r2)
    add	#-26,r1
    mov.l	r1,@(16,r2)
    add	#20,r0
    mov	r14,r2
    add	r0,r2
    mov.w	.LFUN_8c215780_16e,r1
    mov.l	r1,@(r0,r14)
    add	#-61,r1
    mov.l	r1,@(4,r2)
    add	#-59,r1
    mov.l	r1,@(8,r2)
    add	#-54,r1
    mov.l	r1,@(12,r2)
    add	#-52,r1
    mov.l	r1,@(16,r2)
    mov	r6,r0
    shll2	r0
    mov.l	@(r0,r3),r7
    mov.l	.LFUN_8c215780_174,r1
    mov	r1,r2
    add	#64,r2
    mov.l	r4,@(12,r2)
    mov.l	r5,@(16,r2)
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215780_8a
    mov.l	@(36,r1),r0
    and	#44,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c215780_8a
    mov.l	@(16,r2),r1
    shlr	r1
    mov.l	r1,@(16,r2)
.LFUN_8c215780_8a:
    tst	r11,r11
    mov	#1,r12
    bt	.LFUN_8c215780_9c
    mov.l	.LFUN_8c215780_174,r1
    mov.l	@(36,r1),r0
    and	#32,r0
    tst	r0,r0
    bf	.LFUN_8c215780_9c
    mov	#2,r12
.LFUN_8c215780_9c:
    mov	#1,r3
    mov.l	r3,@(32,r14)
    mov	#0,r1
    mov.l	r1,@(56,r14)
    mov.l	r1,@(52,r14)
    mov	r14,r2
    add	#64,r2
    mov.l	r1,@(0,r2)
    mov.l	r1,@(48,r2)
    mov.l	r1,@(40,r2)
    mov.l	r1,@(36,r2)
    mov.l	.LFUN_8c215780_174,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c215780_c6
    mov.l	r3,@(44,r2)
    mov	r3,r9
    mov	#0,r10
    bra	.LFUN_8c215780_e0
    nop
.LFUN_8c215780_c6:
    mov	r14,r2
    add	#64,r2
    mov	#0,r1
    mov.l	r1,@(44,r2)
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c215780_dc
    mov	#2,r9
    mov	#0,r10
    bra	.LFUN_8c215780_e0
    nop
.LFUN_8c215780_dc:
    mov	#1,r10
    mov	r10,r9
.LFUN_8c215780_e0:
    mov	r7,r0
    cmp/eq	#24,r0
    bt	.LFUN_8c215780_160
    mov	#24,r1
    cmp/gt	r1,r7
    bt	.LFUN_8c215780_100
    cmp/eq	#16,r0
    bt	.LFUN_8c215780_120
    bra	.LFUN_8c215780_18c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_100:
    mov	r7,r0
    cmp/eq	#32,r0
    bt	.LFUN_8c215780_180
    bra	.LFUN_8c215780_18c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_120:
    mov	r6,r0
    cmp/eq	#3,r0
    bf	.LFUN_8c215780_12e
    mov.l	r6,@(48,r14)
    mov	#0,r1
    bra	.LFUN_8c215780_142
    nop
.LFUN_8c215780_12e:
    tst	r6,r6
    bt	.LFUN_8c215780_13e
    mov	r6,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c215780_13e
    mov	#0,r1
    bra	.LFUN_8c215780_140
    nop
.LFUN_8c215780_13e:
    mov	#1,r1
.LFUN_8c215780_140:
    mov.l	r1,@(48,r14)
.LFUN_8c215780_142:
    mov.l	r1,@(60,r14)
    mov.w	.LFUN_8c215780_170,r0
    mov.l	@(r0,r14),r1
    bra	.LFUN_8c215780_18a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_160:
    mov	#4,r1
    mov.l	r1,@(48,r14)
    mov	#2,r1
    bra	.LFUN_8c215780_186
    nop
.LFUN_8c215780_16a:
    .short	0x00d4
.LFUN_8c215780_16c:
    .short	0x03de
.LFUN_8c215780_16e:
    .short	0x07bd
.LFUN_8c215780_170:
    .short	0x00d0
    nop
.LFUN_8c215780_174:
    .long	_kmiDeviceExtension
    nop
    nop
    nop
    nop
.LFUN_8c215780_180:
    mov	#6,r1
    mov.l	r1,@(48,r14)
    mov	#3,r1
.LFUN_8c215780_186:
    mov.l	r1,@(60,r14)
    mov	#0,r1
.LFUN_8c215780_18a:
    mov.l	r1,@(44,r14)
.LFUN_8c215780_18c:
    mov	#0,r1
    mov.l	r1,@(40,r14)
    mov.l	r8,@(36,r14)
    mov.l	r1,@(28,r14)
    mov	r14,r3
    add	#64,r3
    mul.l	r7,r4
    sts	macl,r2
    cmp/pz	r2
    bt	.LFUN_8c215780_1a2
    add	#63,r2
.LFUN_8c215780_1a2:
    mov	#-6,r1
    shad	r1,r2
    mov	r2,r1
    mov.l	r1,@(4,r3)
    mul.l	r7,r4
    sts	macl,r2
    cmp/pz	r2
    bt	.LFUN_8c215780_1b4
    add	#31,r2
.LFUN_8c215780_1b4:
    mov	#-5,r1
    shad	r1,r2
    mov	r2,r1
    add	#-1,r1
    mov.l	r1,@r14
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c215780_220
    mov.l	.LFUN_8c215780_388,r1
    mov.l	@(36,r1),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c215780_280
    mov	r5,r1
    shll	r1
    subc	r1,r1
    mov	r5,r2
    sub	r1,r2
    mov	r2,r1
    shar	r1
    mov.l	r1,@(4,r14)
    mul.l	r7,r4
    sts	macl,r2
    cmp/pz	r2
    bt	.LFUN_8c215780_1e8
    add	#31,r2
.LFUN_8c215780_1e8:
    mov	#-5,r1
    shad	r1,r2
    mov	r2,r1
    add	#1,r1
    mov.l	r1,@(8,r14)
    mov.l	.LFUN_8c215780_38c,r2
    mov	#0,r1
    mov.l	r1,@(32,r2)
    mov	r7,r3
    cmp/pz	r7
    bt	.LFUN_8c215780_200
    add	#7,r3
.LFUN_8c215780_200:
    mov	#-3,r1
    shad	r1,r3
    mov	r3,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	r1,@(36,r2)
    bra	.LFUN_8c215780_2a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_220:
    mov.l	.LFUN_8c215780_388,r2
    mov.l	@(36,r2),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c215780_234
    mov.l	r5,@(4,r14)
    mov.w	.LFUN_8c215780_380,r1
    add	r1,r2
    bra	.LFUN_8c215780_284
    nop
.LFUN_8c215780_234:
    mov.l	.LFUN_8c215780_388,r2
    mov.l	@(36,r2),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c215780_280
    mov	r5,r1
    shll	r1
    subc	r1,r1
    mov	r5,r3
    sub	r1,r3
    mov	r3,r1
    shar	r1
    mov.l	r1,@(4,r14)
    mov.w	.LFUN_8c215780_380,r1
    add	r1,r2
    mov	#0,r1
    mov.l	r1,@(32,r2)
    mov	r7,r3
    cmp/pz	r7
    bt	.LFUN_8c215780_25e
    add	#7,r3
.LFUN_8c215780_25e:
    mov	#-3,r1
    shad	r1,r3
    mov	r3,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	r1,@(36,r2)
    mul.l	r7,r4
    sts	macl,r2
    cmp/pz	r2
    bt	.LFUN_8c215780_274
    add	#31,r2
.LFUN_8c215780_274:
    mov	#-5,r1
    shad	r1,r2
    mov	r2,r1
    add	#1,r1
    bra	.LFUN_8c215780_29e
    nop
.LFUN_8c215780_280:
    mov.l	r5,@(4,r14)
    mov.l	.LFUN_8c215780_38c,r2
.LFUN_8c215780_284:
    mov	#0,r1
    mov.l	r1,@(32,r2)
    mov	r7,r3
    cmp/pz	r7
    bt	.LFUN_8c215780_290
    add	#7,r3
.LFUN_8c215780_290:
    mov	#-3,r1
    shad	r1,r3
    mov	r3,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	r1,@(36,r2)
    mov	#1,r1
.LFUN_8c215780_29e:
    mov.l	r1,@(8,r14)
.LFUN_8c215780_2a0:
    mov.l	@(4,r14),r1
    mov	r1,r3
    add	#-1,r3
    mov.l	r3,@(4,r14)
    tst	r11,r11
    bf	.LFUN_8c215780_2b0
    bra	.LFUN_8c215780_3e0
    nop
.LFUN_8c215780_2b0:
    mov.l	.LFUN_8c215780_388,r2
    mov	r2,r1
    add	#64,r1
    mov.l	@(44,r1),r0
    or	#1,r0
    mov.l	r0,@(44,r1)
    mov	#1,r1
    mov.l	r1,@(12,r14)
    mov	#2,r6
    mov	r3,r1
    add	#-1,r1
    mov.l	r1,@(4,r14)
    mov.l	@(36,r2),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c215780_2d8
    mov.w	.LFUN_8c215780_382,r1
    mov.l	r1,@(16,r14)
    bra	.LFUN_8c215780_4aa
    nop
.LFUN_8c215780_2d8:
    mov.l	.LFUN_8c215780_388,r1
    mov.l	@(36,r1),r2
    mov	#-20,r1
    mov	r2,r0
    and	r1,r0
    cmp/eq	#40,r0
    bt	.LFUN_8c215780_348
    mov	#40,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c215780_320
    cmp/eq	#4,r0
    bt	.LFUN_8c215780_3a0
    mov	#4,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c215780_300
    tst	r0,r0
    bt	.LFUN_8c215780_3a0
    bra	.LFUN_8c215780_4aa
    nop
    nop
.LFUN_8c215780_300:
    cmp/eq	#32,r0
    bt	.LFUN_8c215780_3a0
    cmp/eq	#36,r0
    bt	.LFUN_8c215780_348
    bra	.LFUN_8c215780_4aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_320:
    cmp/eq	#96,r0
    bt	.LFUN_8c215780_3a0
    mov	#96,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c215780_340
    cmp/eq	#64,r0
    bt	.LFUN_8c215780_3a0
    cmp/eq	#68,r0
    bt	.LFUN_8c215780_3a0
.LFUN_8c215780_332:
    bra	.LFUN_8c215780_4aa
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_340:
    cmp/eq	#100,r0
    bt	.LFUN_8c215780_348
    cmp/eq	#104,r0
    bf	.LFUN_8c215780_332
.LFUN_8c215780_348:
    mov.l	.LFUN_8c215780_388,r3
    mov.l	@(36,r3),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c215780_364
    mov.w	.LFUN_8c215780_384,r1
    mov	r14,r2
    add	r1,r2
    mov.l	@(52,r3),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    bra	.LFUN_8c215780_366
    nop
.LFUN_8c215780_364:
    mov.w	.LFUN_8c215780_382,r1
.LFUN_8c215780_366:
    mov.l	r1,@(16,r14)
    mul.l	r7,r4
    sts	macl,r2
    cmp/pz	r2
    bt	.LFUN_8c215780_372
    add	#31,r2
.LFUN_8c215780_372:
    mov	#-5,r1
    shad	r1,r2
    mov	r2,r1
    add	#1,r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c215780_4aa
    nop
.LFUN_8c215780_380:
    .short	0x01fc
.LFUN_8c215780_382:
    .short	0x0401
.LFUN_8c215780_384:
    .short	0x008c
    nop
.LFUN_8c215780_388:
    .long	_kmiDeviceExtension
.LFUN_8c215780_38c:
    .long	_DAT_8c316c8c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_3a0:
    mov.l	.LFUN_8c215780_550,r3
    mov.l	.LFUN_8c215780_554,r2
    mov	#0,r1
    mov.l	r1,@(32,r2)
    mov.l	r1,@(36,r2)
    mov.l	@(36,r3),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c215780_3c4
    mov.w	.LFUN_8c215780_544,r1
    mov	r14,r2
    add	r1,r2
    mov.l	@(52,r3),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    bra	.LFUN_8c215780_3c6
    nop
.LFUN_8c215780_3c4:
    mov.w	.LFUN_8c215780_546,r1
.LFUN_8c215780_3c6:
    mov.l	r1,@(16,r14)
    mov	#1,r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c215780_4aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_3e0:
    mov	#0,r1
    mov.l	r1,@(12,r14)
    mov.l	.LFUN_8c215780_550,r3
    mov.l	@(36,r3),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215780_440
    mov.l	@(36,r3),r0
    and	#44,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c215780_440
    mov.l	@(36,r3),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c215780_410
    mov.w	.LFUN_8c215780_544,r1
    mov	r14,r2
    add	r1,r2
    mov.l	@(52,r3),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    bra	.LFUN_8c215780_412
    nop
.LFUN_8c215780_410:
    mov.w	.LFUN_8c215780_546,r1
.LFUN_8c215780_412:
    mov.l	r1,@(16,r14)
    mov.l	.LFUN_8c215780_554,r2
    mov	#0,r1
    mov.l	r1,@(32,r2)
    mov.l	r1,@(36,r2)
    mov	#1,r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c215780_49a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_440:
    mov.l	.LFUN_8c215780_550,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215780_4a4
    mov.l	.LFUN_8c215780_550,r3
    mov.l	@(36,r3),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c215780_480
    mov.l	@(36,r3),r0
    and	#66,r0
    cmp/eq	#66,r0
    bt	.LFUN_8c215780_48a
    mov.w	.LFUN_8c215780_548,r1
    bra	.LFUN_8c215780_498
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215780_480:
    mov.l	.LFUN_8c215780_550,r3
    mov.l	@(36,r3),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c215780_4a4
.LFUN_8c215780_48a:
    mov.w	.LFUN_8c215780_54a,r1
    mov	r14,r2
    add	r1,r2
    mov.l	@(52,r3),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
.LFUN_8c215780_498:
    mov.l	r1,@(16,r14)
.LFUN_8c215780_49a:
    mov.l	@(4,r14),r1
    add	#-1,r1
    mov.l	r1,@(4,r14)
    bra	.LFUN_8c215780_4a8
    nop
.LFUN_8c215780_4a4:
    mov.w	.LFUN_8c215780_54c,r1
    mov.l	r1,@(16,r14)
.LFUN_8c215780_4a8:
    mov	#1,r6
.LFUN_8c215780_4aa:
    mov	#64,r1
    mov.l	r1,@(20,r14)
    add	#64,r1
    mov.l	r1,@(24,r14)
    mov	r4,r2
    cmp/pz	r4
    bt	.LFUN_8c215780_4ba
    add	#31,r2
.LFUN_8c215780_4ba:
    mov	#-5,r1
    shad	r1,r2
    mov	r2,r1
    mul.l	r6,r1
    sts	macl,r2
    mov.l	.LFUN_8c215780_558,r1
    mov.l	r2,@(36,r1)
    mul.l	r12,r5
    sts	macl,r1
    mul.l	r9,r1
    sts	macl,r2
    cmp/pz	r2
    bt	.LFUN_8c215780_4d6
    add	#31,r2
.LFUN_8c215780_4d6:
    mov	#-5,r1
    shad	r1,r2
    mov	r2,r1
    add	r10,r1
    mov.l	.LFUN_8c215780_558,r2
    mov.l	r1,@(40,r2)
    mov	r2,r3
    mov.l	@(40,r3),r1
    mov	#15,r2
    cmp/hi	r2,r1
    bf	.LFUN_8c215780_4ee
    mov.l	r2,@(40,r3)
.LFUN_8c215780_4ee:
    mov	r14,r2
    add	#64,r2
    mov	#9,r1
    mov.l	r1,@(12,r2)
    mov	#6,r1
    mov.l	r1,@(8,r2)
    mov	r7,r0
    cmp/eq	#16,r0
    bf	.LFUN_8c215780_506
    mov	#8,r1
    bra	.LFUN_8c215780_50c
    nop
.LFUN_8c215780_506:
    mov	r14,r2
    add	#64,r2
    mov	#11,r1
.LFUN_8c215780_50c:
    mov.l	r1,@(16,r2)
    mov	r14,r3
    add	#64,r3
    mov	#0,r2
    mov.l	r2,@(24,r3)
    mov	r4,r1
    add	#-1,r1
    mov.l	r1,@(20,r3)
    mov.l	r2,@(32,r3)
    mov.l	.LFUN_8c215780_550,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215780_560
    mov.l	@(36,r1),r0
    and	#44,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c215780_560
    mov	r5,r1
    shll	r1
    subc	r1,r1
    sub	r1,r5
    mov	r5,r1
    shar	r1
    add	#-1,r1
    mov.l	r1,@(28,r3)
    bra	.LFUN_8c215780_56a
    nop
.LFUN_8c215780_544:
    .short	0x00a0
.LFUN_8c215780_546:
    .short	0x0800
.LFUN_8c215780_548:
    .short	0x0401
.LFUN_8c215780_54a:
    .short	0x008c
.LFUN_8c215780_54c:
    .short	0x0400
    nop
.LFUN_8c215780_550:
    .long	_kmiDeviceExtension
.LFUN_8c215780_554:
    .long	_DAT_8c316c8c
.LFUN_8c215780_558:
    .long	_DAT_8c316ecc
    nop
    nop
.LFUN_8c215780_560:
    mov	r14,r2
    add	#64,r2
    mov	r5,r1
    add	#-1,r1
    mov.l	r1,@(28,r2)
.LFUN_8c215780_56a:
    add	#-116,r15
    mov.l	.LFUN_8c215780_5a4,r7
    mov	r15,r4
    mov	r14,r5
    mov	#13,r6
    jsr	@r7
    nop
    mov.l	.LFUN_8c215780_5a8,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c215780_5ac,r3
    mov	r3,r2
    add	#64,r2
    mov	#0,r1
    mov.l	r1,@(0,r2)
    mov.l	r1,@(60,r3)
    mov	#0,r0
    add	#88,r14
    add	#92,r14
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
.LFUN_8c215780_5a4:
    .long	___movstr_i4_odd
.LFUN_8c215780_5a8:
    .long	FUN_8c215600
.LFUN_8c215780_5ac:
    .long	_kmiDeviceExtension
    .balign 32
    .size FUN_8c215780,.-FUN_8c215780
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c215d60,"ax",@progbits
    .align 5
    .global FUN_8c215d60
    .type FUN_8c215d60,@function
FUN_8c215d60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c215d60_1b0,r4
    mov	r4,r6
    add	#64,r6
    mov.w	.LFUN_8c215d60_1a0,r1
    mov	r14,r2
    add	r1,r2
    add	#20,r2
    mov.l	@(60,r2),r1
    mov.l	r1,@(28,r6)
    mov.l	@(52,r2),r1
    mov.l	r1,@(32,r6)
    mov.l	@(56,r2),r1
    mov.l	r1,@(36,r6)
    mov.w	.LFUN_8c215d60_1a2,r1
    mov	r4,r5
    add	r1,r5
    mov	r14,r7
    add	#84,r7
    mov.l	@(20,r7),r2
    add	r2,r2
    mov.l	@(16,r7),r1
    or	r1,r2
    mov.l	@(28,r7),r1
    shll2	r1
    or	r1,r2
    mov.l	@(40,r7),r1
    shll2	r1
    add	r1,r1
    or	r1,r2
    mov	#68,r0
    mov.l	@(r0,r14),r1
    shll2	r1
    shll2	r1
    or	r1,r2
    mov.l	@(32,r7),r1
    mov	#5,r3
    shld	r3,r1
    or	r1,r2
    mov.l	@(60,r14),r1
    mov	#6,r3
    shld	r3,r1
    or	r1,r2
    mov	#64,r0
    mov.l	@(r0,r14),r1
    mov	#7,r3
    shld	r3,r1
    or	r1,r2
    mov.l	@(8,r7),r1
    shll8	r1
    or	r1,r2
    mov.l	@(12,r7),r1
    shll8	r1
    add	r1,r1
    or	r1,r2
    mov.l	r2,@(40,r5)
    mov.l	@(24,r14),r2
    mov.w	.LFUN_8c215d60_1a4,r3
    and	r3,r2
    mov.l	@(20,r14),r1
    and	r3,r1
    shll16	r1
    or	r2,r1
    mov.l	r1,@(52,r5)
    shll16	r2
    mov.l	r2,@(44,r5)
    mov.l	@(28,r14),r2
    and	r3,r2
    mov.l	@(40,r14),r1
    and	r3,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(56,r5)
    mov.l	@(36,r14),r2
    and	r3,r2
    mov.l	@(32,r14),r1
    and	r3,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(60,r5)
    mov.l	@(52,r7),r2
    and	r3,r2
    mov.l	@(56,r7),r1
    and	r3,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(48,r5)
    mov.w	.LFUN_8c215d60_1a6,r1
    mov	r4,r5
    add	r1,r5
    mov.l	@(44,r14),r0
    mov	#127,r1
    and	r0,r1
    mov.l	@(48,r14),r0
    and	#15,r0
    shll8	r0
    mov	r1,r3
    or	r0,r3
    mov.l	@(52,r14),r1
    mov.w	.LFUN_8c215d60_1a8,r2
    and	r2,r1
    mov	#12,r2
    shld	r2,r1
    or	r1,r3
    mov.l	@(56,r14),r0
    and	#127,r0
    shll16	r0
    shlr2	r0
    shll8	r0
    or	r0,r3
    mov.l	r3,@(0,r5)
    mov	#64,r1
    add	r14,r1
    mov.l	@(8,r1),r0
    mov	#1,r2
    and	r0,r2
    mov.l	@(12,r1),r0
    and	#1,r0
    mov	r0,r1
    add	r1,r1
    or	r1,r2
    mov	#80,r0
    mov.l	@(r0,r14),r0
    and	#1,r0
    mov	r0,r1
    shll2	r1
    or	r1,r2
    mov.l	@(0,r7),r0
    and	#1,r0
    mov	r0,r1
    shll2	r1
    add	r1,r1
    or	r1,r2
    mov.l	@(4,r7),r0
    and	#15,r0
    mov	r0,r1
    shll2	r1
    shll2	r1
    or	r1,r2
    mov.l	@(44,r7),r0
    and	#1,r0
    mov	r0,r1
    shll8	r1
    or	r1,r2
    mov.l	@(48,r7),r0
    and	#63,r0
    shll16	r0
    or	r0,r2
    mov.l	r2,@(12,r5)
    mov.l	@(28,r6),r1
    mov.l	@(20,r6),r2
    add	r2,r1
    mov.l	r1,@(16,r5)
    mov.l	@(32,r6),r3
    mov.l	@(24,r6),r1
    add	r1,r3
    mov.l	@(36,r6),r1
    mov.l	@(24,r6),r2
    add	r2,r1
    shll16	r1
    or	r1,r3
    mov.l	r3,@(20,r5)
    mov.w	.LFUN_8c215d60_1aa,r0
    mov.l	@(r0,r4),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c215d60_17a
    mov.l	@(8,r4),r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c215d60_17a
    mov.l	.LFUN_8c215d60_1b4,r9
    mov.w	.LFUN_8c215d60_1a8,r8
.LFUN_8c215d60_162:
    mov.w	.LFUN_8c215d60_1ac,r4
    jsr	@r9
    nop
    tst	r8,r0
    bt	.LFUN_8c215d60_162
    mov.l	.LFUN_8c215d60_1b4,r9
    mov.w	.LFUN_8c215d60_1a8,r8
.LFUN_8c215d60_170:
    mov.w	.LFUN_8c215d60_1ac,r4
    jsr	@r9
    nop
    tst	r8,r0
    bf	.LFUN_8c215d60_170
.LFUN_8c215d60_17a:
    mov.l	.LFUN_8c215d60_1b0,r8
    mov.l	.LFUN_8c215d60_1b8,r1
    mov.l	@(12,r1),r0
    or	#8,r0
    mov.l	.LFUN_8c215d60_1bc,r9
    mov.w	.LFUN_8c215d60_1ae,r4
    mov	r0,r5
    jsr	@r9
    nop
    mov.l	@(32,r8),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c215d60_1e0
    mov.l	.LFUN_8c215d60_1c0,r5
    mov	#68,r4
    jsr	@r9
    nop
    bra	.LFUN_8c215d60_1ea
    nop
.LFUN_8c215d60_1a0:
    .short	0x00bc
.LFUN_8c215d60_1a2:
    .short	0x02bc
.LFUN_8c215d60_1a4:
    .short	0x07ff
.LFUN_8c215d60_1a6:
    .short	0x02fc
.LFUN_8c215d60_1a8:
    .short	0x03ff
.LFUN_8c215d60_1aa:
    .short	0x04f0
.LFUN_8c215d60_1ac:
    .short	0x010c
.LFUN_8c215d60_1ae:
    .short	0x00e8
.LFUN_8c215d60_1b0:
    .long	_kmiDeviceExtension
.LFUN_8c215d60_1b4:
    .long	FUN_8c217900
.LFUN_8c215d60_1b8:
    .long	_DAT_8c316d8c
.LFUN_8c215d60_1bc:
    .long	FUN_8c211480
.LFUN_8c215d60_1c0:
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
.LFUN_8c215d60_1e0:
    mov.l	.LFUN_8c215d60_264,r1
    mov	#68,r4
    mov	#0,r5
    jsr	@r1
    nop
.LFUN_8c215d60_1ea:
    mov.l	.LFUN_8c215d60_264,r9
    mov	#92,r4
    mov	#0,r5
    jsr	@r9
    nop
    mov.l	.LFUN_8c215d60_268,r10
    mov.l	@(40,r10),r5
    mov.w	.LFUN_8c215d60_250,r4
    jsr	@r9
    nop
    mov.l	@(56,r10),r5
    mov.w	.LFUN_8c215d60_252,r4
    jsr	@r9
    nop
    mov.l	@(48,r10),r5
    mov.w	.LFUN_8c215d60_254,r4
    jsr	@r9
    nop
    mov.l	@(52,r10),r5
    mov.w	.LFUN_8c215d60_256,r4
    jsr	@r9
    nop
    mov.l	@(60,r10),r5
    mov.w	.LFUN_8c215d60_258,r4
    jsr	@r9
    nop
    mov.l	.LFUN_8c215d60_26c,r8
    mov.l	@(0,r8),r5
    mov.w	.LFUN_8c215d60_25a,r4
    jsr	@r9
    nop
    mov.l	@(16,r8),r5
    mov.w	.LFUN_8c215d60_25c,r4
    jsr	@r9
    nop
    mov.l	@(20,r8),r5
    mov.w	.LFUN_8c215d60_25e,r4
    jsr	@r9
    nop
    mov.l	@(44,r10),r5
    mov.w	.LFUN_8c215d60_260,r4
    jsr	@r9
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c215d60_250:
    .short	0x00d0
.LFUN_8c215d60_252:
    .short	0x00d8
.LFUN_8c215d60_254:
    .short	0x00cc
.LFUN_8c215d60_256:
    .short	0x00d4
.LFUN_8c215d60_258:
    .short	0x00dc
.LFUN_8c215d60_25a:
    .short	0x00e0
.LFUN_8c215d60_25c:
    .short	0x00ec
.LFUN_8c215d60_25e:
    .short	0x00f0
.LFUN_8c215d60_260:
    .short	0x00c8
    nop
.LFUN_8c215d60_264:
    .long	FUN_8c211480
.LFUN_8c215d60_268:
    .long	_DAT_8c316d4c
.LFUN_8c215d60_26c:
    .long	_DAT_8c316d8c
    .balign 32
    .size FUN_8c215d60,.-FUN_8c215d60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c215fe0,"ax",@progbits
    .align 5
    .global FUN_8c215fe0
    .type FUN_8c215fe0,@function
FUN_8c215fe0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.w	.LFUN_8c215fe0_144,r3
    sub	r3,r15
    mov	r15,r14
    mov.w	.LFUN_8c215fe0_146,r1
    mov.l	r1,@(8,r14)
    mov.w	.LFUN_8c215fe0_148,r1
    mov.l	r1,@r14
    mov.w	.LFUN_8c215fe0_14a,r1
    mov.l	r1,@(4,r14)
    mov	#63,r1
    mov.l	r1,@(24,r14)
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215fe0_30
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c215fe0_30
    mov.w	.LFUN_8c215fe0_14c,r1
    bra	.LFUN_8c215fe0_32
    nop
.LFUN_8c215fe0_30:
    mov.w	.LFUN_8c215fe0_14e,r1
.LFUN_8c215fe0_32:
    mov.l	r1,@(20,r14)
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(36,r1),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c215fe0_80
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215fe0_56
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c215fe0_56
    mov	#44,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c215fe0_150,r1
    bra	.LFUN_8c215fe0_5c
    nop
.LFUN_8c215fe0_56:
    mov	#22,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c215fe0_152,r1
.LFUN_8c215fe0_5c:
    mov.l	r1,@(16,r14)
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(36,r1),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c215fe0_b6
    mov	r14,r2
    add	#64,r2
    mov.w	.LFUN_8c215fe0_152,r1
    bra	.LFUN_8c215fe0_bc
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c215fe0_80:
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215fe0_9a
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c215fe0_9a
    mov	#44,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c215fe0_150,r1
    bra	.LFUN_8c215fe0_a0
    nop
.LFUN_8c215fe0_9a:
    mov	#22,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c215fe0_152,r1
.LFUN_8c215fe0_a0:
    mov.l	r1,@(16,r14)
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(36,r1),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c215fe0_b6
    mov	r14,r2
    add	#64,r2
    mov.w	.LFUN_8c215fe0_152,r1
    bra	.LFUN_8c215fe0_bc
    nop
.LFUN_8c215fe0_b6:
    mov	r14,r2
    add	#64,r2
    mov.w	.LFUN_8c215fe0_154,r1
.LFUN_8c215fe0_bc:
    mov.l	r1,@(52,r2)
    mov	r14,r2
    add	#64,r2
    mov	#21,r1
    mov.l	r1,@(56,r2)
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215fe0_e4
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c215fe0_e4
    mov.w	.LFUN_8c215fe0_156,r1
    mov.l	r1,@(32,r14)
    mov	#31,r1
    mov.l	r1,@(36,r14)
    mov	#5,r1
    bra	.LFUN_8c215fe0_ee
    nop
.LFUN_8c215fe0_e4:
    mov.w	.LFUN_8c215fe0_158,r1
    mov.l	r1,@(32,r14)
    mov	#15,r1
    mov.l	r1,@(36,r14)
    mov	#3,r1
.LFUN_8c215fe0_ee:
    mov.l	r1,@(28,r14)
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215fe0_106
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c215fe0_106
    mov	#1,r1
    bra	.LFUN_8c215fe0_108
    nop
.LFUN_8c215fe0_106:
    mov	#0,r1
.LFUN_8c215fe0_108:
    mov.l	r1,@(48,r14)
    mov	#0,r1
    mov.l	r1,@(52,r14)
    mov.l	r1,@(56,r14)
    mov.l	r1,@(60,r14)
    mov	r14,r2
    add	#64,r2
    mov.l	r1,@(0,r2)
    mov.l	.LFUN_8c215fe0_15c,r3
    mov.l	@(36,r3),r0
    mov	#1,r1
    and	r0,r1
    tst	r1,r1
    bf	.LFUN_8c215fe0_12a
    mov.l	@(36,r3),r0
    tst	#44,r0
    bf	.LFUN_8c215fe0_130
.LFUN_8c215fe0_12a:
    mov	r14,r2
    add	#64,r2
    mov	#2,r1
.LFUN_8c215fe0_130:
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c215fe0_15c,r1
    mov.l	@(4,r1),r0
    cmp/eq	#6,r0
    bf	.LFUN_8c215fe0_160
    mov	r14,r2
    add	#64,r2
    mov	#22,r1
    bra	.LFUN_8c215fe0_166
    nop
.LFUN_8c215fe0_144:
    .short	0x0110
.LFUN_8c215fe0_146:
    .short	0x035f
.LFUN_8c215fe0_148:
    .short	0x008d
.LFUN_8c215fe0_14a:
    .short	0x034b
.LFUN_8c215fe0_14c:
    .short	0x0270
.LFUN_8c215fe0_14e:
    .short	0x0138
.LFUN_8c215fe0_150:
    .short	0x026c
.LFUN_8c215fe0_152:
    .short	0x0134
.LFUN_8c215fe0_154:
    .short	0x0136
.LFUN_8c215fe0_156:
    .short	0x016a
.LFUN_8c215fe0_158:
    .short	0x031f
    nop
.LFUN_8c215fe0_15c:
    .long	_kmiDeviceExtension
.LFUN_8c215fe0_160:
    mov	r14,r2
    add	#64,r2
    mov	#63,r1
.LFUN_8c215fe0_166:
    mov.l	r1,@(48,r2)
    mov.l	.LFUN_8c215fe0_29c,r1
    mov.l	@(36,r1),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c215fe0_17c
    mov	r14,r2
    add	#64,r2
    mov	#0,r1
    bra	.LFUN_8c215fe0_182
    nop
.LFUN_8c215fe0_17c:
    mov	r14,r2
    add	#64,r2
    mov	#1,r1
.LFUN_8c215fe0_182:
    mov.l	r1,@(44,r2)
    mov	#0,r2
    mov.l	r2,@(40,r14)
    mov	#1,r3
    mov.l	r3,@(44,r14)
    mov	r14,r1
    add	#64,r1
    mov.l	r3,@(8,r1)
    mov.l	r2,@(12,r1)
    mov.l	r2,@(16,r1)
    mov.l	r2,@(20,r1)
    mov.l	r2,@(24,r1)
    mov.l	r2,@(28,r1)
    mov.l	r2,@(40,r1)
    mov.l	r2,@(32,r1)
    mov.w	.LFUN_8c215fe0_290,r2
    mov.l	r2,@(36,r1)
    mov.w	.LFUN_8c215fe0_292,r1
    mov	r14,r3
    add	r1,r3
    add	#-14,r1
    mov.l	r1,@(60,r3)
    mov.l	.LFUN_8c215fe0_29c,r7
    mov.l	@(36,r7),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c215fe0_220
    mov.w	.LFUN_8c215fe0_294,r0
    mov	r14,r2
    add	r0,r2
    mov	#42,r1
    mov.l	r1,@(r0,r14)
    mov	#38,r1
    mov.l	r1,@(4,r2)
    mov	#34,r1
    mov.l	r1,@(8,r2)
    mov	#30,r1
    mov.l	r1,@(12,r2)
    mov	#26,r1
    mov.l	r1,@(16,r2)
    mov.l	@(52,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mov.l	r1,@(56,r3)
    mov.l	@(36,r7),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215fe0_1f2
    mov.l	@(36,r7),r0
    tst	#44,r0
    bt	.LFUN_8c215fe0_1f2
    add	#-1,r1
    mov.l	r1,@(52,r3)
    bra	.LFUN_8c215fe0_1fc
    nop
.LFUN_8c215fe0_1f2:
    mov.w	.LFUN_8c215fe0_292,r1
    mov	r14,r2
    add	r1,r2
    mov.l	@(56,r2),r1
    mov.l	r1,@(52,r2)
.LFUN_8c215fe0_1fc:
    mov.l	.LFUN_8c215fe0_29c,r2
    mov.l	.LFUN_8c215fe0_2a0,r3
    mov.l	@(52,r2),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LFUN_8c215fe0_296,r1
    add	r1,r2
    mov.l	@(r0,r2),r1
    mov	r1,r2
    shll	r2
    subc	r2,r2
    sub	r2,r1
    shar	r1
    mov.l	r1,@(40,r3)
    bra	.LFUN_8c215fe0_252
    nop
    nop
    nop
.LFUN_8c215fe0_220:
    mov.l	.LFUN_8c215fe0_29c,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c215fe0_240
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c215fe0_240
    mov.w	.LFUN_8c215fe0_292,r1
    mov	r14,r2
    add	r1,r2
    mov	#45,r1
    mov.l	r1,@(52,r2)
    mov	#46,r1
    bra	.LFUN_8c215fe0_24a
    nop
.LFUN_8c215fe0_240:
    mov.w	.LFUN_8c215fe0_292,r1
    mov	r14,r2
    add	r1,r2
    mov	#46,r1
    mov.l	r1,@(52,r2)
.LFUN_8c215fe0_24a:
    mov.l	r1,@(56,r2)
    mov.l	.LFUN_8c215fe0_2a0,r2
    mov.w	.LFUN_8c215fe0_290,r1
    mov.l	r1,@(40,r2)
.LFUN_8c215fe0_252:
    mov.l	.LFUN_8c215fe0_2a0,r7
    mov.l	@(12,r14),r3
    mov	r3,r1
    shll	r1
    subc	r1,r1
    mov	r3,r2
    sub	r1,r2
    mov	r2,r1
    shar	r1
    mov.l	@(40,r7),r2
    add	r2,r1
    mov.l	r1,@(32,r7)
    mov.l	r3,@(36,r7)
    mov.w	.LFUN_8c215fe0_298,r1
    add	r1,r15
    mov.l	.LFUN_8c215fe0_2a4,r7
    mov	r15,r4
    mov	r14,r5
    mov	#30,r6
    jsr	@r7
    nop
    mov.l	.LFUN_8c215fe0_2a8,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c215fe0_29a,r7
    add	r7,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c215fe0_290:
    .short	0x00f0
.LFUN_8c215fe0_292:
    .short	0x00bc
.LFUN_8c215fe0_294:
    .short	0x00fc
.LFUN_8c215fe0_296:
    .short	0x04dc
.LFUN_8c215fe0_298:
    .short	0xff04
.LFUN_8c215fe0_29a:
    .short	0x0110
.LFUN_8c215fe0_29c:
    .long	_kmiDeviceExtension
.LFUN_8c215fe0_2a0:
    .long	_DAT_8c316d8c
.LFUN_8c215fe0_2a4:
    .long	___movstr_i4_odd
.LFUN_8c215fe0_2a8:
    .long	FUN_8c215d60
    .balign 32
    .size FUN_8c215fe0,.-FUN_8c215fe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2162a0,"ax",@progbits
    .align 5
    .global FUN_8c2162a0
    .type FUN_8c2162a0,@function
FUN_8c2162a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-128,r15
    add	#-124,r15
    mov	r15,r14
    mov.w	.LFUN_8c2162a0_104,r1
    mov.l	r1,@(8,r14)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2162a0_24
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c2162a0_24
    mov.w	.LFUN_8c2162a0_106,r1
    bra	.LFUN_8c2162a0_26
    nop
.LFUN_8c2162a0_24:
    mov.w	.LFUN_8c2162a0_108,r1
.LFUN_8c2162a0_26:
    mov.l	r1,@(20,r14)
    mov	#126,r1
    mov.l	r1,@r14
    mov.w	.LFUN_8c2162a0_10a,r1
    mov.l	r1,@(4,r14)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2162a0_4a
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c2162a0_4a
    mov	#36,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c2162a0_10c,r1
    bra	.LFUN_8c2162a0_50
    nop
.LFUN_8c2162a0_4a:
    mov	#18,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c2162a0_10e,r1
.LFUN_8c2162a0_50:
    mov.l	r1,@(16,r14)
    mov	#63,r1
    mov.l	r1,@(24,r14)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(36,r1),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c2162a0_6a
    mov	r14,r1
    add	#64,r1
    mov.w	.LFUN_8c2162a0_110,r2
    bra	.LFUN_8c2162a0_70
    nop
.LFUN_8c2162a0_6a:
    mov	r14,r1
    add	#64,r1
    mov.w	.LFUN_8c2162a0_10e,r2
.LFUN_8c2162a0_70:
    mov.l	r2,@(52,r1)
    mov	#21,r2
    mov.l	r2,@(56,r1)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2162a0_8c
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c2162a0_8c
    mov	#6,r1
    bra	.LFUN_8c2162a0_8e
    nop
.LFUN_8c2162a0_8c:
    mov	#3,r1
.LFUN_8c2162a0_8e:
    mov.l	r1,@(28,r14)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2162a0_a6
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c2162a0_a6
    mov.w	.LFUN_8c2162a0_112,r1
    bra	.LFUN_8c2162a0_a8
    nop
.LFUN_8c2162a0_a6:
    mov.w	.LFUN_8c2162a0_114,r1
.LFUN_8c2162a0_a8:
    mov.l	r1,@(32,r14)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2162a0_c0
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c2162a0_c0
    mov	#31,r1
    bra	.LFUN_8c2162a0_c2
    nop
.LFUN_8c2162a0_c0:
    mov	#15,r1
.LFUN_8c2162a0_c2:
    mov.l	r1,@(36,r14)
    mov	#1,r2
    mov.l	r2,@(40,r14)
    mov	#0,r1
    mov.l	r1,@(44,r14)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2162a0_e2
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c2162a0_e2
    mov.l	r2,@(48,r14)
    bra	.LFUN_8c2162a0_e6
    nop
.LFUN_8c2162a0_e2:
    mov	#0,r1
    mov.l	r1,@(48,r14)
.LFUN_8c2162a0_e6:
    mov	#0,r1
    mov.l	r1,@(52,r14)
    mov.l	r1,@(56,r14)
    mov.l	r1,@(60,r14)
    mov	r14,r2
    add	#64,r2
    mov.l	r1,@(0,r2)
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c2162a0_118,r1
    mov.l	@(4,r1),r0
    cmp/eq	#6,r0
    bf	.LFUN_8c2162a0_120
    mov	#22,r1
    bra	.LFUN_8c2162a0_126
    nop
.LFUN_8c2162a0_104:
    .short	0x0359
.LFUN_8c2162a0_106:
    .short	0x020c
.LFUN_8c2162a0_108:
    .short	0x0106
.LFUN_8c2162a0_10a:
    .short	0x0345
.LFUN_8c2162a0_10c:
    .short	0x0204
.LFUN_8c2162a0_10e:
    .short	0x0102
.LFUN_8c2162a0_110:
    .short	0x0104
.LFUN_8c2162a0_112:
    .short	0x016c
.LFUN_8c2162a0_114:
    .short	0x0319
    nop
.LFUN_8c2162a0_118:
    .long	_kmiDeviceExtension
    nop
    nop
.LFUN_8c2162a0_120:
    mov	r14,r2
    add	#64,r2
    mov	#31,r1
.LFUN_8c2162a0_126:
    mov.l	r1,@(48,r2)
    mov.l	.LFUN_8c2162a0_1e0,r1
    mov.l	@(36,r1),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c2162a0_13c
    mov	r14,r2
    add	#64,r2
    mov	#0,r1
    bra	.LFUN_8c2162a0_142
    nop
.LFUN_8c2162a0_13c:
    mov	r14,r2
    add	#64,r2
    mov	#1,r1
.LFUN_8c2162a0_142:
    mov.l	r1,@(44,r2)
    mov	r14,r2
    add	#64,r2
    mov	#1,r1
    mov.l	r1,@(8,r2)
    mov	#0,r3
    mov.l	r3,@(12,r2)
    mov.l	r3,@(16,r2)
    mov.l	r3,@(20,r2)
    mov.l	r3,@(24,r2)
    mov.l	r3,@(28,r2)
    mov.l	r3,@(40,r2)
    mov.w	.LFUN_8c2162a0_1d4,r1
    mov	r14,r7
    add	r1,r7
    add	#-24,r1
    mov.l	r1,@(60,r7)
    mov.w	.LFUN_8c2162a0_1d6,r1
    mov.l	r1,@(36,r2)
    mov.l	r3,@(32,r2)
    mov.l	.LFUN_8c2162a0_1e0,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2162a0_184
    mov.l	@(36,r1),r0
    tst	#44,r0
    bt	.LFUN_8c2162a0_184
    mov	#18,r1
    mov.l	r1,@(52,r7)
    mov.l	r1,@(56,r7)
    bra	.LFUN_8c2162a0_192
    nop
.LFUN_8c2162a0_184:
    mov.w	.LFUN_8c2162a0_1d4,r1
    mov	r14,r2
    add	r1,r2
    mov	#17,r1
    mov.l	r1,@(52,r2)
    mov	#18,r1
    mov.l	r1,@(56,r2)
.LFUN_8c2162a0_192:
    mov.l	.LFUN_8c2162a0_1e4,r7
    mov.w	.LFUN_8c2162a0_1d8,r1
    mov.l	r1,@(40,r7)
    mov.l	@(12,r14),r3
    mov	r3,r1
    shll	r1
    subc	r1,r1
    mov	r3,r2
    sub	r1,r2
    mov	r2,r1
    shar	r1
    mov.l	@(40,r7),r2
    add	r2,r1
    mov.l	r1,@(32,r7)
    mov.l	r3,@(36,r7)
    mov.w	.LFUN_8c2162a0_1da,r1
    add	r1,r15
    mov.l	.LFUN_8c2162a0_1e8,r7
    mov	r15,r4
    mov	r14,r5
    mov	#30,r6
    jsr	@r7
    nop
    mov.l	.LFUN_8c2162a0_1ec,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c2162a0_1dc,r7
    add	r7,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2162a0_1d4:
    .short	0x00bc
.LFUN_8c2162a0_1d6:
    .short	0x01e0
.LFUN_8c2162a0_1d8:
    .short	0x00f0
.LFUN_8c2162a0_1da:
    .short	0xff04
.LFUN_8c2162a0_1dc:
    .short	0x00fc
    nop
.LFUN_8c2162a0_1e0:
    .long	_kmiDeviceExtension
.LFUN_8c2162a0_1e4:
    .long	_DAT_8c316d8c
.LFUN_8c2162a0_1e8:
    .long	___movstr_i4_odd
.LFUN_8c2162a0_1ec:
    .long	FUN_8c215d60
    .balign 32
    .size FUN_8c2162a0,.-FUN_8c2162a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216120,"ax",@progbits
    .align 5
    .global FUN_8c216120
    .type FUN_8c216120,@function
FUN_8c216120:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-128,r15
    add	#-124,r15
    mov	r15,r14
    mov.w	.LFUN_8c216120_c6,r1
    mov.l	r1,@(8,r14)
    mov.w	.LFUN_8c216120_c8,r1
    mov.l	r1,@(20,r14)
    mov	#126,r1
    mov.l	r1,@r14
    mov.w	.LFUN_8c216120_ca,r1
    mov.l	r1,@(4,r14)
    mov	#40,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c216120_cc,r2
    mov.l	r2,@(16,r14)
    mov	#63,r1
    mov.l	r1,@(24,r14)
    mov	#3,r1
    mov.l	r1,@(28,r14)
    mov.w	.LFUN_8c216120_ce,r1
    mov.l	r1,@(32,r14)
    mov	#15,r1
    mov.l	r1,@(36,r14)
    mov	r14,r3
    add	#64,r3
    mov.l	r2,@(52,r3)
    mov	#21,r1
    mov.l	r1,@(56,r3)
    mov	#0,r1
    mov.l	r1,@(52,r14)
    mov.l	r1,@(56,r14)
    mov.l	r1,@(60,r14)
    mov.l	r1,@(0,r3)
    mov.l	r1,@(4,r3)
    mov.l	.LFUN_8c216120_d8,r1
    mov.l	@(4,r1),r0
    cmp/eq	#6,r0
    bf	.LFUN_8c216120_58
    mov	#22,r1
    mov.l	r1,@(48,r3)
    bra	.LFUN_8c216120_60
    nop
.LFUN_8c216120_58:
    mov	r14,r2
    add	#64,r2
    mov	#31,r1
    mov.l	r1,@(48,r2)
.LFUN_8c216120_60:
    mov	r14,r2
    add	#64,r2
    mov	#0,r1
    mov.l	r1,@(44,r2)
    mov.l	r1,@(40,r14)
    mov.l	r1,@(44,r14)
    mov.l	r1,@(48,r14)
    mov	#1,r3
    mov.l	r3,@(8,r2)
    mov.l	r1,@(12,r2)
    mov.l	r1,@(16,r2)
    mov.l	r1,@(20,r2)
    mov.l	r1,@(24,r2)
    mov.l	r1,@(28,r2)
    mov.l	r1,@(40,r2)
    mov.l	r1,@(32,r2)
    mov.w	.LFUN_8c216120_d0,r3
    mov.l	r3,@(36,r2)
    mov.w	.LFUN_8c216120_d2,r1
    mov	r14,r2
    add	r1,r2
    add	#-20,r1
    mov.l	r1,@(60,r2)
    mov	#40,r1
    mov.l	r1,@(52,r2)
    mov.l	r1,@(56,r2)
    mov.l	.LFUN_8c216120_dc,r2
    mov.l	r3,@(40,r2)
    mov.l	@(12,r14),r3
    mov.l	@(40,r2),r1
    add	r3,r1
    mov.l	r1,@(32,r2)
    mov.l	r3,@(36,r2)
    mov.w	.LFUN_8c216120_d4,r1
    add	r1,r15
    mov.l	.LFUN_8c216120_e0,r7
    mov	r15,r4
    mov	r14,r5
    mov	#30,r6
    jsr	@r7
    nop
    mov.l	.LFUN_8c216120_e4,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c216120_d6,r7
    add	r7,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c216120_c6:
    .short	0x0359
.LFUN_8c216120_c8:
    .short	0x020c
.LFUN_8c216120_ca:
    .short	0x0345
.LFUN_8c216120_cc:
    .short	0x0208
.LFUN_8c216120_ce:
    .short	0x0319
.LFUN_8c216120_d0:
    .short	0x01e0
.LFUN_8c216120_d2:
    .short	0x00bc
.LFUN_8c216120_d4:
    .short	0xff04
.LFUN_8c216120_d6:
    .short	0x00fc
.LFUN_8c216120_d8:
    .long	_kmiDeviceExtension
.LFUN_8c216120_dc:
    .long	_DAT_8c316d8c
.LFUN_8c216120_e0:
    .long	___movstr_i4_odd
.LFUN_8c216120_e4:
    .long	FUN_8c215d60
    .balign 32
    .size FUN_8c216120,.-FUN_8c216120
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216220,"ax",@progbits
    .align 5
    .global FUN_8c216220
    .type FUN_8c216220,@function
FUN_8c216220:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c216220,.-FUN_8c216220
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2177e0,"ax",@progbits
    .align 5
    .global FUN_8c2177e0
    .type FUN_8c2177e0,@function
FUN_8c2177e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2177e0,.-FUN_8c2177e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2165e0,"ax",@progbits
    .align 5
    .global FUN_8c2165e0
    .type FUN_8c2165e0,@function
FUN_8c2165e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2165e0_58,r1
    mov.l	.LFUN_8c2165e0_5c,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c2165e0_60,r1
    mov	#0,r2
    mov.l	r2,@(52,r1)
    mov.l	.LFUN_8c2165e0_64,r1
    mov.l	r2,@(56,r1)
    mov.l	.LFUN_8c2165e0_68,r1
    mov.l	r2,@(0,r1)
    mov.l	r2,@(4,r1)
    mov.l	.LFUN_8c2165e0_6c,r1
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    mov.l	r2,@(8,r1)
    mov.l	r2,@(12,r1)
    mov.l	r2,@(16,r1)
    mov.l	r2,@(20,r1)
    mov.l	r2,@(24,r1)
    mov.l	r2,@(28,r1)
    mov.l	r2,@(32,r1)
    mov.l	.LFUN_8c2165e0_70,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2165e0_74,r1
    mov.l	r2,@r1
    mov	#0,r1
    mov	#4,r2
    mov.l	.LFUN_8c2165e0_78,r7
    mov	#0,r3
.LFUN_8c2165e0_42:
    mov	r1,r0
    shll2	r0
    mov.l	r3,@(r0,r7)
    add	#1,r1
    cmp/hi	r2,r1
    bf	.LFUN_8c2165e0_42
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2165e0_58:
    .long	FUN_8c217b80
.LFUN_8c2165e0_5c:
    .long	FUN_8c2172a0_us
.LFUN_8c2165e0_60:
    .long	_DAT_8c316c4c
.LFUN_8c2165e0_64:
    .long	_DAT_8c316d0c
.LFUN_8c2165e0_68:
    .long	_DAT_8c316e0c
.LFUN_8c2165e0_6c:
    .long	_DAT_8c316f98
.LFUN_8c2165e0_70:
    .long	_DAT_8c2df658
.LFUN_8c2165e0_74:
    .long	_DAT_8c2df654
.LFUN_8c2165e0_78:
    .long	_DAT_8c316fbc+8
    .balign 32
    .size FUN_8c2165e0,.-FUN_8c2165e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2162e0,"ax",@progbits
    .align 5
    .global FUN_8c2162e0
    .type FUN_8c2162e0,@function
FUN_8c2162e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2162e0_28,r3
    mov.l	@r3,r1
    mov	#-4,r2
    and	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c2162e0_2c,r2
    mov.l	.LFUN_8c2162e0_30,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2162e0_34,r1
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2162e0_28:
    .long	0xffa0002c
.LFUN_8c2162e0_2c:
    .long	0xa05f6900
.LFUN_8c2162e0_30:
    .long	0x00080000
.LFUN_8c2162e0_34:
    .long	FUN_8c214aa0
    .balign 32
    .size FUN_8c2162e0,.-FUN_8c2162e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2166a0,"ax",@progbits
    .align 5
    .global FUN_8c2166a0
    .type FUN_8c2166a0,@function
FUN_8c2166a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2166a0_8c,r2
    mov	#7,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2166a0_90,r1
    mov	#0,r7
    mov.l	r7,@(16,r1)
    mov.l	.LFUN_8c2166a0_94,r6
    mov.l	r7,@r6
    mov	r6,r3
    add	#64,r3
    mov.l	.LFUN_8c2166a0_98,r2
    mov.l	@(0,r3),r1
    mov.l	@r2,r2
    sub	r2,r1
    mov.l	r1,@(4,r3)
    mov.l	.LFUN_8c2166a0_9c,r5
    mov.l	.LFUN_8c2166a0_a0,r2
    mov.l	@(0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c2166a0_60
    mov.l	r7,@(0,r2)
    mov.l	r7,@(24,r6)
    mov.l	.LFUN_8c2166a0_a4,r2
    mov.w	.LFUN_8c2166a0_86,r1
    mov	r5,r3
    add	r1,r3
    mov.l	@(20,r3),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@(12,r3),r1
    mov.l	r1,@r2
    add	#28,r2
    mov.w	.LFUN_8c2166a0_88,r0
    mov.l	@(r0,r5),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@(0,r3),r1
    mov.l	r1,@r2
    bra	.LFUN_8c2166a0_6e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2166a0_60:
    mov.l	.LFUN_8c2166a0_a8,r1
    mov.l	@(40,r1),r2
    mov	r2,r0
    shll2	r0
    add	#20,r1
    mov	#5,r2
    mov.l	r2,@(r0,r1)
.LFUN_8c2166a0_6e:
    mov.l	.LFUN_8c2166a0_ac,r1
    mov.l	@(56,r1),r0
    or	#1,r0
    mov.l	r0,@(56,r1)
    mov.l	.LFUN_8c2166a0_b0,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2166a0_86:
    .short	0x02bc
.LFUN_8c2166a0_88:
    .short	0x02b8
    nop
.LFUN_8c2166a0_8c:
    .long	0xa05f6900
.LFUN_8c2166a0_90:
    .long	_DAT_8c316c8c
.LFUN_8c2166a0_94:
    .long	_DAT_8c316f98
.LFUN_8c2166a0_98:
    .long	0xffd8000c
.LFUN_8c2166a0_9c:
    .long	_kmiDeviceExtension
.LFUN_8c2166a0_a0:
    .long	_DAT_8c316e0c
.LFUN_8c2166a0_a4:
    .long	0xa05f8048
.LFUN_8c2166a0_a8:
    .long	_DAT_8c316dcc
.LFUN_8c2166a0_ac:
    .long	_DAT_8c316d0c
.LFUN_8c2166a0_b0:
    .long	_DAT_8c2df658
    .balign 32
    .size FUN_8c2166a0,.-FUN_8c2166a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216760,"ax",@progbits
    .align 5
    .global FUN_8c216760
    .type FUN_8c216760,@function
FUN_8c216760:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c216760_1c,r1
    mov	#32,r2
    mov.l	r2,@r1
    mov.l	.LFUN_8c216760_20,r1
    mov.l	@(56,r1),r0
    or	#4,r0
    mov.l	r0,@(56,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c216760_1c:
    .long	0xa05f6900
.LFUN_8c216760_20:
    .long	_DAT_8c316d0c
    .balign 32
    .size FUN_8c216760,.-FUN_8c216760
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2167a0,"ax",@progbits
    .align 5
    .global FUN_8c2167a0
    .type FUN_8c2167a0,@function
FUN_8c2167a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2167a0_30,r2
    mov.w	.LFUN_8c2167a0_2e,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2167a0_34,r1
    mov.l	@(52,r1),r0
    or	#1,r0
    mov.l	r0,@(52,r1)
    mov.l	@(48,r1),r2
    mov.l	@(52,r1),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c2167a0_22
    mov.l	.LFUN_8c2167a0_38,r1
    jsr	@r1
    nop
.LFUN_8c2167a0_22:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2167a0_2e:
    .short	0x0080
.LFUN_8c2167a0_30:
    .long	0xa05f6900
.LFUN_8c2167a0_34:
    .long	_DAT_8c316dcc
.LFUN_8c2167a0_38:
    .long	FUN_8c2172a0
    .balign 32
    .size FUN_8c2167a0,.-FUN_8c2167a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216460,"ax",@progbits
    .align 5
    .global FUN_8c216460
    .type FUN_8c216460,@function
FUN_8c216460:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c216460_30,r2
    mov.w	.LFUN_8c216460_2e,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c216460_34,r1
    mov.l	@(52,r1),r0
    or	#2,r0
    mov.l	r0,@(52,r1)
    mov.l	@(48,r1),r2
    mov.l	@(52,r1),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c216460_22
    mov.l	.LFUN_8c216460_38,r1
    jsr	@r1
    nop
.LFUN_8c216460_22:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c216460_2e:
    .short	0x0100
.LFUN_8c216460_30:
    .long	0xa05f6900
.LFUN_8c216460_34:
    .long	_DAT_8c316dcc
.LFUN_8c216460_38:
    .long	FUN_8c2172a0
    .balign 32
    .size FUN_8c216460,.-FUN_8c216460
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216820,"ax",@progbits
    .align 5
    .global FUN_8c216820
    .type FUN_8c216820,@function
FUN_8c216820:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c216820_30,r2
    mov.w	.LFUN_8c216820_2e,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c216820_34,r1
    mov.l	@(52,r1),r0
    or	#4,r0
    mov.l	r0,@(52,r1)
    mov.l	@(48,r1),r2
    mov.l	@(52,r1),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c216820_22
    mov.l	.LFUN_8c216820_38,r1
    jsr	@r1
    nop
.LFUN_8c216820_22:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c216820_2e:
    .short	0x0200
.LFUN_8c216820_30:
    .long	0xa05f6900
.LFUN_8c216820_34:
    .long	_DAT_8c316dcc
.LFUN_8c216820_38:
    .long	FUN_8c2172a0
    .balign 32
    .size FUN_8c216820,.-FUN_8c216820
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216860,"ax",@progbits
    .align 5
    .global FUN_8c216860
    .type FUN_8c216860,@function
FUN_8c216860:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c216860_30,r2
    mov.w	.LFUN_8c216860_2e,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c216860_34,r1
    mov.l	@(52,r1),r0
    or	#8,r0
    mov.l	r0,@(52,r1)
    mov.l	@(48,r1),r2
    mov.l	@(52,r1),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c216860_22
    mov.l	.LFUN_8c216860_38,r1
    jsr	@r1
    nop
.LFUN_8c216860_22:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c216860_2e:
    .short	0x0400
.LFUN_8c216860_30:
    .long	0xa05f6900
.LFUN_8c216860_34:
    .long	_DAT_8c316dcc
.LFUN_8c216860_38:
    .long	FUN_8c2172a0
    .balign 32
    .size FUN_8c216860,.-FUN_8c216860
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216520,"ax",@progbits
    .align 5
    .global FUN_8c216520
    .type FUN_8c216520,@function
FUN_8c216520:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c216520_30,r2
    mov.l	.LFUN_8c216520_34,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c216520_38,r1
    mov.l	@(52,r1),r0
    or	#16,r0
    mov.l	r0,@(52,r1)
    mov.l	@(48,r1),r2
    mov.l	@(52,r1),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c216520_22
    mov.l	.LFUN_8c216520_3c,r1
    jsr	@r1
    nop
.LFUN_8c216520_22:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c216520_30:
    .long	0xa05f6900
.LFUN_8c216520_34:
    .long	0x00200000
.LFUN_8c216520_38:
    .long	_DAT_8c316dcc
.LFUN_8c216520_3c:
    .long	FUN_8c2172a0
    .size FUN_8c216520,.-FUN_8c216520
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2168e0,"ax",@progbits
    .align 5
    .global FUN_8c2168e0
    .type FUN_8c2168e0,@function
FUN_8c2168e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2168e0_1c,r1
    mov	#64,r2
    mov.l	r2,@r1
    mov.l	.LFUN_8c2168e0_20,r1
    mov.l	@(56,r1),r0
    or	#64,r0
    mov.l	r0,@(56,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2168e0_1c:
    .long	0xa05f6900
.LFUN_8c2168e0_20:
    .long	_DAT_8c316d0c
    .balign 32
    .size FUN_8c2168e0,.-FUN_8c2168e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216920,"ax",@progbits
    .align 5
    .global FUN_8c216920
    .type FUN_8c216920,@function
FUN_8c216920:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c216920_90,r1
    mov.l	@(8,r1),r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c216920_20
    mov.l	.LFUN_8c216920_94,r1
    mov.l	.LFUN_8c216920_98,r2
    mov.l	@r2,r2
    mov	r2,r0
    shlr8	r0
    shlr2	r0
    and	#1,r0
    bra	.LFUN_8c216920_2e
    nop
.LFUN_8c216920_20:
    mov.l	.LFUN_8c216920_9c,r1
    mov.l	@r1,r2
    mov	r2,r0
    add	#1,r0
    and	#1,r0
    mov.l	r0,@r1
    mov.l	.LFUN_8c216920_94,r1
.LFUN_8c216920_2e:
    mov.l	r0,@r1
    mov.l	.LFUN_8c216920_90,r1
    mov.l	@(36,r1),r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c216920_42
    mov.l	.LFUN_8c216920_94,r1
    mov.l	@r1,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c216920_88
.LFUN_8c216920_42:
    mov.l	.LFUN_8c216920_a0,r1
    mov.l	@(40,r1),r2
    add	#-1,r2
    mov.l	r2,@(40,r1)
    mov.l	@(40,r1),r1
    cmp/pz	r1
    bf	.LFUN_8c216920_80
    mov.l	.LFUN_8c216920_a4,r2
    mov.l	@r2,r1
    tst	r1,r1
    bt	.LFUN_8c216920_60
    mov	#0,r0
    mov.l	r0,@r2
    bra	.LFUN_8c216920_88
    nop
.LFUN_8c216920_60:
    mov	#1,r0
    bra	.LFUN_8c216920_88
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c216920_80:
    mov.l	.LFUN_8c216920_a0,r2
    mov.l	@(44,r2),r1
    mov.l	r1,@(40,r2)
    mov	#0,r0
.LFUN_8c216920_88:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c216920_90:
    .long	_kmiDeviceExtension
.LFUN_8c216920_94:
    .long	_DAT_8c2df660
.LFUN_8c216920_98:
    .long	0xa05f810c
.LFUN_8c216920_9c:
    .long	_DAT_8c264c84
.LFUN_8c216920_a0:
    .long	_DAT_8c316c4c
.LFUN_8c216920_a4:
    .long	_DAT_8c2df654
    .balign 32
    .size FUN_8c216920,.-FUN_8c216920
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2169e0,"ax",@progbits
    .align 5
    .global FUN_8c2169e0
    .type FUN_8c2169e0,@function
FUN_8c2169e0:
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
    mov	#0,r0
    mov.l	r0,@r14
    mov.l	.LFUN_8c2169e0_1fc,r1
    mov.l	@(4,r1),r1
    tst	r1,r1
    bt	.LFUN_8c2169e0_26
    mov	#1,r0
    bra	.LFUN_8c2169e0_1dc
    nop
.LFUN_8c2169e0_26:
    mov.l	.LFUN_8c2169e0_200,r7
    mov.l	.LFUN_8c2169e0_1fc,r1
    mov.l	@(0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c2169e0_80
    mov.l	.LFUN_8c2169e0_204,r6
    mov.l	@(24,r6),r1
    add	#1,r1
    mov.l	r1,@(24,r6)
    mov	#16,r2
    cmp/hi	r2,r1
    bf	.LFUN_8c2169e0_6a
    mov.l	.LFUN_8c2169e0_208,r2
    mov.w	.LFUN_8c2169e0_1f4,r1
    mov	r7,r3
    add	r1,r3
    mov.l	@(20,r3),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@(12,r3),r1
    mov.l	r1,@r2
    add	#28,r2
    mov.w	.LFUN_8c2169e0_1f6,r0
    mov.l	@(r0,r7),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@(0,r3),r1
    mov.l	r1,@r2
    mov.w	.LFUN_8c2169e0_1f8,r1
    mov	r7,r2
    add	r1,r2
    mov	#0,r1
    mov.l	r1,@(16,r2)
    mov.l	r1,@(24,r6)
.LFUN_8c2169e0_6a:
    mov	#1,r1
    mov	#1,r0
    bra	.LFUN_8c2169e0_1dc
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2169e0_80:
    mov	#0,r12
    mov.l	.LFUN_8c2169e0_20c,r10
    mov.l	.LFUN_8c2169e0_210,r13
    mov	#0,r11
.LFUN_8c2169e0_88:
    mov	r12,r2
    shll2	r2
    mov	r10,r0
    mov.l	@(r0,r2),r1
    cmp/pz	r1
    bf	.LFUN_8c2169e0_d2
    mov.l	@(r0,r2),r1
    mov	r1,r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2169e0_d2
    mov.l	.LFUN_8c2169e0_200,r3
    mov.w	.LFUN_8c2169e0_1f8,r1
    add	r1,r3
    mov.l	@(44,r3),r1
    tst	r1,r1
    bf	.LFUN_8c2169e0_100
    mov	r10,r0
    mov.l	@(r0,r2),r1
    mov	r1,r0
    cmp/eq	#4,r0
    bf	.LFUN_8c2169e0_e0
    mov	#5,r1
    mov	r10,r0
    mov.l	r1,@(r0,r2)
    mov.l	@(16,r3),r1
    tst	r1,r1
    bt	.LFUN_8c2169e0_c8
    mov.l	.LFUN_8c2169e0_204,r2
    mov.l	@(8,r2),r1
    add	#1,r1
    mov.l	r1,@(8,r2)
.LFUN_8c2169e0_c8:
    mov.l	r11,@(16,r13)
    mov.l	.LFUN_8c2169e0_214,r2
    mov	#2,r1
    mov.l	r1,@r2
    mov.l	r11,@r2
.LFUN_8c2169e0_d2:
    bra	.LFUN_8c2169e0_1c6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2169e0_e0:
    mov.l	.LFUN_8c2169e0_218,r1
    mov	#1,r0
    mov.l	r0,@r1
    mov.l	r0,@r14
    bra	.LFUN_8c2169e0_194
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2169e0_100:
    mov.l	.LFUN_8c2169e0_218,r1
    mov	#1,r2
    mov.l	r2,@r1
    mov.l	r2,@r14
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r10),r0
    cmp/eq	#4,r0
    bf	.LFUN_8c2169e0_194
    mov.l	.LFUN_8c2169e0_204,r3
    mov.l	@r3,r2
    add	#1,r2
    mov.l	r2,@r3
    mov.l	@(44,r13),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c2169e0_194
    mov.l	@(8,r3),r1
    add	#1,r1
    mov.l	r1,@(8,r3)
    mov.l	.LFUN_8c2169e0_21c,r7
    mov.w	.LFUN_8c2169e0_1f4,r1
    mov.l	.LFUN_8c2169e0_200,r3
    add	r1,r3
    mov.l	@(16,r3),r1
    mov	#-2,r2
    and	r2,r1
    mov.l	r1,@r7
    mov.l	.LFUN_8c2169e0_214,r2
    mov	#6,r1
    mov.l	r1,@r2
    mov.l	r11,@r2
    mov.l	@(16,r3),r1
    mov.l	r1,@r7
    add	#-8,r15
    mov.l	.LFUN_8c2169e0_220,r0
    mov.l	@(36,r0),r4
    mov.l	@(40,r0),r5
    mov.l	r11,@r15
    mov.l	.LFUN_8c2169e0_200,r8
    add	#64,r8
    mov.l	@(44,r8),r1
    not	r1,r0
    and	#1,r0
    mov.l	r0,@(4,r15)
    mov.l	.LFUN_8c2169e0_224,r9
    mov	#0,r6
    mov	#1,r7
    jsr	@r9
    nop
    mov.l	.LFUN_8c2169e0_220,r1
    mov.l	@(36,r1),r4
    mov.l	@(40,r1),r5
    mov	#1,r2
    mov.l	r2,@r15
    mov.l	@(44,r8),r1
    not	r1,r0
    and	#1,r0
    mov.l	r0,@(4,r15)
    mov	#0,r6
    mov	#1,r7
    jsr	@r9
    nop
    mov	r12,r0
    shll2	r0
    mov	#5,r1
    mov.l	r1,@(r0,r10)
    mov.l	r11,@(16,r13)
    mov.l	.LFUN_8c2169e0_228,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2169e0_204,r0
    mov.l	r11,@r0
    add	#8,r15
.LFUN_8c2169e0_194:
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r10),r0
    cmp/eq	#2,r0
    bf	.LFUN_8c2169e0_1c6
    mov.l	.LFUN_8c2169e0_204,r3
    mov.l	@(4,r3),r2
    add	#1,r2
    mov.l	r2,@(4,r3)
    mov.l	@(48,r13),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c2169e0_1c6
    mov.l	@(12,r3),r1
    add	#1,r1
    mov.l	r1,@(12,r3)
    mov.l	.LFUN_8c2169e0_22c,r1
    jsr	@r1
    nop
    mov	r12,r0
    shll2	r0
    mov	#-1,r1
    mov.l	r1,@(r0,r10)
    mov.l	r11,@(20,r13)
    mov.l	.LFUN_8c2169e0_204,r1
    mov.l	r11,@(4,r1)
.LFUN_8c2169e0_1c6:
    add	#1,r12
    mov	#3,r1
    cmp/gt	r1,r12
    bt	.LFUN_8c2169e0_1d2
    bra	.LFUN_8c2169e0_88
    nop
.LFUN_8c2169e0_1d2:
    mov.l	.LFUN_8c2169e0_210,r1
    mov.l	@(16,r1),r1
    mov.l	@r14,r2
    or	r1,r2
    mov	r2,r0
.LFUN_8c2169e0_1dc:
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
.LFUN_8c2169e0_1f4:
    .short	0x02bc
.LFUN_8c2169e0_1f6:
    .short	0x02b8
.LFUN_8c2169e0_1f8:
    .short	0x01fc
    nop
.LFUN_8c2169e0_1fc:
    .long	_DAT_8c316e0c
.LFUN_8c2169e0_200:
    .long	_kmiDeviceExtension
.LFUN_8c2169e0_204:
    .long	_DAT_8c316f98
.LFUN_8c2169e0_208:
    .long	0xa05f8048
.LFUN_8c2169e0_20c:
    .long	_DAT_8c316de0
.LFUN_8c2169e0_210:
    .long	_DAT_8c316c8c
.LFUN_8c2169e0_214:
    .long	0xa05f8008
.LFUN_8c2169e0_218:
    .long	_DAT_8c2df654
.LFUN_8c2169e0_21c:
    .long	0xa05f8044
.LFUN_8c2169e0_220:
    .long	_DAT_8c316ecc
.LFUN_8c2169e0_224:
    .long	FUN_8c219940
.LFUN_8c2169e0_228:
    .long	_DAT_8c2df658
.LFUN_8c2169e0_22c:
    .long	FUN_8c214ae0
    .balign 32
    .size FUN_8c2169e0,.-FUN_8c2169e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216c20,"ax",@progbits
    .align 5
    .global FUN_8c216c20
    .type FUN_8c216c20,@function
FUN_8c216c20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r7
    mov.w	.LFUN_8c216c20_dc,r2
    mov.l	.LFUN_8c216c20_e0,r8
    mov.l	.LFUN_8c216c20_e4,r9
    mov.l	.LFUN_8c216c20_e8,r11
    mov.l	.LFUN_8c216c20_ec,r5
    mov.l	.LFUN_8c216c20_f0,r10
    mov	r11,r4
    add	#60,r4
    mov.l	.LFUN_8c216c20_f4,r13
    mov.l	.LFUN_8c216c20_f8,r12
.LFUN_8c216c20_26:
    mov	r7,r1
    shll2	r1
    mov	r8,r0
    mov.l	@(r0,r1),r3
    mov	r3,r0
    cmp/eq	#5,r0
    bt	.LFUN_8c216c20_3e
    mov	r8,r0
    mov.l	@(r0,r1),r1
    mov	r1,r0
    cmp/eq	#-3,r0
    bf	.LFUN_8c216c20_c0
.LFUN_8c216c20_3e:
    mov.l	.LFUN_8c216c20_fc,r3
    mov	r7,r0
    shll2	r0
    mov	r3,r6
    add	r2,r6
    mov	r6,r2
    add	#20,r2
    mov	#7,r1
    mov.l	r1,@(r0,r2)
    mov.l	@(36,r3),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c216c20_6e
    mov.l	@(36,r3),r0
    and	#44,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c216c20_6e
    mov.l	@(60,r11),r1
    mov.l	@(32,r5),r2
    add	r2,r1
    mov.l	r1,@r9
    mov.l	@(0,r6),r1
    bra	.LFUN_8c216c20_88
    nop
.LFUN_8c216c20_6e:
    mov.l	.LFUN_8c216c20_fc,r1
    mov.l	@(56,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c216c20_8e
    mov	#1,r1
    and	r7,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r4),r1
    mov.l	@(32,r5),r2
    add	r2,r1
    mov.l	r1,@r9
    mov.l	@(r0,r4),r1
.LFUN_8c216c20_88:
    mov.l	@(36,r5),r2
    add	r2,r1
    mov.l	r1,@r10
.LFUN_8c216c20_8e:
    mov.l	.LFUN_8c216c20_fc,r2
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r8),r0
    cmp/eq	#-3,r0
    bt	.LFUN_8c216c20_c8
    mov.w	.LFUN_8c216c20_de,r1
    add	r1,r2
    mov.l	@(48,r2),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c216c20_c8
    mov.l	@(12,r11),r1
    mov.l	r1,@r13
    mov.l	@(16,r12),r1
    mov.l	.LFUN_8c216c20_100,r3
    mov.l	r1,@r3
    mov	#0,r1
    mov.l	r1,@(48,r2)
    bra	.LFUN_8c216c20_c8
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c216c20_c0:
    add	#1,r7
    mov	#3,r1
    cmp/gt	r1,r7
    bf	.LFUN_8c216c20_26
.LFUN_8c216c20_c8:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c216c20_dc:
    .short	0x033c
.LFUN_8c216c20_de:
    .short	0x027c
.LFUN_8c216c20_e0:
    .long	_DAT_8c316de0
.LFUN_8c216c20_e4:
    .long	0xa05f8050
.LFUN_8c216c20_e8:
    .long	_DAT_8c316d8c
.LFUN_8c216c20_ec:
    .long	_DAT_8c316c8c
.LFUN_8c216c20_f0:
    .long	0xa05f8054
.LFUN_8c216c20_f4:
    .long	0xa05f80e8
.LFUN_8c216c20_f8:
    .long	_DAT_8c316d4c
.LFUN_8c216c20_fc:
    .long	_kmiDeviceExtension
.LFUN_8c216c20_100:
    .long	0xa05f8044
    .balign 32
    .size FUN_8c216c20,.-FUN_8c216c20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216d40,"ax",@progbits
    .align 5
    .global FUN_8c216d40
    .type FUN_8c216d40,@function
FUN_8c216d40:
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
    mov	#0,r9
    mov.l	.LFUN_8c216d40_228,r12
    mov.l	.LFUN_8c216d40_22c,r8
    mov.l	.LFUN_8c216d40_230,r13
    mov	#32,r5
    mov.l	.LFUN_8c216d40_234,r4
    mov	r4,r0
    add	#8,r0
    mov.l	r0,@(4,r14)
    mov.l	.LFUN_8c216d40_238,r10
    mov.l	.LFUN_8c216d40_23c,r11
    add	#40,r11
    mov.l	.LFUN_8c216d40_23c,r1
    add	#8,r1
    mov.l	r1,@(8,r14)
.LFUN_8c216d40_32:
    mov	r9,r6
    shll2	r6
    mov	r8,r2
    add	#20,r2
    mov	r2,r0
    mov.l	@(r0,r6),r0
    mov.l	r0,@(12,r14)
    cmp/eq	#1,r0
    bf	.LFUN_8c216d40_4e
    mov.w	.LFUN_8c216d40_216,r1
    add	r12,r1
    mov.l	@(20,r1),r7
    tst	r7,r7
    bt	.LFUN_8c216d40_52
.LFUN_8c216d40_4e:
    bra	.LFUN_8c216d40_2a0
    nop
.LFUN_8c216d40_52:
    mov.l	r0,@(20,r1)
    mov	#2,r1
    mov	r2,r0
    mov.l	r1,@(r0,r6)
    mov.l	r9,@(44,r8)
    mov	#1,r3
    and	r9,r3
    mov	r13,r2
    add	#64,r2
    mov.l	.LFUN_8c216d40_240,r1
    mov.l	@r1,r1
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_8c216d40_244,r1
    mov.l	@(12,r14),r2
    mov.l	r2,@r1
    mov.l	r7,@r1
    mov.l	.LFUN_8c216d40_248,r2
    mul.l	r5,r3
    sts	macl,r0
    mov	r4,r1
    add	#0,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r2
    add	#8,r2
    mov	r4,r1
    add	#4,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r2
    add	#-4,r2
    mov	r4,r1
    add	#12,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r2
    add	#8,r2
    mov	r4,r1
    add	#16,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r2
    add	#52,r2
    sts	macl,r1
    mov.l	@(4,r14),r0
    mov.l	@(r0,r1),r1
    mov.l	r1,@r2
    add	#-32,r2
    mov.l	.LFUN_8c216d40_24c,r1
    mov.l	r1,@r2
    mov.l	@r2,r1
    mov.l	r7,@(48,r8)
    mov.l	r7,@(52,r8)
    mov.l	r7,@(4,r13)
    mov.l	.LFUN_8c216d40_23c,r2
    add	#24,r2
    mov	r2,r0
    mov.l	@(r0,r6),r1
    tst	r1,r1
    bt	.LFUN_8c216d40_e8
    mov.l	@(48,r8),r0
    or	#1,r0
    mov.l	r0,@(48,r8)
    add	#-4,r15
    mov.w	.LFUN_8c216d40_218,r0
    add	r12,r0
    mov.l	@(r0,r6),r5
    mov	r2,r0
    mov.l	@(r0,r6),r6
    add	#32,r6
    mov.l	r14,@r15
    mov.l	.LFUN_8c216d40_250,r4
    mov	#16,r7
    jsr	@r10
    nop
    add	#4,r15
    mov.w	.LFUN_8c216d40_21a,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c216d40_188
.LFUN_8c216d40_e8:
    mov.l	.LFUN_8c216d40_228,r3
    mov	r9,r0
    shll2	r0
    mov.l	@(r0,r11),r1
    tst	r1,r1
    bt	.LFUN_8c216d40_150
    mov.l	@(48,r8),r0
    or	#2,r0
    mov.l	r0,@(48,r8)
    mov.w	.LFUN_8c216d40_21c,r0
    mov.l	@(r0,r3),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c216d40_12e
    mov.w	.LFUN_8c216d40_21e,r1
    add	r1,r3
    mov.l	@(0,r3),r7
    mov.l	@(0,r3),r1
    mov.l	@r1,r2
    mov.l	.LFUN_8c216d40_254,r1
    and	r1,r2
    mov.l	.LFUN_8c216d40_258,r1
    or	r1,r2
    mov.l	r2,@r7
    add	#-4,r15
    mov.l	@(0,r3),r5
    mov.l	@(4,r3),r6
    mov.l	r14,@r15
    mov.l	.LFUN_8c216d40_250,r4
    mov	#16,r7
    jsr	@r10
    nop
    add	#4,r15
    mov.w	.LFUN_8c216d40_21a,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c216d40_188
.LFUN_8c216d40_12e:
    add	#-4,r15
    mov	r9,r0
    shll2	r0
    mov.w	.LFUN_8c216d40_220,r1
    add	r12,r1
    mov.l	@(r0,r1),r5
    mov.l	@(r0,r11),r6
    add	#32,r6
    mov.l	r14,@r15
    mov.l	.LFUN_8c216d40_250,r4
    mov	#16,r7
    jsr	@r10
    nop
    add	#4,r15
    mov.w	.LFUN_8c216d40_21a,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c216d40_188
.LFUN_8c216d40_150:
    mov.l	.LFUN_8c216d40_228,r7
    mov	r9,r2
    shll2	r2
    mov.l	.LFUN_8c216d40_23c,r3
    add	#56,r3
    mov	r3,r0
    mov.l	@(r0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c216d40_18c
    mov.l	@(48,r8),r0
    or	#4,r0
    mov.l	r0,@(48,r8)
    add	#-4,r15
    mov.w	.LFUN_8c216d40_222,r0
    add	r7,r0
    mov.l	@(r0,r2),r5
    mov	r3,r0
    mov.l	@(r0,r2),r6
    add	#32,r6
    mov.l	r14,@r15
    mov.l	.LFUN_8c216d40_250,r4
    mov	#16,r7
    jsr	@r10
    nop
    add	#4,r15
    mov.w	.LFUN_8c216d40_21a,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c216d40_18c
.LFUN_8c216d40_188:
    bra	.LFUN_8c216d40_29a
    nop
.LFUN_8c216d40_18c:
    mov	r9,r0
    shll2	r0
    mov.l	.LFUN_8c216d40_228,r3
    mov.l	.LFUN_8c216d40_25c,r2
    mov	r2,r1
    add	#8,r1
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c216d40_1fc
    mov.l	@(48,r8),r0
    or	#8,r0
    mov.l	r0,@(48,r8)
    mov.l	@(60,r2),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c216d40_1d6
    mov.w	.LFUN_8c216d40_21e,r1
    add	r1,r3
    mov.l	@(0,r3),r7
    mov.l	@(0,r3),r1
    mov.l	@r1,r2
    mov.l	.LFUN_8c216d40_254,r1
    and	r1,r2
    mov.l	.LFUN_8c216d40_260,r1
    or	r1,r2
    mov.l	r2,@r7
    add	#-4,r15
    mov.l	@(0,r3),r5
    mov.l	@(4,r3),r6
    mov.l	r14,@r15
    mov.l	.LFUN_8c216d40_250,r4
    mov	#16,r7
    jsr	@r10
    nop
    add	#4,r15
    mov.w	.LFUN_8c216d40_21a,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c216d40_29a
.LFUN_8c216d40_1d6:
    add	#-4,r15
    mov	r9,r0
    shll2	r0
    mov.w	.LFUN_8c216d40_224,r1
    add	r12,r1
    mov.l	@(r0,r1),r5
    mov.w	.LFUN_8c216d40_226,r1
    add	r12,r1
    mov.l	@(r0,r1),r6
    add	#32,r6
    mov.l	r14,@r15
    mov.l	.LFUN_8c216d40_250,r4
    mov	#16,r7
    jsr	@r10
    nop
    add	#4,r15
    mov.w	.LFUN_8c216d40_21a,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c216d40_29a
.LFUN_8c216d40_1fc:
    mov	r9,r2
    shll2	r2
    mov.l	.LFUN_8c216d40_264,r3
    mov	r3,r0
    mov.l	@(r0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c216d40_2ac
    mov.l	@(48,r8),r0
    or	#16,r0
    mov.l	r0,@(48,r8)
    add	#-4,r15
    bra	.LFUN_8c216d40_280
    nop
.LFUN_8c216d40_216:
    .short	0x01fc
.LFUN_8c216d40_218:
    .short	0x0384
.LFUN_8c216d40_21a:
    .short	0x0100
.LFUN_8c216d40_21c:
    .short	0x0438
.LFUN_8c216d40_21e:
    .short	0x043c
.LFUN_8c216d40_220:
    .short	0x0394
.LFUN_8c216d40_222:
    .short	0x03a4
.LFUN_8c216d40_224:
    .short	0x03b4
.LFUN_8c216d40_226:
    .short	0x0404
.LFUN_8c216d40_228:
    .long	_kmiDeviceExtension
.LFUN_8c216d40_22c:
    .long	_DAT_8c316dcc
.LFUN_8c216d40_230:
    .long	_DAT_8c316f98
.LFUN_8c216d40_234:
    .long	_DAT_8c316f0c
.LFUN_8c216d40_238:
    .long	FUN_8c214800
.LFUN_8c216d40_23c:
    .long	_DAT_8c316e4c
.LFUN_8c216d40_240:
    .long	0xffd8000c
.LFUN_8c216d40_244:
    .long	0xa05f8008
.LFUN_8c216d40_248:
    .long	0xa05f8124
.LFUN_8c216d40_24c:
    .long	0x80000000
.LFUN_8c216d40_250:
    .long	0x10000000
.LFUN_8c216d40_254:
    .long	0xf0ffffff
.LFUN_8c216d40_258:
    .long	0x01000000
.LFUN_8c216d40_25c:
    .long	_DAT_8c316e8c
.LFUN_8c216d40_260:
    .long	0x03000000
.LFUN_8c216d40_264:
    .long	_DAT_8c316ea4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c216d40_280:
    mov.l	@(8,r14),r0
    mov.l	@(r0,r2),r5
    mov	r3,r0
    mov.l	@(r0,r2),r6
    add	#32,r6
    mov.l	r14,@r15
    mov.l	.LFUN_8c216d40_2c8,r4
    mov	#16,r7
    jsr	@r10
    nop
    mov.w	.LFUN_8c216d40_2c6,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c216d40_2ac
.LFUN_8c216d40_29a:
    mov	#0,r0
    bra	.LFUN_8c216d40_2ae
    nop
.LFUN_8c216d40_2a0:
    add	#1,r9
    mov	#3,r1
    cmp/gt	r1,r9
    bt	.LFUN_8c216d40_2ac
    bra	.LFUN_8c216d40_32
    nop
.LFUN_8c216d40_2ac:
    mov	#1,r0
.LFUN_8c216d40_2ae:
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
.LFUN_8c216d40_2c6:
    .short	0x0100
.LFUN_8c216d40_2c8:
    .long	0x10000000
    .balign 32
    .size FUN_8c216d40,.-FUN_8c216d40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c216ca0,"ax",@progbits
    .align 5
    .global FUN_8c216ca0
    .type FUN_8c216ca0,@function
FUN_8c216ca0:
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
    mov	#0,r12
    mov.l	.LFUN_8c216ca0_188,r11
    add	#20,r11
    mov.l	.LFUN_8c216ca0_18c,r2
    mov.l	.LFUN_8c216ca0_190,r3
    mov	r2,r0
    add	#56,r0
    mov.l	r0,@r14
    mov.l	.LFUN_8c216ca0_194,r13
    add	#60,r13
.LFUN_8c216ca0_28:
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r11),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c216ca0_3a
    mov.l	.LFUN_8c216ca0_198,r7
    mov.l	@(16,r7),r1
    tst	r1,r1
    bt	.LFUN_8c216ca0_3e
.LFUN_8c216ca0_3a:
    bra	.LFUN_8c216ca0_160
    nop
.LFUN_8c216ca0_3e:
    mov	#1,r9
    and	r12,r9
    mov.w	.LFUN_8c216ca0_184,r1
    mov.l	.LFUN_8c216ca0_19c,r10
    add	r1,r10
    mov	r9,r8
    add	#1,r8
    mov.l	@(8,r10),r1
    tst	r1,r8
    bt	.LFUN_8c216ca0_78
    add	#-8,r15
    mov.l	@(36,r2),r4
    mov.l	@(40,r2),r5
    mov.l	r9,@r15
    mov.l	@(44,r3),r1
    not	r1,r0
    and	#1,r0
    mov.l	r0,@(4,r15)
    mov.l	.LFUN_8c216ca0_1a0,r1
    mov	#0,r6
    mov	#1,r7
    jsr	@r1
    nop
    not	r8,r2
    mov.l	@(8,r10),r1
    mov	r2,r0
    and	r1,r0
    and	#3,r0
    mov.l	r0,@(8,r10)
.LFUN_8c216ca0_78:
    mov	#1,r1
    mov.l	.LFUN_8c216ca0_198,r0
    mov.l	r1,@(16,r0)
    mov	r12,r0
    shll2	r0
    mov	#4,r1
    mov.l	r1,@(r0,r11)
    mov.l	.LFUN_8c216ca0_19c,r1
    mov.l	@(8,r1),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c216ca0_9a
    mov.l	.LFUN_8c216ca0_1a4,r1
    mov	#2,r2
    mov.l	r2,@r1
    mov	#0,r2
    mov.l	r2,@r1
.LFUN_8c216ca0_9a:
    mov.l	.LFUN_8c216ca0_1a8,r3
    mov	#32,r2
    mul.l	r2,r9
    sts	macl,r1
    mov.l	@r14,r0
    mov.l	@(r0,r1),r1
    mov.l	r1,@r3
    add	#-12,r3
    sts	macl,r0
    mov.l	.LFUN_8c216ca0_19c,r2
    mov.l	.LFUN_8c216ca0_1ac,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r3
    mov.l	@(56,r2),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c216ca0_e0
    mov.l	@(36,r2),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c216ca0_d6
    mov.l	@(36,r2),r0
    and	#44,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c216ca0_d6
    mov.l	.LFUN_8c216ca0_1b0,r2
    mov.l	.LFUN_8c216ca0_1b4,r1
    mov.l	@r1,r1
    mov	r1,r0
    bra	.LFUN_8c216ca0_da
    nop
.LFUN_8c216ca0_d6:
    mov.l	.LFUN_8c216ca0_1b0,r2
    mov	r9,r0
.LFUN_8c216ca0_da:
    shll2	r0
    mov.l	@(r0,r13),r1
    mov.l	r1,@r2
.LFUN_8c216ca0_e0:
    mov.l	.LFUN_8c216ca0_1b8,r3
    mov.l	.LFUN_8c216ca0_1bc,r2
    mov.l	@(60,r2),r1
    mov.l	r1,@r3
    add	#-4,r3
    mov.l	@(56,r2),r1
    mov	#-16,r2
    and	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c216ca0_1c0,r2
    mov.l	.LFUN_8c216ca0_1c4,r1
    mov.l	@(60,r1),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	.LFUN_8c216ca0_19c,r7
    mov.l	.LFUN_8c216ca0_1c8,r3
    mov.l	@(0,r3),r1
    mov.l	r1,@r2
    add	#-32,r2
    mov.l	@(12,r3),r1
    mov.l	r1,@r2
    add	#-4,r2
    mov.l	@(20,r3),r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c216ca0_1cc,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	@(36,r7),r2
    mov	#-19,r1
    mov	r2,r0
    and	r1,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c216ca0_142
    mov.l	.LFUN_8c216ca0_1b4,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c216ca0_136
    mov.l	.LFUN_8c216ca0_1d0,r1
    mov.l	.LFUN_8c216ca0_194,r3
    mov.l	@(8,r3),r2
    mov.l	.LFUN_8c216ca0_1d4,r3
    bra	.LFUN_8c216ca0_13e
    nop
.LFUN_8c216ca0_136:
    mov.l	.LFUN_8c216ca0_1d0,r1
    mov.l	.LFUN_8c216ca0_194,r7
    mov.l	@(8,r7),r2
    mov.l	.LFUN_8c216ca0_1d8,r3
.LFUN_8c216ca0_13e:
    or	r3,r2
    mov.l	r2,@r1
.LFUN_8c216ca0_142:
    mov.l	.LFUN_8c216ca0_1dc,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c216ca0_1e0,r0
    mov.l	r1,@(0,r0)
    mov.l	.LFUN_8c216ca0_188,r1
    mov.l	r12,@(40,r1)
    mov.l	.LFUN_8c216ca0_1e4,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c216ca0_1e8,r2
    mov	#-1,r1
    mov.l	r1,@r2
    bra	.LFUN_8c216ca0_16c
    nop
    nop
.LFUN_8c216ca0_160:
    add	#1,r12
    mov	#3,r1
    cmp/gt	r1,r12
    bt	.LFUN_8c216ca0_16c
    bra	.LFUN_8c216ca0_28
    nop
.LFUN_8c216ca0_16c:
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
.LFUN_8c216ca0_184:
    .short	0x01bc
    nop
.LFUN_8c216ca0_188:
    .long	_DAT_8c316dcc
.LFUN_8c216ca0_18c:
    .long	_DAT_8c316ecc
.LFUN_8c216ca0_190:
    .long	_DAT_8c316ad0
.LFUN_8c216ca0_194:
    .long	_DAT_8c316d8c
.LFUN_8c216ca0_198:
    .long	_DAT_8c316c8c
.LFUN_8c216ca0_19c:
    .long	_kmiDeviceExtension
.LFUN_8c216ca0_1a0:
    .long	FUN_8c219940
.LFUN_8c216ca0_1a4:
    .long	0xa05f8008
.LFUN_8c216ca0_1a8:
    .long	0xa05f802c
.LFUN_8c216ca0_1ac:
    .long	_DAT_8c316f18
.LFUN_8c216ca0_1b0:
    .long	0xa05f8060
.LFUN_8c216ca0_1b4:
    .long	_DAT_8c2df660
.LFUN_8c216ca0_1b8:
    .long	0xa05f808c
.LFUN_8c216ca0_1bc:
    .long	_DAT_8c316c0c
.LFUN_8c216ca0_1c0:
    .long	0xa05f8068
.LFUN_8c216ca0_1c4:
    .long	_DAT_8c316d0c
.LFUN_8c216ca0_1c8:
    .long	_DAT_8c316d4c
.LFUN_8c216ca0_1cc:
    .long	_DAT_8c316f98
.LFUN_8c216ca0_1d0:
    .long	0xa05f80f4
.LFUN_8c216ca0_1d4:
    .long	0x00020000
.LFUN_8c216ca0_1d8:
    .long	0x00060000
.LFUN_8c216ca0_1dc:
    .long	0xffd8000c
.LFUN_8c216ca0_1e0:
    .long	_DAT_8c316fbc+28
.LFUN_8c216ca0_1e4:
    .long	_DAT_8c2df65c
.LFUN_8c216ca0_1e8:
    .long	0xa05f8014
    .balign 32
    .size FUN_8c216ca0,.-FUN_8c216ca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217220,"ax",@progbits
    .align 5
    .global FUN_8c217220
    .type FUN_8c217220,@function
FUN_8c217220:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217220_60,r2
    mov	#8,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c217220_64,r1
    mov.l	@(56,r1),r0
    or	#2,r0
    mov.l	r0,@(56,r1)
    mov.l	.LFUN_8c217220_68,r2
    mov.l	@(56,r2),r1
    add	#1,r1
    mov.l	r1,@(56,r2)
    mov.l	.LFUN_8c217220_6c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c217220_52
    mov.l	.LFUN_8c217220_70,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c217220_52
    mov.l	.LFUN_8c217220_74,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c217220_78,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c217220_46
    mov	#1,r0
    bra	.LFUN_8c217220_54
    nop
.LFUN_8c217220_46:
    mov.l	.LFUN_8c217220_7c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c217220_68,r2
    mov	#0,r1
    mov.l	r1,@(60,r2)
.LFUN_8c217220_52:
    mov	#0,r0
.LFUN_8c217220_54:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217220_60:
    .long	0xa05f6900
.LFUN_8c217220_64:
    .long	_DAT_8c316d0c
.LFUN_8c217220_68:
    .long	_DAT_8c316dcc
.LFUN_8c217220_6c:
    .long	FUN_8c216920
.LFUN_8c217220_70:
    .long	FUN_8c2169e0
.LFUN_8c217220_74:
    .long	FUN_8c216c20
.LFUN_8c217220_78:
    .long	FUN_8c216d40
.LFUN_8c217220_7c:
    .long	FUN_8c216ca0
    .size FUN_8c217220,.-FUN_8c217220
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2172a0,"ax",@progbits
    .align 5
    .global FUN_8c2172a0
    .type FUN_8c2172a0,@function
FUN_8c2172a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2172a0_c0,r3
    mov.l	.LFUN_8c2172a0_c4,r2
    mov.l	@(44,r2),r1
    mov	r1,r0
    shll2	r0
    mov	r2,r7
    add	#20,r7
    mov.l	@(r0,r7),r0
    cmp/eq	#-1,r0
    bt	.LFUN_8c2172a0_a2
    mov.w	.LFUN_8c2172a0_bc,r0
    mov.l	@(r0,r3),r1
    tst	r1,r1
    bf	.LFUN_8c2172a0_34
    mov.w	.LFUN_8c2172a0_be,r1
    add	r3,r1
    mov.l	@(56,r1),r0
    or	#32,r0
    mov.l	r0,@(56,r1)
    mov.l	@(44,r2),r1
    mov	r1,r0
    shll2	r0
    mov	#3,r1
    mov.l	r1,@(r0,r7)
.LFUN_8c2172a0_34:
    mov.l	.LFUN_8c2172a0_c0,r1
    mov.l	@(8,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2172a0_46
    mov.l	.LFUN_8c2172a0_c8,r1
    mov.l	@r1,r6
    bra	.LFUN_8c2172a0_56
    nop
.LFUN_8c2172a0_46:
    mov.l	.LFUN_8c2172a0_c4,r1
    mov.l	@(44,r1),r0
    and	#1,r0
    mov	#32,r1
    mul.l	r1,r0
    sts	macl,r0
    mov.l	.LFUN_8c2172a0_cc,r1
    mov.l	@(r0,r1),r6
.LFUN_8c2172a0_56:
    mov.l	.LFUN_8c2172a0_c4,r3
    mov.l	@(44,r3),r0
    and	#1,r0
    shll2	r0
    mov.l	.LFUN_8c2172a0_d0,r2
    mov.l	.LFUN_8c2172a0_c8,r1
    mov.l	@r1,r1
    mov.l	r1,@(r0,r2)
    mov.l	.LFUN_8c2172a0_d4,r7
    mov.l	@(52,r7),r2
    mov.l	.LFUN_8c2172a0_d8,r1
    and	r1,r2
    mov.l	@(44,r3),r0
    and	#1,r0
    mov	#32,r1
    mul.l	r1,r0
    sts	macl,r0
    mov.l	.LFUN_8c2172a0_dc,r1
    mov.l	@(r0,r1),r1
    mov	r6,r3
    sub	r1,r3
    mov	r3,r1
    mov.l	.LFUN_8c2172a0_e0,r3
    and	r3,r1
    add	r1,r1
    or	r1,r2
    mov.l	r2,@(60,r7)
    mov.l	.LFUN_8c2172a0_e4,r7
    mov.l	.LFUN_8c2172a0_e8,r1
    add	r1,r6
    mov	#0,r2
    mov	#47,r3
.LFUN_8c2172a0_96:
    mov.l	@r7+,r1
    mov.l	r1,@r6
    add	#4,r6
    add	#1,r2
    cmp/hi	r3,r2
    bf	.LFUN_8c2172a0_96
.LFUN_8c2172a0_a2:
    mov.l	.LFUN_8c2172a0_ec,r2
    mov	#0,r1
    mov.l	r1,@(20,r2)
    mov.l	.LFUN_8c2172a0_f0,r3
    mov.l	.LFUN_8c2172a0_f4,r2
    mov.l	@(8,r3),r1
    mov.l	@r2,r2
    sub	r2,r1
    mov.l	r1,@(12,r3)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2172a0_bc:
    .short	0x037c
.LFUN_8c2172a0_be:
    .short	0x027c
.LFUN_8c2172a0_c0:
    .long	_kmiDeviceExtension
.LFUN_8c2172a0_c4:
    .long	_DAT_8c316dcc
.LFUN_8c2172a0_c8:
    .long	0xa05f8138
.LFUN_8c2172a0_cc:
    .long	_DAT_8c316f1c
.LFUN_8c2172a0_d0:
    .long	_DAT_8c316fbc
.LFUN_8c2172a0_d4:
    .long	_DAT_8c316c0c
.LFUN_8c2172a0_d8:
    .long	0xff000000
.LFUN_8c2172a0_dc:
    .long	_DAT_8c316f18
.LFUN_8c2172a0_e0:
    .long	0x007ffffc
.LFUN_8c2172a0_e4:
    .long	_DAT_8c316b38
.LFUN_8c2172a0_e8:
    .long	0xa5000000
.LFUN_8c2172a0_ec:
    .long	_DAT_8c316c8c
.LFUN_8c2172a0_f0:
    .long	_DAT_8c316fbc+28
.LFUN_8c2172a0_f4:
    .long	0xffd8000c
    .balign 32
    .size FUN_8c2172a0,.-FUN_8c2172a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2173a0,"ax",@progbits
    .align 5
    .global FUN_8c2173a0
    .type FUN_8c2173a0,@function
FUN_8c2173a0:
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
    mov	r4,r0
    tst	r0,r0
    bt	.LFUN_8c2173a0_40
    cmp/eq	#1,r0
    bt	.LFUN_8c2173a0_c0
    bra	.LFUN_8c2173a0_138
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2173a0_40:
    mov	#0,r8
    mov	#32,r10
    mov.l	.LFUN_8c2173a0_15c,r13
    mov	r13,r9
    add	#16,r9
    mov.w	.LFUN_8c2173a0_152,r12
    mov	r13,r0
    add	#4,r0
    mov.l	r0,@r14
    mov.l	.LFUN_8c2173a0_160,r11
.LFUN_8c2173a0_54:
    mul.l	r10,r8
    sts	macl,r0
    mov.l	@(r0,r9),r3
    add	r12,r3
    mov	r13,r1
    add	#0,r1
    mov.w	.LFUN_8c2173a0_154,r2
    mov.l	@(r0,r1),r1
    add	r2,r1
    cmp/hs	r1,r3
    bt	.LFUN_8c2173a0_8a
    sts	macl,r2
    mov.l	@(r0,r9),r1
    add	r12,r1
    mov	r9,r0
    mov.l	r1,@(r0,r2)
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r9),r1
    mov.w	.LFUN_8c2173a0_156,r2
    add	r2,r1
    mov.l	@r14,r0
    mov.l	r1,@(r0,r3)
    mov	#0,r1
    mov.l	r1,@(20,r11)
    bra	.LFUN_8c2173a0_98
    nop
.LFUN_8c2173a0_8a:
    mov.l	@(20,r11),r1
    tst	r1,r1
    bt	.LFUN_8c2173a0_98
    mov.l	.LFUN_8c2173a0_164,r1
    mov	#3,r4
    jsr	@r1
    nop
.LFUN_8c2173a0_98:
    add	#1,r8
    mov	#1,r1
    cmp/gt	r1,r8
    bf	.LFUN_8c2173a0_54
    bra	.LFUN_8c2173a0_138
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2173a0_c0:
    mov	#0,r8
    mov	#32,r10
    mov.l	.LFUN_8c2173a0_15c,r13
    mov	r13,r9
    add	#4,r9
    mov.w	.LFUN_8c2173a0_158,r11
    mov.l	.LFUN_8c2173a0_160,r12
    mov	r13,r1
    add	#16,r1
    mov.l	r1,@(4,r14)
.LFUN_8c2173a0_d4:
    mul.l	r10,r8
    sts	macl,r0
    mov.l	@(r0,r9),r3
    add	r11,r3
    mov	r13,r1
    add	#12,r1
    mov.w	.LFUN_8c2173a0_15a,r2
    mov.l	@(r0,r1),r1
    add	r2,r1
    cmp/hi	r1,r3
    bf	.LFUN_8c2173a0_120
    mov	r8,r2
    shll2	r2
    mov.l	@(r0,r9),r1
    add	r11,r1
    mov.l	.LFUN_8c2173a0_168,r0
    mov.l	@(r0,r2),r2
    cmp/hs	r1,r2
    bt	.LFUN_8c2173a0_114
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r9),r1
    add	r11,r1
    mov	r9,r0
    mov.l	r1,@(r0,r2)
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r9),r1
    mov.w	.LFUN_8c2173a0_154,r2
    add	r2,r1
    mov.l	@(4,r14),r0
    mov.l	r1,@(r0,r3)
.LFUN_8c2173a0_114:
    mov	#0,r1
    mov.l	r1,@(16,r12)
    bra	.LFUN_8c2173a0_130
    nop
    nop
    nop
.LFUN_8c2173a0_120:
    mov.l	@(16,r12),r2
    mov	#10,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c2173a0_130
    mov.l	.LFUN_8c2173a0_164,r1
    mov	#3,r4
    jsr	@r1
    nop
.LFUN_8c2173a0_130:
    add	#1,r8
    mov	#1,r1
    cmp/gt	r1,r8
    bf	.LFUN_8c2173a0_d4
.LFUN_8c2173a0_138:
    mov	#0,r0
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
.LFUN_8c2173a0_152:
    .short	0x2000
.LFUN_8c2173a0_154:
    .short	0xff40
.LFUN_8c2173a0_156:
    .short	0x00c0
.LFUN_8c2173a0_158:
    .short	0xf800
.LFUN_8c2173a0_15a:
    .short	0x0140
.LFUN_8c2173a0_15c:
    .long	_DAT_8c316f0c
.LFUN_8c2173a0_160:
    .long	_DAT_8c316f98
.LFUN_8c2173a0_164:
    .long	FUN_8c2114e0
.LFUN_8c2173a0_168:
    .long	_DAT_8c316fbc
    .balign 32
    .size FUN_8c2173a0,.-FUN_8c2173a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2171a0,"ax",@progbits
    .align 5
    .global FUN_8c2171a0
    .type FUN_8c2171a0,@function
FUN_8c2171a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2171a0_44,r2
    mov	#4,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2171a0_48,r3
    mov.l	@(32,r3),r1
    add	#1,r1
    mov.l	r1,@(32,r3)
    mov.l	.LFUN_8c2171a0_4c,r1
    mov.l	@(44,r1),r2
    mov	r2,r0
    shll2	r0
    add	#20,r1
    mov	#-3,r2
    mov.l	r2,@(r0,r1)
    mov.l	.LFUN_8c2171a0_50,r1
    mov.l	@(52,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c2171a0_38
    mov.l	@(20,r3),r1
    add	#1,r1
    mov.l	r1,@(20,r3)
    mov.l	.LFUN_8c2171a0_54,r1
    mov	#0,r4
    jsr	@r1
    nop
.LFUN_8c2171a0_38:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2171a0_44:
    .long	0xa05f6908
.LFUN_8c2171a0_48:
    .long	_DAT_8c316f98
.LFUN_8c2171a0_4c:
    .long	_DAT_8c316dcc
.LFUN_8c2171a0_50:
    .long	_DAT_8c316f0c
.LFUN_8c2171a0_54:
    .long	FUN_8c2173a0
    .balign 32
    .size FUN_8c2171a0,.-FUN_8c2171a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217200,"ax",@progbits
    .align 5
    .global FUN_8c217200
    .type FUN_8c217200,@function
FUN_8c217200:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217200_38,r2
    mov	#8,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c217200_3c,r2
    mov.l	@(28,r2),r1
    add	#1,r1
    mov.l	r1,@(28,r2)
    mov.l	.LFUN_8c217200_40,r1
    mov.l	@(52,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c217200_2a
    mov.l	@(16,r2),r1
    add	#1,r1
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c217200_44,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c217200_2a:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217200_38:
    .long	0xa05f6908
.LFUN_8c217200_3c:
    .long	_DAT_8c316f98
.LFUN_8c217200_40:
    .long	_DAT_8c316f0c
.LFUN_8c217200_44:
    .long	FUN_8c2173a0
    .balign 32
    .size FUN_8c217200,.-FUN_8c217200
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2175e0,"ax",@progbits
    .align 5
    .global FUN_8c2175e0
    .type FUN_8c2175e0,@function
FUN_8c2175e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2175e0_2c,r2
    mov	#2,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2175e0_30,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2175e0_1a
    mov.l	.LFUN_8c2175e0_34,r1
    mov.l	@(56,r1),r0
    or	#16,r0
    mov.l	r0,@(56,r1)
.LFUN_8c2175e0_1a:
    mov.l	.LFUN_8c2175e0_30,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2175e0_2c:
    .long	0xa05f6908
.LFUN_8c2175e0_30:
    .long	_DAT_8c2df65c
.LFUN_8c2175e0_34:
    .long	_DAT_8c316d0c
    .balign 32
    .size FUN_8c2175e0,.-FUN_8c2175e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2172a0_us,"ax",@progbits
    .align 5
    .global FUN_8c2172a0_us
    .type FUN_8c2172a0_us,@function
FUN_8c2172a0_us:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2172a0_us_1b8,r1
    mov.l	@r1,r8
    mov	#8,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2172a0_us_2e
    mov.l	.LFUN_8c2172a0_us_1bc,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_2e
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_2e:
    mov	#32,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2172a0_us_48
    mov.l	.LFUN_8c2172a0_us_1c4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_48
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_48:
    mov	#4,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2172a0_us_62
    mov.l	.LFUN_8c2172a0_us_1c8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_62
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_62:
    mov.l	.LFUN_8c2172a0_us_1cc,r1
    tst	r1,r8
    bt	.LFUN_8c2172a0_us_7a
    mov.l	.LFUN_8c2172a0_us_1d0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_7a
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_7a:
    mov	#64,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2172a0_us_94
    mov.l	.LFUN_8c2172a0_us_1d4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_94
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_94:
    mov.w	.LFUN_8c2172a0_us_1b0,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2172a0_us_ae
    mov.l	.LFUN_8c2172a0_us_1d8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_ae
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_ae:
    mov.w	.LFUN_8c2172a0_us_1b2,r1
    tst	r1,r8
    bt	.LFUN_8c2172a0_us_c6
    mov.l	.LFUN_8c2172a0_us_1dc,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_c6
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_c6:
    mov.w	.LFUN_8c2172a0_us_1b4,r1
    tst	r1,r8
    bt	.LFUN_8c2172a0_us_de
    mov.l	.LFUN_8c2172a0_us_1e0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_de
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_de:
    mov.w	.LFUN_8c2172a0_us_1b6,r1
    tst	r1,r8
    bt	.LFUN_8c2172a0_us_f6
    mov.l	.LFUN_8c2172a0_us_1e4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_f6
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_f6:
    mov.l	.LFUN_8c2172a0_us_1e8,r1
    tst	r1,r8
    bt	.LFUN_8c2172a0_us_10e
    mov.l	.LFUN_8c2172a0_us_1ec,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_10e
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_10e:
    mov.l	.LFUN_8c2172a0_us_1f0,r1
    mov.l	@r1,r8
    mov	#4,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2172a0_us_12c
    mov.l	.LFUN_8c2172a0_us_1f4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_12c
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_12c:
    mov	#8,r1
    and	r8,r1
    tst	r1,r1
    bt	.LFUN_8c2172a0_us_146
    mov.l	.LFUN_8c2172a0_us_1f8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_146
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_146:
    mov	r8,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_160
    mov.l	.LFUN_8c2172a0_us_1fc,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2172a0_us_160
    mov.l	.LFUN_8c2172a0_us_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.LFUN_8c2172a0_us_160:
    mov	#0,r8
    mov.l	.LFUN_8c2172a0_us_200,r9
    mov.l	.LFUN_8c2172a0_us_204,r10
    mov	r10,r11
    add	#60,r11
    mov.l	.LFUN_8c2172a0_us_208,r12
.LFUN_8c2172a0_us_16c:
    mov	#1,r1
    mov	r1,r2
    shld	r8,r2
    mov.l	@(56,r9),r1
    tst	r1,r2
    bt	.LFUN_8c2172a0_us_192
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
.LFUN_8c2172a0_us_192:
    add	#1,r8
    mov	#9,r1
    cmp/gt	r1,r8
    bf	.LFUN_8c2172a0_us_16c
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
.LFUN_8c2172a0_us_1b0:
    .short	0x0080
.LFUN_8c2172a0_us_1b2:
    .short	0x0100
.LFUN_8c2172a0_us_1b4:
    .short	0x0200
.LFUN_8c2172a0_us_1b6:
    .short	0x0400
.LFUN_8c2172a0_us_1b8:
    .long	0xa05f6900
.LFUN_8c2172a0_us_1bc:
    .long	FUN_8c217220
.LFUN_8c2172a0_us_1c0:
    .long	FUN_8c2114e0
.LFUN_8c2172a0_us_1c4:
    .long	FUN_8c216760
.LFUN_8c2172a0_us_1c8:
    .long	FUN_8c2166a0
.LFUN_8c2172a0_us_1cc:
    .long	0x00080000
.LFUN_8c2172a0_us_1d0:
    .long	FUN_8c2162e0
.LFUN_8c2172a0_us_1d4:
    .long	FUN_8c2168e0
.LFUN_8c2172a0_us_1d8:
    .long	FUN_8c2167a0
.LFUN_8c2172a0_us_1dc:
    .long	FUN_8c216460
.LFUN_8c2172a0_us_1e0:
    .long	FUN_8c216820
.LFUN_8c2172a0_us_1e4:
    .long	FUN_8c216860
.LFUN_8c2172a0_us_1e8:
    .long	0x00200000
.LFUN_8c2172a0_us_1ec:
    .long	FUN_8c216520
.LFUN_8c2172a0_us_1f0:
    .long	0xa05f6908
.LFUN_8c2172a0_us_1f4:
    .long	FUN_8c2171a0
.LFUN_8c2172a0_us_1f8:
    .long	FUN_8c217200
.LFUN_8c2172a0_us_1fc:
    .long	FUN_8c2175e0
.LFUN_8c2172a0_us_200:
    .long	_DAT_8c316d0c
.LFUN_8c2172a0_us_204:
    .long	_DAT_8c316c8c
.LFUN_8c2172a0_us_208:
    .long	FUN_8c219f34
    .balign 32
    .size FUN_8c2172a0_us,.-FUN_8c2172a0_us
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217840,"ax",@progbits
    .align 5
    .global FUN_8c217840
    .type FUN_8c217840,@function
FUN_8c217840:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r0
    shll2	r0
    add	r0,r0
    mov.l	.LFUN_8c217840_28,r1
    mov	r1,r2
    add	#56,r2
    add	#60,r1
    mov.l	@(r0,r1),r4
    mov.l	@(r0,r2),r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217840_28:
    .long	_DAT_8c316c8c
    .balign 32, 0
    .size FUN_8c217840,.-FUN_8c217840
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217520,"ax",@progbits
    .align 5
    .global FUN_8c217520
    .type FUN_8c217520,@function
FUN_8c217520:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217520_14,r1
    add	r1,r4
    mov.l	r5,@(0,r4)
    mov	#1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217520_14:
    .long	0xa05f8000
    .balign 32
    .size FUN_8c217520,.-FUN_8c217520
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217620,"ax",@progbits
    .align 5
    .global FUN_8c217620
    .type FUN_8c217620,@function
FUN_8c217620:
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
    mov	r5,r8
    mov	r6,r12
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov	#31,r1
    and	r9,r1
    tst	r1,r1
    bf	.LFUN_8c217620_c0
    mov	#31,r1
    and	r8,r1
    tst	r1,r1
    bf	.LFUN_8c217620_c0
    tst	r0,r0
    bf	.LFUN_8c217620_c0
    mov.l	.LFUN_8c217620_ec,r1
    mov	r8,r4
    mov	r12,r5
    jsr	@r1
    nop
    mov	#-32,r1
    mov	r12,r10
    and	r1,r10
    tst	r10,r10
    bt	.LFUN_8c217620_80
    mov	r14,r11
    mov.w	.LFUN_8c217620_ea,r13
.LFUN_8c217620_4e:
    add	#-4,r15
    mov.l	r11,@r15
    mov.l	.LFUN_8c217620_f0,r4
    add	r9,r4
    mov	r8,r5
    mov	r10,r6
    mov	#24,r7
    mov.l	.LFUN_8c217620_f4,r1
    jsr	@r1
    nop
    add	#4,r15
    cmp/eq	r13,r0
    bt	.LFUN_8c217620_4e
    mov.l	.LFUN_8c217620_f8,r1
    mov.l	@r14,r2
    mov.l	@r2,r2
    mov.l	r2,@(52,r1)
    bra	.LFUN_8c217620_86
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c217620_80:
    mov.l	.LFUN_8c217620_f8,r2
    mov	#0,r1
    mov.l	r1,@(52,r2)
.LFUN_8c217620_86:
    mov	r12,r0
    and	#31,r0
    tst	r0,r0
    bt	.LFUN_8c217620_a2
    add	r10,r9
    add	r10,r8
    mov.l	.LFUN_8c217620_fc,r1
    mov.l	.LFUN_8c217620_100,r2
    mov	r9,r4
    add	r1,r4
    mov	r8,r5
    mov	r0,r6
    jsr	@r2
    nop
.LFUN_8c217620_a2:
    mov.l	.LFUN_8c217620_f8,r1
    mov.l	@(56,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c217620_d0
    mov.l	@(52,r1),r4
    mov.l	.LFUN_8c217620_104,r1
    jsr	@r1
    nop
    bra	.LFUN_8c217620_d0
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c217620_c0:
    mov.l	.LFUN_8c217620_fc,r1
    mov.l	.LFUN_8c217620_100,r2
    mov	r9,r4
    add	r1,r4
    mov	r8,r5
    mov	r12,r6
    jsr	@r2
    nop
.LFUN_8c217620_d0:
    mov	#1,r0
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
.LFUN_8c217620_ea:
    .short	0x0100
.LFUN_8c217620_ec:
    .long	FUN_8c2178c0
.LFUN_8c217620_f0:
    .long	0x11000000
.LFUN_8c217620_f4:
    .long	FUN_8c214800
.LFUN_8c217620_f8:
    .long	_DAT_8c316e8c
.LFUN_8c217620_fc:
    .long	0xa4000000
.LFUN_8c217620_100:
    .long	_kmiMemCopy4
.LFUN_8c217620_104:
    .long	FUN_8c215020
    .balign 32
    .size FUN_8c217620,.-FUN_8c217620
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217b00,"ax",@progbits
    .align 5
    .global FUN_8c217b00
    .type FUN_8c217b00,@function
FUN_8c217b00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r9
    mov	#0,r8
    cmp/hs	r10,r8
    bt	.LFUN_8c217b00_32
    mov.l	.LFUN_8c217b00_44,r11
.LFUN_8c217b00_1a:
    mov	r8,r0
    shll2	r0
    add	r0,r0
    mov	r0,r1
    add	r9,r1
    mov.l	@(4,r1),r5
    mov.l	@(r0,r9),r4
    jsr	@r11
    nop
    add	#1,r8
    cmp/hs	r10,r8
    bf	.LFUN_8c217b00_1a
.LFUN_8c217b00_32:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c217b00_44:
    .long	FUN_8c217520
    .balign 32
    .size FUN_8c217b00,.-FUN_8c217b00
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217860,"ax",@progbits
    .align 5
    .global FUN_8c217860
    .type FUN_8c217860,@function
FUN_8c217860:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov.l	.LFUN_8c217860_34,r3
    and	#7,r0
    shll16	r0
    shll8	r0
    mov.l	r0,@(52,r3)
    tst	r6,r6
    bt	.LFUN_8c217860_1c
    mov.l	@(52,r3),r1
    mov.l	.LFUN_8c217860_38,r2
    or	r2,r1
    mov.l	r1,@(52,r3)
.LFUN_8c217860_1c:
    tst	r5,r5
    bt	.LFUN_8c217860_2a
    mov.l	.LFUN_8c217860_34,r1
    mov.l	@(52,r1),r2
    mov.l	.LFUN_8c217860_3c,r3
    or	r3,r2
    mov.l	r2,@(52,r1)
.LFUN_8c217860_2a:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217860_34:
    .long	_DAT_8c316c0c
.LFUN_8c217860_38:
    .long	0x10000000
.LFUN_8c217860_3c:
    .long	0x08000000
    .size FUN_8c217860,.-FUN_8c217860
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217c60,"ax",@progbits
    .align 5
    .global FUN_8c217c60
    .type FUN_8c217c60,@function
FUN_8c217c60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r5,r3
    mov.l	.LFUN_8c217c60_24,r1
    tst	r1,r4
    bt	.LFUN_8c217c60_18
    mov	r3,r2
    shll2	r2
    mov.l	.LFUN_8c217c60_28,r1
    mov	r1,r0
    mov.l	r6,@(r0,r2)
    add	#1,r3
.LFUN_8c217c60_18:
    mov	r3,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217c60_24:
    .long	0x01000000
.LFUN_8c217c60_28:
    .long	_DAT_8c316b38
    .balign 32
    .size FUN_8c217c60,.-FUN_8c217c60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217ca0,"ax",@progbits
    .align 5
    .global FUN_8c217ca0
    .type FUN_8c217ca0,@function
FUN_8c217ca0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r5,r7
    mov.l	.LFUN_8c217ca0_48,r1
    tst	r1,r4
    bt	.LFUN_8c217ca0_3c
    mov.l	.LFUN_8c217ca0_4c,r1
    tst	r1,r4
    bt	.LFUN_8c217ca0_20
    mov	r7,r2
    shll2	r2
    mov.l	.LFUN_8c217ca0_50,r1
    mov	r1,r0
    mov.l	r6,@(r0,r2)
    bra	.LFUN_8c217ca0_3a
    nop
.LFUN_8c217ca0_20:
    mov	r7,r3
    shll2	r3
    mov.l	.LFUN_8c217ca0_50,r2
    mov.l	.LFUN_8c217ca0_54,r1
    and	r6,r1
    mov	r2,r0
    mov.l	r1,@(r0,r3)
    add	#1,r7
    mov	r7,r3
    shll2	r3
    mov	r6,r1
    shll16	r1
    mov.l	r1,@(r0,r3)
.LFUN_8c217ca0_3a:
    add	#1,r7
.LFUN_8c217ca0_3c:
    mov	r7,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217ca0_48:
    .long	0x02000000
.LFUN_8c217ca0_4c:
    .long	0x00400000
.LFUN_8c217ca0_50:
    .long	_DAT_8c316b38
.LFUN_8c217ca0_54:
    .long	0xffff0000
    .balign 32
    .size FUN_8c217ca0,.-FUN_8c217ca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c217d00,"ax",@progbits
    .align 5
    .global FUN_8c217d00
    .type FUN_8c217d00,@function
FUN_8c217d00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r5,r3
    mov.l	.LFUN_8c217d00_2c,r1
    tst	r1,r4
    bt	.LFUN_8c217d00_20
    mov	r3,r2
    shll2	r2
    mov.l	.LFUN_8c217d00_30,r1
    mov	r1,r0
    mov.l	r6,@(r0,r2)
    add	#1,r3
    mov	r3,r2
    shll2	r2
    mov.l	r7,@(r0,r2)
    add	#1,r3
.LFUN_8c217d00_20:
    mov	r3,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217d00_2c:
    .long	0x02000000
.LFUN_8c217d00_30:
    .long	_DAT_8c316b38
    .balign 32
    .size FUN_8c217d00,.-FUN_8c217d00
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2196c0,"ax",@progbits
    .align 5
    .global FUN_8c2196c0
    .type FUN_8c2196c0,@function
FUN_8c2196c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2196c0_48,r3
    mov.l	.LFUN_8c2196c0_4c,r2
    mov.l	@(56,r2),r1
    mov	r1,r7
    shll2	r7
    mov.l	@(60,r2),r1
    shll2	r1
    mov	r3,r0
    mov.l	@(r0,r7),r2
    mov.l	@(r0,r1),r1
    mov	r2,r7
    add	r1,r7
    mov.l	.LFUN_8c2196c0_50,r2
    mov.l	@(0,r2),r1
    shll2	r1
    mov.l	@(r0,r1),r1
    add	r1,r7
    mov.l	@(4,r2),r1
    shll2	r1
    mov.l	@(r0,r1),r1
    add	r1,r7
    mov.l	@(8,r2),r1
    shll2	r1
    mov.l	@(r0,r1),r1
    add	r1,r7
    shll2	r4
    mul.l	r4,r7
    sts	macl,r7
    mov	r7,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2196c0_48:
    .long	_DAT_8c264cd0
.LFUN_8c2196c0_4c:
    .long	_DAT_8c316f0c
.LFUN_8c2196c0_50:
    .long	_DAT_8c316f4c
    .balign 32
    .size FUN_8c2196c0,.-FUN_8c2196c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c219720,"ax",@progbits
    .align 5
    .global FUN_8c219720
    .type FUN_8c219720,@function
FUN_8c219720:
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
    mov	r5,r11
    mov	r6,r9
    mov	#32,r8
    mul.l	r8,r9
    sts	macl,r0
    mov.l	.LFUN_8c219720_100,r13
    mov	r13,r1
    add	#0,r1
    mov.l	@(r0,r1),r5
    mov.l	.LFUN_8c219720_104,r10
    mov.w	.LFUN_8c219720_f0,r4
    jsr	@r10
    nop
    mul.l	r8,r9
    sts	macl,r0
    mov	r13,r1
    add	#4,r1
    mov.l	@(r0,r1),r5
    mov.w	.LFUN_8c219720_f2,r4
    jsr	@r10
    nop
    mul.l	r8,r9
    sts	macl,r0
    mov	r13,r1
    add	#12,r1
    mov.l	@(r0,r1),r5
    mov.w	.LFUN_8c219720_f4,r4
    jsr	@r10
    nop
    mul.l	r8,r9
    sts	macl,r0
    mov	r13,r1
    add	#16,r1
    mov.l	@(r0,r1),r5
    mov.w	.LFUN_8c219720_f6,r4
    jsr	@r10
    nop
    mov	r11,r7
    add	#-1,r7
    shll16	r7
    add	#-1,r7
    add	r12,r7
    mov.w	.LFUN_8c219720_f8,r4
    mov	r7,r5
    jsr	@r10
    nop
    mov.l	@(56,r13),r0
    mov	#3,r7
    and	r0,r7
    mov.l	@(60,r13),r1
    mov	#3,r0
    and	r0,r1
    shll2	r1
    shll2	r1
    or	r1,r7
    mov.l	.LFUN_8c219720_108,r8
    mov.l	.LFUN_8c219720_10c,r3
    mov.l	@(0,r3),r1
    and	r0,r1
    shll8	r1
    or	r1,r7
    mov.l	@(4,r3),r1
    mov	#3,r2
    and	r1,r2
    mov	#12,r1
    shld	r1,r2
    mov	r2,r1
    or	r1,r7
    mov.l	@(4,r8),r1
    mov	r1,r0
    cmp/eq	#6,r0
    bf	.LFUN_8c219720_bc
    mov.l	@(52,r13),r1
    mov	#1,r2
    and	r1,r2
    mov	#20,r1
    shld	r1,r2
    mov	r2,r1
    or	r1,r7
    mov.l	@(8,r3),r1
    mov	#3,r2
    and	r2,r1
    bra	.LFUN_8c219720_c4
    nop
.LFUN_8c219720_bc:
    mov.l	.LFUN_8c219720_100,r1
    mov.l	@(52,r1),r1
    mov	#1,r0
    and	r0,r1
.LFUN_8c219720_c4:
    shll16	r1
    or	r1,r7
    mov.l	.LFUN_8c219720_104,r8
    mov.w	.LFUN_8c219720_fa,r4
    mov	r7,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c219720_110,r5
    mov.w	.LFUN_8c219720_fc,r4
    jsr	@r8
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
.LFUN_8c219720_f0:
    .short	0x0124
.LFUN_8c219720_f2:
    .short	0x012c
.LFUN_8c219720_f4:
    .short	0x0128
.LFUN_8c219720_f6:
    .short	0x0130
.LFUN_8c219720_f8:
    .short	0x013c
.LFUN_8c219720_fa:
    .short	0x0140
.LFUN_8c219720_fc:
    .short	0x0144
    nop
.LFUN_8c219720_100:
    .long	_DAT_8c316f0c
.LFUN_8c219720_104:
    .long	FUN_8c217520
.LFUN_8c219720_108:
    .long	_kmiDeviceExtension
.LFUN_8c219720_10c:
    .long	_DAT_8c316f4c
.LFUN_8c219720_110:
    .long	0x80000000
    .balign 32
    .size FUN_8c219720,.-FUN_8c219720
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c219940,"ax",@progbits
    .align 5
    .global FUN_8c219940
    .type FUN_8c219940,@function
FUN_8c219940:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-108,r15
    add	#-104,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    mov	r6,r10
    mov.w	.LFUN_8c219940_1e8,r0
    add	r14,r0
    mov.l	@(56,r0),r11
    mov	#0,r1
    mov.l	r1,@(16,r0)
    mov.l	.LFUN_8c219940_1f4,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    movt	r3
    mov.w	.LFUN_8c219940_1ea,r0
    mov.l	r3,@(r0,r14)
    mov.l	.LFUN_8c219940_1f8,r1
    mov.l	@(20,r1),r1
    tst	r1,r1
    bf	.LFUN_8c219940_42
    mov.l	.LFUN_8c219940_1fc,r1
    mov	r11,r6
    jsr	@r1
    nop
.LFUN_8c219940_42:
    mul.l	r8,r9
    sts	macl,r5
    mov.w	.LFUN_8c219940_1ec,r0
    mov.l	r5,@(r0,r14)
    mov	#24,r1
    mul.l	r1,r5
    sts	macl,r4
    mov	#32,r6
    mul.l	r6,r11
    sts	macl,r0
    mov.l	.LFUN_8c219940_200,r8
    mov.l	.LFUN_8c219940_204,r3
    mov	r3,r7
    add	#56,r7
    mul.l	r4,r10
    sts	macl,r2
    mov.l	@(r0,r7),r1
    add	r1,r2
    mov.w	.LFUN_8c219940_1ee,r0
    mov.l	r2,@(r0,r14)
    mov.l	@(8,r8),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c219940_b0
    mov.l	@(44,r3),r1
    tst	r1,r1
    bt	.LFUN_8c219940_b0
    mul.l	r6,r11
    sts	macl,r0
    shll2	r4
    mov.l	@(r0,r7),r2
    mov	r3,r1
    add	#52,r1
    mov.l	@(r0,r1),r5
    mov.l	.LFUN_8c219940_208,r1
    add	r2,r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c219940_1e8,r1
    add	r14,r1
    mov.l	r0,@(12,r1)
    mov	#0,r2
    mov.l	r2,@(16,r1)
    mov.w	.LFUN_8c219940_1f0,r0
    mov.l	@(r0,r8),r1
    tst	r1,r1
    bf	.LFUN_8c219940_b0
    add	#8,r0
    mov.l	@(r0,r8),r1
    tst	r1,r1
    bt	.LFUN_8c219940_b0
    mov.w	.LFUN_8c219940_1e8,r3
    add	r14,r3
    mov.l	@(4,r3),r4
    mov.l	r4,@(16,r3)
.LFUN_8c219940_b0:
    mov.l	.LFUN_8c219940_200,r1
    mov.l	@(8,r1),r0
    and	#128,r0
    tst	r0,r0
    bt	.LFUN_8c219940_cc
    mov.l	.LFUN_8c219940_20c,r1
    mov.w	.LFUN_8c219940_1ee,r0
    mov.l	@(r0,r14),r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c219940_1ee,r0
    mov.l	@(r0,r14),r7
    add	#24,r7
    mov.l	r7,@(r0,r14)
.LFUN_8c219940_cc:
    mov.l	.LFUN_8c219940_210,r6
    mov.l	@(56,r6),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    mov.l	.LFUN_8c219940_214,r2
    and	r2,r1
    mov	#124,r0
    add	r14,r0
    mov.l	r1,@(28,r0)
    mov.l	@(60,r6),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(32,r0)
    mov.l	.LFUN_8c219940_218,r7
    mov.l	@(0,r7),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(36,r0)
    mov.l	@(4,r7),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(40,r0)
    mov.l	@(8,r7),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(52,r0)
    mov.l	.LFUN_8c219940_21c,r2
    mov.l	@(56,r6),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov	#64,r3
    add	r14,r3
    mov.l	r1,@(56,r3)
    mov.l	@(60,r6),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov.l	r1,@(60,r3)
    mov.l	@(0,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov	#124,r4
    add	r14,r4
    mov.l	r1,@(4,r4)
    mov.l	@(4,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov.l	r1,@(8,r4)
    mov.l	@(8,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov.l	r1,@(44,r4)
    mov	#32,r1
    mul.l	r1,r11
    sts	macl,r0
    mov	r6,r1
    add	#0,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(12,r4)
    mov.l	@(56,r6),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LFUN_8c219940_1e8,r5
    add	r14,r5
    mov.l	@(8,r5),r3
    shll2	r3
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    mov.l	@(12,r4),r0
    add	r1,r0
    mov.l	r0,@(16,r4)
    mov.l	@(60,r6),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    mov.l	@(16,r4),r5
    add	r1,r5
    mov.l	r5,@(20,r4)
    mov.l	@(0,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    add	r1,r5
    mov.l	r5,@(24,r4)
    mov.l	@(4,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    add	r1,r5
    mov.l	r5,@(48,r4)
    mov	#0,r12
    mov.w	.LFUN_8c219940_1ec,r0
    mov.l	@(r0,r14),r6
    cmp/hs	r6,r12
    bf	.LFUN_8c219940_1c0
    bra	.LFUN_8c219940_542
    nop
.LFUN_8c219940_1c0:
    mov.l	.LFUN_8c219940_214,r10
    mov	r14,r11
    add	#72,r11
    mov	r14,r0
    add	#24,r0
    mov.w	.LFUN_8c219940_1e8,r7
    add	r14,r7
    mov.l	r0,@(20,r7)
    mov	r14,r13
    add	#48,r13
.LFUN_8c219940_1d4:
    mov	#0,r8
    mov.w	.LFUN_8c219940_1f2,r0
    mov.l	@(r0,r14),r1
    tst	r1,r1
    bt	.LFUN_8c219940_220
    mov	r1,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c219940_260
    bra	.LFUN_8c219940_28e
    nop
.LFUN_8c219940_1e8:
    .short	0x00bc
.LFUN_8c219940_1ea:
    .short	0x00c0
.LFUN_8c219940_1ec:
    .short	0x00c4
.LFUN_8c219940_1ee:
    .short	0x00b4
.LFUN_8c219940_1f0:
    .short	0x04b4
.LFUN_8c219940_1f2:
    .short	0x00f8
.LFUN_8c219940_1f4:
    .long	_DAT_8c316c4c
.LFUN_8c219940_1f8:
    .long	_DAT_8c316c8c
.LFUN_8c219940_1fc:
    .long	FUN_8c219720
.LFUN_8c219940_200:
    .long	_kmiDeviceExtension
.LFUN_8c219940_204:
    .long	_DAT_8c316ecc
.LFUN_8c219940_208:
    .long	FUN_8c219840
.LFUN_8c219940_20c:
    .long	FUN_8c219900
.LFUN_8c219940_210:
    .long	_DAT_8c316f0c
.LFUN_8c219940_214:
    .long	0x80000000
.LFUN_8c219940_218:
    .long	_DAT_8c316f4c
.LFUN_8c219940_21c:
    .long	_DAT_8c264cd0
.LFUN_8c219940_220:
    mov.l	.LFUN_8c219940_39c,r1
    mov.l	@(40,r1),r5
    mov	r12,r4
    mov.l	.LFUN_8c219940_3a0,r2
    jsr	@r2
    nop
    mov	#124,r2
    add	r14,r2
    sts	fpul,r3
    mov.l	r3,@(60,r2)
    mov.l	.LFUN_8c219940_39c,r3
    mov.l	@(40,r3),r2
    mov	r12,r4
    mov	r2,r5
    mov.l	.LFUN_8c219940_3a0,r6
    jsr	@r6
    nop
    sts	fpul,r3
    mul.l	r2,r3
    sts	macl,r1
    mov	r12,r0
    sub	r1,r0
    mov.w	.LFUN_8c219940_394,r7
    add	r14,r7
    mov.l	r0,@(0,r7)
    bra	.LFUN_8c219940_28e
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_260:
    mov.l	.LFUN_8c219940_39c,r1
    mov.l	@(36,r1),r2
    mov	r12,r4
    mov	r2,r5
    mov.l	.LFUN_8c219940_3a0,r6
    jsr	@r6
    nop
    sts	fpul,r3
    mul.l	r2,r3
    sts	macl,r1
    mov	r12,r0
    sub	r1,r0
    mov	#124,r7
    add	r14,r7
    mov.l	r0,@(60,r7)
    mov.l	.LFUN_8c219940_39c,r1
    mov.l	@(36,r1),r5
    mov	r12,r4
    jsr	@r6
    nop
    mov.w	.LFUN_8c219940_394,r0
    sts	fpul,r3
    mov.l	r3,@(r0,r14)
.LFUN_8c219940_28e:
    mov.w	.LFUN_8c219940_396,r1
    mov.l	.LFUN_8c219940_3a4,r2
    add	r1,r2
    mov.l	@(16,r2),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c219940_2b0
    mov.l	@(20,r2),r1
    mov.w	.LFUN_8c219940_398,r0
    mov.l	@(r0,r14),r4
    cmp/hs	r4,r1
    bf	.LFUN_8c219940_2ae
    mov.l	@(24,r2),r1
    add	#4,r0
    mov.l	@(r0,r14),r5
    cmp/hs	r5,r1
    bt	.LFUN_8c219940_2b0
.LFUN_8c219940_2ae:
    mov.l	.LFUN_8c219940_3a8,r8
.LFUN_8c219940_2b0:
    mov.l	.LFUN_8c219940_39c,r6
    mov.l	@(36,r6),r1
    mov.w	.LFUN_8c219940_394,r0
    mov.l	@(r0,r14),r7
    mul.l	r1,r7
    sts	macl,r7
    add	#-4,r0
    mov.l	@(r0,r14),r0
    add	r0,r7
    mov	#0,r3
    mov	#29,r1
    mov.w	.LFUN_8c219940_39a,r0
    mov.l	@(r0,r14),r5
    shld	r1,r5
    mov	#0,r2
    mov.w	.LFUN_8c219940_394,r4
    add	r14,r4
    mov.l	@(0,r4),r0
    and	#63,r0
    shll8	r0
    mov	#124,r1
    add	r14,r1
    mov.l	@(60,r1),r6
    shll2	r6
    extu.b	r6,r6
    mov.l	@(8,r4),r1
    add	#-1,r1
    cmp/eq	r1,r12
    bf	.LFUN_8c219940_2f4
    mov	r5,r1
    or	r10,r1
    or	r3,r1
    bra	.LFUN_8c219940_2f8
    nop
.LFUN_8c219940_2f4:
    mov	r3,r1
    or	r5,r1
.LFUN_8c219940_2f8:
    or	r2,r1
    or	r0,r1
    or	r6,r1
    mov.l	r1,@r14
    mov	#124,r3
    add	r14,r3
    mov.l	@(28,r3),r2
    or	r8,r2
    mov	#120,r0
    mov.l	@(r0,r14),r4
    mul.l	r4,r7
    sts	macl,r1
.LFUN_8c219940_310:
    .short	0x5533
    add	r5,r1
    or	r1,r2
    mov.l	r2,@(4,r14)
    mov.l	@(32,r3),r2
    or	r8,r2
    mov	#124,r0
    mov.l	@(r0,r14),r6
    mul.l	r6,r7
    sts	macl,r1
    mov.l	@(16,r3),r0
    add	r0,r1
    or	r1,r2
    mov.l	r2,@(8,r14)
    mov.l	@(36,r3),r2
    or	r8,r2
    mov.l	@(4,r3),r1
    mul.l	r1,r7
    sts	macl,r1
    mov.l	@(20,r3),r3
    add	r3,r1
    mov	r2,r3
    or	r1,r3
    mov.l	r3,@(12,r14)
.LFUN_8c219940_340:
    .short	0xe47c
    add	r14,r4
    mov.l	@(40,r4),r2
    or	r8,r2
    mov.l	@(8,r4),r5
    mul.l	r5,r7
    sts	macl,r1
    mov.l	@(24,r4),r6
    add	r6,r1
    or	r1,r2
    mov.l	r2,@(16,r14)
    mov.l	.LFUN_8c219940_3ac,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c219940_364
    mov.l	r3,@(20,r14)
    bra	.LFUN_8c219940_37a
    nop
.LFUN_8c219940_364:
    mov	#124,r0
    add	r14,r0
    mov.l	@(52,r0),r2
    or	r8,r2
    mov.l	@(44,r0),r1
    mul.l	r1,r7
    sts	macl,r1
    mov.l	@(48,r0),r3
    add	r3,r1
    or	r1,r2
    mov.l	r2,@(20,r14)
.LFUN_8c219940_37a:
    mov.w	.LFUN_8c219940_396,r1
    mov.l	.LFUN_8c219940_3a4,r2
    add	r1,r2
    mov.l	@(28,r2),r1
    tst	r1,r1
    bt	.LFUN_8c219940_3c4
    mov.l	@(32,r2),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c219940_3c0
.LFUN_8c219940_38c:
    .short	0x51e2
    mov.l	r1,@(16,r14)
    bra	.LFUN_8c219940_3c4
    nop
.LFUN_8c219940_394:
    .short	0x00bc
.LFUN_8c219940_396:
    .short	0x01bc
.LFUN_8c219940_398:
    .short	0x00b8
.LFUN_8c219940_39a:
    .short	0x00c0
.LFUN_8c219940_39c:
    .long	_DAT_8c316ecc
.LFUN_8c219940_3a0:
    .long	___udivsi3_i4
.LFUN_8c219940_3a4:
    .long	_kmiDeviceExtension
.LFUN_8c219940_3a8:
    .long	0x80000000
.LFUN_8c219940_3ac:
    .long	_DAT_8c264ce0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_3c0:
    mov.l	@(16,r14),r1
    mov.l	r1,@(8,r14)
.LFUN_8c219940_3c4:
    mov.l	.LFUN_8c219940_564,r1
    mov.l	@(8,r1),r0
    and	#32,r0
    tst	r0,r0
    bf	.LFUN_8c219940_3d2
    bra	.LFUN_8c219940_520
    nop
.LFUN_8c219940_3d2:
    mov.l	.LFUN_8c219940_568,r4
    mov.l	@(44,r4),r1
    tst	r1,r1
    bt	.LFUN_8c219940_4c0
    mov.l	@r14,r1
    mov.l	r1,@(24,r14)
    mov.l	r1,@(48,r14)
    mov.l	r1,@r11
    mov.l	@r14,r2
    mov.l	.LFUN_8c219940_56c,r1
    and	r1,r2
    mov.l	@(24,r14),r3
    and	r1,r3
    mov.l	@(48,r14),r7
    and	r1,r7
    mov.l	.LFUN_8c219940_570,r1
    and	r1,r2
    mov.l	r2,@r14
    mov.l	.LFUN_8c219940_574,r2
    or	r2,r3
    mov.l	r3,@(24,r14)
    or	r2,r7
    mov.l	r7,@(48,r14)
    mov.l	@r11,r1
    or	r2,r1
    mov.l	r1,@r11
    mov.l	@r14,r1
    mov.l	.LFUN_8c219940_578,r2
    or	r2,r1
    mov.l	r1,@r14
    mov.l	@(24,r14),r1
    or	r2,r1
    mov.l	r1,@(24,r14)
    mov.l	@(48,r14),r1
    or	r2,r1
    mov.l	r1,@(48,r14)
    mov.l	@r11,r1
    mov.l	.LFUN_8c219940_57c,r2
    and	r2,r1
    mov.l	r1,@r11
    mov.l	@(24,r14),r1
    mov.l	.LFUN_8c219940_580,r2
    and	r2,r1
    mov.l	r1,@(24,r14)
    mov.w	.LFUN_8c219940_55c,r0
    mov.l	@(r0,r14),r5
    tst	r5,r5
    bt	.LFUN_8c219940_438
    add	#-4,r0
    mov.l	@(r0,r14),r6
    mov.l	r6,@(4,r14)
.LFUN_8c219940_438:
    mov.w	.LFUN_8c219940_55e,r0
    mov.l	@(r0,r14),r7
    mov.l	r10,@(4,r7)
    mov.l	r10,@(8,r7)
    add	#-8,r0
    mov.l	@(r0,r14),r2
    mov.l	r2,@(12,r7)
    mov.l	r10,@(16,r7)
    mov.l	r10,@(20,r7)
    mov.l	r10,@(4,r13)
    mov.l	r10,@(8,r13)
    mov.l	@(12,r14),r1
    mov.l	r1,@(12,r13)
    mov.l	@(16,r14),r1
    mov.l	r1,@(16,r13)
    mov.l	r10,@(20,r13)
    mov.l	r10,@(12,r14)
    mov.l	r10,@(16,r14)
    mov.l	r10,@(4,r11)
    mov.l	r10,@(8,r11)
    mov.l	r10,@(12,r11)
    mov.l	r10,@(16,r11)
    mov.l	r10,@(20,r11)
    mov	#96,r1
    mul.l	r1,r12
    sts	macl,r1
    add	#-20,r0
    mov.l	@(r0,r14),r9
    add	r1,r9
    mov	r9,r4
    mov	r14,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r7
    jsr	@r7
    nop
    mov	r9,r4
    add	#24,r4
    mov.w	.LFUN_8c219940_55e,r0
    mov.l	@(r0,r14),r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r1
    jsr	@r1
    nop
    mov	r9,r4
    add	#48,r4
    mov	r13,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r2
    jsr	@r2
    nop
    mov	r9,r4
    add	#72,r4
    mov	r11,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r3
    jsr	@r3
    nop
    bra	.LFUN_8c219940_534
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_4c0:
    mov	r14,r8
    add	#96,r8
    mov.l	@r14,r1
    mov.l	r1,@r8
    mov.l	@r14,r1
    mov.l	.LFUN_8c219940_56c,r2
    and	r2,r1
    mov.l	.LFUN_8c219940_570,r2
    and	r2,r1
    mov.l	.LFUN_8c219940_578,r2
    or	r2,r1
    mov.l	r1,@r14
    mov.l	@r8,r2
    mov.l	.LFUN_8c219940_574,r1
    or	r1,r2
    mov.l	.LFUN_8c219940_57c,r1
    and	r1,r2
    mov.l	r2,@r8
    mov.l	r10,@(4,r8)
    mov.l	r10,@(8,r8)
    mov.l	r10,@(12,r8)
    mov.l	r10,@(16,r8)
    mov.l	r10,@(20,r8)
    mov	#48,r1
    mul.l	r1,r12
    sts	macl,r1
    mov.w	.LFUN_8c219940_560,r0
    mov.l	@(r0,r14),r9
    add	r1,r9
    mov	r9,r4
    mov	r14,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r7
    jsr	@r7
    nop
    mov	r9,r4
    add	#24,r4
    mov	r8,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r1
    jsr	@r1
    nop
    bra	.LFUN_8c219940_534
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_520:
    mov	#24,r6
    mul.l	r6,r12
    sts	macl,r1
    mov.w	.LFUN_8c219940_560,r0
    mov.l	@(r0,r14),r4
    add	r1,r4
    mov	r14,r5
    mov.l	.LFUN_8c219940_584,r3
    jsr	@r3
    nop
.LFUN_8c219940_534:
    add	#1,r12
    mov.w	.LFUN_8c219940_562,r0
    mov.l	@(r0,r14),r4
    cmp/hs	r4,r12
    bt	.LFUN_8c219940_542
    bra	.LFUN_8c219940_1d4
    nop
.LFUN_8c219940_542:
    add	#104,r14
    add	#108,r14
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
.LFUN_8c219940_55c:
    .short	0x00cc
.LFUN_8c219940_55e:
    .short	0x00d0
.LFUN_8c219940_560:
    .short	0x00b4
.LFUN_8c219940_562:
    .short	0x00c4
.LFUN_8c219940_564:
    .long	_kmiDeviceExtension
.LFUN_8c219940_568:
    .long	_DAT_8c316ecc
.LFUN_8c219940_56c:
    .long	0x7fffffff
.LFUN_8c219940_570:
    .long	0xbfffffff
.LFUN_8c219940_574:
    .long	0x40000000
.LFUN_8c219940_578:
    .long	0x10000000
.LFUN_8c219940_57c:
    .long	0xefffffff
.LFUN_8c219940_580:
    .long	0xdfffffff
.LFUN_8c219940_584:
    .long	FUN_8c2175a0
    .balign 32
    .size FUN_8c219940,.-FUN_8c219940
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c219b60,"ax",@progbits
    .align 5
    .global FUN_8c219b60
    .type FUN_8c219b60,@function
FUN_8c219b60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c219b60_3c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c219b60_40,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c219b60_44,r2
    mov.l	.LFUN_8c219b60_48,r1
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c219b60_4c,r1
    mov.l	r1,@(24,r2)
    mov.l	@(24,r2),r1
    mov.l	r1,@(28,r2)
    mov.l	@(16,r2),r1
    shlr	r1
    mov.l	r1,@(52,r2)
    mov.l	.LFUN_8c219b60_50,r2
    mov	#0,r1
    mov.l	r1,@(20,r2)
    mov	#1,r1
    mov.l	r1,@(52,r2)
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c219b60_3c:
    .long	FUN_8c21a1e0
.LFUN_8c219b60_40:
    .long	FUN_8c214a40
.LFUN_8c219b60_44:
    .long	_DAT_8c316ecc
.LFUN_8c219b60_48:
    .long	0x00800000
.LFUN_8c219b60_4c:
    .long	0x00600000
.LFUN_8c219b60_50:
    .long	_DAT_8c316f0c
    .balign 32
    .size FUN_8c219b60,.-FUN_8c219b60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c219f40,"ax",@progbits
    .align 5
    .global FUN_8c219f40
    .type FUN_8c219f40,@function
FUN_8c219f40:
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
    mov.l	@(52,r14),r3
    mov.l	.LFUN_8c219f40_1a8,r6
    mov	r6,r1
    add	#64,r1
    mov.l	r3,@(44,r1)
    mov	#1,r1
    and	r3,r1
    tst	r1,r1
    movt	r0
    mov.l	r0,@r14
    mov.w	.LFUN_8c219f40_1a0,r1
    mov	r6,r7
    add	r1,r7
    mov	r3,r0
    shlr16	r0
    and	#1,r0
    mov.l	r0,@(52,r7)
    mov	r3,r0
    shlr16	r0
    shlr	r0
    and	#3,r0
    mov.l	r0,@(56,r7)
    mov.l	.LFUN_8c219f40_1ac,r1
    and	r3,r1
    mov	#-19,r2
    shld	r2,r1
    mov.l	r1,@(60,r7)
    mov.w	.LFUN_8c219f40_1a2,r1
    mov	r6,r7
    add	r1,r7
    mov.l	.LFUN_8c219f40_1b0,r1
    and	r3,r1
    mov	#-21,r2
    shld	r2,r1
    mov.l	r1,@(0,r7)
    mov.l	.LFUN_8c219f40_1b4,r1
    and	r3,r1
    mov	#-23,r2
    shld	r2,r1
    mov.l	r1,@(4,r7)
    mov.l	.LFUN_8c219f40_1b8,r1
    and	r1,r3
    mov	#-25,r1
    shld	r1,r3
    mov.l	r3,@(8,r7)
    mov.w	.LFUN_8c219f40_1a4,r1
    add	r1,r6
    mov.l	@(32,r6),r2
    shlr2	r2
    mov	r2,r1
    add	r1,r1
    add	r2,r1
    mov.l	r1,@(20,r6)
    mov.l	.LFUN_8c219f40_1bc,r1
    mov.l	@(36,r1),r2
    mov.l	@(40,r1),r1
    mul.l	r1,r2
    sts	macl,r4
    mov.l	.LFUN_8c219f40_1c0,r1
    jsr	@r1
    nop
    mov	r0,r12
    mov	#0,r6
    mov	#32,r4
    mov.l	.LFUN_8c219f40_1bc,r10
    mov	r10,r8
    add	#56,r8
    mov	r10,r11
    add	#52,r11
    mov.l	.LFUN_8c219f40_1c4,r1
    mov	r1,r13
    add	#0,r13
    mov	r1,r2
    add	#4,r2
    mov.l	r2,@(4,r14)
    mov	r1,r0
    add	#8,r0
    mov.l	r0,@(8,r14)
    add	#8,r2
    mov.l	r2,@(12,r14)
    add	#16,r1
    mov.l	r1,@(16,r14)
.LFUN_8c219f40_b8:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r11),r1
    mov.l	@(32,r10),r2
    add	r2,r1
    mov	r8,r0
    mov.l	r1,@(r0,r3)
    mov.l	.LFUN_8c219f40_1a8,r1
    mov.l	@(8,r1),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c219f40_120
    mov.l	@(44,r10),r1
    tst	r1,r1
    bt	.LFUN_8c219f40_f4
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r8),r1
    add	#-68,r1
    mov	r8,r0
    mov.l	r1,@(r0,r2)
    sts	macl,r0
    mov.l	@(36,r10),r2
    mov.l	@(40,r10),r1
    mul.l	r1,r2
    sts	macl,r2
    mov	#96,r1
    bra	.LFUN_8c219f40_130
    nop
.LFUN_8c219f40_f4:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(36,r10),r2
    mov.l	@(40,r10),r1
    mul.l	r1,r2
    sts	macl,r2
    mov	#48,r1
    bra	.LFUN_8c219f40_130
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219f40_120:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(36,r10),r2
    mov.l	@(40,r10),r1
    mul.l	r1,r2
    sts	macl,r2
    mov	#24,r1
.LFUN_8c219f40_130:
    mul.l	r1,r2
    sts	macl,r2
    mov.l	@(r0,r8),r1
    sub	r2,r1
    mov	r8,r0
    mov.l	r1,@(r0,r3)
    mov.l	.LFUN_8c219f40_1a8,r1
    mov.l	@(8,r1),r0
    and	#128,r0
    tst	r0,r0
    bt	.LFUN_8c219f40_154
    mul.l	r4,r6
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r8),r1
    add	#-24,r1
    mov	r8,r0
    mov.l	r1,@(r0,r2)
.LFUN_8c219f40_154:
    mov.l	.LFUN_8c219f40_1a8,r1
    mov.w	.LFUN_8c219f40_1a0,r9
    add	r1,r9
    mov.l	@(52,r9),r1
    tst	r1,r1
    bf	.LFUN_8c219f40_1e0
    mul.l	r4,r6
    sts	macl,r3
    mov	r9,r7
    add	#0,r7
    sts	macl,r0
    mov.l	@(r0,r11),r2
    mov.l	@(20,r10),r1
    add	r1,r2
    mov	#-32,r1
    and	r1,r2
    mov	r7,r0
    mov.l	r2,@(r0,r3)
    sts	macl,r5
    mov	r9,r3
    add	#4,r3
    sts	macl,r0
    mov.l	@(r0,r8),r1
    sub	r12,r1
    mov	#-128,r2
    and	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r5)
    sts	macl,r3
    mov	r9,r2
    add	#8,r2
    sts	macl,r0
    mov.l	@(r0,r7),r1
    add	r12,r1
    mov	r2,r0
    mov.l	r1,@(r0,r3)
    bra	.LFUN_8c219f40_20c
    nop
.LFUN_8c219f40_1a0:
    .short	0x047c
.LFUN_8c219f40_1a2:
    .short	0x04bc
.LFUN_8c219f40_1a4:
    .short	0x043c
    nop
.LFUN_8c219f40_1a8:
    .long	_kmiDeviceExtension
.LFUN_8c219f40_1ac:
    .long	0x00180000
.LFUN_8c219f40_1b0:
    .long	0x00600000
.LFUN_8c219f40_1b4:
    .long	0x01800000
.LFUN_8c219f40_1b8:
    .long	0x06000000
.LFUN_8c219f40_1bc:
    .long	_DAT_8c316ecc
.LFUN_8c219f40_1c0:
    .long	FUN_8c2196c0
.LFUN_8c219f40_1c4:
    .long	_DAT_8c316f0c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219f40_1e0:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r8),r1
    sub	r12,r1
    mov	#-128,r2
    and	r2,r1
    mov	r13,r0
    mov.l	r1,@(r0,r3)
    sts	macl,r0
    mov.l	@(r0,r11),r2
    mov.l	@(20,r10),r1
    add	r1,r2
    mov	#-32,r1
    and	r1,r2
    mov.l	@(4,r14),r0
    mov.l	r2,@(r0,r3)
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r13),r1
    mov.l	@(8,r14),r0
    mov.l	r1,@(r0,r2)
.LFUN_8c219f40_20c:
    mul.l	r4,r6
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r11),r1
    mov.l	@(12,r14),r0
    mov.l	r1,@(r0,r2)
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r11),r2
    mov.l	@(20,r10),r1
    add	r1,r2
    mov.w	.LFUN_8c219f40_27a,r1
    add	r1,r2
    mov.l	@(16,r14),r0
    mov.l	r2,@(r0,r3)
    add	#1,r6
    mov	#1,r1
    cmp/gt	r1,r6
    bt	.LFUN_8c219f40_236
    bra	.LFUN_8c219f40_b8
    nop
.LFUN_8c219f40_236:
    add	#-8,r15
    mov.l	.LFUN_8c219f40_27c,r8
    mov.l	@(36,r8),r4
    mov.l	@(40,r8),r5
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	@r14,r1
.LFUN_8c219f40_244:
    .short	0x1f11
    mov.l	.LFUN_8c219f40_280,r9
    mov	#0,r6
    mov	#1,r7
    jsr	@r9
    nop
    mov.l	@(36,r8),r4
    mov.l	@(40,r8),r5
    mov	#1,r7
    mov.l	r7,@r15
    mov.l	@r14,r2
    mov.l	r2,@(4,r15)
    mov	#0,r6
    jsr	@r9
    nop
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
.LFUN_8c219f40_27a:
    .short	0xff00
.LFUN_8c219f40_27c:
    .long	_DAT_8c316ecc
.LFUN_8c219f40_280:
    .long	FUN_8c219940
    .balign 32
    .size FUN_8c219f40,.-FUN_8c219f40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c21a1e0,"ax",@progbits
    .align 5
    .global FUN_8c21a1e0
    .type FUN_8c21a1e0,@function
FUN_8c21a1e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c21a1e0_28,r8
    mov	#8,r4
    mov	#1,r5
    jsr	@r8
    nop
    mov	#8,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c21a1e0_28:
    .long	FUN_8c217520
    .balign 32
    .size FUN_8c21a1e0,.-FUN_8c21a1e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c211ae0,"ax",@progbits
    .align 5
    .global FUN_8c211ae0
    .type FUN_8c211ae0,@function
FUN_8c211ae0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c211ae0_dc,r1
    mov	r14,r5
    jsr	@r1
    nop
    mov	r0,r9
    tst	r9,r9
    bf	.LFUN_8c211ae0_24
    mov	#7,r0
    bra	.LFUN_8c211ae0_ca
    nop
.LFUN_8c211ae0_24:
    mov.w	@r9,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c211ae0_c0
    mov.w	@r14,r1
    tst	r1,r1
    bf	.LFUN_8c211ae0_3e
    mov.l	.LFUN_8c211ae0_e0,r1
    mov.l	@r1,r1
    mov	r8,r4
    add	r1,r4
    bra	.LFUN_8c211ae0_46
    nop
.LFUN_8c211ae0_3e:
    mov.l	.LFUN_8c211ae0_e0,r1
    mov.l	@r1,r1
    mov	r8,r4
    sub	r1,r4
.LFUN_8c211ae0_46:
    mov	r14,r5
    add	#2,r5
    mov.l	.LFUN_8c211ae0_dc,r1
    jsr	@r1
    nop
    mov	r0,r10
    tst	r10,r10
    bf	.LFUN_8c211ae0_80
    mov.l	.LFUN_8c211ae0_e4,r1
    mov.w	@r14,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	#0,r0
    bra	.LFUN_8c211ae0_ca
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211ae0_80:
    mov.w	@r10,r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c211ae0_96
    mov.w	@r9,r1
    mov.l	.LFUN_8c211ae0_e8,r2
    and	r2,r1
    mov.w	r1,@r9
    mov	#0,r0
    bra	.LFUN_8c211ae0_ca
    nop
.LFUN_8c211ae0_96:
    mov.l	.LFUN_8c211ae0_e4,r8
    mov.w	@r14,r4
    mov	r9,r5
    jsr	@r8
    nop
    mov	r14,r1
    add	#2,r1
    mov.w	@r1,r4
    mov	r10,r5
    jsr	@r8
    nop
    bra	.LFUN_8c211ae0_ca
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211ae0_c0:
    mov.l	.LFUN_8c211ae0_e4,r1
    mov.w	@r14,r4
    mov	r9,r5
    jsr	@r1
    nop
.LFUN_8c211ae0_ca:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c211ae0_dc:
    .long	FUN_8c2134c0
.LFUN_8c211ae0_e0:
    .long	_DAT_8c264c3c
.LFUN_8c211ae0_e4:
    .long	FUN_8c2131a0
.LFUN_8c211ae0_e8:
    .long	0x0000fffb
    .balign 32
    .size FUN_8c211ae0,.-FUN_8c211ae0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c212280,"ax",@progbits
    .align 5
    .global FUN_8c212280
    .type FUN_8c212280,@function
FUN_8c212280:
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
    mov	r4,r10
    mov.l	r5,@r14
    mov	#0,r0
    mov.l	r0,@(4,r14)
    mov.l	r0,@(8,r14)
    mov	#31,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c212280_44
    mov	r10,r3
    add	#32,r3
    mov	r10,r2
    cmp/pz	r10
    bt	.LFUN_8c212280_32
    add	#31,r2
.LFUN_8c212280_32:
    mov	#-5,r1
    shad	r1,r2
    mov	#32,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r10
    mov	r10,r1
    mov	r3,r10
    sub	r1,r10
.LFUN_8c212280_44:
    mov.l	.LFUN_8c212280_15c,r1
    mov.l	@(8,r1),r11
    tst	r11,r11
    bt	.LFUN_8c212280_10c
.LFUN_8c212280_4c:
    mov.l	@(16,r11),r2
    cmp/ge	r10,r2
    bf	.LFUN_8c212280_106
    sub	r10,r2
    mov.l	@(12,r11),r1
    mov	r2,r9
    add	r1,r9
    mov.l	@r14,r1
    mov.l	@(24,r1),r0
    and	#41,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c212280_e0
    mov	r11,r4
    mov	r10,r5
    mov	r1,r6
    mov.l	.LFUN_8c212280_160,r2
    jsr	@r2
    nop
    cmp/pz	r0
    bf	.LFUN_8c212280_98
    mov	r0,r8
    cmp/gt	r9,r8
    bt	.LFUN_8c212280_98
    mov.l	.LFUN_8c212280_164,r13
    mov.w	.LFUN_8c212280_15a,r12
.LFUN_8c212280_7e:
    mov.l	.LFUN_8c212280_168,r0
    mov.l	@r0,r1
    mov	r8,r5
    add	r1,r5
    mov	#1,r4
    mov	r10,r6
    jsr	@r13
    nop
    tst	r0,r0
    bt	.LFUN_8c212280_120
    add	r12,r8
    cmp/gt	r9,r8
    bf	.LFUN_8c212280_7e
.LFUN_8c212280_98:
    mov	#2,r1
    mov.l	r1,@(8,r14)
    mov.l	@(4,r14),r2
    tst	r2,r2
    bf	.LFUN_8c212280_106
    mov.l	@(12,r11),r8
    cmp/gt	r9,r8
    bt	.LFUN_8c212280_106
    mov.l	.LFUN_8c212280_168,r13
    mov.l	.LFUN_8c212280_164,r12
.LFUN_8c212280_ac:
    mov.l	@r13,r1
    mov	r8,r5
    add	r1,r5
    mov	#1,r4
    mov	r10,r6
    jsr	@r12
    nop
    tst	r0,r0
    bf	.LFUN_8c212280_c2
    mov.l	r8,@(4,r14)
    mov	r9,r8
.LFUN_8c212280_c2:
    add	#32,r8
    cmp/gt	r9,r8
    bf	.LFUN_8c212280_ac
    bra	.LFUN_8c212280_106
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212280_e0:
    mov	#1,r0
    mov.l	r0,@(8,r14)
    mov.l	@(12,r11),r8
    cmp/gt	r9,r8
    bt	.LFUN_8c212280_106
    mov.l	.LFUN_8c212280_168,r13
    mov.l	.LFUN_8c212280_164,r12
.LFUN_8c212280_ee:
    mov.l	@r13,r1
    mov	r8,r5
    add	r1,r5
    mov	#1,r4
    mov	r10,r6
    jsr	@r12
    nop
    tst	r0,r0
    bt	.LFUN_8c212280_120
    add	#32,r8
    cmp/gt	r9,r8
    bf	.LFUN_8c212280_ee
.LFUN_8c212280_106:
    mov.l	@(8,r11),r11
    tst	r11,r11
    bf	.LFUN_8c212280_4c
.LFUN_8c212280_10c:
    mov.l	@(8,r14),r0
    cmp/eq	#2,r0
    bf	.LFUN_8c212280_140
    mov.l	@(4,r14),r1
    tst	r1,r1
    bt	.LFUN_8c212280_140
    mov	r1,r0
    bra	.LFUN_8c212280_142
    nop
    nop
.LFUN_8c212280_120:
    mov	r8,r0
    bra	.LFUN_8c212280_142
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212280_140:
    mov	#-1,r0
.LFUN_8c212280_142:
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
.LFUN_8c212280_15a:
    .short	0x0800
.LFUN_8c212280_15c:
    .long	_DAT_8c264c48
.LFUN_8c212280_160:
    .long	FUN_8c212540
.LFUN_8c212280_164:
    .long	FUN_8c212780
.LFUN_8c212280_168:
    .long	_DAT_8c264c3c
    .balign 32
    .size FUN_8c212280,.-FUN_8c212280
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c213080,"ax",@progbits
    .align 5
    .global FUN_8c213080
    .type FUN_8c213080,@function
FUN_8c213080:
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
    mov.l	r5,@(4,r14)
    mov	r6,r13
    exts.w	r4,r10
    mov.l	.LFUN_8c213080_a0,r1
    mov.l	@r1,r9
    mov	#0,r12
    mov.l	.LFUN_8c213080_a4,r2
    mov	#20,r1
    muls.w	r1,r10
    sts	macl,r0
    mov.l	@(r0,r2),r8
    tst	r8,r8
    bt	.LFUN_8c213080_84
    mov.l	.LFUN_8c213080_a8,r11
.LFUN_8c213080_30:
    mov.l	@r8,r2
    mov	r2,r0
    and	#6,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c213080_7e
    mov.w	.LFUN_8c213080_9e,r1
    tst	r1,r2
    bt	.LFUN_8c213080_7e
    mov.l	@(16,r8),r1
    mov.l	@(4,r14),r2
    cmp/ge	r2,r1
    bf	.LFUN_8c213080_7e
    cmp/ge	r9,r1
    bt	.LFUN_8c213080_7e
    tst	r10,r10
    bf	.LFUN_8c213080_5c
    mov.l	@(12,r8),r2
    mov.l	@r11,r1
    mov	r2,r4
    add	r1,r4
    bra	.LFUN_8c213080_64
    nop
.LFUN_8c213080_5c:
    mov.l	@(12,r8),r2
    mov.l	@r11,r1
    mov	r2,r4
    sub	r1,r4
.LFUN_8c213080_64:
    mov	r14,r5
    mov.l	.LFUN_8c213080_ac,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c213080_7e
    mov.l	@(20,r0),r1
    mov.l	@(24,r1),r2
    mov.l	@(24,r13),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213080_7e
    mov	r8,r12
    mov.l	@(16,r12),r9
.LFUN_8c213080_7e:
    mov.l	@(8,r8),r8
    tst	r8,r8
    bf	.LFUN_8c213080_30
.LFUN_8c213080_84:
    mov	r12,r0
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
.LFUN_8c213080_9e:
    .short	0x0180
.LFUN_8c213080_a0:
    .long	_DAT_8c264c34
.LFUN_8c213080_a4:
    .long	_DAT_8c264c48
.LFUN_8c213080_a8:
    .long	_DAT_8c264c3c
.LFUN_8c213080_ac:
    .long	FUN_8c2134c0
    .balign 32
    .size FUN_8c213080,.-FUN_8c213080
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c213f40,"ax",@progbits
    .align 5
    .global FUN_8c213f40
    .type FUN_8c213f40,@function
FUN_8c213f40:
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
    mov.l	r5,@(4,r14)
    mov.l	r6,@(8,r14)
    exts.w	r4,r10
    mov.l	.LFUN_8c213f40_b0,r1
    mov.l	@r1,r9
    mov	#0,r12
    mov.l	.LFUN_8c213f40_b4,r2
    mov	#20,r1
    muls.w	r1,r10
    sts	macl,r0
    mov.l	@(r0,r2),r8
    tst	r8,r8
    bt	.LFUN_8c213f40_90
    mov.l	.LFUN_8c213f40_b8,r13
    mov.w	.LFUN_8c213f40_aa,r11
.LFUN_8c213f40_32:
    mov.l	@r8,r2
    mov	r2,r0
    and	#6,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c213f40_8a
    mov.w	.LFUN_8c213f40_ac,r1
    tst	r1,r2
    bt	.LFUN_8c213f40_8a
    mov.l	@(16,r8),r1
    mov.l	@(4,r14),r2
    cmp/ge	r2,r1
    bf	.LFUN_8c213f40_8a
    cmp/ge	r9,r1
    bt	.LFUN_8c213f40_8a
    tst	r10,r10
    bf	.LFUN_8c213f40_5e
    mov.l	@(12,r8),r2
    mov.l	@r13,r1
    mov	r2,r4
    add	r1,r4
    bra	.LFUN_8c213f40_66
    nop
.LFUN_8c213f40_5e:
    mov.l	@(12,r8),r2
    mov.l	@r13,r1
    mov	r2,r4
    sub	r1,r4
.LFUN_8c213f40_66:
    mov	r14,r5
    mov.l	.LFUN_8c213f40_bc,r3
    jsr	@r3
    nop
    tst	r0,r0
    bt	.LFUN_8c213f40_8a
    mov.l	@(20,r0),r1
    mov.w	@r1,r2
    and	r11,r2
    mov.l	@(8,r14),r3
    mov.w	@r3,r1
    and	r11,r1
    extu.w	r2,r2
    extu.w	r1,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213f40_8a
    mov	r8,r12
    mov.l	@(16,r12),r9
.LFUN_8c213f40_8a:
    mov.l	@(8,r8),r8
    tst	r8,r8
    bf	.LFUN_8c213f40_32
.LFUN_8c213f40_90:
    mov	r12,r0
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
.LFUN_8c213f40_aa:
    .short	0xf000
.LFUN_8c213f40_ac:
    .short	0x1800
    nop
.LFUN_8c213f40_b0:
    .long	_DAT_8c264c34
.LFUN_8c213f40_b4:
    .long	_DAT_8c264c48
.LFUN_8c213f40_b8:
    .long	_DAT_8c264c3c
.LFUN_8c213f40_bc:
    .long	FUN_8c2134c0
    .size FUN_8c213f40,.-FUN_8c213f40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2151c0,"ax",@progbits
    .align 5
    .global FUN_8c2151c0
    .type FUN_8c2151c0,@function
FUN_8c2151c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2151c0_80,r5
    mov.l	.LFUN_8c2151c0_84,r8
    mov.w	.LFUN_8c2151c0_74,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c2151c0_88,r9
    mov.w	.LFUN_8c2151c0_76,r4
    mov	r9,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c2151c0_78,r4
    mov	r9,r5
    jsr	@r8
    nop
    mov	#0,r8
    mov.w	.LFUN_8c2151c0_7a,r13
    mov.w	.LFUN_8c2151c0_7c,r12
    mov.l	.LFUN_8c2151c0_8c,r11
    mov.w	.LFUN_8c2151c0_7e,r10
    mov.l	.LFUN_8c2151c0_84,r9
.LFUN_8c2151c0_3a:
    mov	r13,r5
    sub	r8,r5
    extu.b	r5,r5
    mov	r12,r1
    sub	r8,r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r5
    and	r11,r5
    mov	r8,r4
    shll2	r4
    add	r10,r4
    jsr	@r9
    nop
    add	#1,r8
    mov	#127,r1
    cmp/gt	r1,r8
    bf	.LFUN_8c2151c0_3a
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
.LFUN_8c2151c0_74:
    .short	0x00b8
.LFUN_8c2151c0_76:
    .short	0x00b4
.LFUN_8c2151c0_78:
    .short	0x00b0
.LFUN_8c2151c0_7a:
    .short	0x00fe
.LFUN_8c2151c0_7c:
    .short	0x00ff
.LFUN_8c2151c0_7e:
    .short	0x0200
.LFUN_8c2151c0_80:
    .long	0x0000ff07
.LFUN_8c2151c0_84:
    .long	FUN_8c217520
.LFUN_8c2151c0_88:
    .long	0x007f7f7f
.LFUN_8c2151c0_8c:
    .long	0x0000ffff
    .balign 32
    .size FUN_8c2151c0,.-FUN_8c2151c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c2175e0_us,"ax",@progbits
    .align 5
    .global FUN_8c2175e0_us
    .type FUN_8c2175e0_us,@function
FUN_8c2175e0_us:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2175e0_us_1c,r1
    add	r1,r5
    mov.l	.LFUN_8c2175e0_us_20,r1
    jsr	@r1
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2175e0_us_1c:
    .long	0xa5000000
.LFUN_8c2175e0_us_20:
    .long	_kmiMemCopy4
    .balign 32
    .size FUN_8c2175e0_us,.-FUN_8c2175e0_us
#endif

#endif
