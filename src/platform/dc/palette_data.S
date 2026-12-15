#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.SetPaletteData,"ax",@progbits
    .align 2
    .global _SetPaletteData
    .type _SetPaletteData,@function
// @verified - d
_SetPaletteData:
    mov.b	@(1,gbr),r0
    mov.l	.Lshadow,r2
    cmp/eq	#3,r0
    shll2	r4
    mov	r2,r0
    bt	.Lwords
.Lhalves:
    mov.w	@r5+,r1
    dt	r6
    mov.w	r1,@(r0,r4)
    bf.s	.Lhalves
    add	#4,r4
    mov	#1,r0
    rts
    mov.b	r0,@(0,gbr)
.Lwords:
    mov.l	@r5+,r1
    dt	r6
    mov.l	r1,@(r0,r4)
    bf.s	.Lwords
    add	#4,r4
    mov	#1,r0
    rts
    mov.b	r0,@(0,gbr)
    .align 2
.Lshadow:
    .long	__Q37shenmue2dc3sdk.g_paletteShadow
    .size _SetPaletteData,.-_SetPaletteData

#endif
