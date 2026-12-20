#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.adx_stm,"ax",@progbits
    .align 2
    .global _ADXT_SetupRtimeNumStm
    .type _ADXT_SetupRtimeNumStm,@function
// @verified - d
_ADXT_SetupRtimeNumStm:
    mov.l	.Ladx_stm0,r3
    rts
    mov.l	r4,@r3
    .size _ADXT_SetupRtimeNumStm,.-_ADXT_SetupRtimeNumStm

    .global _ADXT_SetupNrmlNumStm
    .type _ADXT_SetupNrmlNumStm,@function
// @verified - d
_ADXT_SetupNrmlNumStm:
    mov.l	.Ladx_stm1,r3
    mov	#32,r2
    mov.l	.Ladx_stm2,r1
    sub	r4,r2
    mov.l	r2,@r3
    rts
    mov.l	r4,@r1
    .size _ADXT_SetupNrmlNumStm,.-_ADXT_SetupNrmlNumStm

    .global _ADXSTM_Init
    .type _ADXSTM_Init,@function
// @verified - d
_ADXSTM_Init:
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_stm3,r3
    jsr	@r3
    nop
    mov.l	.Ladx_stm4,r4
    mov	#0,r6
    mov.l	.Ladx_stm5,r3
    mov.l	.Ladx_stm6,r5
    jsr	@r3
    mov.l	r4,@r15
    mov.l	.Ladx_stm7,r3
    jsr	@r3
    mov.l	@r15,r4
    mov.l	.Ladx_stm8,r2
    mov.l	.Ladx_stm9,r4
    mov.w	.Ladx_stm10,r6
    jsr	@r2
    mov	#0,r5
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#1,r0
    .size _ADXSTM_Init,.-_ADXSTM_Init

    .global _ADXSTM_Reset
    .type _ADXSTM_Reset,@function
// @verified - d
_ADXSTM_Reset:
    rts
    nop
    .size _ADXSTM_Reset,.-_ADXSTM_Reset

    .global _ADXSTM_Finish
    .type _ADXSTM_Finish,@function
// @verified - d
_ADXSTM_Finish:
    mov.l	.Ladx_stm11,r3
    jmp	@r3
    nop
    .size _ADXSTM_Finish,.-_ADXSTM_Finish

    .global _ADXSTMF_SetupHandleMember
    .type _ADXSTMF_SetupHandleMember,@function
// @verified - d
_ADXSTMF_SetupHandleMember:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    mov	#1,r0
    sts.l	pr,@-r15
    mov.w	.Ladx_stm12,r2
    mov.l	@(12,r15),r13
    mov.b	r0,@(1,r14)
    mov	#0,r0
    mov.b	r0,@(2,r14)
    mov	r0,r3
    mov.w	.Ladx_stm13,r3
    mov.l	r13,@(4,r14)
    mov.l	r5,@(8,r14)
    mov.l	r0,@(12,r14)
    mov.l	r6,@(16,r14)
    mov.l	r7,@(20,r14)
    mov.l	r2,@(44,r14)
    mov.l	@(20,r14),r1
    add	r3,r1
    cmp/pz	r1
    bt	.Ladx_stm14
    mov.w	.Ladx_stm13,r2
    add	r2,r1
.Ladx_stm14:
    mov	#-11,r2
    shad	r2,r1
    mov	#0,r5
    mov.l	r1,@(48,r14)
    mov.l	@r13,r0
    mov.l	@(36,r0),r2
    jsr	@r2
    mov	r13,r4
    mov	#1,r3
    mov.l	r0,@(24,r14)
    mov.l	r0,@(28,r14)
    mov.b	r3,@r14
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXSTMF_SetupHandleMember,.-_ADXSTMF_SetupHandleMember

    .global _ADXSTMF_CreateCvfsRt
    .type _ADXSTMF_CreateCvfsRt,@function
// @verified - d
_ADXSTMF_CreateCvfsRt:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov.l	.Ladx_stm15,r0
    mov.l	r4,@(8,r15)
    mov	#0,r4
    mov.l	.Ladx_stm0,r3
    mov.l	r5,@(4,r15)
    mov.l	r6,@r15
    mov	#104,r6
    mov.l	r7,@(12,r15)
    mov.l	.Ladx_stm9,r7
    bra	.Ladx_stm16
    mov.l	@r3,r5
.Ladx_stm17:
    mov.l	@r0,r14
    add	r4,r14
    mul.l	r6,r14
    sts	macl,r14
    add	r7,r14
    mov.b	@r14,r3
    tst	r3,r3
    bt	.Ladx_stm18
    add	#1,r4
.Ladx_stm16:
    cmp/ge	r5,r4
    bf	.Ladx_stm17
.Ladx_stm18:
    cmp/eq	r5,r4
    bf	.Ladx_stm19
    mov	#0,r0
    add	#16,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_stm19:
    mov.l	@(12,r15),r3
    mov.l	r3,@-r15
    mov.l	@(12,r15),r5
    mov.l	@(8,r15),r6
    mov.l	@(4,r15),r7
    bsr	_ADXSTMF_SetupHandleMember
    mov	r14,r4
    add	#4,r15
    mov	r14,r0
    add	#16,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXSTMF_CreateCvfsRt,.-_ADXSTMF_CreateCvfsRt

    .global _ADXSTMF_CreateCvfs
    .type _ADXSTMF_CreateCvfs,@function
// @verified - d
_ADXSTMF_CreateCvfs:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov.l	.Ladx_stm1,r0
    mov.l	r4,@(8,r15)
    mov	#0,r4
    mov.l	.Ladx_stm2,r3
    mov.l	r5,@(4,r15)
    mov.l	r6,@r15
    mov	#104,r6
    mov.l	r7,@(12,r15)
    mov.l	.Ladx_stm9,r7
    bra	.Ladx_stm20
    mov.l	@r3,r5
.Ladx_stm10:
    .word	0x0d00
.Ladx_stm12:
    .word	0x0200
.Ladx_stm13:
    .word	0x07ff
.Ladx_stm0:
    .long	.Ladx_stm_DSG+4
.Ladx_stm1:
    .long	.Ladx_stm_DSG+8
.Ladx_stm2:
    .long	.Ladx_stm_DSG+12
.Ladx_stm3:
    .long	_cvFsInit
.Ladx_stm6:
    .long	_gdCiGetInterface
.Ladx_stm4:
    .long	.Ladx_stm_CSG
.Ladx_stm5:
    .long	_cvFsAddDev
.Ladx_stm7:
    .long	_cvFsSetDefDev
.Ladx_stm9:
    .long	.Ladx_stm_BSG
.Ladx_stm8:
    .long	_memset
.Ladx_stm11:
    .long	_cvFsFinish
.Ladx_stm15:
    .long	.Ladx_stm_DSG
.Ladx_stm21:
    mov.l	@r0,r14
    add	r4,r14
    mul.l	r6,r14
    sts	macl,r14
    add	r7,r14
    mov.b	@r14,r3
    tst	r3,r3
    bt	.Ladx_stm22
    add	#1,r4
.Ladx_stm20:
    cmp/ge	r5,r4
    bf	.Ladx_stm21
.Ladx_stm22:
    cmp/eq	r5,r4
    bf	.Ladx_stm23
    mov	#0,r0
    add	#16,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_stm23:
    mov.l	@(12,r15),r3
    mov.l	r3,@-r15
    mov.l	@(12,r15),r5
    mov.l	@(8,r15),r6
    mov.l	@(4,r15),r7
    bsr	_ADXSTMF_SetupHandleMember
    mov	r14,r4
    add	#4,r15
    mov	r14,r0
    add	#16,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXSTMF_CreateCvfs,.-_ADXSTMF_CreateCvfs

    .global _ADXSTMF_Destroy
    .type _ADXSTMF_Destroy,@function
// @verified - d
_ADXSTMF_Destroy:
    mov.l	.Ladx_stm24,r3
    mov	#104,r6
    jmp	@r3
    mov	#0,r5
    .size _ADXSTMF_Destroy,.-_ADXSTMF_Destroy

    .global _ADXSTM_OpenFileRangeEx
    .type _ADXSTM_OpenFileRangeEx,@function
// @verified - d
_ADXSTM_OpenFileRangeEx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Ladx_stm25,r3
    mov	r4,r14
    mov.l	r5,@(8,r15)
    mov.l	r6,@(4,r15)
    mov.l	r7,@r15
    jsr	@r3
    mov	r14,r4
    mov	#40,r2
    cmp/hs	r2,r0
    bf	.Ladx_stm26
    mov.l	.Ladx_stm27,r1
    mov.l	.Ladx_stm28,r4
    jsr	@r1
    mov	r14,r5
    bra	.Ladx_stm29
    nop
.Ladx_stm26:
    mov.l	.Ladx_stm30,r3
    mov	#0,r6
    mov.l	@(8,r15),r5
    jsr	@r3
    mov	r14,r4
    tst	r0,r0
    bf.s	.Ladx_stm31
    mov	r0,r4
    mov.l	.Ladx_stm27,r3
    mov.l	.Ladx_stm32,r4
    jsr	@r3
    mov	r14,r5
.Ladx_stm29:
    bra	.Ladx_stm33
    mov	#0,r0
.Ladx_stm31:
    mov.l	@r15,r6
    mov.l	@(24,r15),r7
    shll8	r6
    shll2	r6
    shll	r6
    bsr	_ADXSTMF_CreateCvfs
    mov.l	@(4,r15),r5
    mov	r0,r13
    tst	r13,r13
    bt	.Ladx_stm34
    mov.l	.Ladx_stm35,r3
    mov	r13,r4
    mov	#39,r6
    mov	r14,r5
    jsr	@r3
    add	#64,r4
    mov	#0,r5
    bsr	_ADXSTM_Seek
    mov	r13,r4
.Ladx_stm34:
    mov	r13,r0
.Ladx_stm33:
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_OpenFileRangeEx,.-_ADXSTM_OpenFileRangeEx

    .global _ADXSTM_OpenFileRangeExRt
    .type _ADXSTM_OpenFileRangeExRt,@function
// @verified - d
_ADXSTM_OpenFileRangeExRt:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Ladx_stm25,r3
    mov	r4,r14
    mov.l	r5,@(8,r15)
    mov.l	r6,@(4,r15)
    mov.l	r7,@r15
    jsr	@r3
    mov	r14,r4
    mov	#40,r2
    cmp/hs	r2,r0
    bf	.Ladx_stm36
    mov.l	.Ladx_stm27,r1
    mov.l	.Ladx_stm37,r4
    jsr	@r1
    mov	r14,r5
    bra	.Ladx_stm38
    nop
.Ladx_stm36:
    mov.l	.Ladx_stm30,r3
    mov	#0,r6
    mov.l	@(8,r15),r5
    jsr	@r3
    mov	r14,r4
    tst	r0,r0
    bf.s	.Ladx_stm39
    mov	r0,r4
    mov.l	.Ladx_stm27,r3
    mov.l	.Ladx_stm40,r4
    jsr	@r3
    mov	r14,r5
.Ladx_stm38:
    bra	.Ladx_stm41
    mov	#0,r0
.Ladx_stm39:
    mov.l	@r15,r6
    mov.l	@(24,r15),r7
    shll8	r6
    shll2	r6
    shll	r6
    bsr	_ADXSTMF_CreateCvfsRt
    mov.l	@(4,r15),r5
    mov	r0,r13
    tst	r13,r13
    bt	.Ladx_stm42
    mov.l	.Ladx_stm35,r3
    mov	r13,r4
    mov	#39,r6
    mov	r14,r5
    jsr	@r3
    add	#64,r4
    mov	#0,r5
    bsr	_ADXSTM_Seek
    mov	r13,r4
.Ladx_stm42:
    mov	r13,r0
.Ladx_stm41:
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_OpenFileRangeExRt,.-_ADXSTM_OpenFileRangeExRt

    .global _ADXSTM_OpenFnameEx
    .type _ADXSTM_OpenFnameEx,@function
// @verified - d
_ADXSTM_OpenFnameEx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r5,r13
    tst	r13,r13
    mov	r4,r14
    bf.s	.Ladx_stm43
    mov.l	r6,@r15
    mov.l	.Ladx_stm44,r2
    jsr	@r2
    mov	r14,r4
    bra	.Ladx_stm45
    nop
.Ladx_stm43:
    mov.l	.Ladx_stm46,r2
    mov	r13,r5
    jsr	@r2
    mov	r14,r4
.Ladx_stm45:
    mov.l	.Ladx_stm30,r3
    mov	r13,r5
    mov	r0,r12
    mov	#0,r6
    jsr	@r3
    mov	r14,r4
    tst	r0,r0
    bf.s	.Ladx_stm47
    mov	r0,r4
    mov.l	.Ladx_stm27,r3
    mov.l	.Ladx_stm48,r4
    jsr	@r3
    mov	r14,r5
    bra	.Ladx_stm49
    mov	#0,r0
.Ladx_stm47:
    mov.l	@r15,r7
    mov	r12,r6
    bsr	_ADXSTMF_CreateCvfs
    mov	#0,r5
    mov	r0,r13
    tst	r13,r13
    bt	.Ladx_stm50
    mov.l	.Ladx_stm35,r3
    mov	r13,r4
    mov	#39,r6
    mov	r14,r5
    jsr	@r3
    add	#64,r4
    mov	#0,r5
    bsr	_ADXSTM_Seek
    mov	r13,r4
.Ladx_stm50:
    mov	r13,r0
.Ladx_stm49:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_OpenFnameEx,.-_ADXSTM_OpenFnameEx

    .global _ADXSTM_OpenFname
    .type _ADXSTM_OpenFname,@function
// @verified - d
_ADXSTM_OpenFname:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Ladx_stm25,r3
    mov	r4,r14
    mov.l	r5,@r15
    jsr	@r3
    mov	r14,r4
    mov	#40,r2
    cmp/hs	r2,r0
    bf	.Ladx_stm51
    mov.l	.Ladx_stm27,r1
    mov.l	.Ladx_stm52,r4
    jsr	@r1
    mov	r14,r5
    bra	.Ladx_stm53
    nop
.Ladx_stm51:
    mov.l	.Ladx_stm44,r2
    jsr	@r2
    mov	r14,r4
    mov.l	.Ladx_stm30,r3
    mov	#0,r6
    mov.l	r0,@(4,r15)
    mov	r6,r5
    jsr	@r3
    mov	r14,r4
    tst	r0,r0
    bf.s	.Ladx_stm54
    mov	r0,r4
    mov.l	.Ladx_stm27,r3
    mov.l	.Ladx_stm48,r4
    jsr	@r3
    mov	r14,r5
.Ladx_stm53:
    bra	.Ladx_stm55
    mov	#0,r0
.Ladx_stm54:
    mov.l	@(4,r15),r6
    mov.l	@r15,r7
    bsr	_ADXSTMF_CreateCvfsRt
    mov	#0,r5
    mov	r0,r13
    tst	r13,r13
    bt	.Ladx_stm56
    mov.l	.Ladx_stm35,r3
    mov	r13,r4
    mov	#39,r6
    mov	r14,r5
    jsr	@r3
    add	#64,r4
    mov	#0,r5
    bsr	_ADXSTM_Seek
    mov	r13,r4
.Ladx_stm56:
    mov	r13,r0
.Ladx_stm55:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_OpenFname,.-_ADXSTM_OpenFname

    .global _ADXSTM_OpenFileRange
    .type _ADXSTM_OpenFileRange,@function
// @verified - d
_ADXSTM_OpenFileRange:
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	r5,@r15
    mov	r7,r3
    mov.l	r6,@(4,r15)
    mov.l	r7,@(8,r15)
    mov.l	r7,@-r15
    mov.l	@(4,r15),r6
    mov.l	@(8,r15),r7
    bsr	_ADXSTM_OpenFileRangeExRt
    mov	#0,r5
    add	#16,r15
    lds.l	@r15+,pr
    rts
    nop
    .word	0x0000
.Ladx_stm24:
    .long	_memset
.Ladx_stm25:
    .long	_strlen
.Ladx_stm28:
    .long	.Ladx_stm_CSG+4
.Ladx_stm27:
    .long	_ADXERR_CallErrFunc2
.Ladx_stm30:
    .long	_cvFsOpen
.Ladx_stm32:
    .long	.Ladx_stm_CSG+56
.Ladx_stm35:
    .long	_strncpy
.Ladx_stm37:
    .long	.Ladx_stm_CSG+104
.Ladx_stm40:
    .long	.Ladx_stm_CSG+160
.Ladx_stm44:
    .long	_cvFsGetFileSize
.Ladx_stm46:
    .long	_cvFsGetFileSizeEx
.Ladx_stm48:
    .long	.Ladx_stm_CSG+212
.Ladx_stm52:
    .long	.Ladx_stm_CSG+256
    .size _ADXSTM_OpenFileRange,.-_ADXSTM_OpenFileRange

    .global _ADXSTM_Close
    .type _ADXSTM_Close,@function
// @verified - d
_ADXSTM_Close:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    tst	r14,r14
    bt	.Ladx_stm57
    bsr	_ADXSTM_Stop
    nop
    mov.l	@(8,r14),r3
    tst	r3,r3
    bt	.Ladx_stm58
    mov.l	.Ladx_stm59,r3
    jsr	@r3
    mov.l	@(8,r14),r4
.Ladx_stm58:
    lds.l	@r15+,pr
    mov	r14,r4
    bra	_ADXSTMF_Destroy
    mov.l	@r15+,r14
.Ladx_stm57:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_Close,.-_ADXSTM_Close

    .global _ADXSTM_GetStat
    .type _ADXSTM_GetStat,@function
// @verified - d
_ADXSTM_GetStat:
    rts
    mov.b	@(1,r4),r0
    .size _ADXSTM_GetStat,.-_ADXSTM_GetStat

    .global _ADXSTM_Seek
    .type _ADXSTM_Seek,@function
// @verified - d
_ADXSTM_Seek:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r5,r3
    mov	r4,r14
    mov.l	r5,@r15
    mov	#0,r6
    mov.l	@(16,r14),r5
    add	r3,r5
    mov.l	.Ladx_stm60,r3
    jsr	@r3
    mov.l	@(8,r14),r4
    mov.l	.Ladx_stm61,r2
    jsr	@r2
    mov.l	@(8,r14),r4
    mov.l	@(16,r14),r3
    sub	r3,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_Seek,.-_ADXSTM_Seek

    .global _ADXSTM_Tell
    .type _ADXSTM_Tell,@function
// @verified - d
_ADXSTM_Tell:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	@(8,r14),r3
    tst	r3,r3
    bt	.Ladx_stm62
    mov.l	.Ladx_stm61,r3
    jsr	@r3
    mov.l	@(8,r14),r4
    lds.l	@r15+,pr
    mov.l	@(16,r14),r2
    sub	r2,r0
    rts
    mov.l	@r15+,r14
.Ladx_stm62:
    mov	#0,r0
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_Tell,.-_ADXSTM_Tell

    .global _ADXSTM_Start
    .type _ADXSTM_Start,@function
// @verified - d
_ADXSTM_Start:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    mov.l	@(20,r14),r3
    tst	r3,r3
    bf.s	.Ladx_stm63
    mov	#0,r13
    mov	#3,r0
    mov.l	r13,@(52,r14)
    mov.l	r13,@(12,r14)
    bra	.Ladx_stm64
    mov.b	r0,@(1,r14)
.Ladx_stm63:
    mov	#2,r0
    mov.b	r0,@(1,r14)
    mov.l	r13,@(52,r14)
    bsr	_ADXSTM_Tell
    mov	r14,r4
    mov.l	r0,@(12,r14)
    mov	r13,r0
    mov.b	r0,@(3,r14)
.Ladx_stm64:
    lds.l	@r15+,pr
    mov	#1,r0
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_Start,.-_ADXSTM_Start

    .global _ADXSTM_Stop
    .type _ADXSTM_Stop,@function
// @verified - d
_ADXSTM_Stop:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.Ladx_stm65,r3
    jsr	@r3
    mov	r4,r14
    mov.b	@(2,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_stm66
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_stm66
    mov.l	.Ladx_stm67,r3
    jsr	@r3
    mov.l	@(8,r14),r4
    mov	#0,r0
    mov.b	r0,@(2,r14)
.Ladx_stm66:
    mov.l	.Ladx_stm68,r3
    jsr	@r3
    nop
    mov	#1,r0
    mov.b	r0,@(1,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_Stop,.-_ADXSTM_Stop

    .global _ADXSTM_EntryEosFunc
    .type _ADXSTM_EntryEosFunc,@function
// @verified - d
_ADXSTM_EntryEosFunc:
    mov.l	r5,@(56,r4)
    rts
    mov.l	r6,@(60,r4)
    .size _ADXSTM_EntryEosFunc,.-_ADXSTM_EntryEosFunc

    .global _ADXSTM_SetEos
    .type _ADXSTM_SetEos,@function
// @verified - d
_ADXSTM_SetEos:
    cmp/pz	r5
    bf	.Ladx_stm69
    bra	.Ladx_stm70
    mov.l	r5,@(48,r4)
.Ladx_stm69:
    mov.l	@(20,r4),r2
    mov.w	.Ladx_stm71,r3
    add	r3,r2
    cmp/pz	r2
    bt	.Ladx_stm72
    mov.w	.Ladx_stm71,r1
    add	r1,r2
.Ladx_stm72:
    mov	#-11,r1
    shad	r1,r2
    mov.l	r2,@(48,r4)
.Ladx_stm70:
    rts
    nop
    .size _ADXSTM_SetEos,.-_ADXSTM_SetEos

    .global _adxstm_sj_internal_error
    .type _adxstm_sj_internal_error,@function
// @verified - d
_adxstm_sj_internal_error:
    mov.l	.Ladx_stm73,r4
    mov.l	@r4,r3
    add	#1,r3
    rts
    mov.l	r3,@r4
.Ladx_stm71:
    .word	0x07ff
.Ladx_stm59:
    .long	_cvFsClose
.Ladx_stm60:
    .long	_cvFsSeek
.Ladx_stm61:
    .long	_cvFsTell
.Ladx_stm65:
    .long	_ADXCRS_Lock
.Ladx_stm67:
    .long	_cvFsStopTr
.Ladx_stm68:
    .long	_ADXCRS_Unlock
.Ladx_stm73:
    .long	.Ladx_stm_DSG+16
    .size _adxstm_sj_internal_error,.-_adxstm_sj_internal_error

    .global _adxstmf_stat_exec
    .type _adxstmf_stat_exec,@function
// @verified - d
_adxstmf_stat_exec:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-20,r15
    mov	r4,r14
    mov.b	@(2,r14),r0
    cmp/eq	#1,r0
    bf.s	.Ladx_stm74
    mov.l	@(4,r14),r13
    mov.l	.Ladx_stm75,r2
    jsr	@r2
    mov.l	@(8,r14),r4
    cmp/eq	#1,r0
    mov	r0,r4
    bf.s	.Ladx_stm76
    mov	#0,r12
    mov.l	@(32,r14),r11
    mov	r15,r6
    mov.l	.Ladx_stm77,r2
    mov	r15,r7
    shll8	r11
    mov	r14,r4
    shll2	r11
    shll	r11
    mov	r11,r5
    add	#4,r7
    add	#12,r6
    jsr	@r2
    add	#36,r4
    mov.l	@r13,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(32,r3),r2
    add	#12,r6
    jsr	@r2
    mov	r13,r4
    mov.l	@r13,r3
    mov	r15,r6
    mov	#0,r5
    mov.l	@(28,r3),r2
    add	#4,r6
    jsr	@r2
    mov	r13,r4
    bsr	_ADXSTM_Tell
    mov	r14,r4
    mov.l	@(48,r14),r2
    cmp/eq	r2,r0
    bf	.Ladx_stm78
    mov.l	@(56,r14),r1
    tst	r1,r1
    bt	.Ladx_stm78
    mov.l	@(56,r14),r3
    jsr	@r3
    mov.l	@(60,r14),r4
.Ladx_stm78:
    mov.l	@(52,r14),r2
    mov	r12,r0
    add	r11,r2
    mov.l	r2,@(52,r14)
    mov.b	r0,@(2,r14)
    bsr	_ADXSTM_Tell
    mov	r14,r4
    mov.l	@(20,r14),r4
    mov.w	.Ladx_stm79,r3
    add	r3,r4
    cmp/pz	r4
    bt.s	.Ladx_stm80
    mov	r0,r5
    mov.w	.Ladx_stm79,r2
    add	r2,r4
.Ladx_stm80:
    mov	#-11,r2
    shad	r2,r4
    cmp/ge	r4,r5
    bf	.Ladx_stm81
    mov	#3,r0
    mov.b	r0,@(1,r14)
.Ladx_stm81:
    mov	r12,r0
    bra	.Ladx_stm74
    mov.b	r0,@(3,r14)
.Ladx_stm76:
    mov	r4,r0
    cmp/eq	#3,r0
    bf	.Ladx_stm74
    mov.l	@r13,r3
    mov	r14,r6
    mov	#0,r5
    mov.l	@(28,r3),r2
    add	#36,r6
    jsr	@r2
    mov	r13,r4
    mov.b	@(3,r14),r0
    mov	#10,r3
    cmp/gt	r3,r0
    bf	.Ladx_stm82
    mov	#4,r0
    bra	.Ladx_stm83
    mov.b	r0,@(1,r14)
.Ladx_stm82:
    add	#1,r0
    mov.b	r0,@(3,r14)
.Ladx_stm83:
    mov	r12,r0
    mov.b	r0,@(2,r14)
.Ladx_stm74:
    mov.b	@(2,r14),r0
    tst	r0,r0
    bf	.Ladx_stm84
    tst	r13,r13
    bt	.Ladx_stm85
    mov.l	@r13,r3
    tst	r3,r3
    bf	.Ladx_stm86
.Ladx_stm85:
    bsr	_adxstm_sj_internal_error
    nop
    bra	.Ladx_stm84
    nop
.Ladx_stm79:
    .word	0x07ff
.Ladx_stm75:
    .long	_cvFsGetStat
.Ladx_stm77:
    .long	_SJ_SplitChunk
.Ladx_stm86:
    mov.l	@r13,r3
    mov	#1,r5
    mov.l	@(36,r3),r2
    jsr	@r2
    mov	r13,r4
    mov.l	@(28,r14),r3
    mov	r0,r4
    cmp/ge	r3,r4
    bt	.Ladx_stm84
    mov.l	@r13,r1
    mov	r14,r7
    mov.l	@(24,r14),r6
    mov	#0,r5
    mov.l	@(24,r1),r3
    add	#36,r7
    jsr	@r3
    mov	r13,r4
    mov.l	@(40,r14),r12
    cmp/pz	r12
    bt	.Ladx_stm87
    mov.w	.Ladx_stm88,r3
    add	r3,r12
.Ladx_stm87:
    mov.l	@(48,r14),r2
    mov	#-11,r3
    shad	r3,r12
    mov.l	r2,@r15
    bsr	_ADXSTM_Tell
    mov	r14,r4
    mov.l	@r15,r4
    mov	r0,r5
    sub	r5,r4
    cmp/ge	r4,r12
    bt.s	.Ladx_stm89
    mov.l	@(44,r14),r5
    mov	r12,r4
.Ladx_stm89:
    cmp/ge	r5,r4
    bt	.Ladx_stm90
    mov	r4,r5
.Ladx_stm90:
    tst	r5,r5
    bt	.Ladx_stm91
    mov.l	.Ladx_stm92,r3
    mov.l	@(36,r14),r6
    jsr	@r3
    mov.l	@(8,r14),r4
    mov	r0,r2
    cmp/pl	r2
    bt.s	.Ladx_stm93
    mov.l	r0,@(32,r14)
.Ladx_stm91:
    mov.l	@r13,r1
    mov	r14,r6
    mov	#0,r5
    mov.l	@(28,r1),r3
    add	#36,r6
    jsr	@r3
    mov	r13,r4
    bra	.Ladx_stm84
    nop
.Ladx_stm93:
    mov	#1,r0
    mov.b	r0,@(2,r14)
.Ladx_stm84:
    add	#20,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxstmf_stat_exec,.-_adxstmf_stat_exec

    .global _ADXSTMF_ExecHndl
    .type _ADXSTMF_ExecHndl,@function
// @verified - d
_ADXSTMF_ExecHndl:
    mov.b	@(1,r4),r0
    cmp/eq	#2,r0
    bf	.Ladx_stm94
    bra	_adxstmf_stat_exec
    nop
.Ladx_stm94:
    rts
    nop
    .size _ADXSTMF_ExecHndl,.-_ADXSTMF_ExecHndl

    .global _ADXSTM_ExecServer
    .type _ADXSTM_ExecServer,@function
// @verified - d
_ADXSTM_ExecServer:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.w	.Ladx_stm95,r13
    mov.l	.Ladx_stm96,r4
    sts.l	pr,@-r15
    add	r4,r13
    mov	r4,r14
.Ladx_stm97:
    mov	r14,r4
    mov.b	@r4,r0
    cmp/eq	#1,r0
    bf	.Ladx_stm98
    bsr	_ADXSTMF_ExecHndl
    nop
.Ladx_stm98:
    add	#104,r14
    cmp/hs	r13,r14
    bf	.Ladx_stm97
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_ExecServer,.-_ADXSTM_ExecServer

    .global _ADXSTM_GetCurOfst
    .type _ADXSTM_GetCurOfst,@function
// @verified - d
_ADXSTM_GetCurOfst:
    mov.l	r14,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.l	r5,@r15
    bsr	_ADXSTM_Tell
    mov	r5,r8
    mov.l	@(12,r14),r2
    sub	r2,r0
    mov.l	r0,@r8
    mov	#1,r0
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    rts
    mov.l	@r15+,r14
    .size _ADXSTM_GetCurOfst,.-_ADXSTM_GetCurOfst

    .global _ADXSTM_GetBufSize
    .type _ADXSTM_GetBufSize,@function
// @verified - d
_ADXSTM_GetBufSize:
    mov.l	@(28,r4),r3
    mov.l	r3,@r5
    mov.l	@(24,r4),r2
    mov.l	r2,@r6
    rts
    mov	#1,r0
    .size _ADXSTM_GetBufSize,.-_ADXSTM_GetBufSize

    .global _ADXSTM_GetSj
    .type _ADXSTM_GetSj,@function
// @verified - d
_ADXSTM_GetSj:
    rts
    mov.l	@(4,r4),r0
    .size _ADXSTM_GetSj,.-_ADXSTM_GetSj

    .global _ADXSTM_SetBufSize
    .type _ADXSTM_SetBufSize,@function
// @verified - d
_ADXSTM_SetBufSize:
    mov.l	r5,@(28,r4)
    mov.l	r6,@(24,r4)
    rts
    mov	#1,r0
    .size _ADXSTM_SetBufSize,.-_ADXSTM_SetBufSize

    .global _ADXSTM_SetReqRdSize
    .type _ADXSTM_SetReqRdSize,@function
// @verified - d
_ADXSTM_SetReqRdSize:
    mov.l	r5,@(44,r4)
    rts
    mov	#1,r0
    .size _ADXSTM_SetReqRdSize,.-_ADXSTM_SetReqRdSize

    .global _ADXSTM_EntryErrFunc
    .type _ADXSTM_EntryErrFunc,@function
// @verified - d
_ADXSTM_EntryErrFunc:
    rts
    nop
    .size _ADXSTM_EntryErrFunc,.-_ADXSTM_EntryErrFunc

    .global _ADXSTM_GetFileLen
    .type _ADXSTM_GetFileLen,@function
// @verified - d
_ADXSTM_GetFileLen:
    rts
    mov.l	@(20,r4),r0
    .size _ADXSTM_GetFileLen,.-_ADXSTM_GetFileLen

    .global _ADXSTM_GetCvdfsStat
    .type _ADXSTM_GetCvdfsStat,@function
// @verified - d
_ADXSTM_GetCvdfsStat:
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Ladx_stm99,r3
    mov.l	r5,@r15
    mov.l	r4,@(4,r15)
    mov.l	@r15,r8
    jsr	@r3
    mov.l	@(8,r4),r4
    mov.l	r0,@r8
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r8
    .size _ADXSTM_GetCvdfsStat,.-_ADXSTM_GetCvdfsStat

    .global _ADXSTM_GetFad
    .type _ADXSTM_GetFad,@function
// @verified - d
_ADXSTM_GetFad:
    mov	#0,r3
    mov.l	r3,@r5
    rts
    mov	#1,r0
.Ladx_stm88:
    .word	0x07ff
.Ladx_stm95:
    .word	0x0d00
    .word	0x0000
.Ladx_stm92:
    .long	_cvFsReqRd
.Ladx_stm96:
    .long	.Ladx_stm_BSG
.Ladx_stm99:
    .long	_cvFsGetStat
    .size _ADXSTM_GetFad,.-_ADXSTM_GetFad

    .global _ADXSTM_GetFsizeSct
    .type _ADXSTM_GetFsizeSct,@function
// @verified - d
_ADXSTM_GetFsizeSct:
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_stm100,r3
    jsr	@r3
    mov.l	r5,@r15
    mov.w	.Ladx_stm101,r3
    mov	r0,r4
    add	r3,r4
    cmp/pz	r4
    bt.s	.Ladx_stm102
    mov.l	@r15,r2
    mov.w	.Ladx_stm101,r1
    add	r1,r4
.Ladx_stm102:
    mov	#-11,r1
    shad	r1,r4
    mov.l	r4,@r2
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#1,r0
    .size _ADXSTM_GetFsizeSct,.-_ADXSTM_GetFsizeSct

    .global _ADXSTM_GetFsizeByte
    .type _ADXSTM_GetFsizeByte,@function
// @verified - d
_ADXSTM_GetFsizeByte:
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_stm100,r3
    mov.l	r5,@r15
    jsr	@r3
    mov	r5,r8
    mov.l	r0,@r8
    mov	#1,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r8
.Ladx_stm101:
    .word	0x07ff
.Ladx_stm100:
    .long	_cvFsGetFileSize
    .size _ADXSTM_GetFsizeByte,.-_ADXSTM_GetFsizeByte

    .section .rodata.adx_stm,"a",@progbits
    .align 2
.Ladx_stm_CSG:
    .byte	0x47,0x44,0x00,0x00
    .asciz	"E0110122 ADXSTM_OpenFnameRangEx: too long file name"
    .asciz	"E0041206 ADXSTM_OpenFnameRangEx: can't open "
    .byte	0x00,0x00,0x00
    .asciz	"E0110123 ADXSTM_OpenFnameRangExRt: too long file name"
    .byte	0x00,0x00
    .asciz	"E00041205 ADXSTM_OpenFnameRangeExRt: can't open "
    .byte	0x00,0x00,0x00
    .asciz	"E00041205 ADXSTM_OpenFnameEx: can't open "
    .byte	0x00,0x00
    .asciz	"E0110125 ADXSTM_OpenFname: too long file name"
    .byte	0x00,0x00

    .section .data.adx_stm,"aw",@progbits
    .align 2
.Ladx_stm_DSG:
    .global _adxstmf_rtim_ofst
_adxstmf_rtim_ofst:
    .byte	0x00,0x00,0x00,0x00
    .global _adxstmf_rtim_num
_adxstmf_rtim_num:
    .byte	0x08,0x00,0x00,0x00
    .global _adxstmf_nrml_ofst
_adxstmf_nrml_ofst:
    .byte	0x08,0x00,0x00,0x00
    .global _adxstmf_nrml_num
_adxstmf_nrml_num:
    .byte	0x18,0x00,0x00,0x00
    .global _adxstm_sj_internal_error_cnt
_adxstm_sj_internal_error_cnt:
    .byte	0x00,0x00,0x00,0x00

    .section .bss.adx_stm,"aw",@nobits
    .align 2
.Ladx_stm_BSG:
    .global _adxstmf_obj
_adxstmf_obj:
    .space	3328

#endif
