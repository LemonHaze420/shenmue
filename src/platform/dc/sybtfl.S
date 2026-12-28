#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .macro sybtfl_system_call name, index
    .section .text.\name,"ax",@progbits
    .align 2
    .global _\name
    .type _\name,@function
_\name:
    mov	#\index,r7
    mov.l	.L\name,r0
    mov.l	@r0,r0
    jmp	@r0
    nop
    .align 2
.L\name:
    .long	0x8c0000b8
    .size _\name,.-_\name
    .endm

// @verified - d
    sybtfl_system_call syBtFlGetInfo, 0
// @verified - d
    sybtfl_system_call syBtFlRead, 1
// @verified - d
    sybtfl_system_call syBtFlWrite, 2
// @verified - d
    sybtfl_system_call syBtFlDeleteSct, 3

#endif
