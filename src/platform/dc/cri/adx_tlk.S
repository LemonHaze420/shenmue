#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.adx_tlk,"ax",@progbits
    .align 2
    .global _ADXT_Create
    .type _ADXT_Create,@function
// @verified - d
_ADXT_Create:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r5,r11
    mov	#-32,r3
    add	#31,r11
    mov.w	.Ladx_tlk0,r10
    and	r3,r11
    mov	r4,r12
    mov	r11,r2
    sub	r5,r2
    sub	r2,r6
    mov.l	r6,@r15
    mov	#0,r13
    mov.l	.Ladx_tlk1,r6
    mov	#8,r5
    mov	r13,r4
.Ladx_tlk2:
    mul.l	r10,r4
    sts	macl,r3
    add	r6,r3
    mov.b	@r3,r2
    tst	r2,r2
    bt	.Ladx_tlk3
    add	#1,r4
    cmp/ge	r5,r4
    bf	.Ladx_tlk2
.Ladx_tlk3:
    mov	r4,r0
    cmp/eq	#8,r0
    bf	.Ladx_tlk4
    bra	.Ladx_tlk5
    nop
.Ladx_tlk4:
    mul.l	r10,r4
    mov.l	.Ladx_tlk6,r3
    mov	#0,r5
    sts	macl,r14
    add	r6,r14
    mov	r10,r6
    jsr	@r3
    mov	r14,r4
    mov.w	.Ladx_tlk7,r4
    mov	#36,r1
    mov	r12,r0
    mov.b	r0,@(3,r14)
    mul.l	r4,r12
    sts	macl,r4
    shll	r4
    mov	r4,r3
    add	r11,r3
    mov.l	r3,@(32,r14)
    mov.l	@r15,r2
    mov.w	.Ladx_tlk8,r3
    sub	r4,r2
    add	#-36,r2
    shlr8	r2
    shlr2	r2
    shlr	r2
    shll8	r2
    shll2	r2
    shll	r2
    mov.l	r2,@(36,r14)
    mov.w	.Ladx_tlk9,r2
    mov.l	r1,@(40,r14)
    mov.l	r11,@(44,r14)
    mov.l	.Ladx_tlk10,r11
    mov.l	r3,@(48,r14)
    mov.l	r2,@(52,r14)
    mov.l	r13,@(20,r14)
    mov.l	@(36,r14),r5
    mov.l	@(40,r14),r6
    jsr	@r11
    mov.l	@(32,r14),r4
    mov	r0,r3
    tst	r3,r3
    bt.s	.Ladx_tlk11
    mov.l	r0,@(16,r14)
    cmp/pl	r12
    bf.s	.Ladx_tlk12
    mov	r13,r10
.Ladx_tlk13:
    mov	r14,r2
    mov	r10,r9
    shll2	r9
    add	#24,r2
    add	r9,r2
    mov.l	r2,@-r15
    mov.l	@(52,r14),r8
    mov.l	@(48,r14),r3
    mul.l	r10,r8
    mov	r8,r6
    mov	r3,r5
    sub	r3,r6
    mov.l	r3,@(4,r15)
    mov.l	@(44,r14),r3
    shll	r6
    sts	macl,r4
    shll	r5
    shll	r4
    jsr	@r11
    add	r3,r4
    mov	r14,r3
    add	#24,r3
    add	r3,r9
    mov.l	@r15+,r1
    mov.l	r0,@r1
    mov.l	@r9,r2
    tst	r2,r2
    bt	.Ladx_tlk11
    add	#1,r10
    cmp/ge	r12,r10
    bf	.Ladx_tlk13
.Ladx_tlk12:
    mov.l	.Ladx_tlk14,r2
    mov	r14,r6
    mov	r12,r5
    add	#24,r6
    jsr	@r2
    mov.l	@(16,r14),r4
    tst	r0,r0
    bt.s	.Ladx_tlk11
    mov.l	r0,@(4,r14)
    mov	#1,r10
    mov	r13,r9
.Ladx_tlk15:
    mov.w	.Ladx_tlk16,r2
    mov	r9,r8
    shll2	r8
    mov.w	.Ladx_tlk17,r6
    add	r14,r2
    add	r8,r2
    mov.l	r2,@-r15
    mov.l	@(52,r14),r4
    mov.l	@(48,r14),r5
    mul.l	r9,r4
    mov.l	@(44,r14),r3
    shll	r5
    sts	macl,r4
    shll	r4
    jsr	@r11
    add	r3,r4
    mov.w	.Ladx_tlk16,r3
    mov.l	@r15+,r1
    add	r14,r3
    add	r3,r8
    mov.l	r0,@r1
    mov.l	@r8,r2
    tst	r2,r2
    bt	.Ladx_tlk11
    add	#1,r9
    cmp/ge	r10,r9
    bf	.Ladx_tlk15
    mov.w	.Ladx_tlk16,r6
    mov	r12,r5
    mov.l	.Ladx_tlk18,r2
    add	r14,r6
    jsr	@r2
    mov.l	@(16,r14),r4
    mov.w	.Ladx_tlk19,r1
    tst	r0,r0
    add	r14,r1
    bra	.Ladx_tlk20
    mov.l	r0,@r1
.Ladx_tlk0:
    .word	0x00b0
.Ladx_tlk7:
    .word	0x2060
.Ladx_tlk8:
    .word	0x2000
.Ladx_tlk9:
    .word	0x2020
.Ladx_tlk16:
    .word	0x00a8
.Ladx_tlk17:
    .word	0x00c0
.Ladx_tlk19:
    .word	0x00a4
    .word	0x0000
.Ladx_tlk1:
    .long	_adxt_obj
.Ladx_tlk6:
    .long	_memset
.Ladx_tlk10:
    .long	_SJRBF_Create
.Ladx_tlk14:
    .long	_ADXSJD_Create
.Ladx_tlk18:
    .long	adx_tsvr_extra10
.Ladx_tlk20:
    bt.s	.Ladx_tlk11
    nop
    mov.l	.Ladx_tlk21,r2
    mov	r14,r4
    mov	r12,r5
    jsr	@r2
    add	#24,r4
    tst	r0,r0
    bt.s	.Ladx_tlk11
    mov.l	r0,@(12,r14)
    mov.l	.Ladx_tlk22,r3
    jsr	@r3
    mov.l	@(16,r14),r4
    mov.w	.Ladx_tlk23,r1
    tst	r0,r0
    add	r14,r1
    bf.s	.Ladx_tlk24
    mov.l	r0,@r1
.Ladx_tlk11:
    bsr	_ADXT_Destroy
    mov	r14,r4
.Ladx_tlk5:
    bra	.Ladx_tlk25
    mov	#0,r0
.Ladx_tlk24:
    mov	#60,r3
    mov.l	r3,@(56,r14)
    mov.l	@(36,r14),r2
    cmp/pz	r2
    bt	.Ladx_tlk26
    mov.w	.Ladx_tlk27,r3
    add	r3,r2
.Ladx_tlk26:
    mov	#-11,r3
    mov	r14,r4
    mov	#60,r0
    cmp/pl	r12
    shad	r3,r2
    mov	r13,r5
    mov.w	r2,@(r0,r14)
    mov.w	@(r0,r14),r3
    mova	.Ladx_tlk28,r0
    fmov	@r0,fr2
    mov	#62,r0
    lds	r3,fpul
    float	fpul,fr3
    fmul	fr2,fr3
    ftrc	fr3,fpul
    sts	fpul,r3
    mov.w	r3,@(r0,r14)
    mov	#64,r0
    mov.w	r13,@(r0,r14)
    bf.s	.Ladx_tlk29
    add	#66,r4
    mov	#-128,r6
.Ladx_tlk30:
    add	#1,r5
    mov.w	r6,@r4
    cmp/ge	r12,r5
    bf.s	.Ladx_tlk30
    add	#2,r4
.Ladx_tlk29:
    mov	#108,r0
    mov.b	r10,@(r0,r14)
    mov	#84,r0
    mov.l	r13,@(r0,r14)
    mov	#88,r0
    mov.l	r13,@(r0,r14)
    mov	#92,r0
    mov.l	r13,@(r0,r14)
    mov	#96,r0
    mov.w	r13,@(r0,r14)
    mov	#100,r0
    mov.l	r13,@(r0,r14)
    mov	#104,r0
    mov.w	r13,@(r0,r14)
    mov	#106,r0
    mov.w	r13,@(r0,r14)
    mov	#109,r0
    mov.b	r10,@(r0,r14)
    mov	#114,r0
    mov.b	r13,@(r0,r14)
    add	#22,r0
    mov.l	r13,@(r0,r14)
    add	#16,r0
    mov.b	r10,@(r0,r14)
    mov	r14,r0
    mov.b	r10,@r14
.Ladx_tlk25:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tlk23:
    .word	0x0094
.Ladx_tlk27:
    .word	0x07ff
.Ladx_tlk21:
    .long	_ADXRNA_Create
.Ladx_tlk22:
    .long	_LSC_Create
.Ladx_tlk28:
    .long	0x3f59999a
    .size _ADXT_Create,.-_ADXT_Create

    .global _ADXT_Destroy
    .type _ADXT_Destroy,@function
// @verified - d
_ADXT_Destroy:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    tst	r14,r14
    bf	.Ladx_tlk31
    bra	.Ladx_tlk32
    nop
.Ladx_tlk31:
    mov.b	@r14,r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk33
    bsr	_ADXT_Stop
    mov	r14,r4
.Ladx_tlk33:
    mov.l	@(12,r14),r3
    tst	r3,r3
    bt	.Ladx_tlk34
    mov.l	.Ladx_tlk35,r3
    jsr	@r3
    mov.l	@(12,r14),r4
.Ladx_tlk34:
    mov.l	@(4,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk36
    mov.l	.Ladx_tlk37,r3
    jsr	@r3
    mov.l	@(4,r14),r4
.Ladx_tlk36:
    mov.w	.Ladx_tlk38,r0
    mov.l	@(r0,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk39
    mov.l	.Ladx_tlk40,r3
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tlk39:
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk41
    mov.l	.Ladx_tlk42,r3
    jsr	@r3
    mov.l	@(8,r14),r4
.Ladx_tlk41:
    mov.l	.Ladx_tlk43,r2
    jsr	@r2
    nop
    mov.w	.Ladx_tlk44,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Ladx_tlk45
    mov.l	.Ladx_tlk46,r3
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tlk45:
    mov.l	@(16,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk47
    mov.l	@(16,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(12,r2),r1
    jsr	@r1
    mov	r3,r4
.Ladx_tlk47:
    bra	.Ladx_tlk48
    mov	#0,r12
.Ladx_tlk38:
    .word	0x00a4
.Ladx_tlk44:
    .word	0x0094
.Ladx_tlk35:
    .long	_ADXRNA_Destroy
.Ladx_tlk37:
    .long	_ADXSJD_Destroy
.Ladx_tlk40:
    .long	adx_tsvr_extra11
.Ladx_tlk42:
    .long	_ADXSTM_Close
.Ladx_tlk43:
    .long	_ADXCRS_Lock
.Ladx_tlk46:
    .long	_LSC_Destroy
.Ladx_tlk49:
    mov	r14,r2
    mov	r12,r13
    add	#24,r2
    shll2	r13
    add	r13,r2
    mov.l	@r2,r3
    tst	r3,r3
    bt	.Ladx_tlk50
    mov	r14,r11
    add	#24,r11
    add	r13,r11
    mov.l	@r11,r11
    mov.l	@r11,r3
    mov.l	@(12,r3),r2
    jsr	@r2
    mov	r11,r4
.Ladx_tlk50:
    mov	r14,r3
    add	#120,r3
    add	r13,r3
    mov.l	@r3,r2
    tst	r2,r2
    bt	.Ladx_tlk51
    mov	r14,r11
    add	#120,r11
    add	r13,r11
    mov.l	@r11,r11
    mov.l	@r11,r3
    mov.l	@(12,r3),r2
    jsr	@r2
    mov	r11,r4
.Ladx_tlk51:
    mov.w	.Ladx_tlk52,r3
    add	r14,r3
    add	r13,r3
    mov.l	@r3,r2
    tst	r2,r2
    bt	.Ladx_tlk53
    mov.w	.Ladx_tlk52,r11
    add	r14,r11
    add	r13,r11
    mov.l	@r11,r11
    mov.l	@r11,r3
    mov.l	@(12,r3),r2
    jsr	@r2
    mov	r11,r4
.Ladx_tlk53:
    mov.w	.Ladx_tlk54,r3
    add	r14,r3
    add	r13,r3
    mov.l	@r3,r2
    tst	r2,r2
    bt	.Ladx_tlk55
    mov.w	.Ladx_tlk54,r11
    add	r14,r11
    add	r13,r11
    mov.l	@r11,r11
    mov.l	@r11,r3
    mov.l	@(12,r3),r2
    jsr	@r2
    mov	r11,r4
.Ladx_tlk55:
    add	#1,r12
.Ladx_tlk48:
    mov.b	@(3,r14),r0
    cmp/ge	r0,r12
    bf	.Ladx_tlk49
    mov	#116,r0
    mov.l	@(r0,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk56
    mov.l	.Ladx_tlk57,r3
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tlk56:
    mov.l	.Ladx_tlk58,r2
    mov	#0,r5
    mov.w	.Ladx_tlk59,r6
    jsr	@r2
    mov	r14,r4
    mov	#0,r3
    mov.b	r3,@r14
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tlk60,r2
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk32:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXT_Destroy,.-_ADXT_Destroy

    .global _ADXT_DestroyAll
    .type _ADXT_DestroyAll,@function
// @verified - d
_ADXT_DestroyAll:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.w	.Ladx_tlk61,r12
    mov.l	.Ladx_tlk62,r4
    sts.l	pr,@-r15
    mov.w	.Ladx_tlk59,r13
    add	r4,r12
    mov	r4,r14
.Ladx_tlk63:
    mov	r14,r4
    mov.b	@r4,r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk64
    bsr	_ADXT_Destroy
    nop
.Ladx_tlk64:
    add	r13,r14
    cmp/hs	r12,r14
    bf	.Ladx_tlk63
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXT_DestroyAll,.-_ADXT_DestroyAll

    .global _ADXT_CloseAllHandles
    .type _ADXT_CloseAllHandles,@function
// @verified - d
_ADXT_CloseAllHandles:
    bra	_ADXT_DestroyAll
    nop
    .size _ADXT_CloseAllHandles,.-_ADXT_CloseAllHandles

    .global _adxt_start_sj
    .type _adxt_start_sj,@function
// @verified - d
_adxt_start_sj:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	#0,r12
    mov	r5,r11
    mov	r4,r14
    bra	.Ladx_tlk65
    mov	r12,r13
.Ladx_tlk52:
    .word	0x0080
.Ladx_tlk54:
    .word	0x00a8
.Ladx_tlk59:
    .word	0x00b0
.Ladx_tlk61:
    .word	0x0580
.Ladx_tlk57:
    .long	_ADXAMP_Destroy
.Ladx_tlk58:
    .long	_memset
.Ladx_tlk60:
    .long	_ADXCRS_Unlock
.Ladx_tlk62:
    .long	_adxt_obj
.Ladx_tlk66:
    mov	r14,r3
    mov	r13,r10
    add	#24,r3
    shll2	r10
    add	r3,r10
    mov.l	@r10,r10
    mov.l	@r10,r2
    mov.l	@(20,r2),r3
    jsr	@r3
    mov	r10,r4
    add	#1,r13
.Ladx_tlk65:
    mov.b	@(3,r14),r0
    cmp/ge	r0,r13
    bf	.Ladx_tlk66
    mov.l	.Ladx_tlk67,r2
    mov	r11,r5
    jsr	@r2
    mov.l	@(4,r14),r4
    mov	#1,r4
    mov.l	.Ladx_tlk68,r3
    mov	r4,r0
    mov	#-1,r2
    mov.l	r11,@(20,r14)
    mov.b	r0,@(1,r14)
    mov	#76,r0
    mov.l	r12,@(r0,r14)
    mov	#113,r0
    mov.b	r12,@(r0,r14)
    add	#27,r0
    mov.l	r3,@(r0,r14)
    add	#4,r0
    mov.l	r2,@(r0,r14)
    add	#12,r0
    mov.l	.Ladx_tlk69,r2
    mov.l	r12,@(r0,r14)
    add	#4,r0
    mov.l	@r2,r3
    mov.l	r3,@(r0,r14)
    add	#-7,r0
    mov.b	r4,@(r0,r14)
    add	#11,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Ladx_tlk70
    mov.w	.Ladx_tlk71,r3
    add	r14,r3
    mov.l	r3,@r15
    mov.l	@r3,r1
    mov.l	r1,@(4,r15)
    mov.l	@r1,r3
    mov.l	@(20,r3),r0
    jsr	@r0
    mov	r1,r4
    mov.w	.Ladx_tlk72,r0
    mov	r11,r5
    mov.l	@(r0,r14),r4
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tlk73,r3
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    jmp	@r3
    mov.l	@r15+,r14
.Ladx_tlk70:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxt_start_sj,.-_adxt_start_sj

    .global _adxt_start_stm
    .type _adxt_start_stm,@function
// @verified - d
_adxt_start_stm:
    mov.l	r14,@-r15
    mov	#60,r0
    mov	r4,r14
    mov.l	.Ladx_tlk74,r3
    sts.l	pr,@-r15
    mov.w	@(r0,r14),r6
    mov	#62,r0
    mov.w	@(r0,r14),r5
    shll8	r6
    shll8	r5
    shll2	r5
    shll2	r6
    shll	r6
    shll	r5
    jsr	@r3
    mov.l	@(8,r14),r4
    mov.l	.Ladx_tlk75,r2
    mov	#25,r5
    jsr	@r2
    mov.l	@(8,r14),r4
    mov.l	.Ladx_tlk76,r3
    jsr	@r3
    mov.l	@(8,r14),r4
    mov.l	@(16,r14),r5
    bsr	_adxt_start_sj
    mov	r14,r4
    mov	#0,r0
    mov.b	r0,@(2,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _adxt_start_stm,.-_adxt_start_stm

    .global _ADXT_StartSj
    .type _ADXT_StartSj,@function
// @verified - d
_ADXT_StartSj:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	r5,@r15
    mov	r4,r14
    bsr	_ADXT_Stop
    mov	r14,r4
    mov.l	.Ladx_tlk77,r2
    jsr	@r2
    nop
    mov	#0,r11
    bra	.Ladx_tlk78
    mov	r11,r13
.Ladx_tlk79:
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
.Ladx_tlk78:
    mov.b	@(3,r14),r0
    cmp/ge	r0,r13
    bf	.Ladx_tlk79
    mov.l	.Ladx_tlk67,r3
    mov.l	@r15,r5
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	.Ladx_tlk80,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    mov	#1,r4
    mov.l	.Ladx_tlk69,r2
    mov	r4,r0
    mov.b	r0,@(1,r14)
    mov	#3,r0
    mov.b	r0,@(2,r14)
    mov	#76,r0
    mov.l	r11,@(r0,r14)
    add	#76,r0
    mov.b	r4,@(r0,r14)
    add	#4,r0
    mov.l	r11,@(r0,r14)
    add	#4,r0
    mov.l	@r2,r3
    mov.l	r3,@(r0,r14)
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tlk81,r1
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    jmp	@r1
    mov.l	@r15+,r14
.Ladx_tlk71:
    .word	0x00a8
.Ladx_tlk72:
    .word	0x00a4
.Ladx_tlk67:
    .long	_ADXSJD_SetInSj
.Ladx_tlk68:
    .long	0x7fffffff
.Ladx_tlk69:
    .long	_adxt_vsync_cnt
.Ladx_tlk73:
    .long	adx_tsvr_extra14
.Ladx_tlk74:
    .long	_ADXSTM_SetBufSize
.Ladx_tlk75:
    .long	_ADXSTM_SetEos
.Ladx_tlk76:
    .long	_ADXSTM_Start
.Ladx_tlk77:
    .long	_ADXCRS_Lock
.Ladx_tlk80:
    .long	_ADXSJD_Start
.Ladx_tlk81:
    .long	_ADXCRS_Unlock
    .size _ADXT_StartSj,.-_ADXT_StartSj

    .global _ADXT_StopWithoutLsc
    .type _ADXT_StopWithoutLsc,@function
// @verified - d
_ADXT_StopWithoutLsc:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_tlk82,r3
    jsr	@r3
    mov	r4,r14
    mov.l	.Ladx_tlk83,r2
    mov	#0,r5
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tlk84,r3
    mov	#0,r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tlk85,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	@(8,r14),r3
    tst	r3,r3
    bt.s	.Ladx_tlk86
    mov	#0,r13
    mov.l	.Ladx_tlk87,r3
    jsr	@r3
    mov.l	@(8,r14),r4
    mov.l	.Ladx_tlk88,r2
    jsr	@r2
    mov.l	@(8,r14),r4
    mov.l	@(20,r14),r3
    tst	r3,r3
    bt	.Ladx_tlk89
    mov.l	@(20,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(20,r2),r1
    jsr	@r1
    mov	r3,r4
.Ladx_tlk89:
    mov.l	r13,@(8,r14)
.Ladx_tlk86:
    mov.b	@(2,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_tlk90
    mov.l	@(20,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk90
    mov.l	@(20,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(12,r2),r1
    jsr	@r1
    mov	r3,r4
.Ladx_tlk90:
    mov.w	.Ladx_tlk91,r0
    mov.b	@(r0,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk92
    mov.w	.Ladx_tlk93,r0
    mov.l	@(r0,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk92
    mov.l	.Ladx_tlk94,r3
    jsr	@r3
    mov.l	@(r0,r14),r4
    mov	#72,r0
    mov.l	r13,@(r0,r14)
.Ladx_tlk92:
    mov	r13,r0
    mov.l	r13,@(20,r14)
    mov.b	r0,@(1,r14)
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tlk95,r3
    mov.l	@r15+,r13
    jmp	@r3
    mov.l	@r15+,r14
    .size _ADXT_StopWithoutLsc,.-_ADXT_StopWithoutLsc

    .global _ADXT_Stop
    .type _ADXT_Stop,@function
// @verified - d
_ADXT_Stop:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.b	@(2,r14),r0
    cmp/eq	#4,r0
    bf	.Ladx_tlk96
    mov.l	.Ladx_tlk97,r3
    mov.w	.Ladx_tlk98,r0
    jsr	@r3
    mov.l	@(r0,r14),r4
    mov.l	@(20,r14),r2
    tst	r2,r2
    bt	.Ladx_tlk96
    mov.l	@(20,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(20,r2),r1
    jsr	@r1
    mov	r3,r4
.Ladx_tlk96:
    mov	r14,r4
    add	#4,r15
    lds.l	@r15+,pr
    bra	_ADXT_StopWithoutLsc
    mov.l	@r15+,r14
    .size _ADXT_Stop,.-_ADXT_Stop

    .global _ADXT_GetStat
    .type _ADXT_GetStat,@function
// @verified - d
_ADXT_GetStat:
    rts
    mov.b	@(1,r4),r0
    .size _ADXT_GetStat,.-_ADXT_GetStat

    .global _ADXT_SetTimeMode
    .type _ADXT_SetTimeMode,@function
// @verified - d
_ADXT_SetTimeMode:
    mov	r4,r0
    mov.l	.Ladx_tlk99,r5
    cmp/eq	#1,r0
    bf	.Ladx_tlk100
    mov.w	.Ladx_tlk101,r2
    bra	.Ladx_tlk102
    mov.l	r2,@r5
.Ladx_tlk100:
    cmp/eq	#2,r0
    bf	.Ladx_tlk102
    mov.w	.Ladx_tlk103,r3
    mov.l	r3,@r5
.Ladx_tlk102:
    mov.l	.Ladx_tlk104,r2
    rts
    mov.l	r4,@r2
.Ladx_tlk91:
    .word	0x0099
.Ladx_tlk93:
    .word	0x00a4
.Ladx_tlk98:
    .word	0x0094
.Ladx_tlk101:
    .word	0x176a
.Ladx_tlk103:
    .word	0x1388
.Ladx_tlk82:
    .long	_ADXCRS_Lock
.Ladx_tlk83:
    .long	_ADXRNA_SetTransSw
.Ladx_tlk84:
    .long	_ADXRNA_SetPlaySw
.Ladx_tlk85:
    .long	_ADXSJD_Stop
.Ladx_tlk87:
    .long	_ADXSTM_Stop
.Ladx_tlk88:
    .long	_ADXSTM_Close
.Ladx_tlk94:
    .long	adx_tsvr_extra18
.Ladx_tlk95:
    .long	_ADXCRS_Unlock
.Ladx_tlk97:
    .long	_LSC_Stop
.Ladx_tlk99:
    .long	.Ladx_tlk_BSG
.Ladx_tlk104:
    .long	.Ladx_tlk_DSG
    .size _ADXT_SetTimeMode,.-_ADXT_SetTimeMode

    .global _ADXT_GetTimeSfreq
    .type _ADXT_GetTimeSfreq,@function
// @verified - d
_ADXT_GetTimeSfreq:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    mov	r5,r13
    mov.l	r12,@-r15
    mov	r6,r12
    sts.l	pr,@-r15
    mov.b	@(1,r14),r0
    cmp/eq	#3,r0
    bt.s	.Ladx_tlk105
    mov	r0,r4
    mov	r4,r0
    cmp/eq	#4,r0
    bf	.Ladx_tlk106
.Ladx_tlk105:
    mov.l	.Ladx_tlk107,r3
    mov	r13,r5
    mov	r12,r6
    jsr	@r3
    mov.l	@(12,r14),r4
    bra	.Ladx_tlk108
    nop
.Ladx_tlk106:
    mov.b	@(1,r14),r0
    cmp/eq	#5,r0
    bf	.Ladx_tlk109
    mov.w	.Ladx_tlk110,r0
    mov.b	@(r0,r14),r2
    tst	r2,r2
    bf	.Ladx_tlk111
    mov.l	.Ladx_tlk112,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	.Ladx_tlk113,r3
    mov.l	r0,@r13
    jsr	@r3
    mov.l	@(4,r14),r4
    bra	.Ladx_tlk114
    nop
.Ladx_tlk111:
    mov.l	.Ladx_tlk115,r3
    mov.w	.Ladx_tlk116,r0
    jsr	@r3
    mov.l	@(r0,r14),r4
    mov.l	r0,@r13
    mov.l	.Ladx_tlk117,r3
    mov.w	.Ladx_tlk116,r0
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tlk114:
    mov.l	.Ladx_tlk118,r2
    mov.l	r0,@r12
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	.Ladx_tlk119,r3
    jsr	@r3
    mov	#16,r1
    mov.l	@r13,r2
    mul.l	r0,r2
    sts	macl,r2
    bra	.Ladx_tlk108
    mov.l	r2,@r13
.Ladx_tlk109:
    mov	#1,r3
    mov	#0,r1
    mov.l	r1,@r13
    mov.l	r3,@r12
.Ladx_tlk108:
    mov.w	.Ladx_tlk120,r0
    mov.l	@r13,r2
    mov.l	@(r0,r14),r3
    add	r3,r2
    mov.l	r2,@r13
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXT_GetTimeSfreq,.-_ADXT_GetTimeSfreq

    .global _ADXT_GetTime
    .type _ADXT_GetTime,@function
// @verified - d
_ADXT_GetTime:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Ladx_tlk121,r2
    mov	r4,r14
    mov.l	r6,@(8,r15)
    mov.l	@r2,r3
    tst	r3,r3
    bf.s	.Ladx_tlk122
    mov	r5,r13
    mov.l	@(8,r15),r6
    mov	r13,r5
    bsr	_ADXT_GetTimeSfreq
    mov	r14,r4
    bra	.Ladx_tlk123
    nop
.Ladx_tlk122:
    mov.l	.Ladx_tlk124,r12
    mov.l	.Ladx_tlk125,r11
    fldi0	fr3
    fmov	fr3,@r12
    mov.b	@(1,r14),r0
    cmp/eq	#3,r0
    bt.s	.Ladx_tlk126
    mov	r0,r4
    mov	r4,r0
    cmp/eq	#4,r0
    bf	.Ladx_tlk127
.Ladx_tlk126:
    mov	#114,r0
    mov.b	@(r0,r14),r3
    tst	r3,r3
    bf	.Ladx_tlk128
    mov.l	.Ladx_tlk129,r1
    mov.w	.Ladx_tlk130,r0
    mov.l	@r1,r2
    mov.l	@(r0,r14),r3
    add	#-4,r0
    mov.l	@(r0,r14),r1
    sub	r3,r2
    mov	#100,r3
    mul.l	r3,r2
    sts	macl,r2
    add	r1,r2
    bra	.Ladx_tlk131
    mov.l	r2,@r13
.Ladx_tlk110:
    .word	0x0099
.Ladx_tlk116:
    .word	0x00a4
.Ladx_tlk120:
    .word	0x0088
.Ladx_tlk130:
    .word	0x00a0
    .word	0x0000
.Ladx_tlk107:
    .long	_ADXRNA_GetTime
.Ladx_tlk112:
    .long	_ADXSJD_GetTotalNumSmpl
.Ladx_tlk113:
    .long	_ADXSJD_GetSfreq
.Ladx_tlk115:
    .long	adx_tsvr_extra40
.Ladx_tlk117:
    .long	adx_tsvr_extra36
.Ladx_tlk118:
    .long	_ADXSJD_GetOutBps
.Ladx_tlk119:
    .long	__divls
.Ladx_tlk121:
    .long	.Ladx_tlk_DSG
.Ladx_tlk124:
    .long	.Ladx_tlk_BSG+4
.Ladx_tlk125:
    .long	.Ladx_tlk_BSG
.Ladx_tlk129:
    .long	_adxt_vsync_cnt
.Ladx_tlk128:
    mov.w	.Ladx_tlk132,r0
    mov.l	@(r0,r14),r3
    mov.l	r3,@r13
.Ladx_tlk131:
    mov	r15,r6
    mov	r15,r5
    add	#4,r6
    bsr	_ADXT_GetTimeSfreq
    mov	r14,r4
    mov.l	@r15,r2
    mova	.Ladx_tlk133,r0
    mov.l	@(4,r15),r3
    lds	r2,fpul
    mov.l	@r11,r2
    float	fpul,fr3
    lds	r3,fpul
    mov.l	@r13,r3
    float	fpul,fr2
    lds	r3,fpul
    fdiv	fr2,fr3
    float	fpul,fr2
    lds	r2,fpul
    float	fpul,fr1
    fdiv	fr1,fr2
    fsub	fr2,fr3
    fmov	@r0,fr2
    mova	.Ladx_tlk134,r0
    fmul	fr2,fr3
    fmov	fr3,@r12
    fmov	@r12,fr1
    fmov	@r0,fr3
    fcmp/gt	fr3,fr1
    bt	.Ladx_tlk135
    mova	.Ladx_tlk136,r0
    fmov	@r12,fr0
    fmov	@r0,fr1
    fcmp/gt	fr0,fr1
    bf	.Ladx_tlk137
.Ladx_tlk135:
    mov.l	.Ladx_tlk138,r2
    mov	r15,r6
    mov	r15,r5
    add	#4,r6
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	@r15,r3
    mov.l	@(4,r15),r2
    lds	r3,fpul
    mov.l	@r11,r3
    mov.l	.Ladx_tlk139,r1
    float	fpul,fr3
    lds	r2,fpul
    mov.w	.Ladx_tlk132,r0
    float	fpul,fr2
    lds	r3,fpul
    fdiv	fr2,fr3
    float	fpul,fr2
    fmul	fr2,fr3
    ftrc	fr3,fpul
    sts	fpul,r3
    mov.l	r3,@(r0,r14)
    add	#4,r0
    mov.l	@r1,r2
    bra	.Ladx_tlk137
    mov.l	r2,@(r0,r14)
.Ladx_tlk127:
    mov.b	@(1,r14),r0
    cmp/eq	#5,r0
    bf	.Ladx_tlk140
    mov.w	.Ladx_tlk141,r0
    mov.b	@(r0,r14),r2
    tst	r2,r2
    bf	.Ladx_tlk142
    mov.l	.Ladx_tlk143,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	.Ladx_tlk144,r3
    mov.l	r0,@r15
    jsr	@r3
    mov.l	@(4,r14),r4
    bra	.Ladx_tlk145
    nop
.Ladx_tlk142:
    mov.l	.Ladx_tlk146,r3
    mov.w	.Ladx_tlk147,r0
    jsr	@r3
    mov.l	@(r0,r14),r4
    mov.l	r0,@r15
    mov.l	.Ladx_tlk148,r3
    mov.w	.Ladx_tlk147,r0
    jsr	@r3
    mov.l	@(r0,r14),r4
.Ladx_tlk145:
    mov.l	.Ladx_tlk149,r3
    mov.l	r0,@(4,r15)
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	.Ladx_tlk150,r2
    jsr	@r2
    mov	#16,r1
    mov.l	@r15,r3
    mul.l	r0,r3
    mov.w	.Ladx_tlk132,r0
    sts	macl,r3
    lds	r3,fpul
    mov.l	r3,@r15
    mov.l	@(4,r15),r2
    float	fpul,fr3
    mov.l	@r11,r3
    lds	r2,fpul
    float	fpul,fr2
    lds	r3,fpul
    fdiv	fr2,fr3
    float	fpul,fr2
    fmul	fr2,fr3
    ftrc	fr3,fpul
    sts	fpul,r3
    mov.l	r3,@r13
    mov.l	@(r0,r14),r2
    add	#1,r2
    add	r2,r3
    bra	.Ladx_tlk137
    mov.l	r3,@r13
.Ladx_tlk140:
    mov	#0,r1
    mov.l	r1,@r13
.Ladx_tlk137:
    mov.w	.Ladx_tlk151,r0
    mov.l	@r13,r2
    mov.l	@(r0,r14),r3
    add	r3,r2
    mov.l	r2,@r13
    mov.l	@r11,r3
    mov.l	@(8,r15),r1
    mov.l	r3,@r1
.Ladx_tlk123:
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXT_GetTime,.-_ADXT_GetTime

    .global _ADXT_GetTimeReal
    .type _ADXT_GetTimeReal,@function
// @verified - d
_ADXT_GetTimeReal:
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r6
    add	#4,r6
    bsr	_ADXT_GetTime
    mov	r15,r5
    mov.l	@r15,r2
    mova	.Ladx_tlk152,r0
    mov.l	@(4,r15),r3
    lds	r2,fpul
    float	fpul,fr3
    lds	r3,fpul
    float	fpul,fr2
    fdiv	fr2,fr3
    fmov	@r0,fr2
    fmul	fr2,fr3
    ftrc	fr3,fpul
    add	#8,r15
    lds.l	@r15+,pr
    rts
    sts	fpul,r0
.Ladx_tlk132:
    .word	0x009c
.Ladx_tlk141:
    .word	0x0099
.Ladx_tlk147:
    .word	0x00a4
.Ladx_tlk151:
    .word	0x0088
.Ladx_tlk133:
    .long	0x447a0000
.Ladx_tlk134:
    .long	0x42700000
.Ladx_tlk136:
    .long	0xc2700000
.Ladx_tlk138:
    .long	_ADXRNA_GetTime
.Ladx_tlk139:
    .long	_adxt_vsync_cnt
.Ladx_tlk143:
    .long	_ADXSJD_GetTotalNumSmpl
.Ladx_tlk144:
    .long	_ADXSJD_GetSfreq
.Ladx_tlk146:
    .long	adx_tsvr_extra40
.Ladx_tlk148:
    .long	adx_tsvr_extra36
.Ladx_tlk149:
    .long	_ADXSJD_GetOutBps
.Ladx_tlk150:
    .long	__divls
.Ladx_tlk152:
    .long	0x42c80000
    .size _ADXT_GetTimeReal,.-_ADXT_GetTimeReal

    .global _ADXT_GetNumSmpl
    .type _ADXT_GetNumSmpl,@function
// @verified - d
_ADXT_GetNumSmpl:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.b	@(1,r14),r0
    mov	#2,r3
    cmp/ge	r3,r0
    bf	.Ladx_tlk153
    mov.w	.Ladx_tlk154,r0
    mov.b	@(r0,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk155
    mov.w	.Ladx_tlk156,r0
    mov.l	.Ladx_tlk157,r2
    mov.l	@(r0,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk155:
    mov.l	.Ladx_tlk158,r2
    mov.l	@(4,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk153:
    mov	#0,r0
    rts
    mov.l	@r15+,r14
    .size _ADXT_GetNumSmpl,.-_ADXT_GetNumSmpl

    .global _ADXT_GetSfreq
    .type _ADXT_GetSfreq,@function
// @verified - d
_ADXT_GetSfreq:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.b	@(1,r14),r0
    mov	#2,r3
    cmp/ge	r3,r0
    bf	.Ladx_tlk159
    mov.w	.Ladx_tlk154,r0
    mov.b	@(r0,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk160
    mov.w	.Ladx_tlk156,r0
    mov.l	.Ladx_tlk161,r2
    mov.l	@(r0,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk160:
    mov.l	.Ladx_tlk162,r2
    mov.l	@(4,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk159:
    mov	#0,r0
    rts
    mov.l	@r15+,r14
    .size _ADXT_GetSfreq,.-_ADXT_GetSfreq

    .global _ADXT_GetNumChan
    .type _ADXT_GetNumChan,@function
// @verified - d
_ADXT_GetNumChan:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.b	@(1,r14),r0
    mov	#2,r3
    cmp/ge	r3,r0
    bf	.Ladx_tlk163
    mov.w	.Ladx_tlk154,r0
    mov.b	@(r0,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk164
    mov.w	.Ladx_tlk156,r0
    mov.l	.Ladx_tlk165,r2
    mov.l	@(r0,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk164:
    mov.l	.Ladx_tlk166,r2
    mov.l	@(4,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk163:
    mov	#0,r0
    rts
    mov.l	@r15+,r14
    .size _ADXT_GetNumChan,.-_ADXT_GetNumChan

    .global _ADXT_GetHdrLen
    .type _ADXT_GetHdrLen,@function
// @verified - d
_ADXT_GetHdrLen:
    add	#-4,r15
    mov	r4,r3
    mov.l	r4,@r15
    mov.b	@(1,r3),r0
    mov	#2,r3
    cmp/ge	r3,r0
    bf	.Ladx_tlk167
    mov.l	@r15,r4
    mov.l	.Ladx_tlk168,r2
    mov.l	@(4,r4),r4
    jmp	@r2
    add	#4,r15
.Ladx_tlk167:
    mov	#0,r0
    rts
    add	#4,r15
    .size _ADXT_GetHdrLen,.-_ADXT_GetHdrLen

    .global _ADXT_GetFmtBps
    .type _ADXT_GetFmtBps,@function
// @verified - d
_ADXT_GetFmtBps:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.b	@(1,r14),r0
    mov	#2,r3
    cmp/ge	r3,r0
    bf	.Ladx_tlk169
    mov.w	.Ladx_tlk154,r0
    mov.b	@(r0,r14),r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk170
    mov.w	.Ladx_tlk156,r0
    mov.l	.Ladx_tlk171,r2
    mov.l	@(r0,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk170:
    mov.l	.Ladx_tlk172,r2
    mov.l	@(4,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk169:
    mov	#0,r0
    rts
    mov.l	@r15+,r14
    .size _ADXT_GetFmtBps,.-_ADXT_GetFmtBps

    .global _ADXT_SetOutPan
    .type _ADXT_SetOutPan,@function
// @verified - d
_ADXT_SetOutPan:
    mov.l	r14,@-r15
    mov	r4,r2
    mov	r5,r3
    mov	r4,r14
    add	#66,r2
    shll	r3
    add	r2,r3
    mov.w	r6,@r3
    mov.b	@(3,r14),r0
    cmp/ge	r0,r5
    bt	.Ladx_tlk173
    mov.l	.Ladx_tlk174,r2
    mov.l	@(12,r14),r4
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk173:
    mov.l	.Ladx_tlk175,r2
    mov.l	.Ladx_tlk176,r4
    jmp	@r2
    mov.l	@r15+,r14
    .size _ADXT_SetOutPan,.-_ADXT_SetOutPan

    .global _ADXT_GetOutPan
    .type _ADXT_GetOutPan,@function
// @verified - d
_ADXT_GetOutPan:
    mov	r4,r3
    mov	r5,r0
    add	#66,r3
    shll	r0
    rts
    mov.w	@(r0,r3),r0
    .size _ADXT_GetOutPan,.-_ADXT_GetOutPan

    .global _ADXT_SetOutVol
    .type _ADXT_SetOutVol,@function
// @verified - d
_ADXT_SetOutVol:
    mov	r4,r3
    mov.l	r4,@-r15
    mov	#64,r0
    mov.w	r5,@(r0,r3)
    mov.l	@r15,r4
    mov.l	.Ladx_tlk177,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
.Ladx_tlk154:
    .word	0x0099
.Ladx_tlk156:
    .word	0x00a4
    .word	0x0000
.Ladx_tlk157:
    .long	adx_tsvr_extra40
.Ladx_tlk158:
    .long	_ADXSJD_GetTotalNumSmpl
.Ladx_tlk161:
    .long	adx_tsvr_extra36
.Ladx_tlk162:
    .long	_ADXSJD_GetSfreq
.Ladx_tlk165:
    .long	adx_tsvr_extra37
.Ladx_tlk166:
    .long	_ADXSJD_GetNumChan
.Ladx_tlk168:
    .long	_ADXSJD_GetHdrLen
.Ladx_tlk171:
    .long	adx_tsvr_extra38
.Ladx_tlk172:
    .long	_ADXSJD_GetFmtBps
.Ladx_tlk174:
    .long	_ADXRNA_SetOutPan
.Ladx_tlk176:
    .long	.Ladx_tlk_CSG
.Ladx_tlk175:
    .long	_ADXERR_CallErrFunc1
.Ladx_tlk177:
    .long	_ADXRNA_SetOutVol
    .size _ADXT_SetOutVol,.-_ADXT_SetOutVol

    .global _ADXT_GetOutVol
    .type _ADXT_GetOutVol,@function
// @verified - d
_ADXT_GetOutVol:
    mov	#64,r0
    rts
    mov.w	@(r0,r4),r0
    .size _ADXT_GetOutVol,.-_ADXT_GetOutVol

    .global _ADXT_SetSvrFreq
    .type _ADXT_SetSvrFreq,@function
// @verified - d
_ADXT_SetSvrFreq:
    rts
    mov.l	r5,@(56,r4)
    .size _ADXT_SetSvrFreq,.-_ADXT_SetSvrFreq

    .global _ADXT_SetReloadTime
    .type _ADXT_SetReloadTime,@function
// @verified - d
_ADXT_SetReloadTime:
    lds	r6,fpul
    float	fpul,fr3
    fmul	fr4,fr3
    ftrc	fr3,fpul
    sts	fpul,r3
    cmp/pz	r3
    bt	.Ladx_tlk178
    add	#31,r3
.Ladx_tlk178:
    mov	#-5,r2
    shad	r2,r3
    mul.l	r5,r3
    sts	macl,r3
    mov	r3,r2
    shll2	r3
    shll	r3
    add	r2,r3
    shll	r3
    mov	r3,r5
    cmp/pz	r5
    bt	.Ladx_tlk179
    mov.w	.Ladx_tlk180,r3
    add	r3,r5
.Ladx_tlk179:
    mov	#60,r0
    mov.w	@(r0,r4),r6
    mov	#-11,r3
    shad	r3,r5
    cmp/ge	r6,r5
    bf.s	.Ladx_tlk181
    mov	#62,r0
    mov	r6,r5
.Ladx_tlk181:
    rts
    mov.w	r5,@(r0,r4)
    .size _ADXT_SetReloadTime,.-_ADXT_SetReloadTime

    .global _ADXT_SetReloadSct
    .type _ADXT_SetReloadSct,@function
// @verified - d
_ADXT_SetReloadSct:
    mov	#62,r0
    rts
    mov.w	r5,@(r0,r4)
    .size _ADXT_SetReloadSct,.-_ADXT_SetReloadSct

    .global _ADXT_GetNumSctIbuf
    .type _ADXT_GetNumSctIbuf,@function
// @verified - d
_ADXT_GetNumSctIbuf:
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r3
    mov.l	r4,@r15
    mov.l	@(20,r3),r2
    tst	r2,r2
    bt	.Ladx_tlk182
    mov.l	@r15,r0
    mov	#1,r5
    mov.l	@(20,r0),r0
    mov.l	r0,@(4,r15)
    mov.l	@r0,r0
    mov.l	@(36,r0),r0
    jsr	@r0
    mov.l	@(4,r15),r4
    cmp/pz	r0
    bt	.Ladx_tlk183
    mov.w	.Ladx_tlk180,r3
    add	r3,r0
.Ladx_tlk183:
    mov	#-11,r3
    add	#8,r15
    lds.l	@r15+,pr
    rts
    shad	r3,r0
.Ladx_tlk182:
    mov	#0,r0
    add	#8,r15
    lds.l	@r15+,pr
    rts
    nop
    .size _ADXT_GetNumSctIbuf,.-_ADXT_GetNumSctIbuf

    .global _ADXT_GetIbufRemainTime
    .type _ADXT_GetIbufRemainTime,@function
// @verified - d
_ADXT_GetIbufRemainTime:
    mov.l	r14,@-r15
    fmov	fr15,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    bsr	_ADXT_GetStat
    fldi0	fr15
    mov	#2,r2
    cmp/ge	r2,r0
    bf	.Ladx_tlk184
    mov.l	@(20,r14),r1
    tst	r1,r1
    bt	.Ladx_tlk184
    mov.l	@(20,r14),r3
    mov	#1,r5
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(36,r2),r1
    jsr	@r1
    mov	r3,r4
    mov.l	r0,@r15
    bsr	_ADXT_GetNumChan
    mov	r14,r4
    mov.l	r0,@(4,r15)
    bsr	_ADXT_GetSfreq
    mov	r14,r4
    lds	r0,fpul
    mov.l	@(4,r15),r0
    mov.l	.Ladx_tlk185,r2
    float	fpul,fr3
    mov	r0,r3
    shll2	r0
    shll	r0
    add	r3,r0
    shll	r0
    fmov	fr3,fr4
    jsr	@r2
    mov.l	@r15,r1
    shll2	r0
    shll2	r0
    shll	r0
    lds	r0,fpul
    float	fpul,fr3
    fmov	fr3,fr15
    fdiv	fr4,fr15
.Ladx_tlk184:
    fmov	fr15,fr0
    add	#8,r15
    lds.l	@r15+,pr
    fmov	@r15+,fr15
    rts
    mov.l	@r15+,r14
    .size _ADXT_GetIbufRemainTime,.-_ADXT_GetIbufRemainTime

    .global _ADXT_IsIbufSafety
    .type _ADXT_IsIbufSafety,@function
// @verified - d
_ADXT_IsIbufSafety:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.l	@(20,r14),r3
    tst	r3,r3
    bt	.Ladx_tlk186
    mov.l	@(20,r14),r3
    mov	#1,r5
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(36,r2),r1
    jsr	@r1
    mov	r3,r4
    mov	r0,r4
    mov	#62,r0
    mov.w	@(r0,r14),r3
    shll8	r3
    shll2	r3
    shll	r3
    cmp/ge	r3,r4
    bf	.Ladx_tlk186
    mov	#1,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_tlk186:
    mov	#0,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXT_IsIbufSafety,.-_ADXT_IsIbufSafety

    .global _ADXT_SetAutoRcvr
    .type _ADXT_SetAutoRcvr,@function
// @verified - d
_ADXT_SetAutoRcvr:
    mov	#109,r0
    rts
    mov.b	r5,@(r0,r4)
    .size _ADXT_SetAutoRcvr,.-_ADXT_SetAutoRcvr

    .global _ADXT_IsCompleted
    .type _ADXT_IsCompleted,@function
// @verified - d
_ADXT_IsCompleted:
    mov.b	@(1,r4),r0
    cmp/eq	#5,r0
    movt	r0
    rts
    nop
.Ladx_tlk180:
    .word	0x07ff
    .word	0x0000
.Ladx_tlk185:
    .long	__divls
    .size _ADXT_IsCompleted,.-_ADXT_IsCompleted

    .global _ADXT_ExecServer
    .type _ADXT_ExecServer,@function
// @verified - d
_ADXT_ExecServer:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    mov.l	.Ladx_tlk187,r3
    jsr	@r3
    nop
    mov.l	.Ladx_tlk188,r2
    jsr	@r2
    mov	r0,r13
    mov.l	.Ladx_tlk187,r3
    jsr	@r3
    nop
    mov.l	.Ladx_tlk189,r8
    mov	r0,r5
    mov	r0,r14
    jsr	@r8
    mov	r13,r4
    mov.l	.Ladx_tlk190,r3
    mov.l	.Ladx_tlk191,r2
    jsr	@r3
    mov.l	r0,@r2
    mov.l	.Ladx_tlk187,r1
    jsr	@r1
    nop
    mov	r0,r5
    mov	r0,r12
    jsr	@r8
    mov	r14,r4
    mov.l	.Ladx_tlk192,r2
    mov.l	.Ladx_tlk193,r3
    jsr	@r2
    mov.l	r0,@r3
    mov.l	.Ladx_tlk187,r1
    jsr	@r1
    nop
    mov	r0,r5
    mov	r0,r11
    jsr	@r8
    mov	r12,r4
    mov.l	.Ladx_tlk194,r2
    mov.l	.Ladx_tlk195,r3
    jsr	@r2
    mov.l	r0,@r3
    mov.l	.Ladx_tlk187,r1
    jsr	@r1
    nop
    mov	r0,r5
    mov	r0,r14
    jsr	@r8
    mov	r11,r4
    mov.l	.Ladx_tlk196,r4
    mov.w	.Ladx_tlk197,r10
    mov.l	.Ladx_tlk198,r3
    mov	r4,r12
    mov.w	.Ladx_tlk199,r11
    add	r4,r10
    mov.l	.Ladx_tlk200,r9
    mov.l	r0,@r3
.Ladx_tlk201:
    mov	r12,r4
    mov.b	@r4,r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk202
    jsr	@r9
    nop
.Ladx_tlk202:
    add	r11,r12
    cmp/hs	r10,r12
    bf	.Ladx_tlk201
    mov.l	.Ladx_tlk203,r3
    jsr	@r3
    nop
    mov.l	.Ladx_tlk187,r2
    jsr	@r2
    nop
    mov	r0,r5
    mov	r0,r12
    jsr	@r8
    mov	r14,r4
    mov.l	.Ladx_tlk204,r3
    mov	r12,r5
    mov.l	r0,@r3
    jsr	@r8
    mov	r13,r4
    mov.l	.Ladx_tlk205,r2
    mov.l	r0,@r2
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXT_ExecServer,.-_ADXT_ExecServer

    .global _ADXT_GetErrCode
    .type _ADXT_GetErrCode,@function
// @verified - d
_ADXT_GetErrCode:
    mov	#96,r0
    rts
    mov.w	@(r0,r4),r0
    .size _ADXT_GetErrCode,.-_ADXT_GetErrCode

    .global _ADXT_ClearErrCode
    .type _ADXT_ClearErrCode,@function
// @verified - d
_ADXT_ClearErrCode:
    mov	#96,r0
    mov	#0,r5
    mov.w	r5,@(r0,r4)
    mov	#100,r0
    mov.l	r5,@(r0,r4)
    mov	#104,r0
    mov.w	r5,@(r0,r4)
    mov	#106,r0
    rts
    mov.w	r5,@(r0,r4)
    .size _ADXT_ClearErrCode,.-_ADXT_ClearErrCode

    .global _ADXT_GetLpCnt
    .type _ADXT_GetLpCnt,@function
// @verified - d
_ADXT_GetLpCnt:
    mov	#76,r0
    rts
    mov.l	@(r0,r4),r0
    .size _ADXT_GetLpCnt,.-_ADXT_GetLpCnt

    .global _ADXT_SetLpFlg
    .type _ADXT_SetLpFlg,@function
// @verified - d
_ADXT_SetLpFlg:
    mov	#108,r0
    rts
    mov.b	r5,@(r0,r4)
    .size _ADXT_SetLpFlg,.-_ADXT_SetLpFlg

    .global _ADXT_GetInputSj
    .type _ADXT_GetInputSj,@function
// @verified - d
_ADXT_GetInputSj:
    rts
    mov.l	@(20,r4),r0
    .size _ADXT_GetInputSj,.-_ADXT_GetInputSj

    .global _ADXT_SetWaitPlayStart
    .type _ADXT_SetWaitPlayStart,@function
// @verified - d
_ADXT_SetWaitPlayStart:
    mov	#112,r0
    rts
    mov.b	r5,@(r0,r4)
    .size _ADXT_SetWaitPlayStart,.-_ADXT_SetWaitPlayStart

    .global _ADXT_IsReadyPlayStart
    .type _ADXT_IsReadyPlayStart,@function
// @verified - d
_ADXT_IsReadyPlayStart:
    mov	#113,r0
    rts
    mov.b	@(r0,r4),r0
.Ladx_tlk199:
    .word	0x00b0
.Ladx_tlk197:
    .word	0x0580
    .word	0x0000
.Ladx_tlk187:
    .long	_syTmrGetCount
.Ladx_tlk188:
    .long	_ADXSJD_ExecServer
.Ladx_tlk189:
    .long	_syTmrDiffCount
.Ladx_tlk191:
    .long	.Ladx_tlk_DSG+8
.Ladx_tlk190:
    .long	_ADXRNA_ExecServer
.Ladx_tlk193:
    .long	.Ladx_tlk_DSG+12
.Ladx_tlk192:
    .long	_ADXF_ExecServer
.Ladx_tlk195:
    .long	.Ladx_tlk_DSG+16
.Ladx_tlk194:
    .long	_ADXSTM_ExecServer
.Ladx_tlk198:
    .long	.Ladx_tlk_DSG+20
.Ladx_tlk196:
    .long	_adxt_obj
.Ladx_tlk200:
    .long	adx_tsvr_extra7
.Ladx_tlk203:
    .long	_LSC_ExecServer
.Ladx_tlk204:
    .long	.Ladx_tlk_DSG+24
.Ladx_tlk205:
    .long	.Ladx_tlk_DSG+4
    .size _ADXT_IsReadyPlayStart,.-_ADXT_IsReadyPlayStart

    .global _ADXT_Pause
    .type _ADXT_Pause,@function
// @verified - d
_ADXT_Pause:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	r5,@(8,r15)
    mov	r4,r14
    bsr	_ADXT_GetStat
    mov	r14,r4
    mov.l	@(8,r15),r2
    mov	r0,r4
    mov	#114,r0
    mov.b	r2,@(r0,r14)
    mov	r4,r0
    cmp/eq	#3,r0
    bt	.Ladx_tlk206
    mov	r4,r0
    cmp/eq	#4,r0
    bf	.Ladx_tlk207
.Ladx_tlk206:
    mov.l	@(8,r15),r0
    cmp/eq	#1,r0
    bf	.Ladx_tlk208
    mov.l	.Ladx_tlk209,r2
    mov	#0,r5
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tlk210,r4
.Ladx_tlk211:
    dt	r4
    bf	.Ladx_tlk211
    mov.l	.Ladx_tlk212,r2
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tlk213,r3
    mov	r15,r6
    mov	r15,r5
    add	#4,r6
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	@r15,r2
    mov.l	@(4,r15),r3
    lds	r2,fpul
    mov.l	.Ladx_tlk214,r2
    mov.w	.Ladx_tlk215,r0
    float	fpul,fr3
    lds	r3,fpul
    mov.l	@r2,r3
    float	fpul,fr2
    lds	r3,fpul
    fdiv	fr2,fr3
    float	fpul,fr2
    fmul	fr2,fr3
    ftrc	fr3,fpul
    sts	fpul,r3
    bra	.Ladx_tlk207
    mov.l	r3,@(r0,r14)
.Ladx_tlk208:
    mov.l	.Ladx_tlk209,r3
    mov	#1,r5
    jsr	@r3
    mov.l	@(12,r14),r4
    mov.l	.Ladx_tlk213,r2
    mov	r15,r6
    mov	r15,r5
    add	#4,r6
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	@r15,r3
    mov.l	@(4,r15),r2
    lds	r3,fpul
    mov.w	.Ladx_tlk215,r0
    float	fpul,fr3
    lds	r2,fpul
    mov.l	.Ladx_tlk214,r2
    float	fpul,fr2
    mov.l	@r2,r3
    lds	r3,fpul
    fdiv	fr2,fr3
    float	fpul,fr2
    fmul	fr2,fr3
    ftrc	fr3,fpul
    sts	fpul,r3
    mov.l	r3,@(r0,r14)
    add	#4,r0
    mov.l	.Ladx_tlk216,r3
    mov.l	@r3,r1
    mov.l	r1,@(r0,r14)
.Ladx_tlk207:
    add	#12,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXT_Pause,.-_ADXT_Pause

    .global _ADXT_SetDrctLvl
    .type _ADXT_SetDrctLvl,@function
// @verified - d
_ADXT_SetDrctLvl:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk217,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_SetDrctLvl,.-_ADXT_SetDrctLvl

    .global _ADXT_GetDrctLvl
    .type _ADXT_GetDrctLvl,@function
// @verified - d
_ADXT_GetDrctLvl:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Ladx_tlk218,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_GetDrctLvl,.-_ADXT_GetDrctLvl

    .global _ADXT_SetFx
    .type _ADXT_SetFx,@function
// @verified - d
_ADXT_SetFx:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk219,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_SetFx,.-_ADXT_SetFx

    .global _ADXT_GetFx
    .type _ADXT_GetFx,@function
// @verified - d
_ADXT_GetFx:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk220,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_GetFx,.-_ADXT_GetFx

    .global _ADXT_SetFilter
    .type _ADXT_SetFilter,@function
// @verified - d
_ADXT_SetFilter:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk221,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_SetFilter,.-_ADXT_SetFilter

    .global _ADXT_GetFilter
    .type _ADXT_GetFilter,@function
// @verified - d
_ADXT_GetFilter:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk222,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_GetFilter,.-_ADXT_GetFilter

    .global _ADXT_SetTranspose
    .type _ADXT_SetTranspose,@function
// @verified - d
_ADXT_SetTranspose:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk223,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_SetTranspose,.-_ADXT_SetTranspose

    .global _ADXT_GetTranspose
    .type _ADXT_GetTranspose,@function
// @verified - d
_ADXT_GetTranspose:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk224,r3
    mov.l	@(12,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_GetTranspose,.-_ADXT_GetTranspose

    .global _ADXT_EntryErrFunc
    .type _ADXT_EntryErrFunc,@function
// @verified - d
_ADXT_EntryErrFunc:
    mov.l	.Ladx_tlk225,r3
    jmp	@r3
    nop
    .size _ADXT_EntryErrFunc,.-_ADXT_EntryErrFunc

    .global _ADXT_SetPauseBuf
    .type _ADXT_SetPauseBuf,@function
// @verified - d
_ADXT_SetPauseBuf:
    mov.w	.Ladx_tlk226,r0
    rts
    nop
    .size _ADXT_SetPauseBuf,.-_ADXT_SetPauseBuf

    .global _ADXT_DiscardSmpl
    .type _ADXT_DiscardSmpl,@function
// @verified - d
_ADXT_DiscardSmpl:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	#114,r0
    mov	r4,r14
    mov.b	@(r0,r14),r3
    tst	r3,r3
    bf	.Ladx_tlk227
    mov	#0,r0
    add	#12,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_tlk215:
    .word	0x009c
.Ladx_tlk226:
    .word	0x4000
    .word	0x0000
.Ladx_tlk209:
    .long	_ADXRNA_SetPlaySw
.Ladx_tlk210:
    .long	0x0007a120
.Ladx_tlk212:
    .long	_mwRnaAdjustBuf
.Ladx_tlk213:
    .long	_ADXRNA_GetTime
.Ladx_tlk214:
    .long	.Ladx_tlk_BSG
.Ladx_tlk216:
    .long	_adxt_vsync_cnt
.Ladx_tlk217:
    .long	_mwRnaSetDrctLvl
.Ladx_tlk218:
    .long	_mwRnaGetDrctLvl
.Ladx_tlk219:
    .long	_mwRnaSetFx
.Ladx_tlk220:
    .long	_mwRnaGetFx
.Ladx_tlk221:
    .long	_mwRnaSetFilter
.Ladx_tlk222:
    .long	_mwRnaGetFilter
.Ladx_tlk223:
    .long	_mwRnaSetPitch
.Ladx_tlk224:
    .long	_mwRnaGetPitch
.Ladx_tlk225:
    .long	_ADXERR_EntryErrFunc
.Ladx_tlk227:
    mov.l	.Ladx_tlk228,r3
    jsr	@r3
    mov.l	@(12,r14),r4
    bsr	_ADXT_ExecServer
    mov.l	r0,@(8,r15)
    mov.l	.Ladx_tlk229,r2
    mov	r15,r6
    mov	r15,r5
    add	#4,r6
    jsr	@r2
    mov.l	@(12,r14),r4
    mov.l	@r15,r3
    mov.l	@(4,r15),r2
    lds	r3,fpul
    mov.w	.Ladx_tlk230,r0
    float	fpul,fr3
    lds	r2,fpul
    mov.l	.Ladx_tlk231,r2
    float	fpul,fr2
    mov.l	@r2,r3
    lds	r3,fpul
    fdiv	fr2,fr3
    float	fpul,fr2
    fmul	fr2,fr3
    ftrc	fr3,fpul
    sts	fpul,r3
    mov.l	r3,@(r0,r14)
    add	#4,r0
    mov.l	.Ladx_tlk232,r3
    mov.l	@r3,r1
    mov.l	r1,@(r0,r14)
    mov.l	@(8,r15),r0
    add	#12,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXT_DiscardSmpl,.-_ADXT_DiscardSmpl

    .global _ADXT_SetTimeOfst
    .type _ADXT_SetTimeOfst,@function
// @verified - d
_ADXT_SetTimeOfst:
    mov.w	.Ladx_tlk233,r0
    rts
    mov.l	r5,@(r0,r4)
    .size _ADXT_SetTimeOfst,.-_ADXT_SetTimeOfst

    .global _ADXT_SetLnkSw
    .type _ADXT_SetLnkSw,@function
// @verified - d
_ADXT_SetLnkSw:
    mov.w	.Ladx_tlk234,r0
    rts
    mov.b	r5,@(r0,r4)
    .size _ADXT_SetLnkSw,.-_ADXT_SetLnkSw

    .global _ADXT_GetLnkSw
    .type _ADXT_GetLnkSw,@function
// @verified - d
_ADXT_GetLnkSw:
    mov.w	.Ladx_tlk234,r0
    rts
    mov.b	@(r0,r4),r0
    .size _ADXT_GetLnkSw,.-_ADXT_GetLnkSw

    .global _ADXT_EntryFltFunc
    .type _ADXT_EntryFltFunc,@function
// @verified - d
_ADXT_EntryFltFunc:
    mov.l	r4,@-r15
    mov.l	.Ladx_tlk235,r3
    mov.l	@(4,r4),r4
    jmp	@r3
    add	#4,r15
    .size _ADXT_EntryFltFunc,.-_ADXT_EntryFltFunc

    .global _ADXT_IsHeader
    .type _ADXT_IsHeader,@function
// @verified - d
_ADXT_IsHeader:
    sts.l	pr,@-r15
    add	#-36,r15
    mov	#2,r3
    cmp/ge	r3,r5
    bf.s	.Ladx_tlk236
    mov.l	r6,@(32,r15)
    mov.w	@r4,r6
    mov	#-8,r2
    extu.w	r6,r6
    mov	r6,r3
    shad	r2,r3
    mov	r6,r1
    mov.l	.Ladx_tlk237,r2
    shll8	r1
    extu.b	r3,r3
    mov	r3,r6
    and	r2,r1
    mov.l	.Ladx_tlk238,r3
    or	r1,r6
    extu.w	r6,r6
    cmp/eq	r3,r6
    bf	.Ladx_tlk236
    mov	r15,r3
    add	#28,r3
    mov.l	r3,@-r15
    mov	r15,r2
    add	#28,r2
    mov.l	r2,@-r15
    mov	r15,r3
    add	#28,r3
    mov.l	r3,@-r15
    mov	r15,r2
    add	#28,r2
    mov.l	r2,@-r15
    mov	r15,r3
    add	#28,r3
    mov.l	r3,@-r15
    mov	r15,r2
    add	#28,r2
    mov.l	r2,@-r15
    mov.l	.Ladx_tlk239,r3
    mov	r15,r7
    mov	r15,r6
    add	#28,r7
    jsr	@r3
    add	#24,r6
    mov	r0,r4
    cmp/pz	r4
    bt.s	.Ladx_tlk240
    add	#24,r15
.Ladx_tlk236:
    add	#36,r15
    lds.l	@r15+,pr
    rts
    mov	#0,r0
.Ladx_tlk240:
    mov.w	@r15,r2
    mov	#1,r0
    mov.l	@(32,r15),r3
    mov.l	r2,@r3
    add	#36,r15
    lds.l	@r15+,pr
    rts
    nop
    .size _ADXT_IsHeader,.-_ADXT_IsHeader

    .global _ADXT_IsEndcode
    .type _ADXT_IsEndcode,@function
// @verified - d
_ADXT_IsEndcode:
    mov	#2,r3
    cmp/ge	r3,r5
    bf	.Ladx_tlk241
    mov.w	@r4,r7
    mov	#-8,r2
    extu.w	r7,r7
    mov	r7,r3
    shad	r2,r3
    mov.l	.Ladx_tlk237,r2
    mov	r7,r1
    shll8	r1
    and	r2,r1
    extu.b	r3,r4
    mov.l	.Ladx_tlk242,r3
    or	r1,r4
    extu.w	r4,r4
    cmp/eq	r3,r4
    bt	.Ladx_tlk243
.Ladx_tlk241:
    rts
    mov	#0,r0
.Ladx_tlk243:
    mov	#1,r0
    mov.l	r5,@r6
    rts
    nop
    .size _ADXT_IsEndcode,.-_ADXT_IsEndcode

    .global _ADXT_InsertSilence
    .type _ADXT_InsertSilence,@function
// @verified - d
_ADXT_InsertSilence:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov.l	@(20,r4),r14
    tst	r14,r14
    bf	.Ladx_tlk244
    bra	.Ladx_tlk245
    mov	#0,r0
.Ladx_tlk230:
    .word	0x009c
.Ladx_tlk233:
    .word	0x0088
.Ladx_tlk234:
    .word	0x0098
    .word	0x0000
.Ladx_tlk228:
    .long	_ADXRNA_DiscardData
.Ladx_tlk229:
    .long	_ADXRNA_GetTime
.Ladx_tlk231:
    .long	.Ladx_tlk_BSG
.Ladx_tlk232:
    .long	_adxt_vsync_cnt
.Ladx_tlk235:
    .long	_ADXSJD_EntryFltFunc
.Ladx_tlk237:
    .long	0x0000ff00
.Ladx_tlk238:
    .long	0x00008000
.Ladx_tlk239:
    .long	_ADX_DecodeInfo
.Ladx_tlk242:
    .long	0x00008001
.Ladx_tlk244:
    mov	r6,r4
    cmp/pz	r4
    bt	.Ladx_tlk246
    add	#31,r4
.Ladx_tlk246:
    mov	r5,r13
    mov	#-5,r3
    shll2	r13
    mov.l	@r14,r2
    shad	r3,r4
    mov	r5,r3
    shll	r13
    mov	r15,r7
    add	r3,r13
    mov.l	@(24,r2),r3
    shll	r13
    mul.l	r13,r4
    mov	#0,r10
    mov	r10,r5
    add	#8,r7
    sts	macl,r11
    mov	r11,r6
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tlk247,r2
    mov.l	@(12,r15),r1
    jsr	@r2
    mov	r13,r0
    mul.l	r13,r0
    mov.l	.Ladx_tlk248,r3
    mov	r10,r5
    sts	macl,r12
    mov	r12,r6
    jsr	@r3
    mov.l	@(8,r15),r4
    mov	r15,r6
    mov.l	.Ladx_tlk249,r2
    mov	r15,r4
    mov	r12,r5
    mov	r15,r7
    add	#8,r6
    jsr	@r2
    add	#8,r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(32,r3),r2
    add	#8,r6
    jsr	@r2
    mov	r14,r4
    mov.l	@r14,r3
    mov	r10,r5
    mov	r15,r6
    mov.l	@(28,r3),r2
    jsr	@r2
    mov	r14,r4
    mov.l	@r14,r3
    mov	r15,r7
    sub	r12,r11
    mov.l	@(24,r3),r2
    mov	r11,r6
    mov	#0,r5
    add	r12,r10
    add	#8,r7
    jsr	@r2
    mov	r14,r4
    mov.l	.Ladx_tlk247,r3
    mov.l	@(12,r15),r1
    jsr	@r3
    mov	r13,r0
    mul.l	r13,r0
    mov.l	.Ladx_tlk248,r3
    mov	#0,r5
    sts	macl,r12
    mov	r12,r6
    jsr	@r3
    mov.l	@(8,r15),r4
    mov	r15,r6
    mov.l	.Ladx_tlk249,r2
    mov	r15,r4
    mov	r12,r5
    mov	r15,r7
    add	#8,r6
    jsr	@r2
    add	#8,r4
    mov.l	@r14,r3
    mov	r15,r6
    mov	#1,r5
    mov.l	@(32,r3),r2
    add	#8,r6
    jsr	@r2
    mov	r14,r4
    mov.l	@r14,r3
    mov	#0,r5
    mov	r15,r6
    mov.l	@(28,r3),r2
    jsr	@r2
    mov	r14,r4
    mov.l	.Ladx_tlk247,r3
    add	r12,r10
    mov	r10,r1
    jsr	@r3
    mov	r13,r0
    shll2	r0
    shll2	r0
    shll	r0
.Ladx_tlk245:
    add	#16,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .word	0x0000
.Ladx_tlk247:
    .long	__divls
.Ladx_tlk248:
    .long	_memset
.Ladx_tlk249:
    .long	_SJ_SplitChunk
    .size _ADXT_InsertSilence,.-_ADXT_InsertSilence

    .section .rodata.adx_tlk,"a",@progbits
    .align 2
.Ladx_tlk_CSG:
    .asciz	"E8101208 ADXT_SetOutPan: parameter error"

    .section .data.adx_tlk,"aw",@progbits
    .align 2
.Ladx_tlk_DSG:
    .global _adxt_time_mode
_adxt_time_mode:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_svrcnt
_adxt_svrcnt:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_svrcnt_sjd
_adxt_svrcnt_sjd:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_svrcnt_rna
_adxt_svrcnt_rna:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_svrcnt_adxf
_adxt_svrcnt_adxf:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_svrcnt_adxstm
_adxt_svrcnt_adxstm:
    .byte	0x00,0x00,0x00,0x00
    .global _adxt_svrcnt_hndl
_adxt_svrcnt_hndl:
    .byte	0x00,0x00,0x00,0x00

    .section .bss.adx_tlk,"aw",@nobits
    .align 2
.Ladx_tlk_BSG:
    .global _adxt_time_unit
_adxt_time_unit:
    .space	4
    .global _adxt_diff_av
_adxt_diff_av:
    .space	4

#endif
