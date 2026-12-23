#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20c080,"ax",@progbits
    .align 5
    .global FUN_8c20c080
    .type FUN_8c20c080,@function
FUN_8c20c080:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r5
    mov.l	.LFUN_8c20c080_8c,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c20c080_20
    mov.l	.LFUN_8c20c080_90,r3
    mov	#20,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.l	.LFUN_8c20c080_94,r2
    add	r2,r1
    mov.l	r1,@r3
    bra	.LFUN_8c20c080_26
    nop
.LFUN_8c20c080_20:
    mov.l	.LFUN_8c20c080_90,r2
    mov.l	.LFUN_8c20c080_94,r1
    mov.l	r1,@r2
.LFUN_8c20c080_26:
    mov.l	.LFUN_8c20c080_98,r3
    mov.l	@r3,r7
    mov.l	.LFUN_8c20c080_90,r2
    mov.l	@r2,r1
    mov.l	@r1,r1
    mov.l	r1,@r7
    mov.l	@r3,r3
    mov.l	@r2,r2
    mov.l	@(4,r2),r1
    mov.l	r1,@(4,r3)
    mov.l	@(8,r2),r1
    mov.l	r1,@(8,r3)
    mov.l	@(12,r2),r1
    mov.l	r1,@(12,r3)
    mov.l	@(16,r2),r1
    mov.l	r1,@(16,r3)
    mov	#0,r7
    mov	#4,r3
    mov.l	.LFUN_8c20c080_9c,r6
    mov.l	.LFUN_8c20c080_98,r1
    mov.l	@r1,r2
.LFUN_8c20c080_50:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mov.l	r1,@(r0,r6)
    add	#1,r7
    cmp/hi	r3,r7
    bf	.LFUN_8c20c080_50
    mov.l	.LFUN_8c20c080_a0,r1
    mov	r5,r0
    and	#1,r0
    mov.l	r0,@(12,r1)
    mov	#0,r7
    mov	#4,r6
    mov.l	.LFUN_8c20c080_98,r4
    mov.l	.LFUN_8c20c080_a4,r5
.LFUN_8c20c080_6e:
    mov.l	@r4,r3
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r5),r1
    shll2	r1
    mov.l	@(r0,r3),r2
    add	r2,r1
    mov.l	r1,@(r0,r3)
    add	#1,r7
    cmp/hi	r6,r7
    bf	.LFUN_8c20c080_6e
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20c080_8c:
    .long	_DAT_0c303ef0
.LFUN_8c20c080_90:
    .long	_DAT_0c303b9c
.LFUN_8c20c080_94:
    .long	_DAT_0c2aa4dc
.LFUN_8c20c080_98:
    .long	_kmiCurrentVertexBuff
.LFUN_8c20c080_9c:
    .long	_DAT_0c2aa518
.LFUN_8c20c080_a0:
    .long	_DAT_0c303ba0
.LFUN_8c20c080_a4:
    .long	_DAT_0c2aa534
    .balign 32
    .size FUN_8c20c080,.-FUN_8c20c080
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c201fe0,"ax",@progbits
    .align 5
    .global FUN_0c201fe0
    .type FUN_0c201fe0,@function
FUN_0c201fe0:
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
    mov.l	.LFUN_0c201fe0_88,r1
    mov.l	@r1,r2
    mov	r9,r0
    shll2	r0
    mov.l	.LFUN_0c201fe0_8c,r1
    mov.l	@(r0,r2),r2
    mov.l	@(r0,r1),r1
    mov	r2,r8
    sub	r1,r8
    mov	#-4,r1
    and	r1,r8
    mov	r9,r11
    shll2	r11
    mov	r14,r10
    mov.l	.LFUN_0c201fe0_90,r13
    mov.w	.LFUN_0c201fe0_86,r12
.LFUN_0c201fe0_36:
    add	#-4,r15
    mov.l	.LFUN_0c201fe0_8c,r0
    mov.l	@(r0,r11),r5
    mov.l	r10,@r15
    mov.l	.LFUN_0c201fe0_94,r4
    mov	r8,r6
    mov	#16,r7
    jsr	@r13
    nop
    add	#4,r15
    cmp/eq	r12,r0
    bt	.LFUN_0c201fe0_36
    mov.l	.LFUN_0c201fe0_88,r1
    mov.l	@r1,r3
    mov	r9,r0
    shll2	r0
    mov.l	.LFUN_0c201fe0_8c,r2
    mov.l	.LFUN_0c201fe0_98,r1
    mov.l	@(r0,r1),r1
    shll2	r1
    mov.l	@(r0,r2),r2
    add	r2,r1
    mov.l	r1,@(r0,r3)
    mov.l	.LFUN_0c201fe0_9c,r2
    mov.l	@r14,r1
    mov.l	@r1,r1
    mov.l	r1,@(48,r2)
    mov	#0,r0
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
.LFUN_0c201fe0_86:
    .short	0x0100
.LFUN_0c201fe0_88:
    .long	_kmiCurrentVertexBuff
.LFUN_0c201fe0_8c:
    .long	_DAT_0c2aa518
.LFUN_0c201fe0_90:
    .long	FUN_0c20aa20
.LFUN_0c201fe0_94:
    .long	0x10000000
.LFUN_0c201fe0_98:
    .long	_DAT_0c2aa534
.LFUN_0c201fe0_9c:
    .long	_DAT_0c303fb0
    .size FUN_0c201fe0,.-FUN_0c201fe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20c1e0,"ax",@progbits
    .align 5
    .global FUN_8c20c1e0
    .type FUN_8c20c1e0,@function
FUN_8c20c1e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20c1e0_28,r1
    mov.l	@(48,r1),r4
    mov.l	.LFUN_8c20c1e0_2c,r1
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c20c1e0_1a
    mov	#0,r0
    bra	.LFUN_8c20c1e0_1c
    nop
.LFUN_8c20c1e0_1a:
    mov	#13,r0
.LFUN_8c20c1e0_1c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20c1e0_28:
    .long	_DAT_0c303fb0
.LFUN_8c20c1e0_2c:
    .long	FUN_8c214fa0
    .balign 32
    .size FUN_8c20c1e0,.-FUN_8c20c1e0
#endif

#endif
