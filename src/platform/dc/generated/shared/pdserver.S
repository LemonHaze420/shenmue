#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.pdExecPeripheralServerUser,"ax",@progbits
    .align 5
    .global _pdExecPeripheralServerUser
    .type _pdExecPeripheralServerUser,@function
_pdExecPeripheralServerUser:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#0,r11
    mov.l	.LcheckPort,r13
    mov.l	.LreadPort,r12
.LnextPort:
    mov.l	.LgetDevice,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	.LgetInfo,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov	#52,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.Lperipherals,r1
    mov	r2,r8
    add	r1,r8
    mov.l	r9,@(48,r8)
    mov.l	@(8,r8),r1
    mov.l	r1,@(44,r8)
    mov	r8,r4
    mov	r9,r5
    mov	r10,r6
    jsr	@r13
    nop
    mov	r0,r2
    mov.l	.Lerrors,r1
    mov	r11,r0
    shll2	r0
    mov.l	r2,@(r0,r1)
    mov	r11,r4
    mov	#6,r5
    mov.l	.Ldivide,r1
    jsr	@r1
    nop
    sts	fpul,r3
    mov	#6,r1
    mul.l	r1,r3
    sts	macl,r1
    cmp/eq	r1,r11
    bf	.LattachName
    mov.l	@r9,r0
    tst	#33,r0
    bt	.LresetPort
    mov	r10,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LresetPort
    mov	r10,r1
    add	#4,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LresetPort
    mov.l	.LreadController,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r8,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r12
    nop
    bra	.LupdateButtons
    nop
    nop
    nop
.LresetPort:
    mov.l	.LresetDevice,r1
    mov	r8,r4
    jsr	@r1
    nop
.LupdateButtons:
    mov.l	@(8,r8),r7
    not	r7,r2
    mov.l	r2,@(12,r8)
    mov.l	.Llogic,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LinvertedLogic
    mov.l	@(44,r8),r1
    mov	r7,r3
    xor	r1,r3
    mov	r3,r1
    and	r7,r1
    mov.l	r1,@(16,r8)
    mov	r3,r1
    and	r2,r1
    mov.l	r1,@(20,r8)
    bra	.LadvancePort
    nop
.LinvertedLogic:
    mov.l	@(8,r8),r2
    mov.l	@(44,r8),r1
    mov	r2,r3
    xor	r1,r3
    not	r3,r3
    mov	r3,r1
    or	r2,r1
    mov.l	r1,@(16,r8)
    mov.l	@(12,r8),r1
    or	r3,r1
    mov.l	r1,@(20,r8)
    bra	.LadvancePort
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LattachName:
    mov	r9,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
.LadvancePort:
    add	#1,r11
    mov	#23,r1
    cmp/gt	r1,r11
    bt	.LendServer
    bra	.LnextPort
    nop
.LendServer:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LcheckPort:
    .long	FUN_8c1f7700
.LreadPort:
    .long	_pdReadPort
.LgetDevice:
    .long	_kdGetDevice
.LgetInfo:
    .long	_kdGetDeviceInfo
.Lperipherals:
    .long	_pdPeripherals
.Lerrors:
    .long	_pdgPerError
.Ldivide:
    .long	___sdivsi3_i4
.LreadController:
    .long	_pdReadController
.LresetDevice:
    .long	_pdResetPeripheral
.Llogic:
    .long	_pdgLogic
    .balign 32
    .size _pdExecPeripheralServerUser,.-_pdExecPeripheralServerUser

#endif
