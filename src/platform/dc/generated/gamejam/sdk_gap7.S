#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1edae0,"ax",@progbits
    .align 5
    .global FUN_8c1edae0
    .type FUN_8c1edae0,@function
FUN_8c1edae0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1edae0_2c,r6
    add	#1,r4
    mov	#0,r3
    mov	#4,r7
.LFUN_8c1edae0_c:
    mov.b	@r6+,r2
    mov.b	@r4+,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c1edae0_1a
    mov	#0,r0
    bra	.LFUN_8c1edae0_22
    nop
.LFUN_8c1edae0_1a:
    add	#1,r3
    cmp/gt	r7,r3
    bf	.LFUN_8c1edae0_c
    mov	#1,r0
.LFUN_8c1edae0_22:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1edae0_2c:
    .long	_DAT_0c22f9e8
    .balign 32
    .size FUN_8c1edae0,.-FUN_8c1edae0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1edb20,"ax",@progbits
    .align 5
    .global FUN_8c1edb20
    .type FUN_8c1edb20,@function
FUN_8c1edb20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1edb20_14,r1
    mov.l	@r1,r1
    mov.l	r4,@(48,r1)
    mov	#1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1edb20_14:
    .long	_DAT_0c25a6cc
    .balign 32
    .size FUN_8c1edb20,.-FUN_8c1edb20
#endif

#endif
