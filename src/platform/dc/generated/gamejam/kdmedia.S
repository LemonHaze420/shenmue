#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

    .section .text._kdRecvFrame,"ax",@progbits
    .align 5
    .global _kdRecvFrame
    .type _kdRecvFrame,@function
_kdRecvFrame:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov.l	r0,@(4,r14)
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.L_kdRecvFrame_1a8,r1
    jsr	@r1
    nop
    mov.l	r0,@r14
    cmp/eq	#-2,r0
    bf	.L_kdRecvFrame_4e
    mov.l	.L_kdRecvFrame_1ac,r1
    mov.l	@r1,r2
    mov.w	.L_kdRecvFrame_1a0,r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    stc	sr,r1
    mov.w	.L_kdRecvFrame_1a2,r2
    and	r2,r1
    mov.l	@(4,r14),r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    bra	.L_kdRecvFrame_186
    nop
.L_kdRecvFrame_4e:
    mov.l	@r14,r0
    cmp/pz	r0
    bt	.L_kdRecvFrame_58
    bra	.L_kdRecvFrame_160
    nop
.L_kdRecvFrame_58:
    mov.l	.L_kdRecvFrame_1b0,r1
    jsr	@r1
    nop
    mov.l	.L_kdRecvFrame_1b4,r2
    mov.l	.L_kdRecvFrame_1b8,r1
    mov.l	@r1,r1
    mov	r1,r0
    add	r1,r0
    mov	r2,r6
    add	#48,r6
    mov.l	.L_kdRecvFrame_1bc,r1
    mov.l	@r1,r3
    mov.w	.L_kdRecvFrame_1a4,r7
    and	r7,r3
    add	#52,r2
    mov.w	@(r0,r2),r2
    extu.w	r2,r2
    add	#-48,r1
    mov.l	@r1,r1
    and	r7,r1
    mul.l	r1,r2
    sts	macl,r1
    add	r1,r3
    mov.w	r3,@(r0,r6)
    mov.l	.L_kdRecvFrame_1c0,r1
    jsr	@r1
    nop
    mov.l	.L_kdRecvFrame_1c4,r1
    jsr	@r1
    nop
    mov.l	.L_kdRecvFrame_1c8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kdRecvFrame_ec
    mov.l	.L_kdRecvFrame_1cc,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.L_kdRecvFrame_ae
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kdRecvFrame_b8
.L_kdRecvFrame_ae:
    mov.l	.L_kdRecvFrame_1d0,r8
    mov.l	.L_kdRecvFrame_1d4,r1
    jsr	@r1
    nop
    mov.l	r0,@r8
.L_kdRecvFrame_b8:
    mov.l	.L_kdRecvFrame_1ac,r1
    mov.l	@r1,r1
    mov.w	.L_kdRecvFrame_1a6,r0
    mov.l	@(r0,r1),r7
    tst	r7,r7
    bt	.L_kdRecvFrame_ec
    mov.l	.L_kdRecvFrame_1d0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.L_kdRecvFrame_ec
    mov.l	.L_kdRecvFrame_1d8,r3
    mov.l	.L_kdRecvFrame_1dc,r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	r7,@r2
    mov.l	.L_kdRecvFrame_1e0,r1
    mov.l	@r1,r0
    or	#8,r0
    mov.l	r0,@r1
    mov.l	.L_kdRecvFrame_1e4,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.L_kdRecvFrame_1e8,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
.L_kdRecvFrame_ec:
    mov.l	.L_kdRecvFrame_1ec,r11
    mov	#0,r13
.L_kdRecvFrame_f0:
    mov.l	@(8,r11),r1
    tst	r1,r1
    bt	.L_kdRecvFrame_12c
    mov.l	@(4,r11),r5
    mov.l	@r11,r4
    mov.l	.L_kdRecvFrame_1f0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kdRecvFrame_12c
    mov.l	@(8,r11),r10
    mov	#0,r1
    mov.l	r1,@(8,r11)
    mov.l	@r11,r8
    mov.l	@(4,r11),r9
    mov	r8,r4
    mov.l	.L_kdRecvFrame_1f4,r1
    jsr	@r1
    nop
    mov	r0,r12
    mov.l	@r11,r4
    mov.l	.L_kdRecvFrame_1f8,r1
    jsr	@r1
    nop
    mov	r8,r4
    mov	r9,r5
    mov	r12,r6
    mov	r0,r7
    jsr	@r10
    nop
.L_kdRecvFrame_12c:
    add	#1,r13
    add	#12,r11
    mov	#47,r1
    cmp/gt	r1,r13
    bf	.L_kdRecvFrame_f0
    mov.l	.L_kdRecvFrame_1ac,r1
    mov.l	@r1,r2
    mov.w	.L_kdRecvFrame_1a0,r0
    mov	#0,r1
    mov.l	r1,@(r0,r2)
    mov.l	.L_kdRecvFrame_1b8,r1
    mov.l	@r1,r0
    xor	#1,r0
    mov.l	r0,@r1
    mov.l	.L_kdRecvFrame_1b4,r2
    mov.l	@(4,r2),r1
    add	#1,r1
    mov.l	r1,@(4,r2)
    bra	.L_kdRecvFrame_176
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L_kdRecvFrame_160:
    mov.l	.L_kdRecvFrame_1fc,r1
    mov.l	@r1,r2
    tst	r2,r2
    bt	.L_kdRecvFrame_176
    mov.l	.L_kdRecvFrame_1b4,r1
    mov.l	@(8,r1),r6
    mov	#2,r4
    mov	#-8,r5
    mov.l	@r14,r7
    jsr	@r2
    nop
.L_kdRecvFrame_176:
    stc	sr,r1
    mov.w	.L_kdRecvFrame_1a2,r2
    and	r2,r1
    mov.l	@(4,r14),r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
.L_kdRecvFrame_186:
    mov.l	@r14,r0
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_kdRecvFrame_1a0:
    .short	0x10e8
.L_kdRecvFrame_1a2:
    .short	0xff0f
.L_kdRecvFrame_1a4:
    .short	0x03ff
.L_kdRecvFrame_1a6:
    .short	0x0fbc
.L_kdRecvFrame_1a8:
    .long	FUN_0c1ebca0
.L_kdRecvFrame_1ac:
    .long	_DAT_0c2fa104
.L_kdRecvFrame_1b0:
    .long	FUN_0c1ebd60
.L_kdRecvFrame_1b4:
    .long	_DAT_0c2f99d8
.L_kdRecvFrame_1b8:
    .long	_DAT_0c2f9a10
.L_kdRecvFrame_1bc:
    .long	0xa05f810c
.L_kdRecvFrame_1c0:
    .long	FUN_8c1f1f60
.L_kdRecvFrame_1c4:
    .long	FUN_0c1ebd20
.L_kdRecvFrame_1c8:
    .long	FUN_8c1f4f40
.L_kdRecvFrame_1cc:
    .long	_DAT_0c2f9abc
.L_kdRecvFrame_1d0:
    .long	_DAT_0c2f9aa4
.L_kdRecvFrame_1d4:
    .long	FUN_8c1f24c0
.L_kdRecvFrame_1d8:
    .long	_DAT_0c2f9aa4+20
.L_kdRecvFrame_1dc:
    .long	0xa05f8040
.L_kdRecvFrame_1e0:
    .long	0xa05f80e8
.L_kdRecvFrame_1e4:
    .long	_DAT_0c2f9aa4+8
.L_kdRecvFrame_1e8:
    .long	_DAT_0c2f9534
.L_kdRecvFrame_1ec:
    .long	_DAT_0c2f9538
.L_kdRecvFrame_1f0:
    .long	_kdGetStatus
.L_kdRecvFrame_1f4:
    .long	_kdGetDevice
.L_kdRecvFrame_1f8:
    .long	_kdGetDeviceInfo
.L_kdRecvFrame_1fc:
    .long	_DAT_0c2f9aa4+4
    .size _kdRecvFrame,.-_kdRecvFrame

    .section .text._kdGetStatus,"ax",@progbits
    .align 5
    .global _kdGetStatus
    .type _kdGetStatus,@function
_kdGetStatus:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.L_kdGetStatus_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.L_kdGetStatus_18:
    .long	FUN_0c1ec020
    .balign 32
    .size _kdGetStatus,.-_kdGetStatus

    .section .text._kdSetGetMediaInfo,"ax",@progbits
    .align 5
    .global _kdSetGetMediaInfo
    .type _kdSetGetMediaInfo,@function
_kdSetGetMediaInfo:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.L_kdSetGetMediaInfo_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.L_kdSetGetMediaInfo_38,r1
    mov.l	@r1,r1
    mov.w	.L_kdSetGetMediaInfo_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.L_kdSetGetMediaInfo_22
    mov.l	.L_kdSetGetMediaInfo_3c,r1
    jsr	@r1
    nop
.L_kdSetGetMediaInfo_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.L_kdSetGetMediaInfo_30:
    .short	0x10e8
    nop
.L_kdSetGetMediaInfo_34:
    .long	FUN_0c1ed9a0
.L_kdSetGetMediaInfo_38:
    .long	_DAT_0c2fa104
.L_kdSetGetMediaInfo_3c:
    .long	_kdRecvFrame
    .size _kdSetGetMediaInfo,.-_kdSetGetMediaInfo

    .section .text._kdSetBlockWrite,"ax",@progbits
    .align 5
    .global _kdSetBlockWrite
    .type _kdSetBlockWrite,@function
_kdSetBlockWrite:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    mov.l	@(16,r14),r2
    mov.l	@(20,r14),r3
    add	#-12,r15
    mov.l	r1,@r15
    mov.l	r2,@(4,r15)
    mov.l	r3,@(8,r15)
    mov.l	.L_kdSetBlockWrite_44,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.L_kdSetBlockWrite_48,r1
    mov.l	@r1,r1
    mov.w	.L_kdSetBlockWrite_40,r0
    add	#12,r15
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.L_kdSetBlockWrite_32
    mov.l	.L_kdSetBlockWrite_4c,r1
    jsr	@r1
    nop
.L_kdSetBlockWrite_32:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.L_kdSetBlockWrite_40:
    .short	0x10e8
    nop
.L_kdSetBlockWrite_44:
    .long	FUN_0c1edb20
.L_kdSetBlockWrite_48:
    .long	_DAT_0c2fa104
.L_kdSetBlockWrite_4c:
    .long	_kdRecvFrame
    .balign 32
    .size _kdSetBlockWrite,.-_kdSetBlockWrite

    .section .text._kdIsChanged,"ax",@progbits
    .align 5
    .global _kdIsChanged
    .type _kdIsChanged,@function
_kdIsChanged:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.L_kdIsChanged_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.L_kdIsChanged_18:
    .long	FUN_0c1ec060
    .balign 32
    .size _kdIsChanged,.-_kdIsChanged

#endif
