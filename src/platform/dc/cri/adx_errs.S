#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.adx_errs,"ax",@progbits
    .align 2
    .global _ADXERR_Init
    .type _ADXERR_Init,@function
// @verified - d
_ADXERR_Init:
    sts.l	pr,@-r15
    mov.l	.Ladx_errs0,r3
    mov.l	.Ladx_errs1,r4
    mov.w	.Ladx_errs2,r6
    jsr	@r3
    mov	#0,r5
    mov.l	.Ladx_errs3,r2
    mov	#0,r4
    mov.l	.Ladx_errs4,r3
    mov.l	r4,@r2
    lds.l	@r15+,pr
    rts
    mov.l	r4,@r3
    .size _ADXERR_Init,.-_ADXERR_Init

    .global _ADXERR_Finish
    .type _ADXERR_Finish,@function
// @verified - d
_ADXERR_Finish:
    sts.l	pr,@-r15
    mov.l	.Ladx_errs0,r3
    mov.l	.Ladx_errs1,r4
    mov.w	.Ladx_errs2,r6
    jsr	@r3
    mov	#0,r5
    mov.l	.Ladx_errs3,r2
    mov	#0,r4
    mov.l	.Ladx_errs4,r3
    mov.l	r4,@r2
    lds.l	@r15+,pr
    rts
    mov.l	r4,@r3
    .size _ADXERR_Finish,.-_ADXERR_Finish

    .global _ADXERR_EntryErrFunc
    .type _ADXERR_EntryErrFunc,@function
// @verified - d
_ADXERR_EntryErrFunc:
    mov.l	.Ladx_errs3,r2
    mov.l	.Ladx_errs4,r3
    mov.l	r4,@r2
    rts
    mov.l	r5,@r3
    .size _ADXERR_EntryErrFunc,.-_ADXERR_EntryErrFunc

    .global _ADXERR_CallErrFunc1
    .type _ADXERR_CallErrFunc1,@function
// @verified - d
_ADXERR_CallErrFunc1:
    mov.l	r14,@-r15
    mov	r4,r5
    sts.l	pr,@-r15
    mov.l	.Ladx_errs5,r3
    mov.l	.Ladx_errs1,r4
    mov.w	.Ladx_errs6,r6
    jsr	@r3
    nop
    mov.l	.Ladx_errs3,r2
    mov.l	@r2,r14
    tst	r14,r14
    bt	.Ladx_errs7
    mov.l	.Ladx_errs4,r1
    mov.l	.Ladx_errs1,r5
    jsr	@r14
    mov.l	@r1,r4
.Ladx_errs7:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXERR_CallErrFunc1,.-_ADXERR_CallErrFunc1

    .global _ADXERR_CallErrFunc2
    .type _ADXERR_CallErrFunc2,@function
// @verified - d
_ADXERR_CallErrFunc2:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.w	.Ladx_errs6,r6
    mov.l	.Ladx_errs5,r3
    mov.l	r5,@r15
    mov	r4,r5
    mov.l	.Ladx_errs1,r14
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_errs8,r3
    mov.l	@r15,r5
    mov.w	.Ladx_errs6,r6
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_errs3,r2
    mov.l	@r2,r13
    tst	r13,r13
    bt	.Ladx_errs9
    mov.l	.Ladx_errs4,r1
    mov	r14,r5
    jsr	@r13
    mov.l	@r1,r4
.Ladx_errs9:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXERR_CallErrFunc2,.-_ADXERR_CallErrFunc2

    .global _ADXERR_ItoA
    .type _ADXERR_ItoA,@function
// @verified - d
_ADXERR_ItoA:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r5,r13
    mov	r13,r12
    add	#32,r12
    mov	r13,r5
    cmp/hs	r12,r5
    mov	#0,r14
    mov.l	r6,@r15
    mov	r13,r7
    bt.s	.Ladx_errs10
    mov	#10,r6
.Ladx_errs11:
    mov.l	.Ladx_errs12,r2
    mov	r4,r1
    jsr	@r2
    mov	r6,r0
    mov.l	.Ladx_errs13,r3
    mov.b	r0,@r5
    mov	r6,r0
    jsr	@r3
    mov	r4,r1
    mov	r0,r4
    tst	r4,r4
    bf	.Ladx_errs14
    bra	.Ladx_errs10
    mov.b	r14,@r7
.Ladx_errs14:
    add	#1,r5
    cmp/hs	r12,r5
    bf.s	.Ladx_errs11
    add	#1,r7
.Ladx_errs10:
    mov.l	.Ladx_errs15,r3
    mov.l	.Ladx_errs16,r12
    jsr	@r3
    mov	r12,r4
    mov.l	@r15,r6
    mov	r0,r4
    add	#-1,r6
    cmp/ge	r6,r4
    bt	.Ladx_errs17
    bra	.Ladx_errs18
    mov	r4,r5
.Ladx_errs2:
    .word	0x0100
.Ladx_errs6:
    .word	0x00ff
    .word	0x0000
.Ladx_errs1:
    .long	.Ladx_errs_BSG
.Ladx_errs0:
    .long	_memset
.Ladx_errs3:
    .long	.Ladx_errs_DSG
.Ladx_errs4:
    .long	.Ladx_errs_DSG+4
.Ladx_errs5:
    .long	_strncpy
.Ladx_errs8:
    .long	_strncat
.Ladx_errs12:
    .long	__modls
.Ladx_errs13:
    .long	__divls
.Ladx_errs16:
    .long	.Ladx_errs_BSG+256
.Ladx_errs15:
    .long	_strlen
.Ladx_errs17:
    mov	r6,r5
.Ladx_errs18:
    cmp/pl	r5
    bf.s	.Ladx_errs19
    mov	r14,r4
.Ladx_errs20:
    mov	r5,r3
    mov	r4,r0
    sub	r0,r3
    add	#-1,r3
    add	r12,r3
    add	#1,r4
    mov.b	@r3,r3
    cmp/ge	r5,r4
    bf.s	.Ladx_errs20
    mov.b	r3,@(r0,r13)
.Ladx_errs19:
    mov	r4,r0
    mov.b	r14,@(r0,r13)
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXERR_ItoA,.-_ADXERR_ItoA

    .global _ADXERR_ItoA2
    .type _ADXERR_ItoA2,@function
// @verified - d
_ADXERR_ItoA2:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r6,r14
    mov	r7,r6
    mov.l	r5,@(4,r15)
    mov.l	r7,@r15
    bsr	_ADXERR_ItoA
    mov	r14,r5
    mov.l	.Ladx_errs21,r13
    jsr	@r13
    mov	r14,r4
    mov.l	@r15,r2
    mov.l	.Ladx_errs22,r5
    sub	r0,r2
    mov.l	.Ladx_errs23,r3
    mov	r2,r6
    add	#-1,r6
    jsr	@r3
    mov	r14,r4
    jsr	@r13
    mov	r14,r4
    neg	r0,r0
    mov	r0,r6
    add	#4,r6
    mov.l	r6,@-r15
    jsr	@r13
    mov	r14,r4
    mov.l	@(8,r15),r4
    mov	r14,r5
    mov.l	@r15+,r6
    add	r0,r5
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    bra	_ADXERR_ItoA
    mov.l	@r15+,r14
.Ladx_errs21:
    .long	_strlen
.Ladx_errs22:
    .long	.Ladx_errs_CSG
.Ladx_errs23:
    .long	_strncat
    .size _ADXERR_ItoA2,.-_ADXERR_ItoA2

    .section .rodata.adx_errs,"a",@progbits
    .align 2
.Ladx_errs_CSG:
    .byte	0x20,0x00

    .section .data.adx_errs,"aw",@progbits
    .align 2
.Ladx_errs_DSG:
    .global _adxerr_func
_adxerr_func:
    .byte	0x00,0x00,0x00,0x00
    .global _adxerr_obj
_adxerr_obj:
    .byte	0x00,0x00,0x00,0x00

    .section .bss.adx_errs,"aw",@nobits
    .align 2
.Ladx_errs_BSG:
    .global _adxerr_msg
_adxerr_msg:
    .space	288

    .global _ADXERR_CallErrFunc
    .set _ADXERR_CallErrFunc,_ADXERR_CallErrFunc1

#endif
