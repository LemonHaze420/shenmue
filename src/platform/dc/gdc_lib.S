#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .macro gdc_system_call name, mode, index
    .section .text.\name,"ax",@progbits
    .align 2
    .global _\name
    .type _\name,@function
_\name:
    mov	#\mode,r6
    mov	#\index,r7
    mov.l	.L\name,r0
    mov.l	@r0,r0
    jmp	@r0
    nop
    .align 2
.L\name:
    .long	0x8c0000bc
    .size _\name,.-_\name
    .endm

// @verified - d
    gdc_system_call gdGdcReqCmd, 0, 0
// @verified - d
    gdc_system_call gdGdcGetCmdStat, 0, 1
// @verified - d
    gdc_system_call gdGdcExecServer, 0, 2
// @verified - d
    gdc_system_call gdGdcInitSystem, 0, 3
// @verified - d
    gdc_system_call gdGdcGetDrvStat, 0, 4
// @verified - d
    gdc_system_call gdGdcG1DmaEnd, 0, 5
// @verified - d
    gdc_system_call gdGdcReqDmaTrans, 0, 6
// @verified - d
    gdc_system_call gdGdcCheckDmaTrans, 0, 7
// @verified - d
    gdc_system_call gdGdcReadAbort, 0, 8
// @verified - d
    gdc_system_call gdGdcReset, 0, 9
// @verified - d
    gdc_system_call gdGdcChangeDataType, 0, 10
// @verified - d
    gdc_system_call gdBtGdcReInitEntry, -1, 0
// @verified - d
    gdc_system_call gdBtGdcAddDesc, -1, 1

#endif
