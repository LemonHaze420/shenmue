#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5800,"ax",@progbits
    .align 5
    .global FUN_8c1f5800
    .type FUN_8c1f5800,@function
FUN_8c1f5800:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5800_40,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f5800_3a,r3
    add	r3,r2
    mov.l	@(28,r2),r1
    mov	r1,r6
    shll2	r6
    mov.l	@(16,r2),r0
    mov	r6,r1
    add	r0,r1
    mov.l	r1,@(16,r2)
    shll16	r4
    mov.w	.LFUN_8c1f5800_3c,r1
    or	r1,r4
    mov.l	r4,@(r0,r6)
    mov.l	@r7,r2
    add	r3,r2
    mov	#1,r1
    mov.l	r1,@(28,r2)
    mov.l	@(32,r2),r1
    add	#4,r1
    mov.l	r1,@(32,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5800_3a:
    .short	0x0fbc
.LFUN_8c1f5800_3c:
    .short	0x0300
    nop
.LFUN_8c1f5800_40:
    .long	_DAT_8c30cf84
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5800_a0,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f5800_9a,r3
    add	r3,r2
    mov.l	@(28,r2),r1
    mov	r1,r6
    shll2	r6
    mov.l	@(16,r2),r0
    mov	r6,r1
    add	r0,r1
    mov.l	r1,@(16,r2)
    shll16	r4
    mov.w	.LFUN_8c1f5800_9c,r1
    or	r1,r4
    mov.l	r4,@(r0,r6)
    mov.l	@r7,r2
    add	r3,r2
    mov	#1,r1
    mov.l	r1,@(28,r2)
    mov.l	@(32,r2),r1
    add	#4,r1
    mov.l	r1,@(32,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5800_9a:
    .short	0x0fbc
.LFUN_8c1f5800_9c:
    .short	0x0200
    nop
.LFUN_8c1f5800_a0:
    .long	_DAT_8c30cf84
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5800_100,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f5800_fa,r3
    add	r3,r2
    mov.l	@(28,r2),r1
    mov	r1,r6
    shll2	r6
    mov.l	@(16,r2),r0
    mov	r6,r1
    add	r0,r1
    mov.l	r1,@(16,r2)
    shll16	r4
    mov.w	.LFUN_8c1f5800_fc,r1
    or	r1,r4
    mov.l	r4,@(r0,r6)
    mov.l	@r7,r2
    add	r3,r2
    mov	#1,r1
    mov.l	r1,@(28,r2)
    mov.l	@(32,r2),r1
    add	#4,r1
    mov.l	r1,@(32,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5800_fa:
    .short	0x0fbc
.LFUN_8c1f5800_fc:
    .short	0x0400
    nop
.LFUN_8c1f5800_100:
    .long	_DAT_8c30cf84
    .balign 32
    .size FUN_8c1f5800,.-FUN_8c1f5800
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5920,"ax",@progbits
    .align 5
    .global FUN_8c1f5920
    .type FUN_8c1f5920,@function
FUN_8c1f5920:
    mov.l	r14,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5920_dc,r2
    mov	r4,r1
    shll2	r1
    add	r1,r1
    add	#4,r1
    mov.l	@r2,r7
    mov	r1,r6
    add	r7,r6
    mov.l	.LFUN_8c1f5920_e0,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r3
    shll2	r3
    mov.w	.LFUN_8c1f5920_d0,r1
    mov	r7,r0
    mov.l	@(r0,r1),r1
    neg	r1,r1
    add	#1,r1
    mov	#96,r2
    mul.l	r2,r1
    sts	macl,r1
    mov	r3,r0
    add	r1,r0
    mov.w	.LFUN_8c1f5920_d2,r1
    add	r7,r1
    mov.l	@(r0,r1),r1
    mov.l	@r1,r1
    mov.l	r1,@r14
    mov	r1,r0
    mov.w	.LFUN_8c1f5920_d4,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c1f5920_4a
    cmp/eq	#-1,r0
    bf	.LFUN_8c1f5920_80
.LFUN_8c1f5920_4a:
    mov.l	@(4,r6),r2
    add	#1,r2
    mov.l	r2,@(4,r6)
    mov.l	.LFUN_8c1f5920_dc,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5920_d6,r0
    mov.l	@(r0,r1),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c1f5920_64
    mov	#0,r7
    mov	#-1,r0
    bra	.LFUN_8c1f5920_a2
    nop
.LFUN_8c1f5920_64:
    mov	#0,r0
    bra	.LFUN_8c1f5920_c6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5920_80:
    mov.l	.LFUN_8c1f5920_dc,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5920_d8,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5920_94
    mov	#1,r1
    or	r14,r1
    bra	.LFUN_8c1f5920_9a
    nop
.LFUN_8c1f5920_94:
    mov	#1,r1
    or	r14,r1
    add	#1,r1
.LFUN_8c1f5920_9a:
    mov.b	@r1,r1
    extu.b	r1,r7
    mov	#0,r0
    mov.l	r0,@(4,r6)
.LFUN_8c1f5920_a2:
    mov	r6,r3
    add	#1,r3
    mov.b	@r6,r1
    mov.b	r1,@r3
    mov.b	r7,@r6
    mov	r6,r2
    add	#2,r2
    mov.b	@r3,r1
    xor	r7,r1
    and	r7,r1
    mov.b	r1,@r2
    mov	r6,r7
    add	#3,r7
    mov.b	@r6,r2
    mov.b	@r3,r1
    or	r2,r1
    xor	r2,r1
    mov.b	r1,@r7
.LFUN_8c1f5920_c6:
    add	#4,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5920_d0:
    .short	0x10b4
.LFUN_8c1f5920_d2:
    .short	0x0fe8
.LFUN_8c1f5920_d4:
    .short	0xff00
.LFUN_8c1f5920_d6:
    .short	0x10dc
.LFUN_8c1f5920_d8:
    .short	0x10c4
    nop
.LFUN_8c1f5920_dc:
    .long	_DAT_8c30cf84
.LFUN_8c1f5920_e0:
    .long	__mp_RootDeviceNo
    .balign 32
    .size FUN_8c1f5920,.-FUN_8c1f5920
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5a20,"ax",@progbits
    .align 5
    .global FUN_8c1f5a20
    .type FUN_8c1f5a20,@function
FUN_8c1f5a20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r4
    mov.l	.LFUN_8c1f5a20_120,r2
    mov	r4,r1
    shll2	r1
    add	r1,r1
    add	#4,r1
    mov.l	@r2,r10
    mov	r1,r5
    add	r10,r5
    mov	#44,r1
    mul.l	r1,r9
    sts	macl,r1
    mov	r1,r7
    add	#40,r7
    mov	r7,r8
    add	r10,r8
    mov	#120,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.w	.LFUN_8c1f5a20_11a,r2
    add	r2,r1
    mov	r1,r6
    add	r10,r6
    mov	r9,r3
    shll2	r3
    mov.w	.LFUN_8c1f5a20_11c,r1
    mov	r10,r0
    mov.l	@(r0,r1),r1
    neg	r1,r1
    add	#1,r1
    mov	#96,r2
    mul.l	r2,r1
    sts	macl,r1
    mov	r3,r2
    add	r1,r2
    mov.w	.LFUN_8c1f5a20_11e,r0
    add	r10,r0
    mov.l	@(r0,r2),r3
    mov	r8,r2
    add	#1,r2
    mov	r7,r0
    mov.b	@(r0,r10),r1
    mov.b	r1,@r2
    add	#4,r2
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	@(28,r8),r1
    tst	r1,r1
    bt	.LFUN_8c1f5a20_7a
    mov.l	r1,@(32,r8)
    mov	#0,r1
    mov.l	r1,@(28,r8)
.LFUN_8c1f5a20_7a:
    mov.l	.LFUN_8c1f5a20_124,r1
    mov	r1,r0
    mov.b	@(r0,r9),r1
    mov	r1,r0
    and	#31,r0
    tst	r0,r0
    bt	.LFUN_8c1f5a20_a0
    add	#-4,r15
    mov.l	r3,@r15
    mov.l	.LFUN_8c1f5a20_128,r1
    mov	r0,r4
    mov	r8,r7
    jsr	@r1
    nop
    bra	.LFUN_8c1f5a20_ac
    nop
    nop
    nop
    nop
.LFUN_8c1f5a20_a0:
    mov.l	.LFUN_8c1f5a20_12c,r1
    mov	r6,r5
    mov	r8,r6
    mov	r3,r7
    jsr	@r1
    nop
.LFUN_8c1f5a20_ac:
    mov	r0,r6
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a20_da
    mov.l	.LFUN_8c1f5a20_120,r1
    mov.l	@r1,r3
    mov	r9,r7
    shll2	r7
    mov.w	.LFUN_8c1f5a20_11c,r0
    mov.l	@(r0,r3),r1
    neg	r1,r1
    add	#1,r1
    mov	#96,r2
    mul.l	r2,r1
    sts	macl,r1
    mov	r7,r0
    add	r1,r0
    mov.w	.LFUN_8c1f5a20_11e,r1
    add	r1,r3
    mov.l	@(r0,r3),r1
    mov.l	r1,@(16,r8)
.LFUN_8c1f5a20_da:
    mov	r8,r3
    add	#13,r3
    mov.b	@r3,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a20_ee
    mov	r8,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.b	r1,@r3
.LFUN_8c1f5a20_ee:
    mov	r8,r3
    add	#12,r3
    mov	r8,r2
    add	#2,r2
    mov.b	@r3,r1
    mov.b	@r2,r2
    or	r2,r1
    mov.b	r1,@r3
    mov	r8,r2
    add	#3,r2
    mov.b	@r2,r2
    or	r2,r1
    mov.b	r1,@r3
    mov	r6,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f5a20_11a:
    .short	0x044c
.LFUN_8c1f5a20_11c:
    .short	0x10b4
.LFUN_8c1f5a20_11e:
    .short	0x0fe8
.LFUN_8c1f5a20_120:
    .long	_DAT_8c30cf84
.LFUN_8c1f5a20_124:
    .long	__mp_Per2APTable
.LFUN_8c1f5a20_128:
    .long	FUN_8c1f5dc0
.LFUN_8c1f5a20_12c:
    .long	FUN_8c1f5940
    .balign 32
    .size FUN_8c1f5a20,.-FUN_8c1f5a20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5c20,"ax",@progbits
    .align 5
    .global FUN_8c1f5c20
    .type FUN_8c1f5c20,@function
FUN_8c1f5c20:
    mov.l	r14,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	@r5+,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c1f5c20_90,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5c20_8a,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5c20_34
    mov	r14,r2
    mov	r4,r3
    add	#11,r3
    mov.b	@r14,r1
    mov.b	r1,@r3
    add	#1,r2
    add	#-1,r3
    mov.b	@r2+,r1
    mov.b	r1,@r3
    add	#-1,r3
    mov.b	@r2+,r1
    mov.b	r1,@r3
    add	#-1,r3
    bra	.LFUN_8c1f5c20_4e
    nop
.LFUN_8c1f5c20_34:
    mov	r14,r2
    mov	r4,r3
    add	#8,r3
    mov.b	@r14,r1
    mov.b	r1,@r3
    add	#1,r2
    add	#1,r3
    mov.b	@r2+,r1
    mov.b	r1,@r3
    add	#1,r3
    mov.b	@r2+,r1
    mov.b	r1,@r3
    add	#1,r3
.LFUN_8c1f5c20_4e:
    mov.b	@r2,r1
    mov.b	r1,@r3
    mov	r4,r1
    add	#8,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.w	.LFUN_8c1f5c20_8c,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c1f5c20_66
    mov	#-1,r1
    bra	.LFUN_8c1f5c20_7c
    nop
.LFUN_8c1f5c20_66:
    mov	r4,r1
    add	#8,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.w	.LFUN_8c1f5c20_8e,r2
    cmp/hi	r2,r1
    bt	.LFUN_8c1f5c20_7a
    mov	#0,r1
    bra	.LFUN_8c1f5c20_7c
    nop
.LFUN_8c1f5c20_7a:
    mov.l	@r5,r1
.LFUN_8c1f5c20_7c:
    mov.l	r1,@(20,r4)
    mov	#0,r0
    add	#4,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5c20_8a:
    .short	0x10c4
.LFUN_8c1f5c20_8c:
    .short	0x00ff
.LFUN_8c1f5c20_8e:
    .short	0x00df
.LFUN_8c1f5c20_90:
    .long	_DAT_8c30cf84
    .balign 32
    .size FUN_8c1f5c20,.-FUN_8c1f5c20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5940,"ax",@progbits
    .align 5
    .global FUN_8c1f5940
    .type FUN_8c1f5940,@function
FUN_8c1f5940:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r10
    mov	r6,r8
    mov	r7,r9
    mov.l	.LFUN_8c1f5940_d0,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f5940_d4,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r8,r3
    add	#2,r3
    mov	r8,r7
    add	#1,r7
    mov.b	@r7,r2
    mov.b	@r8,r1
    xor	r1,r2
    and	r2,r1
    mov.b	r1,@r3
    add	#1,r3
    mov.b	@r8,r2
    mov.b	@r7,r1
    or	r2,r1
    xor	r2,r1
    mov.b	r1,@r3
    mov.l	.LFUN_8c1f5940_d8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5940_ca,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5940_70
    mov	r8,r1
    add	#8,r1
    mov.b	@r1,r1
    extu.b	r1,r2
    mov.w	.LFUN_8c1f5940_cc,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c1f5940_70
    tst	r2,r2
    bt	.LFUN_8c1f5940_70
    mov.l	@r9,r5
    extu.b	r5,r5
    add	#1,r5
    mov.l	.LFUN_8c1f5940_dc,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_8c1f5940_70:
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c1f5940_80
    mov	r8,r2
    add	#4,r2
    mov	#9,r1
    bra	.LFUN_8c1f5940_86
    nop
.LFUN_8c1f5940_80:
    mov	r8,r2
    add	#4,r2
    mov	#1,r1
.LFUN_8c1f5940_86:
    mov.b	r1,@r2
    mov	r8,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5940_a6
    mov	r10,r1
    add	#16,r1
    mov	#1,r2
    mov.b	r2,@r1
    mov.l	.LFUN_8c1f5940_e0,r1
    mov	r10,r4
    mov	r8,r5
    mov	r9,r6
    jsr	@r1
    nop
.LFUN_8c1f5940_a6:
    mov	r8,r1
    add	#3,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5940_b8
    mov.l	.LFUN_8c1f5940_e4,r1
    mov	r10,r4
    jsr	@r1
    nop
.LFUN_8c1f5940_b8:
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f5940_ca:
    .short	0x10c4
.LFUN_8c1f5940_cc:
    .short	0x00ff
    nop
.LFUN_8c1f5940_d0:
    .long	FUN_8c1f5c20
.LFUN_8c1f5940_d4:
    .long	FUN_8c1f5b60
.LFUN_8c1f5940_d8:
    .long	_DAT_8c30cf84
.LFUN_8c1f5940_dc:
    .long	_mpdrv_swaplong
.LFUN_8c1f5940_e0:
    .long	FUN_8c1f5fc0
.LFUN_8c1f5940_e4:
    .long	FUN_8c1f5da0
    .balign 32
    .size FUN_8c1f5940,.-FUN_8c1f5940
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5dc0,"ax",@progbits
    .align 5
    .global FUN_8c1f5dc0
    .type FUN_8c1f5dc0,@function
FUN_8c1f5dc0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r10
    mov	r6,r11
    mov	r7,r8
    mov.l	@(28,r14),r12
    extu.b	r4,r9
    mov.l	.LFUN_8c1f5dc0_1d4,r1
    mov	r8,r4
    mov	r12,r5
    jsr	@r1
    nop
    mov	r8,r1
    add	#2,r1
    mov	#0,r3
    mov.b	r3,@r1
    add	#1,r1
    mov.b	r3,@r1
    mov	r10,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r9,r1
    bt	.LFUN_8c1f5dc0_4a
    mov	r8,r2
    add	#4,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov.b	r3,@r8
    mov.l	@(36,r8),r1
    add	#1,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f5dc0_4a:
    mov	r10,r1
    add	#3,r1
    mov.b	@r1,r1
    tst	r9,r1
    bt	.LFUN_8c1f5dc0_6a
    mov	r8,r2
    add	#4,r2
    mov	#4,r1
    mov.b	r1,@r2
    mov	#0,r1
    mov.b	r1,@r8
    add	#-1,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov	#0,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f5dc0_6a:
    mov.b	@r10,r1
    tst	r9,r1
    bt	.LFUN_8c1f5dc0_140
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r2
    tst	r2,r2
    bf	.LFUN_8c1f5dc0_a0
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c1f5dc0_14c
    mov	r8,r1
    add	#4,r1
    mov.b	r2,@r1
    bra	.LFUN_8c1f5dc0_14c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5dc0_a0:
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r2
    mov	r2,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5dc0_100
    mov	r8,r1
    add	#8,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#5,r0
    bf	.LFUN_8c1f5dc0_c6
    mov	r8,r1
    add	#2,r1
    mov.b	r2,@r1
    mov.b	r2,@r8
    bra	.LFUN_8c1f5dc0_130
    nop
.LFUN_8c1f5dc0_c6:
    mov.l	@(36,r8),r2
    add	#1,r2
    mov.l	r2,@(36,r8)
    mov.l	.LFUN_8c1f5dc0_1d8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5dc0_1ce,r0
    mov.l	@(r0,r1),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c1f5dc0_e4
    mov	#0,r1
    mov.b	r1,@r8
    mov	r8,r2
    add	#4,r2
    bra	.LFUN_8c1f5dc0_11a
    nop
.LFUN_8c1f5dc0_e4:
    mov	r8,r2
    add	#4,r2
    mov	#1,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5dc0_14c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5dc0_100:
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#4,r0
    bf	.LFUN_8c1f5dc0_126
    mov	r8,r2
    add	#3,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov	#0,r1
    mov.b	r1,@r8
    add	#1,r2
.LFUN_8c1f5dc0_11a:
    mov	#-1,r1
    mov.b	r1,@r2
    mov	#0,r1
    mov.l	r1,@(36,r8)
    bra	.LFUN_8c1f5dc0_14c
    nop
.LFUN_8c1f5dc0_126:
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5dc0_14c
.LFUN_8c1f5dc0_130:
    mov	r8,r2
    add	#4,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5dc0_14c
    nop
    nop
    nop
.LFUN_8c1f5dc0_140:
    mov	r8,r1
    add	#4,r1
    mov	#-1,r2
    mov.b	r2,@r1
    mov	#0,r1
    mov.b	r1,@r8
.LFUN_8c1f5dc0_14c:
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c1f5dc0_180
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5dc0_180
    mov.l	.LFUN_8c1f5dc0_1d8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5dc0_1d0,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5dc0_180
    mov.l	@r12,r0
    cmp/eq	#-1,r0
    bt	.LFUN_8c1f5dc0_180
    mov.w	.LFUN_8c1f5dc0_1d2,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c1f5dc0_180
    extu.b	r0,r5
    add	#1,r5
    mov.l	.LFUN_8c1f5dc0_1dc,r1
    mov	r12,r4
    jsr	@r1
    nop
.LFUN_8c1f5dc0_180:
    mov	r8,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5dc0_19e
    mov	r11,r1
    add	#16,r1
    mov	#0,r2
    mov.b	r2,@r1
    mov.l	.LFUN_8c1f5dc0_1e0,r1
    mov	r11,r4
    mov	r8,r5
    mov	r12,r6
    jsr	@r1
    nop
.LFUN_8c1f5dc0_19e:
    mov	r8,r1
    add	#3,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5dc0_1b8
    mov	r11,r1
    add	#16,r1
    mov	#0,r2
    mov.b	r2,@r1
    mov.l	.LFUN_8c1f5dc0_1e4,r1
    mov	r11,r4
    jsr	@r1
    nop
.LFUN_8c1f5dc0_1b8:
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
.LFUN_8c1f5dc0_1ce:
    .short	0x10d8
.LFUN_8c1f5dc0_1d0:
    .short	0x10c4
.LFUN_8c1f5dc0_1d2:
    .short	0xff00
.LFUN_8c1f5dc0_1d4:
    .long	FUN_8c1f5c20
.LFUN_8c1f5dc0_1d8:
    .long	_DAT_8c30cf84
.LFUN_8c1f5dc0_1dc:
    .long	_mpdrv_swaplong
.LFUN_8c1f5dc0_1e0:
    .long	FUN_8c1f5fc0
.LFUN_8c1f5dc0_1e4:
    .long	FUN_8c1f5da0
    .balign 32
    .size FUN_8c1f5dc0,.-FUN_8c1f5dc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5fc0,"ax",@progbits
    .align 5
    .global FUN_8c1f5fc0
    .type FUN_8c1f5fc0,@function
FUN_8c1f5fc0:
    mov.l	r14,@-r15
    mov	r15,r14
    add	#4,r6
    mov	r6,r1
    mov.b	@r1+,r2
    shll16	r2
    shll8	r2
    mov.b	@r1,r1
    extu.b	r1,r1
    shll16	r1
    or	r1,r2
    mov	r6,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r2
    mov	r6,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    or	r1,r2
    mov.l	r2,@r4
    add	#4,r6
    mov	#0,r0
    mov	#3,r3
    mov	r4,r2
    add	#4,r2
.LFUN_8c1f5fc0_38:
    mov.b	@r6+,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1f5fc0_38
    mov	#0,r0
    mov	#3,r3
    mov	r4,r2
    add	#8,r2
.LFUN_8c1f5fc0_4a:
    mov.b	@r6+,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1f5fc0_4a
    mov	#0,r0
    mov	#3,r3
    mov	r4,r2
    add	#12,r2
.LFUN_8c1f5fc0_5c:
    mov.b	@r6+,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1f5fc0_5c
    mov	r4,r2
    add	#17,r2
    mov.b	@r6+,r1
    mov.b	r1,@r2
    mov	r4,r1
    add	#16,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5fc0_92
    mov	r4,r1
    add	#18,r1
    mov.b	@r6,r0
    and	#3,r0
    mov.b	r0,@r1
    add	#2,r2
    mov.b	@r6,r1
    mov	r1,r0
    shlr2	r0
    and	#3,r0
    mov.b	r0,@r2
    bra	.LFUN_8c1f5fc0_a6
    nop
.LFUN_8c1f5fc0_92:
    mov	r4,r2
    add	#18,r2
    mov.l	.LFUN_8c1f5fc0_150,r1
    mov.b	@r6,r0
    and	#15,r0
    mov.b	@(r0,r1),r1
    mov.b	r1,@r2
    add	#1,r2
    mov	#0,r1
    mov.b	r1,@r2
.LFUN_8c1f5fc0_a6:
    mov.l	.LFUN_8c1f5fc0_154,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5fc0_14c,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5fc0_e0
    mov	#0,r0
    mov	#30,r3
    mov	r4,r2
    add	#20,r2
.LFUN_8c1f5fc0_ba:
    mov.b	@r6+,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1f5fc0_ba
    mov	r4,r2
    add	#51,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5fc0_100
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5fc0_e0:
    add	#1,r6
    mov	#0,r0
    mov	#29,r3
    mov	r4,r2
    add	#20,r2
.LFUN_8c1f5fc0_ea:
    mov.b	@r6+,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1f5fc0_ea
    mov	r4,r1
    add	#50,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
.LFUN_8c1f5fc0_100:
    mov	#0,r0
    mov	#59,r3
    mov	r4,r2
    add	#52,r2
.LFUN_8c1f5fc0_108:
    mov.b	@r6+,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1f5fc0_108
    mov	r4,r2
    add	#112,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	r4,r3
    add	#116,r3
    mov	r6,r1
    add	#1,r1
    mov.b	@r1,r2
    shll8	r2
    mov.b	@r6,r1
    extu.b	r1,r1
    or	r1,r2
    mov.w	r2,@r3
    add	#2,r3
    mov	r6,r1
    add	#3,r1
    mov.b	@r1,r2
    shll8	r2
    add	#-1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    or	r1,r2
    mov.w	r2,@r3
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5fc0_14c:
    .short	0x10c4
    nop
.LFUN_8c1f5fc0_150:
    .long	_DAT_8c264544
.LFUN_8c1f5fc0_154:
    .long	_DAT_8c30cf84
    .balign 32
    .size FUN_8c1f5fc0,.-FUN_8c1f5fc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f61e0,"ax",@progbits
    .align 5
    .global FUN_8c1f61e0
    .type FUN_8c1f61e0,@function
FUN_8c1f61e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f61e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f61e0_40
    mov.l	.LFUN_8c1f61e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f61e0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f61e0_40:
    mov.l	.LFUN_8c1f61e0_60,r1
    mov.l	.LFUN_8c1f61e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f61e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f61e0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f61e0_5c:
    .long	FUN_8c1f65e0
.LFUN_8c1f61e0_60:
    .long	FUN_8c1f4740
.LFUN_8c1f61e0_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f61e0,.-FUN_8c1f61e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6720,"ax",@progbits
    .align 5
    .global FUN_8c1f6720
    .type FUN_8c1f6720,@function
FUN_8c1f6720:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6720_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6720_40
    mov.l	.LFUN_8c1f6720_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6720_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6720_40:
    mov.l	.LFUN_8c1f6720_60,r1
    mov.l	.LFUN_8c1f6720_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6720_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6720_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6720_5c:
    .long	FUN_8c1f67a0
.LFUN_8c1f6720_60:
    .long	FUN_8c1f4740
.LFUN_8c1f6720_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6720,.-FUN_8c1f6720
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f62a0,"ax",@progbits
    .align 5
    .global FUN_8c1f62a0
    .type FUN_8c1f62a0,@function
FUN_8c1f62a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f62a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f62a0_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f62a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f62a0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f62a0_40:
    mov.l	.LFUN_8c1f62a0_60,r1
    mov.l	.LFUN_8c1f62a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f62a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f62a0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f62a0_5c:
    .long	FUN_8c1f66a0
.LFUN_8c1f62a0_60:
    .long	FUN_8c1f4740
.LFUN_8c1f62a0_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f62a0,.-FUN_8c1f62a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6420,"ax",@progbits
    .align 5
    .global FUN_8c1f6420
    .type FUN_8c1f6420,@function
FUN_8c1f6420:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6420_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6420_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f6420_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6420_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6420_40:
    mov.l	.LFUN_8c1f6420_60,r1
    mov.l	.LFUN_8c1f6420_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6420_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6420_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6420_5c:
    .long	FUN_8c1f64a0
.LFUN_8c1f6420_60:
    .long	FUN_8c1f4740
.LFUN_8c1f6420_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6420,.-FUN_8c1f6420
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6360,"ax",@progbits
    .align 5
    .global FUN_8c1f6360
    .type FUN_8c1f6360,@function
FUN_8c1f6360:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6360_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6360_40
    add	#-12,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(20,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_8c1f6360_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6360_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6360_40:
    mov.l	.LFUN_8c1f6360_60,r1
    mov.l	.LFUN_8c1f6360_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6360_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6360_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6360_5c:
    .long	FUN_8c1f6760
.LFUN_8c1f6360_60:
    .long	FUN_8c1f4740
.LFUN_8c1f6360_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6360,.-FUN_8c1f6360
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6b80,"ax",@progbits
    .align 5
    .global FUN_8c1f6b80
    .type FUN_8c1f6b80,@function
FUN_8c1f6b80:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6b80_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6b80_18:
    .long	FUN_8c1f5800
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6b80_78,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6b80_60
    mov.l	.LFUN_8c1f6b80_7c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6b80_6a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6b80_60:
    mov.l	.LFUN_8c1f6b80_80,r1
    mov.l	.LFUN_8c1f6b80_84,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6b80_6a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6b80_78:
    .long	_DAT_8c1f6960
.LFUN_8c1f6b80_7c:
    .long	FUN_8c1f68a0
.LFUN_8c1f6b80_80:
    .long	FUN_8c1f4740
.LFUN_8c1f6b80_84:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6b80,.-FUN_8c1f6b80
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f68a0,"ax",@progbits
    .align 5
    .global FUN_8c1f68a0
    .type FUN_8c1f68a0,@function
FUN_8c1f68a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f68a0_20,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f68a0_1e,r0
    mov.l	@(r0,r1),r3
    mov.l	@r3,r1
    mov.l	.LFUN_8c1f68a0_24,r2
    or	r2,r1
    mov.l	r1,@r3
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f68a0_1e:
    .short	0x0fcc
.LFUN_8c1f68a0_20:
    .long	_DAT_8c30cf84
.LFUN_8c1f68a0_24:
    .long	0x80000000
    .balign 32
    .size FUN_8c1f68a0,.-FUN_8c1f68a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f68e0,"ax",@progbits
    .align 5
    .global FUN_8c1f68e0
    .type FUN_8c1f68e0,@function
FUN_8c1f68e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r6,r0
    mov	#0,r1
    cmp/ge	r0,r1
    bt	.LFUN_8c1f68e0_16
.LFUN_8c1f68e0_c:
    mov.l	r5,@r4
    add	#4,r4
    add	#1,r1
    cmp/ge	r0,r1
    bf	.LFUN_8c1f68e0_c
.LFUN_8c1f68e0_16:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1f68e0,.-FUN_8c1f68e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6cc0,"ax",@progbits
    .align 5
    .global FUN_8c1f6cc0
    .type FUN_8c1f6cc0,@function
FUN_8c1f6cc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6cc0_18,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f6cc0_16,r0
    mov.l	.LFUN_8c1f6cc0_1c,r1
    mov.l	r1,@(r0,r2)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6cc0_16:
    .short	0x10f4
.LFUN_8c1f6cc0_18:
    .long	_DAT_8c30cf84
.LFUN_8c1f6cc0_1c:
    .long	0xa05f6c00
    .size FUN_8c1f6cc0,.-FUN_8c1f6cc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6a20,"ax",@progbits
    .align 5
    .global FUN_8c1f6a20
    .type FUN_8c1f6a20,@function
FUN_8c1f6a20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov	#0,r1
    mov.l	r1,@r0
    mov.l	r1,@(4,r0)
    mov.l	.LFUN_8c1f6a20_60,r1
    mov.l	@r1,r2
    tst	r2,r2
    bf	.LFUN_8c1f6a20_1c
    mov.l	r2,@(8,r0)
    mov	#-1,r1
    bra	.LFUN_8c1f6a20_22
    nop
.LFUN_8c1f6a20_1c:
    mov	#-1,r2
    mov.l	r2,@(8,r0)
    mov	#0,r1
.LFUN_8c1f6a20_22:
    mov.l	r1,@(12,r0)
    mov.l	r2,@(16,r0)
    mov.l	r2,@(20,r0)
    mov	r0,r4
    add	#28,r4
    mov	r0,r5
    add	#30,r5
    mov	r0,r6
    add	#32,r6
    mov	r0,r7
    add	#34,r7
    mov	r0,r3
    add	#26,r3
    mov	r0,r2
    add	#24,r2
    mov	#0,r1
    mov.w	r1,@r2
    mov.w	r1,@r3
    mov.w	r1,@r7
    mov.w	r1,@r6
    mov.w	r1,@r5
    mov.w	r1,@r4
    mov	#0,r1
    mov.l	r1,@(40,r0)
    mov.l	.LFUN_8c1f6a20_64,r1
    mov.l	r1,@(36,r0)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6a20_60:
    .long	_DAT_8c30e5d0
.LFUN_8c1f6a20_64:
    .long	_DAT_8c23b2c0
    .balign 32
    .size FUN_8c1f6a20,.-FUN_8c1f6a20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f7060,"ax",@progbits
    .align 5
    .global FUN_8c1f7060
    .type FUN_8c1f7060,@function
FUN_8c1f7060:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov	#0,r1
    mov.l	r1,@r0
    mov.l	r1,@(4,r0)
    mov.l	.LFUN_8c1f7060_60,r1
    mov.l	@r1,r2
    tst	r2,r2
    bf	.LFUN_8c1f7060_1c
    mov.l	r2,@(8,r0)
    mov	#-1,r1
    bra	.LFUN_8c1f7060_22
    nop
.LFUN_8c1f7060_1c:
    mov	#-1,r2
    mov.l	r2,@(8,r0)
    mov	#0,r1
.LFUN_8c1f7060_22:
    mov.l	r1,@(12,r0)
    mov.l	r2,@(16,r0)
    mov.l	r2,@(20,r0)
    mov	r0,r4
    add	#28,r4
    mov	r0,r5
    add	#30,r5
    mov	r0,r6
    add	#32,r6
    mov	r0,r7
    add	#34,r7
    mov	r0,r3
    add	#26,r3
    mov	r0,r2
    add	#24,r2
    mov	#0,r1
    mov.w	r1,@r2
    mov.w	r1,@r3
    mov.w	r1,@r7
    mov.w	r1,@r6
    mov.w	r1,@r5
    mov.w	r1,@r4
    mov	#0,r1
    mov.l	r1,@(40,r0)
    mov.l	.LFUN_8c1f7060_64,r1
    mov.l	r1,@(36,r0)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f7060_60:
    .long	_DAT_8c30e5d0
.LFUN_8c1f7060_64:
    .long	_DAT_8c23b2c0+68
    .balign 32
    .size FUN_8c1f7060,.-FUN_8c1f7060
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5da0,"ax",@progbits
    .align 5
    .global FUN_8c1f5da0
    .type FUN_8c1f5da0,@function
FUN_8c1f5da0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f5da0_64,r1
    mov	#0,r5
    mov	#30,r6
    jsr	@r1
    nop
    mov	r8,r2
    add	#20,r2
    mov	#40,r1
    mov.b	r1,@r2
    mov	r8,r1
    add	#21,r1
    mov	#110,r3
    mov.b	r3,@r1
    add	#2,r2
    mov	#111,r1
    mov.b	r1,@r2
    mov	r8,r1
    add	#23,r1
    mov.b	r3,@r1
    add	#2,r2
    mov	#101,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	#41,r1
    mov.b	r1,@r2
    mov	#6,r0
    mov	#30,r2
    mov	r8,r1
    add	#20,r1
    mov	#32,r3
.LFUN_8c1f5da0_46:
    mov.b	r3,@(r0,r1)
    add	#1,r0
    cmp/gt	r2,r0
    bf	.LFUN_8c1f5da0_46
    mov	r8,r2
    add	#51,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f5da0_64:
    .long	FUN_8c1f68e0
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5da0_d8,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5da0_c0
    mov.l	.LFUN_8c1f5da0_dc,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5da0_ca
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5da0_c0:
    mov.l	.LFUN_8c1f5da0_e0,r1
    mov.l	.LFUN_8c1f5da0_e4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5da0_ca:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5da0_d8:
    .long	_DAT_8c1f6960
.LFUN_8c1f5da0_dc:
    .long	FUN_8c1f5ea0
.LFUN_8c1f5da0_e0:
    .long	FUN_8c1f4740
.LFUN_8c1f5da0_e4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f5da0,.-FUN_8c1f5da0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5ea0,"ax",@progbits
    .align 5
    .global FUN_8c1f5ea0
    .type FUN_8c1f5ea0,@function
FUN_8c1f5ea0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r5,@r14
    add	#-8,r15
    mov	r14,r6
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f5ea0_2c,r1
    mov	#9,r5
    mov	#1,r7
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f5ea0_2c:
    .long	FUN_8c1f5340
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5ea0_98,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5ea0_80
    mov.l	.LFUN_8c1f5ea0_9c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5ea0_8a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5ea0_80:
    mov.l	.LFUN_8c1f5ea0_a0,r1
    mov.l	.LFUN_8c1f5ea0_a4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5ea0_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5ea0_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f5ea0_9c:
    .long	FUN_8c1f5f60
.LFUN_8c1f5ea0_a0:
    .long	FUN_8c1f4740
.LFUN_8c1f5ea0_a4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f5ea0,.-FUN_8c1f5ea0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5f60,"ax",@progbits
    .align 5
    .global FUN_8c1f5f60
    .type FUN_8c1f5f60,@function
FUN_8c1f5f60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f5f60_24,r1
    mov	#1,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5f60_24:
    .long	FUN_8c1f5340
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5f60_98,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5f60_80
    mov.l	.LFUN_8c1f5f60_9c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5f60_8a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5f60_80:
    mov.l	.LFUN_8c1f5f60_a0,r1
    mov.l	.LFUN_8c1f5f60_a4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5f60_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5f60_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f5f60_9c:
    .long	FUN_8c1f6020
.LFUN_8c1f5f60_a0:
    .long	FUN_8c1f4740
.LFUN_8c1f5f60_a4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f5f60,.-FUN_8c1f5f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6020,"ax",@progbits
    .align 5
    .global FUN_8c1f6020
    .type FUN_8c1f6020,@function
FUN_8c1f6020:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f6020_24,r1
    mov	#4,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6020_24:
    .long	FUN_8c1f5340
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6020_98,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6020_80
    mov.l	.LFUN_8c1f6020_9c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6020_8a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6020_80:
    mov.l	.LFUN_8c1f6020_a0,r1
    mov.l	.LFUN_8c1f6020_a4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6020_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6020_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f6020_9c:
    .long	FUN_8c1f60e0
.LFUN_8c1f6020_a0:
    .long	FUN_8c1f4740
.LFUN_8c1f6020_a4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6020,.-FUN_8c1f6020
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f60e0,"ax",@progbits
    .align 5
    .global FUN_8c1f60e0
    .type FUN_8c1f60e0,@function
FUN_8c1f60e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f60e0_24,r1
    mov	#3,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f60e0_24:
    .long	FUN_8c1f5340
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f60e0_98,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f60e0_80
    mov.l	.LFUN_8c1f60e0_9c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f60e0_8a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f60e0_80:
    mov.l	.LFUN_8c1f60e0_a0,r1
    mov.l	.LFUN_8c1f60e0_a4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f60e0_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f60e0_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f60e0_9c:
    .long	FUN_8c1f6520
.LFUN_8c1f60e0_a0:
    .long	FUN_8c1f4740
.LFUN_8c1f60e0_a4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f60e0,.-FUN_8c1f60e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f64a0,"ax",@progbits
    .align 5
    .global FUN_8c1f64a0
    .type FUN_8c1f64a0,@function
FUN_8c1f64a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	@(16,r14),r1
    mov.l	r5,@r14
    shll16	r6
    shll8	r6
    shll16	r7
    or	r7,r6
    or	r1,r6
    mov	r14,r2
    mov.l	r6,@(4,r2)
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f64a0_3c,r1
    mov	#13,r5
    mov	r2,r6
    mov	#2,r7
    jsr	@r1
    nop
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f64a0_3c:
    .long	FUN_8c1f5340
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f64a0_98,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f64a0_80
    mov.l	.LFUN_8c1f64a0_9c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f64a0_8a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f64a0_80:
    mov.l	.LFUN_8c1f64a0_a0,r1
    mov.l	.LFUN_8c1f64a0_a4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f64a0_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f64a0_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f64a0_9c:
    .long	FUN_8c1f6560
.LFUN_8c1f64a0_a0:
    .long	FUN_8c1f4740
.LFUN_8c1f64a0_a4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f64a0,.-FUN_8c1f64a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6560,"ax",@progbits
    .align 5
    .global FUN_8c1f6560
    .type FUN_8c1f6560,@function
FUN_8c1f6560:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov.w	.LFUN_8c1f6560_24,r5
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f6560_28,r1
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6560_24:
    .short	0x00fc
    nop
.LFUN_8c1f6560_28:
    .long	FUN_8c1f5340
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6560_98,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6560_80
    mov.l	.LFUN_8c1f6560_9c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6560_8a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6560_80:
    mov.l	.LFUN_8c1f6560_a0,r1
    mov.l	.LFUN_8c1f6560_a4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6560_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6560_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f6560_9c:
    .long	FUN_8c1f6620
.LFUN_8c1f6560_a0:
    .long	FUN_8c1f4740
.LFUN_8c1f6560_a4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6560,.-FUN_8c1f6560
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6620,"ax",@progbits
    .align 5
    .global FUN_8c1f6620
    .type FUN_8c1f6620,@function
FUN_8c1f6620:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	#32,r1
    mov.l	r1,@r14
    add	#-8,r15
    mov	r14,r6
    mov.l	r5,@r15
    mov	#1,r7
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c1f6620_2c,r1
    mov	#16,r5
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6620_2c:
    .long	FUN_8c1f5340
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6620_98,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6620_80
    mov.l	.LFUN_8c1f6620_9c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6620_8a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6620_80:
    mov.l	.LFUN_8c1f6620_a0,r1
    mov.l	.LFUN_8c1f6620_a4,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6620_8a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6620_98:
    .long	_DAT_8c1f6960
.LFUN_8c1f6620_9c:
    .long	FUN_8c1f6a60
.LFUN_8c1f6620_a0:
    .long	FUN_8c1f4740
.LFUN_8c1f6620_a4:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6620,.-FUN_8c1f6620
#endif

#endif
