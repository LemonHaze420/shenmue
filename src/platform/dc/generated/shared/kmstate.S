#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    /* Run the registered VSync callback until the pipeline stage retires. */
    .macro waitForStage state,offset
.Lwait\@:
    mov.l   @(\offset,\state),r1
    tst     r1,r1
    bt      .Lready\@
    mov.l   @(52,r8),r4
    mov.l   @(48,r8),r1
    jsr     @r1
    nop
    mov.l   @(56,r9),r2
    mov     #10,r1
    cmp/hi  r1,r2
    bf      .Lwait\@
.Lready\@:
    .endm

    .macro resetQueue queue,invalid
    mov     #0,r3
    mov.l   r3,@(20,\queue)
    mov     #-1,\invalid
    mov.l   \invalid,@(24,\queue)
    mov.l   \invalid,@(28,\queue)
    mov.l   \invalid,@(32,\queue)
    mov.l   r3,@(36,\queue)
    mov.l   r3,@(40,\queue)
    mov.l   r3,@(44,\queue)
    .endm

    .section .text.kmChangeLatencyModel,"ax",@progbits
    .align 5
    .global kmChangeLatencyModel
    .type kmChangeLatencyModel,@function
kmChangeLatencyModel:
    .irp reg,r8,r9,r10,r11,r12,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r12
    mov     r5,r10
    mov.l   .LlatencyQueue,r2
    mov     #0,r1
    mov.l   r1,@(56,r2)
    mov.l   .LlatencyPipeline,r11
    mov.l   .LlatencyCallback,r8
    mov     r2,r9
    waitForStage r11,20
    mov.l   .LlatencyQueue,r2
    mov.l   r12,@(12,r2)
    mov.l   .Lsubmission,r1
    mov.l   r10,@(40,r1)
    mov     r10,r0
    and     #15,r0
    mov.l   r0,@(44,r1)
    resetQueue r2,r1
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.LlatencyQueue:      .long _kmiDeviceExtension+0x33c
.LlatencyPipeline:   .long _kmiDeviceExtension+0x1fc
.LlatencyCallback:   .long _kmiDeviceExtension+0x23c
.Lsubmission:        .long _kmiDeviceExtension+0x3fc
    .balign 32
    .size kmChangeLatencyModel,.-kmChangeLatencyModel

    .section .text.kmiDiscardRenderPipeline,"ax",@progbits
    .align 2
    .global kmiDiscardRenderPipeline
    .type kmiDiscardRenderPipeline,@function
kmiDiscardRenderPipeline:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   .Lqueue,r1
    resetQueue r1,r2
    mov.l   r3,@(56,r1)
    mov.l   .Lpipeline,r10
    mov.l   .Lcallback,r8
    mov     r1,r9
    waitForStage r10,16
    mov.l   .Lqueue,r2
    mov.l   @(12,r2),r1
    tst     r1,r1
    bf      .LdiscardDone
    mov.l   r1,@(56,r2)
    mov.l   .Lpipeline,r10
    mov.l   .Lcallback,r8
    mov     r2,r9
    waitForStage r10,20
.LdiscardDone:
    mov.l   .Lpipeline,r2
    mov     #0,r1
    mov.l   r1,@(20,r2)
    mov.l   r1,@(16,r2)
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.Lqueue:             .long _kmiDeviceExtension+0x33c
.Lpipeline:          .long _kmiDeviceExtension+0x1fc
.Lcallback:          .long _kmiDeviceExtension+0x23c
    .size kmiDiscardRenderPipeline,.-kmiDiscardRenderPipeline

    .section .text.kmSetBackGroundRenderState,"ax",@progbits
    .align 5
    .global _kmSetBackGroundRenderState
    .type _kmSetBackGroundRenderState,@function
_kmSetBackGroundRenderState:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     #0,r6
    mov.l   .Lcolors,r7

    /* Convert both floating-point colors in the vertex context to ARGB. */
    .macro packChannel shift
    fmul    fr2,fr1
    ftrc    fr1,fpul
    .if \shift == 24
    sts     fpul,r2
    shll16  r2
    shll8   r2
    .else
    sts     fpul,r1
    .if \shift == 16
    shll16  r1
    .elseif \shift == 8
    shll8   r1
    .endif
    or      r1,r2
    .endif
    .endm

    mov     r4,r1
    add     #112,r1
    fmov    @r1,fr1
    mova    .LcolorScale,r0
    fmov    @r0,fr2
    packChannel 24
    add     #4,r1
    fmov    @r1,fr1
    packChannel 16
    mov     r4,r1
    add     #120,r1
    fmov    @r1,fr1
    packChannel 8
    mov     r4,r3
    add     #124,r3
    fmov    @r3,fr1
    packChannel 0
    mov.l   r2,@(0,r7)
    mov.w   .LoffsetColor,r0
    fmov    @(r0,r4),fr1
    packChannel 24
    .irp shift,16,8,0
    add     #4,r0
    fmov    @(r0,r4),fr1
    packChannel \shift
    .endr
    mov.l   r2,@(4,r7)
    mov.l   .Lbackground,r2
    mov.l   @(24,r3),r1
    mov.l   r1,@(40,r2)
    mov.l   @(28,r3),r1
    mov.l   r1,@(44,r2)
    mov.l   @(32,r3),r1
    mov.l   r1,@(48,r2)
    mov     r6,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LoffsetColor:       .short 128
.Lcolors:            .long _kmiDeviceExtension+0x1bc
.LcolorScale:        .float 255.0
.Lbackground:        .long _kmiDeviceExtension+0x17c
    .balign 32
    .size _kmSetBackGroundRenderState,.-_kmSetBackGroundRenderState

    .section .text.kmSetBackGroundPlane,"ax",@progbits
    .align 5
    .global _kmSetBackGroundPlane
    .type _kmSetBackGroundPlane,@function
_kmSetBackGroundPlane:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   .LplaneFuncs,r1
    mov     r5,r0
    shll2   r0
    mov.l   @(r0,r1),r1
    jsr     @r1
    nop
    mov.l   .Lplane,r3
    mov.l   @(44,r3),r1
    mov.l   .LplaneMask,r2
    and     r2,r1
    mov.l   r1,@(44,r3)
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LplaneFuncs:        .long _kmiBackGroundPlaneFuncs
.Lplane:             .long _kmiDeviceExtension+0x7c
.LplaneMask:         .long 0xfff00000
    .balign 32
    .size _kmSetBackGroundPlane,.-_kmSetBackGroundPlane

    .section .text.kmfSetVertexBufferBaseAddress,"ax",@progbits
    .align 5
    .global _kmfSetVertexBufferBaseAddress
    .type _kmfSetVertexBufferBaseAddress,@function
_kmfSetVertexBufferBaseAddress:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .Lbuffer,r1
    mov.l   r4,@(8,r1)
    mov.l   r5,@(12,r1)
    mov     #0,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.Lbuffer:            .long _kmiDeviceExtension+0x43c
    .balign 32
    .size _kmfSetVertexBufferBaseAddress,.-_kmfSetVertexBufferBaseAddress

    .section .text.kmfGetInternalSystemMetrics,"ax",@progbits
    .align 5
    .global _kmfGetInternalSystemMetrics
    .type _kmfGetInternalSystemMetrics,@function
_kmfGetInternalSystemMetrics:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r11,@-r15
    mov.l   r12,@-r15
    mov.l   r13,@-r15
    mov.l   r14,@-r15
    add     #-20,r15
    mov     r15,r14
    mov     #0,r7
    mov     #1,r0
    mov.l   r0,@r14
    mov     #24,r6
    mov     #32,r5
    mov.l   .LmetricsBuffers,r8
    mov     r4,r1
    add     #4,r1
    mov.l   r1,@(4,r14)
    mov     r4,r2
    add     #8,r2
    mov.l   r2,@(8,r14)
    mov.l   .LmetricsBase,r0
    mov.l   r0,@(12,r14)
    mov     r4,r13
    add     #12,r13
    mov     r4,r12
    add     #16,r12
    mov     r8,r11
    add     #4,r11
    mov     r4,r10
    add     #20,r10
    mov     r4,r9
    add     #56,r9
    /* The public structure reports the two parallel buffers in reverse order. */
.LmetricsPair:
    neg     r7,r2
    add     #1,r2
    mul.l   r6,r2
    sts     macl,r3
    mul.l   r5,r7
    sts     macl,r0
    mov     r8,r1
    add     #12,r1
    mov.l   @(r0,r1),r1
    mov     r4,r0
    mov.l   r1,@(r0,r3)
    mul.l   r5,r7
    sts     macl,r0
    mov     r8,r1
    add     #0,r1
    mov.l   @(r0,r1),r1
    mov.l   @(4,r14),r0
    mov.l   r1,@(r0,r3)
    mul.l   r5,r7
    sts     macl,r1
    mov.l   @(12,r14),r0
    mov.l   @(r0,r1),r1
    mov.l   @(8,r14),r0
    mov.l   r1,@(r0,r3)
    mul.l   r5,r7
    sts     macl,r0
    mov     r8,r1
    add     #16,r1
    mov.l   @(r0,r1),r1
    mov     r13,r0
    mov.l   r1,@(r0,r3)
    mul.l   r5,r7
    sts     macl,r0
    mov.l   @(r0,r11),r1
    mov     r12,r0
    mov.l   r1,@(r0,r3)
    lds     r3,macl
    sts     macl,r1
    mov.l   r1,@(16,r14)
    mov     r7,r3
    shll2   r3
    mov.l   .LmetricsUsage,r0
    mov.l   @(r0,r3),r1
    mov.l   @(16,r14),r0
    mov.l   r1,@(r0,r10)
    shll2   r2
    mov.l   r2,@(16,r14)
    mov.w   .LmetricsPoolOffset,r1
    mov.l   .LmetricsDevice,r2
    add     r2,r1
    mov     r1,r0
    mov.l   @(r0,r3),r1
    mov.l   @(16,r14),r0
    mov.l   r1,@(r0,r9)
    add     #1,r7
    mov.l   @r14,r1
    cmp/gt  r1,r7
    bf      .LmetricsPair
    mov.l   .LmetricsQueue,r3
    mov.l   @(12,r3),r1
    tst     r1,r1
    bf      .LmetricsReversed
    mov.l   @(36,r3),r0
    and     #1,r0
    shll2   r0
    mov.w   .LmetricsDisplayOffset,r1
    add     r1,r2
    mov.l   @(r0,r2),r1
    mov.l   r1,@(48,r4)
    mov.l   @(36,r3),r0
    and     #1,r0
    xor     #1,r0
    shll2   r0
    mov.l   @(r0,r2),r1
    mov.l   r1,@(52,r4)
    bra     .LmetricsCommon
    nop
.LmetricsReversed:
    mov.l   .LmetricsQueue,r2
    mov.l   @(36,r2),r0
    and     #1,r0
    shll2   r0
    mov.l   .LmetricsDisplay,r3
    mov.l   @(r0,r3),r1
    mov.l   r1,@(52,r4)
    mov.l   @(36,r2),r0
    and     #1,r0
    xor     #1,r0
    shll2   r0
    mov.l   @(r0,r3),r1
    mov.l   r1,@(48,r4)
.LmetricsCommon:
    mov     r4,r3
    add     #64,r3
    mov.l   .LmetricsState,r1
    mov.l   @(60,r1),r1
    mov.l   r1,@(0,r3)
    mov.l   .LmetricsRegisters,r1
    mov.l   @(0,r1),r1
    mov.l   r1,@(4,r3)
    mov.l   .LmetricsTotals,r2
    mov.l   @(8,r2),r1
    mov.l   r1,@(8,r3)
    mov.l   @(12,r2),r1
    mov.l   r1,@(12,r3)
    mov.l   @(28,r2),r1
    mov.l   r1,@(16,r3)
    mov.l   @(32,r2),r1
    mov.l   r1,@(20,r3)
    mov     #0,r7
    mov     #4,r10
    mov     r4,r9
    add     #88,r9
    mov.l   .LmetricsListBase,r13
    mov     r4,r8
    add     #108,r8
    mov.l   .LmetricsListSize,r12
    mov     r4,r1
    add     #124,r1
    mov     r1,r5
    add     #4,r5
    mov.l   .LmetricsListData,r6
    mov     r1,r3
    add     #24,r3
    mov.l   .LmetricsListUsage,r11
.LmetricsList:
    mov     r7,r2
    shll2   r2
    mov.l   r2,@(16,r14)
    mov     r7,r2
    shll2   r2
    shll2   r2
    mov     r2,r0
    mov.l   @(r0,r13),r1
    mov.l   @(16,r14),r0
    mov.l   r1,@(r0,r9)
    mov     r2,r0
    mov.l   @(r0,r12),r1
    mov.l   @(16,r14),r0
    mov.l   r1,@(r0,r8)
    mov.l   @(r0,r6),r1
    mov.l   r1,@(r0,r5)
    mov.l   @(r0,r11),r1
    mov.l   r1,@(r0,r3)
    add     #1,r7
    cmp/gt  r10,r7
    bf      .LmetricsList
    mov     r4,r3
    add     #124,r3
    mov.l   .LmetricsCounters,r2
    mov.l   @(12,r2),r1
    mov.l   r1,@(44,r3)
    mov.l   @(4,r2),r1
    mov.l   r1,@(48,r3)
    mov     #0,r0
    add     #20,r14
    mov     r14,r15
    mov.l   @r15+,r14
    mov.l   @r15+,r13
    mov.l   @r15+,r12
    mov.l   @r15+,r11
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LmetricsPoolOffset:    .short 0x21c
.LmetricsDisplayOffset: .short 0x338
.LmetricsBuffers:       .long _kmiDeviceExtension+0x47c
.LmetricsBase:          .long _kmiDeviceExtension+0x474
.LmetricsUsage:         .long _kmiDeviceExtension+0x52c
.LmetricsDevice:        .long _kmiDeviceExtension
.LmetricsQueue:         .long _kmiDeviceExtension+0x33c
.LmetricsDisplay:       .long _kmiDeviceExtension+0x338
.LmetricsState:         .long _kmiDeviceExtension+0x27c
.LmetricsRegisters:     .long _kmiDeviceExtension+0x2bc
.LmetricsTotals:        .long _kmiDeviceExtension+0x508
.LmetricsListBase:      .long _kmiDeviceExtension+0x384
.LmetricsListSize:      .long _kmiDeviceExtension+0x388
.LmetricsListData:      .long _kmiDeviceExtension+0x4c8
.LmetricsListUsage:     .long _kmiDeviceExtension+0x534
.LmetricsCounters:      .long _kmiDeviceExtension+0x548
    .balign 32
    .size _kmfGetInternalSystemMetrics,.-_kmfGetInternalSystemMetrics

    .section .text.kmfSetTimeOutCount,"ax",@progbits
    .align 5
    .global _kmfSetTimeOutCount
    .type _kmfSetTimeOutCount,@function
_kmfSetTimeOutCount:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .LtimeoutDevice,r2
    mov.l   .LtimeoutState,r1
    mov.l   r4,@(48,r1)
    mov.l   r5,@(44,r1)
    tst     r5,r5
    bf      .LtimeoutCheck
    mov.l   @(8,r2),r0
    or      #16,r0
    mov.l   r0,@(8,r2)
    bra     .LtimeoutDone
    nop
.LtimeoutCheck:
    mov.l   .LtimeoutStatus,r1
    mov.l   @r1,r2
    mov     #9,r1
    cmp/hi  r1,r2
    bt      .LtimeoutClear
    mova    .LtimeoutCases,r0
    mov.b   @(r0,r2),r1
    braf    r1
    nop
.LtimeoutBranches:
.LtimeoutDevice:     .long _kmiDeviceExtension
.LtimeoutState:      .long _kmiDeviceExtension+0x1fc
.LtimeoutStatus:     .long 0xa05f689c
.LtimeoutCases:
    .rept 4
    .byte .LtimeoutClear-.LtimeoutBranches
    .endr
    .rept 3
    .byte .LtimeoutSet-.LtimeoutBranches
    .endr
    .byte .LtimeoutClear-.LtimeoutBranches
    .byte .LtimeoutSet-.LtimeoutBranches
    .byte .LtimeoutClear-.LtimeoutBranches
    .balign 32
.LtimeoutSet:
    mov.l   .LtimeoutDevice2,r1
    mov.l   @(8,r1),r0
    or      #16,r0
    mov.l   r0,@(8,r1)
    bra     .LtimeoutDone
    nop
    .balign 32
.LtimeoutClear:
    mov.l   .LtimeoutDevice2,r1
    mov.l   @(8,r1),r2
    mov     #-17,r3
    and     r3,r2
    mov.l   r2,@(8,r1)
.LtimeoutDone:
    mov     #0,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LtimeoutDevice2:    .long _kmiDeviceExtension
    .balign 32
    .size _kmfSetTimeOutCount,.-_kmfSetTimeOutCount

    .section .text.kmfInitializeYUVConverter,"ax",@progbits
    .align 5
    .global _kmfInitializeYUVConverter
    .type _kmfInitializeYUVConverter,@function
_kmfInitializeYUVConverter:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r9
    mov     r5,r0
    mov.l   @(16,r14),r3
    cmp/eq  #3,r0
    movt    r1
    neg     r1,r1
    mov.l   .LyuvPixelMode,r2
    mov     r1,r5
    and     r2,r5
    tst     r6,r6
    bf      .LyuvAlternate
    mov     r3,r0
    add     #-1,r0
    and     #63,r0
    shll8   r0
    or      r0,r5
    bra     .LyuvWidth
    nop
.LyuvAlternate:
    mov     r3,r0
    add     #-1,r0
    and     #63,r0
    shll8   r0
    mov.l   .LyuvFormat,r1
    or      r0,r1
    or      r1,r5
.LyuvWidth:
    mov     r7,r0
    add     #-1,r0
    and     #63,r0
    or      r0,r5
    mov.l   .LyuvWriteReg,r8
    mov.w   .LyuvControl,r4
    jsr     @r8
    nop
    mov.l   @(28,r9),r5
    mov.w   .LyuvBase,r4
    jsr     @r8
    nop
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LyuvControl:        .short 0x14c
.LyuvBase:           .short 0x148
.LyuvPixelMode:      .long 0x01000000
.LyuvFormat:         .long 0x00010000
.LyuvWriteReg:       .long _kmiWriteRegister
    .balign 32
    .size _kmfInitializeYUVConverter,.-_kmfInitializeYUVConverter

    .section .text.kmfSetCommonModifier,"ax",@progbits
    .align 5
    .global _kmfSetCommonModifier
    .type _kmfSetCommonModifier,@function
_kmfSetCommonModifier:
    mov.l   r14,@-r15
    mov     r15,r14
    tst     r5,r5
    bf      .LmodifierCheck
    mov.l   .LmodifierState,r1
    mov.l   r5,@(60,r1)
    bra     .LmodifierOK
    nop
.LmodifierCheck:
    mov.l   .LmodifierState,r1
    mov     #1,r2
    mov.l   r2,@(60,r1)
    mov     #31,r1
    and     r4,r1
    tst     r1,r1
    bf      .LmodifierInvalid
    mov     #31,r1
    and     r5,r1
    tst     r1,r1
    bt      .LmodifierSet
.LmodifierInvalid:
    mov.l   .LmodifierState,r2
    mov     #0,r1
    mov.l   r1,@(60,r2)
    mov     #7,r0
    bra     .LmodifierDone
    nop
.LmodifierSet:
    mov.l   .LmodifierRange,r1
    mov.l   r4,@(0,r1)
    mov.l   r5,@(4,r1)
.LmodifierOK:
    mov     #0,r0
.LmodifierDone:
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LmodifierState:     .long _kmiDeviceExtension+0x3fc
.LmodifierRange:     .long _kmiDeviceExtension+0x43c
    .balign 32
    .size _kmfSetCommonModifier,.-_kmfSetCommonModifier

    .section .text.kmfSetVirticalFilterMode,"ax",@progbits
    .align 5
    .global _kmfSetVirticalFilterMode
    .type _kmfSetVirticalFilterMode,@function
_kmfSetVirticalFilterMode:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r11,@-r15
    mov.l   r12,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r0
    mov.l   .LverticalDevice,r2
    mov     r2,r1
    add     #64,r1
    mov.l   @(32,r1),r10
    mov.l   @(36,r1),r6
    mov.l   @(8,r1),r7
    mov.w   .LverticalReadOffset,r1
    add     r2,r1
    mov.l   @(8,r1),r3
    mov.l   .LverticalSizeMask,r1
    mov     r3,r12
    and     r1,r12
    mov.w   .LverticalOutputOffset,r1
    add     r1,r2
    mov.l   @(8,r2),r11
    extu.w  r11,r4
    cmp/eq  #1,r0
    bt      .LverticalScale
    mov     #1,r1
    cmp/hs  r1,r0
    bf      .LverticalNoFilter
    cmp/eq  #2,r0
    bt      .LverticalPAL
    bra     .LverticalScale
    nop
    .balign 32
.LverticalNoFilter:
    mov.l   .LverticalClearFraction,r1
    and     r1,r4
    bra     .LverticalScale
    nop
    .balign 32
.LverticalPAL:
    mov.l   .LverticalDevice,r1
    mov.l   @(36,r1),r0
    and     #3,r0
    tst     r0,r0
    bf      .LverticalScale
    mov.l   @(36,r1),r0
    and     #32,r0
    tst     r0,r0
    bt      .LverticalScale
    mov.w   .LverticalLines,r3
    mov.l   @(36,r1),r0
    and     #1,r0
    tst     r0,r0
    bf      .LverticalRescale
    mov.l   @(36,r1),r0
    and     #44,r0
    cmp/eq  #32,r0
    bt      .LverticalScale
.LverticalRescale:
    mov.l   .LverticalNativeScale,r4
    mov     r3,r5
    mov.l   .LverticalDivide,r1
    jsr     @r1
    nop
    sts     fpul,r4
    mov.w   .LverticalNativeLines,r1
    sub     r3,r1
    cmp/pz  r1
    bt      .LverticalEven
    add     #3,r1
.LverticalEven:
    shar    r1
    shar    r1
    add     r1,r10
    mov.w   .LverticalNativeLines,r1
    sub     r3,r1
    cmp/pz  r1
    bt      .LverticalOdd
    add     #3,r1
.LverticalOdd:
    shar    r1
    shar    r1
    add     r1,r6
    mov     r3,r7
    shlr    r7
    add     #-2,r7
.LverticalScale:
    mov.l   .LverticalUpper,r1
    and     r1,r11
    or      r4,r11
    mov.l   .LverticalDevice,r9
    mov     r9,r2
    add     #64,r2
    mov.l   @(24,r2),r1
    add     r1,r10
    mov.l   @(24,r2),r1
    add     r6,r1
    shll16  r1
    or      r1,r10
    mov.w   .LverticalHeightMask,r1
    and     r7,r1
    shll8   r1
    shll2   r1
    or      r1,r12
    mov.l   .LverticalWait,r1
    jsr     @r1
    nop
    mov.w   .LverticalReadControl,r0
    mov.l   @(r0,r9),r5
    mov     #-2,r1
    and     r1,r5
    mov.l   .LverticalWrite,r8
    mov     #68,r4
    jsr     @r8
    nop
    mov.w   .LverticalVideoControl,r0
    mov.l   @(r0,r9),r0
    or      #8,r0
    mov.w   .LverticalControlReg,r4
    mov     r0,r5
    jsr     @r8
    nop
    mov.w   .LverticalStartReg,r4
    mov     r10,r5
    jsr     @r8
    nop
    mov     #92,r4
    mov     r12,r5
    jsr     @r8
    nop
    mov.w   .LverticalScalerReg,r4
    mov     r11,r5
    jsr     @r8
    nop
    mov.w   .LverticalState,r1
    add     r1,r9
    mov     #1,r1
    mov.l   r1,@(48,r9)
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r12
    mov.l   @r15+,r11
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LverticalReadOffset:     .short 0x2bc
.LverticalOutputOffset:   .short 0x2fc
.LverticalLines:          .short 432
.LverticalNativeLines:    .short 480
.LverticalHeightMask:     .short 0x3ff
.LverticalReadControl:    .short 0x2cc
.LverticalVideoControl:   .short 0x308
.LverticalControlReg:     .short 0xe8
.LverticalStartReg:       .short 0xf0
.LverticalScalerReg:      .short 0xf4
.LverticalState:          .short 0x27c
.LverticalDevice:         .long _kmiDeviceExtension
.LverticalSizeMask:       .long 0xfff003ff
.LverticalClearFraction:  .long 0x0000ff00
.LverticalNativeScale:    .long 480 << 10
.LverticalDivide:         .long ___sdivsi3_i4
.LverticalUpper:          .long 0xffff0000
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.LverticalWait:           .long _kmiWaitVlank
#else
.LverticalWait:           .long FUN_8c20e000
#endif
.LverticalWrite:          .long _kmiWriteRegister
    .balign 32
    .size _kmfSetVirticalFilterMode,.-_kmfSetVirticalFilterMode

    .section .text.kmfSetNoWaitVSyncAtDisplayModeChange,"ax",@progbits
    .align 5
    .global _kmfSetNoWaitVSyncAtDisplayModeChange
    .type _kmfSetNoWaitVSyncAtDisplayModeChange,@function
_kmfSetNoWaitVSyncAtDisplayModeChange:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .LnoWaitState,r1
    mov.l   r4,@(52,r1)
    mov     #0,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LnoWaitState:            .long _kmiDeviceExtension+0x4bc
    .balign 32,0
    .size _kmfSetNoWaitVSyncAtDisplayModeChange,.-_kmfSetNoWaitVSyncAtDisplayModeChange

#endif
