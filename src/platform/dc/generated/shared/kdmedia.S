#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.kdSetGetLastError,"ax",@progbits
    .align 5
    .global _kdSetGetLastError
    .type _kdSetGetLastError,@function
_kdSetGetLastError:
    mov.l   r8,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   @(12,r14),r1
    add     #-4,r15
    mov.l   r1,@r15
    mov.l   .LqueueLastError,r1
    jsr     @r1
    nop
    mov     r0,r8
    mov.l   .Ldriver,r1
    mov.l   @r1,r1
    mov.w   .LpollDriver,r0
    add     #4,r15
    mov.l   @(r0,r1),r1
    tst     r1,r1
    bt      .LerrorDone
    mov.l   .Lreceive,r1
    jsr     @r1
    nop
.LerrorDone:
    mov     r8,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r8
    rts
    nop
.LpollDriver:
    .short  0x10e8
    nop
.LqueueLastError:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .long   FUN_0c1edbe0
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .long   FUN_8c1f67a0
#elif defined(SHENMUE_TARGET_S2_DC_EU)
    .long   FUN_8c1f79a0
#else
    .long   FUN_8c1f6420
#endif
.Ldriver:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .long   _DAT_0c2fa104
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .long   _DAT_8c30e3c4
#elif defined(SHENMUE_TARGET_S2_DC_EU)
    .long   _DAT_8c3125b4
#else
    .long   _DAT_8c30cf84
#endif
.Lreceive:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .long   _kdRecvFrame
#else
    .long   FUN_8c1f25a0
#endif
    .balign 32
    .size _kdSetGetLastError,.-_kdSetGetLastError

    .section .text.kdDevGetStorageInfo,"ax",@progbits
    .align 5
    .global _kdDevGetStorageInfo
    .type _kdDevGetStorageInfo,@function
_kdDevGetStorageInfo:
    mov.l   r8,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r8
    mov.l   .LgetFunctionData,r1
    mov     r5,r4
    mov     #2,r5
    jsr     @r1
    nop
    mov     r0,r7
    tst     r7,r7
    bt      .LnoStorage
    mov     r7,r2
    mov.b   @r2+,r1
    extu.b  r1,r1
    add     #1,r1
    mov.w   r1,@r8
    mov     r8,r3
    add     #2,r3
    mov.b   @r2,r1
    extu.b  r1,r1
    add     #1,r1
    mov     #32,r2
    mul.l   r2,r1
    sts     macl,r1
    mov.w   r1,@r3
    add     #2,r3
    mov     r7,r2
    add     #2,r2
    mov.b   @r2,r1
    extu.b  r1,r1
    shlr2   r1
    shlr2   r1
    mov.w   r1,@r3
    add     #2,r3
    mov.b   @r2,r0
    and     #15,r0
    extu.b  r0,r1
    mov.w   r1,@r3
    add     #2,r3
    mov     r7,r1
    add     #3,r1
    mov.b   @r1,r1
    extu.b  r1,r1
    mov     #-7,r2
    shld    r2,r1
    mov     #1,r2
    and     r2,r1
    mov.w   r1,@r3
    mov     #0,r0
    bra     .LstorageDone
    nop
    .balign 32
.LnoStorage:
    mov     #-1,r0
.LstorageDone:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r8
    rts
    nop
    nop
.LgetFunctionData:
    .long   FUN_8c1f2d00
    .balign 32
    .size _kdDevGetStorageInfo,.-_kdDevGetStorageInfo

    .section .text._mpdrv_exit,"ax",@progbits
    .align 5
    .global _mpdrv_exit
    .type _mpdrv_exit,@function
_mpdrv_exit:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LmpExitd8,r1
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	.LmpExitdc,r1
    mov.l	@r1,r1
    mov.w	.LmpExitd0,r0
    mov.l	@(r0,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LmpExit52
    mov.l	.LmpExitd8,r13
    mov.l	.LmpExite0,r12
    mov.l	.LmpExite4,r11
    mov.l	.LmpExitdc,r9
    mov.w	.LmpExitd2,r8
.LmpExit34:
    jsr	@r13
    nop
    mov	r10,r4
    mov	r0,r5
    jsr	@r12
    nop
    cmp/gt	r11,r0
    bt	.LmpExit52
    mov.l	@r9,r1
    add	r8,r1
    mov.l	@(56,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LmpExit34
.LmpExit52:
    mov.l	.LmpExitdc,r9
    mov.l	@r9,r3
    mov.w	.LmpExitd2,r8
    add	r8,r3
    mov.l	@(56,r3),r1
    mov	#0,r2
    mov.l	r2,@(24,r1)
    mov.l	@(56,r3),r1
    mov.l	r2,@(20,r1)
    mov.l	@(56,r3),r1
    mov.l	r2,@(16,r1)
    mov.l	@(56,r3),r1
    add	#124,r1
    mov.l	.LmpExite8,r2
    mov.l	r2,@(16,r1)
    mov.l	@(56,r3),r1
    add	#124,r1
    mov.l	.LmpExitec,r2
    mov.l	r2,@(4,r1)
    mov.l	@(56,r3),r2
    mov.l	.LmpExitf0,r1
    mov.l	r1,@(4,r2)
    mov.l	.LmpExitd8,r1
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	@r9,r1
    add	r8,r1
    mov.l	@(56,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LmpExitb8
    mov.l	.LmpExitd8,r13
    mov.l	.LmpExite0,r12
    mov.w	.LmpExitd4,r11
.LmpExit9a:
    jsr	@r13
    nop
    mov	r10,r4
    mov	r0,r5
    jsr	@r12
    nop
    cmp/gt	r11,r0
    bt	.LmpExitb8
    mov.l	@r9,r1
    add	r8,r1
    mov.l	@(56,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LmpExit9a
.LmpExitb8:
    mov	#0,r0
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
.LmpExitd0:
    .short	0x10f4
.LmpExitd2:
    .short	0x10bc
.LmpExitd4:
    .short	0x4268
    nop
.LmpExitd8:
    .long	_syTmrGetCount
.LmpExitdc:
    .long	_mpdrvState
.LmpExite0:
    .long	_syTmrDiffCount
.LmpExite4:
    .long	0x000186a0
.LmpExite8:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .long   0x6155404f
#else
    .long   0x615540ff
#endif
.LmpExitec:
    .long	0xc3500000
.LmpExitf0:
    .long	0x0cff0000
    .balign 32
    .size _mpdrv_exit,.-_mpdrv_exit

#endif
