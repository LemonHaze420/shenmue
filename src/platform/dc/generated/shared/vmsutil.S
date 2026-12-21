#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c202020,"ax",@progbits
    .align 5
    .global FUN_8c202020
    .type FUN_8c202020,@function
FUN_8c202020:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	#0,r2
    mov.b	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c202020_26
    mov	#1,r0
    mov	#11,r3
.LFUN_8c202020_12:
    add	#1,r2
    add	#1,r4
    cmp/gt	r3,r2
    bt	.LFUN_8c202020_26
    mov.b	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c202020_26
    add	#1,r0
    bra	.LFUN_8c202020_12
    nop
.LFUN_8c202020_26:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c202020,.-FUN_8c202020

    .section .text.FUN_8c202aa0,"ax",@progbits
    .align 5
    .global FUN_8c202aa0
    .type FUN_8c202aa0,@function
FUN_8c202aa0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#72,r6
    mov.l	.LFUN_8c202aa0_1c,r1
    mov	#0,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c202aa0_1c:
    .long	_memset
    .size FUN_8c202aa0,.-FUN_8c202aa0

    .section .text.FUN_8c202c00,"ax",@progbits
    .align 5
    .global FUN_8c202c00
    .type FUN_8c202c00,@function
FUN_8c202c00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov	r0,r2
    shlr2	r2
    shlr2	r2
    and	#15,r0
    mov	#10,r1
    mul.l	r1,r2
    sts	macl,r1
    add	r0,r1
    extu.w	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .size FUN_8c202c00,.-FUN_8c202c00

    .section .text.FUN_8c204360,"ax",@progbits
    .align 5
    .global FUN_8c204360
    .type FUN_8c204360,@function
FUN_8c204360:
    mov.l	r14,@-r15
    mov	r15,r14
    bra	.LFUN_8c204360_2e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204360_20:
    mov.b	@r4+,r2
    mov.b	@r5+,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c204360_2e
    mov	#0,r0
    bra	.LFUN_8c204360_38
    nop
.LFUN_8c204360_2e:
    mov	r6,r1
    add	#-1,r6
    cmp/pl	r1
    bt	.LFUN_8c204360_20
    mov	#1,r0
.LFUN_8c204360_38:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .size FUN_8c204360,.-FUN_8c204360

    .section .text.FUN_8c2043a0,"ax",@progbits
    .align 5
    .global FUN_8c2043a0
    .type FUN_8c2043a0,@function
FUN_8c2043a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r6,r1
    cmp/pz	r6
    bt	.LFUN_8c2043a0_c
    add	#3,r1
.LFUN_8c2043a0_c:
    shar	r1
    shar	r1
    mov	r1,r6
    bra	.LFUN_8c2043a0_28
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2043a0_20:
    mov.l	@r4+,r1
    mov.l	r1,@r5
    add	#4,r5
    mov	r6,r1
.LFUN_8c2043a0_28:
    add	#-1,r6
    cmp/pl	r1
    bt	.LFUN_8c2043a0_20
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2043a0,.-FUN_8c2043a0

    .section .text.FUN_8c2043e0,"ax",@progbits
    .align 5
    .global FUN_8c2043e0
    .type FUN_8c2043e0,@function
FUN_8c2043e0:
    mov.l	r14,@-r15
    mov	r15,r14
    bra	.LFUN_8c2043e0_26
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2043e0_20:
    mov.b	@r4+,r1
    mov.b	r1,@r5
    add	#1,r5
.LFUN_8c2043e0_26:
    mov	r6,r1
    add	#-1,r6
    cmp/pl	r1
    bt	.LFUN_8c2043e0_20
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2043e0,.-FUN_8c2043e0

    .section .text.FUN_8c204440,"ax",@progbits
    .align 5
    .global FUN_8c204440
    .type FUN_8c204440,@function
FUN_8c204440:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	#6,r1
    shld	r1,r5
    cmp/pl	r5
    bf	.LFUN_8c204440_2e
.LFUN_8c204440_e:
    mov.b	@r4+,r2
    mov	#8,r3
.LFUN_8c204440_12:
    mov.w	.LFUN_8c204440_36,r1
    and	r2,r1
    tst	r1,r1
    bf	.LFUN_8c204440_2e
    mov	r2,r1
    add	r1,r1
    exts.b	r1,r2
    add	#1,r0
    add	#-1,r3
    cmp/pl	r3
    bt	.LFUN_8c204440_12
    add	#-1,r5
    cmp/pl	r5
    bt	.LFUN_8c204440_e
.LFUN_8c204440_2e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c204440_36:
    .short	0x0080
    .balign 32
    .size FUN_8c204440,.-FUN_8c204440

    .section .text.FUN_8c204480,"ax",@progbits
    .align 5
    .global FUN_8c204480
    .type FUN_8c204480,@function
FUN_8c204480:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#6,r1
    shld	r1,r6
    cmp/pl	r6
    bf	.LFUN_8c204480_6a
    mov	#7,r8
    mov	#0,r7
    mov	#-1,r3
.LFUN_8c204480_14:
    cmp/gt	r8,r4
    bf	.LFUN_8c204480_22
    mov.b	r7,@r5
    add	#1,r5
    add	#-8,r4
    bra	.LFUN_8c204480_64
    nop
.LFUN_8c204480_22:
    cmp/pl	r4
    bf	.LFUN_8c204480_60
    mov	#8,r2
.LFUN_8c204480_28:
    mov	r0,r1
    add	r1,r1
    exts.b	r1,r0
    cmp/pl	r4
    bf	.LFUN_8c204480_38
    add	#-1,r4
    bra	.LFUN_8c204480_3c
    nop
.LFUN_8c204480_38:
    or	#1,r0
    exts.b	r0,r0
.LFUN_8c204480_3c:
    add	#-1,r2
    cmp/pl	r2
    bt	.LFUN_8c204480_28
    mov.b	r0,@r5
    bra	.LFUN_8c204480_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204480_60:
    mov.b	r3,@r5
.LFUN_8c204480_62:
    add	#1,r5
.LFUN_8c204480_64:
    add	#-1,r6
    cmp/pl	r6
    bt	.LFUN_8c204480_14
.LFUN_8c204480_6a:
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    .balign 32
    .size FUN_8c204480,.-FUN_8c204480

#endif
