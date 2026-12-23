#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_EU)
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_MIP_OFFSETS _DAT_8c23d2ac
#define KM_MIP_VQ _DAT_8c23d3e8
#define KM_MIP_VQ_ALT _DAT_8c23d414
#define KM_MIP_8BPP _DAT_8c23d440
#define KM_MIP_8BPP_ALT _DAT_8c23d46c
#define KM_MIP_4BPP _DAT_8c23d498
#define KM_MIP_4BPP_ALT _DAT_8c23d4c4
#define KM_TEXTURE_WRITE FUN_8c2179a0
#else
#define KM_MIP_OFFSETS _DAT_8c2395ac
#define KM_MIP_VQ _DAT_8c2396e8
#define KM_MIP_VQ_ALT _DAT_8c239714
#define KM_MIP_8BPP _DAT_8c239740
#define KM_MIP_8BPP_ALT _DAT_8c23976c
#define KM_MIP_4BPP _DAT_8c239798
#define KM_MIP_4BPP_ALT _DAT_8c239798+44
#define KM_TEXTURE_WRITE FUN_8c218ba0
#endif

    .section .text.FUN_8c2104c0,"ax",@progbits
    .align 5
    .global FUN_8c2104c0
    .type FUN_8c2104c0,@function
FUN_8c2104c0:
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
    mov.l	.LFUN_8c2104c0_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2104c0_3e
    mov.l	.LFUN_8c2104c0_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2104c0_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c2104c0_4a
    nop
.LFUN_8c2104c0_3e:
    mov.l	.LFUN_8c2104c0_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2104c0_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c2104c0_4a:
    mov.l	.LFUN_8c2104c0_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    mov.w	.LFUN_8c2104c0_7a,r1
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
.LFUN_8c2104c0_7a:
    .short	0x0800
.LFUN_8c2104c0_7c:
    .long	FUN_8c20fd20
.LFUN_8c2104c0_80:
    .long	KM_MIP_OFFSETS+112
.LFUN_8c2104c0_84:
    .long	KM_MIP_VQ_ALT
.LFUN_8c2104c0_88:
    .long	KM_MIP_OFFSETS+84
.LFUN_8c2104c0_8c:
    .long	KM_MIP_VQ
.LFUN_8c2104c0_90:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c2104c0,.-FUN_8c2104c0

    .section .text.FUN_8c210560,"ax",@progbits
    .align 5
    .global FUN_8c210560
    .type FUN_8c210560,@function
FUN_8c210560:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c210560,.-FUN_8c210560

    .section .text.FUN_8c210580,"ax",@progbits
    .align 5
    .global FUN_8c210580
    .type FUN_8c210580,@function
FUN_8c210580:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c210580,.-FUN_8c210580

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
    .long	KM_TEXTURE_WRITE
.LFUN_8c2105a0_1cc:
    .long	KM_MIP_4BPP
.LFUN_8c2105a0_1d0:
    .long	KM_MIP_4BPP_ALT
    .balign 32
    .size FUN_8c2105a0,.-FUN_8c2105a0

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
    .long	KM_TEXTURE_WRITE
.LFUN_8c210780_bc:
    .long	KM_MIP_8BPP_ALT
.LFUN_8c210780_c0:
    .long	KM_MIP_8BPP
    .balign 32
    .size FUN_8c210780,.-FUN_8c210780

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
    .long	KM_TEXTURE_WRITE
.LFUN_8c210860_dc:
    .long	KM_MIP_OFFSETS+184
.LFUN_8c210860_e0:
    .long	KM_MIP_OFFSETS+140
    .balign 32
    .size FUN_8c210860,.-FUN_8c210860

    .section .text.FUN_8c210960,"ax",@progbits
    .align 5
    .global FUN_8c210960
    .type FUN_8c210960,@function
FUN_8c210960:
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
    mov.l	.LFUN_8c210960_1a8,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r12
    mov	r8,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c210960_8a
    mov	#4,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c210960_a0
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c210960_1a2,r1
    add	r1,r5
    mov.l	.LFUN_8c210960_1ac,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r13,r3
    mov	r8,r0
    cmp/eq	#2,r0
    bf	.LFUN_8c210960_56
    mov	r14,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    bra	.LFUN_8c210960_68
    nop
.LFUN_8c210960_56:
    mov	#0,r2
    mov	#3,r7
.LFUN_8c210960_5a:
    mov	r2,r0
    add	#2,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c210960_5a
.LFUN_8c210960_68:
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c210960_1a2,r1
    add	r1,r9
    mov.l	.LFUN_8c210960_1b0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c210960_1b4,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c210960_8a:
    bra	.LFUN_8c210960_188
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210960_a0:
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c210960_1a4,r1
    add	r1,r5
    mov.l	.LFUN_8c210960_1b8,r2
    mov	r12,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    add	r1,r5
    mov.l	.LFUN_8c210960_1ac,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov	r13,r3
    mov	#0,r2
    mov	#9,r7
.LFUN_8c210960_c4:
    mov	r2,r0
    add	#6,r0
    mov.b	@r3+,r1
    mov.b	r1,@(r0,r14)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c210960_c4
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c210960_1a4,r1
    add	r1,r9
    mov.l	.LFUN_8c210960_1b8,r2
    mov	r12,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r11
    add	r11,r9
    mov.l	.LFUN_8c210960_1b0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c210960_1b4,r8
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r8
    nop
    mov.l	.LFUN_8c210960_1bc,r1
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r1),r0
    cmp/eq	#16,r0
    bt	.LFUN_8c210960_124
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c210960_1a6,r1
    add	r1,r9
    mov	r13,r5
    add	#10,r5
    mov	r0,r6
    add	#-16,r6
    mov	r9,r4
    add	r11,r4
    jsr	@r8
    nop
.LFUN_8c210960_124:
    mov.l	@(28,r10),r5
    mov.w	.LFUN_8c210960_1a4,r1
    add	r1,r5
    mov.l	.LFUN_8c210960_1b8,r1
    mov	r12,r8
    shll2	r8
    mov	r1,r0
    mov.l	@(r0,r8),r1
    add	r1,r5
    mov.l	.LFUN_8c210960_1ac,r1
    mov	r14,r4
    mov	#16,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c210960_1bc,r1
    mov	r1,r0
    mov.l	@(r0,r8),r1
    mov	r13,r3
    add	r1,r3
    add	#-6,r3
    mov	#0,r2
    mov	#5,r7
.LFUN_8c210960_150:
    mov.b	@r3+,r1
    mov	r14,r0
    mov.b	r1,@(r0,r2)
    add	#1,r2
    cmp/gt	r7,r2
    bf	.LFUN_8c210960_150
    mov.l	@(28,r10),r9
    mov.w	.LFUN_8c210960_1a4,r1
    add	r1,r9
    mov.l	.LFUN_8c210960_1b8,r1
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    add	r1,r9
    mov.l	.LFUN_8c210960_1b0,r8
    mov	r14,r4
    jsr	@r8
    nop
    mov	r14,r4
    add	#32,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c210960_1b4,r1
    mov	r9,r4
    mov	r14,r5
    mov	#16,r6
    jsr	@r1
    nop
.LFUN_8c210960_188:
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
.LFUN_8c210960_1a2:
    .short	0x0800
.LFUN_8c210960_1a4:
    .short	0x07fa
.LFUN_8c210960_1a6:
    .short	0x080a
.LFUN_8c210960_1a8:
    .long	FUN_8c20fd20
.LFUN_8c210960_1ac:
    .long	FUN_8c217ac0
.LFUN_8c210960_1b0:
    .long	_kmyPurgeCache
.LFUN_8c210960_1b4:
    .long	KM_TEXTURE_WRITE
.LFUN_8c210960_1b8:
    .long	KM_MIP_VQ_ALT
.LFUN_8c210960_1bc:
    .long	KM_MIP_VQ
    .size FUN_8c210960,.-FUN_8c210960
#endif

    .section .text.FUN_8c210b20,"ax",@progbits
    .align 5
    .global FUN_8c210b20
    .type FUN_8c210b20,@function
FUN_8c210b20:
    mov.l	r14,@-r15
    mov	r15,r14
    extu.b	r4,r4
    exts.b	r4,r1
    cmp/pz	r1
    mov	#4,r0
    bf	.LFUN_8c210b20_10
    mov	#3,r0
.LFUN_8c210b20_10:
    mov	#111,r1
    cmp/hi	r1,r4
    bt	.LFUN_8c210b20_20
    mov	r4,r1
    add	#16,r1
    mov	#-5,r2
    shad	r2,r1
    extu.b	r1,r0
.LFUN_8c210b20_20:
    mov.w	.LFUN_8c210b20_38,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c210b20_30
    mov	r4,r1
    add	#-15,r1
    mov	#-5,r2
    shad	r2,r1
    extu.b	r1,r0
.LFUN_8c210b20_30:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c210b20_38:
    .short	0x008f
    .balign 32
    .size FUN_8c210b20,.-FUN_8c210b20

    .section .text.FUN_8c210b60,"ax",@progbits
    .align 5
    .global FUN_8c210b60
    .type FUN_8c210b60,@function
FUN_8c210b60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    and	#252,r0
    or	#2,r0
    sub	r0,r4
    mov	r4,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c210b60,.-FUN_8c210b60

    .section .text.FUN_8c210b80,"ax",@progbits
    .align 5
    .global FUN_8c210b80
    .type FUN_8c210b80,@function
FUN_8c210b80:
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
    .balign 32
    .size FUN_8c210b80,.-FUN_8c210b80

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c210ba0_jp,"ax",@progbits
    .align 5
    .global FUN_8c210ba0_jp
    .type FUN_8c210ba0_jp,@function
FUN_8c210ba0_jp:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c210ba0_jp_20,r1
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
.LFUN_8c210ba0_jp_20:
    .short	0x00f0
    .balign 32
    .size FUN_8c210ba0_jp,.-FUN_8c210ba0_jp
#endif

    .section .text.FUN_8c210be0,"ax",@progbits
    .align 5
    .global FUN_8c210be0
    .type FUN_8c210be0,@function
FUN_8c210be0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c210be0_38,r1
    extu.b	r8,r4
    jsr	@r1
    nop
    mov	r0,r2
    mov	#5,r1
    shld	r1,r2
    add	#123,r1
    and	r2,r1
    tst	r1,r1
    bf	.LFUN_8c210be0_26
    mov	r8,r0
    bra	.LFUN_8c210be0_2a
    nop
.LFUN_8c210be0_26:
    mov	r8,r0
    add	#-31,r0
.LFUN_8c210be0_2a:
    sub	r2,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210be0_38:
    .long	FUN_8c210b20
    .balign 32
    .size FUN_8c210be0,.-FUN_8c210be0

    .section .text.FUN_8c210c20,"ax",@progbits
    .align 5
    .global FUN_8c210c20
    .type FUN_8c210c20,@function
FUN_8c210c20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c210c20_40,r1
    extu.b	r8,r4
    jsr	@r1
    nop
    mov	r0,r4
    shlr	r4
    extu.b	r4,r4
    shll8	r4
    shlr2	r4
    mov.w	.LFUN_8c210c20_3c,r1
    and	r4,r1
    tst	r1,r1
    bf	.LFUN_8c210c20_2a
    mov	r8,r0
    bra	.LFUN_8c210c20_2e
    nop
.LFUN_8c210c20_2a:
    mov	r8,r0
    add	#-63,r0
.LFUN_8c210c20_2e:
    sub	r4,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210c20_3c:
    .short	0x0080
    nop
.LFUN_8c210c20_40:
    .long	FUN_8c210b20
    .balign 32
    .size FUN_8c210c20,.-FUN_8c210c20

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_EU)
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
    .long	FUN_8c210ba0_jp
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

    .section .text.FUN_8c210f80,"ax",@progbits
    .align 5
    .global FUN_8c210f80
    .type FUN_8c210f80,@function
FUN_8c210f80:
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
    bt	.LFUN_8c210f80_fc
.LFUN_8c210f80_1c:
    mov	#0,r6
    mov	r10,r3
    mov	r8,r7
    tst	r8,r8
    bt	.LFUN_8c210f80_ea
.LFUN_8c210f80_26:
    mov.l	.LFUN_8c210f80_10c,r1
    cmp/eq	r1,r4
    bf	.LFUN_8c210f80_4a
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
    bra	.LFUN_8c210f80_c4
    nop
.LFUN_8c210f80_4a:
    mov.l	.LFUN_8c210f80_110,r1
    cmp/eq	r1,r4
    bf	.LFUN_8c210f80_a0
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
    bra	.LFUN_8c210f80_d0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210f80_a0:
    tst	r4,r4
    bf	.LFUN_8c210f80_d2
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
.LFUN_8c210f80_c4:
    or	r0,r2
    add	#-1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shlr2	r1
    shlr	r1
.LFUN_8c210f80_d0:
    or	r1,r2
.LFUN_8c210f80_d2:
    mov	r6,r1
    or	r9,r1
    mov	r1,r0
    add	r1,r0
    mov.w	r2,@(r0,r11)
    add	#4,r3
    mov.l	.LFUN_8c210f80_114,r1
    add	r1,r6
    mov.l	.LFUN_8c210f80_118,r1
    and	r1,r6
    dt	r7
    bf	.LFUN_8c210f80_26
.LFUN_8c210f80_ea:
    mov	r8,r1
    shll2	r1
    add	r1,r10
    mov.l	.LFUN_8c210f80_11c,r1
    add	r1,r9
    mov.l	.LFUN_8c210f80_120,r1
    and	r1,r9
    dt	r5
    bf	.LFUN_8c210f80_1c
.LFUN_8c210f80_fc:
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210f80_10c:
    .long	0x08000000
.LFUN_8c210f80_110:
    .long	0x10000000
.LFUN_8c210f80_114:
    .long	0x55555556
.LFUN_8c210f80_118:
    .long	0xaaaaaaaa
.LFUN_8c210f80_11c:
    .long	0xaaaaaaab
.LFUN_8c210f80_120:
    .long	0x55555555
    .balign 32, 0
    .size FUN_8c210f80,.-FUN_8c210f80

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c211a40,"ax",@progbits
    .align 5
    .global FUN_8c211a40
    .type FUN_8c211a40,@function
FUN_8c211a40:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.l	.LFUN_8c211a40_7c,r1
    mov.l	@(8,r1),r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c211a40_60
    mov	r14,r4
    mov	r14,r5
    add	#4,r5
    mov.l	.LFUN_8c211a40_80,r1
    jsr	@r1
    nop
    mov.l	@r14,r2
    mov.l	@(4,r14),r1
    cmp/ge	r1,r2
    bt	.LFUN_8c211a40_36
    mov.l	.LFUN_8c211a40_84,r1
    mov	#1,r4
    bra	.LFUN_8c211a40_3a
    nop
.LFUN_8c211a40_36:
    mov.l	.LFUN_8c211a40_84,r1
    mov	#0,r4
.LFUN_8c211a40_3a:
    mov	r8,r5
    mov	r9,r6
    jsr	@r1
    nop
    bra	.LFUN_8c211a40_6c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c211a40_60:
    mov.l	.LFUN_8c211a40_84,r1
    mov	#1,r4
    mov	r8,r5
    mov	r9,r6
    jsr	@r1
    nop
.LFUN_8c211a40_6c:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c211a40_7c:
    .long	_kmiDeviceExtension
.LFUN_8c211a40_80:
    .long	FUN_8c2123e0
.LFUN_8c211a40_84:
    .long	FUN_8c212de0
    .balign 32
    .size FUN_8c211a40,.-FUN_8c211a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c211f60,"ax",@progbits
    .align 5
    .global FUN_8c211f60
    .type FUN_8c211f60,@function
FUN_8c211f60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r8
    mov.l	.LFUN_8c211f60_3c,r10
    jsr	@r10
    nop
    mov.l	.LFUN_8c211f60_40,r9
    mov	r0,r4
    jsr	@r9
    nop
    tst	r0,r0
    bt	.LFUN_8c211f60_2c
    mov	r8,r4
    jsr	@r10
    nop
    mov	r0,r4
    jsr	@r9
    nop
.LFUN_8c211f60_2c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c211f60_3c:
    .long	FUN_8c214480
.LFUN_8c211f60_40:
    .long	FUN_8c211e60
    .balign 32
    .size FUN_8c211f60,.-FUN_8c211f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c211f60,"ax",@progbits
    .align 5
    .global FUN_8c211f60
    .type FUN_8c211f60,@function
FUN_8c211f60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r8
    mov.l	.LFUN_8c211f60_3c,r10
    jsr	@r10
    nop
    mov.l	.LFUN_8c211f60_40,r9
    mov	r0,r4
    jsr	@r9
    nop
    tst	r0,r0
    bt	.LFUN_8c211f60_2c
    mov	r8,r4
    jsr	@r10
    nop
    mov	r0,r4
    jsr	@r9
    nop
.LFUN_8c211f60_2c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c211f60_3c:
    .long	FUN_8c214480
.LFUN_8c211f60_40:
    .long	FUN_8c211ae0
    .balign 32
    .size FUN_8c211f60,.-FUN_8c211f60
#endif

    .section .text.FUN_8c212540,"ax",@progbits
    .align 5
    .global FUN_8c212540
    .type FUN_8c212540,@function
FUN_8c212540:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(12,r4),r0
    mov.w	.LFUN_8c212540_a8,r1
    mov	r0,r3
    add	r1,r3
    mov.w	.LFUN_8c212540_aa,r1
    and	r1,r3
    mov.l	@(16,r4),r1
    mov	r0,r6
    add	r1,r6
    mov.w	.LFUN_8c212540_ac,r1
    cmp/hi	r1,r5
    bt	.LFUN_8c212540_40
    cmp/hs	r6,r3
    bt	.LFUN_8c212540_a0
    mov.l	@(12,r4),r0
    mov	r3,r1
    sub	r0,r1
    cmp/hs	r5,r1
    bt	.LFUN_8c212540_a0
    mov	r6,r1
    sub	r3,r1
    cmp/hs	r5,r1
    mov	#-1,r0
    bf	.LFUN_8c212540_a0
    mov	r3,r0
    bra	.LFUN_8c212540_a0
    nop
    nop
    nop
    nop
.LFUN_8c212540_40:
    mov.l	@(12,r4),r7
    mov	r3,r2
    sub	r7,r2
    mov.w	.LFUN_8c212540_ae,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c212540_80
    mov.w	.LFUN_8c212540_ac,r0
    mov	r7,r1
    add	r0,r1
    mov	r3,r2
    sub	r1,r2
    mov	r2,r1
    add	r5,r1
    cmp/hi	r6,r1
    bf	.LFUN_8c212540_96
    bra	.LFUN_8c212540_9e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c212540_80:
    mov.w	.LFUN_8c212540_a8,r1
    add	r1,r3
    mov.l	@(12,r4),r1
    mov.w	.LFUN_8c212540_ac,r0
    add	r0,r1
    mov	r3,r2
    sub	r1,r2
    mov	r2,r1
    add	r5,r1
    cmp/hi	r6,r1
    bt	.LFUN_8c212540_9e
.LFUN_8c212540_96:
    sub	r0,r3
    mov	r3,r0
    bra	.LFUN_8c212540_a0
    nop
.LFUN_8c212540_9e:
    mov	#-1,r0
.LFUN_8c212540_a0:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c212540_a8:
    .short	0x0800
.LFUN_8c212540_aa:
    .short	0xf800
.LFUN_8c212540_ac:
    .short	0x02b0
.LFUN_8c212540_ae:
    .short	0x02af
    .balign 32
    .size FUN_8c212540,.-FUN_8c212540

    .section .text.FUN_8c213720,"ax",@progbits
    .align 5
    .global FUN_8c213720
    .type FUN_8c213720,@function
FUN_8c213720:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@r4,r1
    tst	r1,r1
    bf	.LFUN_8c213720_16
    mov.l	r1,@(4,r6)
    mov.l	r1,@(8,r6)
    mov.l	r6,@r4
    mov.l	r6,@r5
    bra	.LFUN_8c213720_24
    nop
.LFUN_8c213720_16:
    mov.l	@r4,r1
    mov.l	@(4,r1),r2
    mov.l	r2,@(4,r6)
    mov.l	@r4,r2
    mov.l	r2,@(8,r6)
    mov.l	r6,@(4,r1)
    mov.l	r6,@r4
.LFUN_8c213720_24:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c213720,.-FUN_8c213720

    .section .text.FUN_8c213760,"ax",@progbits
    .align 5
    .global FUN_8c213760
    .type FUN_8c213760,@function
FUN_8c213760:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(8,r6),r1
    tst	r1,r1
    bf	.LFUN_8c213760_12
    mov.l	r5,@r4
    mov.l	r6,@(4,r5)
    bra	.LFUN_8c213760_1a
    nop
.LFUN_8c213760_12:
    mov.l	@(8,r6),r1
    mov.l	r5,@(4,r1)
    mov.l	r6,@(4,r5)
    mov.l	@(8,r6),r1
.LFUN_8c213760_1a:
    mov.l	r1,@(8,r5)
    mov.l	r5,@(8,r6)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c213760,.-FUN_8c213760

    .section .text.FUN_8c2137a0,"ax",@progbits
    .align 5
    .global FUN_8c2137a0
    .type FUN_8c2137a0,@function
FUN_8c2137a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(4,r6),r2
    mov.l	@(8,r6),r3
    tst	r2,r2
    bf	.LFUN_8c2137a0_12
    mov.l	r3,@r4
    bra	.LFUN_8c2137a0_16
    nop
.LFUN_8c2137a0_12:
    mov.l	@(8,r6),r1
    mov.l	r1,@(8,r2)
.LFUN_8c2137a0_16:
    mov.l	@(8,r6),r1
    tst	r1,r1
    bf	.LFUN_8c2137a0_24
    mov.l	@(4,r6),r1
    mov.l	r1,@r5
    bra	.LFUN_8c2137a0_28
    nop
.LFUN_8c2137a0_24:
    mov.l	@(4,r6),r1
    mov.l	r1,@(4,r3)
.LFUN_8c2137a0_28:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2137a0,.-FUN_8c2137a0

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2138a0,"ax",@progbits
    .align 5
    .global FUN_8c2138a0
    .type FUN_8c2138a0,@function
FUN_8c2138a0:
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
    mov.l	r4,@r14
    mov	r5,r11
    mov	#0,r13
    mov.l	@r4,r6
    tst	r6,r6
    bt	.LFUN_8c2138a0_a6
    mov	r6,r8
    mov	r8,r9
.LFUN_8c2138a0_24:
    mov.l	@(12,r8),r2
    mov.l	@(12,r9),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c2138a0_2e
    mov	r8,r9
.LFUN_8c2138a0_2e:
    mov.l	@(8,r8),r8
    add	#1,r13
    tst	r8,r8
    bf	.LFUN_8c2138a0_24
    mov	#1,r1
    cmp/gt	r1,r13
    bf	.LFUN_8c2138a0_a6
    mov.l	@r11,r1
    cmp/eq	r9,r1
    bt	.LFUN_8c2138a0_5a
    mov.l	.LFUN_8c2138a0_c0,r1
    mov.l	@r14,r4
    mov	r11,r5
    mov	r9,r6
    jsr	@r1
    nop
    mov.l	@r11,r6
    mov.l	.LFUN_8c2138a0_c4,r1
    mov	r11,r4
    mov	r9,r5
    jsr	@r1
    nop
.LFUN_8c2138a0_5a:
    add	#-2,r13
    mov	r13,r10
    mov	#0,r12
    cmp/ge	r13,r12
    bt	.LFUN_8c2138a0_a6
.LFUN_8c2138a0_64:
    mov.l	@r14,r1
    mov.l	@r1,r8
    mov	r8,r9
    mov	#0,r3
    cmp/ge	r10,r3
    bt	.LFUN_8c2138a0_82
.LFUN_8c2138a0_70:
    mov.l	@(8,r8),r8
    mov.l	@(12,r8),r2
    mov.l	@(12,r9),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c2138a0_7c
    mov	r8,r9
.LFUN_8c2138a0_7c:
    add	#1,r3
    cmp/ge	r10,r3
    bf	.LFUN_8c2138a0_70
.LFUN_8c2138a0_82:
    cmp/eq	r9,r8
    bt	.LFUN_8c2138a0_9e
    mov.l	@r14,r4
    mov	r11,r5
    mov	r9,r6
    mov.l	.LFUN_8c2138a0_c0,r1
    jsr	@r1
    nop
    mov	r11,r4
    mov	r9,r5
    mov	r8,r6
    mov.l	.LFUN_8c2138a0_c4,r1
    jsr	@r1
    nop
.LFUN_8c2138a0_9e:
    add	#-1,r10
    add	#1,r12
    cmp/ge	r13,r12
    bf	.LFUN_8c2138a0_64
.LFUN_8c2138a0_a6:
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
    nop
.LFUN_8c2138a0_c0:
    .long	FUN_8c2137a0
.LFUN_8c2138a0_c4:
    .long	FUN_8c213760
    .balign 32
    .size FUN_8c2138a0,.-FUN_8c2138a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define FUN_8c2136e0 FUN_0c209580
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c213980,"ax",@progbits
    .align 5
    .global FUN_8c213980
    .type FUN_8c213980,@function
FUN_8c213980:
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
    bf	.LFUN_8c213980_20
    bra	.LFUN_8c213980_224
    nop
.LFUN_8c213980_20:
    tst	r8,r8
    bra	.LFUN_8c213980_21e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213980_40:
    mov	#3,r0
    bra	.LFUN_8c213980_226
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213980_60:
    mov	#0,r9
    mov.l	@r8,r0
    tst	#96,r0
    bf	.LFUN_8c213980_7e
    mov.w	.LFUN_8c213980_1b2,r2
    and	r0,r2
    mov.w	.LFUN_8c213980_1b4,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c213980_7e
    mov.w	.LFUN_8c213980_1b6,r1
    mov	r0,r2
    and	r1,r2
    add	#-2,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213980_80
.LFUN_8c213980_7e:
    mov	#1,r9
.LFUN_8c213980_80:
    mov.w	.LFUN_8c213980_1b8,r1
    mov.l	@r8,r3
    tst	r1,r3
    bf	.LFUN_8c213980_a0
    mov.w	.LFUN_8c213980_1ba,r1
    mov	r3,r2
    and	r1,r2
    add	#-2,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c213980_a0
    mov.w	.LFUN_8c213980_1bc,r1
    mov	r3,r2
    and	r1,r2
    add	#-2,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213980_a2
.LFUN_8c213980_a0:
    mov	#2,r9
.LFUN_8c213980_a2:
    tst	r9,r9
    bf	.LFUN_8c213980_aa
    bra	.LFUN_8c213980_1e0
    nop
.LFUN_8c213980_aa:
    mov.l	@(12,r10),r0
    mov.l	@(16,r10),r1
    mov	r0,r2
    add	r1,r2
    mov.l	@(12,r8),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213980_190
    and	#31,r0
    tst	r0,r0
    bt	.LFUN_8c213980_10a
    mov.l	.LFUN_8c213980_1c0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c213980_40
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
    bf	.LFUN_8c213980_100
    mov.l	.LFUN_8c213980_1c4,r1
    mov	r12,r4
    mov	r11,r5
    mov	r0,r6
    jsr	@r1
    nop
    bra	.LFUN_8c213980_10a
    nop
    nop
    nop
    nop
    nop
.LFUN_8c213980_100:
    mov.l	.LFUN_8c213980_1c8,r1
    mov	r11,r4
    mov	r0,r5
    jsr	@r1
    nop
.LFUN_8c213980_10a:
    mov.l	@(12,r8),r5
    mov.l	@(16,r8),r6
    mov.l	.LFUN_8c213980_1cc,r1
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
    bf	.LFUN_8c213980_138
    mov.l	@(20,r8),r2
    mov.l	@(12,r8),r1
    mov.l	r1,@(28,r2)
    bra	.LFUN_8c213980_164
    nop
.LFUN_8c213980_138:
    mov.l	@(20,r8),r1
    mov.l	@(12,r8),r2
    mov.l	r2,@(8,r1)
    mov	#0,r7
    mov	r3,r1
    shlr2	r1
    mov	r1,r2
    shll2	r2
    mov	#15,r6
.LFUN_8c213980_14a:
    mov.l	@(20,r8),r1
    mov	r7,r0
    shll2	r0
    add	#12,r1
    mov.l	@(r0,r1),r3
    tst	r3,r3
    bt	.LFUN_8c213980_15e
    mov.l	@(28,r3),r1
    sub	r2,r1
    mov.l	r1,@(28,r3)
.LFUN_8c213980_15e:
    add	#1,r7
    cmp/gt	r6,r7
    bf	.LFUN_8c213980_14a
.LFUN_8c213980_164:
    mov.l	@(8,r10),r9
    tst	r9,r9
    bt	.LFUN_8c213980_190
    mov.l	@(12,r10),r2
    mov.l	@(16,r10),r3
    add	r3,r2
    mov.l	@(12,r9),r1
    cmp/eq	r1,r2
    bf	.LFUN_8c213980_190
    mov.l	@(16,r9),r1
    add	r3,r1
    mov.l	r1,@(16,r10)
    mov.l	.LFUN_8c213980_1d0,r1
    mov	r12,r4
    mov	r11,r5
    mov	r9,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c213980_1d4,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_8c213980_190:
    tst	r8,r8
    bt	.LFUN_8c213980_1aa
    mov.l	@(12,r10),r2
    mov	r2,r3
    mov.l	@(12,r8),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c213980_1aa
.LFUN_8c213980_19e:
    mov.l	@(8,r8),r8
    tst	r8,r8
    bt	.LFUN_8c213980_1aa
    mov.l	@(12,r8),r1
    cmp/gt	r1,r3
    bt	.LFUN_8c213980_19e
.LFUN_8c213980_1aa:
    tst	r8,r8
    bf	.LFUN_8c213980_21c
    bra	.LFUN_8c213980_224
    nop
.LFUN_8c213980_1b2:
    .short	0x0082
.LFUN_8c213980_1b4:
    .short	0x0080
.LFUN_8c213980_1b6:
    .short	0x0102
.LFUN_8c213980_1b8:
    .short	0x0600
.LFUN_8c213980_1ba:
    .short	0x0802
.LFUN_8c213980_1bc:
    .short	0x1002
    nop
.LFUN_8c213980_1c0:
    .long	FUN_8c2136a0
.LFUN_8c213980_1c4:
    .long	FUN_8c213720
.LFUN_8c213980_1c8:
    .long	FUN_8c213760
.LFUN_8c213980_1cc:
    .long	FUN_8c2137e0
.LFUN_8c213980_1d0:
    .long	FUN_8c2137a0
.LFUN_8c213980_1d4:
    .long	FUN_8c2136e0
    nop
    nop
    nop
    nop
.LFUN_8c213980_1e0:
    tst	r10,r10
    bt	.LFUN_8c213980_1fa
    mov.l	@(12,r10),r2
    mov.l	@(12,r8),r1
    mov	r1,r3
    cmp/ge	r1,r2
    bt	.LFUN_8c213980_1fa
.LFUN_8c213980_1ee:
    mov.l	@(8,r10),r10
    tst	r10,r10
    bt	.LFUN_8c213980_1fa
    mov.l	@(12,r10),r1
    cmp/ge	r3,r1
    bf	.LFUN_8c213980_1ee
.LFUN_8c213980_1fa:
    tst	r10,r10
    bt	.LFUN_8c213980_224
    tst	r8,r8
    bt	.LFUN_8c213980_218
    mov.l	@(12,r10),r2
    mov	r2,r3
    mov.l	@(12,r8),r1
    cmp/gt	r1,r2
    bf	.LFUN_8c213980_218
.LFUN_8c213980_20c:
    mov.l	@(8,r8),r8
    tst	r8,r8
    bt	.LFUN_8c213980_218
    mov.l	@(12,r8),r1
    cmp/gt	r1,r3
    bt	.LFUN_8c213980_20c
.LFUN_8c213980_218:
    tst	r8,r8
    bt	.LFUN_8c213980_224
.LFUN_8c213980_21c:
    tst	r10,r10
.LFUN_8c213980_21e:
    bt	.LFUN_8c213980_224
    bra	.LFUN_8c213980_60
    nop
.LFUN_8c213980_224:
    mov	#0,r0
.LFUN_8c213980_226:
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
    .size FUN_8c213980,.-FUN_8c213980
#endif

    .section .text.FUN_8c214040,"ax",@progbits
    .align 5
    .global FUN_8c214040
    .type FUN_8c214040,@function
FUN_8c214040:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r3
    mov.l	@(12,r5),r0
    cmp/eq	#16,r0
    bt	.LFUN_8c214040_80
    mov	#16,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c214040_20
    cmp/eq	#8,r0
    bt	.LFUN_8c214040_40
    bra	.LFUN_8c214040_140
    nop
    nop
    nop
.LFUN_8c214040_20:
    cmp/eq	#32,r0
    bt	.LFUN_8c214040_c0
    cmp/eq	#64,r0
    bt	.LFUN_8c214040_100
    bra	.LFUN_8c214040_140
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214040_40:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_5c
    mov.w	.LFUN_8c214040_160,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#32,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_164,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_5c:
    mov.w	.LFUN_8c214040_166,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#32,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_168,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214040_80:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_9c
    mov.w	.LFUN_8c214040_16a,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#96,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_16c,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_9c:
    mov.w	.LFUN_8c214040_16e,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_162,r1
    mov.l	r1,@(4,r3)
    mov	#64,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_170,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214040_c0:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_dc
    mov.w	.LFUN_8c214040_172,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_174,r1
    mov.l	r1,@(4,r3)
    mov.w	.LFUN_8c214040_176,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_178,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_dc:
    mov.w	.LFUN_8c214040_17a,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_17c,r1
    bra	.LFUN_8c214040_122
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214040_100:
    mov.l	@(24,r5),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c214040_11c
    mov.l	.LFUN_8c214040_188,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_17e,r1
    mov.l	r1,@(4,r3)
    mov.w	.LFUN_8c214040_180,r1
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_182,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
.LFUN_8c214040_11c:
    mov.w	.LFUN_8c214040_184,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c214040_186,r1
.LFUN_8c214040_122:
    mov.l	r1,@(4,r3)
    mov.l	r1,@(8,r3)
    mov.w	.LFUN_8c214040_166,r1
    mov.l	r1,@(12,r3)
    bra	.LFUN_8c214040_146
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214040_140:
    mov	#0,r0
    bra	.LFUN_8c214040_156
    nop
.LFUN_8c214040_146:
    mov.w	.LFUN_8c214040_17e,r4
    mov.l	@(4,r3),r5
    mov.l	.LFUN_8c214040_18c,r2
    jsr	@r2
    nop
    sts	fpul,r2
    mov.l	r2,@(16,r3)
    mov	#1,r0
.LFUN_8c214040_156:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c214040_160:
    .short	0x2000
.LFUN_8c214040_162:
    .short	0x0080
.LFUN_8c214040_164:
    .short	0x0fa0
.LFUN_8c214040_166:
    .short	0x1000
.LFUN_8c214040_168:
    .short	0x0f90
.LFUN_8c214040_16a:
    .short	0x4000
.LFUN_8c214040_16c:
    .short	0x0fe0
.LFUN_8c214040_16e:
    .short	0x3000
.LFUN_8c214040_170:
    .short	0x0fc0
.LFUN_8c214040_172:
    .short	0x6000
.LFUN_8c214040_174:
    .short	0x0200
.LFUN_8c214040_176:
    .short	0x0160
.LFUN_8c214040_178:
    .short	0x0f60
.LFUN_8c214040_17a:
    .short	0x5000
.LFUN_8c214040_17c:
    .short	0x0100
.LFUN_8c214040_17e:
    .short	0x0800
.LFUN_8c214040_180:
    .short	0x0560
.LFUN_8c214040_182:
    .short	0x0d60
.LFUN_8c214040_184:
    .short	0x7000
.LFUN_8c214040_186:
    .short	0x0400
.LFUN_8c214040_188:
    .long	0x00008000
.LFUN_8c214040_18c:
    .long	___udivsi3_i4
    .balign 32
    .size FUN_8c214040,.-FUN_8c214040

    .section .text.FUN_8c214260,"ax",@progbits
    .align 5
    .global FUN_8c214260
    .type FUN_8c214260,@function
FUN_8c214260:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c214260_c
    mov.l	@r4,r1
.LFUN_8c214260_c:
    mov.l	r1,@(4,r5)
    mov.l	r5,@r4
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c214260,.-FUN_8c214260

    .section .text.FUN_8c214280,"ax",@progbits
    .align 5
    .global FUN_8c214280
    .type FUN_8c214280,@function
FUN_8c214280:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r3
    mov.l	@r4,r2
.LFUN_8c214280_8:
    tst	r2,r2
    bt	.LFUN_8c214280_20
    mov.l	@(4,r2),r1
    cmp/eq	r5,r1
    bf	.LFUN_8c214280_1a
    mov	r2,r3
    mov	#0,r2
    bra	.LFUN_8c214280_8
    nop
.LFUN_8c214280_1a:
    mov.l	@(4,r2),r2
    bra	.LFUN_8c214280_8
    nop
.LFUN_8c214280_20:
    mov.l	@r4,r1
    cmp/eq	r5,r1
    bf	.LFUN_8c214280_2e
    mov.l	@(4,r5),r1
    mov.l	r1,@r4
    bra	.LFUN_8c214280_32
    nop
.LFUN_8c214280_2e:
    mov.l	@(4,r5),r1
    mov.l	r1,@(4,r3)
.LFUN_8c214280_32:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c214280,.-FUN_8c214280

    .section .text.FUN_8c214440,"ax",@progbits
    .align 5
    .global FUN_8c214440
    .type FUN_8c214440,@function
FUN_8c214440:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#-8,r1
    mov	r4,r0
    and	r1,r0
    shlr	r0
    mov	#3,r1
    and	r4,r1
    add	r1,r0
    mov	#4,r1
    and	r4,r1
    tst	r1,r1
    bt	.LFUN_8c214440_1e
    mov.l	.LFUN_8c214440_30,r1
    add	r1,r0
.LFUN_8c214440_1e:
    mov.l	.LFUN_8c214440_34,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c214440_28
    mov.l	.LFUN_8c214440_30,r1
    add	r1,r0
.LFUN_8c214440_28:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c214440_30:
    .long	0x00400000
.LFUN_8c214440_34:
    .long	0x007fffff
    .balign 32
    .size FUN_8c214440,.-FUN_8c214440

    .section .text.FUN_8c214480,"ax",@progbits
    .align 5
    .global FUN_8c214480
    .type FUN_8c214480,@function
FUN_8c214480:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r2
    mov	#0,r3
    mov.l	.LFUN_8c214480_68,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c214480_40
    mov.l	.LFUN_8c214480_6c,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c214480_1a
    mov	#4,r3
    mov.l	.LFUN_8c214480_70,r1
    add	r1,r2
.LFUN_8c214480_1a:
    mov	#-4,r0
    and	r2,r0
    add	r0,r0
    mov	#3,r1
    and	r2,r1
    add	r1,r0
    add	r3,r0
    bra	.LFUN_8c214480_5e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214480_40:
    mov.l	.LFUN_8c214480_74,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c214480_4c
    mov	#4,r3
    mov.l	.LFUN_8c214480_70,r1
    add	r1,r2
.LFUN_8c214480_4c:
    mov	#-4,r0
    and	r2,r0
    add	r0,r0
    mov	#3,r1
    and	r2,r1
    add	r1,r0
    add	r3,r0
    mov.l	.LFUN_8c214480_78,r1
    add	r1,r0
.LFUN_8c214480_5e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c214480_68:
    .long	0x007fffff
.LFUN_8c214480_6c:
    .long	0x003fffff
.LFUN_8c214480_70:
    .long	0xffc00000
.LFUN_8c214480_74:
    .long	0x00bfffff
.LFUN_8c214480_78:
    .long	0xff800000
    .balign 32, 0
    .size FUN_8c214480,.-FUN_8c214480

    .section .text.FUN_8c215020,"ax",@progbits
    .align 5
    .global FUN_8c215020
    .type FUN_8c215020,@function
FUN_8c215020:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c215020_28,r9
.LFUN_8c215020_e:
    mov	r8,r4
    jsr	@r9
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c215020_e
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c215020_28:
    .long	FUN_8c214fa0
    .balign 32
    .size FUN_8c215020,.-FUN_8c215020

    .section .text.FUN_8c215060,"ax",@progbits
    .align 5
    .global FUN_8c215060
    .type FUN_8c215060,@function
FUN_8c215060:
    mov.l	r14,@-r15
    mov	r15,r14
    add	#31,r5
    mov	#-32,r1
    and	r1,r5
    mov.l	.LFUN_8c215060_4c,r1
    mov.l	r4,@r1
    mov.l	.LFUN_8c215060_50,r2
    mov	#0,r1
    mov.l	r1,@r2
    add	#4,r2
    mov	#-5,r1
    mov	r5,r3
    shld	r1,r3
    mov	r3,r1
    mov.l	r1,@r2
    add	#4,r2
    mov.w	.LFUN_8c215060_48,r1
    mov.l	r1,@r2
    tst	r5,r5
    bf	.LFUN_8c215060_30
    mov	#0,r0
    bra	.LFUN_8c215060_40
    nop
.LFUN_8c215060_30:
    mov.l	.LFUN_8c215060_54,r2
    mov.l	.LFUN_8c215060_58,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c215060_5c,r1
    mov.l	r5,@r1
    add	#4,r1
    mov	#1,r0
    mov.l	r0,@r1
.LFUN_8c215060_40:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c215060_48:
    .short	0x12c1
    nop
.LFUN_8c215060_4c:
    .long	0xffa00020
.LFUN_8c215060_50:
    .long	0xffa00024
.LFUN_8c215060_54:
    .long	0xa05f6800
.LFUN_8c215060_58:
    .long	0x10000000
.LFUN_8c215060_5c:
    .long	0xa05f6804
    .size FUN_8c215060,.-FUN_8c215060

    .section .text.FUN_8c2165c0,"ax",@progbits
    .align 5
    .global FUN_8c2165c0
    .type FUN_8c2165c0,@function
FUN_8c2165c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32, 0
    .size FUN_8c2165c0,.-FUN_8c2165c0

    .section .text.FUN_8c2178c0,"ax",@progbits
    .align 5
    .global FUN_8c2178c0
    .type FUN_8c2178c0,@function
FUN_8c2178c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r8,r1
    add	r5,r1
    cmp/hi	r1,r8
    bt	.LFUN_8c2178c0_28
    mov.l	.LFUN_8c2178c0_38,r10
    mov	r4,r9
    add	r5,r9
.LFUN_8c2178c0_1c:
    mov	r8,r4
    jsr	@r10
    nop
    add	#32,r8
    cmp/hi	r9,r8
    bf	.LFUN_8c2178c0_1c
.LFUN_8c2178c0_28:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2178c0_38:
    .long	_kmyPurgeCache
    .balign 32
    .size FUN_8c2178c0,.-FUN_8c2178c0

    .section .text.FUN_8c217900,"ax",@progbits
    .align 5
    .global FUN_8c217900
    .type FUN_8c217900,@function
FUN_8c217900:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217900_14,r1
    add	r1,r4
    mov.l	@(0,r4),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217900_14:
    .long	0xa05f8000
    .balign 32
    .size FUN_8c217900,.-FUN_8c217900

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c217920,"ax",@progbits
    .align 5
    .global FUN_8c217920
    .type FUN_8c217920,@function
FUN_8c217920:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217920_1c,r1
    mov.l	.LFUN_8c217920_20,r2
    add	r1,r4
    jsr	@r2
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217920_1c:
    .long	0xa5000000
.LFUN_8c217920_20:
    .long	_kmiMemCopy4
    .balign 32
    .size FUN_8c217920,.-FUN_8c217920
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c217960,"ax",@progbits
    .align 5
    .global FUN_8c217960
    .type FUN_8c217960,@function
FUN_8c217960:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217960_1c,r1
    add	r1,r5
    mov.l	.LFUN_8c217960_20,r1
    jsr	@r1
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217960_1c:
    .long	0xa5000000
.LFUN_8c217960_20:
    .long	_kmiMemCopy4
    .balign 32
    .size FUN_8c217960,.-FUN_8c217960
#endif

    .section .text.FUN_8c217ac0,"ax",@progbits
    .align 5
    .global FUN_8c217ac0
    .type FUN_8c217ac0,@function
FUN_8c217ac0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r8
    mov.l	.LFUN_8c217ac0_34,r1
    add	r1,r5
    mov.l	.LFUN_8c217ac0_38,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c217ac0_3c,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c217ac0_34:
    .long	0xa4000000
.LFUN_8c217ac0_38:
    .long	_kmiMemCopy4
.LFUN_8c217ac0_3c:
    .long	FUN_8c2178c0
    .size FUN_8c217ac0,.-FUN_8c217ac0

    .section .text.FUN_8c217b80,"ax",@progbits
    .align 5
    .global FUN_8c217b80
    .type FUN_8c217b80,@function
FUN_8c217b80:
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
    stc	vbr,r0
    mov.w	.LFUN_8c217b80_4c,r1
    mov.l	r4,@(r0,r1)
    mov.l	.LFUN_8c217b80_50,r6
    mov	#0,r1
    mov.l	r1,@r6
    mov.l	.LFUN_8c217b80_54,r7
    mov.l	r1,@r7
    mov.l	.LFUN_8c217b80_58,r1
    mov	#-1,r2
    mov.l	r2,@r1
    add	#8,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c217b80_5c,r1
    mov.l	r1,@r6
    mov	#14,r1
    mov.l	r1,@r7
    stc	sr,r1
    mov.w	.LFUN_8c217b80_4e,r2
    and	r2,r1
    shll2	r3
    shll2	r3
    or	r3,r1
    ldc	r1,sr
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217b80_4c:
    .short	0x0224
.LFUN_8c217b80_4e:
    .short	0xff0f
.LFUN_8c217b80_50:
    .long	0xa05f6930
.LFUN_8c217b80_54:
    .long	0xa05f6938
.LFUN_8c217b80_58:
    .long	0xa05f6900
.LFUN_8c217b80_5c:
    .long	0x002807ec
    .size FUN_8c217b80,.-FUN_8c217b80

    .section .text.FUN_8c217c20,"ax",@progbits
    .align 5
    .global FUN_8c217c20
    .type FUN_8c217c20,@function
FUN_8c217c20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#1,r0
    mov.l	.LFUN_8c217c20_28,r1
    tst	r1,r4
    bt	.LFUN_8c217c20_1e
    mov	#2,r0
    mov.l	.LFUN_8c217c20_2c,r1
    tst	r1,r4
    bt	.LFUN_8c217c20_16
    mov	#3,r0
.LFUN_8c217c20_16:
    mov.l	.LFUN_8c217c20_30,r1
    tst	r1,r4
    bf	.LFUN_8c217c20_1e
    add	#1,r0
.LFUN_8c217c20_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217c20_28:
    .long	0x02000000
.LFUN_8c217c20_2c:
    .long	0x01000000
.LFUN_8c217c20_30:
    .long	0x00400000
    .balign 32
    .size FUN_8c217c20,.-FUN_8c217c20

    .section .text.FUN_8c219840,"ax",@progbits
    .align 5
    .global FUN_8c219840
    .type FUN_8c219840,@function
FUN_8c219840:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r7
    mov.l	.LFUN_8c219840_7c,r1
    mov	r7,r3
    or	r1,r3
    mov	r7,r1
    sub	r5,r1
    shlr2	r1
    add	#2,r1
    mov.l	.LFUN_8c219840_80,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c219840_84,r1
    mov.l	r1,@(4,r3)
    add	#8,r3
    mov.l	.LFUN_8c219840_88,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c219840_8c,r1
    mov.l	r1,@(4,r3)
    mov	#0,r1
    mov.l	r1,@(8,r3)
    mov	r3,r1
    add	#12,r1
    fldi0	fr2
    fmov	fr2,@r1
    add	#4,r1
    fmov	fr2,@r1
    add	#4,r1
    mova	.LFUN_8c219840_90,r0
    fmov	@r0,fr3
    fmov	fr3,@r1
    mov.l	.LFUN_8c219840_94,r1
    mov.l	r1,@(24,r3)
    mov	r3,r1
    add	#28,r1
    fmov	fr2,@r1
    add	#4,r1
    mova	.LFUN_8c219840_98,r0
    fmov	@r0,fr1
    fmov	fr1,@r1
    add	#4,r1
    fmov	fr3,@r1
    mov.l	.LFUN_8c219840_9c,r1
    mov.l	r1,@(40,r3)
    mov	r3,r1
    add	#44,r1
    mova	.LFUN_8c219840_a0,r0
    fmov	@r0,fr1
    fmov	fr1,@r1
    add	#4,r1
    fmov	fr2,@r1
    add	#4,r1
    fmov	fr3,@r1
    mov.l	.LFUN_8c219840_a4,r1
    mov.l	r1,@(56,r3)
    mov	r7,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c219840_7c:
    .long	0xa5000000
.LFUN_8c219840_80:
    .long	0x80200000
.LFUN_8c219840_84:
    .long	0xf0000000
.LFUN_8c219840_88:
    .long	0x00800000
.LFUN_8c219840_8c:
    .long	0x24900000
.LFUN_8c219840_90:
    .long	0x2edbe6ff
.LFUN_8c219840_94:
    .long	0x80ff0000
.LFUN_8c219840_98:
    .long	0x44a00000
.LFUN_8c219840_9c:
    .long	0x8000ff00
.LFUN_8c219840_a0:
    .long	0x45200000
.LFUN_8c219840_a4:
    .long	0x800000ff
    .balign 32
    .size FUN_8c219840,.-FUN_8c219840

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c219900,"ax",@progbits
    .align 5
    .global FUN_8c219900
    .type FUN_8c219900,@function
FUN_8c219900:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r15,r14
    mov.l	.LFUN_8c219900_30,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c219900_34,r1
    mov.l	r1,@(4,r14)
    mov.l	r1,@(8,r14)
    mov.l	r1,@(12,r14)
    mov.l	r1,@(16,r14)
    mov.l	r1,@(20,r14)
    mov.l	.LFUN_8c219900_38,r1
    mov	r14,r5
    mov	#24,r6
    jsr	@r1
    nop
    add	#24,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c219900_30:
    .long	0x10000000
.LFUN_8c219900_34:
    .long	0x80000000
.LFUN_8c219900_38:
    .long	FUN_8c217920
    .balign 32
    .size FUN_8c219900,.-FUN_8c219900
#endif

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c219900,"ax",@progbits
    .align 5
    .global FUN_8c219900
    .type FUN_8c219900,@function
FUN_8c219900:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r15,r14
    mov.l	.LFUN_8c219900_30,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c219900_34,r1
    mov.l	r1,@(4,r14)
    mov.l	r1,@(8,r14)
    mov.l	r1,@(12,r14)
    mov.l	r1,@(16,r14)
    mov.l	r1,@(20,r14)
    mov.l	.LFUN_8c219900_38,r1
    mov	r14,r5
    mov	#24,r6
    jsr	@r1
    nop
    add	#24,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c219900_30:
    .long	0x10000000
.LFUN_8c219900_34:
    .long	0x80000000
.LFUN_8c219900_38:
    .long	FUN_8c2175a0
    .balign 32
    .size FUN_8c219900,.-FUN_8c219900
#endif

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2175a0,"ax",@progbits
    .align 5
    .global FUN_8c2175a0
    .type FUN_8c2175a0,@function
FUN_8c2175a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2175a0_1c,r1
    mov.l	.LFUN_8c2175a0_20,r2
    add	r1,r4
    jsr	@r2
    nop
    mov	#1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2175a0_1c:
    .long	0xa5000000
.LFUN_8c2175a0_20:
    .long	_kmiMemCopy4
    .balign 32
    .size FUN_8c2175a0,.-FUN_8c2175a0
#endif

#endif
