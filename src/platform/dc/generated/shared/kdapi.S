#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1f1f00,"ax",@progbits
    .align 5
    .global FUN_8c1f1f00
    .type FUN_8c1f1f00,@function
FUN_8c1f1f00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f1f00_14,r2
    mov.w	.LFUN_8c1f1f00_12,r1
    mov.l	r1,@r2
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f1f00_12:
    .short	0x1000
.LFUN_8c1f1f00_14:
    .long	0xa05f6900
    .balign 32
    .size FUN_8c1f1f00,.-FUN_8c1f1f00

#endif
