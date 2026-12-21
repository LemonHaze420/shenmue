#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1ef500,"ax",@progbits
    .align 5
    .global FUN_8c1ef500
    .type FUN_8c1ef500,@function
FUN_8c1ef500:
    mov.l	r14,@-r15
    mov	r15,r14
    exts.b	r4,r0
    mov	r0,r1
    add	#-97,r1
    extu.b	r1,r1
    mov	#25,r2
    cmp/hi	r2,r1
    bt	.LFUN_8c1ef500_18
    mov	r0,r1
    add	#-32,r1
    exts.b	r1,r0
.LFUN_8c1ef500_18:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .size FUN_8c1ef500,.-FUN_8c1ef500

    .section .text.FUN_8c1ef520,"ax",@progbits
    .align 5
    .global FUN_8c1ef520
    .type FUN_8c1ef520,@function
FUN_8c1ef520:
    mov.l	r14,@-r15
    mov	r15,r14
    cmp/pl	r6
    bf	.LFUN_8c1ef520_14
.LFUN_8c1ef520_8:
    mov.b	@r4+,r1
    mov.b	r1,@r5
    add	#1,r5
    add	#-1,r6
    cmp/pl	r6
    bt	.LFUN_8c1ef520_8
.LFUN_8c1ef520_14:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1ef520,.-FUN_8c1ef520

    .section .text.FUN_8c1ef540,"ax",@progbits
    .align 5
    .global FUN_8c1ef540
    .type FUN_8c1ef540,@function
FUN_8c1ef540:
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
    mov	r6,r9
    cmp/pl	r9
    bf	.LFUN_8c1ef540_66
    mov.l	.LFUN_8c1ef540_7c,r12
.LFUN_8c1ef540_1c:
    mov.b	@r10,r4
    tst	r4,r4
    bt	.LFUN_8c1ef540_40
    add	#1,r10
    jsr	@r12
    nop
    mov	r0,r8
    mov.b	@r11+,r4
    jsr	@r12
    nop
    cmp/eq	r0,r8
    bt	.LFUN_8c1ef540_60
.LFUN_8c1ef540_34:
    mov	#0,r0
    bra	.LFUN_8c1ef540_68
    nop
    nop
    nop
    nop
.LFUN_8c1ef540_40:
    mov.b	@r11,r1
    tst	r1,r1
    bt	.LFUN_8c1ef540_66
    bra	.LFUN_8c1ef540_34
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1ef540_60:
    add	#-1,r9
    cmp/pl	r9
    bt	.LFUN_8c1ef540_1c
.LFUN_8c1ef540_66:
    mov	#1,r0
.LFUN_8c1ef540_68:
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
.LFUN_8c1ef540_7c:
    .long	FUN_8c1ef500
    .size FUN_8c1ef540,.-FUN_8c1ef540

#endif
