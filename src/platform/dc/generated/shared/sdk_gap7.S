#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1edaa0,"ax",@progbits
    .align 5
    .global FUN_8c1edaa0
    .type FUN_8c1edaa0,@function
FUN_8c1edaa0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r2
    mov.b	@r2+,r1
    extu.b	r1,r0
    mov.b	@r2,r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r0
    mov	r4,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shll16	r1
    or	r1,r0
    add	#3,r4
    mov.b	@r4,r1
    shll16	r1
    shll8	r1
    or	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1edaa0,.-FUN_8c1edaa0

#endif
