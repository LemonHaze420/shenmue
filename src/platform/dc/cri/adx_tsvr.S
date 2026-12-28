#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.adx_tsvr,"ax",@progbits
    .align 2
    .global _adxt_trap_entry
    .type _adxt_trap_entry,@function
// @verified - d
_adxt_trap_entry:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r4,r13
    mov.l	.Ladx_tsvr0,r3
    mov.l	@(20,r13),r14
    mov.l	@(4,r13),r12
    jsr	@r3
    mov	r12,r4
    mov.l	.Ladx_tsvr1,r2
    mov	r0,r10
    jsr	@r2
    mov	r12,r4
    mov.l	.Ladx_tsvr2,r3
    mov	r0,r11
    jsr	@r3
    mov	r12,r4
    mov.l	.Ladx_tsvr3,r3
    mov.l	r0,@r15
    jsr	@r3
    mov	r12,r4
    mov.l	@(8,r13),r2
    tst	r2,r2
    bf	.Ladx_tsvr4
    mov	#108,r0
    mov.b	@(r0,r13),r3
    tst	r3,r3
    bf	.Ladx_tsvr4
    mov.l	.Ladx_tsvr5,r3
    mov	#-1,r5
    jsr	@r3
    mov.l	@(4,r13),r4
    bra	.Ladx_tsvr6
    nop
.Ladx_tsvr4:
    mov.l	@r14,r2
    mov	#80,r0
    mov.l	@(r0,r13),r6
    mov	r15,r7
    mov.l	@(24,r2),r3
    mov	#1,r5
    add	#4,r7
    jsr	@r3
    mov	r14,r4
    mov	#80,r0
    mov.l	@(8,r15),r2
    mov.l	@(r0,r13),r3
    cmp/ge	r3,r2
    bt	.Ladx_tsvr7
    mov.l	.Ladx_tsvr8,r3
    mov.l	.Ladx_tsvr9,r4
    jsr	@r3
    nop
.Ladx_tsvr7:
    mov.l	@r14,r2
    mov	r15,r6
    mov	#0,r5
    mov.l	@(32,r2),r3
    add	#4,r6
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tsvr10,r2
    mov	#0,r5
    jsr	@r2
    mov	r12,r4
    mov.l	@r15,r5
    mov.w	.Ladx_tsvr11,r0
    mov.l	.Ladx_tsvr5,r3
    sub	r10,r5
    mov.l	r5,@(r0,r13)
    jsr	@r3
    mov	r12,r4
    mov.l	.Ladx_tsvr12,r2
    mov	r11,r5
    jsr	@r2
    mov	r12,r4
    mov.l	.Ladx_tsvr13,r3
    mov	r10,r5
    jsr	@r3
    mov	r12,r4
    mov.b	@(2,r13),r0
    cmp/eq	#2,r0
    bf	.Ladx_tsvr14
    mov.l	@r14,r2
    mov.l	@(20,r2),r3
    jsr	@r3
    mov	r14,r4
    mov.l	@r14,r2
    mov	r15,r7
    mov	#1,r5
    mov	r11,r6
    mov.l	@(24,r2),r3
    add	#4,r7
    jsr	@r3
    mov	r14,r4
    mov.l	@r14,r2
    mov	r15,r6
    mov	#0,r5
    mov.l	@(32,r2),r3
    add	#4,r6
    jsr	@r3
    mov	r14,r4
.Ladx_tsvr14:
    mov	#76,r0
    mov.l	@(r0,r13),r2
    add	#1,r2
    mov.l	r2,@(r0,r13)
.Ladx_tsvr6:
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxt_trap_entry,.-_adxt_trap_entry

    .global _adxt_eos_entry
    .type _adxt_eos_entry,@function
// @verified - d
_adxt_eos_entry:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    mov.l	@(8,r14),r3
    mov.l	r3,@(4,r15)
    mov.l	.Ladx_tsvr1,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	r0,@r15
    mov	#108,r0
    mov.b	@(r0,r14),r3
    tst	r3,r3
    bf	.Ladx_tsvr15
    mov.l	.Ladx_tsvr5,r3
    mov	#-1,r5
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	@(8,r14),r4
    mov.l	.Ladx_tsvr16,r5
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tsvr17,r2
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tsvr15:
    mov.l	@r15,r5
    cmp/pz	r5
    bt	.Ladx_tsvr18
    mov.w	.Ladx_tsvr19,r3
    add	r3,r5
.Ladx_tsvr18:
    mov.l	@(4,r15),r4
    mov	#-11,r3
    shad	r3,r5
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tsvr20,r3
    jmp	@r3
    mov.l	@r15+,r14
.Ladx_tsvr11:
    .word	0x0090
.Ladx_tsvr19:
    .word	0x07ff
.Ladx_tsvr0:
    .long	_ADXSJD_GetLpStartPos
.Ladx_tsvr1:
    .long	_ADXSJD_GetLpStartOfst
.Ladx_tsvr2:
    .long	_ADXSJD_GetLpEndPos
.Ladx_tsvr3:
    .long	_ADXSJD_GetLpEndOfst
.Ladx_tsvr5:
    .long	_ADXSJD_SetTrapNumSmpl
.Ladx_tsvr9:
    .long	.Ladx_tsvr_CSG
.Ladx_tsvr8:
    .long	_ADXERR_CallErrFunc1
.Ladx_tsvr10:
    .long	_ADXSJD_SetTrapCnt
.Ladx_tsvr12:
    .long	_ADXSJD_SetTrapDtLen
.Ladx_tsvr13:
    .long	_ADXSJD_SetDecPos
.Ladx_tsvr16:
    .long	0x7fffffff
.Ladx_tsvr17:
    .long	_ADXSTM_SetEos
.Ladx_tsvr20:
    .long	_ADXSTM_Seek
    .size _adxt_eos_entry,.-_adxt_eos_entry

    .global _adxt_set_outpan
    .type _adxt_set_outpan,@function
// @verified - d
_adxt_set_outpan:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr21,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	.Ladx_tsvr22,r13
    cmp/eq	#1,r0
    bf.s	.Ladx_tsvr23
    mov	r0,r4
    mov	r14,r0
    add	#66,r0
    mov.w	@r0,r0
    cmp/eq	#-128,r0
    bf.s	.Ladx_tsvr24
    mov.l	@(12,r14),r4
    mov	#0,r6
    bra	.Ladx_tsvr25
    mov	r6,r5
.Ladx_tsvr24:
    mov	r14,r6
    add	#66,r6
    mov.w	@r6,r6
    mov	#0,r5
.Ladx_tsvr25:
    jsr	@r13
    nop
    bra	.Ladx_tsvr26
    nop
.Ladx_tsvr23:
    mov	r14,r0
    add	#66,r0
    mov.w	@r0,r0
    cmp/eq	#-128,r0
    bf.s	.Ladx_tsvr27
    mov	#0,r5
    bra	.Ladx_tsvr28
    mov	#-15,r6
.Ladx_tsvr27:
    mov	r14,r6
    add	#66,r6
    mov.w	@r6,r6
.Ladx_tsvr28:
    jsr	@r13
    mov.l	@(12,r14),r4
    mov	#68,r0
    mov.w	@(r0,r14),r0
    cmp/eq	#-128,r0
    bf.s	.Ladx_tsvr29
    mov	#1,r5
    bra	.Ladx_tsvr30
    mov	#15,r6
.Ladx_tsvr29:
    mov	#68,r0
    mov.w	@(r0,r14),r6
.Ladx_tsvr30:
    jsr	@r13
    mov.l	@(12,r14),r4
.Ladx_tsvr26:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxt_set_outpan,.-_adxt_set_outpan

    .global _adxt_nlp_trap_entry
    .type _adxt_nlp_trap_entry,@function
// @verified - d
_adxt_nlp_trap_entry:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-40,r15
    mov.w	.Ladx_tsvr31,r0
    mov	r4,r12
    mov.l	@(4,r12),r13
    mov.b	@(r0,r12),r3
    tst	r3,r3
    bf.s	.Ladx_tsvr32
    mov.l	@(20,r12),r14
    bra	.Ladx_tsvr33
    nop
.Ladx_tsvr32:
    mov.w	.Ladx_tsvr34,r0
    mov.b	@(r0,r12),r3
    tst	r3,r3
    bt	.Ladx_tsvr35
    bra	.Ladx_tsvr33
    nop
.Ladx_tsvr35:
    mov.l	@r14,r1
    mov	r15,r7
    mov.l	.Ladx_tsvr36,r6
    mov	#1,r5
    mov.l	@(24,r1),r3
    add	#32,r7
    jsr	@r3
    mov	r14,r4
    mov.l	@r14,r2
    mov	r15,r7
    mov.l	.Ladx_tsvr36,r6
    mov	#1,r5
    mov.l	@(24,r2),r3
    add	#16,r7
    jsr	@r3
    mov	r14,r4
    mov	#0,r8
    mov.l	@(32,r15),r3
    mov	r8,r11
    exts.w	r11,r4
    add	r3,r4
    mov.l	.Ladx_tsvr37,r3
    mov.l	@(36,r15),r5
    mov	r8,r9
    mov	r15,r6
    exts.w	r11,r2
    jsr	@r3
    sub	r2,r5
    tst	r0,r0
    bt	.Ladx_tsvr38
    mov.w	.Ladx_tsvr31,r0
    mov	r15,r6
    mov	#1,r5
    add	#16,r6
    mov.b	r8,@(r0,r12)
    mov.l	@r14,r3
    mov.l	@(28,r3),r2
    jsr	@r2
    mov	r14,r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(28,r3),r2
    add	#32,r6
    jsr	@r2
    mov	r14,r4
    bra	.Ladx_tsvr33
    nop
.Ladx_tsvr38:
    mov.w	@r15,r3
    mov.l	@(36,r15),r5
    add	r3,r11
    exts.w	r11,r3
    sub	r3,r5
    mov.l	@(32,r15),r3
    exts.w	r11,r4
    add	r3,r4
    mov.l	.Ladx_tsvr39,r3
    jsr	@r3
    mov	r15,r6
    mov	r0,r10
    tst	r10,r10
    bf	.Ladx_tsvr40
    bra	.Ladx_tsvr41
    mov	#-1,r4
.Ladx_tsvr31:
    .word	0x0098
.Ladx_tsvr34:
    .word	0x0099
.Ladx_tsvr21:
    .long	_ADXSJD_GetNumChan
.Ladx_tsvr22:
    .long	_ADXRNA_SetOutPan
.Ladx_tsvr36:
    .long	0x7fffffff
.Ladx_tsvr37:
    .long	_ADX_DecodeFooter
.Ladx_tsvr39:
    .long	_ADX_ScanInfoCode
.Ladx_tsvr40:
    mov.l	@(20,r15),r5
    mov	r15,r6
    mov.l	.Ladx_tsvr42,r3
    add	#4,r6
    jsr	@r3
    mov.l	@(16,r15),r4
    mov	r0,r4
.Ladx_tsvr41:
    mov.w	@r15,r2
    tst	r10,r10
    mov.w	@(4,r15),r0
    add	r2,r11
    bt.s	.Ladx_tsvr43
    add	r0,r9
    tst	r4,r4
    bt	.Ladx_tsvr43
    mov.l	@r14,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(28,r3),r2
    add	#16,r6
    jsr	@r2
    mov	r14,r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(28,r3),r2
    add	#32,r6
    jsr	@r2
    mov	r14,r4
    bra	.Ladx_tsvr44
    nop
.Ladx_tsvr43:
    tst	r10,r10
    bf	.Ladx_tsvr45
    mov.l	@r14,r2
    mov	r15,r6
    mov	#1,r5
    mov.l	@(28,r2),r3
    add	#16,r6
    jsr	@r3
    mov	r14,r4
    mov	r15,r6
    mov.l	.Ladx_tsvr46,r2
    mov	r15,r7
    mov	r15,r4
    exts.w	r11,r5
    add	#24,r7
    add	#32,r6
    jsr	@r2
    add	#32,r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#0,r5
    mov.l	@(32,r3),r2
    add	#32,r6
    jsr	@r2
    mov	r14,r4
    mov.l	@r14,r3
    mov	r15,r6
    mov.l	@(28,r3),r2
    bra	.Ladx_tsvr47
    add	#24,r6
.Ladx_tsvr45:
    mov.l	@r14,r2
    mov	r15,r6
    mov	#0,r5
    mov.l	@(32,r2),r3
    add	#32,r6
    jsr	@r3
    mov	r14,r4
    mov	r15,r6
    mov.l	.Ladx_tsvr46,r2
    mov	r15,r7
    mov	r15,r4
    exts.w	r9,r5
    add	#8,r7
    add	#16,r6
    jsr	@r2
    add	#16,r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#0,r5
    mov.l	@(32,r3),r2
    add	#16,r6
    jsr	@r2
    mov	r14,r4
    mov.l	@r14,r3
    mov	r15,r6
    add	#8,r6
    mov.l	@(28,r3),r2
.Ladx_tsvr47:
    mov	#1,r5
    jsr	@r2
    mov	r14,r4
    mov.l	.Ladx_tsvr48,r3
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr49,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr50,r3
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr51,r2
    jsr	@r2
    mov	r13,r4
    cmp/eq	#2,r0
    bt	.Ladx_tsvr52
.Ladx_tsvr44:
    mov.w	.Ladx_tsvr53,r0
    bra	.Ladx_tsvr33
    mov.b	r8,@(r0,r12)
.Ladx_tsvr52:
    mov	#72,r0
    mov.l	.Ladx_tsvr54,r3
    mov.l	@(r0,r12),r5
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr55,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr56,r3
    mov	r0,r5
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr57,r2
    mov	#0,r5
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr58,r3
    mov	#0,r5
    jsr	@r3
    mov	r13,r4
.Ladx_tsvr33:
    add	#40,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tsvr53:
    .word	0x0098
    .word	0x0000
.Ladx_tsvr42:
    .long	_ADX_ScanInfoCode
.Ladx_tsvr46:
    .long	_SJ_SplitChunk
.Ladx_tsvr48:
    .long	_ADXSJD_Stop
.Ladx_tsvr49:
    .long	_ADXSJD_Start
.Ladx_tsvr50:
    .long	_ADXSJD_ExecHndl
.Ladx_tsvr51:
    .long	_ADXSJD_GetStat
.Ladx_tsvr54:
    .long	_ADXSJD_SetMaxDecSmpl
.Ladx_tsvr55:
    .long	_ADXSJD_GetTotalNumSmpl
.Ladx_tsvr56:
    .long	_ADXSJD_SetTrapNumSmpl
.Ladx_tsvr57:
    .long	_ADXSJD_SetTrapDtLen
.Ladx_tsvr58:
    .long	_ADXSJD_SetTrapCnt
    .size _adxt_nlp_trap_entry,.-_adxt_nlp_trap_entry

    .global _adxt_stat_decinfo
    .type _adxt_stat_decinfo,@function
// @verified - d
_adxt_stat_decinfo:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-40,r15
    mov	r4,r14
    mov.l	.Ladx_tsvr59,r3
    mov.w	.Ladx_tsvr60,r12
    mov.l	@(4,r14),r13
    jsr	@r3
    mov	r13,r4
    cmp/eq	#2,r0
    bt.s	.Ladx_tsvr61
    mov	r0,r4
    bra	.Ladx_tsvr62
    nop
.Ladx_tsvr61:
    mov.l	.Ladx_tsvr63,r3
    jsr	@r3
    mov	r13,r4
    mov	r0,r4
    mov.b	@(3,r14),r0
    cmp/gt	r0,r4
    bf	.Ladx_tsvr64
    mov.b	@(3,r14),r0
    mov	r15,r6
    mov.l	.Ladx_tsvr65,r3
    mov	#16,r7
    add	#8,r6
    jsr	@r3
    mov	r0,r5
    mov.l	.Ladx_tsvr66,r2
    mov	r15,r5
    mov.l	.Ladx_tsvr67,r4
    jsr	@r2
    add	#8,r5
    mov.l	.Ladx_tsvr68,r3
    jsr	@r3
    mov	r14,r4
    bra	.Ladx_tsvr62
    nop
.Ladx_tsvr64:
    mov.l	.Ladx_tsvr69,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr70,r3
    mov	r0,r10
    jsr	@r3
    mov	r13,r4
    mov	r0,r11
    cmp/pl	r11
    bf	.Ladx_tsvr71
    mov.l	.Ladx_tsvr72,r3
    mov	r10,r1
    jsr	@r3
    mov.l	@(56,r14),r0
    mov	r0,r3
    shll	r0
    add	r3,r0
    bra	.Ladx_tsvr73
    nop
.Ladx_tsvr71:
    mov.l	.Ladx_tsvr72,r2
    mov	r10,r1
    jsr	@r2
    mov.l	@(56,r14),r0
    mov	r0,r3
    shll	r0
    add	r3,r0
    mov	#0,r3
    cmp/gt	r0,r3
    addc	r3,r0
    shar	r0
.Ladx_tsvr73:
    mov	#72,r1
    mov.l	.Ladx_tsvr74,r3
    add	r14,r1
    mov.l	r0,@r1
    jsr	@r3
    mov	r13,r4
    mov	r0,r4
    mov	#72,r0
    mov.l	@(r0,r14),r1
    shll	r4
    mov.l	.Ladx_tsvr72,r3
    add	r4,r1
    jsr	@r3
    mov	r4,r0
    mul.l	r4,r0
    mov	#72,r1
    mov.l	.Ladx_tsvr75,r3
    add	r14,r1
    sts	macl,r0
    mov.l	r0,@r1
    mov	#72,r0
    mov.l	@(r0,r14),r5
    jsr	@r3
    mov	r13,r4
    cmp/pl	r11
    bf	.Ladx_tsvr76
    mov.b	@(2,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_tsvr77
    mov	#80,r0
    mov	#0,r2
    bra	.Ladx_tsvr78
    mov.l	r2,@(r0,r14)
.Ladx_tsvr60:
    .word	0x0800
.Ladx_tsvr59:
    .long	_ADXSJD_GetStat
.Ladx_tsvr63:
    .long	_ADXSJD_GetNumChan
.Ladx_tsvr65:
    .long	_ADXERR_ItoA2
.Ladx_tsvr67:
    .long	.Ladx_tsvr_CSG+44
.Ladx_tsvr66:
    .long	_ADXERR_CallErrFunc2
.Ladx_tsvr68:
    .long	_ADXT_Stop
.Ladx_tsvr69:
    .long	_ADXSJD_GetSfreq
.Ladx_tsvr70:
    .long	_ADXSJD_GetNumLoop
.Ladx_tsvr72:
    .long	__divls
.Ladx_tsvr74:
    .long	_ADXSJD_GetBlkSmpl
.Ladx_tsvr75:
    .long	_ADXSJD_SetMaxDecSmpl
.Ladx_tsvr77:
    mov.l	.Ladx_tsvr79,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr80,r3
    mov	r0,r1
    mov	r0,r4
    jsr	@r3
    mov	r12,r0
    mov	r12,r2
    sub	r0,r2
    mov	#80,r0
    mov.l	r2,@(r0,r14)
    mov	r0,r3
    mov.l	.Ladx_tsvr80,r2
    mov	r12,r0
    add	r14,r3
    jsr	@r2
    mov.l	@r3,r1
    mov	r12,r1
    mov.l	r0,@r3
    mov.l	.Ladx_tsvr81,r3
    add	r4,r1
    add	#-1,r1
    jsr	@r3
    mov	r12,r0
    mov.w	.Ladx_tsvr82,r1
    mov	r0,r5
    mov.l	.Ladx_tsvr83,r3
    add	r14,r1
    mov.l	r0,@r1
    jsr	@r3
    mov.l	@(8,r14),r4
    mov.l	.Ladx_tsvr84,r2
    mov	r14,r6
    mov.l	.Ladx_tsvr85,r5
    jsr	@r2
    mov.l	@(8,r14),r4
.Ladx_tsvr78:
    mov.l	.Ladx_tsvr86,r3
    jsr	@r3
    mov	r13,r4
    mov	r0,r5
    mov.w	.Ladx_tsvr87,r0
    mov.l	.Ladx_tsvr88,r3
    mov.l	r5,@(r0,r14)
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr89,r2
    mov	#0,r5
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr90,r3
    mov	#0,r5
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr91,r5
    bra	.Ladx_tsvr92
    mov	r14,r6
.Ladx_tsvr82:
    .word	0x008c
.Ladx_tsvr87:
    .word	0x0090
    .word	0x0000
.Ladx_tsvr79:
    .long	_ADXSJD_GetLpEndOfst
.Ladx_tsvr80:
    .long	__modls
.Ladx_tsvr81:
    .long	__divls
.Ladx_tsvr83:
    .long	_ADXSTM_SetEos
.Ladx_tsvr85:
    .long	_adxt_eos_entry
.Ladx_tsvr84:
    .long	_ADXSTM_EntryEosFunc
.Ladx_tsvr86:
    .long	_ADXSJD_GetLpEndPos
.Ladx_tsvr88:
    .long	_ADXSJD_SetTrapNumSmpl
.Ladx_tsvr89:
    .long	_ADXSJD_SetTrapDtLen
.Ladx_tsvr90:
    .long	_ADXSJD_SetTrapCnt
.Ladx_tsvr91:
    .long	_adxt_trap_entry
.Ladx_tsvr76:
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_tsvr93
    mov.l	.Ladx_tsvr94,r3
    mov.l	.Ladx_tsvr95,r5
    jsr	@r3
    mov.l	@(8,r14),r4
.Ladx_tsvr93:
    mov.l	.Ladx_tsvr96,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr97,r3
    mov	r0,r5
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr98,r2
    mov	#0,r5
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr99,r3
    mov	#0,r5
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr100,r5
    mov	r14,r6
.Ladx_tsvr92:
    mov.l	.Ladx_tsvr101,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr102,r3
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr103,r2
    mov	r0,r12
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr96,r3
    mov.l	r0,@(4,r15)
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr104,r3
    mov.l	r0,@r15
    jsr	@r3
    mov	r13,r4
    mov.l	@(24,r14),r2
    mov	r0,r5
    mov.l	@(12,r14),r4
    mov.l	r2,@(16,r4)
    mov.l	@(28,r14),r3
    mov.l	.Ladx_tsvr105,r2
    mov.l	r3,@(20,r4)
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr106,r3
    mov	r12,r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr107,r3
    mov.l	@(4,r15),r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr108,r3
    mov.l	@r15,r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov	#64,r0
    mov.l	.Ladx_tsvr109,r3
    mov.w	@(r0,r14),r5
    jsr	@r3
    mov.l	@(12,r14),r4
    bsr	_adxt_set_outpan
    mov	r14,r4
    mov	#116,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Ladx_tsvr110
    mov.l	.Ladx_tsvr111,r3
    mov	r12,r5
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tsvr110:
    mov.l	.Ladx_tsvr112,r2
    jsr	@r2
    mov	r13,r4
    cmp/eq	#2,r0
    bf	.Ladx_tsvr113
    mov.l	.Ladx_tsvr114,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr115,r3
    mov	r0,r5
    jsr	@r3
    mov.l	@(12,r14),r4
.Ladx_tsvr113:
    mov.l	.Ladx_tsvr116,r2
    mov	#1,r5
    jsr	@r2
    mov.l	@(12,r14),r4
    mov	#2,r0
    mov.b	r0,@(1,r14)
.Ladx_tsvr62:
    add	#40,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tsvr95:
    .long	0x7fffffff
.Ladx_tsvr94:
    .long	_ADXSTM_SetEos
.Ladx_tsvr96:
    .long	_ADXSJD_GetTotalNumSmpl
.Ladx_tsvr97:
    .long	_ADXSJD_SetTrapNumSmpl
.Ladx_tsvr98:
    .long	_ADXSJD_SetTrapDtLen
.Ladx_tsvr99:
    .long	_ADXSJD_SetTrapCnt
.Ladx_tsvr100:
    .long	_adxt_nlp_trap_entry
.Ladx_tsvr101:
    .long	_ADXSJD_EntryTrapFunc
.Ladx_tsvr102:
    .long	_ADXSJD_GetSfreq
.Ladx_tsvr103:
    .long	_ADXSJD_GetNumChan
.Ladx_tsvr104:
    .long	_ADXSJD_GetOutBps
.Ladx_tsvr105:
    .long	_ADXRNA_SetBitPerSmpl
.Ladx_tsvr106:
    .long	_ADXRNA_SetSfreq
.Ladx_tsvr107:
    .long	_ADXRNA_SetNumChan
.Ladx_tsvr108:
    .long	_ADXRNA_SetTotalNumSmpl
.Ladx_tsvr109:
    .long	_ADXRNA_SetOutVol
.Ladx_tsvr111:
    .long	_ADXAMP_SetSfreq
.Ladx_tsvr112:
    .long	_ADXSJD_GetFormat
.Ladx_tsvr114:
    .long	_ADXSJD_GetSpsdInfo
.Ladx_tsvr115:
    .long	_ADXRNA_SetStmHdInfo
.Ladx_tsvr116:
    .long	_ADXRNA_SetTransSw
    .size _adxt_stat_decinfo,.-_adxt_stat_decinfo

    .global _adxt_stat_prep
    .type _adxt_stat_prep,@function
// @verified - d
_adxt_stat_prep:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    sts.l	pr,@-r15
    add	#-20,r15
    mov	r4,r14
    mov.l	@(4,r14),r3
    mov.l	r3,@(4,r15)
    mov.l	.Ladx_tsvr117,r3
    mov.l	@(12,r14),r13
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr118,r3
    mov.l	r0,@r15
    jsr	@r3
    mov	r13,r4
    mov.l	r0,@(8,r15)
    mov	#72,r0
    mov.l	@r15,r2
    mov.l	@(r0,r14),r3
    cmp/ge	r3,r2
    bt	.Ladx_tsvr119
    mov.l	.Ladx_tsvr120,r3
    jsr	@r3
    mov.l	@(4,r15),r4
    mov.l	@(8,r15),r2
    cmp/gt	r0,r2
    bf	.Ladx_tsvr119
    mov.l	.Ladx_tsvr121,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    cmp/eq	#3,r0
    bf	.Ladx_tsvr122
.Ladx_tsvr119:
    mov	#112,r0
    mov.b	@(r0,r14),r2
    tst	r2,r2
    bf	.Ladx_tsvr123
    mov	#114,r0
    mov.b	@(r0,r14),r1
    tst	r1,r1
    bf	.Ladx_tsvr124
    mov.l	.Ladx_tsvr125,r2
    mov	#1,r5
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr126,r1
    mov	#0,r3
    mov.w	.Ladx_tsvr127,r0
    mov.l	r3,@(r0,r14)
    add	#4,r0
    mov.l	@r1,r2
    mov.l	r2,@(r0,r14)
.Ladx_tsvr124:
    mov	#3,r0
    mov.b	r0,@(1,r14)
.Ladx_tsvr123:
    mov	#113,r0
    mov	#1,r3
    mov.b	r3,@(r0,r14)
.Ladx_tsvr122:
    mov.l	.Ladx_tsvr121,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    cmp/eq	#3,r0
    bf	.Ladx_tsvr128
    mov.l	.Ladx_tsvr129,r3
    jsr	@r3
    mov	r14,r4
    mov	r0,r12
    mov	#72,r0
    mov.l	@(r0,r14),r9
    mov	r14,r10
    mov.l	.Ladx_tsvr130,r11
    mov	#0,r13
    mul.l	r12,r9
    sts	macl,r9
    shll	r9
    cmp/pl	r12
    bf.s	.Ladx_tsvr128
    add	#24,r10
.Ladx_tsvr131:
    mov.l	@r10+,r14
    mov	r15,r7
    mov	#0,r5
    mov	r9,r6
    mov.l	@r14,r3
    add	#12,r7
    mov.l	@(24,r3),r2
    jsr	@r2
    mov	r14,r4
    mov.l	@(16,r15),r6
    mov	#0,r5
    jsr	@r11
    mov.l	@(12,r15),r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(32,r3),r2
    add	#12,r6
    jsr	@r2
    mov	r14,r4
    add	#1,r13
    cmp/ge	r12,r13
    bf	.Ladx_tsvr131
.Ladx_tsvr128:
    add	#20,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tsvr127:
    .word	0x009c
    .word	0x0000
.Ladx_tsvr117:
    .long	_ADXRNA_GetNumData
.Ladx_tsvr118:
    .long	_ADXRNA_GetNumRoom
.Ladx_tsvr120:
    .long	_ADXSJD_GetBlkSmpl
.Ladx_tsvr121:
    .long	_ADXSJD_GetStat
.Ladx_tsvr125:
    .long	_ADXRNA_SetPlaySw
.Ladx_tsvr126:
    .long	_adxt_vsync_cnt
.Ladx_tsvr129:
    .long	_ADXT_GetNumChan
.Ladx_tsvr130:
    .long	_memset
    .size _adxt_stat_prep,.-_adxt_stat_prep

    .global _adxt_stat_playing
    .type _adxt_stat_playing,@function
// @verified - d
_adxt_stat_playing:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov	r4,r13
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr132,r3
    jsr	@r3
    mov.l	@(4,r13),r4
    cmp/eq	#3,r0
    bf	.Ladx_tsvr133
    mov.l	.Ladx_tsvr134,r3
    jsr	@r3
    mov.l	@(4,r13),r4
    mov	r0,r12
    cmp/pl	r12
    mov	#0,r14
    bf.s	.Ladx_tsvr135
    mov	#32,r10
.Ladx_tsvr136:
    mov	r13,r3
    mov	r14,r11
    add	#24,r3
    shll2	r11
    add	r3,r11
    mov.l	@r11,r11
    mov	#1,r5
    mov.l	@r11,r2
    mov.l	@(36,r2),r3
    jsr	@r3
    mov	r11,r4
    cmp/ge	r10,r0
    bt	.Ladx_tsvr135
    add	#1,r14
    cmp/ge	r12,r14
    bf	.Ladx_tsvr136
.Ladx_tsvr135:
    cmp/eq	r12,r14
    bf	.Ladx_tsvr133
    mov.l	.Ladx_tsvr137,r2
    mov	#0,r5
    jsr	@r2
    mov.l	@(12,r13),r4
    mov	#4,r0
    mov.b	r0,@(1,r13)
.Ladx_tsvr133:
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxt_stat_playing,.-_adxt_stat_playing

    .global _adxt_stat_decend
    .type _adxt_stat_decend,@function
// @verified - d
_adxt_stat_decend:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr138,r3
    jsr	@r3
    mov.l	@(12,r14),r4
    cmp/pl	r0
    bt	.Ladx_tsvr139
    mov.l	.Ladx_tsvr140,r3
    mov	#0,r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov	#5,r0
    mov.b	r0,@(1,r14)
.Ladx_tsvr139:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _adxt_stat_decend,.-_adxt_stat_decend

    .global _adxt_stat_playend
    .type _adxt_stat_playend,@function
// @verified - d
_adxt_stat_playend:
    rts
    nop
    .size _adxt_stat_playend,.-_adxt_stat_playend

    .global _adxt_RcvrReplay
    .type _adxt_RcvrReplay,@function
// @verified - d
_adxt_RcvrReplay:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_tsvr141,r3
    jsr	@r3
    mov	r4,r14
    mov.l	.Ladx_tsvr137,r2
    mov	#0,r5
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr140,r3
    mov	#0,r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr142,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	@(8,r14),r3
    tst	r3,r3
    bt	.Ladx_tsvr143
    mov.l	.Ladx_tsvr144,r3
    jsr	@r3
    mov.l	@(8,r14),r4
    mov.l	@(20,r14),r2
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(20,r3),r1
    jsr	@r1
    mov	r2,r4
.Ladx_tsvr143:
    bra	.Ladx_tsvr145
    mov	#0,r13
.Ladx_tsvr146:
    mov	r14,r3
    mov	r13,r12
    add	#24,r3
    shll2	r12
    add	r3,r12
    mov.l	@r12,r12
    mov.l	@r12,r2
    mov.l	@(20,r2),r3
    jsr	@r3
    mov	r12,r4
    add	#1,r13
.Ladx_tsvr145:
    mov.b	@(3,r14),r0
    cmp/ge	r0,r13
    bf	.Ladx_tsvr146
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_tsvr147
    mov.l	.Ladx_tsvr148,r3
    mov	#0,r5
    jsr	@r3
    mov.l	@(8,r14),r4
    mov.l	.Ladx_tsvr149,r2
    jsr	@r2
    mov.l	@(8,r14),r4
.Ladx_tsvr147:
    mov.l	.Ladx_tsvr150,r3
    mov.l	@(20,r14),r5
    jsr	@r3
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tsvr151,r2
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    jmp	@r2
    mov.l	@r15+,r14
    .size _adxt_RcvrReplay,.-_adxt_RcvrReplay

    .global _ADXT_ExecErrChk
    .type _ADXT_ExecErrChk,@function
// @verified - d
_ADXT_ExecErrChk:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r13
    mov.b	@(1,r13),r0
    mov.l	.Ladx_tsvr152,r3
    mov	#0,r12
    mov.l	.Ladx_tsvr153,r10
    jsr	@r3
    mov	r0,r11
    mov.l	.Ladx_tsvr154,r2
    mov	r0,r14
    mov.l	.Ladx_tsvr155,r3
    mov	r0,r5
    jsr	@r3
    mov.l	@r2,r4
    mov.l	.Ladx_tsvr156,r2
    jsr	@r2
    mov	r0,r4
    mov.l	.Ladx_tsvr157,r3
    mov	r0,r4
    mov.l	.Ladx_tsvr158,r1
    jsr	@r3
    mov.l	@(56,r13),r0
    mov	r0,r1
    mov.l	.Ladx_tsvr157,r3
    shll2	r1
    shll	r1
    jsr	@r3
    mov	#10,r0
    cmp/ge	r0,r4
    bt	.Ladx_tsvr159
    bra	.Ladx_tsvr160
    nop
.Ladx_tsvr159:
    mov	r11,r0
    mov.l	.Ladx_tsvr154,r3
    cmp/eq	#3,r0
    bf.s	.Ladx_tsvr161
    mov.l	r14,@r3
    mov	#114,r0
    mov.b	@(r0,r13),r1
    tst	r1,r1
    bf	.Ladx_tsvr161
    mov.l	.Ladx_tsvr132,r1
    jsr	@r1
    mov.l	@(4,r13),r4
    cmp/eq	#3,r0
    bt	.Ladx_tsvr161
    mov.l	.Ladx_tsvr162,r2
    jsr	@r2
    mov.l	@(4,r13),r4
    mov	r0,r4
    mov	#100,r0
    mov.l	@(r0,r13),r3
    cmp/eq	r4,r3
    bf	.Ladx_tsvr163
    mov	#104,r0
    mov.w	@(r0,r13),r3
    add	#1,r3
    mov.w	r3,@(r0,r13)
    mov.l	@(56,r13),r3
    mov.w	@(r0,r13),r2
    mov	r3,r1
    shll2	r3
    add	r1,r3
    cmp/gt	r3,r2
    bf	.Ladx_tsvr164
    mov	#96,r0
    mov	#-2,r2
    bra	.Ladx_tsvr164
    mov.w	r2,@(r0,r13)
.Ladx_tsvr163:
    mov	#104,r0
    mov.w	r12,@(r0,r13)
.Ladx_tsvr164:
    mov	#100,r0
    mov.l	r4,@(r0,r13)
    mov	#96,r0
    mov.w	@(r0,r13),r3
    tst	r3,r3
    bt	.Ladx_tsvr165
    mov	#109,r0
    mov.b	@(r0,r13),r0
    cmp/eq	#1,r0
    bt.s	.Ladx_tsvr166
    mov	r0,r4
    mov	r4,r0
    cmp/eq	#2,r0
    bf	.Ladx_tsvr167
.Ladx_tsvr166:
    jsr	@r10
    mov	r13,r4
.Ladx_tsvr167:
    mov	#109,r0
    mov.b	@(r0,r13),r3
    tst	r3,r3
    bt	.Ladx_tsvr165
    mov	#96,r0
    mov.w	r12,@(r0,r13)
.Ladx_tsvr161:
    mov	#104,r0
    mov.w	r12,@(r0,r13)
.Ladx_tsvr165:
    mov	#1,r3
    cmp/ge	r3,r11
    bt	.Ladx_tsvr168
    bra	.Ladx_tsvr169
    nop
.Ladx_tsvr168:
    mov	#3,r1
    cmp/gt	r1,r11
    bt	.Ladx_tsvr169
    mov	#114,r0
    mov.b	@(r0,r13),r0
    tst	r0,r0
    bf	.Ladx_tsvr169
    mov.l	.Ladx_tsvr132,r2
    jsr	@r2
    mov.l	@(4,r13),r4
    cmp/eq	#3,r0
    bt	.Ladx_tsvr169
    mov.l	@(20,r13),r2
    tst	r2,r2
    bt	.Ladx_tsvr170
    mov.l	@(20,r13),r3
    mov	#1,r5
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(36,r2),r1
    jsr	@r1
    mov	r3,r4
    bra	.Ladx_tsvr171
    mov	r0,r4
.Ladx_tsvr170:
    mov	r12,r4
.Ladx_tsvr171:
    mov	#64,r2
    cmp/ge	r2,r4
    bt	.Ladx_tsvr169
    mov	#106,r0
    mov.w	@(r0,r13),r1
    add	#1,r1
    mov.w	r1,@(r0,r13)
    mov	r11,r0
    cmp/eq	#3,r0
    bf	.Ladx_tsvr172
    mov.l	@(56,r13),r3
    mov	#106,r0
    mov.w	@(r0,r13),r1
    mov	r3,r2
    shll2	r3
    add	r2,r3
    cmp/gt	r3,r1
    bt	.Ladx_tsvr173
    bra	.Ladx_tsvr174
    nop
    .word	0x0000
.Ladx_tsvr132:
    .long	_ADXSJD_GetStat
.Ladx_tsvr134:
    .long	_ADXSJD_GetNumChan
.Ladx_tsvr137:
    .long	_ADXRNA_SetTransSw
.Ladx_tsvr138:
    .long	_ADXRNA_GetNumData
.Ladx_tsvr140:
    .long	_ADXRNA_SetPlaySw
.Ladx_tsvr141:
    .long	_ADXCRS_Lock
.Ladx_tsvr142:
    .long	_ADXSJD_Stop
.Ladx_tsvr144:
    .long	_ADXSTM_Stop
.Ladx_tsvr148:
    .long	_ADXSTM_Seek
.Ladx_tsvr149:
    .long	_ADXSTM_Start
.Ladx_tsvr150:
    .long	_adxt_start_sj
.Ladx_tsvr151:
    .long	_ADXCRS_Unlock
.Ladx_tsvr153:
    .long	_ADXT_Stop
.Ladx_tsvr152:
    .long	_syTmrGetCount
.Ladx_tsvr154:
    .long	.Ladx_tsvr_DSG
.Ladx_tsvr155:
    .long	_syTmrDiffCount
.Ladx_tsvr156:
    .long	_syTmrCountToMicro
.Ladx_tsvr158:
    .long	0x000f4240
.Ladx_tsvr157:
    .long	__divls
.Ladx_tsvr162:
    .long	_ADXSJD_GetDecNumSmpl
.Ladx_tsvr172:
    mov.l	@(56,r13),r3
    mov	#106,r0
    mov.w	@(r0,r13),r1
    mov	r3,r2
    shll2	r3
    add	r2,r3
    shll2	r3
    cmp/gt	r3,r1
    bf	.Ladx_tsvr174
.Ladx_tsvr173:
    mov	#96,r0
    mov	#-1,r2
    mov.w	r2,@(r0,r13)
.Ladx_tsvr174:
    mov	#96,r0
    mov.w	@(r0,r13),r3
    tst	r3,r3
    bt	.Ladx_tsvr175
    mov	#109,r0
    mov.b	@(r0,r13),r0
    cmp/eq	#1,r0
    bf	.Ladx_tsvr176
    jsr	@r10
    mov	r13,r4
    bra	.Ladx_tsvr177
    nop
.Ladx_tsvr176:
    cmp/eq	#2,r0
    bf	.Ladx_tsvr177
    bsr	_adxt_RcvrReplay
    mov	r13,r4
.Ladx_tsvr177:
    mov	#109,r0
    mov.b	@(r0,r13),r3
    tst	r3,r3
    bt	.Ladx_tsvr175
    mov	#96,r0
    mov.w	r12,@(r0,r13)
.Ladx_tsvr169:
    mov	#106,r0
    mov.w	r12,@(r0,r13)
.Ladx_tsvr175:
    mov.l	@(8,r13),r3
    tst	r3,r3
    bt	.Ladx_tsvr160
    mov.l	.Ladx_tsvr178,r3
    jsr	@r3
    mov.l	@(8,r13),r4
    cmp/eq	#4,r0
    bf	.Ladx_tsvr160
    mov	#109,r0
    mov.b	@(r0,r13),r0
    cmp/eq	#1,r0
    bf	.Ladx_tsvr179
    jsr	@r10
    mov	r13,r4
    bra	.Ladx_tsvr180
    nop
.Ladx_tsvr179:
    cmp/eq	#2,r0
    bf	.Ladx_tsvr180
    bsr	_adxt_RcvrReplay
    mov	r13,r4
.Ladx_tsvr180:
    mov	#109,r0
    mov.b	@(r0,r13),r3
    tst	r3,r3
    bt	.Ladx_tsvr160
    mov	#96,r0
    mov.w	r12,@(r0,r13)
    mov	#106,r0
    mov.w	r12,@(r0,r13)
.Ladx_tsvr160:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXT_ExecErrChk,.-_ADXT_ExecErrChk

    .global _ADXT_ExecHndl
    .type _ADXT_ExecHndl,@function
// @verified - d
_ADXT_ExecHndl:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.b	@(1,r14),r0
    cmp/eq	#3,r0
    bf	.Ladx_tsvr181
    bsr	_adxt_stat_playing
    mov	r14,r4
    bra	.Ladx_tsvr182
    nop
.Ladx_tsvr181:
    cmp/eq	#1,r0
    bf	.Ladx_tsvr183
    mov.l	.Ladx_tsvr184,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    tst	r0,r0
    bf	.Ladx_tsvr185
    mov.l	.Ladx_tsvr186,r2
    jsr	@r2
    mov.l	@(4,r14),r4
.Ladx_tsvr185:
    bsr	_adxt_stat_decinfo
    mov	r14,r4
    bra	.Ladx_tsvr182
    nop
.Ladx_tsvr183:
    mov.b	@(1,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_tsvr187
    bsr	_adxt_stat_prep
    mov	r14,r4
    bra	.Ladx_tsvr182
    nop
.Ladx_tsvr187:
    cmp/eq	#4,r0
    bf	.Ladx_tsvr188
    bsr	_adxt_stat_decend
    mov	r14,r4
    bra	.Ladx_tsvr182
    nop
.Ladx_tsvr188:
    mov.b	@(1,r14),r0
    cmp/eq	#5,r0
    bf	.Ladx_tsvr182
    bsr	_adxt_stat_playend
    mov	r14,r4
.Ladx_tsvr182:
    lds.l	@r15+,pr
    mov	r14,r4
    bra	_ADXT_ExecErrChk
    mov.l	@r15+,r14
.Ladx_tsvr178:
    .long	_ADXSTM_GetStat
.Ladx_tsvr184:
    .long	_ADXSJD_GetStat
.Ladx_tsvr186:
    .long	_ADXSJD_Start
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr189,r3
    mov.w	.Ladx_tsvr190,r0
    jsr	@r3
    mov.l	@(r0,r14),r4
    mov.l	.Ladx_tsvr191,r13
    cmp/eq	#1,r0
    bf.s	.Ladx_tsvr192
    mov	r0,r4
    mov	r14,r0
    add	#66,r0
    mov.w	@r0,r0
    cmp/eq	#-128,r0
    bf.s	.Ladx_tsvr193
    mov.l	@(12,r14),r4
    mov	#0,r6
    bra	.Ladx_tsvr194
    mov	r6,r5
.Ladx_tsvr193:
    mov	r14,r6
    add	#66,r6
    mov.w	@r6,r6
    mov	#0,r5
.Ladx_tsvr194:
    jsr	@r13
    nop
    bra	.Ladx_tsvr195
    nop
.Ladx_tsvr192:
    mov	r14,r0
    add	#66,r0
    mov.w	@r0,r0
    cmp/eq	#-128,r0
    bf.s	.Ladx_tsvr196
    mov	#0,r5
    bra	.Ladx_tsvr197
    mov	#-15,r6
.Ladx_tsvr196:
    mov	r14,r6
    add	#66,r6
    mov.w	@r6,r6
.Ladx_tsvr197:
    jsr	@r13
    mov.l	@(12,r14),r4
    mov	#68,r0
    mov.w	@(r0,r14),r0
    cmp/eq	#-128,r0
    bf.s	.Ladx_tsvr198
    mov	#1,r5
    bra	.Ladx_tsvr199
    mov	#15,r6
.Ladx_tsvr198:
    mov	#68,r0
    mov.w	@(r0,r14),r6
.Ladx_tsvr199:
    jsr	@r13
    mov.l	@(12,r14),r4
.Ladx_tsvr195:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXT_ExecHndl,.-_ADXT_ExecHndl

    .global adx_tsvr_extra0
    .type adx_tsvr_extra0,@function
// @verified - d
adx_tsvr_extra0:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-64,r15
    mov.w	.Ladx_tsvr190,r0
    mov	r4,r14
    mov.l	.Ladx_tsvr200,r3
    mov.l	@(r0,r14),r13
    jsr	@r3
    mov	r13,r4
    cmp/eq	#2,r0
    bt.s	.Ladx_tsvr201
    mov	r0,r4
    bra	.Ladx_tsvr202
    nop
.Ladx_tsvr201:
    mov.l	.Ladx_tsvr189,r3
    jsr	@r3
    mov	r13,r4
    mov	r0,r4
    mov.b	@(3,r14),r0
    cmp/gt	r0,r4
    bf	.Ladx_tsvr203
    mov.b	@(3,r14),r0
    mov	r15,r6
    mov.l	.Ladx_tsvr204,r3
    mov	#16,r7
    add	#32,r6
    jsr	@r3
    mov	r0,r5
    mov.l	.Ladx_tsvr205,r2
    mov	r15,r5
    mov.l	.Ladx_tsvr206,r4
    jsr	@r2
    add	#32,r5
    mov.l	.Ladx_tsvr207,r3
    jsr	@r3
    mov	r14,r4
    bra	.Ladx_tsvr202
    nop
.Ladx_tsvr190:
    .word	0x00a4
.Ladx_tsvr189:
    .long	adx_tsvr_extra37
.Ladx_tsvr191:
    .long	_ADXRNA_SetOutPan
.Ladx_tsvr200:
    .long	adx_tsvr_extra12
.Ladx_tsvr204:
    .long	_ADXERR_ItoA2
.Ladx_tsvr206:
    .long	.Ladx_tsvr_CSG+44
.Ladx_tsvr205:
    .long	_ADXERR_CallErrFunc2
.Ladx_tsvr207:
    .long	_ADXT_Stop
.Ladx_tsvr203:
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_tsvr208
    mov.l	.Ladx_tsvr209,r3
    mov.l	.Ladx_tsvr210,r5
    jsr	@r3
    mov.l	@(8,r14),r4
.Ladx_tsvr208:
    mov.l	.Ladx_tsvr211,r2
    jsr	@r2
    mov	r13,r4
    mov	#72,r0
    mov.l	.Ladx_tsvr212,r3
    mov.l	@(r0,r14),r1
    mov	#64,r4
    add	#64,r1
    jsr	@r3
    mov	r4,r0
    shll2	r0
    mov.l	.Ladx_tsvr213,r3
    mov	#72,r1
    shll2	r0
    add	r14,r1
    shll2	r0
    mov.l	r0,@r1
    mov	#72,r0
    mov.l	@(r0,r14),r5
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr211,r2
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr214,r3
    mov	r0,r12
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr215,r3
    mov.l	r0,@(12,r15)
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr216,r3
    mov.l	r0,@(8,r15)
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr217,r3
    mov.l	r0,@(20,r15)
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr218,r3
    mov.l	r0,@(24,r15)
    jsr	@r3
    mov	r13,r4
    mov	r15,r6
    mov.l	.Ladx_tsvr219,r3
    mov	r15,r5
    mov.l	r0,@(28,r15)
    add	#4,r6
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr220,r2
    mov	#0,r5
    jsr	@r2
    mov	r13,r4
    mov.l	r0,@(16,r15)
    mov.w	.Ladx_tsvr221,r0
    mov.l	@(12,r14),r4
    mov.l	@(r0,r14),r3
    add	#4,r0
    mov.l	r3,@(16,r4)
    mov.l	@(r0,r14),r2
    mov.l	.Ladx_tsvr222,r3
    mov.l	r2,@(20,r4)
    mov.l	@(20,r15),r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr223,r2
    mov	r12,r5
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr224,r3
    mov.l	@(12,r15),r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr225,r3
    mov.l	@(8,r15),r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr226,r3
    mov.l	@(24,r15),r5
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tsvr227,r3
    mov	#0,r5
    mov.l	@(16,r15),r6
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tsvr228,r3
    mov.l	@r15,r5
    mov.l	@(4,r15),r6
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tsvr229,r3
    mov.l	@(28,r15),r5
    jsr	@r3
    mov	r14,r4
    mov	#116,r0
    mov.l	@(r0,r14),r2
    tst	r2,r2
    bt	.Ladx_tsvr230
    mov.l	.Ladx_tsvr231,r3
    mov	r12,r5
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tsvr230:
    mov.l	.Ladx_tsvr232,r2
    mov	#1,r5
    jsr	@r2
    mov.l	@(12,r14),r4
    mov	#2,r0
    mov.b	r0,@(1,r14)
.Ladx_tsvr202:
    add	#64,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tsvr221:
    .word	0x00a8
    .word	0x0000
.Ladx_tsvr210:
    .long	0x7fffffff
.Ladx_tsvr209:
    .long	_ADXSTM_SetEos
.Ladx_tsvr211:
    .long	adx_tsvr_extra36
.Ladx_tsvr212:
    .long	__divls
.Ladx_tsvr213:
    .long	adx_tsvr_extra16
.Ladx_tsvr214:
    .long	adx_tsvr_extra37
.Ladx_tsvr215:
    .long	adx_tsvr_extra40
.Ladx_tsvr216:
    .long	adx_tsvr_extra38
.Ladx_tsvr217:
    .long	adx_tsvr_extra48
.Ladx_tsvr218:
    .long	adx_tsvr_extra49
.Ladx_tsvr219:
    .long	adx_tsvr_extra50
.Ladx_tsvr220:
    .long	adx_tsvr_extra51
.Ladx_tsvr222:
    .long	_ADXRNA_SetBitPerSmpl
.Ladx_tsvr223:
    .long	_ADXRNA_SetSfreq
.Ladx_tsvr224:
    .long	_ADXRNA_SetNumChan
.Ladx_tsvr225:
    .long	_ADXRNA_SetTotalNumSmpl
.Ladx_tsvr226:
    .long	_ADXT_SetOutVol
.Ladx_tsvr227:
    .long	_ADXT_SetOutPan
.Ladx_tsvr228:
    .long	_ADXT_SetFx
.Ladx_tsvr229:
    .long	_ADXT_SetDrctLvl
.Ladx_tsvr231:
    .long	_ADXAMP_SetSfreq
.Ladx_tsvr232:
    .long	_ADXRNA_SetTransSw
    .size adx_tsvr_extra0,.-adx_tsvr_extra0

    .global adx_tsvr_extra1
    .type adx_tsvr_extra1,@function
// @verified - d
adx_tsvr_extra1:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov.w	.Ladx_tsvr233,r0
    mov	r4,r14
    mov.l	.Ladx_tsvr234,r3
    mov.l	@(12,r14),r13
    mov.l	@(r0,r14),r12
    jsr	@r3
    mov	r13,r4
    mov.l	.Ladx_tsvr235,r3
    mov.l	r0,@r15
    jsr	@r3
    mov	r13,r4
    mov.l	r0,@(4,r15)
    mov	#72,r0
    mov.l	@r15,r2
    mov.l	@(r0,r14),r3
    cmp/ge	r3,r2
    bt	.Ladx_tsvr236
    mov.l	@(4,r15),r1
    mov	#32,r3
    cmp/gt	r3,r1
    bf	.Ladx_tsvr236
    mov.l	.Ladx_tsvr237,r1
    jsr	@r1
    mov	r12,r4
    cmp/eq	#3,r0
    bf	.Ladx_tsvr238
.Ladx_tsvr236:
    mov	#112,r0
    mov.b	@(r0,r14),r2
    tst	r2,r2
    bf	.Ladx_tsvr239
    mov	#114,r0
    mov.b	@(r0,r14),r1
    tst	r1,r1
    bf	.Ladx_tsvr240
    mov.l	.Ladx_tsvr241,r2
    mov	#1,r5
    jsr	@r2
    mov	r13,r4
    mov.l	.Ladx_tsvr242,r1
    mov	#0,r3
    mov.w	.Ladx_tsvr243,r0
    mov.l	r3,@(r0,r14)
    add	#4,r0
    mov.l	@r1,r2
    mov.l	r2,@(r0,r14)
.Ladx_tsvr240:
    mov	#3,r0
    mov.b	r0,@(1,r14)
.Ladx_tsvr239:
    mov	#113,r0
    mov	#1,r3
    mov.b	r3,@(r0,r14)
.Ladx_tsvr238:
    mov.l	.Ladx_tsvr237,r3
    jsr	@r3
    mov	r12,r4
    cmp/eq	#3,r0
    bf	.Ladx_tsvr244
    mov.l	.Ladx_tsvr245,r3
    jsr	@r3
    mov	r14,r4
    mov	r0,r12
    mov	#72,r0
    mov.l	@(r0,r14),r9
    mov	#0,r13
    mov.w	.Ladx_tsvr246,r11
    mul.l	r12,r9
    mov.l	.Ladx_tsvr247,r10
    sts	macl,r9
    shll	r9
    cmp/pl	r12
    bf.s	.Ladx_tsvr244
    add	r14,r11
.Ladx_tsvr248:
    mov.l	@r11+,r14
    mov	r15,r7
    mov	#0,r5
    mov	r9,r6
    mov.l	@r14,r3
    add	#8,r7
    mov.l	@(24,r3),r2
    jsr	@r2
    mov	r14,r4
    mov.l	@(12,r15),r6
    mov	#0,r5
    jsr	@r10
    mov.l	@(8,r15),r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(32,r3),r2
    add	#8,r6
    jsr	@r2
    mov	r14,r4
    add	#1,r13
    cmp/ge	r12,r13
    bf	.Ladx_tsvr248
.Ladx_tsvr244:
    add	#16,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tsvr233:
    .word	0x00a4
.Ladx_tsvr243:
    .word	0x009c
.Ladx_tsvr246:
    .word	0x00a8
    .word	0x0000
.Ladx_tsvr234:
    .long	_ADXRNA_GetNumData
.Ladx_tsvr235:
    .long	_ADXRNA_GetNumRoom
.Ladx_tsvr237:
    .long	adx_tsvr_extra12
.Ladx_tsvr241:
    .long	_ADXRNA_SetPlaySw
.Ladx_tsvr242:
    .long	_adxt_vsync_cnt
.Ladx_tsvr245:
    .long	_ADXT_GetNumChan
.Ladx_tsvr247:
    .long	_memset
    .size adx_tsvr_extra1,.-adx_tsvr_extra1

    .global adx_tsvr_extra2
    .type adx_tsvr_extra2,@function
// @verified - d
adx_tsvr_extra2:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov	r4,r13
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.w	.Ladx_tsvr249,r0
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr250,r3
    mov.l	@(r0,r13),r14
    jsr	@r3
    mov	r14,r4
    cmp/eq	#3,r0
    bf	.Ladx_tsvr251
    mov.l	.Ladx_tsvr252,r3
    jsr	@r3
    mov	r14,r4
    mov	r0,r12
    cmp/pl	r12
    mov	#0,r14
    bf.s	.Ladx_tsvr253
    mov	#32,r11
.Ladx_tsvr254:
    mov.w	.Ladx_tsvr255,r3
    mov	r14,r10
    shll2	r10
    add	r13,r3
    add	r3,r10
    mov.l	@r10,r10
    mov	#1,r5
    mov.l	@r10,r2
    mov.l	@(36,r2),r3
    jsr	@r3
    mov	r10,r4
    cmp/ge	r11,r0
    bt	.Ladx_tsvr253
    add	#1,r14
    cmp/ge	r12,r14
    bf	.Ladx_tsvr254
.Ladx_tsvr253:
    cmp/eq	r12,r14
    bf	.Ladx_tsvr251
    mov.l	.Ladx_tsvr256,r2
    mov	#0,r5
    jsr	@r2
    mov.l	@(12,r13),r4
    mov	#4,r0
    mov.b	r0,@(1,r13)
.Ladx_tsvr251:
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size adx_tsvr_extra2,.-adx_tsvr_extra2

    .global adx_tsvr_extra3
    .type adx_tsvr_extra3,@function
// @verified - d
adx_tsvr_extra3:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr257,r3
    jsr	@r3
    mov.l	@(12,r14),r4
    cmp/pl	r0
    bt	.Ladx_tsvr258
    mov.l	.Ladx_tsvr259,r3
    mov	#0,r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov	#5,r0
    mov.b	r0,@(1,r14)
.Ladx_tsvr258:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size adx_tsvr_extra3,.-adx_tsvr_extra3

    .global adx_tsvr_extra4
    .type adx_tsvr_extra4,@function
// @verified - d
adx_tsvr_extra4:
    rts
    nop
    .size adx_tsvr_extra4,.-adx_tsvr_extra4

    .global adx_tsvr_extra5
    .type adx_tsvr_extra5,@function
// @verified - d
adx_tsvr_extra5:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r4,r3
    mov	r15,r7
    mov	#1,r14
    mov.l	r4,@(4,r15)
    mov.l	@(20,r3),r2
    mov	#64,r6
    mov	r14,r5
    add	#8,r7
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(24,r3),r1
    jsr	@r1
    mov	r2,r4
    mov.l	@(12,r15),r2
    mov	#64,r3
    cmp/ge	r3,r2
    bt	.Ladx_tsvr260
.Ladx_tsvr261:
    bra	.Ladx_tsvr261
    nop
.Ladx_tsvr260:
    mov.l	@(8,r15),r4
    mov	#-8,r2
    mov.w	@r4,r5
    mov	r5,r3
    shad	r2,r3
    mov	r5,r1
    mov.l	.Ladx_tsvr262,r2
    shll8	r1
    extu.b	r3,r3
    mov	r3,r5
    and	r2,r1
    mov.l	.Ladx_tsvr263,r3
    or	r1,r5
    extu.w	r5,r5
    cmp/eq	r3,r5
    bf	.Ladx_tsvr264
    mov.b	@(4,r4),r0
    mov	r0,r4
    extu.b	r4,r0
    cmp/eq	#16,r0
    bt	.Ladx_tsvr265
.Ladx_tsvr264:
    mov	#0,r14
.Ladx_tsvr265:
    mov.l	@(4,r15),r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(20,r3),r2
    add	#8,r6
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(28,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	r14,r0
    add	#16,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_tsvr249:
    .word	0x00a4
.Ladx_tsvr255:
    .word	0x00a8
    .word	0x0000
.Ladx_tsvr250:
    .long	adx_tsvr_extra12
.Ladx_tsvr252:
    .long	adx_tsvr_extra37
.Ladx_tsvr256:
    .long	_ADXRNA_SetTransSw
.Ladx_tsvr257:
    .long	_ADXRNA_GetNumData
.Ladx_tsvr259:
    .long	_ADXRNA_SetPlaySw
.Ladx_tsvr262:
    .long	0x0000ff00
.Ladx_tsvr263:
    .long	0x00008000
    .size adx_tsvr_extra5,.-adx_tsvr_extra5

    .global adx_tsvr_extra6
    .type adx_tsvr_extra6,@function
// @verified - d
adx_tsvr_extra6:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.w	.Ladx_tsvr266,r0
    mov	r4,r14
    mov.l	.Ladx_tsvr267,r13
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Ladx_tsvr268
    mov.l	.Ladx_tsvr269,r3
    jsr	@r3
    nop
    mov.w	.Ladx_tsvr266,r0
    jsr	@r13
    mov.l	@(r0,r14),r4
    mov.w	.Ladx_tsvr266,r0
    jsr	@r13
    mov.l	@(r0,r14),r4
    mov.w	.Ladx_tsvr266,r0
    jsr	@r13
    mov.l	@(r0,r14),r4
    mov.w	.Ladx_tsvr266,r0
    jsr	@r13
    mov.l	@(r0,r14),r4
    mov.l	.Ladx_tsvr270,r3
    jsr	@r3
    nop
.Ladx_tsvr268:
    mov.b	@(1,r14),r0
    cmp/eq	#3,r0
    bf	.Ladx_tsvr271
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    bra	adx_tsvr_extra2
    mov.l	@r15+,r14
.Ladx_tsvr271:
    cmp/eq	#1,r0
    bf	.Ladx_tsvr272
    mov.l	@(20,r14),r2
    mov	#1,r5
    mov.l	r2,@r15
    mov.l	@r2,r3
    mov.l	@(36,r3),r1
    jsr	@r1
    mov	r2,r4
    mov	#64,r3
    cmp/ge	r3,r0
    bf	.Ladx_tsvr273
    bsr	adx_tsvr_extra5
    mov	r14,r4
    tst	r0,r0
    bt	.Ladx_tsvr274
    mov.w	.Ladx_tsvr266,r0
    mov.l	@(r0,r14),r2
    tst	r2,r2
    bf	.Ladx_tsvr275
    mov.l	.Ladx_tsvr276,r3
    mov.l	.Ladx_tsvr277,r4
    jsr	@r3
    nop
.Ladx_tsvr274:
    mov.w	.Ladx_tsvr278,r0
    mov	#0,r2
    bra	.Ladx_tsvr273
    mov.b	r2,@(r0,r14)
.Ladx_tsvr275:
    mov.l	.Ladx_tsvr279,r3
    jsr	@r3
    mov.l	@(r0,r14),r4
    tst	r0,r0
    bf	.Ladx_tsvr280
    mov.l	.Ladx_tsvr281,r3
    mov.w	.Ladx_tsvr266,r0
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tsvr280:
    mov.w	.Ladx_tsvr266,r0
    jsr	@r13
    mov.l	@(r0,r14),r4
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    bra	adx_tsvr_extra0
    mov.l	@r15+,r14
.Ladx_tsvr272:
    mov.b	@(1,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_tsvr282
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    bra	adx_tsvr_extra1
    mov.l	@r15+,r14
.Ladx_tsvr282:
    cmp/eq	#4,r0
    bf	.Ladx_tsvr283
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    bra	adx_tsvr_extra3
    mov.l	@r15+,r14
.Ladx_tsvr283:
    mov.b	@(1,r14),r0
    cmp/eq	#5,r0
    bf	.Ladx_tsvr273
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    bra	adx_tsvr_extra4
    mov.l	@r15+,r14
.Ladx_tsvr273:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tsvr266:
    .word	0x00a4
.Ladx_tsvr278:
    .word	0x0099
.Ladx_tsvr267:
    .long	adx_tsvr_extra21
.Ladx_tsvr269:
    .long	_ADXCRS_Lock
.Ladx_tsvr270:
    .long	_ADXCRS_Unlock
.Ladx_tsvr277:
    .long	.Ladx_tsvr_CSG+108
.Ladx_tsvr276:
    .long	_ADXERR_CallErrFunc1
.Ladx_tsvr279:
    .long	adx_tsvr_extra12
.Ladx_tsvr281:
    .long	adx_tsvr_extra17
    .size adx_tsvr_extra6,.-adx_tsvr_extra6

    .global adx_tsvr_extra7
    .type adx_tsvr_extra7,@function
// @verified - d
adx_tsvr_extra7:
    mov.w	.Ladx_tsvr284,r0
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.b	@(r0,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_tsvr285
    bsr	adx_tsvr_extra6
    mov	r14,r4
.Ladx_tsvr285:
    mov.w	.Ladx_tsvr284,r0
    mov.b	@(r0,r14),r3
    tst	r3,r3
    bf	.Ladx_tsvr286
    lds.l	@r15+,pr
    mov	r14,r4
    bra	_ADXT_ExecHndl
    mov.l	@r15+,r14
.Ladx_tsvr286:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_tsvr284:
    .word	0x0099
    .word	0x0000
    .size adx_tsvr_extra7,.-adx_tsvr_extra7

    .global _AHXSJD_Init
    .type _AHXSJD_Init,@function
// @verified - d
_AHXSJD_Init:
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr287,r3
    jsr	@r3
    nop
    mov.l	.Ladx_tsvr288,r4
    mov	#0,r5
    mov.l	.Ladx_tsvr289,r2
    mov.w	.Ladx_tsvr290,r6
    jmp	@r2
    lds.l	@r15+,pr
    .size _AHXSJD_Init,.-_AHXSJD_Init

    .global adx_tsvr_extra8
    .type adx_tsvr_extra8,@function
// @verified - d
adx_tsvr_extra8:
    sts.l	pr,@-r15
    mov.l	.Ladx_tsvr289,r3
    mov.l	.Ladx_tsvr288,r4
    mov.w	.Ladx_tsvr290,r6
    jsr	@r3
    mov	#0,r5
    mov.l	.Ladx_tsvr291,r2
    jmp	@r2
    lds.l	@r15+,pr
    .size adx_tsvr_extra8,.-adx_tsvr_extra8

    .global adx_tsvr_extra9
    .type adx_tsvr_extra9,@function
// @verified - d
adx_tsvr_extra9:
    mov.l	.Ladx_tsvr292,r3
    mov	#64,r0
    mov	#-1,r2
    mov	#0,r5
    mov.l	r5,@(48,r4)
    mov.l	r5,@(52,r4)
    mov.l	r5,@(56,r4)
    mov.l	r5,@(60,r4)
    mov.l	r3,@(r0,r4)
    mov	#68,r0
    mov.l	r2,@(r0,r4)
    mov	#72,r0
    mov.l	r5,@(r0,r4)
    mov	#76,r0
    mov.l	r5,@(r0,r4)
    mov	r5,r0
    rts
    mov.b	r0,@(7,r4)
    .size adx_tsvr_extra9,.-adx_tsvr_extra9

    .global adx_tsvr_extra10
    .type adx_tsvr_extra10,@function
// @verified - d
adx_tsvr_extra10:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	#0,r13
    mov.l	r4,@(4,r15)
    mov.l	r6,@r15
    mov	r5,r12
    mov.l	.Ladx_tsvr288,r6
    mov	#2,r5
    mov	r13,r4
.Ladx_tsvr293:
    mov	r4,r3
    shll	r3
    mov	r4,r2
    add	r2,r3
    shll2	r3
    shll2	r3
    shll	r3
    add	r6,r3
    mov.b	@(4,r3),r0
    tst	r0,r0
    bt	.Ladx_tsvr294
    add	#1,r4
    cmp/ge	r5,r4
    bf	.Ladx_tsvr293
.Ladx_tsvr294:
    mov	r4,r0
    cmp/eq	#2,r0
    bt	.Ladx_tsvr295
    mov	r4,r14
    shll	r14
    mov	r4,r3
    add	r3,r14
    shll2	r14
    mov.l	.Ladx_tsvr296,r3
    shll2	r14
    shll	r14
    add	r6,r14
    jsr	@r3
    mov.l	@(4,r15),r4
    mov	r0,r2
    tst	r2,r2
    bt.s	.Ladx_tsvr295
    mov.l	r0,@(8,r14)
    mov.l	.Ladx_tsvr297,r2
    jsr	@r2
    nop
    mov	r0,r3
    tst	r3,r3
    bf.s	.Ladx_tsvr298
    mov.l	r0,@r14
.Ladx_tsvr295:
    bra	.Ladx_tsvr299
    mov	#0,r0
.Ladx_tsvr298:
    mov	r12,r0
    mov	r13,r5
    cmp/pl	r12
    mov.b	r0,@(6,r14)
    mov.l	@(4,r15),r3
    mov.l	r3,@(12,r14)
    bf.s	.Ladx_tsvr300
    mov	r13,r4
.Ladx_tsvr301:
    mov.l	@r15,r0
    mov	r14,r3
    add	#16,r3
    mov.l	@(r0,r4),r2
    add	#1,r5
    add	r4,r3
    cmp/ge	r12,r5
    mov.l	r2,@r3
    bf.s	.Ladx_tsvr301
    add	#4,r4
.Ladx_tsvr300:
    mov	r13,r0
    mov.b	r0,@(5,r14)
    bsr	adx_tsvr_extra9
    mov	r14,r4
    mov	#80,r0
    mov.l	r13,@(r0,r14)
    mov	#84,r0
    mov.l	r13,@(r0,r14)
    mov	#88,r0
    mov.l	r13,@(r0,r14)
    mov	#92,r0
    mov.l	r13,@(r0,r14)
    mov	#1,r0
    mov.b	r0,@(4,r14)
    mov	r14,r0
.Ladx_tsvr299:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tsvr290:
    .word	0x00c0
.Ladx_tsvr287:
    .long	ahx_dec_extra16
.Ladx_tsvr288:
    .long	.Ladx_tsvr_BSG
.Ladx_tsvr289:
    .long	_memset
.Ladx_tsvr291:
    .long	ahx_dec_extra17
.Ladx_tsvr292:
    .long	0x7fffffff
.Ladx_tsvr296:
    .long	ahx_dec_extra2
.Ladx_tsvr297:
    .long	ahx_dec_extra18
    .size adx_tsvr_extra10,.-adx_tsvr_extra10

    .global adx_tsvr_extra11
    .type adx_tsvr_extra11,@function
// @verified - d
adx_tsvr_extra11:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    tst	r14,r14
    bt	.Ladx_tsvr302
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_tsvr303
    mov.l	.Ladx_tsvr304,r3
    jsr	@r3
    mov.l	@(8,r14),r4
.Ladx_tsvr303:
    mov.l	@r14,r2
    tst	r2,r2
    bt	.Ladx_tsvr305
    mov.l	.Ladx_tsvr306,r3
    jsr	@r3
    mov.l	@r14,r4
.Ladx_tsvr305:
    mov.l	.Ladx_tsvr307,r2
    jsr	@r2
    nop
    mov.l	.Ladx_tsvr308,r3
    mov	#0,r5
    mov	#96,r6
    jsr	@r3
    mov	r14,r4
    lds.l	@r15+,pr
    mov.l	.Ladx_tsvr309,r2
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tsvr302:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size adx_tsvr_extra11,.-adx_tsvr_extra11

    .global adx_tsvr_extra12
    .type adx_tsvr_extra12,@function
// @verified - d
adx_tsvr_extra12:
    rts
    mov.b	@(5,r4),r0
    .size adx_tsvr_extra12,.-adx_tsvr_extra12

    .global adx_tsvr_extra13
    .type adx_tsvr_extra13,@function
// @verified - d
adx_tsvr_extra13:
    rts
    mov.b	@(6,r4),r0
    .size adx_tsvr_extra13,.-adx_tsvr_extra13

    .global adx_tsvr_extra14
    .type adx_tsvr_extra14,@function
// @verified - d
adx_tsvr_extra14:
    rts
    mov.l	r5,@(12,r4)
    .size adx_tsvr_extra14,.-adx_tsvr_extra14

    .global adx_tsvr_extra15
    .type adx_tsvr_extra15,@function
// @verified - d
adx_tsvr_extra15:
    mov	r4,r3
    add	#16,r3
    shll2	r5
    add	r3,r5
    rts
    mov.l	r6,@r5
    .size adx_tsvr_extra15,.-adx_tsvr_extra15

    .global adx_tsvr_extra16
    .type adx_tsvr_extra16,@function
// @verified - d
adx_tsvr_extra16:
    mov	#64,r0
    rts
    mov.l	r5,@(r0,r4)
    .size adx_tsvr_extra16,.-adx_tsvr_extra16

    .global adx_tsvr_extra17
    .type adx_tsvr_extra17,@function
// @verified - d
adx_tsvr_extra17:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    bsr	adx_tsvr_extra9
    mov	r4,r14
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_tsvr310
    mov.l	.Ladx_tsvr304,r3
    jsr	@r3
    mov.l	@(8,r14),r4
.Ladx_tsvr310:
    mov.l	.Ladx_tsvr311,r2
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tsvr312,r3
    mov	r0,r5
    mov.l	r0,@(8,r14)
    jsr	@r3
    mov.l	@r14,r4
    mov	#1,r0
    mov.b	r0,@(5,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size adx_tsvr_extra17,.-adx_tsvr_extra17

    .global adx_tsvr_extra18
    .type adx_tsvr_extra18,@function
// @verified - d
adx_tsvr_extra18:
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_tsvr313,r3
    mov.l	r4,@r15
    jsr	@r3
    mov.l	@r4,r4
    mov.l	@r15,r2
    mov	#0,r0
    mov.b	r0,@(5,r2)
    add	#4,r15
    lds.l	@r15+,pr
    rts
    nop
    .size adx_tsvr_extra18,.-adx_tsvr_extra18

    .global adx_tsvr_extra19
    .type adx_tsvr_extra19,@function
// @verified - d
adx_tsvr_extra19:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.l	@(12,r14),r3
    mov	#1,r5
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(36,r2),r1
    jsr	@r1
    mov	r3,r4
    mov	#36,r3
    cmp/ge	r3,r0
    bf	.Ladx_tsvr314
    mov.l	.Ladx_tsvr315,r3
    jsr	@r3
    mov.l	@r14,r4
    mov.l	.Ladx_tsvr316,r2
    jsr	@r2
    mov.l	@r14,r4
    mov	#1,r0
    mov.b	r0,@(7,r14)
    mov	#2,r0
    mov.b	r0,@(5,r14)
.Ladx_tsvr314:
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size adx_tsvr_extra19,.-adx_tsvr_extra19

    .global adx_tsvr_extra20
    .type adx_tsvr_extra20,@function
// @verified - d
adx_tsvr_extra20:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-56,r15
    mov	r4,r14
    mov	r4,r3
    mov.l	@r14,r10
    add	#16,r3
    mov.l	@(12,r14),r13
    mov.l	r3,@(4,r15)
    mov.b	@(7,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_tsvr317
    mov.l	@r13,r2
    mov	#1,r5
    mov.l	@(36,r2),r3
    jsr	@r3
    mov	r13,r4
    tst	r0,r0
    bf	.Ladx_tsvr317
    mov.l	.Ladx_tsvr318,r3
    jsr	@r3
    mov.l	@(8,r14),r4
    cmp/eq	#1,r0
    bt	.Ladx_tsvr319
.Ladx_tsvr317:
    bsr	adx_tsvr_extra39
    mov	r14,r4
    mov	r0,r11
    bsr	adx_tsvr_extra38
    mov	r14,r4
    cmp/pz	r0
    bt	.Ladx_tsvr320
    add	#7,r0
.Ladx_tsvr320:
    shar	r0
    shar	r0
    shar	r0
    mov	#0,r5
    mov.l	r0,@(8,r15)
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	@r1,r1
    mov.l	@(36,r1),r1
    jsr	@r1
    mov.l	@r15,r4
    mov.l	.Ladx_tsvr321,r3
    mov	r0,r1
    jsr	@r3
    mov.l	@(8,r15),r0
    mov	r0,r4
    cmp/ge	r11,r4
    bt	.Ladx_tsvr322
    bra	.Ladx_tsvr323
    nop
.Ladx_tsvr322:
    mov.l	.Ladx_tsvr324,r2
    mov.l	.Ladx_tsvr325,r9
    mov.l	.Ladx_tsvr326,r8
    jsr	@r2
    mov	r10,r4
    tst	r0,r0
    bt	.Ladx_tsvr327
    jsr	@r9
    nop
    mov.l	.Ladx_tsvr316,r2
    mov.l	r0,@(8,r8)
    jsr	@r2
    mov	r10,r4
    cmp/eq	#1,r0
    bf	.Ladx_tsvr328
.Ladx_tsvr319:
    mov	#3,r0
    bra	.Ladx_tsvr323
    mov.b	r0,@(5,r14)
.Ladx_tsvr328:
    jsr	@r9
    nop
    mov.l	r0,@(12,r8)
.Ladx_tsvr327:
    bsr	adx_tsvr_extra37
    mov	r14,r4
    mov.l	.Ladx_tsvr308,r2
    mov	r15,r4
    mov	#0,r5
    mov	r0,r12
    mov	#16,r6
    jsr	@r2
    add	#40,r4
    mov	#0,r3
    mov	r15,r13
    mov.l	r3,@r15
    cmp/pl	r12
    mov.l	@(4,r15),r3
    add	#40,r13
    mov.l	r3,@(20,r15)
    mov.l	r3,@(12,r15)
    mov.l	@(8,r15),r2
    mul.l	r11,r2
    sts	macl,r2
    bf.s	.Ladx_tsvr329
    mov.l	r2,@(16,r15)
.Ladx_tsvr330:
    mov.l	@(12,r15),r3
    mov	#0,r5
    mov	r13,r7
    add	#4,r3
    mov.l	r3,@(12,r15)
    add	#-4,r3
    mov.l	@r3,r2
    mov.l	r2,@(4,r15)
    mov.l	@r2,r3
    mov.l	@(16,r15),r6
    mov.l	@(24,r3),r1
    jsr	@r1
    mov	r2,r4
    mov.l	@r15,r3
    add	#1,r3
    cmp/ge	r12,r3
    mov.l	r3,@r15
    bf.s	.Ladx_tsvr330
    add	#8,r13
.Ladx_tsvr329:
    mov	r15,r4
    add	#40,r4
    mov.l	@r4,r3
    mov.l	r3,@r15
    mov.l	@(48,r15),r2
    mov.l	r2,@(4,r15)
    mov.l	@(4,r4),r3
    shlr	r3
    cmp/eq	r11,r3
    bt	.Ladx_tsvr331
.Ladx_tsvr332:
    bra	.Ladx_tsvr332
    nop
    .word	0x0000
.Ladx_tsvr304:
    .long	ahx_dec_extra3
.Ladx_tsvr306:
    .long	ahx_dec_extra19
.Ladx_tsvr307:
    .long	ahx_dec_extra14
.Ladx_tsvr308:
    .long	_memset
.Ladx_tsvr309:
    .long	ahx_dec_extra15
.Ladx_tsvr311:
    .long	ahx_dec_extra2
.Ladx_tsvr312:
    .long	ahx_dec_extra21
.Ladx_tsvr313:
    .long	ahx_dec_extra20
.Ladx_tsvr315:
    .long	ahx_dec_extra22
.Ladx_tsvr316:
    .long	ahx_dec_extra23
.Ladx_tsvr318:
    .long	ahx_dec_extra10
.Ladx_tsvr321:
    .long	__divls
.Ladx_tsvr326:
    .long	.Ladx_tsvr_BSG+192
.Ladx_tsvr325:
    .long	ahx_dec_entry0
.Ladx_tsvr324:
    .long	ahx_dec_extra24
.Ladx_tsvr331:
    jsr	@r9
    nop
    mov.l	.Ladx_tsvr333,r3
    mov	r11,r7
    mov.l	r0,@r8
    mov.l	@r15,r5
    mov.l	@(4,r15),r6
    jsr	@r3
    mov	r10,r4
    jsr	@r9
    mov.l	r0,@r15
    mov	#0,r9
    cmp/pl	r12
    mov	r9,r13
    mov.l	r0,@(4,r8)
    mov.l	@r15,r3
    mov.l	@(8,r15),r2
    mov.l	@(20,r15),r10
    mul.l	r3,r2
    sts	macl,r3
    bf.s	.Ladx_tsvr334
    mov.l	r3,@(4,r15)
.Ladx_tsvr335:
    mov	r15,r11
    mov	r15,r8
    add	#40,r11
    mov.l	@(4,r15),r5
    add	#24,r8
    mov.l	.Ladx_tsvr336,r3
    add	r13,r11
    add	r13,r8
    mov	r11,r6
    mov	r8,r7
    jsr	@r3
    mov	r11,r4
    mov.l	@r10,r2
    mov	#1,r5
    mov	r11,r6
    mov.l	r2,@(8,r15)
    mov.l	@r2,r3
    mov.l	@(32,r3),r1
    jsr	@r1
    mov	r2,r4
    mov.l	@r10+,r11
    mov	#0,r5
    mov	r8,r6
    mov.l	@r11,r3
    mov.l	@(28,r3),r2
    jsr	@r2
    mov	r11,r4
    add	#1,r9
    cmp/ge	r12,r9
    bf.s	.Ladx_tsvr335
    add	#8,r13
.Ladx_tsvr334:
    mov.l	@(52,r14),r3
    mov.l	@r15,r13
    mov.l	.Ladx_tsvr337,r2
    add	r13,r3
    mov.l	r3,@(52,r14)
    jsr	@r2
    mov.l	@(8,r14),r4
    add	#7,r0
    cmp/pz	r0
    bt	.Ladx_tsvr338
    add	#7,r0
.Ladx_tsvr338:
    shar	r0
    shar	r0
    shar	r0
    mov.l	r0,@(56,r14)
    mov	#72,r0
    mov.l	@(60,r14),r2
    add	r13,r2
    mov.l	r2,@(60,r14)
    mov.l	@(r0,r14),r3
    add	r13,r3
    mov.l	r3,@(r0,r14)
    mov	#68,r0
    mov.l	@(r0,r14),r2
    cmp/pz	r2
    bf	.Ladx_tsvr323
    mov.l	@(r0,r14),r1
    mov	#72,r0
    mov.l	@(r0,r14),r3
    cmp/ge	r1,r3
    bf	.Ladx_tsvr323
    mov	#80,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Ladx_tsvr323
    mov.l	@(r0,r14),r2
    mov	#84,r0
    jsr	@r2
    mov.l	@(r0,r14),r4
.Ladx_tsvr323:
    add	#56,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size adx_tsvr_extra20,.-adx_tsvr_extra20

    .global adx_tsvr_extra21
    .type adx_tsvr_extra21,@function
// @verified - d
adx_tsvr_extra21:
    mov.b	@(5,r4),r0
    cmp/eq	#2,r0
    bf	.Ladx_tsvr339
    bra	adx_tsvr_extra20
    nop
.Ladx_tsvr339:
    mov.b	@(5,r4),r0
    cmp/eq	#1,r0
    bf	.Ladx_tsvr340
    bra	adx_tsvr_extra19
    nop
.Ladx_tsvr340:
    rts
    nop
    .size adx_tsvr_extra21,.-adx_tsvr_extra21

    .global adx_tsvr_extra22
    .type adx_tsvr_extra22,@function
// @verified - d
adx_tsvr_extra22:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.w	.Ladx_tsvr341,r13
    mov.l	.Ladx_tsvr342,r4
    sts.l	pr,@-r15
    add	r4,r13
    mov	r4,r14
.Ladx_tsvr343:
    mov	r14,r4
    mov.b	@(4,r4),r0
    cmp/eq	#1,r0
    bf	.Ladx_tsvr344
    bsr	adx_tsvr_extra21
    nop
.Ladx_tsvr344:
    add	#96,r14
    cmp/hs	r13,r14
    bf	.Ladx_tsvr343
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size adx_tsvr_extra22,.-adx_tsvr_extra22

    .global adx_tsvr_extra23
    .type adx_tsvr_extra23,@function
// @verified - d
adx_tsvr_extra23:
    rts
    mov.l	@(56,r4),r0
    .size adx_tsvr_extra23,.-adx_tsvr_extra23

    .global adx_tsvr_extra24
    .type adx_tsvr_extra24,@function
// @verified - d
adx_tsvr_extra24:
    rts
    mov.l	@(52,r4),r0
    .size adx_tsvr_extra24,.-adx_tsvr_extra24

    .global adx_tsvr_extra25
    .type adx_tsvr_extra25,@function
// @verified - d
adx_tsvr_extra25:
    rts
    mov.l	r5,@(60,r4)
    .size adx_tsvr_extra25,.-adx_tsvr_extra25

    .global adx_tsvr_extra26
    .type adx_tsvr_extra26,@function
// @verified - d
adx_tsvr_extra26:
    rts
    mov.l	@(60,r4),r0
    .size adx_tsvr_extra26,.-adx_tsvr_extra26

    .global adx_tsvr_extra27
    .type adx_tsvr_extra27,@function
// @verified - d
adx_tsvr_extra27:
    mov	#88,r0
    mov.l	r5,@(r0,r4)
    mov	#92,r0
    rts
    mov.l	r6,@(r0,r4)
    .size adx_tsvr_extra27,.-adx_tsvr_extra27

    .global adx_tsvr_extra28
    .type adx_tsvr_extra28,@function
// @verified - d
adx_tsvr_extra28:
    mov	#80,r0
    mov.l	r5,@(r0,r4)
    mov	#84,r0
    rts
    mov.l	r6,@(r0,r4)
    .size adx_tsvr_extra28,.-adx_tsvr_extra28

    .global adx_tsvr_extra29
    .type adx_tsvr_extra29,@function
// @verified - d
adx_tsvr_extra29:
    mov	#68,r0
    rts
    mov.l	r5,@(r0,r4)
    .size adx_tsvr_extra29,.-adx_tsvr_extra29

    .global adx_tsvr_extra30
    .type adx_tsvr_extra30,@function
// @verified - d
adx_tsvr_extra30:
    mov	#68,r0
    rts
    mov.l	@(r0,r4),r0
    .size adx_tsvr_extra30,.-adx_tsvr_extra30

    .global adx_tsvr_extra31
    .type adx_tsvr_extra31,@function
// @verified - d
adx_tsvr_extra31:
    mov	#72,r0
    rts
    mov.l	r5,@(r0,r4)
    .size adx_tsvr_extra31,.-adx_tsvr_extra31

    .global adx_tsvr_extra32
    .type adx_tsvr_extra32,@function
// @verified - d
adx_tsvr_extra32:
    mov	#72,r0
    rts
    mov.l	@(r0,r4),r0
    .size adx_tsvr_extra32,.-adx_tsvr_extra32

    .global adx_tsvr_extra33
    .type adx_tsvr_extra33,@function
// @verified - d
adx_tsvr_extra33:
    mov	#76,r0
    rts
    mov.l	r5,@(r0,r4)
.Ladx_tsvr341:
    .word	0x00c0
.Ladx_tsvr333:
    .long	ahx_dec_extra25
.Ladx_tsvr336:
    .long	_SJ_SplitChunk
.Ladx_tsvr337:
    .long	ahx_dec_extra9
.Ladx_tsvr342:
    .long	.Ladx_tsvr_BSG
    .size adx_tsvr_extra33,.-adx_tsvr_extra33

    .global adx_tsvr_extra34
    .type adx_tsvr_extra34,@function
// @verified - d
adx_tsvr_extra34:
    mov	#76,r0
    rts
    mov.l	@(r0,r4),r0
    .size adx_tsvr_extra34,.-adx_tsvr_extra34

    .global adx_tsvr_extra35
    .type adx_tsvr_extra35,@function
// @verified - d
adx_tsvr_extra35:
    rts
    mov	#0,r0
    .size adx_tsvr_extra35,.-adx_tsvr_extra35

    .global adx_tsvr_extra36
    .type adx_tsvr_extra36,@function
// @verified - d
adx_tsvr_extra36:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr345,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra36,.-adx_tsvr_extra36

    .global adx_tsvr_extra37
    .type adx_tsvr_extra37,@function
// @verified - d
adx_tsvr_extra37:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr346,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra37,.-adx_tsvr_extra37

    .global adx_tsvr_extra38
    .type adx_tsvr_extra38,@function
// @verified - d
adx_tsvr_extra38:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr347,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra38,.-adx_tsvr_extra38

    .global adx_tsvr_extra39
    .type adx_tsvr_extra39,@function
// @verified - d
adx_tsvr_extra39:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr348,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra39,.-adx_tsvr_extra39

    .global adx_tsvr_extra40
    .type adx_tsvr_extra40,@function
// @verified - d
adx_tsvr_extra40:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr349,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra40,.-adx_tsvr_extra40

    .global adx_tsvr_extra41
    .type adx_tsvr_extra41,@function
// @verified - d
adx_tsvr_extra41:
    rts
    mov	#0,r0
    .size adx_tsvr_extra41,.-adx_tsvr_extra41

    .global adx_tsvr_extra42
    .type adx_tsvr_extra42,@function
// @verified - d
adx_tsvr_extra42:
    rts
    mov	#0,r0
    .size adx_tsvr_extra42,.-adx_tsvr_extra42

    .global adx_tsvr_extra43
    .type adx_tsvr_extra43,@function
// @verified - d
adx_tsvr_extra43:
    rts
    mov	#0,r0
    .size adx_tsvr_extra43,.-adx_tsvr_extra43

    .global adx_tsvr_extra44
    .type adx_tsvr_extra44,@function
// @verified - d
adx_tsvr_extra44:
    rts
    mov	#0,r0
    .size adx_tsvr_extra44,.-adx_tsvr_extra44

    .global adx_tsvr_extra45
    .type adx_tsvr_extra45,@function
// @verified - d
adx_tsvr_extra45:
    rts
    mov	#0,r0
    .size adx_tsvr_extra45,.-adx_tsvr_extra45

    .global adx_tsvr_extra46
    .type adx_tsvr_extra46,@function
// @verified - d
adx_tsvr_extra46:
    rts
    mov	#0,r0
    .size adx_tsvr_extra46,.-adx_tsvr_extra46

    .global adx_tsvr_extra47
    .type adx_tsvr_extra47,@function
// @verified - d
adx_tsvr_extra47:
    rts
    mov	#0,r0
    .size adx_tsvr_extra47,.-adx_tsvr_extra47

    .global adx_tsvr_extra48
    .type adx_tsvr_extra48,@function
// @verified - d
adx_tsvr_extra48:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr350,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra48,.-adx_tsvr_extra48

    .global adx_tsvr_extra49
    .type adx_tsvr_extra49,@function
// @verified - d
adx_tsvr_extra49:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr351,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra49,.-adx_tsvr_extra49

    .global adx_tsvr_extra50
    .type adx_tsvr_extra50,@function
// @verified - d
adx_tsvr_extra50:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr352,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .size adx_tsvr_extra50,.-adx_tsvr_extra50

    .global adx_tsvr_extra51
    .type adx_tsvr_extra51,@function
// @verified - d
adx_tsvr_extra51:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tsvr353,r3
    mov.l	@r4,r4
    jmp	@r3
    add	#4,r15
    .word	0x0000
.Ladx_tsvr345:
    .long	ahx_dec_extra26
.Ladx_tsvr346:
    .long	ahx_dec_extra27
.Ladx_tsvr347:
    .long	ahx_dec_extra28
.Ladx_tsvr348:
    .long	ahx_dec_extra29
.Ladx_tsvr349:
    .long	ahx_dec_entry1
.Ladx_tsvr350:
    .long	ahx_dec_extra31
.Ladx_tsvr351:
    .long	ahx_dec_extra32
.Ladx_tsvr352:
    .long	ahx_dec_extra33
.Ladx_tsvr353:
    .long	ahx_dec_extra34
    .size adx_tsvr_extra51,.-adx_tsvr_extra51

    .section .rodata.adx_tsvr,"a",@progbits
    .align 2
.Ladx_tsvr_CSG:
    .asciz	"E8101201 adxt_trap_entry: not enough data"
    .byte	0x00,0x00
    .asciz	"E9081001 adxt_stat_decinfo: can't play this number of channels"
    .byte	0x00
    .asciz	"E0122801 ADXT_ExecHndlAhx: can't play AHX data by this handle"
    .byte	0x00,0x00
    .asciz	"\nAHXSJD Ver.1.00C Build:Mar 19 2001 17:47:22\n"
    .byte	0x00,0x00

    .section .data.adx_tsvr,"aw",@progbits
    .align 2
.Ladx_tsvr_DSG:
    .byte	0x00,0x00,0x00,0x00
    .long	.Ladx_tsvr_CSG+172

    .section .bss.adx_tsvr,"aw",@nobits
    .align 2
.Ladx_tsvr_BSG:
    .space	208

#endif
