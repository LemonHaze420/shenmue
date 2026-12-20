#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.gdci,"ax",@progbits
    .align 2
    .global _gdCiGetInterface
    .type _gdCiGetInterface,@function
// @verified - d
_gdCiGetInterface:
    mov.l	.Lgdci0,r0
    rts
    nop
    .size _gdCiGetInterface,.-_gdCiGetInterface

    .global _gdCiGetGdfsWork
    .type _gdCiGetGdfsWork,@function
// @verified - d
_gdCiGetGdfsWork:
    sts.l	pr,@-r15
    mov.l	.Lgdci1,r3
    mov.l	.Lgdci2,r4
    jsr	@r3
    mov	#0,r5
    mov	r0,r4
    mov.l	.Lgdci3,r3
    mov.l	@r4,r2
    mov.l	r2,@r3
    mov.l	.Lgdci4,r2
    jsr	@r2
    nop
    lds.l	@r15+,pr
    mov.l	.Lgdci3,r3
    rts
    mov.l	@r3,r0
    .size _gdCiGetGdfsWork,.-_gdCiGetGdfsWork

    .global _gdCiExecServer
    .type _gdCiExecServer,@function
// @verified - d
_gdCiExecServer:
    mov.l	.Lgdci5,r5
    mov	r5,r6
    mov	r5,r4
    bra	.Lgdci6
    add	#96,r6
.Lgdci7:
    mov	r4,r5
    mov.l	@r5,r0
    add	#12,r4
    cmp/eq	#1,r0
.Lgdci6:
    cmp/hs	r6,r4
    bf	.Lgdci7
    rts
    nop
    .size _gdCiExecServer,.-_gdCiExecServer

    .global _gdCiEntryErrFunc
    .type _gdCiEntryErrFunc,@function
// @verified - d
_gdCiEntryErrFunc:
    tst	r4,r4
    bt	.Lgdci8
    mov.l	.Lgdci9,r2
    mov.l	r4,@r2
.Lgdci8:
    tst	r5,r5
    bt	.Lgdci10
    mov.l	.Lgdci11,r1
    mov.l	r5,@r1
.Lgdci10:
    rts
    nop
    .size _gdCiEntryErrFunc,.-_gdCiEntryErrFunc

    .global _gdCiGetFileSizeEx
    .type _gdCiGetFileSizeEx,@function
// @verified - d
_gdCiGetFileSizeEx:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    tst	r4,r4
    bf	.Lgdci12
    mov.l	.Lgdci13,r4
    mov.l	.Lgdci14,r5
    bsr	gdci_extra1
    mov	#1,r6
    bsr	gdci_extra0
    mov	#0,r4
    mov	#0,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lgdci12:
    mov.l	.Lgdci1,r2
    jsr	@r2
    nop
    mov.l	.Lgdci15,r3
    mov	r15,r5
    mov	r0,r14
    jsr	@r3
    mov	r0,r4
    tst	r0,r0
    bf	.Lgdci16
    mov.l	.Lgdci13,r4
    mov.l	.Lgdci17,r5
    bsr	gdci_extra1
    mov	#2,r6
    mov	#0,r2
    mov.l	r2,@r15
.Lgdci16:
    mov.l	.Lgdci4,r3
    jsr	@r3
    mov	r14,r4
    mov.l	@r15,r0
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _gdCiGetFileSizeEx,.-_gdCiGetFileSizeEx

    .global _gdCiGetFileSize
    .type _gdCiGetFileSize,@function
// @verified - d
_gdCiGetFileSize:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Lgdci18,r14
    tst	r4,r4
    bf	.Lgdci19
    mov.l	.Lgdci14,r5
    mov	#1,r6
    bsr	gdci_extra1
    mov	r14,r4
    bsr	gdci_extra0
    mov	#0,r4
    bra	.Lgdci20
    nop
.Lgdci19:
    mov.l	.Lgdci21,r3
    jsr	@r3
    mov	r15,r5
    mov	r0,r4
    tst	r4,r4
    bt	.Lgdci22
    mov	r4,r0
    cmp/eq	#-13,r0
    bt	.Lgdci20
    mov	r4,r0
    mov.l	.Lgdci17,r13
    cmp/eq	#-8,r0
    bf.s	.Lgdci23
    mov	r14,r4
    mov	#2,r6
    bra	.Lgdci24
    mov	r13,r5
.Lgdci23:
    mov	r13,r5
    add	#72,r5
    mov	#3,r6
.Lgdci24:
    bsr	gdci_extra1
    nop
    bsr	gdci_extra0
    mov	#0,r4
.Lgdci20:
    bra	.Lgdci25
    mov	#0,r0
.Lgdci22:
    mov.l	@(4,r15),r0
.Lgdci25:
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _gdCiGetFileSize,.-_gdCiGetFileSize

    .global _gdCiOpen
    .type _gdCiOpen,@function
// @verified - d
_gdCiOpen:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Lgdci26,r13
    mov.l	.Lgdci17,r12
    mov.l	r4,@r15
    mov.l	r5,@(4,r15)
    mov.l	@r15,r3
    tst	r3,r3
    bf.s	.Lgdci27
    mov	r12,r14
    mov	r14,r5
    add	#64,r5
    mov	#1,r6
    bsr	gdci_extra1
    mov	r13,r4
    bra	.Lgdci28
    nop
.Lgdci27:
    tst	r6,r6
    bt	.Lgdci29
    mov	r14,r5
    add	#16,r5
    mov	#2,r6
    bsr	gdci_extra1
    mov	r13,r4
    bra	.Lgdci28
    nop
.Lgdci29:
    bsr	.Lgdci30
    nop
    mov	r0,r14
    tst	r14,r14
    bf	.Lgdci31
    mov	r12,r5
    add	#24,r5
    mov	#3,r6
    bsr	gdci_extra1
    mov	r13,r4
    bra	.Lgdci28
    nop
.Lgdci31:
    mov.l	.Lgdci1,r3
    mov.l	@(4,r15),r5
    jsr	@r3
    mov.l	@r15,r4
    mov	r0,r4
    tst	r4,r4
    bf	.Lgdci32
    bsr	.Lgdci33
    mov	r14,r4
    mov	r12,r5
    mov	#4,r6
    bsr	gdci_extra1
    mov	r13,r4
.Lgdci28:
    bsr	gdci_extra0
    mov	#0,r4
    bra	.Lgdci34
    mov	#0,r0
.Lgdci32:
    mov	#0,r3
    mov	r14,r0
    mov	#1,r2
    mov.l	r2,@r14
    mov.l	r4,@(4,r14)
    mov.l	r3,@(8,r14)
.Lgdci34:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _gdCiOpen,.-_gdCiOpen

    .global _gdCiClose
    .type _gdCiClose,@function
// @verified - d
_gdCiClose:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	@(8,r14),r3
    tst	r3,r3
    bt	.Lgdci35
    bsr	_gdCiStopTr
    nop
.Lgdci35:
    mov.l	.Lgdci4,r2
    jsr	@r2
    mov.l	@(4,r14),r4
    lds.l	@r15+,pr
    mov	r14,r4
    bra	.Lgdci33
    mov.l	@r15+,r14
    .size _gdCiClose,.-_gdCiClose

    .global _gdCiSeek
    .type _gdCiSeek,@function
// @verified - d
_gdCiSeek:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lgdci36,r3
    mov	r4,r14
    mov.l	r4,@r15
    jsr	@r3
    mov.l	@(4,r14),r4
    mov	r0,r4
    tst	r4,r4
    bt	.Lgdci37
    mov	r4,r0
    cmp/eq	#-13,r0
    bt	.Lgdci37
    mov.l	.Lgdci38,r4
    mov.l	.Lgdci39,r5
    bsr	gdci_extra1
    mov	#1,r6
    bsr	gdci_extra0
    mov	r14,r4
.Lgdci37:
    mov.l	@r15,r4
    add	#4,r15
    lds.l	@r15+,pr
    bra	_gdCiTell
    mov.l	@r15+,r14
    .size _gdCiSeek,.-_gdCiSeek

    .global _gdCiTell
    .type _gdCiTell,@function
// @verified - d
_gdCiTell:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Lgdci40,r3
    mov.l	@(4,r4),r4
    jmp	@r3
    add	#4,r15
    .word	0x0000
.Lgdci0:
    .long	.Lgdci_DSG+12
.Lgdci2:
    .long	.Lgdci_CSG+4
.Lgdci1:
    .long	_gdFsOpen
.Lgdci3:
    .long	.Lgdci_DSG+8
.Lgdci4:
    .long	_gdFsClose
.Lgdci5:
    .long	.Lgdci_BSG
.Lgdci9:
    .long	.Lgdci_DSG
.Lgdci11:
    .long	.Lgdci_DSG+4
.Lgdci14:
    .long	.Lgdci_DSG+180
.Lgdci13:
    .long	.Lgdci_CSG+8
.Lgdci15:
    .long	_gdFsGetFileSize
.Lgdci17:
    .long	.Lgdci_DSG+116
.Lgdci18:
    .long	.Lgdci_CSG+28
.Lgdci21:
    .long	_gdFsGetDirInfo
.Lgdci26:
    .long	.Lgdci_CSG+48
.Lgdci36:
    .long	_gdFsSeek
.Lgdci39:
    .long	.Lgdci_DSG+148
.Lgdci38:
    .long	.Lgdci_CSG+60
.Lgdci40:
    .long	_gdFsTell
    .size _gdCiTell,.-_gdCiTell

    .global _gdCiReqRd
    .type _gdCiReqRd,@function
// @verified - d
_gdCiReqRd:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Lgdci41,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    mov	r0,r4
    cmp/pz	r4
    bt	.Lgdci42
    mov	r4,r0
    cmp/eq	#-13,r0
    bt	.Lgdci43
    mov.l	.Lgdci44,r4
    mov.l	.Lgdci45,r5
    bsr	gdci_extra1
    mov	#1,r6
    bsr	gdci_extra0
    mov	r14,r4
.Lgdci43:
    lds.l	@r15+,pr
    mov	#0,r0
    rts
    mov.l	@r15+,r14
.Lgdci42:
    mov	#2,r2
    mov	r4,r0
    mov.l	r2,@(8,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _gdCiReqRd,.-_gdCiReqRd

    .global _gdCiStopTr
    .type _gdCiStopTr,@function
// @verified - d
_gdCiStopTr:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Lgdci46,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    mov	#0,r2
    mov.l	r2,@(8,r14)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _gdCiStopTr,.-_gdCiStopTr

    .global _gdCiGetStat
    .type _gdCiGetStat,@function
// @verified - d
_gdCiGetStat:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	.Lgdci47,r3
    jsr	@r3
    mov.l	@(4,r14),r4
    cmp/eq	#2,r0
    bt.s	.Lgdci48
    mov	r0,r4
    mov	r4,r0
    cmp/eq	#1,r0
    bf	.Lgdci49
    mov	#1,r3
    bra	.Lgdci48
    mov.l	r3,@(8,r14)
.Lgdci49:
    tst	r4,r4
    bt	.Lgdci48
    mov	r4,r0
    cmp/eq	#5,r0
    bf	.Lgdci48
    mov	#3,r2
    mov.l	r2,@(8,r14)
.Lgdci48:
    lds.l	@r15+,pr
    mov.l	@(8,r14),r0
    rts
    mov.l	@r15+,r14
    .size _gdCiGetStat,.-_gdCiGetStat

    .global _gdCiGetSctLen
    .type _gdCiGetSctLen,@function
// @verified - d
_gdCiGetSctLen:
    mov.w	.Lgdci50,r0
    rts
    nop
    .size _gdCiGetSctLen,.-_gdCiGetSctLen

    .global _gdCiGetNumTr
    .type _gdCiGetNumTr,@function
// @verified - d
_gdCiGetNumTr:
    add	#-4,r15
    mov.l	r4,@r15
    mov.l	.Lgdci51,r3
    mov.l	@(4,r4),r4
    jmp	@r3
    add	#4,r15
    .size _gdCiGetNumTr,.-_gdCiGetNumTr

    .global _gdCiChangeDir
    .type _gdCiChangeDir,@function
// @verified - d
_gdCiChangeDir:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lgdci52
    mov.l	.Lgdci53,r5
    bra	.Lgdci54
    mov	#1,r6
.Lgdci52:
    mov.l	.Lgdci55,r2
    jsr	@r2
    nop
    mov	r0,r4
    tst	r4,r4
    bt	.Lgdci56
    mov.l	.Lgdci57,r5
    mov	#2,r6
.Lgdci54:
    mov.l	.Lgdci58,r4
    bsr	gdci_extra1
    nop
    bsr	gdci_extra0
    mov	#0,r4
    lds.l	@r15+,pr
    rts
    mov	#-1,r0
.Lgdci56:
    mov	#0,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _gdCiChangeDir,.-_gdCiChangeDir

    .global _gdCiGetNumFiles
    .type _gdCiGetNumFiles,@function
// @verified - d
_gdCiGetNumFiles:
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    bsr	_gdCiGetGdfsWork
    nop
    mov	r0,r4
    mov.l	@(16,r4),r5
    mov	#44,r1
    mov	r5,r13
    mov	#2,r6
    add	#16,r13
    mov	#0,r7
    bra	.Lgdci59
    mov	r7,r4
.Lgdci60:
    mul.l	r1,r4
    sts	macl,r3
    add	r13,r3
    mov.b	@(8,r3),r0
    extu.b	r0,r0
    tst	r6,r0
    bf.s	.Lgdci59
    add	#1,r4
    add	#1,r7
.Lgdci59:
    mov.l	@r5,r2
    cmp/ge	r2,r4
    bf	.Lgdci60
    lds.l	@r15+,pr
    mov	r7,r0
    rts
    mov.l	@r15+,r13
.Lgdci50:
    .word	0x0800
.Lgdci41:
    .long	_gdFsReqRd32
.Lgdci45:
    .long	.Lgdci_DSG+156
.Lgdci44:
    .long	.Lgdci_CSG+72
.Lgdci46:
    .long	_gdFsStopRd
.Lgdci47:
    .long	_gdFsGetStat
.Lgdci51:
    .long	_gdFsGetNumRd
.Lgdci53:
    .long	.Lgdci_DSG+164
.Lgdci55:
    .long	_gdFsChangeDir
.Lgdci57:
    .long	.Lgdci_DSG+172
.Lgdci58:
    .long	.Lgdci_CSG+84
    .size _gdCiGetNumFiles,.-_gdCiGetNumFiles

    .global _gdCiIsExistFile
    .type _gdCiIsExistFile,@function
// @verified - d
_gdCiIsExistFile:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Lgdci61,r14
    tst	r4,r4
    bf	.Lgdci62
    mov.l	.Lgdci63,r5
    mov	#1,r6
    bsr	gdci_extra1
    mov	r14,r4
    bsr	gdci_extra0
    mov	#0,r4
    bra	.Lgdci64
    nop
.Lgdci62:
    mov.l	.Lgdci65,r3
    jsr	@r3
    mov	r15,r5
    mov	r0,r4
    tst	r4,r4
    bt	.Lgdci66
    mov	r4,r0
    cmp/eq	#-13,r0
    bt	.Lgdci64
    mov	r4,r0
    mov.l	.Lgdci67,r13
    cmp/eq	#-8,r0
    bf.s	.Lgdci68
    mov	r14,r4
    mov	#2,r6
    bra	.Lgdci69
    mov	r13,r5
.Lgdci68:
    mov	r13,r5
    add	#72,r5
    mov	#3,r6
.Lgdci69:
    bsr	gdci_extra1
    nop
    bsr	gdci_extra0
    mov	#0,r4
.Lgdci64:
    bra	.Lgdci70
    mov	#0,r0
.Lgdci66:
    mov	#1,r0
.Lgdci70:
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _gdCiIsExistFile,.-_gdCiIsExistFile

    .global _gdCiLoadDirInfo
    .type _gdCiLoadDirInfo,@function
// @verified - d
_gdCiLoadDirInfo:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Lgdci67,r14
    mov.l	r4,@(4,r15)
    mov.l	r5,@r15
    mov.l	@(4,r15),r3
    tst	r3,r3
    bf	.Lgdci71
    mov	r14,r5
    mov	#1,r6
    bra	.Lgdci72
    add	#16,r5
.Lgdci71:
    mov.l	@r15,r3
    tst	r3,r3
    bf	.Lgdci73
    mov	r14,r5
    add	#80,r5
    mov	#2,r6
.Lgdci72:
    mov.l	.Lgdci74,r4
    bsr	gdci_extra1
    nop
    bsr	gdci_extra0
    mov	#0,r4
    bra	.Lgdci75
    mov	#0,r0
.Lgdci73:
    bsr	_gdCiGetGdfsWork
    nop
    mov	r0,r4
    mov.l	@(16,r4),r10
    mov	#0,r4
    mov	r10,r2
    add	#16,r2
    mov	r4,r12
    mov	#44,r8
    mov.l	r2,@(8,r15)
    mov	r4,r13
    bra	.Lgdci76
    mov	#2,r9
.Lgdci77:
    mul.l	r8,r12
    mov.l	@(8,r15),r3
    sts	macl,r14
    add	r3,r14
    mov.b	@(8,r14),r0
    extu.b	r0,r0
    tst	r9,r0
    bf	.Lgdci78
    mov	r13,r11
    mov	r13,r3
    shll	r11
    mov.l	@(4,r15),r2
    add	r3,r11
    mov.l	.Lgdci79,r3
    shll2	r11
    shll2	r11
    add	r2,r11
    mov	#33,r6
    mov	r11,r4
    mov	#0,r5
    jsr	@r3
    add	#9,r4
    mov.l	.Lgdci80,r2
    mov	r14,r4
    jsr	@r2
    add	#10,r4
    mov	r14,r5
    mov.l	.Lgdci81,r3
    mov	r11,r4
    mov	r0,r6
    add	#10,r5
    jsr	@r3
    add	#9,r4
    mov.l	@(4,r14),r2
    add	#1,r13
    mov.l	r2,@(44,r11)
    mov.l	@r15,r3
    cmp/ge	r3,r13
    bt	.Lgdci82
.Lgdci78:
    add	#1,r12
.Lgdci76:
    mov.l	@r10,r3
    cmp/ge	r3,r12
    bf	.Lgdci77
.Lgdci82:
    mov	r13,r0
.Lgdci75:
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
    .size _gdCiLoadDirInfo,.-_gdCiLoadDirInfo

    .global _gdCiGetMaxByteRate
    .type _gdCiGetMaxByteRate,@function
// @verified - d
_gdCiGetMaxByteRate:
    mov.l	.Lgdci83,r0
    rts
    nop
.Lgdci30:
    mov.l	.Lgdci84,r5
    mov	r5,r6
    mov	r5,r4
    bra	.Lgdci85
    add	#96,r6
.Lgdci86:
    mov	r4,r5
    mov.l	@r5,r2
    tst	r2,r2
    bf	.Lgdci87
    rts
    mov	r5,r0
.Lgdci87:
    add	#12,r4
.Lgdci85:
    cmp/hs	r6,r4
    bf	.Lgdci86
    mov	#0,r0
    rts
    nop
.Lgdci33:
    mov	#0,r5
    mov.l	r5,@r4
    mov.l	r5,@(4,r4)
    rts
    mov.l	r5,@(8,r4)
    .size _gdCiGetMaxByteRate,.-_gdCiGetMaxByteRate

    .type gdci_extra0,@function
// @verified - d
gdci_extra0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lgdci88,r3
    mov.l	r4,@r15
    mov.l	@r3,r14
    tst	r14,r14
    bt	.Lgdci89
    mov.l	.Lgdci90,r2
    mov.l	.Lgdci91,r5
    mov.l	@r15,r6
    jsr	@r14
    mov.l	@r2,r4
.Lgdci89:
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lgdci61:
    .long	.Lgdci_CSG+100
.Lgdci63:
    .long	.Lgdci_DSG+180
.Lgdci65:
    .long	_gdFsGetDirInfo
.Lgdci67:
    .long	.Lgdci_DSG+116
.Lgdci74:
    .long	.Lgdci_CSG+120
.Lgdci79:
    .long	_memset
.Lgdci80:
    .long	_strlen
.Lgdci81:
    .long	_memcpy
.Lgdci83:
    .long	0x001ccccc
.Lgdci84:
    .long	.Lgdci_BSG
.Lgdci88:
    .long	.Lgdci_DSG
.Lgdci91:
    .long	.Lgdci_BSG+96
.Lgdci90:
    .long	.Lgdci_DSG+4
    .size gdci_extra0,.-gdci_extra0

    .type gdci_extra1,@function
// @verified - d
gdci_extra1:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-52,r15
    mov	r15,r1
    mov.l	.Lgdci92,r2
    mov.l	.Lgdci93,r3
    add	#12,r1
    mov.l	r4,@(8,r15)
    mov.l	r5,@(4,r15)
    mov.l	r6,@r15
    jsr	@r3
    mov	#40,r0
    mov.l	.Lgdci94,r1
    mov	#0,r5
    mov.w	.Lgdci95,r6
    mov.l	.Lgdci96,r14
    jsr	@r1
    mov	r14,r4
    mov.l	.Lgdci97,r3
    mov.l	@(8,r15),r5
    jsr	@r3
    mov	r14,r4
    mov.l	.Lgdci98,r5
    mov.l	.Lgdci99,r13
    jsr	@r13
    mov	r14,r4
    mov.l	@r15,r5
    mov	r15,r3
    add	#12,r3
    shll2	r5
    add	r3,r5
    mov.l	@r5,r5
    jsr	@r13
    mov	r14,r4
    mov.l	.Lgdci100,r5
    jsr	@r13
    mov	r14,r4
    mov.l	@(4,r15),r5
    mov.l	@(4,r5),r5
    jsr	@r13
    mov	r14,r4
    add	#52,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lgdci95:
    .word	0x0081
.Lgdci92:
    .long	.Lgdci_CSG+140
.Lgdci93:
    .long	__quick_evn_mvn
.Lgdci96:
    .long	.Lgdci_BSG+96
.Lgdci94:
    .long	_memset
.Lgdci97:
    .long	_strcpy
.Lgdci99:
    .long	_strcat
.Lgdci98:
    .long	.Lgdci_CSG+180
.Lgdci100:
    .long	.Lgdci_CSG+184
    .size gdci_extra1,.-gdci_extra1

    .section .rodata.gdci,"a",@progbits
    .align 2
.Lgdci_CSG:
    .global _gdci_build
_gdci_build:
    .long	.Lgdci_CSG+188
    .byte	0x2e,0x00,0x00,0x00
    .asciz	"gdCiGetFileSizeEx "
    .byte	0x00
    .asciz	"gdCiGetFileSize "
    .byte	0x00,0x00,0x00
    .asciz	"gdCiOpen "
    .byte	0x00,0x00
    .asciz	"gdCiSeek "
    .byte	0x00,0x00
    .asciz	"gdCiReqRd "
    .byte	0x00
    .asciz	"gdCiChangeDir "
    .byte	0x00
    .asciz	"gdCiIsExistFile "
    .byte	0x00,0x00,0x00
    .asciz	"gdCiLoadDirInfo "
    .byte	0x00,0x00,0x00
    .long	.Lgdci_CSG+580
    .long	.Lgdci_CSG+584
    .long	.Lgdci_CSG+588
    .long	.Lgdci_CSG+592
    .long	.Lgdci_CSG+596
    .long	.Lgdci_CSG+600
    .long	.Lgdci_CSG+604
    .long	.Lgdci_CSG+608
    .long	.Lgdci_CSG+612
    .long	.Lgdci_CSG+616
    .byte	0x23,0x00,0x00,0x00,0x3a,0x00,0x00,0x00
    .asciz	"\ngdCi Ver.1.03 Build:Jul 06 2000 22:37:42\n"
    .byte	0x00
    .asciz	"E00000001:"
    .byte	0x00
    .asciz	"File not Found"
    .byte	0x00
    .asciz	"E00000002:"
    .byte	0x00
    .asciz	"Gdfs Illegal Handle"
    .asciz	"E00000003:"
    .byte	0x00
    .asciz	"Illegal Parameter1"
    .byte	0x00
    .asciz	"E00000004:"
    .byte	0x00
    .asciz	"Gdci Table Empty"
    .byte	0x00,0x00,0x00
    .asciz	"E00000005:"
    .byte	0x00
    .asciz	"Gdfs Seek Error"
    .asciz	"E00000006:"
    .byte	0x00
    .asciz	"Gdfs Read Request Error"
    .asciz	"E00000007:"
    .byte	0x00
    .asciz	"Illegal Directory Name"
    .byte	0x00
    .asciz	"E00000008:"
    .byte	0x00
    .asciz	"Change Directory Failed"
    .asciz	"E00000009:"
    .byte	0x00
    .asciz	"Illegal File Name"
    .byte	0x00,0x00
    .asciz	"E00000010:"
    .byte	0x00
    .asciz	"GDFS Error"
    .byte	0x00
    .asciz	"E00000011:"
    .byte	0x00
    .asciz	"Illegal Parameter2"
    .byte	0x00,0x30,0x00,0x00,0x00,0x31,0x00,0x00,0x00,0x32,0x00,0x00,0x00,0x33,0x00,0x00
    .byte	0x00,0x34,0x00,0x00,0x00,0x35,0x00,0x00,0x00,0x36,0x00,0x00,0x00,0x37,0x00,0x00
    .byte	0x00,0x38,0x00,0x00,0x00,0x39,0x00

    .section .data.gdci,"aw",@progbits
    .align 2
.Lgdci_DSG:
    .global _gdci_err_func
_gdci_err_func:
    .byte	0x00,0x00,0x00,0x00
    .global _gdci_err_obj
_gdci_err_obj:
    .byte	0x00,0x00,0x00,0x00
    .global _gdci_gdfs_work
_gdci_gdfs_work:
    .byte	0x00,0x00,0x00,0x00
    .long	_gdCiExecServer
    .long	_gdCiEntryErrFunc
    .long	_gdCiGetFileSize
    .byte	0x00,0x00,0x00,0x00
    .long	_gdCiOpen
    .long	_gdCiClose
    .long	_gdCiSeek
    .long	_gdCiTell
    .long	_gdCiReqRd
    .byte	0x00,0x00,0x00,0x00
    .long	_gdCiStopTr
    .long	_gdCiGetStat
    .long	_gdCiGetSctLen
    .byte	0x00,0x00,0x00,0x00
    .long	_gdCiGetNumTr
    .long	_gdCiChangeDir
    .long	_gdCiIsExistFile
    .long	_gdCiGetNumFiles
    .long	_gdCiLoadDirInfo
    .long	_gdCiGetMaxByteRate
    .byte	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
    .long	_gdCiGetFileSizeEx
    .byte	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
    .long	.Lgdci_CSG+232
    .long	.Lgdci_CSG+244
    .long	.Lgdci_CSG+260
    .long	.Lgdci_CSG+272
    .long	.Lgdci_CSG+292
    .long	.Lgdci_CSG+304
    .long	.Lgdci_CSG+324
    .long	.Lgdci_CSG+336
    .long	.Lgdci_CSG+356
    .long	.Lgdci_CSG+368
    .long	.Lgdci_CSG+384
    .long	.Lgdci_CSG+396
    .long	.Lgdci_CSG+420
    .long	.Lgdci_CSG+432
    .long	.Lgdci_CSG+456
    .long	.Lgdci_CSG+468
    .long	.Lgdci_CSG+492
    .long	.Lgdci_CSG+504
    .long	.Lgdci_CSG+524
    .long	.Lgdci_CSG+536
    .long	.Lgdci_CSG+548
    .long	.Lgdci_CSG+560

    .section .bss.gdci,"aw",@nobits
    .align 2
.Lgdci_BSG:
    .space	225

#endif
