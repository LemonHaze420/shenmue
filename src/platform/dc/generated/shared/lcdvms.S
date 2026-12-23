#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1f4dc0,"ax",@progbits
    .align 5
    .global FUN_8c1f4dc0
    .type FUN_8c1f4dc0,@function
FUN_8c1f4dc0:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LFUN_8c1f4dc0_e
    mov.l	.LFUN_8c1f4dc0_20,r1
    mov.l	@r1,r1
    mov.l	r1,@r4
.LFUN_8c1f4dc0_e:
    tst	r5,r5
    bt	.LFUN_8c1f4dc0_18
    mov.l	.LFUN_8c1f4dc0_24,r1
    mov.l	@r1,r1
    mov.l	r1,@r5
.LFUN_8c1f4dc0_18:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4dc0_20:
    .long	__mp_MajorVersion
.LFUN_8c1f4dc0_24:
    .long	__mp_MinorVersion
    .balign 32
    .size FUN_8c1f4dc0,.-FUN_8c1f4dc0

#endif
