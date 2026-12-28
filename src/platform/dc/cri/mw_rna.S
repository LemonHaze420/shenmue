#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.mw_rna,"ax",@progbits
    .align 2
    .global _mwlRnaSetSvrInt
    .type _mwlRnaSetSvrInt,@function
// @verified - d
_mwlRnaSetSvrInt:
    rts
    nop
    .size _mwlRnaSetSvrInt,.-_mwlRnaSetSvrInt

    .global _mwRnaInit
    .type _mwRnaInit,@function
// @verified - d
_mwRnaInit:
    mov.l	r14,@-r15
    mov.l	.Lmw_rna0,r14
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    mov.l	@r14,r2
    mov.l	.Lmw_rna1,r3
    tst	r2,r2
    bf.s	.Lmw_rna2
    mov.l	@r3,r3
    mov.l	.Lmw_rna3,r3
    jsr	@r3
    nop
    mov.l	.Lmw_rna4,r2
    mov.l	.Lmw_rna5,r4
    mov.w	.Lmw_rna6,r6
    jsr	@r2
    mov	#0,r5
    mov.l	.Lmw_rna4,r3
    mov.l	.Lmw_rna7,r4
    mov.w	.Lmw_rna8,r6
    jsr	@r3
    mov	#0,r5
    mov.l	.Lmw_rna9,r5
    mov	#0,r4
    mov.w	.Lmw_rna10,r7
    mov.l	.Lmw_rna11,r6
.Lmw_rna12:
    add	#1,r4
    mov.l	r5,@r6
    cmp/ge	r7,r4
    bf.s	.Lmw_rna12
    add	#4,r6
    mov.l	.Lmw_rna13,r13
    mov.l	@r13,r2
    tst	r2,r2
    bf	.Lmw_rna14
    mov.l	.Lmw_rna15,r3
    jsr	@r3
    nop
    mov.l	r0,@r13
.Lmw_rna14:
    mov.l	@r13,r2
    mov.l	.Lmw_rna16,r1
    mov.l	@(12,r2),r3
    jsr	@r3
    mov.l	@r1,r4
    bsr	_mwlRnaSetSvrInt
    nop
    mov.l	.Lmw_rna17,r2
    mov	#0,r5
    jsr	@r2
    mov	r5,r4
.Lmw_rna2:
    mov.l	@r14,r3
    add	#1,r3
    mov.l	r3,@r14
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lmw_rna6:
    .word	0x0480
.Lmw_rna8:
    .word	0x0820
.Lmw_rna10:
    .word	0x0200
.Lmw_rna1:
    .long	.Lmw_rna_DSG
.Lmw_rna0:
    .long	.Lmw_rna_DSG+4
.Lmw_rna3:
    .long	_mwRnaInitCs
.Lmw_rna5:
    .long	.Lmw_rna_BSG
.Lmw_rna4:
    .long	_memset
.Lmw_rna7:
    .long	.Lmw_rna_BSG+1152
.Lmw_rna11:
    .long	.Lmw_rna_BSG+3232
.Lmw_rna9:
    .long	0x80808080
.Lmw_rna13:
    .long	.Lmw_rna_DSG+8
.Lmw_rna15:
    .long	_mwSndGetLibHn
.Lmw_rna16:
    .long	.Lmw_rna_DSG+12
.Lmw_rna17:
    .long	_mwRnaErrEntryFunc
    .size _mwRnaInit,.-_mwRnaInit

    .global _mwRnaFinish
    .type _mwRnaFinish,@function
// @verified - d
_mwRnaFinish:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	.Lmw_rna18,r4
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    sts.l	pr,@-r15
    mov.l	@r4,r3
    add	#-1,r3
    mov	r3,r2
    tst	r2,r2
    bf.s	.Lmw_rna19
    mov.l	r3,@r4
    mov.l	.Lmw_rna20,r11
    mov.w	.Lmw_rna21,r10
    mov.w	.Lmw_rna22,r14
    mov	r11,r9
    add	r10,r9
    mov	r11,r4
    mov	r11,r12
    mov	r11,r13
.Lmw_rna23:
    mov.b	@r13,r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna24
    bsr	_mwRnaStop
    mov	r12,r4
.Lmw_rna24:
    add	r14,r13
    cmp/hs	r9,r13
    bf.s	.Lmw_rna23
    add	r14,r12
    mov	r11,r9
    mov	r11,r13
    add	r10,r9
    mov	r11,r4
    mov	r11,r5
    mov	r11,r12
.Lmw_rna25:
    mov.b	@r13,r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna26
    bsr	_mwRnaDestroy
    mov	r12,r4
.Lmw_rna26:
    add	r14,r13
    cmp/hs	r9,r13
    bf.s	.Lmw_rna25
    add	r14,r12
    mov.l	.Lmw_rna27,r2
    mov	#0,r5
    mov	r10,r6
    jsr	@r2
    mov	r11,r4
    mov.l	.Lmw_rna27,r3
    mov.l	.Lmw_rna28,r4
    mov.w	.Lmw_rna29,r6
    jsr	@r3
    mov	#0,r5
    mov.l	.Lmw_rna30,r5
    mov	#0,r4
    mov.w	.Lmw_rna31,r7
    mov.l	.Lmw_rna32,r6
.Lmw_rna33:
    add	#1,r4
    mov.l	r5,@r6
    cmp/ge	r7,r4
    bf.s	.Lmw_rna33
    add	#4,r6
    mov.l	.Lmw_rna34,r3
    mov.l	@r3,r2
    mov.l	@(16,r2),r1
    jsr	@r1
    nop
    lds.l	@r15+,pr
    mov.l	.Lmw_rna35,r3
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    jmp	@r3
    mov.l	@r15+,r14
.Lmw_rna19:
    lds.l	@r15+,pr
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaFinish,.-_mwRnaFinish

    .global _mwRnaSetupSnd
    .type _mwRnaSetupSnd,@function
// @verified - d
_mwRnaSetupSnd:
    mov.l	.Lmw_rna34,r3
    mov.l	.Lmw_rna36,r2
    mov.l	r4,@r3
    rts
    mov.l	r5,@r2
    .size _mwRnaSetupSnd,.-_mwRnaSetupSnd

    .global _mwlRnaSetInitMember
    .type _mwlRnaSetInitMember,@function
// @verified - d
_mwlRnaSetInitMember:
    mov	#0,r5
    mov.w	.Lmw_rna37,r6
    mov	r5,r0
    mov.b	r0,@(1,r4)
    mov.b	r0,@(4,r4)
    mov	#-45,r3
    mov.b	r0,@(5,r4)
    mov.b	r0,@(6,r4)
    mov.l	r0,@(52,r4)
    mov.l	r0,@(44,r4)
    mov.l	r0,@(48,r4)
    mov	#64,r0
    mov.l	r6,@(r0,r4)
    mov	#68,r0
    mov.l	r6,@(r0,r4)
    mov	#72,r0
    mov.l	r5,@(r0,r4)
    mov	#96,r0
    mov.l	r5,@(r0,r4)
    mov	#108,r0
    mov.l	r5,@(r0,r4)
    mov	#112,r0
    mov.l	r3,@(r0,r4)
    mov	#116,r0
    mov.l	r5,@(r0,r4)
    mov	#120,r0
    mov.l	r5,@(r0,r4)
    mov	#124,r0
    mov.l	r5,@(r0,r4)
    add	#4,r0
    mov.l	r5,@(r0,r4)
    add	#4,r0
    mov.l	r5,@(r0,r4)
    add	#8,r0
    mov.l	r5,@(r0,r4)
    mov	r5,r0
    mov.b	r0,@(7,r4)
    mov.w	.Lmw_rna38,r0
    rts
    mov.l	r5,@(r0,r4)
    .size _mwlRnaSetInitMember,.-_mwlRnaSetInitMember

    .global _mwlRnaAlloc
    .type _mwlRnaAlloc,@function
// @verified - d
_mwlRnaAlloc:
    mov.w	.Lmw_rna21,r0
    mov.l	.Lmw_rna20,r6
    add	r6,r0
    mov	r6,r4
    mov	r6,r5
    mov.w	.Lmw_rna22,r6
    cmp/hs	r0,r4
    bt.s	.Lmw_rna39
    mov	#0,r7
.Lmw_rna40:
    mov.b	@r4,r2
    tst	r2,r2
    bf	.Lmw_rna41
    bra	.Lmw_rna39
    mov	r5,r7
.Lmw_rna21:
    .word	0x0480
.Lmw_rna22:
    .word	0x0090
.Lmw_rna29:
    .word	0x0820
.Lmw_rna31:
    .word	0x0200
.Lmw_rna37:
    .word	0x2000
.Lmw_rna38:
    .word	0x0088
.Lmw_rna18:
    .long	.Lmw_rna_DSG+4
.Lmw_rna20:
    .long	.Lmw_rna_BSG
.Lmw_rna27:
    .long	_memset
.Lmw_rna28:
    .long	.Lmw_rna_BSG+1152
.Lmw_rna32:
    .long	.Lmw_rna_BSG+3232
.Lmw_rna30:
    .long	0x80808080
.Lmw_rna34:
    .long	.Lmw_rna_DSG+8
.Lmw_rna35:
    .long	_mwRnaFinishCs
.Lmw_rna36:
    .long	.Lmw_rna_DSG+12
.Lmw_rna41:
    add	r6,r4
    cmp/hs	r0,r4
    bf.s	.Lmw_rna40
    add	r6,r5
.Lmw_rna39:
    rts
    mov	r7,r0
    .size _mwlRnaAlloc,.-_mwlRnaAlloc

    .global _mwRnaCreate
    .type _mwRnaCreate,@function
// @verified - d
_mwRnaCreate:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	#1,r3
    mov.l	.Lmw_rna42,r12
    mov	r5,r13
    cmp/ge	r3,r13
    bf.s	.Lmw_rna43
    mov	r4,r11
    mov	#2,r1
    cmp/gt	r1,r13
    bf	.Lmw_rna44
.Lmw_rna43:
    mov.l	.Lmw_rna45,r3
    jsr	@r12
    mov.l	r3,@-r15
    bra	.Lmw_rna46
    add	#4,r15
.Lmw_rna44:
    tst	r11,r11
    bt	.Lmw_rna47
    mov	#0,r10
    cmp/pl	r13
    mov	r10,r5
    bf.s	.Lmw_rna48
    mov	r11,r4
.Lmw_rna49:
    mov.l	@r4,r2
    tst	r2,r2
    bf	.Lmw_rna50
.Lmw_rna47:
    mov.l	.Lmw_rna51,r14
    jsr	@r12
    mov.l	r14,@-r15
    add	#4,r15
.Lmw_rna46:
    bra	.Lmw_rna52
    mov	#0,r0
.Lmw_rna50:
    add	#1,r5
    cmp/ge	r13,r5
    bf.s	.Lmw_rna49
    add	#4,r4
.Lmw_rna48:
    mov.l	.Lmw_rna53,r2
    jsr	@r2
    mov	r15,r4
    bsr	_mwlRnaAlloc
    nop
    mov	r0,r14
    tst	r14,r14
    bf	.Lmw_rna54
    mov.l	.Lmw_rna55,r3
    jsr	@r12
    mov.l	r3,@-r15
    bra	.Lmw_rna56
    add	#4,r15
.Lmw_rna54:
    mov	r13,r0
    mov	r10,r5
    cmp/pl	r13
    mov.b	r0,@(3,r14)
    mov.b	r0,@(2,r14)
    bf.s	.Lmw_rna57
    mov	r10,r4
.Lmw_rna58:
    mov	r4,r0
    mov	r14,r3
    mov.l	@(r0,r11),r2
    add	#16,r3
    add	#1,r5
    add	r4,r3
    cmp/ge	r13,r5
    mov.l	r2,@r3
    bf.s	.Lmw_rna58
    add	#4,r4
.Lmw_rna57:
    mov.l	.Lmw_rna59,r3
    mov.l	@r3,r2
    mov.l	@(20,r2),r1
    jsr	@r1
    mov	r13,r4
    mov	r0,r3
    tst	r3,r3
    bf.s	.Lmw_rna60
    mov.l	r0,@(56,r14)
    mov.l	.Lmw_rna61,r3
    jsr	@r12
    mov.l	r3,@-r15
    add	#4,r15
    bra	.Lmw_rna56
    mov	r10,r14
.Lmw_rna60:
    bsr	_mwlRnaSetInitMember
    mov	r14,r4
    mov	#16,r5
    bsr	_mwRnaSetBitPerSmpl
    mov	r14,r4
    mov.l	.Lmw_rna62,r5
    bsr	_mwRnaSetSfreq
    mov	r14,r4
    mov.b	@(3,r14),r0
    extu.b	r0,r5
    bsr	_mwRnaSetNumChan
    mov	r14,r4
    mov.l	@(56,r14),r2
    mov.l	r2,@(4,r15)
    mov.l	@r2,r3
    mov.l	@(24,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	#1,r3
    mov.l	r0,@(40,r14)
    mov.b	r3,@r14
.Lmw_rna56:
    mov.l	.Lmw_rna63,r2
    jsr	@r2
    mov	r15,r4
    mov	r14,r0
.Lmw_rna52:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaCreate,.-_mwRnaCreate

    .global _mwRnaDestroy
    .type _mwRnaDestroy,@function
// @verified - d
_mwRnaDestroy:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lmw_rna64
    mov.l	.Lmw_rna42,r3
    mov.l	.Lmw_rna65,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna64:
    mov.l	.Lmw_rna53,r2
    jsr	@r2
    mov	r15,r4
    mov.b	@(1,r14),r0
    tst	r0,r0
    bt	.Lmw_rna66
    bsr	_mwRnaStop
    mov	r14,r4
.Lmw_rna66:
    mov	#0,r5
    mov.b	r5,@r14
    bra	.Lmw_rna67
    mov	r5,r4
.Lmw_rna42:
    .long	_mwRnaErrCallFunc
.Lmw_rna45:
    .long	.Lmw_rna_CSG
.Lmw_rna51:
    .long	.Lmw_rna_CSG+48
.Lmw_rna53:
    .long	_mwRnaLockCs
.Lmw_rna55:
    .long	.Lmw_rna_CSG+92
.Lmw_rna59:
    .long	.Lmw_rna_DSG+8
.Lmw_rna61:
    .long	.Lmw_rna_CSG+140
.Lmw_rna62:
    .long	0x0000ac44
.Lmw_rna63:
    .long	_mwRnaUnlockCs
.Lmw_rna65:
    .long	.Lmw_rna_CSG+176
.Lmw_rna68:
    mov	r14,r3
    mov	r4,r2
    add	#16,r3
    shll2	r2
    add	r3,r2
    add	#1,r4
    mov.l	r5,@r2
.Lmw_rna67:
    mov.b	@(2,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r4
    bf	.Lmw_rna68
    mov.l	@(56,r14),r2
    mov.l	r2,@(4,r15)
    mov.l	@r2,r3
    mov.l	@(12,r3),r1
    jsr	@r1
    mov	r2,r4
    mov.l	.Lmw_rna69,r3
    mov	#0,r5
    mov.w	.Lmw_rna70,r6
    jsr	@r3
    mov	r14,r4
    mov.l	.Lmw_rna71,r2
    jsr	@r2
    mov	r15,r4
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaDestroy,.-_mwRnaDestroy

    .global _mwRnaStart
    .type _mwRnaStart,@function
// @verified - d
_mwRnaStart:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lmw_rna72
    mov.l	.Lmw_rna73,r3
    mov.l	.Lmw_rna74,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna72:
    mov.l	.Lmw_rna75,r2
    jsr	@r2
    mov	r15,r4
    mov.b	@(1,r14),r0
    tst	r0,r0
    bt	.Lmw_rna76
    bsr	_mwRnaStop
    mov	r14,r4
.Lmw_rna76:
    mov	#4,r0
    mov.b	r0,@(1,r14)
    mov	#68,r0
    mov.l	@(r0,r14),r3
    mov	#64,r0
    mov	#1,r5
    mov.l	r3,@(r0,r14)
    bsr	_mwRnaSetTransSw
    mov	r14,r4
    mov.l	.Lmw_rna71,r2
    jsr	@r2
    mov	r15,r4
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaStart,.-_mwRnaStart

    .global _mwlRnaClearBuf
    .type _mwlRnaClearBuf,@function
// @verified - d
_mwlRnaClearBuf:
    rts
    nop
    .size _mwlRnaClearBuf,.-_mwlRnaClearBuf

    .global _mwRnaStop
    .type _mwRnaStop,@function
// @verified - d
_mwRnaStop:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lmw_rna77
    mov.l	.Lmw_rna73,r3
    mov.l	.Lmw_rna74,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna77:
    mov.b	@(1,r14),r0
    tst	r0,r0
    bt	.Lmw_rna78
    mov.l	.Lmw_rna75,r2
    jsr	@r2
    mov	r15,r4
    mov	#0,r5
    bsr	_mwRnaSetPlaySw
    mov	r14,r4
    mov	#0,r5
    bsr	_mwRnaSetTransSw
    mov	r14,r4
    bsr	_mwlRnaClearBuf
    mov	r14,r4
    mov	#0,r4
    mov.l	.Lmw_rna71,r3
    mov	r4,r0
    mov.b	r0,@(7,r14)
    mov.b	r0,@(1,r14)
    jsr	@r3
    mov	r15,r4
.Lmw_rna78:
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaStop,.-_mwRnaStop

    .global _mwRnaFlush
    .type _mwRnaFlush,@function
// @verified - d
_mwRnaFlush:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna79
    mov.l	.Lmw_rna73,r3
    mov.l	.Lmw_rna74,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    nop
.Lmw_rna79:
    mov.b	@(6,r4),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bt	.Lmw_rna80
    mov	#1,r0
    mov.b	r0,@(6,r4)
.Lmw_rna80:
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaFlush,.-_mwRnaFlush

    .global _mwlRnaStartCopy
    .type _mwlRnaStartCopy,@function
// @verified - d
_mwlRnaStartCopy:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	r4,@r15
    mov.l	@(16,r15),r14
    cmp/pl	r14
    bt	.Lmw_rna81
    mov	#0,r0
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna70:
    .word	0x0090
    .word	0x0000
.Lmw_rna69:
    .long	_memset
.Lmw_rna71:
    .long	_mwRnaUnlockCs
.Lmw_rna74:
    .long	.Lmw_rna_CSG+176
.Lmw_rna73:
    .long	_mwRnaErrCallFunc
.Lmw_rna75:
    .long	_mwRnaLockCs
.Lmw_rna81:
    mov.l	@r15,r2
    mov	#76,r0
    mov.l	@(56,r2),r3
    mov.l	r3,@(4,r15)
    mov.l	@r3,r2
    mov.l	@(r0,r2),r1
    mov.l	r14,@-r15
    jsr	@r1
    mov.l	@(8,r15),r4
    add	#4,r15
    mov.l	@r15,r3
    mov	#92,r0
    mov	#1,r2
    mov.l	r2,@(r0,r3)
    mov	r14,r0
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwlRnaStartCopy,.-_mwlRnaStartCopy

    .global _mwlRnaIsCopyEnd
    .type _mwlRnaIsCopyEnd,@function
// @verified - d
_mwlRnaIsCopyEnd:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	#92,r0
    mov	r4,r12
    mov.l	@(r0,r12),r3
    tst	r3,r3
    bf	.Lmw_rna82
    bra	.Lmw_rna83
    mov	#0,r0
.Lmw_rna82:
    mov	r15,r11
    add	#8,r11
    mov	r11,r3
    mov	r3,r2
    mov	#1,r4
    mov.l	r3,@r15
    mov	r4,r10
    add	#4,r2
    mov	#0,r13
    mov.l	r2,@(4,r15)
    mov.l	r10,@r2
    mov.l	r10,@r3
    bra	.Lmw_rna84
    mov	r13,r14
.Lmw_rna85:
    mov.l	@(56,r12),r9
    mov	#84,r0
    mov	r14,r5
    mov.l	@r9,r2
    mov.l	@(r0,r2),r3
    jsr	@r3
    mov	r9,r4
    cmp/eq	#1,r0
    bt.s	.Lmw_rna86
    mov	r0,r4
    mov	r14,r0
    shll2	r0
    mov.l	r13,@(r0,r11)
.Lmw_rna86:
    add	#1,r14
.Lmw_rna84:
    mov.b	@(3,r12),r0
    extu.b	r0,r0
    cmp/ge	r0,r14
    bf	.Lmw_rna85
    mov.l	@r15,r2
    mov.l	@r2,r3
    tst	r3,r3
    bt	.Lmw_rna87
    mov.l	@(4,r15),r3
    mov.l	@r3,r2
    tst	r2,r2
    bf	.Lmw_rna88
.Lmw_rna87:
    mov	r13,r10
.Lmw_rna88:
    mov	r10,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna89
    mov	#92,r0
    mov.l	r13,@(r0,r12)
.Lmw_rna89:
    mov	r10,r0
.Lmw_rna83:
    add	#16,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlRnaIsCopyEnd,.-_mwlRnaIsCopyEnd

    .global _mwlRnaAddRdPos
    .type _mwlRnaAddRdPos,@function
// @verified - d
_mwlRnaAddRdPos:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Lmw_rna90,r3
    mov	r4,r14
    jsr	@r3
    mov	r15,r4
    mov.l	@(56,r14),r2
    mov	#0,r5
    mov.l	@(48,r14),r12
    mov.l	r2,@(4,r15)
    mov.l	@r2,r3
    mov.l	@(32,r3),r1
    jsr	@r1
    mov	r2,r4
    mov.l	.Lmw_rna91,r3
    mov	#32,r1
    mov	r0,r5
    jsr	@r3
    mov.l	@(8,r14),r0
    mov	r0,r4
    mov.l	.Lmw_rna91,r2
    shll2	r4
    mov	r5,r1
    shll	r4
    jsr	@r2
    mov	r4,r0
    mul.l	r4,r0
    sts	macl,r0
    mov	r0,r13
    sub	r12,r13
    cmp/pz	r13
    bt.s	.Lmw_rna92
    mov.l	r0,@(48,r14)
    mov.l	@(40,r14),r2
    add	r2,r13
.Lmw_rna92:
    mov.l	@(52,r14),r11
    sub	r13,r11
    cmp/pz	r11
    bt	.Lmw_rna93
    mov.l	@(44,r14),r13
    mov	#0,r11
    sub	r12,r13
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna93
    mov.l	@(48,r14),r2
    mov	#1,r0
    mov.l	r2,@(44,r14)
    mov.b	r0,@(4,r14)
.Lmw_rna93:
    mov	#72,r0
    mov.l	.Lmw_rna94,r2
    mov.l	r11,@(52,r14)
    mov.l	@(r0,r14),r3
    add	r13,r3
    mov.l	r3,@(r0,r14)
    jsr	@r2
    mov	r15,r4
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlRnaAddRdPos,.-_mwlRnaAddRdPos

    .global _mwlRnaAddWrPos
    .type _mwlRnaAddWrPos,@function
// @verified - d
_mwlRnaAddWrPos:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-28,r15
    mov.l	.Lmw_rna90,r3
    mov	r4,r14
    jsr	@r3
    mov	r15,r4
    mov.l	.Lmw_rna95,r12
    mov	#0,r11
    mov.l	.Lmw_rna96,r10
    bra	.Lmw_rna97
    mov	r11,r13
.Lmw_rna98:
    mov	r14,r2
    mov	r13,r3
    add	#16,r2
    shll2	r3
    add	r2,r3
    mov.l	@r3,r1
    tst	r1,r1
    bf	.Lmw_rna99
    jsr	@r10
    mov.l	r12,@-r15
    add	#4,r15
.Lmw_rna99:
    add	#1,r13
.Lmw_rna97:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r13
    bf	.Lmw_rna98
    mov.l	.Lmw_rna100,r8
    mov	#8,r12
    bra	.Lmw_rna101
    mov	r11,r13
.Lmw_rna102:
    mov	r13,r4
    mov	r14,r3
    shll2	r4
    mov	r15,r7
    add	#24,r3
    mov	r15,r6
    shll	r4
    add	r4,r3
    mov.l	@r3,r2
    mov	r14,r3
    add	#24,r3
    add	r3,r4
    mov.l	r2,@(20,r15)
    mov.l	@(4,r4),r2
    add	#12,r6
    add	#4,r7
    mov.l	r2,@(24,r15)
    mov.l	@(60,r14),r2
    mov.l	@(8,r14),r3
    mul.l	r3,r2
    mov.l	.Lmw_rna91,r3
    sts	macl,r1
    jsr	@r3
    mov	r12,r0
    mov	r15,r4
    mov	r0,r5
    jsr	@r8
    add	#20,r4
    mov	r14,r9
    mov	r13,r10
    add	#16,r9
    mov	r15,r6
    shll2	r10
    add	r10,r9
    mov.l	@r9,r9
    mov	#0,r5
    add	#12,r6
    mov.l	@r9,r3
    mov.l	@(32,r3),r2
    jsr	@r2
    mov	r9,r4
    mov	r14,r9
    add	#16,r9
    add	r10,r9
    mov	r15,r6
    mov.l	@r9,r9
    mov	#1,r5
    add	#4,r6
    mov.l	@r9,r3
    mov.l	@(28,r3),r2
    jsr	@r2
    mov	r9,r4
    add	#1,r13
.Lmw_rna101:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r13
    bf	.Lmw_rna102
    mov.l	@(44,r14),r1
    mov.l	@(60,r14),r3
    mov.l	.Lmw_rna103,r2
    add	r3,r1
    jsr	@r2
    mov.l	@(40,r14),r0
    mov.l	r0,@(44,r14)
    mov	#76,r0
    mov.l	@(52,r14),r2
    mov.l	@(60,r14),r3
    add	r3,r2
    mov.l	r2,@(52,r14)
    mov.l	@(r0,r14),r2
    mov.l	@(60,r14),r3
    add	r3,r2
    mov.l	.Lmw_rna94,r3
    mov.l	r2,@(r0,r14)
    mov.l	r11,@(60,r14)
    jsr	@r3
    mov	r15,r4
    add	#28,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlRnaAddWrPos,.-_mwlRnaAddWrPos

    .global _mwlRnaAddFlshPos
    .type _mwlRnaAddFlshPos,@function
// @verified - d
_mwlRnaAddFlshPos:
    mov	#88,r0
    mov.l	.Lmw_rna103,r2
    sts.l	pr,@-r15
    mov.l	@(r0,r4),r3
    mov	#80,r0
    mov.l	@(r0,r4),r1
    add	r3,r1
    jsr	@r2
    mov.l	@(40,r4),r0
    mov	#80,r1
    add	r4,r1
    mov	#88,r3
    mov.l	r0,@r1
    add	r4,r3
    mov	#84,r0
    mov.l	@r3,r3
    mov.l	@(r0,r4),r2
    mov	#0,r1
    add	r3,r2
    mov.l	r2,@(r0,r4)
    mov	#88,r0
    lds.l	@r15+,pr
    rts
    mov.l	r1,@(r0,r4)
.Lmw_rna90:
    .long	_mwRnaLockCs
.Lmw_rna91:
    .long	__divls
.Lmw_rna94:
    .long	_mwRnaUnlockCs
.Lmw_rna96:
    .long	_mwRnaErrCallFunc
.Lmw_rna95:
    .long	.Lmw_rna_CSG+216
.Lmw_rna100:
    .long	_SJ_SplitChunk
.Lmw_rna103:
    .long	__modls
    .size _mwlRnaAddFlshPos,.-_mwlRnaAddFlshPos

    .global _mwlRnaWaitTransEnd
    .type _mwlRnaWaitTransEnd,@function
// @verified - d
_mwlRnaWaitTransEnd:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lmw_rna104,r14
    mov.l	r4,@r15
    mov	#0,r4
    mov.w	.Lmw_rna105,r11
    mov.w	.Lmw_rna106,r12
    mov.l	r4,@r14
    bra	.Lmw_rna107
    mov	r4,r13
.Lmw_rna108:
    bsr	_mwlRnaIsCopyEnd
    mov.l	@r15,r4
    cmp/eq	#1,r0
    bt	.Lmw_rna109
    mov	r11,r4
.Lmw_rna110:
    dt	r4
    bf	.Lmw_rna110
    mov.l	@r14,r3
    add	#1,r13
    add	#1,r3
    mov.l	r3,@r14
.Lmw_rna107:
    cmp/ge	r12,r13
    bf	.Lmw_rna108
.Lmw_rna109:
    cmp/eq	r12,r13
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlRnaWaitTransEnd,.-_mwlRnaWaitTransEnd

    .global _mwRnaSetTransSw
    .type _mwRnaSetTransSw,@function
// @verified - d
_mwRnaSetTransSw:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    tst	r14,r14
    bf.s	.Lmw_rna111
    mov.l	r5,@(4,r15)
    mov.l	.Lmw_rna112,r3
    mov.l	.Lmw_rna113,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna114
    add	#4,r15
.Lmw_rna111:
    mov.w	.Lmw_rna115,r0
    mov	#1,r1
    mov.l	r1,@(r0,r14)
    mov.b	@(5,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf.s	.Lmw_rna116
    mov	#0,r13
    bsr	_mwlRnaWaitTransEnd
    mov	r14,r4
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna117
    bsr	_mwlRnaAddWrPos
    mov	r14,r4
    bra	.Lmw_rna118
    nop
.Lmw_rna117:
    bsr	_mwlRnaAddFlshPos
    mov	r14,r4
.Lmw_rna118:
    mov	r13,r0
    mov.b	r0,@(5,r14)
.Lmw_rna116:
    mov.l	.Lmw_rna119,r3
    jsr	@r3
    mov	r15,r4
    mov.w	.Lmw_rna115,r0
    mov.l	r13,@(r0,r14)
    mov.l	@(4,r15),r3
    tst	r3,r3
    bf	.Lmw_rna120
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    tst	r0,r0
    bt	.Lmw_rna121
    mov.l	@(44,r14),r3
    mov	#80,r0
    mov.l	r3,@(r0,r14)
    mov	#84,r0
    mov.l	r13,@(r0,r14)
    mov	#88,r0
    mov.l	r13,@(r0,r14)
    mov.b	@(1,r14),r0
    and	#6,r0
    bra	.Lmw_rna121
    mov.b	r0,@(1,r14)
.Lmw_rna105:
    .word	0x1388
.Lmw_rna106:
    .word	0x00c8
.Lmw_rna115:
    .word	0x008c
    .word	0x0000
.Lmw_rna104:
    .long	.Lmw_rna_DSG+16
.Lmw_rna113:
    .long	.Lmw_rna_CSG+176
.Lmw_rna112:
    .long	_mwRnaErrCallFunc
.Lmw_rna119:
    .long	_mwRnaLockCs
.Lmw_rna120:
    mov.l	@(4,r15),r0
    cmp/eq	#1,r0
    bf	.Lmw_rna121
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    cmp/eq	#1,r0
    bt	.Lmw_rna121
    mov	r13,r0
    mov.l	r13,@(44,r14)
    mov.l	r13,@(48,r14)
    mov.l	r13,@(52,r14)
    mov.b	r0,@(6,r14)
    mov	#92,r0
    mov.l	r13,@(r0,r14)
    mov	#72,r0
    mov.l	r13,@(r0,r14)
    mov	#76,r0
    mov.l	r13,@(r0,r14)
    mov	r13,r0
    mov.l	r13,@(60,r14)
    mov.b	r0,@(4,r14)
    mov	#80,r0
    mov.l	@(44,r14),r3
    mov.l	r3,@(r0,r14)
    mov	#84,r0
    mov.l	r13,@(r0,r14)
    mov.b	@(1,r14),r0
    or	#1,r0
    mov.b	r0,@(1,r14)
.Lmw_rna121:
    mov.l	.Lmw_rna122,r3
    jsr	@r3
    mov	r15,r4
.Lmw_rna114:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetTransSw,.-_mwRnaSetTransSw

    .global _mwRnaSetPlaySw
    .type _mwRnaSetPlaySw,@function
// @verified - d
_mwRnaSetPlaySw:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    tst	r14,r14
    bf.s	.Lmw_rna123
    mov.l	r5,@r15
    mov.l	.Lmw_rna124,r3
    mov.l	.Lmw_rna125,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna123:
    mov.l	.Lmw_rna126,r2
    mov	r15,r4
    jsr	@r2
    add	#4,r4
    mov.l	@r15,r3
    tst	r3,r3
    bf	.Lmw_rna127
    bsr	_mwRnaGetPlaySw
    mov	r14,r4
    tst	r0,r0
    bt	.Lmw_rna128
    mov.l	@(56,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(20,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.b	@(1,r14),r0
    and	#5,r0
    bra	.Lmw_rna128
    mov.b	r0,@(1,r14)
.Lmw_rna127:
    mov.l	@r15,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna128
    bsr	_mwRnaGetPlaySw
    mov	r14,r4
    cmp/eq	#1,r0
    bt	.Lmw_rna128
    mov.l	@(56,r14),r2
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(16,r3),r1
    jsr	@r1
    mov	r2,r4
    mov.b	@(1,r14),r0
    or	#2,r0
    mov.b	r0,@(1,r14)
.Lmw_rna128:
    mov.l	.Lmw_rna122,r3
    mov	r15,r4
    jsr	@r3
    add	#4,r4
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetPlaySw,.-_mwRnaSetPlaySw

    .global _mwlRnaStartTrans
    .type _mwlRnaStartTrans,@function
// @verified - d
_mwlRnaStartTrans:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Lmw_rna129,r3
    mov	#32,r1
    mov	r4,r14
    jsr	@r3
    mov.l	@(8,r14),r0
    mov.l	@(52,r14),r3
    mov	r0,r10
    mov.l	@(40,r14),r4
    shll2	r10
    mov.l	.Lmw_rna129,r2
    shll	r10
    sub	r3,r4
    mov	r4,r1
    jsr	@r2
    mov	r10,r0
    mul.l	r10,r0
    mov.l	.Lmw_rna124,r11
    mov	#0,r8
    mov.l	.Lmw_rna130,r12
    sts	macl,r9
    bra	.Lmw_rna131
    mov	r8,r13
.Lmw_rna132:
    mov	r14,r3
    mov	r13,r2
    add	#16,r3
    shll2	r2
    add	r3,r2
    mov.l	@r2,r1
    tst	r1,r1
    bf	.Lmw_rna133
    jsr	@r11
    mov.l	r12,@-r15
    add	#4,r15
.Lmw_rna133:
    mov	r14,r2
    mov	r13,r3
    add	#16,r2
    mov	r13,r7
    shll2	r3
    add	r2,r3
    mov.l	@r3,r1
    shll2	r7
    shll	r7
    mov.l	r1,@r15
    mov.l	@(8,r14),r6
    mov.l	@r1,r3
    mul.l	r6,r9
    mov.l	@(24,r3),r2
    mov	r14,r3
    add	#24,r3
    add	r3,r7
    sts	macl,r6
    cmp/pz	r6
    bt	.Lmw_rna134
    add	#7,r6
.Lmw_rna134:
    shar	r6
    shar	r6
    mov	#1,r5
    shar	r6
    jsr	@r2
    mov.l	@r15,r4
    add	#1,r13
.Lmw_rna131:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r13
    bf	.Lmw_rna132
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna135
    bra	.Lmw_rna136
    mov.l	@(28,r14),r1
.Lmw_rna135:
    mov	r14,r5
    add	#24,r5
    mov	r5,r7
    add	#8,r7
    mov	r5,r6
    mov.l	r6,@(8,r15)
    mov.l	@(4,r6),r6
    mov.l	r7,@(4,r15)
    mov.l	@(4,r7),r7
    cmp/ge	r7,r6
    bt	.Lmw_rna137
    bra	.Lmw_rna136
    mov	r6,r1
.Lmw_rna137:
    mov	r7,r1
.Lmw_rna136:
    mov.l	.Lmw_rna129,r2
    jsr	@r2
    mov.l	@(8,r14),r0
    mov	r0,r4
    shll2	r4
    shll	r4
    cmp/ge	r9,r4
    bf	.Lmw_rna138
    mov	r9,r4
.Lmw_rna138:
    mov.l	@(40,r14),r5
    mov.l	@(44,r14),r3
    sub	r3,r5
    cmp/ge	r5,r4
    bf	.Lmw_rna139
    mov	r5,r4
.Lmw_rna139:
    mov.l	.Lmw_rna129,r2
    mov	r4,r1
    jsr	@r2
    mov	r10,r0
    mul.l	r10,r0
    sts	macl,r10
    cmp/pl	r10
    bt	.Lmw_rna140
    bra	.Lmw_rna141
    mov	r8,r13
.Lmw_rna142:
    mov	r14,r3
    mov	r13,r10
    add	#16,r3
    shll2	r10
    add	r10,r3
    mov.l	@r3,r2
    tst	r2,r2
    bf	.Lmw_rna143
    jsr	@r11
    mov.l	r12,@-r15
    add	#4,r15
.Lmw_rna143:
    mov	r14,r9
    add	#16,r9
    add	r10,r9
    mov	r13,r6
    mov.l	@r9,r9
    shll2	r6
    shll	r6
    mov.l	@r9,r3
    mov	#1,r5
    mov.l	@(28,r3),r2
    mov	r14,r3
    add	#24,r3
    add	r3,r6
    jsr	@r2
    mov	r9,r4
    add	#1,r13
.Lmw_rna141:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r13
    bf	.Lmw_rna142
    bra	.Lmw_rna144
    mov	#0,r0
.Lmw_rna140:
    mov.l	.Lmw_rna145,r4
    mov	r8,r13
    mov.l	.Lmw_rna146,r12
    mov	r4,r11
    mov	r4,r8
    bra	.Lmw_rna147
    add	#4,r11
.Lmw_rna148:
    mov	r13,r3
    mov	r14,r2
    shll2	r3
    add	#24,r2
    shll	r3
    add	r2,r3
    mov.l	@r3,r1
    mov.l	r1,@r15
    jsr	@r12
    mov.l	@(44,r14),r9
    mov	r13,r5
    mov	r9,r6
    mov.l	r0,@r8
    mov.l	r10,@-r15
    mov.l	@(4,r15),r7
    bsr	_mwlRnaStartCopy
    mov	r14,r4
    add	#4,r15
    jsr	@r12
    mov	r0,r9
    add	#1,r13
    mov.l	r0,@r11
.Lmw_rna147:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r13
    bf	.Lmw_rna148
    mov	r9,r0
    mov.l	r9,@(60,r14)
.Lmw_rna144:
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .word	0x0000
.Lmw_rna122:
    .long	_mwRnaUnlockCs
.Lmw_rna125:
    .long	.Lmw_rna_CSG+176
.Lmw_rna124:
    .long	_mwRnaErrCallFunc
.Lmw_rna126:
    .long	_mwRnaLockCs
.Lmw_rna129:
    .long	__divls
.Lmw_rna130:
    .long	.Lmw_rna_CSG+252
.Lmw_rna145:
    .long	.Lmw_rna_BSG+5312
.Lmw_rna146:
    .long	_syTmrGetCount
    .size _mwlRnaStartTrans,.-_mwlRnaStartTrans

    .global _mwlRnaInsrtSlntDat
    .type _mwlRnaInsrtSlntDat,@function
// @verified - d
_mwlRnaInsrtSlntDat:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.l	@(40,r14),r5
    mov.l	@(52,r14),r3
    mov	#84,r0
    mov	r5,r7
    mov.l	@(r0,r14),r2
    sub	r3,r7
    mov.l	@(8,r14),r6
    mov.l	.Lmw_rna149,r3
    mov	#32,r1
    sub	r2,r7
    jsr	@r3
    mov	r6,r0
    mov	r0,r4
    mov.l	.Lmw_rna149,r2
    shll2	r4
    mov	r7,r1
    shll	r4
    jsr	@r2
    mov	r4,r0
    mul.l	r4,r0
    mov	#80,r0
    mov.l	@(r0,r14),r3
    sts	macl,r7
    sub	r3,r5
    cmp/ge	r5,r7
    bt.s	.Lmw_rna150
    mov.l	r5,@r15
    bra	.Lmw_rna151
    mov	r7,r5
.Lmw_rna150:
    mov.l	@r15,r5
.Lmw_rna151:
    mov.l	.Lmw_rna149,r2
    mov.w	.Lmw_rna152,r1
    jsr	@r2
    mov	r6,r0
    mov	r0,r7
    shll2	r7
    shll	r7
    cmp/ge	r7,r5
    bf	.Lmw_rna153
    mov	r7,r5
.Lmw_rna153:
    mov.l	.Lmw_rna149,r3
    mov	r5,r1
    jsr	@r3
    mov	r4,r0
    mul.l	r4,r0
    sts	macl,r12
    cmp/pl	r12
    bt	.Lmw_rna154
    bra	.Lmw_rna155
    mov	#0,r0
.Lmw_rna154:
    mov.l	@(8,r14),r0
    cmp/eq	#4,r0
    bf	.Lmw_rna156
    mov.l	.Lmw_rna157,r4
    bra	.Lmw_rna158
    nop
.Lmw_rna156:
    mov.l	.Lmw_rna159,r4
.Lmw_rna158:
    mov	r4,r11
    mov	#-32,r3
    add	#32,r11
    and	r3,r11
    bra	.Lmw_rna160
    mov	#0,r13
.Lmw_rna161:
    mov	#80,r0
    mov	r13,r5
    mov.l	@(r0,r14),r6
    mov	r11,r7
    mov.l	r12,@-r15
    bsr	_mwlRnaStartCopy
    mov	r14,r4
    add	#4,r15
    add	#1,r13
    mov	r0,r4
.Lmw_rna160:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r13
    bf	.Lmw_rna161
    mov	#88,r0
    mov.l	r4,@(r0,r14)
    mov	r4,r0
.Lmw_rna155:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlRnaInsrtSlntDat,.-_mwlRnaInsrtSlntDat

    .global _mwlRnaExecSvrHndl
    .type _mwlRnaExecSvrHndl,@function
// @verified - d
_mwlRnaExecSvrHndl:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.w	.Lmw_rna162,r0
    mov	r4,r14
    mov.l	@(r0,r14),r0
    cmp/eq	#1,r0
    bf	.Lmw_rna163
    bra	.Lmw_rna164
    nop
.Lmw_rna163:
    mov	#0,r13
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna165
    mov.b	@(5,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna165
    mov.l	.Lmw_rna166,r12
    bsr	_mwlRnaIsCopyEnd
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna167
    bsr	_mwlRnaAddWrPos
    mov	r14,r4
    mov	r13,r0
    mov.b	r0,@(5,r14)
    bra	.Lmw_rna165
    mov.l	r0,@r12
.Lmw_rna152:
    .word	0x0800
.Lmw_rna162:
    .word	0x008c
.Lmw_rna149:
    .long	__divls
.Lmw_rna157:
    .long	.Lmw_rna_BSG+3232
.Lmw_rna159:
    .long	.Lmw_rna_BSG+1152
.Lmw_rna166:
    .long	.Lmw_rna_DSG+20
.Lmw_rna167:
    mov.l	@r12,r2
    add	#1,r2
    mov.l	r2,@r12
.Lmw_rna165:
    mov.b	@(6,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna168
    mov.b	@(5,r14),r0
    tst	r0,r0
    bf	.Lmw_rna168
    mov.l	@(16,r14),r2
    mov	#1,r5
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(36,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	#32,r3
    cmp/ge	r3,r0
    bt	.Lmw_rna168
    mov	#0,r5
    bsr	_mwRnaSetTransSw
    mov	r14,r4
    mov	r13,r0
    mov.b	r0,@(6,r14)
.Lmw_rna168:
    bsr	_mwRnaGetPlaySw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna169
    bsr	_mwlRnaAddRdPos
    mov	r14,r4
.Lmw_rna169:
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna170
    mov.b	@(5,r14),r0
    tst	r0,r0
    bf	.Lmw_rna171
    bsr	_mwlRnaStartTrans
    mov	r14,r4
    cmp/pl	r0
    bt	.Lmw_rna172
    bra	.Lmw_rna171
    nop
.Lmw_rna170:
    bsr	_mwRnaGetPlaySw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna171
    mov	#84,r0
    mov.l	@(40,r14),r2
    mov.l	@(r0,r14),r3
    cmp/ge	r2,r3
    bt	.Lmw_rna171
    mov.b	@(5,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna173
    bsr	_mwlRnaIsCopyEnd
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna173
    bsr	_mwlRnaAddFlshPos
    mov	r14,r4
    mov	r13,r0
    mov.b	r0,@(5,r14)
.Lmw_rna173:
    mov.b	@(5,r14),r0
    tst	r0,r0
    bf	.Lmw_rna171
    bsr	_mwlRnaInsrtSlntDat
    mov	r14,r4
    cmp/pl	r0
    bf	.Lmw_rna171
.Lmw_rna172:
    mov	#1,r0
    mov.b	r0,@(5,r14)
.Lmw_rna171:
    mov.b	@(1,r14),r0
    extu.b	r0,r0
    cmp/eq	#5,r0
    bf	.Lmw_rna174
    mov	#64,r0
    mov.l	@(52,r14),r3
    mov.l	@(r0,r14),r2
    cmp/ge	r2,r3
    bf	.Lmw_rna174
    mov.b	@(7,r14),r0
    tst	r0,r0
    bf	.Lmw_rna174
    mov	#1,r5
    bsr	_mwRnaSetPlaySw
    mov	r14,r4
    mov.l	.Lmw_rna175,r3
    mov	#64,r0
    mov.l	r3,@(r0,r14)
.Lmw_rna174:
    mov.b	@(1,r14),r0
    extu.b	r0,r0
    cmp/eq	#6,r0
    bf	.Lmw_rna164
    mov.l	@(52,r14),r2
    tst	r2,r2
    bf	.Lmw_rna164
    mov	#0,r5
    bsr	_mwRnaSetPlaySw
    mov	r14,r4
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    bra	_mwlRnaClearBuf
    mov.l	@r15+,r14
.Lmw_rna164:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .word	0x0000
.Lmw_rna175:
    .long	0x7fffffff
    .size _mwlRnaExecSvrHndl,.-_mwlRnaExecSvrHndl

    .global _mwRnaExecServer
    .type _mwRnaExecServer,@function
// @verified - d
_mwRnaExecServer:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lmw_rna176,r3
    jsr	@r3
    mov	r15,r4
    mov.w	.Lmw_rna177,r11
    mov.l	.Lmw_rna178,r5
    mov.w	.Lmw_rna179,r12
    add	r5,r11
    mov	r5,r4
    mov	r5,r13
    mov	r5,r14
.Lmw_rna180:
    mov.b	@r14,r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna181
    bsr	_mwlRnaExecSvrHndl
    mov	r13,r4
.Lmw_rna181:
    add	r12,r14
    cmp/hs	r11,r14
    bf.s	.Lmw_rna180
    add	r12,r13
    mov.l	.Lmw_rna182,r2
    jsr	@r2
    mov	r15,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaExecServer,.-_mwRnaExecServer

    .global _mwRnaPause
    .type _mwRnaPause,@function
// @verified - d
_mwRnaPause:
    mov.l	r14,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lmw_rna183
    mov.l	.Lmw_rna184,r3
    mov.l	.Lmw_rna185,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna186
    add	#4,r15
.Lmw_rna183:
    mov.l	.Lmw_rna176,r2
    jsr	@r2
    mov	r15,r4
    mov.b	@(7,r14),r0
    tst	r0,r0
    bf	.Lmw_rna187
    bsr	_mwRnaGetPlaySw
    mov	r14,r4
    shll	r0
    mov	r0,r8
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    or	r0,r8
    mov.w	.Lmw_rna188,r0
    mov.l	r8,@(r0,r14)
    bsr	_mwlRnaAddRdPos
    mov	r14,r4
    mov	#0,r5
    bsr	_mwRnaSetPlaySw
    mov	r14,r4
    mov	#1,r4
    mov	r4,r0
    mov.b	r0,@(7,r14)
    mov.b	@(5,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna189
    mov.w	.Lmw_rna190,r0
    mov.l	.Lmw_rna182,r3
    mov.l	r4,@(r0,r14)
    jsr	@r3
    mov	r15,r4
    bsr	_mwlRnaWaitTransEnd
    mov	r14,r4
    mov.l	.Lmw_rna176,r3
    jsr	@r3
    mov	r15,r4
    mov.w	.Lmw_rna190,r0
    mov	#0,r2
    mov.l	r2,@(r0,r14)
.Lmw_rna189:
    bsr	_mwRnaAdjustBuf
    mov	r14,r4
.Lmw_rna187:
    mov.l	.Lmw_rna182,r2
    jsr	@r2
    mov	r15,r4
.Lmw_rna186:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    rts
    mov.l	@r15+,r14
    .size _mwRnaPause,.-_mwRnaPause

    .global _mwRnaContinue
    .type _mwRnaContinue,@function
// @verified - d
_mwRnaContinue:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lmw_rna191
    mov.l	.Lmw_rna184,r3
    mov.l	.Lmw_rna185,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna179:
    .word	0x0090
.Lmw_rna177:
    .word	0x0480
.Lmw_rna188:
    .word	0x0088
.Lmw_rna190:
    .word	0x008c
.Lmw_rna176:
    .long	_mwRnaLockCs
.Lmw_rna178:
    .long	.Lmw_rna_BSG
.Lmw_rna182:
    .long	_mwRnaUnlockCs
.Lmw_rna185:
    .long	.Lmw_rna_CSG+176
.Lmw_rna184:
    .long	_mwRnaErrCallFunc
.Lmw_rna191:
    mov.l	.Lmw_rna192,r2
    jsr	@r2
    mov	r15,r4
    mov.b	@(7,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna193
    mov.w	.Lmw_rna194,r0
    mov.l	@(r0,r14),r4
    tst	r4,r4
    bt	.Lmw_rna195
    mov	r4,r0
    cmp/eq	#1,r0
    bt	.Lmw_rna195
    mov	#1,r5
    bsr	_mwRnaSetPlaySw
    mov	r14,r4
.Lmw_rna195:
    mov	#0,r0
    mov.b	r0,@(7,r14)
.Lmw_rna193:
    mov.l	.Lmw_rna196,r3
    jsr	@r3
    mov	r15,r4
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaContinue,.-_mwRnaContinue

    .global _mwRnaIsPause
    .type _mwRnaIsPause,@function
// @verified - d
_mwRnaIsPause:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna197
    mov.l	.Lmw_rna198,r3
    mov.l	.Lmw_rna199,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#0,r0
.Lmw_rna197:
    mov.b	@(7,r4),r0
    extu.b	r0,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaIsPause,.-_mwRnaIsPause

    .global _mwRnaAdjustBuf
    .type _mwRnaAdjustBuf,@function
// @verified - d
_mwRnaAdjustBuf:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lmw_rna200
    mov.l	.Lmw_rna198,r3
    mov.l	.Lmw_rna199,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#12,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna200:
    mov.l	.Lmw_rna192,r2
    mov	r15,r4
    jsr	@r2
    add	#4,r4
    mov.b	@(5,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf	.Lmw_rna201
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna202
    bsr	_mwlRnaAddWrPos
    mov	r14,r4
    bra	.Lmw_rna203
    nop
.Lmw_rna202:
    bsr	_mwlRnaAddFlshPos
    mov	r14,r4
.Lmw_rna203:
    mov	#0,r0
    mov.b	r0,@(5,r14)
.Lmw_rna201:
    mov.l	@(48,r14),r3
    tst	r3,r3
    bt	.Lmw_rna204
    mov.l	@(52,r14),r2
    cmp/pl	r2
    bf	.Lmw_rna204
    mov.l	@(56,r14),r2
    mov	#88,r0
    mov.l	@(48,r14),r5
    mov	r15,r6
    mov.l	r2,@(8,r15)
    mov.l	@r2,r3
    mov.l	@(r0,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	r0,r4
    mov.w	.Lmw_rna194,r0
    mov.l	@(r0,r14),r0
    cmp/eq	#2,r0
    bf	.Lmw_rna205
    mov	#80,r0
    mov.l	@(40,r14),r5
    mov.l	@(r0,r14),r1
    mov.l	@r15,r3
    mov.l	.Lmw_rna206,r2
    add	r5,r1
    sub	r3,r1
    jsr	@r2
    mov	r5,r0
    mov	#80,r1
    add	r14,r1
    mov.l	r0,@r1
.Lmw_rna205:
    mov.l	@(44,r14),r1
    mov.l	@(40,r14),r5
    mov.l	@r15,r3
    mov.l	.Lmw_rna206,r2
    add	r5,r1
    sub	r3,r1
    jsr	@r2
    mov	r5,r0
    mov.l	r0,@(44,r14)
    mov.l	@(48,r14),r3
    mov.l	@r15,r2
    add	r4,r3
    sub	r2,r3
    mov.l	r3,@(48,r14)
    mov.l	@(52,r14),r2
    sub	r4,r2
    mov.l	r2,@(52,r14)
.Lmw_rna204:
    mov.l	.Lmw_rna196,r3
    mov	r15,r4
    jsr	@r3
    add	#4,r4
    add	#12,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna194:
    .word	0x0088
    .word	0x0000
.Lmw_rna192:
    .long	_mwRnaLockCs
.Lmw_rna196:
    .long	_mwRnaUnlockCs
.Lmw_rna199:
    .long	.Lmw_rna_CSG+176
.Lmw_rna198:
    .long	_mwRnaErrCallFunc
.Lmw_rna206:
    .long	__modls
    .size _mwRnaAdjustBuf,.-_mwRnaAdjustBuf

    .global _mwRnaDiscardData
    .type _mwRnaDiscardData,@function
// @verified - d
_mwRnaDiscardData:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-48,r15
    mov	r4,r14
    tst	r14,r14
    bf.s	.Lmw_rna207
    mov.l	r5,@r15
    mov.l	.Lmw_rna208,r2
    bra	.Lmw_rna209
    nop
.Lmw_rna207:
    bsr	_mwRnaGetPlaySw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna210
    mov.l	.Lmw_rna211,r2
.Lmw_rna209:
    mov.l	.Lmw_rna212,r3
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna213
    add	#4,r15
.Lmw_rna210:
    mov.l	@r15,r3
    cmp/pl	r3
    bt	.Lmw_rna214
.Lmw_rna213:
    bra	.Lmw_rna215
    mov	#0,r0
.Lmw_rna214:
    mov.w	.Lmw_rna216,r0
    mov	#1,r3
    mov.l	r3,@(r0,r14)
    mov.b	@(5,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf.s	.Lmw_rna217
    mov	#0,r11
    bsr	_mwlRnaWaitTransEnd
    mov	r14,r4
    bsr	_mwRnaGetTransSw
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lmw_rna218
    bsr	_mwlRnaAddWrPos
    mov	r14,r4
    bra	.Lmw_rna219
    nop
.Lmw_rna218:
    bsr	_mwlRnaAddFlshPos
    mov	r14,r4
.Lmw_rna219:
    mov	r11,r0
    mov.b	r0,@(5,r14)
.Lmw_rna217:
    mov.l	.Lmw_rna220,r3
    mov	r15,r4
    jsr	@r3
    add	#4,r4
    mov.w	.Lmw_rna216,r0
    mov	#32,r1
    mov.l	.Lmw_rna221,r3
    mov.l	r11,@(r0,r14)
    jsr	@r3
    mov.l	@(8,r14),r0
    mov	r0,r4
    mov.l	@r15,r1
    mov.l	.Lmw_rna221,r2
    shll2	r4
    shll	r4
    jsr	@r2
    mov	r4,r0
    mul.l	r4,r0
    mov.l	@(52,r14),r3
    sts	macl,r4
    cmp/gt	r3,r4
    bf	.Lmw_rna222
    mov.l	@(52,r14),r1
    mov.l	@(8,r14),r12
    sub	r1,r4
    mul.l	r12,r4
    sts	macl,r12
    cmp/pz	r12
    bt	.Lmw_rna223
    add	#7,r12
.Lmw_rna223:
    mov.l	@(16,r14),r2
    shar	r12
    shar	r12
    mov	r15,r13
    add	#32,r13
    mov.l	r2,@r15
    mov.l	@r2,r3
    shar	r12
    mov	r12,r6
    mov	#1,r5
    mov.l	@(24,r3),r1
    mov	r13,r7
    jsr	@r1
    mov	r2,r4
    mov.l	@(20,r14),r3
    mov	r13,r7
    mov	r12,r6
    mov	#1,r5
    mov.l	r3,@r15
    add	#8,r7
    mov.l	@r3,r2
    mov.l	@(24,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/eq	#1,r0
    bf.s	.Lmw_rna224
    mov	r13,r4
    bra	.Lmw_rna225
    mov.l	@(4,r4),r10
.Lmw_rna224:
    mov	r13,r5
    add	#8,r5
    mov.l	r4,@(12,r15)
    mov.l	@(4,r4),r6
    mov.l	r5,@(8,r15)
    mov.l	@(4,r5),r5
    cmp/ge	r5,r6
    bt	.Lmw_rna226
    bra	.Lmw_rna225
    mov	r6,r10
.Lmw_rna226:
    mov	r5,r10
.Lmw_rna225:
    bra	.Lmw_rna227
    mov	r11,r12
.Lmw_rna216:
    .word	0x008c
.Lmw_rna208:
    .long	.Lmw_rna_CSG+176
.Lmw_rna211:
    .long	.Lmw_rna_CSG+288
.Lmw_rna212:
    .long	_mwRnaErrCallFunc
.Lmw_rna220:
    .long	_mwRnaLockCs
.Lmw_rna221:
    .long	__divls
.Lmw_rna228:
    mov	r12,r4
    shll2	r4
    mov	r15,r6
    mov	r15,r7
    mov.l	.Lmw_rna229,r3
    shll	r4
    add	#16,r7
    mov	r10,r5
    add	#24,r6
    jsr	@r3
    add	r13,r4
    mov	r14,r8
    mov	r12,r9
    add	#16,r8
    mov	r15,r6
    shll2	r9
    add	r9,r8
    mov.l	@r8,r8
    mov	#0,r5
    add	#24,r6
    mov.l	@r8,r3
    mov.l	@(32,r3),r2
    jsr	@r2
    mov	r8,r4
    mov	r14,r8
    add	#16,r8
    add	r9,r8
    mov	r15,r6
    mov.l	@r8,r8
    mov	#1,r5
    add	#16,r6
    mov.l	@r8,r3
    mov.l	@(28,r3),r2
    jsr	@r2
    mov	r8,r4
    add	#1,r12
.Lmw_rna227:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r12
    bf	.Lmw_rna228
    mov.l	.Lmw_rna230,r2
    mov	r10,r1
    mov.l	r11,@(44,r14)
    mov.l	r11,@(52,r14)
    jsr	@r2
    mov.l	@(8,r14),r0
    mov	r0,r13
    mov.l	@(40,r14),r3
    shll2	r13
    shll	r13
    bra	.Lmw_rna231
    add	r3,r13
.Lmw_rna222:
    mov.l	@(48,r14),r1
    mov.l	.Lmw_rna232,r3
    add	r4,r1
    jsr	@r3
    mov.l	@(40,r14),r0
    mov.l	@(56,r14),r13
    mov	r0,r5
    mov	#92,r0
    mov.l	r13,@r15
    mov.l	@r13,r13
    mov.l	@(r0,r13),r13
    jsr	@r13
    mov.l	@r15,r4
    mov.l	@(52,r14),r3
    mov	r0,r13
    mov.l	.Lmw_rna232,r2
    sub	r13,r3
    mov	r3,r1
    mov.l	r3,@(52,r14)
    jsr	@r2
    mov.l	@(40,r14),r0
    mov.l	r0,@(44,r14)
.Lmw_rna231:
    mov.l	.Lmw_rna233,r3
    mov	r15,r4
    mov.l	r11,@(48,r14)
    jsr	@r3
    add	#4,r4
    mov	r13,r0
.Lmw_rna215:
    add	#48,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaDiscardData,.-_mwRnaDiscardData

    .global _mwRnaGetTime
    .type _mwRnaGetTime,@function
// @verified - d
_mwRnaGetTime:
    mov.l	r14,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    tst	r14,r14
    mov.l	r5,@(4,r15)
    bf.s	.Lmw_rna234
    mov.l	r6,@r15
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna237
    add	#4,r15
.Lmw_rna234:
    bsr	_mwlRnaAddRdPos
    mov	r14,r4
    mov	#76,r0
    mov.l	@(52,r14),r2
    mov.l	@(r0,r14),r1
    mov.l	@(4,r15),r3
    sub	r2,r1
    mov.l	r1,@r3
    mov.l	@r15,r8
    bsr	_mwRnaGetSfreq
    mov	r14,r4
    mov.l	r0,@r8
.Lmw_rna237:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    rts
    mov.l	@r15+,r14
    .size _mwRnaGetTime,.-_mwRnaGetTime

    .global _mwRnaGetStat
    .type _mwRnaGetStat,@function
// @verified - d
_mwRnaGetStat:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna238
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna238:
    mov.b	@(1,r4),r0
    extu.b	r0,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetStat,.-_mwRnaGetStat

    .global _mwRnaGetTransSw
    .type _mwRnaGetTransSw,@function
// @verified - d
_mwRnaGetTransSw:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna239
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna239:
    mov.b	@(1,r4),r0
    mov	#1,r4
    extu.b	r0,r0
    and	r0,r4
    mov	r4,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetTransSw,.-_mwRnaGetTransSw

    .global _mwRnaGetPlaySw
    .type _mwRnaGetPlaySw,@function
// @verified - d
_mwRnaGetPlaySw:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna240
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna240:
    mov.b	@(1,r4),r0
    mov	#2,r4
    extu.b	r0,r0
    and	r0,r4
    shar	r4
    mov	r4,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetPlaySw,.-_mwRnaGetPlaySw

    .global _mwRnaGetAutoSw
    .type _mwRnaGetAutoSw,@function
// @verified - d
_mwRnaGetAutoSw:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna241
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna241:
    mov.b	@(1,r4),r0
    mov	#4,r4
    extu.b	r0,r0
    and	r0,r4
    shar	r4
    shar	r4
    mov	r4,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetAutoSw,.-_mwRnaGetAutoSw

    .global _mwRnaGetNumData
    .type _mwRnaGetNumData,@function
// @verified - d
_mwRnaGetNumData:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna242
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna242:
    mov.l	@(52,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetNumData,.-_mwRnaGetNumData

    .global _mwRnaGetNumRoom
    .type _mwRnaGetNumRoom,@function
// @verified - d
_mwRnaGetNumRoom:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna243
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna243:
    mov.l	@(40,r4),r0
    mov.l	@(52,r4),r3
    sub	r3,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetNumRoom,.-_mwRnaGetNumRoom

    .global _mwRnaSetNumChan
    .type _mwRnaSetNumChan,@function
// @verified - d
_mwRnaSetNumChan:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    tst	r14,r14
    bf.s	.Lmw_rna244
    mov	r5,r13
    mov.l	.Lmw_rna236,r2
    bra	.Lmw_rna245
    nop
.Lmw_rna244:
    mov.b	@(2,r14),r0
    extu.b	r0,r0
    cmp/gt	r0,r13
    bf	.Lmw_rna246
    mov.l	.Lmw_rna247,r2
.Lmw_rna245:
    mov.l	.Lmw_rna235,r3
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna248
    add	#4,r15
.Lmw_rna246:
    mov	r13,r0
    exts.b	r13,r5
    mov.b	r0,@(3,r14)
    mov.l	@(56,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(28,r2),r1
    jsr	@r1
    mov	r3,r4
    mov	r13,r0
    cmp/eq	#1,r0
    bf.s	.Lmw_rna249
    mov	#0,r4
    mov	r14,r2
    add	#100,r2
    mov	#104,r0
    mov.l	r4,@r2
    bra	.Lmw_rna250
    mov.l	r4,@(r0,r14)
.Lmw_rna249:
    mov	r14,r2
    mov	#-15,r3
    add	#100,r2
    mov.l	r3,@r2
    mov	#104,r0
    mov	#15,r2
    mov.l	r2,@(r0,r14)
.Lmw_rna250:
    bra	.Lmw_rna251
    mov	r4,r13
.Lmw_rna252:
    mov	r14,r3
    mov	r13,r6
    add	#100,r3
    mov	r13,r5
    shll2	r6
    add	r3,r6
    mov.l	@r6,r6
    bsr	_mwRnaSetOutPan
    mov	r14,r4
    add	#1,r13
.Lmw_rna251:
    mov.b	@(3,r14),r0
    extu.b	r0,r0
    cmp/ge	r0,r13
    bf	.Lmw_rna252
.Lmw_rna248:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetNumChan,.-_mwRnaSetNumChan

    .global _mwRnaSetStartSmpl
    .type _mwRnaSetStartSmpl,@function
// @verified - d
_mwRnaSetStartSmpl:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna253
    mov.l	.Lmw_rna235,r3
    mov.l	.Lmw_rna236,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    nop
.Lmw_rna253:
    mov	#68,r0
    mov.l	r5,@(r0,r4)
    lds.l	@r15+,pr
    rts
    nop
.Lmw_rna229:
    .long	_SJ_SplitChunk
.Lmw_rna230:
    .long	__divls
.Lmw_rna232:
    .long	__modls
.Lmw_rna233:
    .long	_mwRnaUnlockCs
.Lmw_rna236:
    .long	.Lmw_rna_CSG+176
.Lmw_rna235:
    .long	_mwRnaErrCallFunc
.Lmw_rna247:
    .long	.Lmw_rna_CSG+332
    .size _mwRnaSetStartSmpl,.-_mwRnaSetStartSmpl

    .global _mwRnaSetBitPerSmpl
    .type _mwRnaSetBitPerSmpl,@function
// @verified - d
_mwRnaSetBitPerSmpl:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    tst	r14,r14
    bf.s	.Lmw_rna254
    mov	r5,r13
    mov.l	.Lmw_rna255,r3
    mov.l	.Lmw_rna256,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna257
    add	#4,r15
.Lmw_rna254:
    mov.l	@(40,r14),r2
    mov.l	@(8,r14),r3
    mul.l	r3,r2
    sts	macl,r4
    cmp/pz	r4
    bt	.Lmw_rna258
    add	#7,r4
.Lmw_rna258:
    shar	r4
    mov.l	.Lmw_rna259,r2
    shar	r4
    shar	r4
    mov	r4,r1
    jsr	@r2
    mov	r13,r0
    shll2	r0
    mov	r13,r5
    shll	r0
    mov.l	r0,@(40,r14)
    mov.l	@(56,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(44,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	r13,@(8,r14)
.Lmw_rna257:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetBitPerSmpl,.-_mwRnaSetBitPerSmpl

    .global _mwRnaSetSfreq
    .type _mwRnaSetSfreq,@function
// @verified - d
_mwRnaSetSfreq:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    tst	r14,r14
    bf.s	.Lmw_rna260
    mov.l	r5,@r15
    mov.l	.Lmw_rna255,r3
    mov.l	.Lmw_rna256,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna260:
    mov.l	@(56,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@r1,r3
    mov.l	@r15,r5
    mov.l	@(36,r3),r2
    jsr	@r2
    mov	r1,r4
    mov.l	@r15,r3
    mov.l	r3,@(12,r14)
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetSfreq,.-_mwRnaSetSfreq

    .global _mwRnaSetOutVol
    .type _mwRnaSetOutVol,@function
// @verified - d
_mwRnaSetOutVol:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r13
    tst	r13,r13
    bf	.Lmw_rna261
    mov.l	.Lmw_rna255,r3
    mov.l	.Lmw_rna256,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna262
    add	#4,r15
.Lmw_rna261:
    cmp/pz	r5
    bf	.Lmw_rna263
    bra	.Lmw_rna264
    mov	#0,r14
.Lmw_rna263:
    mov.w	.Lmw_rna265,r4
    cmp/gt	r4,r5
    bt	.Lmw_rna266
    bra	.Lmw_rna264
    mov	r4,r14
.Lmw_rna266:
    mov	r5,r14
.Lmw_rna264:
    mov.l	@(56,r13),r2
    mov	r14,r5
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(52,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	#96,r0
    mov.l	r14,@(r0,r13)
.Lmw_rna262:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetOutVol,.-_mwRnaSetOutVol

    .global _mwRnaSetOutPan
    .type _mwRnaSetOutPan,@function
// @verified - d
_mwRnaSetOutPan:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r13
    tst	r13,r13
    bf.s	.Lmw_rna267
    mov	r5,r12
    mov.l	.Lmw_rna255,r3
    mov.l	.Lmw_rna256,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna268
    add	#4,r15
.Lmw_rna265:
    .word	0xfc19
.Lmw_rna256:
    .long	.Lmw_rna_CSG+176
.Lmw_rna255:
    .long	_mwRnaErrCallFunc
.Lmw_rna259:
    .long	__divls
.Lmw_rna267:
    cmp/pz	r12
    bf	.Lmw_rna268
    mov.b	@(3,r13),r0
    extu.b	r0,r0
    cmp/ge	r0,r12
    bt	.Lmw_rna268
    mov	#-15,r4
    cmp/ge	r4,r6
    bf	.Lmw_rna269
    mov	#15,r4
    cmp/gt	r4,r6
    bf	.Lmw_rna270
.Lmw_rna269:
    bra	.Lmw_rna271
    mov	r4,r14
.Lmw_rna270:
    mov	r6,r14
.Lmw_rna271:
    mov.l	@(56,r13),r2
    mov	r12,r5
    mov	r14,r6
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(60,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	r13,r3
    add	#100,r3
    shll2	r12
    add	r3,r12
    mov.l	r14,@r12
.Lmw_rna268:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetOutPan,.-_mwRnaSetOutPan

    .global _mwRnaSetFx
    .type _mwRnaSetFx,@function
// @verified - d
_mwRnaSetFx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r13
    tst	r13,r13
    bf.s	.Lmw_rna272
    mov	r5,r12
    mov.l	.Lmw_rna273,r2
    bra	.Lmw_rna274
    mov.l	r2,@-r15
.Lmw_rna272:
    cmp/pz	r12
    bf	.Lmw_rna275
    mov	#16,r3
    cmp/gt	r3,r12
    bf	.Lmw_rna276
.Lmw_rna275:
    mov.l	.Lmw_rna277,r1
    mov.l	r1,@-r15
.Lmw_rna274:
    mov.l	.Lmw_rna278,r3
    jsr	@r3
    nop
    bra	.Lmw_rna279
    add	#4,r15
.Lmw_rna276:
    mov	#-45,r4
    cmp/ge	r4,r6
    bt	.Lmw_rna280
    bra	.Lmw_rna281
    mov	r4,r14
.Lmw_rna280:
    cmp/pl	r6
    bf	.Lmw_rna282
    bra	.Lmw_rna281
    mov	#0,r14
.Lmw_rna282:
    mov	r6,r14
.Lmw_rna281:
    mov.l	@(56,r13),r2
    mov	#68,r0
    mov	r12,r6
    mov	#0,r5
    mov.l	r2,@r15
    mov	r14,r7
    mov.l	@r2,r3
    mov.l	@(r0,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	#108,r0
    mov.l	r12,@(r0,r13)
    mov	#112,r0
    mov.l	r14,@(r0,r13)
.Lmw_rna279:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetFx,.-_mwRnaSetFx

    .global _mwRnaSetPitch
    .type _mwRnaSetPitch,@function
// @verified - d
_mwRnaSetPitch:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-20,r15
    mov	r4,r14
    tst	r14,r14
    mov.l	r5,@(12,r15)
    bf.s	.Lmw_rna283
    mov.l	r6,@(16,r15)
    mov.l	.Lmw_rna278,r3
    mov.l	.Lmw_rna273,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#20,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna283:
    mov.l	@(56,r14),r1
    mov	#68,r0
    mov	#1,r5
    mov.l	r1,@(8,r15)
    mov.l	@r1,r3
    mov.l	@(16,r15),r7
    mov.l	@(12,r15),r6
    mov.l	@(r0,r3),r2
    jsr	@r2
    mov	r1,r4
    mov.l	@(56,r14),r3
    mov	#72,r0
    mov	r15,r7
    mov	r15,r6
    mov	#1,r5
    mov.l	r3,@(8,r15)
    mov.l	@r3,r2
    add	#4,r7
    mov.l	@(r0,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	@r15,r3
    mov	#116,r0
    mov.l	r3,@(r0,r14)
    mov	#120,r0
    mov.l	@(4,r15),r2
    mov.l	r2,@(r0,r14)
    add	#20,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetPitch,.-_mwRnaSetPitch

    .global _mwRnaSetDrctLvl
    .type _mwRnaSetDrctLvl,@function
// @verified - d
_mwRnaSetDrctLvl:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r13
    tst	r13,r13
    bf	.Lmw_rna284
    mov.l	.Lmw_rna278,r3
    mov.l	.Lmw_rna273,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna285
    add	#4,r15
.Lmw_rna284:
    mov	#-45,r4
    cmp/ge	r4,r5
    bt	.Lmw_rna286
    bra	.Lmw_rna287
    mov	r4,r14
.Lmw_rna286:
    cmp/pl	r5
    bf	.Lmw_rna288
    bra	.Lmw_rna287
    mov	#0,r14
.Lmw_rna273:
    .long	.Lmw_rna_CSG+176
.Lmw_rna277:
    .long	.Lmw_rna_CSG+384
.Lmw_rna278:
    .long	_mwRnaErrCallFunc
.Lmw_rna288:
    mov	r5,r14
.Lmw_rna287:
    mov.l	@(56,r13),r2
    mov	#68,r0
    mov	r14,r6
    mov	#2,r5
    mov.l	r2,@r15
    mov	#0,r7
    mov.l	@r2,r3
    mov.l	@(r0,r3),r1
    jsr	@r1
    mov	r2,r4
    mov.w	.Lmw_rna289,r0
    mov.l	r14,@(r0,r13)
.Lmw_rna285:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetDrctLvl,.-_mwRnaSetDrctLvl

    .global _mwRnaGetBitPerSmpl
    .type _mwRnaGetBitPerSmpl,@function
// @verified - d
_mwRnaGetBitPerSmpl:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna290
    mov.l	.Lmw_rna291,r3
    mov.l	.Lmw_rna292,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna290:
    mov.l	@(8,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetBitPerSmpl,.-_mwRnaGetBitPerSmpl

    .global _mwRnaGetSfreq
    .type _mwRnaGetSfreq,@function
// @verified - d
_mwRnaGetSfreq:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna293
    mov.l	.Lmw_rna291,r3
    mov.l	.Lmw_rna292,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna293:
    mov.l	@(12,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetSfreq,.-_mwRnaGetSfreq

    .global _mwRnaGetOutVol
    .type _mwRnaGetOutVol,@function
// @verified - d
_mwRnaGetOutVol:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna294
    mov.l	.Lmw_rna291,r3
    mov.l	.Lmw_rna292,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna294:
    mov	#96,r0
    mov.l	@(r0,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetOutVol,.-_mwRnaGetOutVol

    .global _mwRnaGetOutPan
    .type _mwRnaGetOutPan,@function
// @verified - d
_mwRnaGetOutPan:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna295
    mov.l	.Lmw_rna291,r3
    mov.l	.Lmw_rna292,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna295:
    mov	r4,r3
    mov	r5,r0
    add	#100,r3
    shll2	r0
    mov.l	@(r0,r3),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetOutPan,.-_mwRnaGetOutPan

    .global _mwRnaGetFx
    .type _mwRnaGetFx,@function
// @verified - d
_mwRnaGetFx:
    sts.l	pr,@-r15
    add	#-8,r15
    tst	r4,r4
    mov.l	r5,@(4,r15)
    bf.s	.Lmw_rna296
    mov.l	r6,@r15
    mov.l	.Lmw_rna291,r3
    mov.l	.Lmw_rna292,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    mov.l	@(4,r15),r2
    mov	#-1,r4
    mov.l	r4,@r2
    mov.l	@r15,r3
    mov.l	r4,@r3
    add	#8,r15
    lds.l	@r15+,pr
    rts
    nop
.Lmw_rna296:
    mov	#108,r0
    mov.l	@(4,r15),r3
    mov.l	@(r0,r4),r2
    mov	#112,r0
    mov.l	r2,@r3
    mov.l	@(r0,r4),r2
    mov.l	@r15,r3
    mov.l	r2,@r3
    add	#8,r15
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetFx,.-_mwRnaGetFx

    .global _mwRnaGetPitch
    .type _mwRnaGetPitch,@function
// @verified - d
_mwRnaGetPitch:
    sts.l	pr,@-r15
    add	#-8,r15
    tst	r4,r4
    mov.l	r5,@(4,r15)
    bf.s	.Lmw_rna297
    mov.l	r6,@r15
    mov.l	.Lmw_rna291,r3
    mov.l	.Lmw_rna292,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    mov.l	@(4,r15),r2
    mov	#-1,r4
    mov.l	r4,@r2
    mov.l	@r15,r3
    mov.l	r4,@r3
    add	#8,r15
    lds.l	@r15+,pr
    rts
    nop
.Lmw_rna297:
    mov	#116,r0
    mov.l	@(4,r15),r3
    mov.l	@(r0,r4),r2
    mov	#120,r0
    mov.l	r2,@r3
    mov.l	@(r0,r4),r2
    mov.l	@r15,r3
    mov.l	r2,@r3
    add	#8,r15
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetPitch,.-_mwRnaGetPitch

    .global _mwRnaGetDrctLvl
    .type _mwRnaGetDrctLvl,@function
// @verified - d
_mwRnaGetDrctLvl:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna298
    mov.l	.Lmw_rna291,r3
    mov.l	.Lmw_rna292,r1
    jsr	@r3
    mov.l	r1,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lmw_rna289:
    .word	0x0084
    .word	0x0000
.Lmw_rna292:
    .long	.Lmw_rna_CSG+176
.Lmw_rna291:
    .long	_mwRnaErrCallFunc
.Lmw_rna298:
    mov.w	.Lmw_rna299,r0
    mov.l	@(r0,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetDrctLvl,.-_mwRnaGetDrctLvl

    .global _mwRnaEntryErrFunc
    .type _mwRnaEntryErrFunc,@function
// @verified - d
_mwRnaEntryErrFunc:
    mov.l	.Lmw_rna300,r3
    jmp	@r3
    nop
    .size _mwRnaEntryErrFunc,.-_mwRnaEntryErrFunc

    .global _mwRnaIsOvrflw
    .type _mwRnaIsOvrflw,@function
// @verified - d
_mwRnaIsOvrflw:
    mov.b	@(4,r4),r0
    rts
    extu.b	r0,r0
    .size _mwRnaIsOvrflw,.-_mwRnaIsOvrflw

    .global _mwRnaClearOvrflwFlg
    .type _mwRnaClearOvrflwFlg,@function
// @verified - d
_mwRnaClearOvrflwFlg:
    mov	#0,r0
    rts
    mov.b	r0,@(4,r4)
    .size _mwRnaClearOvrflwFlg,.-_mwRnaClearOvrflwFlg

    .global _mwRnaSetFilter
    .type _mwRnaSetFilter,@function
// @verified - d
_mwRnaSetFilter:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r4,r14
    tst	r14,r14
    mov.l	r5,@(4,r15)
    bf.s	.Lmw_rna301
    mov.l	r6,@r15
    mov.l	.Lmw_rna302,r3
    mov.l	.Lmw_rna303,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    add	#12,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_rna301:
    mov.l	@(4,r15),r1
    mov	#124,r0
    mov	#3,r5
    mov.l	r1,@(r0,r14)
    mov.w	.Lmw_rna304,r0
    mov.l	@r15,r3
    mov.l	r3,@(r0,r14)
    mov	#68,r0
    mov.l	@(56,r14),r2
    mov	r2,r4
    mov.l	r2,@(8,r15)
    mov.l	@r2,r3
    mov.l	@r15,r7
    mov.l	@(4,r15),r6
    mov.l	@(r0,r3),r1
    add	#12,r15
    lds.l	@r15+,pr
    jmp	@r1
    mov.l	@r15+,r14
    add	#12,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwRnaSetFilter,.-_mwRnaSetFilter

    .global _mwRnaGetFilter
    .type _mwRnaGetFilter,@function
// @verified - d
_mwRnaGetFilter:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lmw_rna305
    mov.l	.Lmw_rna302,r3
    mov.l	.Lmw_rna303,r2
    jsr	@r3
    mov.l	r2,@-r15
    add	#4,r15
    lds.l	@r15+,pr
    rts
    nop
.Lmw_rna305:
    mov	#124,r0
    mov.l	@(r0,r4),r1
    add	#4,r0
    mov.l	r1,@r5
    mov.l	@(r0,r4),r3
    mov.l	r3,@r6
    lds.l	@r15+,pr
    rts
    nop
    .size _mwRnaGetFilter,.-_mwRnaGetFilter

    .global _mwRnaSetStmHdInfo
    .type _mwRnaSetStmHdInfo,@function
// @verified - d
_mwRnaSetStmHdInfo:
    mov.l	r14,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-52,r15
    mov	r4,r14
    tst	r14,r14
    mov.l	r5,@(28,r15)
    bf.s	.Lmw_rna306
    mov.l	r6,@r15
    mov.l	.Lmw_rna302,r3
    mov.l	.Lmw_rna303,r2
    jsr	@r3
    mov.l	r2,@-r15
    bra	.Lmw_rna307
    add	#4,r15
.Lmw_rna299:
    .word	0x0084
.Lmw_rna304:
    .word	0x0080
    .word	0x0000
.Lmw_rna300:
    .long	_mwRnaErrEntryFunc
.Lmw_rna303:
    .long	.Lmw_rna_CSG+176
.Lmw_rna302:
    .long	_mwRnaErrCallFunc
.Lmw_rna306:
    mov.l	@(56,r14),r1
    mov	#68,r0
    mov	#4,r5
    mov.l	r1,@(4,r15)
    mov	#0,r7
    mov.l	@r1,r3
    mov.l	@(28,r15),r6
    mov.l	@(r0,r3),r2
    jsr	@r2
    mov	r1,r4
    mov.l	@(56,r14),r3
    mov	#72,r0
    mov	r15,r7
    mov	#4,r5
    mov.l	r3,@(4,r15)
    add	#36,r7
    mov.l	@r3,r2
    mov.l	@r15,r6
    mov.l	@(r0,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	@r15,r3
    mov.l	@r3,r2
    cmp/pl	r2
    bf	.Lmw_rna307
    mov.l	@(56,r14),r1
    mov.l	r1,@r15
    mov.l	@r1,r3
    mov.l	@(48,r3),r2
    jsr	@r2
    mov	r1,r4
    mov.l	r0,@(4,r15)
    mov.l	@(56,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(40,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	r0,@(40,r15)
    mov.l	@(56,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(56,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	r0,@r15
    mov	#64,r0
    mov	r15,r3
    add	#44,r3
    mov	#0,r5
    mov.l	r3,@(28,r15)
    mov.l	@(56,r14),r2
    mov	r3,r8
    mov.l	r2,@(32,r15)
    mov.l	@r2,r1
    mov.l	@(r0,r1),r0
    jsr	@r0
    mov	r2,r4
    mov.l	r0,@r8
    mov	#64,r0
    mov	r15,r3
    add	#48,r3
    mov	#1,r5
    mov.l	r3,@(32,r15)
    mov.l	@(56,r14),r2
    mov	r3,r8
    mov.l	r2,@(8,r15)
    mov.l	@r2,r1
    mov.l	@(r0,r1),r0
    jsr	@r0
    mov	r2,r4
    mov.l	r0,@r8
    mov	#72,r0
    mov.l	@(56,r14),r3
    mov	r15,r7
    mov	r15,r6
    add	#20,r6
    mov	#0,r5
    mov.l	r3,@(8,r15)
    mov.l	@r3,r2
    add	#24,r7
    mov.l	@(r0,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	@(56,r14),r3
    mov	#72,r0
    mov	r15,r7
    mov	r15,r6
    add	#12,r6
    mov.l	r3,@(8,r15)
    mov.l	@r3,r2
    mov	#3,r5
    add	#16,r7
    mov.l	@(r0,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	@(4,r15),r5
    bsr	_mwRnaSetBitPerSmpl
    mov	r14,r4
    mov.l	@(40,r15),r5
    bsr	_mwRnaSetSfreq
    mov	r14,r4
    mov.l	@r15,r2
    mov	#96,r0
    mov	r14,r3
    add	#100,r3
    mov.l	r2,@(r0,r14)
    mov	#104,r0
    mov.l	@(28,r15),r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	@(32,r15),r3
    mov.l	@r3,r2
    mov.l	r2,@(r0,r14)
    mov	#108,r0
    mov.l	@(20,r15),r3
    mov.l	r3,@(r0,r14)
    mov	#112,r0
    mov.l	@(24,r15),r2
    mov.l	r2,@(r0,r14)
    mov	#124,r0
    mov.l	@(12,r15),r3
    mov.l	r3,@(r0,r14)
    mov.w	.Lmw_rna308,r0
    mov.l	@(16,r15),r2
    mov.l	r2,@(r0,r14)
.Lmw_rna307:
    add	#52,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    rts
    mov.l	@r15+,r14
.Lmw_rna308:
    .word	0x0080
    .size _mwRnaSetStmHdInfo,.-_mwRnaSetStmHdInfo

    .section .rodata.mw_rna,"a",@progbits
    .align 2
.Lmw_rna_CSG:
    .asciz	"E1201:mwRnaCreate Illigal parameter (MAXNCH)"
    .byte	0x00,0x00,0x00
    .asciz	"E1202:mwRnaCreate Illigal parameter (SJ)"
    .byte	0x00,0x00,0x00
    .asciz	"E1203:mwRnaCreate Not enough instance (MWRNA)"
    .byte	0x00,0x00
    .asciz	"E1204:mwRnaCreate Cannot open MWSND"
    .asciz	"E1205:Illigal parameter (MWRNA=NULL)"
    .byte	0x00,0x00,0x00
    .asciz	"E1213:mwlRnaAddWrPos rna->sj=NULL"
    .byte	0x00,0x00
    .asciz	"E1212:mwlRnaStartTrans rna->sj=NULL"
    .asciz	"E1210:mwRnaDiscardData Play Switch is ON"
    .byte	0x00,0x00,0x00
    .asciz	"E1211:mwRnaSetNumChan Illigal parameter(NCH>MAXNCH)"
    .asciz	"E1207:mwRnaSetFx Illigal parameter (FXCH)"
    .byte	0x00,0x00
    .asciz	"\nmwRna Ver.2.01 Build:Apr 13 2000 18:20:09\n"

    .section .data.mw_rna,"aw",@progbits
    .align 2
.Lmw_rna_DSG:
    .global _mwg_rna_build
_mwg_rna_build:
    .long	.Lmw_rna_CSG+428
    .global _mwg_rna_init_cnt
_mwg_rna_init_cnt:
    .byte	0x00,0x00,0x00,0x00
    .global _mwg_sndlib_vtbl
_mwg_sndlib_vtbl:
    .byte	0x00,0x00,0x00,0x00
    .global _mwg_sndlib_obj
_mwg_sndlib_obj:
    .byte	0x00,0x00,0x00,0x00
    .global _mwg_rna_wait_cnt
_mwg_rna_wait_cnt:
    .byte	0x00,0x00,0x00,0x00
    .global _mwg_rna_not_end_cnt
_mwg_rna_not_end_cnt:
    .byte	0x00,0x00,0x00,0x00

    .section .bss.mw_rna,"aw",@nobits
    .align 2
.Lmw_rna_BSG:
    .global _mwg_rna_obj
_mwg_rna_obj:
    .space	1152
    .global _mwg_rna_zero
_mwg_rna_zero:
    .space	2080
    .global _mwg_rna_zero_adpcm
_mwg_rna_zero_adpcm:
    .space	2080
    .global _mwg_rna_tcnt
_mwg_rna_tcnt:
    .space	8

#endif
