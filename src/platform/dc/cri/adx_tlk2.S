#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.adx_tlk2,"ax",@progbits
    .align 2
    .global _ADXT_StartAfs
    .type _ADXT_StartAfs,@function
// @verified - d
_ADXT_StartAfs:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-36,r15
    mov.l	.Ladx_tlk20,r3
    mov	r4,r14
    mov.l	r5,@(12,r15)
    mov.l	r6,@(16,r15)
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tlk21,r2
    jsr	@r2
    nop
    mov	r15,r3
    add	#8,r3
    mov.l	r3,@-r15
    mov	r15,r2
    add	#8,r2
    mov.l	r2,@-r15
    mov.l	@(24,r15),r5
    mov	r15,r7
    mov.l	.Ladx_tlk22,r3
    add	#8,r7
    mov.l	.Ladx_tlk23,r6
    jsr	@r3
    mov.l	@(20,r15),r4
    mov	r0,r4
    tst	r4,r4
    bf.s	.Ladx_tlk24
    add	#8,r15
    mov.l	@(16,r14),r3
    mov.l	.Ladx_tlk23,r4
    mov.l	r3,@-r15
    mov.l	.Ladx_tlk25,r3
    mov.l	@(12,r15),r7
    mov.l	@(8,r15),r6
    jsr	@r3
    mov.l	@(4,r15),r5
    add	#4,r15
    mov	r0,r2
    tst	r2,r2
    bf.s	.Ladx_tlk26
    mov.l	r0,@(8,r14)
    mov.l	.Ladx_tlk27,r3
    jsr	@r3
    nop
    mov.l	@(16,r15),r5
    mov	r15,r6
    mov.l	.Ladx_tlk28,r3
    mov	#16,r7
    add	#20,r6
    jsr	@r3
    mov.l	@(12,r15),r4
    mov.l	.Ladx_tlk29,r2
    mov	r15,r5
    mov.l	.Ladx_tlk210,r4
    jsr	@r2
    add	#20,r5
    bra	.Ladx_tlk24
    nop
.Ladx_tlk26:
    mov.l	.Ladx_tlk211,r2
    jsr	@r2
    mov	r14,r4
    mov.w	.Ladx_tlk212,r0
    mov	#0,r3
    mov.b	r3,@(r0,r14)
.Ladx_tlk24:
    mov.l	.Ladx_tlk27,r2
    jsr	@r2
    nop
    add	#36,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXT_StartAfs,.-_ADXT_StartAfs

    .global _ADXT_StartFname
    .type _ADXT_StartFname,@function
// @verified - d
_ADXT_StartFname:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_tlk20,r3
    mov	r4,r14
    mov.l	r5,@r15
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tlk21,r2
    jsr	@r2
    nop
    mov.l	.Ladx_tlk213,r3
    mov.l	@(16,r14),r5
    jsr	@r3
    mov.l	@r15,r4
    tst	r0,r0
    bf.s	.Ladx_tlk214
    mov.l	r0,@(8,r14)
    mov.l	.Ladx_tlk27,r3
    jsr	@r3
    nop
    mov.l	.Ladx_tlk29,r3
    mov.l	.Ladx_tlk215,r4
    jsr	@r3
    mov.l	@r15,r5
    bra	.Ladx_tlk216
    nop
.Ladx_tlk214:
    mov.l	.Ladx_tlk211,r3
    jsr	@r3
    mov	r14,r4
    mov.w	.Ladx_tlk212,r0
    mov	#0,r2
    mov.b	r2,@(r0,r14)
.Ladx_tlk216:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tlk27,r3
    jmp	@r3
    mov.l	@r15+,r14
    .size _ADXT_StartFname,.-_ADXT_StartFname

    .global _ADXT_StartMem
    .type _ADXT_StartMem,@function
// @verified - d
_ADXT_StartMem:
    mov.l	.Ladx_tlk217,r6
    .size _ADXT_StartMem,.-_ADXT_StartMem

    .global _ADXT_StartMem2
    .type _ADXT_StartMem2,@function
// @verified - d
_ADXT_StartMem2:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Ladx_tlk20,r3
    mov	r4,r14
    mov.l	r5,@r15
    mov.l	r6,@(4,r15)
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_tlk21,r2
    jsr	@r2
    nop
    mov.l	.Ladx_tlk218,r3
    mov.l	@(4,r15),r5
    jsr	@r3
    mov.l	@r15,r4
    mov	r0,r5
    tst	r5,r5
    bf	.Ladx_tlk219
    mov.l	.Ladx_tlk27,r3
    jsr	@r3
    nop
    mov.l	.Ladx_tlk220,r2
    mov.l	.Ladx_tlk221,r4
    jsr	@r2
    nop
    bra	.Ladx_tlk222
    nop
.Ladx_tlk212:
    .word	0x0098
.Ladx_tlk20:
    .long	_ADXT_Stop
.Ladx_tlk21:
    .long	_ADXCRS_Lock
.Ladx_tlk23:
    .long	.Ladx_tlk2_BSG
.Ladx_tlk22:
    .long	_ADXF_GetFnameRangeEx
.Ladx_tlk25:
    .long	_ADXSTM_OpenFileRangeExRt
.Ladx_tlk27:
    .long	_ADXCRS_Unlock
.Ladx_tlk28:
    .long	_ADXERR_ItoA2
.Ladx_tlk210:
    .long	.Ladx_tlk2_CSG
.Ladx_tlk29:
    .long	_ADXERR_CallErrFunc2
.Ladx_tlk211:
    .long	_adxt_start_stm
.Ladx_tlk213:
    .long	_ADXSTM_OpenFname
.Ladx_tlk215:
    .long	.Ladx_tlk2_CSG+36
.Ladx_tlk217:
    .long	0x40000000
.Ladx_tlk218:
    .long	_SJMEM_Create
.Ladx_tlk221:
    .long	.Ladx_tlk2_CSG+76
.Ladx_tlk220:
    .long	_ADXERR_CallErrFunc1
.Ladx_tlk219:
    mov.l	.Ladx_tlk223,r2
    jsr	@r2
    mov	r14,r4
    mov	#2,r0
    mov.b	r0,@(2,r14)
    mov	#0,r3
    mov.w	.Ladx_tlk224,r0
    mov.b	r3,@(r0,r14)
.Ladx_tlk222:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tlk225,r2
    jmp	@r2
    mov.l	@r15+,r14
    .size _ADXT_StartMem2,.-_ADXT_StartMem2

    .global _ADXT_StartMemIdx
    .type _ADXT_StartMemIdx,@function
// @verified - d
_ADXT_StartMemIdx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_tlk226,r3
    mov	r5,r12
    mov.l	r5,@r15
    mov	r4,r14
    mov	r6,r13
    jsr	@r3
    mov	r14,r4
    mov.l	@(4,r12),r4
    mov	#-8,r3
    mov.l	.Ladx_tlk227,r0
    mov	r4,r2
    shlr16	r2
    mov	r4,r1
    shlr8	r2
    shad	r3,r1
    mov	r4,r3
    exts.b	r2,r2
    and	r0,r1
    extu.b	r2,r2
    or	r1,r2
    mov.l	.Ladx_tlk228,r1
    shll8	r3
    and	r1,r3
    or	r3,r2
    mov	r4,r3
    shll16	r3
    shll8	r3
    or	r3,r2
    cmp/ge	r2,r13
    bt	.Ladx_tlk229
    cmp/pz	r13
    bf	.Ladx_tlk229
    mov.l	.Ladx_tlk230,r2
    jsr	@r2
    nop
    mov	r13,r0
    add	#1,r0
    shll	r0
    mov.l	.Ladx_tlk231,r5
    shll2	r0
    mov.l	@(r0,r12),r4
    mov	#-8,r2
    mov.l	.Ladx_tlk227,r0
    mov	r4,r3
    shlr16	r3
    mov	r4,r1
    shlr8	r3
    shad	r2,r1
    mov	r4,r2
    exts.b	r3,r3
    and	r0,r1
    extu.b	r3,r3
    or	r1,r3
    mov.l	.Ladx_tlk228,r1
    shll8	r2
    and	r1,r2
    or	r2,r3
    mov	r4,r2
    shll16	r2
    mov	r3,r4
    shll8	r2
    mov.l	@r15,r3
    or	r2,r4
    mov.l	.Ladx_tlk232,r2
    jsr	@r2
    add	r3,r4
    mov	r0,r5
    tst	r5,r5
    bf	.Ladx_tlk233
    mov.l	.Ladx_tlk225,r2
    jsr	@r2
    nop
    mov.l	.Ladx_tlk234,r3
    mov.l	.Ladx_tlk235,r4
    jsr	@r3
    nop
    bra	.Ladx_tlk236
    nop
.Ladx_tlk233:
    mov.l	.Ladx_tlk223,r3
    jsr	@r3
    mov	r14,r4
    mov	#2,r0
    mov.b	r0,@(2,r14)
    mov	#0,r3
    mov.w	.Ladx_tlk224,r0
    mov.b	r3,@(r0,r14)
.Ladx_tlk236:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_tlk225,r2
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_tlk229:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Ladx_tlk224:
    .word	0x0098
.Ladx_tlk223:
    .long	_adxt_start_sj
.Ladx_tlk225:
    .long	_ADXCRS_Unlock
.Ladx_tlk226:
    .long	_ADXT_Stop
.Ladx_tlk227:
    .long	0x0000ff00
.Ladx_tlk228:
    .long	0x00ff0000
.Ladx_tlk230:
    .long	_ADXCRS_Lock
.Ladx_tlk231:
    .long	0x40000000
.Ladx_tlk232:
    .long	_SJMEM_Create
.Ladx_tlk235:
    .long	.Ladx_tlk2_CSG+120
.Ladx_tlk234:
    .long	_ADXERR_CallErrFunc1
    .size _ADXT_StartMemIdx,.-_ADXT_StartMemIdx

    .section .rodata.adx_tlk2,"a",@progbits
    .align 2
.Ladx_tlk2_CSG:
    .asciz	"E8101202 ADXT_StartAfs: can't open "
    .asciz	"E8101205 ADXT_StartFname: can't open "
    .byte	0x00,0x00
    .asciz	"E8101207: can't create sj (ADXT_StartMem)\n"
    .byte	0x00
    .asciz	"E8101207: can't create sj (ADXT_StartMemIdx)"
    .byte	0x00,0x00,0x00
    .asciz	"\nADXT Ver.5.99L2 Build:Mar 19 2001 18:17:54\n"

    .section .bss.adx_tlk2,"aw",@nobits
    .align 2
.Ladx_tlk2_BSG:
    .space	40

    .section .data.adx_tlk2,"aw",@progbits
    .align 2
.Ladx_tlk2_DSG:
    .global _adxt_build
_adxt_build:
    .long	.Ladx_tlk2_CSG+168

#endif
