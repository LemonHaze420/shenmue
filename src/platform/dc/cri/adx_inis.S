#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.adx_inis,"ax",@progbits
    .align 2
    .global _ADXT_ConfigVsyncSvr
    .type _ADXT_ConfigVsyncSvr,@function
// @verified - d
_ADXT_ConfigVsyncSvr:
    mov.l	.Ladx_inis0,r3
    rts
    mov.l	r4,@r3
    .size _ADXT_ConfigVsyncSvr,.-_ADXT_ConfigVsyncSvr

    .global _adxini_rnaerr_cbfn
    .type _adxini_rnaerr_cbfn,@function
// @verified - d
_adxini_rnaerr_cbfn:
    mov.l	.Ladx_inis1,r3
    mov	r5,r4
    mov.l	r5,@-r15
    jmp	@r3
    add	#4,r15
    .size _adxini_rnaerr_cbfn,.-_adxini_rnaerr_cbfn

    .global _ADXT_VsyncProc
    .type _ADXT_VsyncProc,@function
// @verified - d
_ADXT_VsyncProc:
    mov.l	.Ladx_inis2,r4
    mov.l	.Ladx_inis3,r2
    mov.l	@r4,r3
    add	#1,r3
    jmp	@r2
    mov.l	r3,@r4
    .size _ADXT_VsyncProc,.-_ADXT_VsyncProc

    .global _ADXT_Init
    .type _ADXT_Init,@function
// @verified - d
_ADXT_Init:
    mov.l	r14,@-r15
    mov.l	.Ladx_inis4,r14
    sts.l	pr,@-r15
    mov.l	@r14,r3
    tst	r3,r3
    bf	.Ladx_inis5
    mov.l	.Ladx_inis6,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis7,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis8,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis9,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis10,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis11,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis12,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis13,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis14,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis15,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis16,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis17,r2
    mov.l	.Ladx_inis18,r4
    jsr	@r2
    mov	#0,r5
    mov.l	.Ladx_inis19,r3
    mov.l	.Ladx_inis20,r4
    mov.w	.Ladx_inis21,r6
    jsr	@r3
    mov	#0,r5
    mov.l	.Ladx_inis22,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis0,r3
    mov.l	@r3,r0
    cmp/eq	#1,r0
    bf	.Ladx_inis23
    mov.w	.Ladx_inis24,r4
    mov	#0,r7
    mov.l	.Ladx_inis25,r1
    mov.l	.Ladx_inis26,r5
    jsr	@r1
    mov	#112,r6
    mov.l	.Ladx_inis27,r3
    mov.l	r0,@r3
.Ladx_inis23:
    mov.l	.Ladx_inis28,r3
    mov	#0,r2
    mov.l	.Ladx_inis2,r1
    jsr	@r3
    mov.l	r2,@r1
.Ladx_inis5:
    mov.l	@r14,r0
    add	#1,r0
    mov.l	r0,@r14
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXT_Init,.-_ADXT_Init

    .global _ADXT_ResetLibrary
    .type _ADXT_ResetLibrary,@function
// @verified - d
_ADXT_ResetLibrary:
    mov.l	.Ladx_inis4,r2
    mov	#0,r3
    bra	_ADXT_Init
    mov.l	r3,@r2
.Ladx_inis21:
    .word	0x0580
.Ladx_inis24:
    .word	0x0900
.Ladx_inis0:
    .long	.Ladx_inis_DSG+1432
.Ladx_inis1:
    .long	_ADXERR_CallErrFunc1
.Ladx_inis2:
    .long	.Ladx_inis_DSG+1436
.Ladx_inis3:
    .long	_ADXT_ExecServer
.Ladx_inis4:
    .long	.Ladx_inis_DSG+1428
.Ladx_inis6:
    .long	_ADXCRS_Init
.Ladx_inis7:
    .long	_ADXCRS_Lock
.Ladx_inis8:
    .long	_SJUNI_Init
.Ladx_inis9:
    .long	_SJRBF_Init
.Ladx_inis10:
    .long	_SJMEM_Init
.Ladx_inis11:
    .long	_ADXERR_Init
.Ladx_inis12:
    .long	_ADXSTM_Init
.Ladx_inis13:
    .long	_ADXSJD_Init
.Ladx_inis14:
    .long	_ADXF_Init
.Ladx_inis15:
    .long	_ADXRNA_Init
.Ladx_inis16:
    .long	_AHXSJD_Init
.Ladx_inis18:
    .long	_adxini_rnaerr_cbfn
.Ladx_inis17:
    .long	_mwRnaEntryErrFunc
.Ladx_inis20:
    .long	.Ladx_inis_DSG+16
.Ladx_inis19:
    .long	_memset
.Ladx_inis22:
    .long	_LSC_Init
.Ladx_inis26:
    .long	_ADXT_VsyncProc
.Ladx_inis25:
    .long	_syChainAddHandler
.Ladx_inis27:
    .long	.Ladx_inis_DSG+1424
.Ladx_inis28:
    .long	_ADXCRS_Unlock
    .size _ADXT_ResetLibrary,.-_ADXT_ResetLibrary

    .global _ADXT_Finish
    .type _ADXT_Finish,@function
// @verified - d
_ADXT_Finish:
    mov.l	.Ladx_inis29,r4
    sts.l	pr,@-r15
    mov.l	@r4,r3
    add	#-1,r3
    mov	r3,r2
    tst	r2,r2
    bf.s	.Ladx_inis30
    mov.l	r3,@r4
    mov.l	.Ladx_inis31,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis32,r1
    mov.l	@r1,r4
    tst	r4,r4
    bt	.Ladx_inis33
    mov.l	.Ladx_inis34,r2
    jsr	@r2
    nop
    mov.l	.Ladx_inis32,r2
    mov	#0,r3
    mov.l	r3,@r2
.Ladx_inis33:
    mov.l	.Ladx_inis35,r1
    jsr	@r1
    nop
    mov.l	.Ladx_inis36,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis37,r1
    jsr	@r1
    nop
    mov.l	.Ladx_inis31,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis38,r1
    jsr	@r1
    nop
    mov.l	.Ladx_inis39,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis40,r1
    jsr	@r1
    nop
    mov.l	.Ladx_inis41,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis42,r1
    jsr	@r1
    nop
    mov.l	.Ladx_inis43,r3
    jsr	@r3
    nop
    mov.l	.Ladx_inis44,r1
    jsr	@r1
    nop
    mov.l	.Ladx_inis36,r3
    jmp	@r3
    lds.l	@r15+,pr
.Ladx_inis30:
    lds.l	@r15+,pr
    rts
    nop
.Ladx_inis29:
    .long	.Ladx_inis_DSG+1428
.Ladx_inis31:
    .long	_ADXCRS_Lock
.Ladx_inis32:
    .long	.Ladx_inis_DSG+1424
.Ladx_inis34:
    .long	_syChainDeleteHandler
.Ladx_inis35:
    .long	_LSC_Finish
.Ladx_inis36:
    .long	_ADXCRS_Unlock
.Ladx_inis37:
    .long	_ADXRNA_Finish
.Ladx_inis38:
    .long	_ADXF_Finish
.Ladx_inis39:
    .long	_ADXSJD_Finish
.Ladx_inis40:
    .long	_ADXSTM_Finish
.Ladx_inis41:
    .long	_ADXERR_Finish
.Ladx_inis42:
    .long	_SJMEM_Finish
.Ladx_inis43:
    .long	_SJRBF_Finish
.Ladx_inis44:
    .long	_SJUNI_Finish
    .size _ADXT_Finish,.-_ADXT_Finish

    .section .data.adx_inis,"aw",@progbits
    .align 2
.Ladx_inis_DSG:
    .global _adxt_obj_mark
_adxt_obj_mark:
    .asciz	"MARK:adxt_obj"
    .byte	0x00,0x00
    .global _adxt_obj
_adxt_obj:
    .space	1408
    .global _adxt_chain
_adxt_chain:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_init_cnt
_adxt_init_cnt:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_vsync_svr_flag
_adxt_vsync_svr_flag:
    .byte	0x01,0x00,0x00,0x00
    .global _adxt_vsync_cnt
_adxt_vsync_cnt:
    .byte	0x00,0x00,0x00,0x00

#endif
