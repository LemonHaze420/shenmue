#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define enableVSync FUN_0c20c440
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define enableVSync FUN_8c2165a0
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define enableVSync FUN_8c216220
#else
#define enableVSync FUN_8c2177a0
#endif

    .section .text.kmiInitCallback,"ax",@progbits
    .align 5
    .global _kmiInitCallback
    .type _kmiInitCallback,@function
_kmiInitCallback:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .LpalSlot,r7
    mov     #0,r3
    mov.l   r3,@(52,r7)
    mov.l   .Lpipeline,r2
    mov.l   .Ldefault0,r1
    mov.l   r1,@(56,r2)
    mov.l   r3,@(60,r2)
    mov.l   .LsyncSlots,r1
    .irp slot,1,2,3,4,5,6,7,8
    mov.l   .Ldefault\slot,r2
    mov.l   r2,@(8*\slot-8,r1)
    mov.l   r3,@(8*\slot-4,r1)
    .endr
    mov.l   .Ldefault9,r1
    mov.l   r1,@(0,r7)
    mov.l   r3,@(4,r7)
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LpalSlot:
    .long   _kmiDeviceExtension+0x27c
.Lpipeline:
    .long   _kmiDeviceExtension+0x1fc
.Ldefault0:
    .long   .LdefaultCallback0
.LsyncSlots:
    .long   _kmiDeviceExtension+0x23c
    .irp slot,1,2,3,4,5,6,7,8,9
.Ldefault\slot:
    .long   .LdefaultCallback\slot
    .endr
    .balign 32
    .size _kmiInitCallback,.-_kmiInitCallback

    .section .text.kmiResetCallback,"ax",@progbits
    .align 5
    .type .LresetCallback,@function
.LresetCallback:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     #8,r1
    cmp/hi  r1,r5
    bf      .Ldispatch
    bra     .Lreturn
    nop
.Ldispatch:
    mova    .Lcases,r0
    add     r5,r5
    mov.w   @(r0,r5),r1
    braf    r1
    nop
.Lcases:
    .irp slot,0,1,2,3,4,5,6,7,8
    .short  .Lcase\slot-.Lcases
    .endr
    .irp slot,0,1,2,3,4,5,6,7,8
    .balign 32
.Lcase\slot:
    mov.w   .Loffset\slot,r0
    mov.l   .Lhandler\slot,r1
    .if \slot < 8
    bra     .Lstore
    nop
    .endif
    .endr
.Lstore:
    mov.l   r1,@(r0,r4)
.Lreturn:
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .irp slot,0,1,2,3,4,5,6,7,8
.Loffset\slot:
    .short  0x234 + 8 * \slot
    .endr
    .irp slot,0,1,2,3,4,5,6,7,8
.Lhandler\slot:
    .long   .LdefaultCallback\slot
    .endr
    .balign 32
    .size .LresetCallback,.-.LresetCallback

    .section .text.kmiRegisterCallback,"ax",@progbits
    .align 5
    .global _kmiRegisterCallback
    .type _kmiRegisterCallback,@function
_kmiRegisterCallback:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r9
    mov     r5,r8
    stc     sr,r0
    and     #240,r0
    mov     r0,r10
    shlr2   r10
    shlr2   r10
    stc     sr,r0
    or      #240,r0
    ldc     r0,sr
    tst     r6,r6
    bt      .LclearCallback
    mov     r8,r0
    shll2   r0
    add     r0,r0
    mov.w   .LpipelineOffset,r1
    add     r9,r1
    mov     r1,r2
    add     #56,r2
    mov.l   r6,@(r0,r2)
    add     #60,r1
    mov.l   r7,@(r0,r1)
    bra     .LcheckFatal
    nop
.LclearCallback:
    mov.l   .Lreset,r1
    mov     r9,r4
    mov     r8,r5
    jsr     @r1
    nop
.LcheckFatal:
    mov     r8,r0
    cmp/eq  #8,r0
    bf      .Lrestore
    mov.l   .Lreset,r1
    mov     r9,r4
    mov     r8,r5
    jsr     @r1
    nop
.Lrestore:
    stc     sr,r1
    mov.w   .Limask,r2
    and     r2,r1
    mov     r10,r2
    shll2   r2
    shll2   r2
    or      r2,r1
    ldc     r1,sr
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LpipelineOffset:
    .short  0x1fc
.Limask:
    .short  0xff0f
    .align 2
.Lreset:
    .long   .LresetCallback
    .size _kmiRegisterCallback,.-_kmiRegisterCallback

    .macro bind_callback name,slot
    .section .text.\name,"ax",@progbits
    .align 5
    .global _\name
    .type _\name,@function
_\name:
    .if \slot == 1 || \slot == 2
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    .endif
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    .if \slot == 1 || \slot == 2
    mov     r4,r8
    mov     r5,r9
    .if \slot == 1
    mov.l   .Lenable\@,r1
    mov     #1,r4
    .else
    tst     r8,r8
    mov     #-1,r4
    negc    r4,r4
    mov.l   .Lenable\@,r1
    .endif
    jsr     @r1
    nop
    .else
    mov     r4,r6
    .if \slot < 8
    mov     r5,r7
    .endif
    .endif
    mov.l   .Ldevice\@,r1
    mov.l   @r1,r4
    mov.l   .Lregister\@,r1
    mov     #\slot,r5
    .if \slot == 1 || \slot == 2
    mov     r8,r6
    mov     r9,r7
    .elseif \slot >= 8
    mov     #0,r7
    .endif
    jsr     @r1
    nop
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    .if \slot == 1 || \slot == 2
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    .endif
    rts
    nop
    .align 2
.Lenable\@:
    .if \slot == 1
    .long   enableVSync
    .elseif \slot == 2
    .long   FUN_8c2165c0
    .endif
.Ldevice\@:
    .long   _kmiHardwareResource
.Lregister\@:
    .long   _kmiRegisterCallback
    .balign 32
    .size _\name,.-_\name
    .endm

    bind_callback kmSetEORCallback,0
    bind_callback kmSetVSyncCallback,1
    bind_callback kmSetHSyncCallback,2
    bind_callback kmSetTexOverflowCallback,3
    bind_callback kmSetStripOverRunCallback,4
    bind_callback kmSetEndOfVertexCallback,5
    bind_callback kmSetEndOfYUVCallback,6
    bind_callback kmSetWaitVsyncCallback,7
    bind_callback kmfSetFatalErrorCallback,8
    bind_callback kmSetPALEXTCallback,9

    .section .text.kmiDefaultCallbacks,"ax",@progbits
    .align 5
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .set .LdefaultCallback0,FUN_0c203c20
    .set .LdefaultCallback1,FUN_0c203c40
    .set .LdefaultCallback2,FUN_0c203c60
    .set .LdefaultCallback3,FUN_0c203c80
    .set .LdefaultCallback4,FUN_0c203ca0
    .set .LdefaultCallback5,FUN_0c203cc0
    .set .LdefaultCallback6,FUN_0c203ce0
    .set .LdefaultCallback7,FUN_0c203d00
#else
    .irp slot,0,1,2,3,4,5,6,7
.LdefaultCallback\slot:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .balign 32
    .endr
#endif

/* The default fatal callback marks the frame border with the error colour. */
.LdefaultCallback8:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     #3,r1
    add     #-1,r4
    cmp/hi  r1,r4
    bt      .Lborder
    mova    .Lcolours,r0
    mov.b   @(r0,r4),r1
    braf    r1
    nop
.LcolourBase:
    .align 2
.Lcolours:
    .byte   .Lblue-.LcolourBase,.Lred-.LcolourBase
    .byte   .Lgreen-.LcolourBase,.Lmagenta-.LcolourBase
.Lblue:
    mov.l   .LblueColour,r3
    bra     .Lborder
    nop
    .balign 32
.Lred:
    mov.l   .LredColour,r3
    bra     .Lborder
    nop
    .balign 32
.Lgreen:
    mov.l   .LgreenColour,r3
    bra     .Lborder
    nop
    .balign 32
.Lmagenta:
    mov.l   .LmagentaColour,r3
.Lborder:
    mov.l   .LborderColour,r1
    mov.l   @r1,r1
    mov.l   .LsetBorder,r2
    mov     r3,r4
    or      r1,r4
    jsr     @r2
    nop
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LblueColour:
    .long   0xff0000ff
.LredColour:
    .long   0xffff0000
.LgreenColour:
    .long   0xff00ff00
.LmagentaColour:
    .long   0xffff00ff
.LborderColour:
    .long   _kmiBorderColor
.LsetBorder:
    .long   _kmSetBorderColor
    .balign 32
.LdefaultCallback9:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     #1,r1
    mov.l   r1,@(4,r4)
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .balign 32,0

    .section .text.kmSetWaitVsyncCount,"ax",@progbits
    .align 5
    .global _kmSetWaitVsyncCount
    .type _kmSetWaitVsyncCount,@function
_kmSetWaitVsyncCount:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .LframeState,r1
    add     #-1,r4
    mov.l   r4,@(44,r1)
    mov     #0,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LframeState:
    .long   _kmiDeviceExtension+0x1bc
    .balign 32
    .size _kmSetWaitVsyncCount,.-_kmSetWaitVsyncCount

#endif
