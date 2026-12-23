#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_WAIT_VBLANK _kmiWaitVlank
#else
#define KM_WAIT_VBLANK FUN_8c20e000
#endif

    .section .text.kmBlankScreen,"ax",@progbits
    .align 5
    .global _kmBlankScreen
    .type _kmBlankScreen,@function
_kmBlankScreen:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r0
    cmp/eq  #1,r0
    bf      .Lunblank
    .macro setBlank bit
    mov.l   .Ldisplay,r9
    mov.l   @(16,r9),r5
    mov     #-2,r1
    and     r1,r5
    mov.l   .Lwrite,r8
    mov     #68,r4
    jsr     @r8
    nop
    mov.l   .Ltiming,r1
    .if \bit
    mov.l   @(12,r1),r0
    or      #8,r0
    mov.w   .LvideoControl,r4
    mov     r0,r5
    .else
    mov.l   @(12,r1),r5
    mov.w   .LvideoControl,r4
    .endif
    jsr     @r8
    nop
    mov.l   @(16,r9),r5
    mov     #68,r4
    jsr     @r8
    nop
    .endm
    setBlank 1
    bra     .LblankDone
    nop
    .align 5
.Lunblank:
    setBlank 0
.LblankDone:
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LvideoControl:      .short 0xe8
.Ldisplay:           .long _kmiDeviceExtension+0x2bc
.Lwrite:             .long _kmiWriteRegister
.Ltiming:            .long _kmiDeviceExtension+0x2fc
    .size _kmBlankScreen,.-_kmBlankScreen

    .section .text.kmChangeDisplayFilterMode,"ax",@progbits
    .align 5
    .global _kmChangeDisplayFilterMode
    .type _kmChangeDisplayFilterMode,@function
_kmChangeDisplayFilterMode:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    add     #-24,r15
    mov     r15,r14
    mov     r4,r9
    mov     r5,r8
    mov     #16,r1
    mov.l   r1,@r14
    mov.l   r1,@(4,r14)
    mov.l   r1,@(8,r14)
    mov.l   r1,@(12,r14)
    mov     #24,r1
    mov.l   r1,@(16,r14)
    mov     #32,r1
    mov.l   r1,@(20,r14)
    mov.l   .Ldiscard,r1
    jsr     @r1
    nop
    tst     r8,r8
    mov     #-1,r1
    negc    r1,r11
    tst     r9,r9
    negc    r1,r12
    mov.l   .LfilterDevice,r1
    mov.l   r12,@(44,r1)
    mov.l   r11,@(48,r1)
    mov.l   @(36,r1),r0
    cmp/eq  #1,r0
    bf      .LdecodeMode
    mov.w   .Lwidth640,r10
    mov.w   .Lheight480,r8
    mov     #0,r13
    bra     .LapplyFilter
    nop
.LdecodeMode:
    mov.l   .LfilterDevice,r1
    mov.l   @(36,r1),r0
    and     #1,r0
    tst     r0,r0
    mov     #0,r13
    bf      .Lwidth
    mov.l   @(36,r1),r0
    tst     #44,r0
    mov     #-1,r1
    negc    r1,r13
.Lwidth:
    mov.l   .LfilterDevice,r1
    mov.l   @(36,r1),r0
    and     #16,r0
    tst     r0,r0
    mov.w   .Lwidth320,r10
    bt      .Lheight
    mov.w   .Lwidth640,r10
.Lheight:
    mov.l   .LfilterDevice,r1
    mov.l   @(36,r1),r0
    and     #32,r0
    tst     r0,r0
    mov.w   .Lheight240,r8
    bt      .LapplyFilter
    mov.w   .Lheight480,r8
.LapplyFilter:
    mov.l   .Lvblank,r1
    jsr     @r1
    nop
    add     #-8,r15
    mov.l   .LfilterDevice,r9
    mov.l   @(40,r9),r6
    mov.l   r12,@r15
    mov.l   r11,@(4,r15)
    mov.l   .LinitDisplay,r1
    mov     r10,r4
    mov     r8,r5
    mov     r13,r7
    jsr     @r1
    nop
    mov.l   .Lrefresh,r1
    jsr     @r1
    nop
    mov.w   .LfilterOffset,r1
    mov     r9,r10
    add     r1,r10
    mov.l   @(16,r10),r5
    mov     #-2,r1
    and     r1,r5
    mov.l   .LfilterWrite,r8
    mov     #68,r4
    jsr     @r8
    nop
    mov.w   .LcontrolOffset,r0
    mov.l   @(r0,r9),r5
    mov.w   .LcontrolRegister,r4
    jsr     @r8
    nop
    mov.l   @(16,r10),r5
    mov     #68,r4
    jsr     @r8
    nop
    mov.l   .Lreset,r1
    jsr     @r1
    nop
    mov     r9,r1
    add     #64,r1
    mov.l   @(48,r1),r4
    mov     #-7,r2
    mov.l   @(52,r1),r5
    shld    r2,r5
    mov.l   @(56,r1),r6
    shld    r2,r6
    mov.l   @(60,r1),r7
    shld    r2,r7
    mov.l   @(44,r1),r1
    mov.l   r1,@r15
    mov     #0,r1
    mov.l   r1,@(4,r15)
    mov.l   .LsetTa,r1
    shld    r2,r4
    jsr     @r1
    nop
    mov.w   .LcallbackOffset,r1
    add     r1,r9
    mov     #1,r1
    mov.l   r1,@(48,r9)
    mov.l   .Lvblank,r1
    jsr     @r1
    nop
    mov     #0,r0
    add     #24,r14
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.Lwidth640:          .short 640
.Lheight480:         .short 480
.Lwidth320:          .short 320
.Lheight240:         .short 240
.LfilterOffset:      .short 0x2bc
.LcontrolOffset:     .short 0x308
.LcontrolRegister:   .short 0xe8
.LcallbackOffset:    .short 0x27c
    .align 2
.Ldiscard:           .long _kmiDiscardRenderPipeline
.LfilterDevice:      .long _kmiDeviceExtension
.Lvblank:            .long KM_WAIT_VBLANK
.LinitDisplay:       .long FUN_8c215780
.Lrefresh:           .long FUN_8c20df60
.LfilterWrite:       .long _kmiWriteRegister
.Lreset:             .long FUN_8c215140
.LsetTa:             .long FUN_8c219f40
    .balign 32
    .size _kmChangeDisplayFilterMode,.-_kmChangeDisplayFilterMode

    .section .text.kmSetAutoSortMode,"ax",@progbits
    .align 5
    .global _kmSetAutoSortMode
    .type _kmSetAutoSortMode,@function
_kmSetAutoSortMode:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     r4,r0
    mov.l   .LsortState,r2
    mov.l   @(12,r2),r1
    cmp/eq  r0,r1
    bf      .LsortDone
    mov     #3,r1
    mov.l   r1,@(8,r2)
    cmp/eq  #1,r0
    bf      .LenableSort
    mov     #0,r1
    bra     .Lsort
    nop
.LenableSort:
    mov.l   .LsortState,r2
    mov     #1,r1
.Lsort:
    mov.l   r1,@(12,r2)
.LsortDone:
    mov     r3,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LsortState:         .long _kmiDeviceExtension+0x1bc
    .balign 32
    .size _kmSetAutoSortMode,.-_kmSetAutoSortMode

    .section .text.kmSetGlobalClipping,"ax",@progbits
    .align 5
    .global _kmSetGlobalClipping
    .type _kmSetGlobalClipping,@function
_kmSetGlobalClipping:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .LglobalClip,r2
    mov     #1,r1
    mov.l   r1,@(16,r2)
    mov.l   r4,@(20,r2)
    mov.l   r5,@(24,r2)
    mov     #0,r0
    mov     #3,r1
    mov.l   r1,@(8,r2)
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LglobalClip:        .long _kmiDeviceExtension+0x1bc
    .size _kmSetGlobalClipping,.-_kmSetGlobalClipping

    .section .text.kmSetPixelClipping,"ax",@progbits
    .align 5
    .global _kmSetPixelClipping
    .type _kmSetPixelClipping,@function
_kmSetPixelClipping:
    mov.l   r14,@-r15
    mov     r15,r14
    cmp/gt  r6,r4
    bt      .Linvalid
    cmp/gt  r7,r5
    bf      .Lright
.Linvalid:
    mov.l   .LinvalidCode,r0
    bra     .Lreturn
    nop
.Lright:
    mov.w   .LmaxPixel,r1
    cmp/gt  r1,r6
    bf      .Lbottom
    mov     r1,r6
.Lbottom:
    mov.w   .LmaxPixel,r1
    cmp/gt  r1,r7
    bf      .LpixelMode
    mov     r1,r7
.LpixelMode:
    mov.l   .LpixelDevice,r1
    mov.l   @(40,r1),r0
    cmp/eq  #4,r0
    bf      .Lpack
    add     #1,r4
    mov     #-2,r1
    and     r1,r4
    add     #1,r5
    and     r1,r5
    and     r1,r6
    and     r1,r7
.Lpack:
    mov.w   .LmaxPixel,r2
    and     r2,r4
    mov     r6,r1
    and     r2,r1
    shll16  r1
    or      r1,r4
    mov.l   .LxClip,r1
    mov.l   r4,@(60,r1)
    mov     r5,r4
    and     r2,r4
    mov     r7,r1
    and     r2,r1
    shll16  r1
    or      r1,r4
    mov.l   .LyClip,r1
    mov.l   r4,@(0,r1)
    mov     #0,r0
.Lreturn:
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LmaxPixel:          .short 0x7ff
.LinvalidCode:       .long 0xdddd
    .align 2
.LpixelDevice:       .long _kmiDeviceExtension
.LxClip:             .long _kmiDeviceExtension+0x27c
.LyClip:             .long _kmiDeviceExtension+0x2bc
    .balign 32
    .size _kmSetPixelClipping,.-_kmSetPixelClipping

    .section .text.kmSetUserClipLevelAdjust,"ax",@progbits
    .align 5
    .global _kmSetUserClipLevelAdjust
    .type _kmSetUserClipLevelAdjust,@function
_kmSetUserClipLevelAdjust:
    .irp reg,r8,r9,r10,r11,r12,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r11
    mov     r5,r12
    mov.l   .LclipDevice,r7
    mov.l   @(60,r7),r0
    cmp/eq  #1,r0
    bf      .LnewLevel

    /* Undo the previous scanline offset before applying a new clip level. */
    mov     r7,r1
    add     #64,r1
    mov.l   @(0,r1),r2
    shll2   r2
    add     r2,r2
    mov.w   .Lstride,r0
    mov.l   @(r0,r7),r1
    mul.l   r1,r2
    sts     macl,r3
    mov.w   .LpipelineOffset,r1
    mov     r7,r2
    add     r1,r2
    mov.l   @(32,r2),r1
    sub     r3,r1
    mov.l   r1,@(32,r2)
    mov.l   @(36,r2),r1
    sub     r3,r1
    mov.l   r1,@(36,r2)
.LnewLevel:
    tst     r11,r11
    bt      .Lzero
    mov     r11,r0
    cmp/eq  #1,r0
    bt      .Ladjust
    bra     .LsetLevel
    nop
    .align 5
.Lzero:
    mov.l   .LclipValues,r2
    mov     #0,r1
    mov.l   r1,@(0,r2)
    bra     .LsetLevel
    nop
    .align 5
.Ladjust:
    mov.l   .LclipDevice,r1
    mov.l   @(36,r1),r0
    and     #1,r0
    cmp/eq  #1,r0
    bt      .Lfull
    mov.l   @(36,r1),r0
    and     #32,r0
    tst     r0,r0
    bt      .Lhalf
.Lfull:
    mov.l   .LclipValues,r2
    mov     #16,r1
    bra     .Loffset
    nop
.Lhalf:
    mov.l   .LclipValues,r2
    mov     #8,r1
.Loffset:
    mov.l   r1,@(0,r2)
    mov.l   .LclipDevice,r2
    mov     r2,r1
    add     #64,r1
    mov.l   @(0,r1),r3
    shll2   r3
    add     r3,r3
    mov.w   .Lstride,r0
    mov.l   @(r0,r2),r1
    mul.l   r1,r3
    sts     macl,r3
    mov.w   .LpipelineOffset,r1
    add     r1,r2
    mov.l   @(32,r2),r1
    add     r3,r1
    mov.l   r1,@(32,r2)
    mov.l   @(36,r2),r1
    add     r3,r1
    mov.l   r1,@(36,r2)
.LsetLevel:
    mov.l   .Lregisters,r1
    mov.l   @(8,r1),r2
    mov.l   .LlineMask,r1
    mov     r2,r6
    and     r1,r6
    mov.l   .LclipValues,r7
    mov.l   @(8,r7),r3
    mov.l   @(0,r7),r2
    mov.l   @(24,r7),r1
    cmp/ge  r1,r2
    bt      .LuseLevel
    mov.l   @(24,r7),r1
    bra     .Lsubtract
    nop
.LuseLevel:
    mov.l   .LclipValues,r1
    mov.l   @(0,r1),r1
.Lsubtract:
    sub     r1,r3
    mov.l   .LclipValues,r7
    mov.l   @(24,r7),r1
    mov     r3,r2
    add     r1,r2
    mov.l   @(8,r7),r1
    cmp/hi  r1,r2
    bf      .Lclamp
    mov.l   @(8,r7),r2
    mov.l   @(0,r7),r1
    mov     r2,r3
    sub     r1,r3
.Lclamp:
    mov.l   .LclipValues,r2
    mov.l   @(8,r2),r1
    cmp/hs  r3,r1
    bt      .LwriteLines
    mov.l   r3,@(8,r2)
.LwriteLines:
    mov.l   .LclipDevice,r10
    mov.l   .Lregisters,r9
    mov.w   .LlineLimit,r1
    and     r3,r1
    shll8   r1
    shll2   r1
    or      r6,r1
    mov.l   r1,@(8,r9)
    mov.l   .LclipWrite,r8
    mov     #68,r4
    mov     #0,r5
    jsr     @r8
    nop
    mov.l   @(8,r9),r5
    mov     #92,r4
    jsr     @r8
    nop
    mov.l   @(16,r9),r5
    mov     #68,r4
    jsr     @r8
    nop
    mov.l   r11,@(60,r10)
    tst     r12,r12
    bt      .LclipDone
    mov     r10,r1
    add     #64,r1
    mov.l   @(0,r1),r1
    mov.l   r1,@r12
.LclipDone:
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.Lstride:            .short 0x2c8
.LpipelineOffset:    .short 0x1fc
.LlineLimit:         .short 0x3ff
    .align 2
.LclipDevice:        .long _kmiDeviceExtension
.LclipValues:        .long _kmiDeviceExtension+64
.Lregisters:         .long _kmiDeviceExtension+0x2bc
.LlineMask:          .long 0xfff003ff
.LclipWrite:         .long _kmiWriteRegister
    .balign 32
    .size _kmSetUserClipLevelAdjust,.-_kmSetUserClipLevelAdjust

    .section .text.kmSetForwardClipping,"ax",@progbits
    .align 5
    .global _kmSetForwardClipping
    .type _kmSetForwardClipping,@function
_kmSetForwardClipping:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     #120,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .balign 32
    .size _kmSetForwardClipping,.-_kmSetForwardClipping

    .section .text.kmResetRenderer,"ax",@progbits
    .align 5
    .global _kmResetRenderer
    .type _kmResetRenderer,@function
_kmResetRenderer:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   .LresetPipeline,r1
    jsr     @r1
    nop
    mov.l   .LresetRenderer,r1
    jsr     @r1
    nop
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LresetPipeline:     .long _kmiDiscardRenderPipeline
.LresetRenderer:     .long FUN_8c215140
    .balign 32
    .size _kmResetRenderer,.-_kmResetRenderer

    .section .text.kmUseAnotherModifier,"ax",@progbits
    .align 5
    .global _kmUseAnotherModifier
    .type _kmUseAnotherModifier,@function
_kmUseAnotherModifier:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     #11,r0
    mov     #1,r1
    and     r4,r1
    tst     r1,r1
    bt      .LdisableModifier
    mov.l   .LmodifierState,r2
    mov     #1,r1
    mov.l   r1,@(28,r2)
    mov.l   r4,@(32,r2)
    mov     #0,r0
    bra     .LupdateModifier
    nop
.LdisableModifier:
    mov.l   .LmodifierState,r2
    mov     #0,r1
    mov.l   r1,@(28,r2)
.LupdateModifier:
    mov.l   .LmodifierState,r2
    mov     #3,r1
    mov.l   r1,@(8,r2)
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LmodifierState:     .long _kmiDeviceExtension+0x1bc
    .balign 32
    .size _kmUseAnotherModifier,.-_kmUseAnotherModifier

#endif
