#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.mw_sdnm,"ax",@progbits
    .align 2
    .global _mwNmInit
    .type _mwNmInit,@function
// @verified - d
_mwNmInit:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.Lmw_sdnm0,r3
    mov.l	@r3,r3
    mov.l	.Lmw_sdnm1,r4
    mov.w	.Lmw_sdnm2,r6
    mov.l	.Lmw_sdnm3,r14
    jsr	@r14
    mov	#0,r5
    mov.l	.Lmw_sdnm4,r4
    mov	#64,r6
    jsr	@r14
    mov	#0,r5
    mov.l	.Lmw_sdnm5,r4
    mov.w	.Lmw_sdnm6,r6
    jsr	@r14
    mov	#0,r5
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmInit,.-_mwNmInit

    .global _mwNmFinish
    .type _mwNmFinish,@function
// @verified - d
_mwNmFinish:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.Lmw_sdnm1,r4
    mov.w	.Lmw_sdnm2,r6
    mov.l	.Lmw_sdnm3,r14
    jsr	@r14
    mov	#0,r5
    mov.l	.Lmw_sdnm4,r4
    mov	#64,r6
    jsr	@r14
    mov	#0,r5
    mov.l	.Lmw_sdnm5,r4
    mov.w	.Lmw_sdnm6,r6
    jsr	@r14
    mov	#0,r5
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmFinish,.-_mwNmFinish

    .global _mwNmCreateStmHd
    .type _mwNmCreateStmHd,@function
// @verified - d
_mwNmCreateStmHd:
    mov.l	r12,@-r15
    add	#-4,r15
    exts.w	r4,r4
    cmp/pz	r4
    bt	.Lmw_sdnm7
    mov	#0,r0
    add	#4,r15
    rts
    mov.l	@r15+,r12
.Lmw_sdnm7:
    mov.l	.Lmw_sdnm4,r4
    mov	#0,r5
    mov.w	.Lmw_sdnm8,r0
    mov	r4,r1
    add	#64,r1
    mov.l	.Lmw_sdnm1,r7
    cmp/hs	r1,r4
    mov.l	r4,@r15
    mov	r4,r6
    bt.s	.Lmw_sdnm9
    mov	#1,r12
.Lmw_sdnm10:
    mov.l	@r4,r2
    tst	r2,r2
    bf	.Lmw_sdnm11
    mov	r6,r5
    mov.l	r7,@(4,r5)
    bra	.Lmw_sdnm9
    mov.l	r12,@r5
.Lmw_sdnm11:
    add	#8,r4
    cmp/hs	r1,r4
    add	r0,r7
    bf.s	.Lmw_sdnm10
    add	#8,r6
.Lmw_sdnm9:
    mov	r5,r0
    add	#4,r15
    rts
    mov.l	@r15+,r12
    .size _mwNmCreateStmHd,.-_mwNmCreateStmHd

    .global _mwNmDestroyStmHd
    .type _mwNmDestroyStmHd,@function
// @verified - d
_mwNmDestroyStmHd:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    tst	r14,r14
    bt	.Lmw_sdnm12
    mov.l	.Lmw_sdnm3,r2
    mov	#0,r5
    mov.w	.Lmw_sdnm8,r6
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	.Lmw_sdnm3,r3
    mov	#0,r5
    mov	#8,r6
    jsr	@r3
    mov	r14,r4
    mov	#0,r2
    mov.l	r2,@r14
.Lmw_sdnm12:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmDestroyStmHd,.-_mwNmDestroyStmHd

    .global _mwlNmAlloc
    .type _mwlNmAlloc,@function
// @verified - d
_mwlNmAlloc:
    mov.l	.Lmw_sdnm5,r7
    mov.w	.Lmw_sdnm6,r3
    mov	r7,r5
    mov	r7,r4
    add	r3,r7
    cmp/hs	r7,r4
    bt.s	.Lmw_sdnm13
    mov	#0,r6
.Lmw_sdnm14:
    mov.b	@(4,r4),r0
    tst	r0,r0
    bf	.Lmw_sdnm15
    bra	.Lmw_sdnm13
    mov	r5,r6
.Lmw_sdnm15:
    add	#104,r4
    cmp/hs	r7,r4
    bf.s	.Lmw_sdnm14
    add	#104,r5
.Lmw_sdnm13:
    rts
    mov	r6,r0
.Lmw_sdnm2:
    .word	0x0800
.Lmw_sdnm6:
    .word	0x0340
.Lmw_sdnm8:
    .word	0x0100
.Lmw_sdnm0:
    .long	.Lmw_sdnm_DSG
.Lmw_sdnm3:
    .long	_memset
.Lmw_sdnm1:
    .long	.Lmw_sdnm_BSG+832
.Lmw_sdnm4:
    .long	.Lmw_sdnm_BSG+2880
.Lmw_sdnm5:
    .long	.Lmw_sdnm_BSG
    .size _mwlNmAlloc,.-_mwlNmAlloc

    .global _mwlNmCloseG2DmaHn
    .type _mwlNmCloseG2DmaHn,@function
// @verified - d
_mwlNmCloseG2DmaHn:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r10
    mov.l	.Lmw_sdnm16,r9
    mov.l	.Lmw_sdnm17,r8
    mov	r10,r12
    mov	#0,r13
    mov	r10,r11
    mov.l	r5,@(4,r15)
    mov	r13,r14
    mov.l	r13,@r15
    add	#52,r12
    mov.l	@(4,r15),r3
    cmp/pl	r3
    bf.s	.Lmw_sdnm18
    add	#44,r11
.Lmw_sdnm19:
    mov.l	.Lmw_sdnm20,r3
    jsr	@r3
    mov.l	@r11,r4
    cmp/pz	r0
    bt	.Lmw_sdnm21
    jsr	@r9
    mov.l	r8,@-r15
    add	#4,r15
.Lmw_sdnm21:
    mov	r10,r3
    add	#44,r3
    add	r14,r3
    mov	r10,r4
    mov.l	r13,@r3
    add	#52,r4
    mov.l	.Lmw_sdnm20,r3
    add	r14,r4
    jsr	@r3
    mov.l	@r4,r4
    cmp/pz	r0
    bt	.Lmw_sdnm22
    jsr	@r9
    mov.l	r8,@-r15
    add	#4,r15
.Lmw_sdnm22:
    mov.l	r13,@r12
    add	#4,r14
    mov.l	@r15,r3
    add	#4,r12
    add	#1,r3
    mov.l	r3,@r15
    mov.l	@(4,r15),r2
    cmp/ge	r2,r3
    bf.s	.Lmw_sdnm19
    add	#4,r11
.Lmw_sdnm18:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlNmCloseG2DmaHn,.-_mwlNmCloseG2DmaHn

    .global _mwNmOpenPort
    .type _mwNmOpenPort,@function
// @verified - d
_mwNmOpenPort:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	#1,r3
    mov.l	.Lmw_sdnm16,r12
    mov	r4,r11
    cmp/ge	r3,r11
    bf	.Lmw_sdnm23
    mov	#2,r1
    cmp/gt	r1,r11
    bf	.Lmw_sdnm24
.Lmw_sdnm23:
    mov.l	.Lmw_sdnm25,r3
.Lmw_sdnm26:
    jsr	@r12
    mov.l	r3,@-r15
    bra	.Lmw_sdnm27
    add	#4,r15
.Lmw_sdnm24:
    bsr	_mwlNmAlloc
    nop
    mov	r0,r14
    tst	r14,r14
    bf	.Lmw_sdnm28
    mov.l	.Lmw_sdnm29,r3
    bra	.Lmw_sdnm26
    nop
.Lmw_sdnm28:
    mov.l	.Lmw_sdnm30,r3
    mov	#0,r13
    mov.l	r3,@r14
    bra	.Lmw_sdnm31
    mov	r13,r8
.Lmw_sdnm32:
    mov	r8,r3
    mov	r14,r2
    shll2	r3
    mov.l	.Lmw_sdnm33,r1
    add	#44,r2
    mov.l	r3,@r15
    add	r2,r3
    jsr	@r1
    mov.l	r3,@-r15
    mov.l	@r15+,r2
    mov.l	r0,@r2
    mov	r14,r2
    mov.l	@r15,r3
    add	#44,r2
    add	r3,r2
    mov.l	@r2,r1
    tst	r1,r1
    bf	.Lmw_sdnm34
    mov.l	.Lmw_sdnm35,r1
    jsr	@r12
    mov.l	r1,@-r15
    add	#4,r15
    mov	r14,r4
    add	#44,r4
    cmp/pl	r8
    mov	r4,r14
    mov.l	r13,@r15
    bt.s	.Lmw_sdnm36
    mov	r4,r11
    bra	.Lmw_sdnm27
    nop
.Lmw_sdnm36:
    jsr	@r9
    mov.l	@r11,r4
    cmp/pz	r0
    bt	.Lmw_sdnm37
    jsr	@r12
    mov.l	r10,@-r15
    add	#4,r15
.Lmw_sdnm37:
    mov.l	r13,@r14
    add	#4,r14
    mov.l	@r15,r3
    add	#1,r3
    cmp/ge	r8,r3
    mov.l	r3,@r15
    bf.s	.Lmw_sdnm36
    add	#4,r11
    bra	.Lmw_sdnm27
    nop
.Lmw_sdnm34:
    add	#1,r8
.Lmw_sdnm31:
    mov.l	.Lmw_sdnm17,r10
    cmp/ge	r11,r8
    mov.l	.Lmw_sdnm20,r9
    bf	.Lmw_sdnm32
    bra	.Lmw_sdnm38
    mov	r13,r8
.Lmw_sdnm39:
    mov	r8,r2
    mov	r14,r3
    shll2	r2
    mov.l	.Lmw_sdnm33,r1
    add	#52,r3
    mov.l	r2,@r15
    add	r3,r2
    jsr	@r1
    mov.l	r2,@-r15
    mov.l	@r15+,r3
    mov	r14,r2
    add	#52,r2
    mov.l	r0,@r3
    mov.l	@r15,r3
    add	r3,r2
    mov.l	@r2,r1
    tst	r1,r1
    bf	.Lmw_sdnm40
    mov.l	.Lmw_sdnm35,r1
    jsr	@r12
    mov.l	r1,@-r15
    add	#4,r15
    mov	r14,r4
    add	#52,r4
    cmp/pl	r8
    mov.l	r13,@(8,r15)
    mov.l	r4,@r15
    bf.s	.Lmw_sdnm41
    mov.l	r4,@(12,r15)
.Lmw_sdnm42:
    mov.l	@(12,r15),r4
    jsr	@r9
    mov.l	@r4,r4
    cmp/pz	r0
    bt	.Lmw_sdnm43
    jsr	@r12
    mov.l	r10,@-r15
    add	#4,r15
.Lmw_sdnm43:
    mov.l	@r15,r2
    mov.l	r13,@r2
    mov.l	@(8,r15),r3
    add	#1,r3
    mov.l	r3,@(8,r15)
    mov.l	@r15,r2
    add	#4,r2
    mov.l	r2,@r15
    mov.l	@(12,r15),r1
    add	#4,r1
    mov.l	r1,@(12,r15)
    mov.l	@(8,r15),r3
    cmp/ge	r8,r3
    bf	.Lmw_sdnm42
.Lmw_sdnm41:
    mov	r14,r4
    add	#44,r4
    cmp/pl	r11
    mov	r4,r14
    mov.l	r13,@r15
    bf.s	.Lmw_sdnm27
    mov	r4,r8
.Lmw_sdnm44:
    jsr	@r9
    mov.l	@r8,r4
    cmp/pz	r0
    bt	.Lmw_sdnm45
    jsr	@r12
    mov.l	r10,@-r15
    add	#4,r15
.Lmw_sdnm45:
    mov.l	r13,@r14
    add	#4,r14
    mov.l	@r15,r3
    add	#1,r3
    cmp/ge	r11,r3
    mov.l	r3,@r15
    bf.s	.Lmw_sdnm44
    add	#4,r8
    bra	.Lmw_sdnm27
    nop
.Lmw_sdnm40:
    add	#1,r8
.Lmw_sdnm38:
    cmp/ge	r11,r8
    bf	.Lmw_sdnm39
    mov.l	.Lmw_sdnm46,r2
    jsr	@r2
    mov	r11,r4
    mov.w	r0,@(6,r14)
    mov.w	@(6,r14),r0
    mov	r0,r4
    cmp/pz	r4
    bf	.Lmw_sdnm47
    mov	#7,r2
    cmp/gt	r2,r4
    bf	.Lmw_sdnm48
.Lmw_sdnm47:
    mov.l	.Lmw_sdnm49,r1
    jsr	@r12
    mov.l	r1,@-r15
    bra	.Lmw_sdnm50
    add	#4,r15
.Lmw_sdnm48:
    mov.w	@(6,r14),r0
    bsr	_mwNmCreateStmHd
    mov	r0,r4
    mov	r0,r2
    tst	r2,r2
    bf.s	.Lmw_sdnm51
    mov.l	r0,@(28,r14)
    mov.l	.Lmw_sdnm52,r3
    jsr	@r12
    mov.l	r3,@-r15
    add	#4,r15
    mov.l	.Lmw_sdnm53,r3
    mov.w	@(6,r14),r0
    jsr	@r3
    mov	r0,r4
.Lmw_sdnm50:
    mov	r11,r5
    bsr	_mwlNmCloseG2DmaHn
    mov	r14,r4
.Lmw_sdnm27:
    bra	.Lmw_sdnm54
    mov	#0,r0
.Lmw_sdnm51:
    mov.l	.Lmw_sdnm55,r3
    mov.l	@(28,r14),r4
    jsr	@r3
    mov.l	@(4,r4),r4
    mov	#96,r0
    mov.b	r13,@(r0,r14)
    mov	r13,r0
    mov.b	r0,@(5,r14)
    mov.l	r0,@(24,r14)
    mov.l	r11,@(12,r14)
    mov.l	r11,@(8,r14)
    mov.l	.Lmw_sdnm56,r11
    bra	.Lmw_sdnm57
    mov	r0,r12
.Lmw_sdnm17:
    .long	.Lmw_sdnm_CSG+256
.Lmw_sdnm16:
    .long	_mwRnaErrCallFunc
.Lmw_sdnm20:
    .long	_nlsndDmaClose__Q27shenmue2s2PQ37shenmue2s111AicaDmaWork
.Lmw_sdnm25:
    .long	.Lmw_sdnm_CSG+308
.Lmw_sdnm29:
    .long	.Lmw_sdnm_CSG+356
.Lmw_sdnm30:
    .long	.Lmw_sdnm_DSG+28
.Lmw_sdnm33:
    .long	_nlsndDmaOpen__Q27shenmue2s2v
.Lmw_sdnm35:
    .long	.Lmw_sdnm_CSG+408
.Lmw_sdnm46:
    .long	_nlsndStreamOpen__Q27shenmue2s2s
.Lmw_sdnm49:
    .long	.Lmw_sdnm_CSG+460
.Lmw_sdnm52:
    .long	.Lmw_sdnm_CSG+520
.Lmw_sdnm53:
    .long	_nlsndStreamClose__Q27shenmue2s2s
.Lmw_sdnm55:
    .long	_nlsndStreamConfigurationInit__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfiguration
.Lmw_sdnm56:
    .long	_nlsndStreamGetBuffer__Q27shenmue2s2ssPUl
.Lmw_sdnm58:
    mov	r14,r3
    mov	r12,r2
    add	#32,r3
    mov	r12,r5
    shll2	r2
    add	r3,r2
    mov.l	r2,@-r15
    mov.w	@(6,r14),r0
    mov	r15,r6
    add	#8,r6
    jsr	@r11
    mov	r0,r4
    mov.l	@r15+,r3
    add	#1,r12
    mov.l	r0,@r3
.Lmw_sdnm57:
    mov.l	@(8,r14),r2
    cmp/ge	r2,r12
    bf	.Lmw_sdnm58
    mov	#72,r0
    mov.l	@(4,r15),r1
    mov	#-45,r3
    mov	#-1,r4
    mov.l	r1,@(40,r14)
    mov.l	r13,@(60,r14)
    mov.l	r13,@(r0,r14)
    mov	#76,r0
    mov.l	r3,@(r0,r14)
    mov	#80,r0
    mov.l	r13,@(r0,r14)
    mov	#84,r0
    mov.l	r13,@(r0,r14)
    mov	#88,r0
    mov.w	r13,@(r0,r14)
    mov	#90,r0
    mov.w	r13,@(r0,r14)
    mov	#92,r0
    mov.l	r13,@(r0,r14)
    mov	#97,r0
    mov.b	r4,@(r0,r14)
    mov	#98,r0
    mov.w	r4,@(r0,r14)
    mov	#1,r0
    mov.b	r0,@(4,r14)
    mov	r14,r0
.Lmw_sdnm54:
    add	#16,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmOpenPort,.-_mwNmOpenPort

    .global _mwNmClosePort
    .type _mwNmClosePort,@function
// @verified - d
_mwNmClosePort:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    sts.l	pr,@-r15
    bt	.Lmw_sdnm59
    mov.l	@(24,r14),r2
    tst	r2,r2
    bt	.Lmw_sdnm60
    mov.l	.Lmw_sdnm61,r3
    mov.w	@(6,r14),r0
    jsr	@r3
    mov	r0,r4
.Lmw_sdnm60:
    mov.l	.Lmw_sdnm62,r11
    mov	#0,r9
    mov.l	.Lmw_sdnm63,r12
    mov.l	.Lmw_sdnm64,r10
    bra	.Lmw_sdnm65
    mov	r9,r13
.Lmw_sdnm66:
    mov	r14,r3
    mov	r13,r4
    add	#44,r3
    shll2	r4
    add	r3,r4
    jsr	@r11
    mov.l	@r4,r4
    cmp/pz	r0
    bt	.Lmw_sdnm67
    jsr	@r10
    mov.l	r12,@-r15
    add	#4,r15
.Lmw_sdnm67:
    add	#1,r13
.Lmw_sdnm65:
    mov.l	@(8,r14),r3
    cmp/ge	r3,r13
    bf	.Lmw_sdnm66
    bra	.Lmw_sdnm68
    mov	r9,r13
.Lmw_sdnm69:
    mov	r14,r3
    mov	r13,r4
    add	#52,r3
    shll2	r4
    add	r3,r4
    jsr	@r11
    mov.l	@r4,r4
    cmp/pz	r0
    bt	.Lmw_sdnm70
    jsr	@r10
    mov.l	r12,@-r15
    add	#4,r15
.Lmw_sdnm70:
    add	#1,r13
.Lmw_sdnm68:
    mov.l	@(8,r14),r3
    cmp/ge	r3,r13
    bf	.Lmw_sdnm69
    mov.l	.Lmw_sdnm71,r3
    mov.w	@(6,r14),r0
    jsr	@r3
    mov	r0,r4
    bsr	_mwNmDestroyStmHd
    mov.l	@(28,r14),r4
    mov.l	.Lmw_sdnm72,r3
    mov	#0,r5
    mov	#104,r6
    mov.l	r9,@(8,r14)
    mov.l	r9,@(12,r14)
    jsr	@r3
    mov	r14,r4
    mov	r9,r0
    mov.b	r0,@(4,r14)
.Lmw_sdnm59:
    lds.l	@r15+,pr
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmClosePort,.-_mwNmClosePort

    .global _mwNmPlay
    .type _mwNmPlay,@function
// @verified - d
_mwNmPlay:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    mov.b	@(5,r14),r0
    tst	r0,r0
    bf.s	.Lmw_sdnm73
    mov	r4,r13
    mov.l	.Lmw_sdnm74,r3
    mov.l	@(28,r14),r4
    jsr	@r3
    mov.l	@(4,r4),r4
    mov.l	@(20,r14),r5
    bsr	_mwNmSetSfreq
    mov	r13,r4
    mov.l	@(16,r14),r5
    bsr	_mwNmSetBitPerSmpl
    mov	r13,r4
    mov.l	@(12,r14),r5
    bsr	_mwNmSetNumChan
    mov	r13,r4
    mov.l	@(60,r14),r5
    bsr	_mwNmSetVol
    mov	r13,r4
    bra	.Lmw_sdnm75
    mov	#0,r12
    .word	0x0000
.Lmw_sdnm61:
    .long	_nlsndStreamStop__Q27shenmue2s2s
.Lmw_sdnm64:
    .long	_mwRnaErrCallFunc
.Lmw_sdnm62:
    .long	_nlsndDmaClose__Q27shenmue2s2PQ37shenmue2s111AicaDmaWork
.Lmw_sdnm63:
    .long	.Lmw_sdnm_CSG+564
.Lmw_sdnm71:
    .long	_nlsndStreamClose__Q27shenmue2s2s
.Lmw_sdnm72:
    .long	_memset
.Lmw_sdnm74:
    .long	_nlsndStreamConfigurationInit__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfiguration
.Lmw_sdnm76:
    mov	r14,r3
    mov	r12,r6
    add	#64,r3
    mov	r12,r5
    shll2	r6
    add	r3,r6
    mov.l	@r6,r6
    bsr	_mwNmSetPan
    mov	r13,r4
    add	#1,r12
.Lmw_sdnm75:
    mov.l	@(12,r14),r3
    cmp/ge	r3,r12
    bf	.Lmw_sdnm76
    mov	#76,r0
    mov.l	@(r0,r14),r7
    mov	#72,r0
    mov.l	@(r0,r14),r6
    mov	#0,r5
    bsr	_mwNmSetExPrm
    mov	r13,r4
    mov	#84,r0
    mov.l	@(r0,r14),r7
    mov	#80,r0
    mov.l	@(r0,r14),r6
    mov	#1,r5
    bsr	_mwNmSetExPrm
    mov	r13,r4
    mov	#90,r0
    mov.w	@(r0,r14),r7
    mov	#88,r0
    mov.w	@(r0,r14),r6
    mov	#3,r5
    bsr	_mwNmSetExPrm
    mov	r13,r4
    mov	#92,r0
    mov.l	@(r0,r14),r6
    mov	#2,r5
    mov	#0,r7
    bsr	_mwNmSetExPrm
    mov	r13,r4
.Lmw_sdnm73:
    mov.w	.Lmw_sdnm77,r4
.Lmw_sdnm78:
    dt	r4
    bf	.Lmw_sdnm78
    mov.l	@(28,r14),r5
    mov.l	.Lmw_sdnm79,r3
    mov.w	@(6,r14),r0
    mov.l	@(4,r5),r5
    jsr	@r3
    mov	r0,r4
    mov.l	.Lmw_sdnm80,r3
    mov.w	@(6,r14),r0
    jsr	@r3
    mov	r0,r4
    mov	#1,r2
    mov.l	r2,@(24,r14)
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmPlay,.-_mwNmPlay

    .global _mwNmStop
    .type _mwNmStop,@function
// @verified - d
_mwNmStop:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Lmw_sdnm81,r3
    mov.w	@(6,r14),r0
    jsr	@r3
    mov	r0,r4
    mov	#96,r1
    mov.b	@(5,r14),r0
    add	r14,r1
    mov.b	r0,@r1
    mov	#0,r0
    mov.b	r0,@(5,r14)
    mov.l	r0,@(24,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmStop,.-_mwNmStop

    .global _mwNmGetBufSize
    .type _mwNmGetBufSize,@function
// @verified - d
_mwNmGetBufSize:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.w	@(6,r14),r0
    mov.l	.Lmw_sdnm82,r3
    mov	r15,r6
    mov	#0,r5
    jsr	@r3
    mov	r0,r4
    mov.l	.Lmw_sdnm83,r3
    mov.l	r0,@(32,r14)
    mov.l	@r15,r2
    mov.l	r2,@(40,r14)
    mov.l	@r15,r1
    jsr	@r3
    mov.l	@(16,r14),r0
    shll2	r0
    shll	r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmGetBufSize,.-_mwNmGetBufSize

    .global _mwNmSetNumChan
    .type _mwNmSetNumChan,@function
// @verified - d
_mwNmSetNumChan:
    mov.l	r14,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.l	r5,@r15
    mov.l	r5,@(12,r14)
    mov	r5,r3
    mov.l	@(28,r14),r4
    mov.l	@r15,r5
    mov.l	@(4,r4),r4
    add	#4,r15
    mov.l	.Lmw_sdnm84,r3
    jmp	@r3
    mov.l	@r15+,r14
    .size _mwNmSetNumChan,.-_mwNmSetNumChan

    .global _mwNmGetPlayPos
    .type _mwNmGetPlayPos,@function
// @verified - d
_mwNmGetPlayPos:
    add	#-4,r15
    mov.l	.Lmw_sdnm85,r3
    mov.l	r4,@r15
    mov.w	@(6,r4),r0
    mov	r0,r4
    jmp	@r3
    add	#4,r15
    .size _mwNmGetPlayPos,.-_mwNmGetPlayPos

    .global _mwNmSetSfreq
    .type _mwNmSetSfreq,@function
// @verified - d
_mwNmSetSfreq:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov	r5,r0
    mov.l	.Lmw_sdnm83,r3
    mov	r5,r13
    mov.l	.Lmw_sdnm86,r4
    add	#1,r0
    jsr	@r3
    mov	r4,r1
    mov.l	.Lmw_sdnm87,r1
    mov.b	@(r0,r1),r12
    mov	r13,r1
    neg	r12,r3
    shad	r3,r4
    mov.l	.Lmw_sdnm83,r3
    sub	r4,r1
    shll8	r1
    shll2	r1
    jsr	@r3
    mov	r4,r0
    mov.w	.Lmw_sdnm88,r6
    mov	#15,r5
    mov.l	r0,@r15
    and	r0,r6
    mov.l	@(28,r14),r4
    mov.l	.Lmw_sdnm89,r3
    neg	r12,r0
    and	r0,r5
    jsr	@r3
    mov.l	@(4,r4),r4
    mov.l	r13,@(20,r14)
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmSetSfreq,.-_mwNmSetSfreq

    .global _mwNmGetSfreq
    .type _mwNmGetSfreq,@function
// @verified - d
_mwNmGetSfreq:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Lmw_sdnm90,r3
    mov.w	@(6,r14),r0
    jsr	@r3
    mov	r0,r4
    mov.l	r0,@(20,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lmw_sdnm77:
    .word	0x2710
.Lmw_sdnm88:
    .word	0x03ff
.Lmw_sdnm79:
    .long	_nlsndStreamConfigure__Q27shenmue2s2sPCQ37shenmue2s123AicaStreamConfiguration
.Lmw_sdnm80:
    .long	_nlsndStreamPlay__Q27shenmue2s2s
.Lmw_sdnm81:
    .long	_nlsndStreamStop__Q27shenmue2s2s
.Lmw_sdnm82:
    .long	_nlsndStreamGetBuffer__Q27shenmue2s2ssPUl
.Lmw_sdnm83:
    .long	__divls
.Lmw_sdnm84:
    .long	_nlsndStreamConfigurationSetChannels__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations
.Lmw_sdnm85:
    .long	_nlsndStreamGetPlayPosition__Q27shenmue2s2s
.Lmw_sdnm86:
    .long	0x0000ac44
.Lmw_sdnm87:
    .long	.Lmw_sdnm_CSG
.Lmw_sdnm89:
    .long	_nlsndStreamConfigurationSetPitch__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUs
.Lmw_sdnm90:
    .long	_nlsndStreamGetSampleRate__Q27shenmue2s2s
    .size _mwNmGetSfreq,.-_mwNmGetSfreq

    .global _mwNmSetBitPerSmpl
    .type _mwNmSetBitPerSmpl,@function
// @verified - d
_mwNmSetBitPerSmpl:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.l	.Lmw_sdnm91,r3
    mov.l	r5,@r15
    mov.l	@(28,r14),r4
    jsr	@r3
    mov.l	@(4,r4),r4
    mov.l	@r15,r2
    mov.l	r2,@(16,r14)
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmSetBitPerSmpl,.-_mwNmSetBitPerSmpl

    .global _mwNmGetBitPerSmpl
    .type _mwNmGetBitPerSmpl,@function
// @verified - d
_mwNmGetBitPerSmpl:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Lmw_sdnm92,r3
    mov.w	@(6,r14),r0
    jsr	@r3
    mov	r0,r4
    mov.l	r0,@(16,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmGetBitPerSmpl,.-_mwNmGetBitPerSmpl

    .global _mwNmSetVol
    .type _mwNmSetVol,@function
// @verified - d
_mwNmSetVol:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov	#0,r11
    mov.l	r10,@-r15
    mov.w	.Lmw_sdnm93,r6
    sts.l	pr,@-r15
    cmp/gt	r6,r5
    bf.s	.Lmw_sdnm94
    mov.l	r5,@(60,r14)
    cmp/pz	r5
    bt.s	.Lmw_sdnm95
    mov	#127,r4
    mov	r5,r1
    shll8	r1
    mov	r5,r3
    mov.l	.Lmw_sdnm96,r2
    sub	r3,r1
    add	#-128,r1
    jsr	@r2
    mov	r6,r0
    mov	r0,r5
    mov	r4,r13
    shll	r5
    sub	r5,r13
    cmp/gt	r4,r13
    bf	.Lmw_sdnm97
.Lmw_sdnm95:
    bra	.Lmw_sdnm98
    mov	r4,r13
.Lmw_sdnm97:
    cmp/pz	r13
    bt	.Lmw_sdnm98
.Lmw_sdnm94:
    mov	r11,r13
.Lmw_sdnm98:
    mov.l	@(24,r14),r2
    tst	r2,r2
    bf	.Lmw_sdnm99
    mov.l	.Lmw_sdnm100,r10
    bra	.Lmw_sdnm101
    mov	r11,r12
.Lmw_sdnm102:
    mov.l	@(28,r14),r4
    mov	r12,r5
    mov	r13,r6
    jsr	@r10
    mov.l	@(4,r4),r4
    add	#1,r12
.Lmw_sdnm101:
    mov.l	@(12,r14),r3
    cmp/ge	r3,r12
    bf	.Lmw_sdnm102
    bra	.Lmw_sdnm103
    nop
.Lmw_sdnm99:
    mov.l	.Lmw_sdnm104,r10
    bra	.Lmw_sdnm105
    mov	r11,r12
.Lmw_sdnm106:
    mov.w	@(6,r14),r0
    mov	r12,r5
    mov	r13,r6
    jsr	@r10
    mov	r0,r4
    add	#1,r12
.Lmw_sdnm105:
    mov.l	@(12,r14),r3
    cmp/ge	r3,r12
    bf	.Lmw_sdnm106
.Lmw_sdnm103:
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmSetVol,.-_mwNmSetVol

    .global _mwlNmGetInitPrm
    .type _mwlNmGetInitPrm,@function
// @verified - d
_mwlNmGetInitPrm:
    add	#-8,r15
    mov.l	r4,@r15
    mov.l	.Lmw_sdnm107,r3
    mov.l	r6,@(4,r15)
    mov.l	@r15,r4
    mov.l	@(28,r4),r4
    mov.l	@(4,r4),r4
    jmp	@r3
    add	#8,r15
    .size _mwlNmGetInitPrm,.-_mwlNmGetInitPrm

    .global _mwNmGetVol
    .type _mwNmGetVol,@function
// @verified - d
_mwNmGetVol:
    mov.l	r14,@-r15
    mov	#0,r6
    sts.l	pr,@-r15
    mov	r4,r14
    bsr	_mwlNmGetInitPrm
    mov	#5,r5
    mov	r0,r4
    cmp/pl	r4
    bt	.Lmw_sdnm108
    mov.w	.Lmw_sdnm93,r4
    bra	.Lmw_sdnm109
    nop
.Lmw_sdnm108:
    mov	#127,r5
    cmp/ge	r5,r4
    bf	.Lmw_sdnm110
    bra	.Lmw_sdnm109
    mov	#0,r4
.Lmw_sdnm93:
    .word	0xfc41
    .word	0x0000
.Lmw_sdnm91:
    .long	_nlsndStreamConfigurationSetBitsPerSample__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations
.Lmw_sdnm92:
    .long	_nlsndStreamGetBitsPerSample__Q27shenmue2s2s
.Lmw_sdnm96:
    .long	__divls
.Lmw_sdnm100:
    .long	_nlsndStreamConfigurationSetVolume__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc
.Lmw_sdnm104:
    .long	_nlsndStreamSetVolume__Q27shenmue2s2sss
.Lmw_sdnm107:
    .long	_nlsndStreamConfigurationGet__Q27shenmue2s2PCQ37shenmue2s123AicaStreamConfigurationQ37shenmue2s131AicaStreamConfigurationPropertys
.Lmw_sdnm110:
    mov	#0,r3
    mov.w	.Lmw_sdnm111,r2
    sub	r4,r5
    mov.w	.Lmw_sdnm112,r0
    cmp/gt	r5,r3
    mov.w	.Lmw_sdnm113,r1
    addc	r3,r5
    mov.l	.Lmw_sdnm114,r3
    shar	r5
    mul.l	r2,r5
    sts	macl,r5
    jsr	@r3
    sub	r5,r1
    mov	r0,r4
.Lmw_sdnm109:
    mov	r4,r0
    mov.l	r4,@(60,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwNmGetVol,.-_mwNmGetVol

    .global _mwNmSetPan
    .type _mwNmSetPan,@function
// @verified - d
_mwNmSetPan:
    mov	r4,r2
    mov	r5,r3
    mov.l	r14,@-r15
    shll2	r3
    add	#64,r2
    mov.l	r13,@-r15
    add	r2,r3
    mov.l	r12,@-r15
    cmp/pz	r6
    mov.l	r6,@r3
    mov	r5,r12
    bt.s	.Lmw_sdnm115
    mov	r4,r14
    mov	#16,r13
    neg	r6,r0
    bra	.Lmw_sdnm116
    or	r0,r13
.Lmw_sdnm115:
    mov	r6,r13
.Lmw_sdnm116:
    mov.l	@(24,r14),r2
    tst	r2,r2
    bf	.Lmw_sdnm117
    mov	r12,r5
    mov.l	@r15+,r12
    mov.l	@(28,r14),r4
    mov	r13,r6
    mov.l	.Lmw_sdnm118,r3
    mov.l	@r15+,r13
    mov.l	@(4,r4),r4
    jmp	@r3
    mov.l	@r15+,r14
.Lmw_sdnm117:
    mov	r12,r5
    mov.l	@r15+,r12
    mov.w	@(6,r14),r0
    mov	r13,r6
    mov.l	@r15+,r13
    mov.l	.Lmw_sdnm119,r3
    mov	r0,r4
    jmp	@r3
    mov.l	@r15+,r14
    .size _mwNmSetPan,.-_mwNmSetPan

    .global _mwNmGetPan
    .type _mwNmGetPan,@function
// @verified - d
_mwNmGetPan:
    mov.l	r14,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r5,r3
    mov	r4,r14
    mov	r14,r2
    shll2	r3
    add	#64,r2
    mov.l	r5,@r15
    mov.l	r3,@(4,r15)
    add	r2,r3
    mov.l	@r15,r6
    mov	#6,r5
    mov	r3,r8
    bsr	_mwlNmGetInitPrm
    mov	r14,r4
    mov.l	r0,@r8
    mov	r14,r0
    mov.l	@(4,r15),r3
    add	#64,r0
    mov.l	@(r0,r3),r0
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    rts
    mov.l	@r15+,r14
    .size _mwNmGetPan,.-_mwNmGetPan

    .global _mwlNmSetFx
    .type _mwlNmSetFx,@function
// @verified - d
_mwlNmSetFx:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    mov	#72,r0
    mov.l	r12,@-r15
    mov	#-42,r3
    sts.l	pr,@-r15
    mov.l	r5,@(r0,r14)
    cmp/ge	r3,r6
    mov	r5,r12
    mov	#76,r0
    bt.s	.Lmw_sdnm120
    mov.l	r6,@(r0,r14)
    bra	.Lmw_sdnm121
    mov	#0,r13
.Lmw_sdnm120:
    cmp/pz	r6
    bf	.Lmw_sdnm122
    bra	.Lmw_sdnm121
    mov	#15,r13
.Lmw_sdnm122:
    mov.l	.Lmw_sdnm114,r2
    mov	r6,r1
    jsr	@r2
    mov	#3,r0
    mov	r0,r13
    add	#15,r13
.Lmw_sdnm121:
    mov.l	@(24,r14),r3
    tst	r3,r3
    bf	.Lmw_sdnm123
    lds.l	@r15+,pr
    mov	r12,r5
    mov.l	@(28,r14),r4
    mov	r13,r6
    mov.l	.Lmw_sdnm124,r3
    mov.l	@r15+,r12
    mov.l	@(4,r4),r4
    mov.l	@r15+,r13
    jmp	@r3
    mov.l	@r15+,r14
.Lmw_sdnm123:
    lds.l	@r15+,pr
    mov	r12,r5
    mov	r13,r6
    mov.w	@(6,r14),r0
    mov.l	@r15+,r12
    mov.l	.Lmw_sdnm125,r3
    mov	r0,r4
    mov.l	@r15+,r13
    jmp	@r3
    mov.l	@r15+,r14
    .size _mwlNmSetFx,.-_mwlNmSetFx

    .global _mwlNmGetFx
    .type _mwlNmGetFx,@function
// @verified - d
_mwlNmGetFx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r6,r13
    mov	#0,r6
    mov	r4,r14
    mov.l	r5,@r15
    bsr	_mwlNmGetInitPrm
    mov	#7,r5
    mov	#8,r5
    mov.l	r0,@(4,r15)
    mov	#0,r6
    bsr	_mwlNmGetInitPrm
    mov	r14,r4
    mov	r0,r4
    cmp/pl	r4
    bt	.Lmw_sdnm126
    mov	#-45,r3
    bra	.Lmw_sdnm127
    mov.l	r3,@r13
.Lmw_sdnm111:
    .word	0x03bf
.Lmw_sdnm113:
    .word	0x0080
.Lmw_sdnm112:
    .word	0x00ff
    .word	0x0000
.Lmw_sdnm114:
    .long	__divls
.Lmw_sdnm118:
    .long	_nlsndStreamConfigurationSetPan__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc
.Lmw_sdnm119:
    .long	_nlsndStreamSetPan__Q27shenmue2s2sss
.Lmw_sdnm124:
    .long	_nlsndStreamConfigurationSetEffects__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationUcs
.Lmw_sdnm125:
    .long	_nlsndStreamSetEffectsControl__Q27shenmue2s2sss
.Lmw_sdnm126:
    mov	#15,r1
    cmp/ge	r1,r4
    bf	.Lmw_sdnm128
    mov	#0,r2
    bra	.Lmw_sdnm127
    mov.l	r2,@r13
.Lmw_sdnm128:
    add	#-15,r4
    mov	r4,r3
    shll	r4
    add	r3,r4
    mov.l	r4,@r13
.Lmw_sdnm127:
    mov.l	@(4,r15),r3
    mov	#72,r0
    mov.l	@r15,r2
    mov.l	r3,@r2
    mov.l	r3,@(r0,r14)
    mov	#76,r0
    mov.l	@r13,r2
    mov.l	r2,@(r0,r14)
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlNmGetFx,.-_mwlNmGetFx

    .global _mwlNmSetPitch
    .type _mwlNmSetPitch,@function
// @verified - d
_mwlNmSetPitch:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    mov	#63,r4
    cmp/ge	r4,r5
    bf	.Lmw_sdnm129
    mov	r4,r5
.Lmw_sdnm129:
    mov	#-64,r4
    cmp/gt	r4,r5
    bt.s	.Lmw_sdnm130
    mov	#80,r0
    mov	r4,r5
.Lmw_sdnm130:
    mov	#99,r4
    mov.l	r5,@(r0,r14)
    cmp/ge	r4,r6
    bf.s	.Lmw_sdnm131
    mov.l	r5,@(4,r15)
    mov	r4,r6
.Lmw_sdnm131:
    mov	#-99,r4
    cmp/gt	r4,r6
    bt.s	.Lmw_sdnm132
    mov	#84,r0
    mov	r4,r6
.Lmw_sdnm132:
    mov	r6,r1
    shll2	r1
    mov.l	.Lmw_sdnm133,r3
    shll2	r1
    mov.l	r6,@(r0,r14)
    shll2	r1
    jsr	@r3
    mov	#100,r0
    mov.l	r0,@r15
    mov.l	.Lmw_sdnm134,r3
    mov.w	@(6,r14),r0
    mov.l	@(4,r15),r5
    jsr	@r3
    mov	r0,r4
    mov.w	@(6,r14),r0
    mov.l	@r15,r5
    mov	r0,r4
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	.Lmw_sdnm135,r3
    jmp	@r3
    mov.l	@r15+,r14
    .size _mwlNmSetPitch,.-_mwlNmSetPitch

    .global _mwlNmGetPitch
    .type _mwlNmGetPitch,@function
// @verified - d
_mwlNmGetPitch:
    mov	#80,r0
    mov.l	@(r0,r4),r3
    mov	#84,r0
    mov.l	r3,@r5
    mov.l	@(r0,r4),r2
    rts
    mov.l	r2,@r6
    .size _mwlNmGetPitch,.-_mwlNmGetPitch

    .global _mwlNmSetFilter
    .type _mwlNmSetFilter,@function
// @verified - d
_mwlNmSetFilter:
    mov.l	r14,@-r15
    mov	#88,r0
    mov.l	r13,@-r15
    mov	r5,r13
    mov.l	r12,@-r15
    mov	r4,r12
    mov.w	r13,@(r0,r12)
    mov	#90,r0
    mov	r6,r14
    cmp/pl	r13
    mov.w	r14,@(r0,r12)
    bt.s	.Lmw_sdnm136
    mov	#0,r5
    bra	.Lmw_sdnm137
    mov	r5,r13
.Lmw_sdnm136:
    mov	#127,r4
    cmp/ge	r4,r13
    bf	.Lmw_sdnm137
    mov	r4,r13
.Lmw_sdnm137:
    cmp/pl	r14
    bt	.Lmw_sdnm138
    bra	.Lmw_sdnm139
    mov	r5,r14
.Lmw_sdnm138:
    mov	#31,r4
    cmp/ge	r4,r14
    bf	.Lmw_sdnm139
    mov	r4,r14
.Lmw_sdnm139:
    mov.w	@(6,r12),r0
    mov	r13,r5
    mov.l	@r15+,r12
    mov	r14,r6
    mov.l	.Lmw_sdnm140,r3
    mov	r0,r4
    mov.l	@r15+,r13
    jmp	@r3
    mov.l	@r15+,r14
    .size _mwlNmSetFilter,.-_mwlNmSetFilter

    .global _mwlNmGetFilter
    .type _mwlNmGetFilter,@function
// @verified - d
_mwlNmGetFilter:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    mov.l	r5,@(4,r15)
    mov.l	r6,@r15
    mov	#0,r6
    bsr	_mwlNmGetInitPrm
    mov	#9,r5
    mov	#88,r1
    add	r14,r1
    mov	#10,r5
    mov.w	r0,@r1
    mov	#0,r6
    bsr	_mwlNmGetInitPrm
    mov	r14,r4
    mov	#90,r1
    add	r14,r1
    mov.w	r0,@r1
    mov	#88,r0
    mov.w	@(r0,r14),r2
    mov	#90,r0
    mov.l	@(4,r15),r3
    mov.l	r2,@r3
    mov.w	@(r0,r14),r2
    mov.l	@r15,r3
    mov.l	r2,@r3
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwlNmGetFilter,.-_mwlNmGetFilter

    .global _mwlNmSetDrctLev
    .type _mwlNmSetDrctLev,@function
// @verified - d
_mwlNmSetDrctLev:
    mov.l	r14,@-r15
    mov	#-42,r3
    mov.l	r13,@-r15
    cmp/ge	r3,r5
    sts.l	pr,@-r15
    mov	r4,r13
    mov	#92,r0
    bt.s	.Lmw_sdnm141
    mov.l	r5,@(r0,r13)
    bra	.Lmw_sdnm142
    mov	#0,r14
.Lmw_sdnm141:
    cmp/pz	r5
    bf	.Lmw_sdnm143
    bra	.Lmw_sdnm142
    mov	#15,r14
.Lmw_sdnm143:
    mov.l	.Lmw_sdnm133,r2
    mov	r5,r1
    jsr	@r2
    mov	#3,r0
    mov	r0,r14
    add	#15,r14
.Lmw_sdnm142:
    mov.l	@(24,r13),r3
    tst	r3,r3
    bf	.Lmw_sdnm144
    lds.l	@r15+,pr
    mov.l	@(28,r13),r4
    mov	r14,r5
    mov.l	.Lmw_sdnm145,r3
    mov.l	@r15+,r13
    mov.l	@(4,r4),r4
    jmp	@r3
    mov.l	@r15+,r14
.Lmw_sdnm144:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlNmSetDrctLev,.-_mwlNmSetDrctLev

    .global _mwlNmGetDrctLev
    .type _mwlNmGetDrctLev,@function
// @verified - d
_mwlNmGetDrctLev:
    mov	#92,r0
    rts
    mov.l	@(r0,r4),r0
    .size _mwlNmGetDrctLev,.-_mwlNmGetDrctLev

    .global _mwlNmSetHdInfo
    .type _mwlNmSetHdInfo,@function
// @verified - d
_mwlNmSetHdInfo:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r5,r3
    tst	r3,r3
    mov.l	r5,@(4,r15)
    bf.s	.Lmw_sdnm146
    mov	r4,r14
    bra	.Lmw_sdnm147
    mov	#0,r0
.Lmw_sdnm146:
    mov.l	.Lmw_sdnm148,r3
    mov	r15,r5
    jsr	@r3
    mov.l	@(4,r15),r4
    mov	r0,r13
    tst	r13,r13
    bf	.Lmw_sdnm149
    mov.l	.Lmw_sdnm150,r2
    mov.l	.Lmw_sdnm151,r3
    jsr	@r2
    mov.l	r3,@-r15
    add	#4,r15
.Lmw_sdnm149:
    mov.l	@(28,r14),r4
    mov	r13,r5
    mov.l	.Lmw_sdnm152,r3
    mov.l	@r15,r6
    jsr	@r3
    mov.l	@(4,r4),r4
    mov.l	@(28,r14),r5
    mov.l	.Lmw_sdnm153,r3
    mov.w	@(6,r14),r0
    mov.l	@(4,r5),r5
    jsr	@r3
    mov	r0,r4
    mov.l	@r15,r2
    mov	#100,r0
    mov.l	r2,@(r0,r14)
    mov	#1,r0
.Lmw_sdnm147:
    mov.b	r0,@(5,r14)
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwlNmSetHdInfo,.-_mwlNmSetHdInfo

    .global _mwlNmGetHdInfo
    .type _mwlNmGetHdInfo,@function
// @verified - d
_mwlNmGetHdInfo:
    mov	#100,r0
    rts
    mov.l	@(r0,r4),r0
    .size _mwlNmGetHdInfo,.-_mwlNmGetHdInfo

    .global _mwNmSetExPrm
    .type _mwNmSetExPrm,@function
// @verified - d
_mwNmSetExPrm:
    mov.l	r14,@-r15
    tst	r5,r5
    mov	r6,r14
    mov.l	r13,@-r15
    bf.s	.Lmw_sdnm154
    mov	r7,r13
    mov	r13,r6
    mov.l	@r15+,r13
    mov	r14,r5
    bra	_mwlNmSetFx
    mov.l	@r15+,r14
.Lmw_sdnm154:
    mov	r5,r0
    cmp/eq	#1,r0
    bf	.Lmw_sdnm155
    mov	r13,r6
    mov.l	@r15+,r13
    mov	r14,r5
    bra	_mwlNmSetPitch
    mov.l	@r15+,r14
.Lmw_sdnm155:
    cmp/eq	#2,r0
    bf	.Lmw_sdnm156
    mov.l	@r15+,r13
    mov	r14,r5
    bra	_mwlNmSetDrctLev
    mov.l	@r15+,r14
.Lmw_sdnm156:
    mov	r5,r0
    cmp/eq	#3,r0
    bf	.Lmw_sdnm157
    mov	r13,r6
    mov.l	@r15+,r13
    mov	r14,r5
    bra	_mwlNmSetFilter
    mov.l	@r15+,r14
.Lmw_sdnm157:
    cmp/eq	#4,r0
    bf	.Lmw_sdnm158
    mov.l	@r15+,r13
    mov	r14,r5
    bra	_mwlNmSetHdInfo
    mov.l	@r15+,r14
.Lmw_sdnm158:
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmSetExPrm,.-_mwNmSetExPrm

    .global _mwNmGetExPrm
    .type _mwNmGetExPrm,@function
// @verified - d
_mwNmGetExPrm:
    mov.l	r14,@-r15
    tst	r5,r5
    mov.l	r13,@-r15
    mov	r6,r14
    sts.l	pr,@-r15
    bf.s	.Lmw_sdnm159
    mov	r7,r13
    lds.l	@r15+,pr
    mov	r13,r6
    mov	r14,r5
    mov.l	@r15+,r13
    bra	_mwlNmGetFx
    mov.l	@r15+,r14
.Lmw_sdnm159:
    mov	r5,r0
    cmp/eq	#1,r0
    bf	.Lmw_sdnm160
    lds.l	@r15+,pr
    mov	r13,r6
    mov	r14,r5
    mov.l	@r15+,r13
    bra	_mwlNmGetPitch
    mov.l	@r15+,r14
    .word	0x0000
.Lmw_sdnm133:
    .long	__divls
.Lmw_sdnm134:
    .long	_nlsndStreamSetParameter08__Q27shenmue2s2ss
.Lmw_sdnm135:
    .long	_nlsndStreamSetParameter09__Q27shenmue2s2ss
.Lmw_sdnm140:
    .long	_nlsndStreamSetDirectControl__Q27shenmue2s2sss
.Lmw_sdnm145:
    .long	_nlsndStreamConfigurationSetDirectLevel__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationUc
.Lmw_sdnm148:
    .long	_nlsndStreamGetHeader__Q27shenmue2s2PCUcPUl
.Lmw_sdnm151:
    .long	.Lmw_sdnm_CSG+616
.Lmw_sdnm150:
    .long	_mwRnaErrCallFunc
.Lmw_sdnm152:
    .long	_memcpy
.Lmw_sdnm153:
    .long	_nlsndStreamConfigure__Q27shenmue2s2sPCQ37shenmue2s123AicaStreamConfiguration
.Lmw_sdnm160:
    cmp/eq	#2,r0
    bf	.Lmw_sdnm161
    bsr	_mwlNmGetDrctLev
    nop
    bra	.Lmw_sdnm162
    nop
.Lmw_sdnm161:
    mov	r5,r0
    cmp/eq	#3,r0
    bf	.Lmw_sdnm163
    lds.l	@r15+,pr
    mov	r13,r6
    mov	r14,r5
    mov.l	@r15+,r13
    bra	_mwlNmGetFilter
    mov.l	@r15+,r14
.Lmw_sdnm163:
    cmp/eq	#4,r0
    bf	.Lmw_sdnm164
    bsr	_mwlNmGetHdInfo
    nop
.Lmw_sdnm162:
    bra	.Lmw_sdnm165
    mov.l	r0,@r14
.Lmw_sdnm164:
    mov	#0,r3
    mov.l	r3,@r14
.Lmw_sdnm165:
    mov	#0,r2
    mov.l	r2,@r13
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmGetExPrm,.-_mwNmGetExPrm

    .global _mwlNmG2DmaRequest
    .type _mwlNmG2DmaRequest,@function
// @verified - d
_mwlNmG2DmaRequest:
    mov.l	r14,@-r15
    mov	r4,r0
    sts.l	pr,@-r15
    mov.l	.Lmw_sdnm166,r14
    cmp/eq	#-1,r0
    bf	.Lmw_sdnm167
    mov.l	.Lmw_sdnm168,r2
    bra	.Lmw_sdnm169
    mov.l	r2,@-r15
.Lmw_sdnm167:
    cmp/eq	#-2,r0
    bf	.Lmw_sdnm170
    mov.l	.Lmw_sdnm171,r3
    mov.l	r3,@-r15
    bra	.Lmw_sdnm169
    nop
.Lmw_sdnm170:
    mov	r4,r0
    cmp/eq	#-3,r0
    bf	.Lmw_sdnm172
    mov.l	.Lmw_sdnm173,r2
    mov.l	r2,@-r15
    bra	.Lmw_sdnm169
    nop
.Lmw_sdnm172:
    cmp/eq	#-4,r0
    bf	.Lmw_sdnm174
    mov.l	.Lmw_sdnm175,r3
    mov.l	r3,@-r15
.Lmw_sdnm169:
    jsr	@r14
    nop
    bra	.Lmw_sdnm176
    add	#4,r15
.Lmw_sdnm174:
    mov	r4,r0
    cmp/eq	#-5,r0
    bf	.Lmw_sdnm177
    mov.l	.Lmw_sdnm178,r2
    bra	.Lmw_sdnm179
    mov.l	r2,@-r15
.Lmw_sdnm177:
    mov.l	.Lmw_sdnm180,r1
    mov.l	r1,@-r15
.Lmw_sdnm179:
    jsr	@r14
    nop
    add	#4,r15
.Lmw_sdnm176:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwlNmG2DmaRequest,.-_mwlNmG2DmaRequest

    .global _mwlNmTrnsDat
    .type _mwlNmTrnsDat,@function
// @verified - d
_mwlNmTrnsDat:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	r7,@r15
    mov	r4,r14
    mov	r14,r3
    shll2	r5
    mov.l	r5,@(4,r15)
    add	#32,r3
    mov.l	@(16,r14),r7
    add	r3,r5
    mov.l	.Lmw_sdnm181,r3
    mov	#8,r4
    mul.l	r7,r6
    sts	macl,r1
    jsr	@r3
    mov	r4,r0
    mov.l	@(16,r15),r1
    mov.l	@r5,r6
    mul.l	r7,r1
    mov.l	.Lmw_sdnm181,r3
    add	r0,r6
    sts	macl,r1
    jsr	@r3
    mov	r4,r0
    mov.l	@(4,r15),r3
    mov	r14,r4
    add	#44,r4
    mov.l	.Lmw_sdnm182,r2
    mov.l	@r15,r5
    add	r3,r4
    mov	r0,r7
    jsr	@r2
    mov.l	@r4,r4
    mov	r0,r4
    cmp/pz	r4
    bt	.Lmw_sdnm183
    add	#8,r15
    lds.l	@r15+,pr
    bra	_mwlNmG2DmaRequest
    mov.l	@r15+,r14
.Lmw_sdnm183:
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwlNmTrnsDat,.-_mwlNmTrnsDat

    .global _mwlNmTrnsEx
    .type _mwlNmTrnsEx,@function
// @verified - d
_mwlNmTrnsEx:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    mov	r14,r3
    shll2	r5
    mov.l	r7,@r15
    mov.l	r5,@(4,r15)
    add	#32,r3
    mov.l	@(16,r14),r2
    add	r3,r5
    mul.l	r2,r6
    sts	macl,r6
    cmp/pz	r6
    bt	.Lmw_sdnm184
    add	#7,r6
.Lmw_sdnm184:
    shar	r6
    mov.l	@r5,r2
    shar	r6
    mov.l	@(4,r15),r3
    shar	r6
    mov	r14,r4
    add	r2,r6
    mov.l	@r15,r5
    add	#52,r4
    mov.l	.Lmw_sdnm182,r2
    add	r3,r4
    mov	#32,r7
    jsr	@r2
    mov.l	@r4,r4
    mov	r0,r4
    cmp/pz	r4
    bt	.Lmw_sdnm185
    add	#8,r15
    lds.l	@r15+,pr
    bra	_mwlNmG2DmaRequest
    mov.l	@r15+,r14
.Lmw_sdnm185:
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _mwlNmTrnsEx,.-_mwlNmTrnsEx

    .global _mwNmTrns
    .type _mwNmTrns,@function
// @verified - d
_mwNmTrns:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	r5,@r15
    mov	r6,r13
    mov.l	r7,@(4,r15)
    mov	r13,r6
    mov.l	@(20,r15),r3
    mov	r4,r14
    mov.l	r3,@-r15
    mov.l	@(8,r15),r7
    mov.l	@(4,r15),r5
    bsr	_mwlNmTrnsDat
    mov	r14,r4
    tst	r13,r13
    bf.s	.Lmw_sdnm186
    add	#4,r15
    mov.l	.Lmw_sdnm181,r3
    mov.l	@(40,r14),r1
    jsr	@r3
    mov.l	@(16,r14),r0
    mov	r0,r6
    shll2	r6
    mov.l	@(4,r15),r7
    shll	r6
    mov.l	@r15,r5
    mov	r14,r4
    add	r13,r6
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    bra	_mwlNmTrnsEx
    mov.l	@r15+,r14
.Lmw_sdnm186:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _mwNmTrns,.-_mwNmTrns

    .global _mwNmTrnsNop
    .type _mwNmTrnsNop,@function
// @verified - d
_mwNmTrnsNop:
    rts
    nop
.Lmw_sdnm166:
    .long	_mwRnaErrCallFunc
.Lmw_sdnm168:
    .long	.Lmw_sdnm_CSG+680
.Lmw_sdnm171:
    .long	.Lmw_sdnm_CSG+728
.Lmw_sdnm173:
    .long	.Lmw_sdnm_CSG+792
.Lmw_sdnm175:
    .long	.Lmw_sdnm_CSG+856
.Lmw_sdnm178:
    .long	.Lmw_sdnm_CSG+920
.Lmw_sdnm180:
    .long	.Lmw_sdnm_CSG+968
.Lmw_sdnm181:
    .long	__divls
.Lmw_sdnm182:
    .long	_nlsndDmaTransfer__Q27shenmue2s2PQ37shenmue2s111AicaDmaWorkPCvPvUl
    .size _mwNmTrnsNop,.-_mwNmTrnsNop

    .global _mwNmGetTrnsStat
    .type _mwNmGetTrnsStat,@function
// @verified - d
_mwNmGetTrnsStat:
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r3
    add	#44,r3
    mov.l	.Lmw_sdnm187,r2
    mov.l	r5,@r15
    mov.l	r4,@(4,r15)
    mov.l	@r15,r4
    shll2	r4
    add	r3,r4
    jsr	@r2
    mov.l	@r4,r4
    mov.w	.Lmw_sdnm188,r3
    mov	r0,r4
    cmp/eq	r3,r4
    bf	.Lmw_sdnm189
    bra	.Lmw_sdnm190
    mov	#1,r4
.Lmw_sdnm189:
    mov.w	.Lmw_sdnm191,r2
    cmp/eq	r2,r4
    bf	.Lmw_sdnm192
    bra	.Lmw_sdnm190
    mov	#2,r4
.Lmw_sdnm192:
    mov.l	.Lmw_sdnm193,r3
    mov.l	.Lmw_sdnm194,r1
    jsr	@r3
    mov.l	r1,@-r15
    add	#4,r15
    mov	#0,r4
.Lmw_sdnm190:
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov	r4,r0
    .size _mwNmGetTrnsStat,.-_mwNmGetTrnsStat

    .global _mwlNmCopySndToWrk
    .type _mwlNmCopySndToWrk,@function
// @verified - d
_mwlNmCopySndToWrk:
    rts
    nop
    .size _mwlNmCopySndToWrk,.-_mwlNmCopySndToWrk

    .global _mwNmAdjstBufPause
    .type _mwNmAdjstBufPause,@function
// @verified - d
_mwNmAdjstBufPause:
    mov	#96,r0
    mov.b	@(r0,r4),r0
    mov	#0,r5
    mov.b	r0,@(5,r4)
    mov	#96,r0
    mov.b	r5,@(r0,r4)
    mov.l	r5,@r6
    rts
    mov	r5,r0
    .size _mwNmAdjstBufPause,.-_mwNmAdjstBufPause

    .global _mwNmAdjstBufDscrd
    .type _mwNmAdjstBufDscrd,@function
// @verified - d
_mwNmAdjstBufDscrd:
    rts
    mov	#0,r0
    .size _mwNmAdjstBufDscrd,.-_mwNmAdjstBufDscrd

    .global _mwSndGetLibHn
    .type _mwSndGetLibHn,@function
// @verified - d
_mwSndGetLibHn:
    mov.l	.Lmw_sdnm195,r0
    rts
    nop
.Lmw_sdnm188:
    .word	0x0100
.Lmw_sdnm191:
    .word	0x0101
    .word	0x0000
.Lmw_sdnm187:
    .long	_nlsndDmaGetStatus__Q27shenmue2s2PCQ37shenmue2s111AicaDmaWork
.Lmw_sdnm194:
    .long	.Lmw_sdnm_CSG+1012
.Lmw_sdnm193:
    .long	_mwRnaErrCallFunc
.Lmw_sdnm195:
    .long	.Lmw_sdnm_DSG+4
    .size _mwSndGetLibHn,.-_mwSndGetLibHn

    .section .rodata.mw_sdnm,"a",@progbits
    .align 2
.Lmw_sdnm_CSG:
    .byte	0x00,0x01,0x02,0x02,0x03,0x03,0x03,0x03,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04
    .byte	0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05
    .byte	0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06
    .byte	0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06
    .byte	0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07
    .byte	0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07
    .byte	0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07
    .byte	0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07,0x07
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .byte	0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08
    .asciz	"E1227:Cannot close G2 DMA handle in mwSndOpenPort"
    .byte	0x00,0x00
    .asciz	"E1221:Illigal parameter(NCH) in mwSndOpenPort"
    .byte	0x00,0x00
    .asciz	"E1222:Not enough instance(MWSND) in mwSndOpenPort"
    .byte	0x00,0x00
    .asciz	"E1226:Cannot open G2 DMA handle in mwSndOpenPort"
    .byte	0x00,0x00,0x00
    .asciz	"E1223:nlsndStreamOpen return illigal value in mwSndOpenPort"
    .asciz	"E1224:Cannot create SHDHN in mwSndOpenPort"
    .byte	0x00
    .asciz	"E1228:Cannot close G2 DMA handle in mwSndClosePort"
    .byte	0x00
    .asciz	"E1225:Cannot get header infomation in stream in mwSndSetHdInfo"
    .byte	0x00
    .asciz	"E1230:G2 DMA handle is NULL(nlsndG2DmaRequest)"
    .byte	0x00
    .asciz	"E1231:src is not in alignment with 32bytes(nlsndG2DmaRequest)"
    .byte	0x00,0x00
    .asciz	"E1232:dst is not in alignment with 32bytes(nlsndG2DmaRequest)"
    .byte	0x00,0x00
    .asciz	"E1233:size is not in alignment with 32bytes(nlsndG2DmaRequest)"
    .byte	0x00
    .asciz	"E1234:G2 DMA handle is busy(nlsndG2DmaRequest)"
    .byte	0x00
    .asciz	"E1235:nlsndG2DmaRequest return other error"
    .byte	0x00
    .asciz	"E1229:nlsndG2DmaGetStatus return error in mwSndGetMblkStat"
    .byte	0x00
    .asciz	"\nmwNm Ver.2.00 Build:Apr 04 2000 21:56:18\n"
    .byte	0x00

    .section .data.mw_sdnm,"aw",@progbits
    .align 2
.Lmw_sdnm_DSG:
    .global _mwg_nm_build
_mwg_nm_build:
    .long	.Lmw_sdnm_CSG+1072
    .global _mwg_nmlib_vtbl
_mwg_nmlib_vtbl:
    .byte	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
    .long	_mwNmInit
    .long	_mwNmFinish
    .long	_mwNmOpenPort
    .global _mwg_nm_vtbl
_mwg_nm_vtbl:
    .byte	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
    .long	_mwNmClosePort
    .long	_mwNmPlay
    .long	_mwNmStop
    .long	_mwNmGetBufSize
    .long	_mwNmSetNumChan
    .long	_mwNmGetPlayPos
    .long	_mwNmSetSfreq
    .long	_mwNmGetSfreq
    .long	_mwNmSetBitPerSmpl
    .long	_mwNmGetBitPerSmpl
    .long	_mwNmSetVol
    .long	_mwNmGetVol
    .long	_mwNmSetPan
    .long	_mwNmGetPan
    .long	_mwNmSetExPrm
    .long	_mwNmGetExPrm
    .long	_mwNmTrns
    .long	_mwNmTrnsNop
    .long	_mwNmGetTrnsStat
    .long	_mwNmAdjstBufPause
    .long	_mwNmAdjstBufDscrd

    .section .bss.mw_sdnm,"aw",@nobits
    .align 2
.Lmw_sdnm_BSG:
    .global _mwg_nm_obj
_mwg_nm_obj:
    .space	832
    .global _mwg_nm_stm_hd
_mwg_nm_stm_hd:
    .space	2048
    .global _mwg_nm_shd_hn
_mwg_nm_shd_hn:
    .space	64

#endif
