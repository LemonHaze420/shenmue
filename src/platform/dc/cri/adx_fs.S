#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.adx_fs,"ax",@progbits
    .align 2
    .global _adxf_SetCmdHstry
    .type _adxf_SetCmdHstry,@function
// @verified - d
_adxf_SetCmdHstry:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	.Ladx_fs0,r13
    mov.w	.Ladx_fs1,r2
    mov.l	@r13,r3
    cmp/pz	r3
    bf	.Ladx_fs2
    bra	.Ladx_fs3
    and	r2,r3
.Ladx_fs2:
    not	r3,r3
    add	#1,r3
    and	r2,r3
    not	r3,r3
    add	#1,r3
.Ladx_fs3:
    mov	r3,r14
    mov.l	r3,@r13
    mov.l	.Ladx_fs4,r3
    mov	r4,r1
    shll2	r14
    shll	r1
    tst	r5,r5
    shll2	r14
    bf.s	.Ladx_fs5
    add	r3,r14
    mov.l	.Ladx_fs6,r0
    mov.w	@(r0,r1),r2
    add	#1,r2
    mov.w	r2,@(r0,r1)
.Ladx_fs5:
    mov	r5,r0
    mov	#2,r2
    add	r14,r2
    mov.b	r4,@r14
    mov.b	r0,@(1,r14)
    mov.l	.Ladx_fs6,r0
    mov.w	@(r0,r1),r3
    mov.w	r3,@r2
    mov.l	r6,@(4,r14)
    mov.l	r7,@(8,r14)
    mov.l	@(8,r15),r3
    mov.l	r3,@(12,r14)
    mov.l	@r13,r2
    add	#1,r2
    mov.l	r2,@r13
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxf_SetCmdHstry,.-_adxf_SetCmdHstry

    .global _adxf_wait_1ms
    .type _adxf_wait_1ms,@function
// @verified - d
_adxf_wait_1ms:
    mov.l	.Ladx_fs7,r4
.Ladx_fs8:
    dt	r4
    bf	.Ladx_fs8
    rts
    nop
    .size _adxf_wait_1ms,.-_adxf_wait_1ms

    .global _adxf_ChkPrmPt
    .type _adxf_ChkPrmPt,@function
// @verified - d
_adxf_ChkPrmPt:
    sts.l	pr,@-r15
    cmp/pz	r4
    bf	.Ladx_fs9
    mov.w	.Ladx_fs10,r2
    cmp/ge	r2,r4
    bf	.Ladx_fs11
.Ladx_fs9:
    mov.l	.Ladx_fs12,r2
    mov.l	.Ladx_fs13,r4
    jsr	@r2
    nop
    bra	.Ladx_fs14
    nop
.Ladx_fs11:
    tst	r5,r5
    bf	.Ladx_fs15
    mov.l	.Ladx_fs12,r3
    mov.l	.Ladx_fs16,r4
    jsr	@r3
    nop
.Ladx_fs14:
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs15:
    mov	#0,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _adxf_ChkPrmPt,.-_adxf_ChkPrmPt

    .global _adxf_LoadData
    .type _adxf_LoadData,@function
// @verified - d
_adxf_LoadData:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Ladx_fs17,r11
    mov	#0,r12
    mov.l	.Ladx_fs18,r13
    mov	r4,r10
    mov.w	.Ladx_fs19,r14
    mov.l	r5,@r15
    mov.l	r6,@(4,r15)
.Ladx_fs20:
    mov.l	@r15,r5
    mov.l	@(4,r15),r6
    bsr	_ADXF_ReadNw32
    mov	r10,r4
    mov	r0,r4
    cmp/pl	r4
    bt	.Ladx_fs21
    jsr	@r13
    nop
    jsr	@r11
    nop
    bsr	_ADXF_ExecServer
    nop
    bsr	_adxf_wait_1ms
    nop
    add	#1,r12
    cmp/ge	r14,r12
    bf	.Ladx_fs20
.Ladx_fs21:
    cmp/eq	r14,r12
    bf	.Ladx_fs22
    bra	.Ladx_fs23
    mov	#0,r0
.Ladx_fs1:
    .word	0x00ff
.Ladx_fs10:
    .word	0x0100
.Ladx_fs19:
    .word	0x2710
    .word	0x0000
.Ladx_fs0:
    .long	_adxf_hstry_no
.Ladx_fs4:
    .long	_adxf_cmd_hstry
.Ladx_fs6:
    .long	_adxf_cmd_ncall
.Ladx_fs7:
    .long	0x0000c350
.Ladx_fs13:
    .long	.Ladx_fs_CSG
.Ladx_fs12:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs16:
    .long	.Ladx_fs_CSG+52
.Ladx_fs17:
    .long	_ADXSTM_ExecServer
.Ladx_fs18:
    .long	_gdFsExecServer
.Ladx_fs22:
    mov	#0,r12
.Ladx_fs24:
    jsr	@r13
    nop
    jsr	@r11
    nop
    bsr	_ADXF_ExecServer
    nop
    mov.l	.Ladx_fs25,r3
    jsr	@r3
    mov	r10,r4
    cmp/eq	#3,r0
    bt	.Ladx_fs26
    bsr	_adxf_wait_1ms
    nop
    add	#1,r12
    cmp/ge	r14,r12
    bf	.Ladx_fs24
.Ladx_fs26:
    mov	r10,r4
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	.Ladx_fs27,r2
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    jmp	@r2
    mov.l	@r15+,r14
.Ladx_fs23:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxf_LoadData,.-_adxf_LoadData

    .global _ADXF_LoadPartition
    .type _ADXF_LoadPartition,@function
// @verified - d
_ADXF_LoadPartition:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r6,r14
    mov.l	r4,@(4,r15)
    mov.l	r5,@r15
    mov	r14,r5
    mov.l	r7,@(8,r15)
    bsr	_adxf_ChkPrmPt
    mov.l	@(4,r15),r4
    mov	r0,r11
    cmp/pz	r11
    bt	.Ladx_fs28
    bra	.Ladx_fs29
    nop
.Ladx_fs28:
    mov	#0,r5
    bsr	_ADXF_Open
    mov.l	@r15,r4
    tst	r0,r0
    bf.s	.Ladx_fs30
    mov.l	r0,@(12,r15)
    mov.l	.Ladx_fs31,r2
    mov.l	.Ladx_fs32,r4
    jsr	@r2
    nop
    bra	.Ladx_fs33
    mov	#-1,r0
.Ladx_fs30:
    mov.l	.Ladx_fs34,r3
    mov	#0,r5
    mov	#-1,r11
    mov	#64,r6
    jsr	@r3
    mov	r14,r4
    mov.l	@(4,r15),r2
    mov	#0,r12
    mov.l	.Ladx_fs35,r0
    mov	r14,r4
    mov.l	.Ladx_fs36,r3
    shll2	r2
    mov.l	r14,@(r0,r2)
    mov	#40,r6
    mov.l	r12,@r14
    mov.l	@r15,r5
    jsr	@r3
    add	#16,r4
    mov	r14,r3
    add	#60,r3
    mov.l	.Ladx_fs37,r2
    mov	r12,r0
    mov.l	.Ladx_fs38,r13
    mov	r12,r8
    mov.l	.Ladx_fs39,r4
    mov.b	r0,@(14,r14)
    mov.l	r3,@r15
    add	#2,r3
    mov.l	r3,@(4,r15)
    mov	#-32,r3
    and	r3,r2
    mov	r2,r1
    mov.l	r2,@r4
    mov.l	r2,@r13
    mov	r12,r2
    mov.l	r12,@(8,r14)
    bra	.Ladx_fs40
    mov	r2,r9
.Ladx_fs41:
    mov.l	@r13,r6
    mov	#1,r5
    bsr	_adxf_LoadData
    mov.l	@(12,r15),r4
    cmp/pl	r0
    bf	.Ladx_fs42
    mov.l	@(8,r14),r3
    mov.w	.Ladx_fs43,r6
    tst	r3,r3
    bf	.Ladx_fs44
    mov.l	@r13,r5
    mov.l	.Ladx_fs45,r4
    add	#4,r5
    mov.l	@r5,r3
    cmp/gt	r4,r3
    bf	.Ladx_fs46
    mov.l	r4,@r5
    mov	#-4,r4
    bra	.Ladx_fs47
    mov	r4,r11
.Ladx_fs46:
    mov.l	@r13,r3
    mov.l	@(8,r15),r2
    mov.l	@(4,r3),r4
    cmp/ge	r4,r2
    bt	.Ladx_fs48
    bra	.Ladx_fs49
    mov.l	@(8,r15),r0
.Ladx_fs43:
    .word	0x0800
.Ladx_fs25:
    .long	_ADXF_GetStat
.Ladx_fs27:
    .long	_ADXF_GetNumReadSct
.Ladx_fs32:
    .long	.Ladx_fs_CSG+96
.Ladx_fs31:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs34:
    .long	_memset
.Ladx_fs35:
    .long	_adxf_ptinfo
.Ladx_fs36:
    .long	_strncpy
.Ladx_fs39:
    .long	.Ladx_fs_BSG+8320
.Ladx_fs37:
    .long	.Ladx_fs_BSG+32
.Ladx_fs38:
    .long	.Ladx_fs_BSG+8324
.Ladx_fs45:
    .long	0x00010000
.Ladx_fs48:
    mov	r4,r0
.Ladx_fs49:
    mov.w	r0,@(12,r14)
    extu.w	r0,r0
    mov	r0,r2
    add	#1,r2
    shll	r2
    mov.l	r0,@(8,r14)
    add	#62,r2
    shlr2	r2
    shll2	r2
    mov.l	r2,@(4,r14)
    mov.l	@r15,r1
    mov.l	.Ladx_fs50,r2
    mov.l	r1,@-r15
    mov.l	@r13,r3
    mov.l	@(8,r3),r1
    jsr	@r2
    mov	r6,r0
    mov.l	@r15+,r3
    mov.w	r0,@r3
    bra	.Ladx_fs51
    mov	r10,r4
.Ladx_fs44:
    mov	#1,r5
    mov	r5,r4
.Ladx_fs51:
    mov.w	.Ladx_fs52,r7
    mov	r4,r5
    cmp/ge	r7,r4
    bt.s	.Ladx_fs53
    shll2	r5
.Ladx_fs54:
    mov.l	@(4,r15),r0
    mov	r8,r2
    shll	r2
    mov.w	.Ladx_fs55,r10
    add	r0,r2
    mov.l	@r13,r0
    mov.l	.Ladx_fs50,r3
    add	#1,r8
    mov.l	@(r0,r5),r1
    add	r10,r1
    jsr	@r3
    mov	r6,r0
    mov.w	r0,@r2
    mov.l	@(8,r14),r3
    cmp/ge	r3,r8
    bf	.Ladx_fs56
    bra	.Ladx_fs47
    mov	r12,r11
.Ladx_fs56:
    add	#2,r4
    cmp/ge	r7,r4
    bf.s	.Ladx_fs54
    add	#8,r5
.Ladx_fs53:
    bra	.Ladx_fs40
    mov	r12,r9
.Ladx_fs42:
    add	#1,r9
.Ladx_fs40:
    mov	#3,r10
    cmp/ge	r10,r9
    bf	.Ladx_fs41
    mov	r9,r0
    cmp/eq	#3,r0
    bf	.Ladx_fs47
    mov.l	.Ladx_fs57,r2
    mov.l	.Ladx_fs58,r4
    jsr	@r2
    nop
.Ladx_fs47:
    mov	r11,r0
    cmp/eq	#-4,r0
    bf	.Ladx_fs59
    mov.l	.Ladx_fs57,r2
    mov.l	.Ladx_fs60,r4
    jsr	@r2
    nop
.Ladx_fs59:
    bsr	_ADXF_Close
    mov.l	@(12,r15),r4
.Ladx_fs29:
    mov	r11,r0
.Ladx_fs33:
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
    .size _ADXF_LoadPartition,.-_ADXF_LoadPartition

    .global _ADXF_LoadPartitionEx
    .type _ADXF_LoadPartitionEx,@function
// @verified - d
_ADXF_LoadPartitionEx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r7,r14
    mov.l	r4,@(4,r15)
    mov.l	r5,@r15
    mov	r7,r5
    mov.l	r6,@(8,r15)
    bsr	_adxf_ChkPrmPt
    mov.l	@(4,r15),r4
    mov	r0,r11
    cmp/pz	r11
    bt	.Ladx_fs61
    bra	.Ladx_fs62
    nop
.Ladx_fs61:
    mov.l	@(8,r15),r5
    bsr	_ADXF_Open
    mov.l	@r15,r4
    tst	r0,r0
    bf.s	.Ladx_fs63
    mov.l	r0,@(12,r15)
    mov.l	.Ladx_fs57,r2
    mov.l	.Ladx_fs64,r4
    jsr	@r2
    nop
    bra	.Ladx_fs65
    mov	#-1,r0
.Ladx_fs52:
    .word	0x0200
.Ladx_fs55:
    .word	0x07ff
    .word	0x0000
.Ladx_fs50:
    .long	__divls
.Ladx_fs58:
    .long	.Ladx_fs_CSG+144
.Ladx_fs57:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs60:
    .long	.Ladx_fs_CSG+188
.Ladx_fs64:
    .long	.Ladx_fs_CSG+96
.Ladx_fs63:
    mov.l	.Ladx_fs66,r3
    mov	#0,r5
    mov	#-1,r11
    mov	#64,r6
    jsr	@r3
    mov	r14,r4
    mov.l	@(4,r15),r2
    mov	#0,r12
    mov.l	.Ladx_fs67,r0
    mov	r14,r4
    mov.l	.Ladx_fs68,r3
    shll2	r2
    mov.l	r14,@(r0,r2)
    mov	#40,r6
    mov.l	r12,@r14
    mov.l	@r15,r5
    jsr	@r3
    add	#16,r4
    mov	r14,r3
    mov.l	@(8,r15),r2
    add	#60,r3
    mov.l	.Ladx_fs69,r13
    mov.l	r2,@(56,r14)
    mov	r12,r0
    mov.l	.Ladx_fs70,r2
    mov	r12,r8
    mov.l	.Ladx_fs71,r4
    mov.b	r0,@(14,r14)
    mov.l	r3,@r15
    add	#2,r3
    mov.l	r3,@(4,r15)
    mov	#-32,r3
    and	r3,r2
    mov	r2,r1
    mov.l	r2,@r4
    mov.l	r2,@r13
    mov	r12,r2
    mov.l	r12,@(8,r14)
    bra	.Ladx_fs72
    mov	r2,r9
.Ladx_fs73:
    mov.l	@r13,r6
    mov	#1,r5
    bsr	_adxf_LoadData
    mov.l	@(12,r15),r4
    cmp/pl	r0
    bf	.Ladx_fs74
    mov.l	@(8,r14),r3
    mov.w	.Ladx_fs75,r6
    tst	r3,r3
    bf	.Ladx_fs76
    mov.l	@r13,r5
    mov.l	.Ladx_fs77,r4
    add	#4,r5
    mov.l	@r5,r3
    cmp/gt	r4,r3
    bf	.Ladx_fs78
    mov.l	.Ladx_fs79,r14
    mov	#-4,r11
    mov.l	.Ladx_fs80,r3
    mov.l	r4,@r5
    jsr	@r3
    mov	r14,r4
    bra	.Ladx_fs81
    nop
.Ladx_fs78:
    mov.l	@r5,r0
    mov.l	.Ladx_fs82,r2
    mov.w	r0,@(12,r14)
    extu.w	r0,r0
    mov	r0,r3
    add	#1,r3
    shll	r3
    mov.l	r0,@(8,r14)
    add	#62,r3
    shlr2	r3
    shll2	r3
    mov.l	r3,@(4,r14)
    mov.l	@r15,r1
    mov.l	r1,@-r15
    mov.l	@r13,r3
    mov.l	@(8,r3),r1
    jsr	@r2
    mov	r6,r0
    mov.l	@r15+,r3
    mov.w	r0,@r3
    bra	.Ladx_fs83
    mov	r10,r4
.Ladx_fs76:
    mov	#1,r5
    mov	r5,r4
.Ladx_fs83:
    mov.w	.Ladx_fs84,r7
    mov	r4,r5
    cmp/ge	r7,r4
    bt.s	.Ladx_fs85
    shll2	r5
.Ladx_fs86:
    mov.l	@(4,r15),r0
    mov	r8,r2
    shll	r2
    mov.w	.Ladx_fs87,r10
    add	r0,r2
    mov.l	@r13,r0
    mov.l	.Ladx_fs82,r3
    add	#1,r8
    mov.l	@(r0,r5),r1
    add	r10,r1
    jsr	@r3
    mov	r6,r0
    mov.w	r0,@r2
    mov.l	@(8,r14),r3
    cmp/ge	r3,r8
    bf	.Ladx_fs88
    bra	.Ladx_fs81
    mov	r12,r11
.Ladx_fs88:
    add	#2,r4
    cmp/ge	r7,r4
    bf.s	.Ladx_fs86
    add	#8,r5
.Ladx_fs85:
    bra	.Ladx_fs72
    mov	r12,r9
.Ladx_fs75:
    .word	0x0800
.Ladx_fs84:
    .word	0x0200
.Ladx_fs87:
    .word	0x07ff
.Ladx_fs66:
    .long	_memset
.Ladx_fs67:
    .long	_adxf_ptinfo
.Ladx_fs68:
    .long	_strncpy
.Ladx_fs71:
    .long	.Ladx_fs_BSG+8320
.Ladx_fs70:
    .long	.Ladx_fs_BSG+32
.Ladx_fs69:
    .long	.Ladx_fs_BSG+8324
.Ladx_fs77:
    .long	0x00010000
.Ladx_fs79:
    .long	.Ladx_fs_CSG+188
.Ladx_fs80:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs82:
    .long	__divls
.Ladx_fs74:
    add	#1,r9
.Ladx_fs72:
    mov	#3,r10
    cmp/ge	r10,r9
    bf	.Ladx_fs73
    mov	r9,r0
    cmp/eq	#3,r0
    bf	.Ladx_fs81
    mov.l	.Ladx_fs89,r2
    mov.l	.Ladx_fs90,r4
    jsr	@r2
    nop
.Ladx_fs81:
    bsr	_ADXF_Close
    mov.l	@(12,r15),r4
.Ladx_fs62:
    mov	r11,r0
.Ladx_fs65:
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
    .size _ADXF_LoadPartitionEx,.-_ADXF_LoadPartitionEx

    .global _ADXF_LoadPartitionNw
    .type _ADXF_LoadPartitionNw,@function
// @verified - d
_ADXF_LoadPartitionNw:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	r5,@(4,r15)
    mov	r7,r14
    mov	r7,r5
    mov	r4,r12
    mov.l	r6,@r15
    bsr	_adxf_ChkPrmPt
    mov	r12,r4
    mov	r0,r4
    cmp/pz	r4
    bt	.Ladx_fs91
    bra	.Ladx_fs92
    mov	r4,r0
.Ladx_fs91:
    mov.l	.Ladx_fs93,r2
    mov.l	@r2,r3
    cmp/pz	r3
    bf	.Ladx_fs94
    mov.l	.Ladx_fs95,r4
    bra	.Ladx_fs96
    nop
.Ladx_fs94:
    mov.l	@r15,r5
    mov.l	.Ladx_fs97,r11
    bsr	_ADXF_Open
    mov.l	@(4,r15),r4
    tst	r0,r0
    bf.s	.Ladx_fs98
    mov.l	r0,@r11
    mov.l	.Ladx_fs99,r4
.Ladx_fs96:
    mov.l	.Ladx_fs89,r3
    jsr	@r3
    nop
    bra	.Ladx_fs92
    mov	#-1,r0
.Ladx_fs98:
    mov.l	.Ladx_fs100,r3
    mov	#0,r13
    mov.l	.Ladx_fs93,r2
    mov	r13,r5
    mov.l	.Ladx_fs101,r1
    mov	#64,r6
    mov.l	r12,@r2
    mov.l	r13,@r3
    jsr	@r1
    mov	r14,r4
    mov.l	.Ladx_fs102,r0
    shll2	r12
    mov.l	.Ladx_fs103,r3
    mov	r14,r4
    mov.l	r14,@(r0,r12)
    mov	#40,r6
    mov.l	r13,@r14
    mov.l	@(4,r15),r5
    jsr	@r3
    add	#16,r4
    mov.l	@r15,r2
    mov	r13,r0
    mov	#-32,r3
    mov.l	.Ladx_fs104,r4
    mov.l	r2,@(56,r14)
    mov	#1,r5
    mov.l	.Ladx_fs105,r2
    mov.b	r0,@(14,r14)
    mov.l	.Ladx_fs106,r0
    and	r3,r2
    mov	r2,r1
    mov	r1,r6
    mov.l	r2,@r4
    mov.l	r2,@r0
    bsr	_ADXF_ReadNw32
    mov.l	@r11,r4
    cmp/pz	r0
    bt.s	.Ladx_fs107
    mov.l	r0,@r15
    bsr	_ADXF_Close
    mov.l	@r11,r4
    bra	.Ladx_fs92
    mov.l	@r15,r0
.Ladx_fs107:
    mov	r13,r0
    mov.l	r13,@(8,r14)
.Ladx_fs92:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXF_LoadPartitionNw,.-_ADXF_LoadPartitionNw

    .global _adxf_CloseLdptnwHn
    .type _adxf_CloseLdptnwHn,@function
// @verified - d
_adxf_CloseLdptnwHn:
    sts.l	pr,@-r15
    mov.l	.Ladx_fs97,r3
    bsr	_ADXF_Close
    mov.l	@r3,r4
    mov.l	.Ladx_fs93,r1
    mov	#0,r4
    mov.l	.Ladx_fs97,r3
    mov	#-1,r2
    mov.l	.Ladx_fs100,r0
    mov.l	r4,@r3
    mov.l	r2,@r1
    lds.l	@r15+,pr
    rts
    mov.l	r4,@r0
    .size _adxf_CloseLdptnwHn,.-_adxf_CloseLdptnwHn

    .global _ADXF_StopPtLd
    .type _ADXF_StopPtLd,@function
// @verified - d
_ADXF_StopPtLd:
    mov.l	.Ladx_fs97,r3
    sts.l	pr,@-r15
    mov.l	@r3,r4
    tst	r4,r4
    bt	.Ladx_fs108
    mov.l	.Ladx_fs93,r2
    mov.l	@r2,r1
    cmp/pz	r1
    bf	.Ladx_fs108
    bsr	_ADXF_GetStat
    nop
    cmp/eq	#1,r0
    bt	.Ladx_fs109
    mov.l	.Ladx_fs97,r2
    bsr	_ADXF_Stop
    mov.l	@r2,r4
.Ladx_fs109:
    bra	_adxf_CloseLdptnwHn
    lds.l	@r15+,pr
.Ladx_fs108:
    lds.l	@r15+,pr
    rts
    nop
    .word	0x0000
.Ladx_fs90:
    .long	.Ladx_fs_CSG+144
.Ladx_fs89:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs93:
    .long	_adxf_ldptnw_ptid
.Ladx_fs95:
    .long	.Ladx_fs_CSG+236
.Ladx_fs97:
    .long	_adxf_ldptnw_hn
.Ladx_fs99:
    .long	.Ladx_fs_CSG+292
.Ladx_fs100:
    .long	_adxf_flno
.Ladx_fs101:
    .long	_memset
.Ladx_fs102:
    .long	_adxf_ptinfo
.Ladx_fs103:
    .long	_strncpy
.Ladx_fs104:
    .long	.Ladx_fs_BSG+8320
.Ladx_fs105:
    .long	.Ladx_fs_BSG+32
.Ladx_fs106:
    .long	.Ladx_fs_BSG+8324
    .size _ADXF_StopPtLd,.-_ADXF_StopPtLd

    .global _ADXF_GetPtStat
    .type _ADXF_GetPtStat,@function
// @verified - d
_ADXF_GetPtStat:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Ladx_fs110,r1
    mov	r4,r2
    mov.l	.Ladx_fs111,r9
    mov.w	.Ladx_fs112,r10
    mov.l	.Ladx_fs113,r12
    mov.l	r4,@r15
    mov.l	@r1,r3
    cmp/eq	r3,r2
    bt	.Ladx_fs114
    mov.l	.Ladx_fs115,r4
    jsr	@r9
    nop
    bra	.Ladx_fs116
    mov	#-3,r0
.Ladx_fs114:
    mov.l	.Ladx_fs117,r3
    bsr	_ADXF_GetStat
    mov.l	@r3,r4
    cmp/eq	#3,r0
    bt.s	.Ladx_fs118
    mov	r0,r11
    bra	.Ladx_fs119
    nop
.Ladx_fs118:
    mov.l	@r15,r13
    mov.l	.Ladx_fs120,r0
    shll2	r13
    mov.l	@(r0,r13),r13
    mov	r13,r3
    add	#60,r3
    mov	r3,r8
    mov.l	r3,@r15
    mov.l	@(8,r13),r2
    add	#2,r8
    tst	r2,r2
    bf.s	.Ladx_fs121
    mov	#0,r14
    mov.l	.Ladx_fs122,r3
    mov	#3,r6
    mov.l	.Ladx_fs123,r5
    jsr	@r3
    mov.l	@r12,r4
    tst	r0,r0
    bt	.Ladx_fs124
    mov.l	.Ladx_fs125,r4
    bra	.Ladx_fs126
    nop
.Ladx_fs124:
    add	#1,r14
    mov.l	@r12,r3
    mov	r14,r4
    shll2	r4
    add	r3,r4
    mov.l	.Ladx_fs127,r2
    mov.l	@r4,r1
    cmp/gt	r2,r1
    bf	.Ladx_fs128
    mov.l	.Ladx_fs129,r4
.Ladx_fs126:
    jsr	@r9
    nop
    bsr	_adxf_CloseLdptnwHn
    nop
    bra	.Ladx_fs116
    mov	#4,r0
.Ladx_fs128:
    mov.l	@r4,r0
    add	#1,r14
    mov.w	r0,@(12,r13)
    extu.w	r0,r0
    mov	r0,r3
    add	#1,r3
    shll	r3
    mov.l	r0,@(8,r13)
    add	#62,r3
    mov	r14,r0
    shlr2	r3
    shll2	r0
    shll2	r3
    mov.l	r3,@(4,r13)
    mov.l	@r12,r2
    mov.l	@r15,r3
    mov.l	@(r0,r2),r1
    mov.l	.Ladx_fs130,r2
    jsr	@r2
    mov	r10,r0
    mov.w	r0,@r3
.Ladx_fs121:
    mov.w	.Ladx_fs131,r9
    add	#1,r14
    cmp/ge	r9,r14
    bt	.Ladx_fs132
    mov.l	.Ladx_fs133,r4
    mov	#3,r5
    mov.w	.Ladx_fs134,r6
.Ladx_fs135:
    mov.l	@r4,r2
    mov	r14,r0
    shll2	r0
    add	#1,r2
    mov.l	r2,@r4
    add	#-1,r2
    mov.l	@r12,r3
    shll	r2
    add	r8,r2
    mov.l	@(r0,r3),r1
    mov.l	.Ladx_fs130,r3
    add	r6,r1
    jsr	@r3
    mov	r10,r0
    mov.w	r0,@r2
    mov.l	@r4,r3
    mov.l	@(8,r13),r2
    cmp/ge	r2,r3
    bf	.Ladx_fs136
    bsr	_adxf_CloseLdptnwHn
    mov	r5,r11
    bra	.Ladx_fs132
    nop
.Ladx_fs112:
    .word	0x0800
.Ladx_fs131:
    .word	0x0200
.Ladx_fs134:
    .word	0x07ff
.Ladx_fs113:
    .long	.Ladx_fs_BSG+8324
.Ladx_fs111:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs110:
    .long	_adxf_ldptnw_ptid
.Ladx_fs115:
    .long	.Ladx_fs_CSG+344
.Ladx_fs117:
    .long	_adxf_ldptnw_hn
.Ladx_fs120:
    .long	_adxf_ptinfo
.Ladx_fs123:
    .long	.Ladx_fs_CSG+396
.Ladx_fs122:
    .long	_memcmp
.Ladx_fs125:
    .long	.Ladx_fs_CSG+400
.Ladx_fs127:
    .long	0x00010000
.Ladx_fs129:
    .long	.Ladx_fs_CSG+452
.Ladx_fs130:
    .long	__divls
.Ladx_fs133:
    .long	_adxf_flno
.Ladx_fs136:
    add	#2,r14
    cmp/ge	r9,r14
    bf	.Ladx_fs135
.Ladx_fs132:
    cmp/ge	r9,r14
    bf	.Ladx_fs119
    mov.l	.Ladx_fs137,r3
    mov	#1,r5
    mov.l	@r12,r6
    bsr	_ADXF_ReadNw32
    mov.l	@r3,r4
    cmp/pz	r0
    bt	.Ladx_fs138
    bsr	_adxf_CloseLdptnwHn
    mov	#4,r11
    bra	.Ladx_fs119
    nop
.Ladx_fs138:
    mov.l	.Ladx_fs137,r3
    mov.l	@r3,r11
    mov.b	@(1,r11),r0
    mov	r0,r11
.Ladx_fs119:
    mov	r11,r0
.Ladx_fs116:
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
    .size _ADXF_GetPtStat,.-_ADXF_GetPtStat

    .global _ADXF_AddPartition
    .type _ADXF_AddPartition,@function
// @verified - d
_ADXF_AddPartition:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r6,r14
    mov	r14,r13
    mov.l	r4,@(4,r15)
    mov.l	r5,@r15
    mov	r14,r5
    mov.l	r7,@(12,r15)
    bsr	_adxf_ChkPrmPt
    mov.l	@(4,r15),r4
    mov	r0,r11
    cmp/pz	r11
    bt	.Ladx_fs139
    bra	.Ladx_fs140
    nop
.Ladx_fs139:
    mov.l	.Ladx_fs141,r8
    mov	#0,r5
    bsr	_ADXF_Open
    mov.l	@r15,r4
    tst	r0,r0
    bf.s	.Ladx_fs142
    mov.l	r0,@(8,r15)
    mov.l	.Ladx_fs143,r4
    jsr	@r8
    nop
    bra	.Ladx_fs144
    mov	#-1,r0
.Ladx_fs142:
    mov.l	@(4,r15),r4
    mov	#-1,r11
    mov.l	.Ladx_fs145,r3
    mov	#40,r6
    shll2	r4
    add	r3,r4
    mov.l	@r4,r2
    mov.l	r2,@r13
    mov.l	.Ladx_fs146,r2
    mov.l	r14,@r4
    mov	r13,r4
    mov.l	@r15,r5
    jsr	@r2
    add	#16,r4
    mov	r13,r3
    mov.l	.Ladx_fs147,r1
    mov.l	.Ladx_fs148,r4
    mov	#-32,r2
    mov.l	.Ladx_fs149,r14
    mov	#0,r12
    add	#60,r3
    mov	r12,r10
    and	r2,r1
    mov	#1,r0
    mov.b	r0,@(14,r13)
    mov.l	r3,@(4,r15)
    mov	r1,r3
    mov.l	r1,@r4
    mov.l	r1,@r14
    mov.l	r12,@r15
    mov.l	r10,@(8,r13)
    bra	.Ladx_fs150
    mov	r10,r9
.Ladx_fs151:
    mov.l	@r14,r6
    mov	#1,r5
    bsr	_adxf_LoadData
    mov.l	@(8,r15),r4
    cmp/pl	r0
    bf	.Ladx_fs152
    mov.l	@(8,r13),r3
    tst	r3,r3
    bf.s	.Ladx_fs153
    mov	r12,r4
    mov.l	@r14,r5
    mov.l	.Ladx_fs154,r4
    add	#4,r5
    mov.l	@r5,r3
    cmp/gt	r4,r3
    bf	.Ladx_fs155
    mov.l	.Ladx_fs156,r14
    mov	#-4,r11
    mov.l	r4,@r5
    jsr	@r8
    mov	r14,r4
    bra	.Ladx_fs157
    nop
.Ladx_fs155:
    mov.l	@r14,r2
    mov.l	@(12,r15),r3
    mov.l	@(4,r2),r4
    cmp/ge	r4,r3
    bt	.Ladx_fs158
    bra	.Ladx_fs159
    mov.l	@(12,r15),r3
.Ladx_fs137:
    .long	_adxf_ldptnw_hn
.Ladx_fs141:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs143:
    .long	.Ladx_fs_CSG+504
.Ladx_fs145:
    .long	_adxf_ptinfo
.Ladx_fs146:
    .long	_strncpy
.Ladx_fs148:
    .long	.Ladx_fs_BSG+8320
.Ladx_fs147:
    .long	.Ladx_fs_BSG+32
.Ladx_fs149:
    .long	.Ladx_fs_BSG+8324
.Ladx_fs154:
    .long	0x00010000
.Ladx_fs156:
    .long	.Ladx_fs_CSG+544
.Ladx_fs158:
    mov	r4,r3
.Ladx_fs159:
    mov	#2,r5
    mov.l	r3,@(8,r13)
    mov	r5,r4
.Ladx_fs153:
    mov.w	.Ladx_fs160,r5
    mov	r5,r9
    cmp/ge	r9,r4
    bt	.Ladx_fs161
.Ladx_fs162:
    mov.l	@r14,r3
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r3),r2
    tst	r2,r2
    bf	.Ladx_fs163
    bra	.Ladx_fs164
    add	#2,r4
.Ladx_fs163:
    mov.l	@r15,r5
    mov	r4,r1
    shll2	r1
    mov.w	.Ladx_fs165,r7
    add	#1,r5
    mov.l	r5,@r15
    add	#-1,r5
    mov.l	@(4,r15),r3
    shll2	r5
    shll	r5
    mov	r7,r6
    add	r3,r5
    mov.l	.Ladx_fs166,r3
    add	#1,r4
    mov.w	r10,@r5
    mov.l	@r14,r0
    add	#1,r6
    mov.l	@(r0,r1),r1
    add	r7,r1
    jsr	@r3
    mov	r6,r0
    mov.l	r0,@(4,r5)
    mov	r4,r1
    mov.l	@r14,r0
    shll2	r1
    mov.l	.Ladx_fs166,r3
    add	#1,r4
    mov.l	@(r0,r1),r1
    add	r7,r1
    jsr	@r3
    mov	r6,r0
    mov.w	r0,@(2,r5)
.Ladx_fs164:
    mov.l	@(8,r13),r2
    add	#1,r10
    cmp/ge	r2,r10
    bf	.Ladx_fs167
    bra	.Ladx_fs157
    mov	r12,r11
.Ladx_fs167:
    cmp/ge	r9,r4
    bf	.Ladx_fs162
.Ladx_fs161:
    bra	.Ladx_fs150
    mov	r12,r9
.Ladx_fs152:
    add	#1,r9
.Ladx_fs150:
    mov	#3,r4
    cmp/ge	r4,r9
    bf	.Ladx_fs151
    mov	r9,r0
    cmp/eq	#3,r0
    bf	.Ladx_fs157
    mov.l	.Ladx_fs168,r4
    jsr	@r8
    nop
.Ladx_fs157:
    mov.l	@r15,r0
    mov.w	r0,@(12,r13)
    mov.w	@(12,r13),r0
    mov.l	@r13,r3
    extu.w	r0,r0
    mov.l	@(4,r3),r3
    shll2	r0
    shll	r0
    add	r3,r0
    add	#60,r0
    mov.l	r0,@(4,r13)
    bsr	_ADXF_Close
    mov.l	@(8,r15),r4
.Ladx_fs140:
    mov	r11,r0
.Ladx_fs144:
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
    .size _ADXF_AddPartition,.-_ADXF_AddPartition

    .global _ADXF_GetPtinfoSize
    .type _ADXF_GetPtinfoSize,@function
// @verified - d
_ADXF_GetPtinfoSize:
    mov.l	.Ladx_fs169,r0
    shll2	r4
    mov.l	@(r0,r4),r4
    rts
    mov.l	@(4,r4),r0
    .size _ADXF_GetPtinfoSize,.-_ADXF_GetPtinfoSize

    .global _adxf_AllocAdxFs
    .type _adxf_AllocAdxFs,@function
// @verified - d
_adxf_AllocAdxFs:
    mov.l	.Ladx_fs170,r7
    mov.w	.Ladx_fs171,r3
    mov	r7,r5
    mov	r7,r4
    add	r3,r7
    cmp/hs	r7,r4
    bt.s	.Ladx_fs172
    mov	#0,r6
.Ladx_fs173:
    mov.b	@r4,r3
    tst	r3,r3
    bf	.Ladx_fs174
    bra	.Ladx_fs172
    mov	r5,r6
.Ladx_fs174:
    add	#96,r4
    cmp/hs	r7,r4
    bf.s	.Ladx_fs173
    add	#96,r5
.Ladx_fs172:
    rts
    mov	r6,r0
    .size _adxf_AllocAdxFs,.-_adxf_AllocAdxFs

    .global _adxf_CreateAdxFs
    .type _adxf_CreateAdxFs,@function
// @verified - d
_adxf_CreateAdxFs:
    sts.l	pr,@-r15
    bsr	_adxf_AllocAdxFs
    nop
    mov	r0,r4
    tst	r4,r4
    bf	.Ladx_fs175
    lds.l	@r15+,pr
    rts
    mov	#0,r0
.Ladx_fs175:
    mov	#1,r6
    mov.w	.Ladx_fs160,r3
    mov	r6,r0
    mov	#0,r5
    mov.b	r0,@(1,r4)
    mov	r5,r0
    mov.l	r5,@(4,r4)
    mov.l	r5,@(24,r4)
    mov.l	r5,@(28,r4)
    mov.l	r5,@(32,r4)
    mov.l	r3,@(44,r4)
    mov.b	r0,@(2,r4)
    mov.l	r0,@(8,r4)
    mov	r4,r0
    mov.b	r6,@r4
    lds.l	@r15+,pr
    rts
    nop
.Ladx_fs160:
    .word	0x0200
.Ladx_fs165:
    .word	0x07ff
.Ladx_fs171:
    .word	0x0600
.Ladx_fs166:
    .long	__divls
.Ladx_fs168:
    .long	.Ladx_fs_CSG+592
.Ladx_fs169:
    .long	_adxf_ptinfo
.Ladx_fs170:
    .long	_adxf_obj
    .size _adxf_CreateAdxFs,.-_adxf_CreateAdxFs

    .global _adxf_SetFileInfo
    .type _adxf_SetFileInfo,@function
// @verified - d
_adxf_SetFileInfo:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Ladx_fs176,r11
    mov	r5,r13
    tst	r13,r13
    bf.s	.Ladx_fs177
    mov	r4,r12
    mov.l	.Ladx_fs178,r4
    jsr	@r11
    nop
    bra	.Ladx_fs179
    mov	#-1,r0
.Ladx_fs177:
    mov.l	.Ladx_fs180,r2
    mov	r15,r5
    add	#4,r5
    jsr	@r2
    mov	r13,r4
    mov	r0,r14
    cmp/pz	r14
    bt	.Ladx_fs181
    mov.l	.Ladx_fs182,r4
    bra	.Ladx_fs183
    nop
.Ladx_fs181:
    mov.l	.Ladx_fs184,r3
    mov	r15,r5
    jsr	@r3
    mov	r13,r4
    mov	r0,r14
    cmp/pz	r14
    bt	.Ladx_fs185
    mov.l	.Ladx_fs186,r4
.Ladx_fs183:
    jsr	@r11
    nop
    bra	.Ladx_fs179
    mov	r14,r0
.Ladx_fs185:
    mov.l	.Ladx_fs187,r3
    mov	r12,r4
    mov	#40,r6
    mov	r13,r5
    jsr	@r3
    add	#52,r4
    mov.l	@(4,r15),r2
    mov	#0,r0
    mov.l	r2,@(12,r12)
    mov.l	@r15,r3
    mov.l	r3,@(16,r12)
.Ladx_fs179:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxf_SetFileInfo,.-_adxf_SetFileInfo

    .global _adxf_SetFileInfoEx
    .type _adxf_SetFileInfoEx,@function
// @verified - d
_adxf_SetFileInfoEx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    add	#-40,r15
    mov.l	.Ladx_fs176,r10
    mov	r5,r12
    tst	r12,r12
    mov	r4,r13
    bf.s	.Ladx_fs188
    mov.l	r6,@r15
    mov.l	.Ladx_fs178,r4
    bra	.Ladx_fs189
    nop
.Ladx_fs188:
    mov.l	.Ladx_fs190,r2
    mov	r15,r4
    mov	#0,r6
    mov	#32,r5
    jsr	@r2
    add	#8,r4
    tst	r0,r0
    bf.s	.Ladx_fs191
    mov	r0,r14
    mov.l	.Ladx_fs192,r4
.Ladx_fs189:
    jsr	@r10
    nop
    bra	.Ladx_fs193
    nop
.Ladx_fs191:
    mov.l	.Ladx_fs194,r3
    mov	r14,r6
    mov.l	@r15,r5
    jsr	@r3
    mov	r12,r4
    tst	r0,r0
    bf.s	.Ladx_fs195
    mov	r0,r11
    mov.l	.Ladx_fs196,r4
    jsr	@r10
    nop
    mov.l	@r14,r3
    mov.l	@(12,r3),r2
    jsr	@r2
    mov	r14,r4
.Ladx_fs193:
    bra	.Ladx_fs197
    mov	#-1,r0
.Ladx_fs176:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs178:
    .long	.Ladx_fs_CSG+636
.Ladx_fs180:
    .long	_ADXSTM_GetFsizeSct
.Ladx_fs182:
    .long	.Ladx_fs_CSG+688
.Ladx_fs184:
    .long	_ADXSTM_GetFsizeByte
.Ladx_fs186:
    .long	.Ladx_fs_CSG+736
.Ladx_fs187:
    .long	_strncpy
.Ladx_fs190:
    .long	_SJRBF_Create
.Ladx_fs192:
    .long	.Ladx_fs_CSG+784
.Ladx_fs194:
    .long	_ADXSTM_OpenFnameEx
.Ladx_fs196:
    .long	.Ladx_fs_CSG+824
.Ladx_fs195:
    mov.l	.Ladx_fs198,r3
    jsr	@r3
    mov	r11,r4
    mov.l	.Ladx_fs199,r2
    mov	r0,r10
    jsr	@r2
    mov	r11,r4
    mov.l	@r14,r3
    mov.l	@(12,r3),r2
    jsr	@r2
    mov	r14,r4
    mov.w	.Ladx_fs200,r3
    add	r10,r3
    cmp/pz	r3
    bt	.Ladx_fs201
    mov.w	.Ladx_fs200,r2
    add	r2,r3
.Ladx_fs201:
    mov	#-11,r2
    mov	r13,r4
    shad	r2,r3
    mov	r12,r5
    mov.l	r3,@(4,r15)
    mov	#40,r6
    mov.l	.Ladx_fs202,r3
    jsr	@r3
    add	#52,r4
    mov.l	@r15,r2
    mov	#92,r0
    mov.l	r2,@(r0,r13)
    mov	#0,r0
    mov.l	@(4,r15),r3
    mov.l	r3,@(12,r13)
    mov.l	r10,@(16,r13)
.Ladx_fs197:
    add	#40,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxf_SetFileInfoEx,.-_adxf_SetFileInfoEx

    .global _ADXF_Open
    .type _ADXF_Open,@function
// @verified - d
_ADXF_Open:
    mov.l	r14,@-r15
    mov	#-1,r3
    mov.l	r13,@-r15
    mov	r5,r13
    mov.l	r12,@-r15
    mov	r4,r12
    sts.l	pr,@-r15
    mov	r12,r6
    mov	#0,r5
    mov	r13,r7
    mov.l	r3,@-r15
    bsr	_adxf_SetCmdHstry
    mov	#1,r4
    mov.l	.Ladx_fs203,r3
    jsr	@r3
    add	#4,r15
    bsr	_adxf_CreateAdxFs
    nop
    mov	r0,r14
    tst	r14,r14
    bt	.Ladx_fs204
    mov	r12,r5
    mov	r13,r6
    bsr	_adxf_SetFileInfoEx
    mov	r14,r4
    mov	r0,r4
    cmp/pz	r4
    bt	.Ladx_fs204
    bsr	_ADXF_Close
    mov	r14,r4
    mov	#0,r14
.Ladx_fs204:
    mov.l	.Ladx_fs205,r3
    jsr	@r3
    nop
    mov	#-1,r2
    mov	r12,r6
    mov	#1,r5
    mov.l	r2,@-r15
    mov	r13,r7
    bsr	_adxf_SetCmdHstry
    mov	r5,r4
    mov	r14,r0
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXF_Open,.-_ADXF_Open

    .global _adxf_SetAfsFileInfo
    .type _adxf_SetAfsFileInfo,@function
// @verified - d
_adxf_SetAfsFileInfo:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-60,r15
    mov	r15,r3
    mov.l	r5,@(12,r15)
    mov.l	r6,@(16,r15)
    mov	r4,r14
    mov.l	r3,@-r15
    mov	r15,r2
    add	#12,r2
    mov.l	r2,@-r15
    mov	r15,r6
    mov	r15,r7
    mov.l	@(24,r15),r5
    add	#28,r6
    add	#12,r7
    bsr	_ADXF_GetFnameRangeEx
    mov.l	@(20,r15),r4
    mov	r0,r4
    cmp/pz	r4
    bt.s	.Ladx_fs206
    add	#8,r15
    mov	#-3,r0
    add	#60,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_fs206:
    mov	r15,r5
    mov.l	.Ladx_fs202,r3
    mov	r14,r4
    mov	#40,r6
    add	#20,r5
    jsr	@r3
    add	#52,r4
    mov.l	@(4,r15),r2
    mov	#92,r0
    mov.l	r2,@(r0,r14)
    mov	#0,r0
    mov.l	@(8,r15),r3
    mov.l	r3,@(48,r14)
    mov.l	@r15,r2
    mov.l	r2,@(12,r14)
    mov.l	@r15,r3
    shll8	r3
    shll2	r3
    shll	r3
    mov.l	r3,@(16,r14)
    add	#60,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_fs200:
    .word	0x07ff
    .word	0x0000
.Ladx_fs198:
    .long	_ADXSTM_GetFileLen
.Ladx_fs199:
    .long	_ADXSTM_Close
.Ladx_fs202:
    .long	_strncpy
.Ladx_fs203:
    .long	_ADXCRS_Lock
.Ladx_fs205:
    .long	_ADXCRS_Unlock
    .size _adxf_SetAfsFileInfo,.-_adxf_SetAfsFileInfo

    .global _ADXF_OpenAfs
    .type _ADXF_OpenAfs,@function
// @verified - d
_ADXF_OpenAfs:
    mov.l	r14,@-r15
    mov	#-1,r3
    mov.l	r13,@-r15
    mov	r5,r13
    mov.l	r12,@-r15
    mov	r4,r12
    sts.l	pr,@-r15
    mov	r12,r6
    mov	#0,r5
    mov	r13,r7
    mov.l	r3,@-r15
    bsr	_adxf_SetCmdHstry
    mov	#2,r4
    mov.l	.Ladx_fs207,r3
    jsr	@r3
    add	#4,r15
    bsr	_adxf_CreateAdxFs
    nop
    mov	r0,r14
    tst	r14,r14
    bt	.Ladx_fs208
    mov	r12,r5
    mov	r13,r6
    bsr	_adxf_SetAfsFileInfo
    mov	r14,r4
    mov	r0,r4
    cmp/pz	r4
    bt	.Ladx_fs208
    bsr	_ADXF_Close
    mov	r14,r4
    mov	#0,r14
.Ladx_fs208:
    mov.l	.Ladx_fs209,r3
    jsr	@r3
    nop
    mov	#-1,r2
    mov	r12,r6
    mov	#1,r5
    mov.l	r2,@-r15
    mov	r13,r7
    bsr	_adxf_SetCmdHstry
    mov	#2,r4
    mov	r14,r0
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXF_OpenAfs,.-_ADXF_OpenAfs

    .global _adxf_CloseSjStm
    .type _adxf_CloseSjStm,@function
// @verified - d
_adxf_CloseSjStm:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.l	@(4,r14),r3
    tst	r3,r3
    bt	.Ladx_fs210
    mov.l	.Ladx_fs211,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    mov	#0,r2
    mov.l	r2,@(4,r14)
.Ladx_fs210:
    mov.l	@(8,r14),r3
    tst	r3,r3
    bt	.Ladx_fs212
    mov.b	@(2,r14),r0
    tst	r0,r0
    bf	.Ladx_fs212
    mov.l	.Ladx_fs213,r2
    mov.l	@r2,r0
    cmp/eq	#1,r0
    bf	.Ladx_fs214
    mov.l	.Ladx_fs215,r1
    mov.l	@(40,r14),r5
    jsr	@r1
    mov.l	@(36,r14),r4
.Ladx_fs214:
    mov.l	@(8,r14),r3
    mov.l	r3,@r15
    mov.l	@r3,r2
    mov.l	@(12,r2),r1
    jsr	@r1
    mov	r3,r4
    mov	#0,r3
    mov.l	r3,@(8,r14)
.Ladx_fs212:
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _adxf_CloseSjStm,.-_adxf_CloseSjStm

    .global _ADXF_Close
    .type _ADXF_Close,@function
// @verified - d
_ADXF_Close:
    mov.l	r14,@-r15
    mov	#-1,r3
    sts.l	pr,@-r15
    mov	r4,r14
    mov	r14,r6
    mov	#0,r5
    mov	r3,r7
    mov.l	r3,@-r15
    bsr	_adxf_SetCmdHstry
    mov	#3,r4
    tst	r14,r14
    bt.s	.Ladx_fs216
    add	#4,r15
    mov.l	.Ladx_fs207,r2
    jsr	@r2
    nop
    mov.b	@(1,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_fs217
    bsr	_ADXF_Stop
    mov	r14,r4
.Ladx_fs217:
    mov.l	.Ladx_fs218,r3
    mov	#0,r5
    mov	#96,r6
    jsr	@r3
    mov	r14,r4
    mov.l	.Ladx_fs209,r2
    jsr	@r2
    nop
    mov	#-1,r3
    mov	r14,r6
    mov	#1,r5
    mov.l	r3,@-r15
    mov	r3,r7
    bsr	_adxf_SetCmdHstry
    mov	#3,r4
    add	#4,r15
.Ladx_fs216:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_fs207:
    .long	_ADXCRS_Lock
.Ladx_fs209:
    .long	_ADXCRS_Unlock
.Ladx_fs211:
    .long	_ADXSTM_Close
.Ladx_fs213:
    .long	_adxf_ocbi_fg
.Ladx_fs215:
    .long	_ADXF_Ocbi
.Ladx_fs218:
    .long	_memset
    .size _ADXF_Close,.-_ADXF_Close

    .global _ADXF_CloseAll
    .type _ADXF_CloseAll,@function
// @verified - d
_ADXF_CloseAll:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.w	.Ladx_fs219,r12
    mov.l	.Ladx_fs220,r5
    sts.l	pr,@-r15
    add	r5,r12
    mov	r5,r14
    mov	r5,r4
    mov	r5,r13
.Ladx_fs221:
    mov.b	@r14,r0
    cmp/eq	#1,r0
    bf	.Ladx_fs222
    bsr	_ADXF_Close
    mov	r13,r4
.Ladx_fs222:
    add	#96,r14
    cmp/hs	r12,r14
    bf.s	.Ladx_fs221
    add	#96,r13
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXF_CloseAll,.-_ADXF_CloseAll

    .global _adxf_read_sj32
    .type _adxf_read_sj32,@function
// @verified - d
_adxf_read_sj32:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r4,r14
    mov.l	r5,@r15
    mov.l	r6,@(4,r15)
    mov.l	@(4,r14),r3
    tst	r3,r3
    bt	.Ladx_fs223
    mov.l	.Ladx_fs224,r3
    mov.l	.Ladx_fs225,r4
    jsr	@r3
    nop
    bra	.Ladx_fs226
    mov	#-1,r0
.Ladx_fs223:
    mov.l	.Ladx_fs227,r2
    jsr	@r2
    nop
    mov.l	@(48,r14),r2
    mov.l	@(20,r14),r3
    add	r3,r2
    mov.l	r2,@(24,r14)
    mov.l	@(12,r14),r4
    mov.l	@(20,r14),r3
    mov.l	@r15,r2
    sub	r3,r4
    cmp/ge	r4,r2
    bt	.Ladx_fs228
    bra	.Ladx_fs229
    mov.l	@r15,r3
.Ladx_fs228:
    mov	r4,r3
.Ladx_fs229:
    mov.l	r3,@(28,r14)
    mov	#92,r0
    mov	#0,r1
    mov	r14,r4
    mov.l	r1,@(32,r14)
    mov.l	@(4,r15),r3
    mov.l	r3,@-r15
    mov.l	.Ladx_fs230,r3
    mov.l	@(r0,r14),r5
    mov.l	@(24,r14),r6
    mov.l	@(28,r14),r7
    jsr	@r3
    add	#52,r4
    mov	r0,r4
    tst	r4,r4
    bf.s	.Ladx_fs231
    add	#4,r15
    mov.l	.Ladx_fs224,r3
    mov.l	.Ladx_fs232,r4
    jsr	@r3
    nop
    bra	.Ladx_fs233
    mov	#-1,r13
.Ladx_fs231:
    mov.l	.Ladx_fs234,r3
    mov.l	r4,@(4,r14)
    jsr	@r3
    mov.l	@(44,r14),r5
    mov.l	.Ladx_fs235,r3
    mov	#2,r0
    mov.b	r0,@(1,r14)
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	@(28,r14),r13
.Ladx_fs233:
    mov.l	.Ladx_fs236,r2
    jsr	@r2
    nop
    mov	r13,r0
.Ladx_fs226:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _adxf_read_sj32,.-_adxf_read_sj32

    .global _ADXF_ReadSj32
    .type _ADXF_ReadSj32,@function
// @verified - d
_ADXF_ReadSj32:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Ladx_fs224,r13
    mov	r4,r14
    tst	r14,r14
    mov.l	r5,@r15
    bf.s	.Ladx_fs237
    mov.l	r6,@(4,r15)
    mov.l	.Ladx_fs238,r4
    bra	.Ladx_fs239
    nop
.Ladx_fs237:
    mov.l	@r15,r2
    cmp/pz	r2
    bt	.Ladx_fs240
    mov.l	.Ladx_fs241,r4
.Ladx_fs239:
    jsr	@r13
    nop
    bra	.Ladx_fs242
    nop
.Ladx_fs240:
    mov.l	@(4,r15),r3
    tst	r3,r3
    bf	.Ladx_fs243
    mov.l	.Ladx_fs244,r4
    jsr	@r13
    nop
.Ladx_fs242:
    bra	.Ladx_fs245
    mov	#-3,r0
.Ladx_fs219:
    .word	0x0600
.Ladx_fs220:
    .long	_adxf_obj
.Ladx_fs225:
    .long	.Ladx_fs_CSG+864
.Ladx_fs224:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs227:
    .long	_ADXCRS_Lock
.Ladx_fs230:
    .long	_ADXSTM_OpenFileRangeEx
.Ladx_fs232:
    .long	.Ladx_fs_CSG+916
.Ladx_fs234:
    .long	_ADXSTM_SetReqRdSize
.Ladx_fs235:
    .long	_ADXSTM_Start
.Ladx_fs236:
    .long	_ADXCRS_Unlock
.Ladx_fs238:
    .long	.Ladx_fs_CSG+960
.Ladx_fs241:
    .long	.Ladx_fs_CSG+1000
.Ladx_fs244:
    .long	.Ladx_fs_CSG+1044
.Ladx_fs243:
    mov.b	@(1,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_fs246
    bra	.Ladx_fs245
    mov	#0,r0
.Ladx_fs246:
    mov.l	.Ladx_fs247,r2
    jsr	@r2
    nop
    mov.l	@r15,r5
    mov.l	@(4,r15),r6
    bsr	_adxf_read_sj32
    mov	r14,r4
    mov.l	.Ladx_fs248,r3
    mov.l	r0,@r15
    mov	#1,r0
    jsr	@r3
    mov.b	r0,@(2,r14)
    mov.l	@r15,r0
.Ladx_fs245:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXF_ReadSj32,.-_ADXF_ReadSj32

    .global _ADXF_ReadNw32
    .type _ADXF_ReadNw32,@function
// @verified - d
_ADXF_ReadNw32:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r6,r13
    mov.l	r6,@-r15
    mov	r4,r14
    mov	r5,r11
    mov	#0,r5
    mov	r14,r6
    mov	r11,r7
    bsr	_adxf_SetCmdHstry
    mov	#4,r4
    mov.l	.Ladx_fs249,r12
    tst	r14,r14
    bf.s	.Ladx_fs250
    add	#4,r15
    mov.l	.Ladx_fs251,r4
    bra	.Ladx_fs252
    nop
.Ladx_fs250:
    cmp/pz	r11
    bt	.Ladx_fs253
    mov.l	.Ladx_fs254,r4
.Ladx_fs252:
    jsr	@r12
    nop
    bra	.Ladx_fs255
    nop
.Ladx_fs253:
    tst	r13,r13
    bf	.Ladx_fs256
    mov.l	.Ladx_fs257,r4
    jsr	@r12
    nop
    bra	.Ladx_fs255
    nop
.Ladx_fs256:
    mov	#31,r3
    mov	r13,r4
    tst	r3,r4
    bt	.Ladx_fs258
    mov.l	.Ladx_fs259,r4
    jsr	@r12
    nop
.Ladx_fs255:
    bra	.Ladx_fs260
    mov	#-3,r0
.Ladx_fs258:
    mov.b	@(1,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_fs261
    bra	.Ladx_fs260
    mov	#0,r0
.Ladx_fs261:
    mov.l	@(8,r14),r2
    tst	r2,r2
    bt	.Ladx_fs262
    mov.l	.Ladx_fs263,r4
    jsr	@r12
    nop
    bra	.Ladx_fs260
    mov	#-1,r0
.Ladx_fs262:
    mov	r11,r5
    shll8	r5
    shll2	r5
    mov.l	.Ladx_fs264,r3
    shll	r5
    mov	#0,r6
    mov.l	r5,@r15
    jsr	@r3
    mov	r13,r4
    mov	r0,r12
    tst	r12,r12
    bf	.Ladx_fs265
    bra	.Ladx_fs260
    mov	#-2,r0
.Ladx_fs265:
    mov.l	.Ladx_fs247,r2
    mov.l	r13,@(36,r14)
    mov.l	@r15,r3
    jsr	@r2
    mov.l	r3,@(40,r14)
    mov.l	.Ladx_fs266,r1
    mov.l	@r1,r0
    cmp/eq	#1,r0
    bf	.Ladx_fs267
    mov.l	.Ladx_fs268,r2
    mov.l	@(40,r14),r5
    jsr	@r2
    mov.l	@(36,r14),r4
.Ladx_fs267:
    mov	r11,r5
    mov	r12,r6
    bsr	_adxf_read_sj32
    mov	r14,r4
    cmp/pl	r0
    bt.s	.Ladx_fs269
    mov.l	r0,@r15
    mov.l	@r12,r2
    mov.l	@(12,r2),r3
    jsr	@r3
    mov	r12,r4
    bra	.Ladx_fs270
    nop
.Ladx_fs269:
    mov.l	r12,@(8,r14)
.Ladx_fs270:
    mov.l	.Ladx_fs248,r3
    mov	#0,r0
    jsr	@r3
    mov.b	r0,@(2,r14)
    mov	r14,r6
    mov	#1,r5
    mov.l	r13,@-r15
    mov	r11,r7
    bsr	_adxf_SetCmdHstry
    mov	#4,r4
    add	#4,r15
    mov.l	@r15,r0
.Ladx_fs260:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXF_ReadNw32,.-_ADXF_ReadNw32

    .global _ADXF_Stop
    .type _ADXF_Stop,@function
// @verified - d
_ADXF_Stop:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	#-1,r3
    mov	r4,r14
    mov	r14,r6
    mov	#0,r5
    mov.l	r3,@-r15
    mov	r3,r7
    bsr	_adxf_SetCmdHstry
    mov	#5,r4
    tst	r14,r14
    bf.s	.Ladx_fs271
    add	#4,r15
    mov.l	.Ladx_fs249,r2
    mov.l	.Ladx_fs272,r4
    jsr	@r2
    nop
    mov	#-3,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_fs271:
    mov.b	@(1,r14),r0
    cmp/eq	#1,r0
    bt	.Ladx_fs273
    mov.b	@(1,r14),r0
    cmp/eq	#3,r0
    bf	.Ladx_fs274
    mov	#1,r0
    bra	.Ladx_fs273
    mov.b	r0,@(1,r14)
.Ladx_fs274:
    mov.l	@(4,r14),r2
    tst	r2,r2
    bf	.Ladx_fs275
    mov.l	.Ladx_fs249,r3
    mov.l	.Ladx_fs276,r4
    jsr	@r3
    nop
    mov	#-1,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_fs275:
    mov.l	.Ladx_fs247,r2
    jsr	@r2
    nop
    mov.l	.Ladx_fs277,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	.Ladx_fs278,r2
    mov	r15,r5
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	@r15,r3
    mov.l	r3,@(32,r14)
    bsr	_adxf_CloseSjStm
    mov	r14,r4
    mov.l	.Ladx_fs248,r3
    mov	#1,r0
    jsr	@r3
    mov.b	r0,@(1,r14)
    mov	#-1,r2
    mov	r14,r6
    mov	#1,r5
    mov.l	r2,@-r15
    mov	r2,r7
    bsr	_adxf_SetCmdHstry
    mov	#5,r4
    add	#4,r15
.Ladx_fs273:
    mov.l	@(20,r14),r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _ADXF_Stop,.-_ADXF_Stop

    .global _adxf_ExecOne
    .type _adxf_ExecOne,@function
// @verified - d
_adxf_ExecOne:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r14
    mov.b	@(1,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_fs279
    mov.l	.Ladx_fs280,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    mov.l	.Ladx_fs278,r3
    mov	r15,r5
    mov.b	r0,@(1,r14)
    jsr	@r3
    mov.l	@(4,r14),r4
    mov.l	@r15,r2
    mov.l	r2,@(32,r14)
    mov.b	@(1,r14),r0
    cmp/eq	#3,r0
    bt.s	.Ladx_fs281
    mov	r0,r4
    mov	r4,r0
    cmp/eq	#4,r0
    bf	.Ladx_fs279
.Ladx_fs281:
    mov.l	@(20,r14),r2
    mov.l	@(32,r14),r3
    add	r3,r2
    mov.l	r2,@(20,r14)
    bsr	_adxf_CloseSjStm
    mov	r14,r4
.Ladx_fs279:
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Ladx_fs247:
    .long	_ADXCRS_Lock
.Ladx_fs248:
    .long	_ADXCRS_Unlock
.Ladx_fs249:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs251:
    .long	.Ladx_fs_CSG+1084
.Ladx_fs254:
    .long	.Ladx_fs_CSG+1124
.Ladx_fs257:
    .long	.Ladx_fs_CSG+1168
.Ladx_fs259:
    .long	.Ladx_fs_CSG+1208
.Ladx_fs263:
    .long	.Ladx_fs_CSG+1264
.Ladx_fs264:
    .long	_SJRBF_Create
.Ladx_fs266:
    .long	_adxf_ocbi_fg
.Ladx_fs268:
    .long	_ADXF_Ocbi
.Ladx_fs272:
    .long	.Ladx_fs_CSG+1304
.Ladx_fs276:
    .long	.Ladx_fs_CSG+1340
.Ladx_fs277:
    .long	_ADXSTM_Stop
.Ladx_fs278:
    .long	_ADXSTM_GetCurOfst
.Ladx_fs280:
    .long	_ADXSTM_GetStat
    .size _adxf_ExecOne,.-_adxf_ExecOne

    .global _ADXF_ExecServer
    .type _ADXF_ExecServer,@function
// @verified - d
_ADXF_ExecServer:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    mov.l	.Ladx_fs282,r3
    jsr	@r3
    nop
    mov.w	.Ladx_fs283,r13
    mov.l	.Ladx_fs284,r4
    add	r4,r13
    mov	r4,r14
.Ladx_fs285:
    mov	r14,r4
    mov.b	@r4,r0
    cmp/eq	#1,r0
    bf	.Ladx_fs286
    bsr	_adxf_ExecOne
    nop
.Ladx_fs286:
    add	#96,r14
    cmp/hs	r13,r14
    bf	.Ladx_fs285
    lds.l	@r15+,pr
    mov.l	.Ladx_fs287,r2
    mov.l	@r15+,r13
    jmp	@r2
    mov.l	@r15+,r14
    .size _ADXF_ExecServer,.-_ADXF_ExecServer

    .global _ADXF_Seek
    .type _ADXF_Seek,@function
// @verified - d
_ADXF_Seek:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    mov	r6,r13
    mov.l	r12,@-r15
    mov	r5,r12
    sts.l	pr,@-r15
    mov.l	.Ladx_fs288,r3
    mov	#0,r5
    mov	r12,r7
    mov.l	r6,@-r15
    mov	r14,r6
    jsr	@r3
    mov	#6,r4
    tst	r14,r14
    bf.s	.Ladx_fs289
    add	#4,r15
    mov.l	.Ladx_fs290,r4
    bra	.Ladx_fs291
    nop
.Ladx_fs289:
    mov.b	@(1,r14),r0
    cmp/eq	#2,r0
    bf	.Ladx_fs292
    bsr	_ADXF_Stop
    mov	r14,r4
.Ladx_fs292:
    tst	r13,r13
    bf	.Ladx_fs293
    bra	.Ladx_fs294
    mov.l	r12,@(20,r14)
.Ladx_fs293:
    mov	r13,r0
    cmp/eq	#1,r0
    bf	.Ladx_fs295
    mov.l	@(20,r14),r2
    add	r12,r2
    bra	.Ladx_fs294
    mov.l	r2,@(20,r14)
.Ladx_fs295:
    cmp/eq	#2,r0
    bf	.Ladx_fs296
    mov.l	@(12,r14),r3
    add	r12,r3
    bra	.Ladx_fs294
    mov.l	r3,@(20,r14)
.Ladx_fs296:
    mov.l	.Ladx_fs297,r4
.Ladx_fs291:
    mov.l	.Ladx_fs298,r3
    jsr	@r3
    nop
    bra	.Ladx_fs299
    mov	#-3,r0
.Ladx_fs294:
    mov.l	@(20,r14),r2
    cmp/pz	r2
    bt	.Ladx_fs300
    mov	#0,r1
    bra	.Ladx_fs301
    mov.l	r1,@(20,r14)
.Ladx_fs300:
    mov.l	@(20,r14),r3
    mov.l	@(12,r14),r2
    cmp/gt	r2,r3
    bf	.Ladx_fs301
    mov.l	@(12,r14),r0
    mov.l	r0,@(20,r14)
.Ladx_fs301:
    mov.l	.Ladx_fs288,r3
    mov	#1,r5
    mov	r14,r6
    mov.l	r13,@-r15
    mov	r12,r7
    jsr	@r3
    mov	#6,r4
    add	#4,r15
    mov.l	@(20,r14),r0
.Ladx_fs299:
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _ADXF_Seek,.-_ADXF_Seek

    .global _ADXF_Tell
    .type _ADXF_Tell,@function
// @verified - d
_ADXF_Tell:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Ladx_fs302
    mov.l	.Ladx_fs298,r2
    mov.l	.Ladx_fs303,r4
    jsr	@r2
    nop
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs302:
    mov.l	@(20,r4),r0
    lds.l	@r15+,pr
    rts
    nop
.Ladx_fs283:
    .word	0x0600
    .word	0x0000
.Ladx_fs282:
    .long	_ADXCRS_Lock
.Ladx_fs284:
    .long	_adxf_obj
.Ladx_fs287:
    .long	_ADXCRS_Unlock
.Ladx_fs288:
    .long	_adxf_SetCmdHstry
.Ladx_fs290:
    .long	.Ladx_fs_CSG+1384
.Ladx_fs297:
    .long	.Ladx_fs_CSG+1420
.Ladx_fs298:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs303:
    .long	.Ladx_fs_CSG+1460
    .size _ADXF_Tell,.-_ADXF_Tell

    .global _ADXF_GetFsizeSct
    .type _ADXF_GetFsizeSct,@function
// @verified - d
_ADXF_GetFsizeSct:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Ladx_fs304
    mov.l	.Ladx_fs305,r2
    mov.l	.Ladx_fs306,r4
    jsr	@r2
    nop
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs304:
    mov.l	@(12,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _ADXF_GetFsizeSct,.-_ADXF_GetFsizeSct

    .global _ADXF_GetFsizeByte
    .type _ADXF_GetFsizeByte,@function
// @verified - d
_ADXF_GetFsizeByte:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Ladx_fs307
    mov.l	.Ladx_fs305,r2
    mov.l	.Ladx_fs308,r4
    jsr	@r2
    nop
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs307:
    mov.l	@(16,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _ADXF_GetFsizeByte,.-_ADXF_GetFsizeByte

    .global _ADXF_GetNumReqSct
    .type _ADXF_GetNumReqSct,@function
// @verified - d
_ADXF_GetNumReqSct:
    sts.l	pr,@-r15
    add	#-4,r15
    tst	r4,r4
    bf.s	.Ladx_fs309
    mov.l	r5,@r15
    mov.l	.Ladx_fs305,r2
    mov.l	.Ladx_fs310,r4
    jsr	@r2
    nop
    mov.l	@r15,r3
    mov	#0,r2
    mov.l	r2,@r3
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs309:
    mov.l	@(24,r4),r2
    mov.l	@r15,r3
    mov.l	r2,@r3
    mov.l	@(28,r4),r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    nop
    .size _ADXF_GetNumReqSct,.-_ADXF_GetNumReqSct

    .global _ADXF_GetNumReadSct
    .type _ADXF_GetNumReadSct,@function
// @verified - d
_ADXF_GetNumReadSct:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Ladx_fs311
    mov.l	.Ladx_fs305,r2
    mov.l	.Ladx_fs312,r4
    jsr	@r2
    nop
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs311:
    mov.l	@(32,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _ADXF_GetNumReadSct,.-_ADXF_GetNumReadSct

    .global _ADXF_GetStat
    .type _ADXF_GetStat,@function
// @verified - d
_ADXF_GetStat:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Ladx_fs313
    mov.l	.Ladx_fs305,r2
    mov.l	.Ladx_fs314,r4
    jsr	@r2
    nop
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs313:
    mov.b	@(1,r4),r0
    lds.l	@r15+,pr
    rts
    nop
    .size _ADXF_GetStat,.-_ADXF_GetStat

    .global _adxf_ChkPrmGfr
    .type _adxf_ChkPrmGfr,@function
// @verified - d
_adxf_ChkPrmGfr:
    sts.l	pr,@-r15
    cmp/pz	r4
    bf	.Ladx_fs315
    mov.w	.Ladx_fs316,r2
    cmp/ge	r2,r4
    bt	.Ladx_fs315
    mov.l	.Ladx_fs317,r0
    shll2	r4
    mov.l	@(r0,r4),r4
    tst	r4,r4
    bf	.Ladx_fs318
.Ladx_fs315:
    mov.l	.Ladx_fs305,r3
    mov.l	.Ladx_fs319,r4
    jsr	@r3
    nop
    bra	.Ladx_fs320
    nop
.Ladx_fs318:
    cmp/pz	r5
    bf	.Ladx_fs321
    mov.l	@(8,r4),r2
    cmp/ge	r2,r5
    bf	.Ladx_fs322
.Ladx_fs321:
    mov.l	.Ladx_fs305,r2
    mov.l	.Ladx_fs323,r4
    jsr	@r2
    nop
.Ladx_fs320:
    lds.l	@r15+,pr
    rts
    mov	#-3,r0
.Ladx_fs322:
    mov	#0,r0
    lds.l	@r15+,pr
    rts
    nop
.Ladx_fs316:
    .word	0x0100
.Ladx_fs306:
    .long	.Ladx_fs_CSG+1496
.Ladx_fs305:
    .long	_ADXERR_CallErrFunc1
.Ladx_fs308:
    .long	.Ladx_fs_CSG+1540
.Ladx_fs310:
    .long	.Ladx_fs_CSG+1584
.Ladx_fs312:
    .long	.Ladx_fs_CSG+1628
.Ladx_fs314:
    .long	.Ladx_fs_CSG+1676
.Ladx_fs317:
    .long	_adxf_ptinfo
.Ladx_fs319:
    .long	.Ladx_fs_CSG+1716
.Ladx_fs323:
    .long	.Ladx_fs_CSG+1752
    .size _adxf_ChkPrmGfr,.-_adxf_ChkPrmGfr

    .global _ADXF_GetFnameRange
    .type _ADXF_GetFnameRange,@function
// @verified - d
_ADXF_GetFnameRange:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r5,r12
    mov	r12,r5
    mov	r7,r10
    mov.l	r4,@r15
    mov.l	r6,@(4,r15)
    mov.l	@(40,r15),r11
    bsr	_adxf_ChkPrmGfr
    mov.l	@r15,r4
    mov	r0,r8
    cmp/pz	r8
    bt	.Ladx_fs324
    mov	#-1,r4
    mov.l	r4,@r10
    bra	.Ladx_fs325
    mov.l	r4,@r11
.Ladx_fs324:
    mov.l	@r15,r14
    mov.l	.Ladx_fs326,r0
    shll2	r14
    bra	.Ladx_fs327
    mov.l	@(r0,r14),r14
.Ladx_fs328:
    mov	r14,r6
    add	#60,r6
    bra	.Ladx_fs329
    mov	r5,r4
.Ladx_fs330:
    mov	r4,r13
    shll2	r13
    shll	r13
    add	r6,r13
    mov.w	@r13,r3
    extu.w	r3,r3
    cmp/eq	r12,r3
    bf	.Ladx_fs331
    mov	r14,r5
    add	#16,r5
    mov	#40,r6
    jsr	@r9
    mov.l	@(4,r15),r4
    mov.l	@(4,r13),r3
    mov.l	r3,@r10
    mov.w	@(2,r13),r0
    extu.w	r0,r0
    bra	.Ladx_fs325
    mov.l	r0,@r11
.Ladx_fs331:
    add	#1,r4
.Ladx_fs329:
    mov.w	@(12,r14),r0
    extu.w	r0,r0
    cmp/ge	r0,r4
    bf	.Ladx_fs330
    mov.l	@r14,r14
.Ladx_fs327:
    mov.l	@r14,r2
    mov.l	.Ladx_fs332,r9
    tst	r2,r2
    bf.s	.Ladx_fs328
    mov	#0,r5
    mov	r14,r4
    add	#60,r4
    mov.w	@r4+,r13
    cmp/pl	r12
    mov.l	r4,@r15
    mov	r5,r4
    extu.w	r13,r13
    bf.s	.Ladx_fs333
    mov.l	@r15,r6
.Ladx_fs334:
    mov.w	@r6+,r3
    add	#1,r4
    cmp/ge	r12,r4
    extu.w	r3,r3
    bf.s	.Ladx_fs334
    add	r3,r13
.Ladx_fs333:
    mov	r14,r5
    add	#16,r5
    mov	#40,r6
    jsr	@r9
    mov.l	@(4,r15),r4
    shll	r12
    mov.l	r13,@r10
    mov.l	@r15,r0
    mov.w	@(r0,r12),r3
    extu.w	r3,r3
    mov.l	r3,@r11
.Ladx_fs325:
    mov	r8,r0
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
    .size _ADXF_GetFnameRange,.-_ADXF_GetFnameRange

    .global _ADXF_GetFnameRangeEx
    .type _ADXF_GetFnameRangeEx,@function
// @verified - d
_ADXF_GetFnameRangeEx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r5,r12
    mov	r12,r5
    mov.l	r4,@r15
    mov	r7,r9
    mov.l	r6,@(8,r15)
    mov.l	@(48,r15),r10
    mov.l	@(44,r15),r11
    bsr	_adxf_ChkPrmGfr
    mov.l	@r15,r4
    cmp/pz	r0
    mov.l	r0,@(4,r15)
    bt.s	.Ladx_fs335
    mov	#0,r5
    mov	#-1,r4
    mov.l	r5,@r9
    mov.l	r4,@r11
    bra	.Ladx_fs336
    mov.l	r4,@r10
.Ladx_fs335:
    mov.l	@r15,r14
    mov.l	.Ladx_fs326,r0
    shll2	r14
    bra	.Ladx_fs337
    mov.l	@(r0,r14),r14
.Ladx_fs338:
    mov	r14,r6
    add	#60,r6
    bra	.Ladx_fs339
    mov	r5,r4
.Ladx_fs340:
    mov	r4,r13
    shll2	r13
    shll	r13
    add	r6,r13
    mov.w	@r13,r3
    extu.w	r3,r3
    cmp/eq	r12,r3
    bf	.Ladx_fs341
    mov	r14,r5
    add	#16,r5
    mov	#40,r6
    jsr	@r8
    mov.l	@(8,r15),r4
    mov.l	@(56,r14),r3
    mov.l	r3,@r9
    mov.l	@(4,r13),r2
    mov.l	r2,@r11
    mov.w	@(2,r13),r0
    extu.w	r0,r0
    bra	.Ladx_fs336
    mov.l	r0,@r10
.Ladx_fs341:
    add	#1,r4
.Ladx_fs339:
    mov.w	@(12,r14),r0
    extu.w	r0,r0
    cmp/ge	r0,r4
    bf	.Ladx_fs340
    mov.l	@r14,r14
.Ladx_fs337:
    mov.l	@r14,r2
    mov.l	.Ladx_fs332,r8
    tst	r2,r2
    bf	.Ladx_fs338
    mov	r14,r4
    add	#60,r4
    mov.w	@r4+,r13
    cmp/pl	r12
    mov.l	r4,@r15
    mov	r5,r4
    extu.w	r13,r13
    bf.s	.Ladx_fs342
    mov.l	@r15,r6
.Ladx_fs343:
    mov.w	@r6+,r3
    add	#1,r4
    cmp/ge	r12,r4
    extu.w	r3,r3
    bf.s	.Ladx_fs343
    add	r3,r13
.Ladx_fs342:
    mov	r14,r5
    add	#16,r5
    mov	#40,r6
    jsr	@r8
    mov.l	@(8,r15),r4
    mov.l	@(56,r14),r3
    shll	r12
    mov.l	r3,@r9
    mov.l	r13,@r11
    mov.l	@r15,r0
    mov.w	@(r0,r12),r3
    extu.w	r3,r3
    mov.l	r3,@r10
.Ladx_fs336:
    mov.l	@(4,r15),r0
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
    .size _ADXF_GetFnameRangeEx,.-_ADXF_GetFnameRangeEx

    .global _ADXF_SetOcbiSw
    .type _ADXF_SetOcbiSw,@function
// @verified - d
_ADXF_SetOcbiSw:
    mov.l	.Ladx_fs344,r3
    rts
    mov.l	r4,@r3
    .size _ADXF_SetOcbiSw,.-_ADXF_SetOcbiSw

    .global _ADXF_SetReqRdSct
    .type _ADXF_SetReqRdSct,@function
// @verified - d
_ADXF_SetReqRdSct:
    mov.b	@(1,r4),r0
    cmp/eq	#2,r0
    bf	.Ladx_fs345
    mov.l	.Ladx_fs346,r2
    mov.l	.Ladx_fs347,r4
    jmp	@r2
    nop
.Ladx_fs345:
    rts
    mov.l	r5,@(44,r4)
.Ladx_fs326:
    .long	_adxf_ptinfo
.Ladx_fs332:
    .long	_strncpy
.Ladx_fs344:
    .long	_adxf_ocbi_fg
.Ladx_fs347:
    .long	.Ladx_fs_CSG+1788
.Ladx_fs346:
    .long	_ADXERR_CallErrFunc1
    .size _ADXF_SetReqRdSct,.-_ADXF_SetReqRdSct

    .section .rodata.adx_fs,"a",@progbits
    .align 2
.Ladx_fs_CSG:
    .asciz	"E9040801:'ptid' is range outside.(adxf_ChkPrmPt)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040802:'ptinfo' is NULL.(adxf_ChkPrmPt)"
    .byte	0x00,0x00
    .asciz	"E9040804:can't open file.(ADXF_LoadPartition)"
    .byte	0x00,0x00
    .asciz	"E9040805:read error.(ADXF_LoadPartition)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040806:file is broken.(ADXF_LoadPartition)"
    .byte	0x00,0x00,0x00
    .asciz	"E0042401:multi-load partition.(ADXF_LoadPartitionNw)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040804:can't open file.(ADXF_LoaddPartitionNw)"
    .byte	0x00,0x00,0x00
    .asciz	"E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)"
    .byte	0x00
    .asciz	"AFS"
    .asciz	"E0040701:Illigal format(not AFS).(ADXF_GetPtStat)"
    .byte	0x00,0x00
    .asciz	"E0040702:Illigal number of file.(ADXF_GetPtStat)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040808:can't open.(ADXF_AddPartition)"
    .asciz	"E9040810:file is broken.(ADXF_LoadPartition)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040809:read error.(ADXF_LoadPartition)"
    .byte	0x00,0x00,0x00
    .asciz	"E9081901:illigal parameter fname=null.(ADXF_Open)"
    .byte	0x00,0x00
    .asciz	"E9040902:can't get file size(sct).(ADXF_Open)"
    .byte	0x00,0x00
    .asciz	"E9040903:can't get file size(byte).(ADXF_Open)"
    .byte	0x00
    .asciz	"E0041301:can't create SJ.(ADXF_Open)"
    .byte	0x00,0x00,0x00
    .asciz	"E0041201:can't open file.(ADXF_Open)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040815:'adxf->stm' isn't NULL.(adxf_read_sj32)"
    .byte	0x00,0x00,0x00
    .asciz	"E0041302:can't open file.(adxf_read_sj32)"
    .byte	0x00,0x00
    .asciz	"E9040811:'adxf' is NULL.(ADXF_ReadSj32)"
    .asciz	"E9040812:'nsct'is negative.(ADXF_ReadSj32)"
    .byte	0x00
    .asciz	"E9040813:'sj'is NULL.(ADXF_ReadSj32)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040816:'adxf' is NULL.(ADXF_ReadNw32)"
    .asciz	"E9040817:'nsct' is negative.(ADXF_ReadNw32)"
    .asciz	"E9040818:'buf' is NULL.(ADXF_ReadNw32)"
    .byte	0x00
    .asciz	"E9040819:'buf' isn't 32byte alignment.(ADXF_ReadNw32)"
    .byte	0x00,0x00
    .asciz	"E9040821:'sj' is NULL.(ADXF_ReadNw32)"
    .byte	0x00,0x00
    .asciz	"E9040822:'adxf' is NULL.(ADXF_Stop)"
    .asciz	"E9040823:'adxf->stm' is NULL.(ADXF_Stop)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040825:'adxf' is NULL.(ADXF_Seek)"
    .asciz	"E9040826:'type' is illigal.(ADXF_Seek)"
    .byte	0x00
    .asciz	"E9040827:'adxf' is NULL.(ADXF_Tell)"
    .asciz	"E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)"
    .byte	0x00
    .asciz	"E9040829:'adxf' is NULL.(ADXF_GetFsizeByte)"
    .asciz	"E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)"
    .asciz	"E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)"
    .byte	0x00,0x00,0x00
    .asciz	"E9040832:'adxf' is NULL.(ADXF_GetStat)"
    .byte	0x00
    .asciz	"E9040828:'ptid' is range outside."
    .byte	0x00,0x00
    .asciz	"E9040828:'flid' is range outside."
    .byte	0x00,0x00
    .asciz	"E0041201:state is reading(ADXF_SetReqRdSct)"

    .section .bss.adx_fs,"aw",@nobits
    .align 2
.Ladx_fs_BSG:
    .space	8328

#endif
