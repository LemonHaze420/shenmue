#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text._njSetFogDensityF,"ax",@progbits
    .align 5
    .global _njSetFogDensityF
    .type _njSetFogDensityF,@function
_njSetFogDensityF:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    flds	fr4,fpul
    sts	fpul,r8
    mov	#-23,r1
    mov	r8,r2
    shad	r1,r2
    mov	r2,r1
    add	#-127,r1
    swap.w	r8,r0
    exts.w	r0,r0
    or	#128,r0
    cmp/pz	r1
    bt.s	.L_njSetFogDensityF_26
    extu.b	r0,r0
    shad	r1,r0
    mov	#0,r1
.L_njSetFogDensityF_26:
    extu.b	r1,r1
    mov	r0,r8
    shll8	r8
    or	r1,r8
    mov.l	.L_njSetFogDensityF_40,r1
    jsr	@r1
    mov	r8,r4
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    mov.l	@r15+,r8
.L_njSetFogDensityF_40:
    .long	_kmSetFogDensity
    .balign 32, 0
    .size _njSetFogDensityF,.-_njSetFogDensityF
#endif
