#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ee600,"ax",@progbits
    .align 5
    .global FUN_0c1ee600
    .type FUN_0c1ee600,@function
FUN_0c1ee600:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    shlr8	r0
    shlr2	r0
    mov.l	.LFUN_0c1ee600_28,r1
    and	r1,r0
    mov.l	.LFUN_0c1ee600_2c,r1
    tst	r1,r4
    bt	.LFUN_0c1ee600_16
    or	#240,r0
.LFUN_0c1ee600_16:
    mov.l	.LFUN_0c1ee600_30,r1
    tst	r1,r4
    bt	.LFUN_0c1ee600_1e
    or	#15,r0
.LFUN_0c1ee600_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1ee600_28:
    .long	0x003fff00
.LFUN_0c1ee600_2c:
    .long	0x00020000
.LFUN_0c1ee600_30:
    .long	0x00010000
    .balign 32
    .size FUN_0c1ee600,.-FUN_0c1ee600
#endif

#endif
