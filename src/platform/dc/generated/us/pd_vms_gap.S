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
    .balign 32
    .size FUN_8c1f5800,.-FUN_8c1f5800
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5860,"ax",@progbits
    .align 5
    .global FUN_8c1f5860
    .type FUN_8c1f5860,@function
FUN_8c1f5860:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5860_40,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f5860_3a,r3
    add	r3,r2
    mov.l	@(28,r2),r1
    mov	r1,r6
    shll2	r6
    mov.l	@(16,r2),r0
    mov	r6,r1
    add	r0,r1
    mov.l	r1,@(16,r2)
    shll16	r4
    mov.w	.LFUN_8c1f5860_3c,r1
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
.LFUN_8c1f5860_3a:
    .short	0x0fbc
.LFUN_8c1f5860_3c:
    .short	0x0200
    nop
.LFUN_8c1f5860_40:
    .long	_DAT_8c30cf84
    .balign 32
    .size FUN_8c1f5860,.-FUN_8c1f5860
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f58c0,"ax",@progbits
    .align 5
    .global FUN_8c1f58c0
    .type FUN_8c1f58c0,@function
FUN_8c1f58c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f58c0_40,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f58c0_3a,r3
    add	r3,r2
    mov.l	@(28,r2),r1
    mov	r1,r6
    shll2	r6
    mov.l	@(16,r2),r0
    mov	r6,r1
    add	r0,r1
    mov.l	r1,@(16,r2)
    shll16	r4
    mov.w	.LFUN_8c1f58c0_3c,r1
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
.LFUN_8c1f58c0_3a:
    .short	0x0fbc
.LFUN_8c1f58c0_3c:
    .short	0x0400
    nop
.LFUN_8c1f58c0_40:
    .long	_DAT_8c30cf84
    .balign 32
    .size FUN_8c1f58c0,.-FUN_8c1f58c0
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
    .long	FUN_8c1f5a40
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
    .section .text.FUN_8c1f5a40,"ax",@progbits
    .align 5
    .global FUN_8c1f5a40
    .type FUN_8c1f5a40,@function
FUN_8c1f5a40:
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
    mov.l	.LFUN_8c1f5a40_1d4,r1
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
    bt	.LFUN_8c1f5a40_4a
    mov	r8,r2
    add	#4,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov.b	r3,@r8
    mov.l	@(36,r8),r1
    add	#1,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f5a40_4a:
    mov	r10,r1
    add	#3,r1
    mov.b	@r1,r1
    tst	r9,r1
    bt	.LFUN_8c1f5a40_6a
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
.LFUN_8c1f5a40_6a:
    mov.b	@r10,r1
    tst	r9,r1
    bt	.LFUN_8c1f5a40_140
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r2
    tst	r2,r2
    bf	.LFUN_8c1f5a40_a0
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a40_14c
    mov	r8,r1
    add	#4,r1
    mov.b	r2,@r1
    bra	.LFUN_8c1f5a40_14c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5a40_a0:
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r2
    mov	r2,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5a40_100
    mov	r8,r1
    add	#8,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#5,r0
    bf	.LFUN_8c1f5a40_c6
    mov	r8,r1
    add	#2,r1
    mov.b	r2,@r1
    mov.b	r2,@r8
    bra	.LFUN_8c1f5a40_130
    nop
.LFUN_8c1f5a40_c6:
    mov.l	@(36,r8),r2
    add	#1,r2
    mov.l	r2,@(36,r8)
    mov.l	.LFUN_8c1f5a40_1d8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5a40_1ce,r0
    mov.l	@(r0,r1),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c1f5a40_e4
    mov	#0,r1
    mov.b	r1,@r8
    mov	r8,r2
    add	#4,r2
    bra	.LFUN_8c1f5a40_11a
    nop
.LFUN_8c1f5a40_e4:
    mov	r8,r2
    add	#4,r2
    mov	#1,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5a40_14c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5a40_100:
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#4,r0
    bf	.LFUN_8c1f5a40_126
    mov	r8,r2
    add	#3,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov	#0,r1
    mov.b	r1,@r8
    add	#1,r2
.LFUN_8c1f5a40_11a:
    mov	#-1,r1
    mov.b	r1,@r2
    mov	#0,r1
    mov.l	r1,@(36,r8)
    bra	.LFUN_8c1f5a40_14c
    nop
.LFUN_8c1f5a40_126:
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a40_14c
.LFUN_8c1f5a40_130:
    mov	r8,r2
    add	#4,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5a40_14c
    nop
    nop
    nop
.LFUN_8c1f5a40_140:
    mov	r8,r1
    add	#4,r1
    mov	#-1,r2
    mov.b	r2,@r1
    mov	#0,r1
    mov.b	r1,@r8
.LFUN_8c1f5a40_14c:
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a40_180
    mov	r8,r1
    add	#7,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a40_180
    mov.l	.LFUN_8c1f5a40_1d8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5a40_1d0,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5a40_180
    mov.l	@r12,r0
    cmp/eq	#-1,r0
    bt	.LFUN_8c1f5a40_180
    mov.w	.LFUN_8c1f5a40_1d2,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c1f5a40_180
    extu.b	r0,r5
    add	#1,r5
    mov.l	.LFUN_8c1f5a40_1dc,r1
    mov	r12,r4
    jsr	@r1
    nop
.LFUN_8c1f5a40_180:
    mov	r8,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a40_19e
    mov	r11,r1
    add	#16,r1
    mov	#0,r2
    mov.b	r2,@r1
    mov.l	.LFUN_8c1f5a40_1e0,r1
    mov	r11,r4
    mov	r8,r5
    mov	r12,r6
    jsr	@r1
    nop
.LFUN_8c1f5a40_19e:
    mov	r8,r1
    add	#3,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5a40_1b8
    mov	r11,r1
    add	#16,r1
    mov	#0,r2
    mov.b	r2,@r1
    mov.l	.LFUN_8c1f5a40_1e4,r1
    mov	r11,r4
    jsr	@r1
    nop
.LFUN_8c1f5a40_1b8:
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
.LFUN_8c1f5a40_1ce:
    .short	0x10d8
.LFUN_8c1f5a40_1d0:
    .short	0x10c4
.LFUN_8c1f5a40_1d2:
    .short	0xff00
.LFUN_8c1f5a40_1d4:
    .long	FUN_8c1f5c20
.LFUN_8c1f5a40_1d8:
    .long	_DAT_8c30cf84
.LFUN_8c1f5a40_1dc:
    .long	_mpdrv_swaplong
.LFUN_8c1f5a40_1e0:
    .long	FUN_8c1f5fc0
.LFUN_8c1f5a40_1e4:
    .long	FUN_8c1f5da0
    .balign 32
    .size FUN_8c1f5a40,.-FUN_8c1f5a40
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
    .balign 32
    .size FUN_8c1f5da0,.-FUN_8c1f5da0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5e20,"ax",@progbits
    .align 5
    .global FUN_8c1f5e20
    .type FUN_8c1f5e20,@function
FUN_8c1f5e20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5e20_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5e20_40
    mov.l	.LFUN_8c1f5e20_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5e20_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5e20_40:
    mov.l	.LFUN_8c1f5e20_60,r1
    mov.l	.LFUN_8c1f5e20_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5e20_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5e20_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f5e20_5c:
    .long	FUN_8c1f6220
.LFUN_8c1f5e20_60:
    .long	FUN_8c1f4740
.LFUN_8c1f5e20_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f5e20,.-FUN_8c1f5e20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5ee0,"ax",@progbits
    .align 5
    .global FUN_8c1f5ee0
    .type FUN_8c1f5ee0,@function
FUN_8c1f5ee0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5ee0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5ee0_40
    mov.l	.LFUN_8c1f5ee0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5ee0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5ee0_40:
    mov.l	.LFUN_8c1f5ee0_60,r1
    mov.l	.LFUN_8c1f5ee0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5ee0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5ee0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f5ee0_5c:
    .long	FUN_8c1f62e0
.LFUN_8c1f5ee0_60:
    .long	FUN_8c1f4740
.LFUN_8c1f5ee0_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f5ee0,.-FUN_8c1f5ee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5fa0,"ax",@progbits
    .align 5
    .global FUN_8c1f5fa0
    .type FUN_8c1f5fa0,@function
FUN_8c1f5fa0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5fa0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5fa0_40
    mov.l	.LFUN_8c1f5fa0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5fa0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5fa0_40:
    mov.l	.LFUN_8c1f5fa0_60,r1
    mov.l	.LFUN_8c1f5fa0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5fa0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5fa0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f5fa0_5c:
    .long	FUN_8c1f63a0
.LFUN_8c1f5fa0_60:
    .long	FUN_8c1f4740
.LFUN_8c1f5fa0_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f5fa0,.-FUN_8c1f5fa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6060,"ax",@progbits
    .align 5
    .global FUN_8c1f6060
    .type FUN_8c1f6060,@function
FUN_8c1f6060:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6060_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6060_40
    mov.l	.LFUN_8c1f6060_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6060_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6060_40:
    mov.l	.LFUN_8c1f6060_60,r1
    mov.l	.LFUN_8c1f6060_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6060_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6060_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6060_5c:
    .long	FUN_8c1f6460
.LFUN_8c1f6060_60:
    .long	FUN_8c1f4740
.LFUN_8c1f6060_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6060,.-FUN_8c1f6060
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6120,"ax",@progbits
    .align 5
    .global FUN_8c1f6120
    .type FUN_8c1f6120,@function
FUN_8c1f6120:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6120_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6120_40
    mov.l	.LFUN_8c1f6120_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6120_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6120_40:
    mov.l	.LFUN_8c1f6120_60,r1
    mov.l	.LFUN_8c1f6120_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6120_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6120_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6120_5c:
    .long	FUN_8c1f6520
.LFUN_8c1f6120_60:
    .long	FUN_8c1f4740
.LFUN_8c1f6120_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6120,.-FUN_8c1f6120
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
    .section .text.FUN_8c1f64e0,"ax",@progbits
    .align 5
    .global FUN_8c1f64e0
    .type FUN_8c1f64e0,@function
FUN_8c1f64e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f64e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f64e0_40
    mov.l	.LFUN_8c1f64e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f64e0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f64e0_40:
    mov.l	.LFUN_8c1f64e0_60,r1
    mov.l	.LFUN_8c1f64e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f64e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f64e0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f64e0_5c:
    .long	FUN_8c1f6560
.LFUN_8c1f64e0_60:
    .long	FUN_8c1f4740
.LFUN_8c1f64e0_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f64e0,.-FUN_8c1f64e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f65a0,"ax",@progbits
    .align 5
    .global FUN_8c1f65a0
    .type FUN_8c1f65a0,@function
FUN_8c1f65a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f65a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f65a0_40
    mov.l	.LFUN_8c1f65a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f65a0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f65a0_40:
    mov.l	.LFUN_8c1f65a0_60,r1
    mov.l	.LFUN_8c1f65a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f65a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f65a0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f65a0_5c:
    .long	FUN_8c1f69a0
.LFUN_8c1f65a0_60:
    .long	FUN_8c1f4740
.LFUN_8c1f65a0_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f65a0,.-FUN_8c1f65a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6660,"ax",@progbits
    .align 5
    .global FUN_8c1f6660
    .type FUN_8c1f6660,@function
FUN_8c1f6660:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6660_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6660_40
    mov.l	.LFUN_8c1f6660_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6660_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6660_40:
    mov.l	.LFUN_8c1f6660_60,r1
    mov.l	.LFUN_8c1f6660_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6660_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6660_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6660_5c:
    .long	FUN_8c1f6a60
.LFUN_8c1f6660_60:
    .long	FUN_8c1f4740
.LFUN_8c1f6660_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6660,.-FUN_8c1f6660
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
    .section .text.FUN_8c1f6820,"ax",@progbits
    .align 5
    .global FUN_8c1f6820
    .type FUN_8c1f6820,@function
FUN_8c1f6820:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6820_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6820_40
    mov.l	.LFUN_8c1f6820_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6820_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6820_40:
    mov.l	.LFUN_8c1f6820_60,r1
    mov.l	.LFUN_8c1f6820_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6820_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6820_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6820_5c:
    .long	FUN_8c1f68a0
.LFUN_8c1f6820_60:
    .long	FUN_8c1f4740
.LFUN_8c1f6820_64:
    .long	_DAT_8c23b268
    .balign 32
    .size FUN_8c1f6820,.-FUN_8c1f6820
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c207e80,"ax",@progbits
    .align 5
    .global FUN_8c207e80
    .type FUN_8c207e80,@function
FUN_8c207e80:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207e80_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c207e80_40
    mov.l	.LFUN_8c207e80_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c207e80_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207e80_40:
    mov.l	.LFUN_8c207e80_60,r1
    mov.l	.LFUN_8c207e80_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c207e80_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c207e80_58:
    .long	_DAT_8c1f6960
.LFUN_8c207e80_5c:
    .long	FUN_8c208280
.LFUN_8c207e80_60:
    .long	FUN_8c1f4740
.LFUN_8c207e80_64:
    .long	_DAT_8c23be3c+72
    .balign 32
    .size FUN_8c207e80,.-FUN_8c207e80
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c207f40,"ax",@progbits
    .align 5
    .global FUN_8c207f40
    .type FUN_8c207f40,@function
FUN_8c207f40:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207f40_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c207f40_40
    mov.l	.LFUN_8c207f40_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c207f40_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207f40_40:
    mov.l	.LFUN_8c207f40_60,r1
    mov.l	.LFUN_8c207f40_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c207f40_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c207f40_58:
    .long	_DAT_8c1f6960
.LFUN_8c207f40_5c:
    .long	FUN_8c208340
.LFUN_8c207f40_60:
    .long	FUN_8c1f4740
.LFUN_8c207f40_64:
    .long	_DAT_8c23be3c+72
    .balign 32
    .size FUN_8c207f40,.-FUN_8c207f40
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
    .balign 32
    .size FUN_8c1f6560,.-FUN_8c1f6560
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f67a0,"ax",@progbits
    .align 5
    .global FUN_8c1f67a0
    .type FUN_8c1f67a0,@function
FUN_8c1f67a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r5,@r14
    add	#-8,r15
    mov	r14,r2
    mov.l	r6,@r15
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c1f67a0_2c,r1
    mov	#14,r5
    mov	r2,r6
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
.LFUN_8c1f67a0_2c:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f67a0,.-FUN_8c1f67a0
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
    .section .text.FUN_8c1f6920,"ax",@progbits
    .align 5
    .global FUN_8c1f6920
    .type FUN_8c1f6920,@function
FUN_8c1f6920:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1f6920,.-FUN_8c1f6920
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
    .section .text.FUN_8c1f6aa0,"ax",@progbits
    .align 5
    .global FUN_8c1f6aa0
    .type FUN_8c1f6aa0,@function
FUN_8c1f6aa0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r6,r0
    mov	r5,r6
    add	#8,r6
    mov.b	@r6,r1
    extu.b	r1,r7
    mov	r5,r1
    add	#9,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shll8	r1
    mov.l	.LFUN_8c1f6aa0_174,r2
    or	r2,r1
    or	r1,r7
    add	#11,r5
    mov.l	.LFUN_8c1f6aa0_178,r1
    mov.b	@r5,r2
    extu.b	r2,r2
    mov.b	@r1,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_8c1f6aa0_3c
    mov.l	.LFUN_8c1f6aa0_17c,r1
    and	r1,r7
    mov.l	.LFUN_8c1f6aa0_180,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f6aa0_66
    nop
.LFUN_8c1f6aa0_3c:
    mov	r6,r1
    add	#3,r1
    mov.l	.LFUN_8c1f6aa0_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c1f6aa0_5a
    mov.l	.LFUN_8c1f6aa0_188,r1
    or	r1,r7
    mov.l	.LFUN_8c1f6aa0_180,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f6aa0_66
    nop
.LFUN_8c1f6aa0_5a:
    mov.l	.LFUN_8c1f6aa0_180,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f6aa0_66
    mov.l	.LFUN_8c1f6aa0_17c,r1
    and	r1,r7
.LFUN_8c1f6aa0_66:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_8c1f6aa0_178,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_8c1f6aa0_86
    mov.l	.LFUN_8c1f6aa0_18c,r1
    and	r1,r7
    mov.l	.LFUN_8c1f6aa0_190,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f6aa0_b0
    nop
.LFUN_8c1f6aa0_86:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_8c1f6aa0_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c1f6aa0_a4
    mov.l	.LFUN_8c1f6aa0_194,r1
    or	r1,r7
    mov.l	.LFUN_8c1f6aa0_190,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f6aa0_b0
    nop
.LFUN_8c1f6aa0_a4:
    mov.l	.LFUN_8c1f6aa0_190,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f6aa0_b0
    mov.l	.LFUN_8c1f6aa0_18c,r1
    and	r1,r7
.LFUN_8c1f6aa0_b0:
    mov.l	.LFUN_8c1f6aa0_198,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f6aa0_ba
    not	r7,r7
.LFUN_8c1f6aa0_ba:
    mov.l	r7,@(8,r4)
    mov	r4,r3
    add	#24,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f6aa0_194,r1
    tst	r1,r2
    bt	.LFUN_8c1f6aa0_d4
    mov	r6,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_8c1f6aa0_d6
    nop
.LFUN_8c1f6aa0_d4:
    mov	#0,r1
.LFUN_8c1f6aa0_d6:
    mov.w	r1,@r3
    mov	r4,r3
    add	#26,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f6aa0_188,r1
    tst	r1,r2
    bt	.LFUN_8c1f6aa0_f0
    mov	r6,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_8c1f6aa0_f2
    nop
.LFUN_8c1f6aa0_f0:
    mov	#0,r1
.LFUN_8c1f6aa0_f2:
    mov.w	r1,@r3
    mov	r4,r3
    add	#28,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f6aa0_19c,r1
    tst	r1,r2
    bt	.LFUN_8c1f6aa0_10e
    mov	r6,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f6aa0_110
    nop
.LFUN_8c1f6aa0_10e:
    mov	#0,r1
.LFUN_8c1f6aa0_110:
    mov.w	r1,@r3
    mov	r4,r3
    add	#30,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f6aa0_1a0,r1
    tst	r1,r2
    bt	.LFUN_8c1f6aa0_12c
    mov	r6,r1
    add	#5,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f6aa0_12e
    nop
.LFUN_8c1f6aa0_12c:
    mov	#0,r1
.LFUN_8c1f6aa0_12e:
    mov.w	r1,@r3
    mov	r4,r3
    add	#32,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f6aa0_1a4,r1
    tst	r1,r2
    bt	.LFUN_8c1f6aa0_14a
    mov	r6,r1
    add	#6,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f6aa0_14c
    nop
.LFUN_8c1f6aa0_14a:
    mov	#0,r1
.LFUN_8c1f6aa0_14c:
    mov.w	r1,@r3
    mov	r4,r3
    add	#34,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f6aa0_1a8,r1
    tst	r1,r2
    bt	.LFUN_8c1f6aa0_168
    mov	r6,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f6aa0_16a
    nop
.LFUN_8c1f6aa0_168:
    mov	#0,r1
.LFUN_8c1f6aa0_16a:
    mov.w	r1,@r3
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6aa0_174:
    .long	0xffff0000
.LFUN_8c1f6aa0_178:
    .long	_DAT_8c30e5c9
.LFUN_8c1f6aa0_17c:
    .long	0xfffdffff
.LFUN_8c1f6aa0_180:
    .long	_DAT_8c2bce84
.LFUN_8c1f6aa0_184:
    .long	_DAT_8c30e5c8
.LFUN_8c1f6aa0_188:
    .long	0x00020000
.LFUN_8c1f6aa0_18c:
    .long	0xfffeffff
.LFUN_8c1f6aa0_190:
    .long	_DAT_8c2bce9c
.LFUN_8c1f6aa0_194:
    .long	0x00010000
.LFUN_8c1f6aa0_198:
    .long	_DAT_8c30e5d0
.LFUN_8c1f6aa0_19c:
    .long	0x00040000
.LFUN_8c1f6aa0_1a0:
    .long	0x00080000
.LFUN_8c1f6aa0_1a4:
    .long	0x00100000
.LFUN_8c1f6aa0_1a8:
    .long	0x00200000
    .balign 32
    .size FUN_8c1f6aa0,.-FUN_8c1f6aa0
#endif

#endif
