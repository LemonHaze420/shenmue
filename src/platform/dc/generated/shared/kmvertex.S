#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c20a4a0,"ax",@progbits
    .align 5
    .global FUN_8c20a4a0
    .type FUN_8c20a4a0,@function
FUN_8c20a4a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c20a4a0_10
    mov	#0,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_10:
    cmp/eq	#16,r0
    bf	.LFUN_8c20a4a0_1a
    mov	#1,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_1a:
    cmp/eq	#32,r0
    bf	.LFUN_8c20a4a0_24
    mov	#2,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_24:
    cmp/eq	#64,r0
    bf	.LFUN_8c20a4a0_2e
    mov	#3,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_2e:
    mov.w	.LFUN_8c20a4a0_64,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_3a
    mov	#4,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_3a:
    mov.w	.LFUN_8c20a4a0_66,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_46
    mov	#5,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_46:
    mov.w	.LFUN_8c20a4a0_68,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_52
    mov	#6,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_52:
    mov.w	.LFUN_8c20a4a0_6a,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_5a
    mov	#7,r2
.LFUN_8c20a4a0_5a:
    mov	r2,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20a4a0_64:
    .short	0x0080
.LFUN_8c20a4a0_66:
    .short	0x0100
.LFUN_8c20a4a0_68:
    .short	0x0200
.LFUN_8c20a4a0_6a:
    .short	0x0400
    .balign 32
    .size FUN_8c20a4a0,.-FUN_8c20a4a0

#endif
