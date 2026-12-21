#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1f1a20,"ax",@progbits
    .align 5
    .global FUN_8c1f1a20
    .type FUN_8c1f1a20,@function
FUN_8c1f1a20:
    mov.l	r14,@-r15
    mov	r15,r14
    exts.b	r4,r2
    mov	r2,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov	#10,r1
    mul.l	r1,r0
    sts	macl,r0
    mov	#15,r1
    and	r2,r1
    add	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1f1a20,.-FUN_8c1f1a20

    .section .text.FUN_8c1f1a60,"ax",@progbits
    .align 5
    .global FUN_8c1f1a60
    .type FUN_8c1f1a60,@function
FUN_8c1f1a60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f1a60_4c,r9
    mov.b	@r8+,r4
    jsr	@r9
    nop
    mov	r0,r11
    mov.b	@r8+,r4
    jsr	@r9
    nop
    mov	r0,r10
    mov.b	@r8,r4
    jsr	@r9
    nop
    mov	r0,r2
    mov	#60,r1
    mul.l	r1,r11
    sts	macl,r0
    add	r10,r0
    mov	#75,r1
    mul.l	r1,r0
    sts	macl,r0
    add	r2,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f1a60_4c:
    .long	FUN_8c1f1a20
    .balign 32
    .size FUN_8c1f1a60,.-FUN_8c1f1a60

#endif
