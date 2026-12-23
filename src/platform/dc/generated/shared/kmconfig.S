#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_LIST_DATA _DAT_8c2c1804
#define KM_CONFIG_PROFILE _DAT_8c23d2ac
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_LIST_DATA _DAT_0c2aa4d4
#define KM_CONFIG_PROFILE _DAT_0c230934
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_LIST_DATA _DAT_8c2c03c4
#define KM_CONFIG_PROFILE _DAT_8c23beec
#else
#define KM_LIST_DATA _DAT_8c2c59e4
#define KM_CONFIG_PROFILE _DAT_8c2395ac
#endif

    .section .text.kmSetSystemConfiguration,"ax",@progbits
    .align 5
    .global kmSetSystemConfiguration
    .type kmSetSystemConfiguration,@function
kmSetSystemConfiguration:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    fmov    fr12,@-r15
    sts.l   pr,@-r15
    add     #-88,r15
    mov     r15,r14
    mov     r4,r11
    fldi0   fr12
    mov     #2,r1
    mov     #80,r0
    mov.l   r1,@(r0,r14)
    mov.l   .LinitFrameBuffer,r1
    jsr     @r1
    nop
    mov.l   .LdiscardPipeline,r1
    jsr     @r1
    nop
    mov.l   .LbufferConfig,r1
    mov     #0,r7
    mov.l   r7,@(20,r1)
    mov.l   @(4,r11),r3
    mov     #1,r1
    and     r3,r1
    tst     r1,r1
    mov     #-1,r2
    negc    r2,r0
    mov     #64,r6
    add     r14,r6
    mov.l   r0,@(8,r6)
    mov     #32,r1
    and     r3,r1
    tst     r1,r1
    movt    r1
    mov.l   r1,@(12,r6)
    mov     #2,r1
    and     r3,r1
    tst     r1,r1
    negc    r2,r2
    mov.l   r2,@(4,r6)
    mov.l   .LskipSubmission,r1
    tst     r1,r3
    bt      .LenableSubmission
    mov.l   .Lsubmission,r1
    mov.l   r7,@(56,r1)
    bra     .LsetContext
    nop
.LenableSubmission:
    mov.l   .Lsubmission,r2
    mov     #1,r1
    mov.l   r1,@(56,r2)
.LsetContext:
    mov.l   @(20,r11),r6
    mov.l   .LcontextFn,r1
    mov.w   .LallLists,r4
    mov     #68,r0
    mov.l   @(r0,r14),r5
    jsr     @r1
    nop
    mov.l   @(4,r11),r0
    mov.l   .LdirectFlag,r1
    mov     r0,r2
    and     r1,r2
    tst     r2,r2
    bt      .LvertexBuffer
    bra     .Ldirect
    nop
.LvertexBuffer:
    mov.l   .LdirectState,r1
    mov.l   r2,@r1
    and     #16,r0
    tst     r0,r0
    bt      .LdoubleBuffer
    mov.l   .Lqueue,r1
    mov     #1,r2
    mov.l   r2,@(12,r1)
    mov.l   .Lsubmission,r1
    mov.l   r2,@(56,r1)
    bra     .LsetLatency
    nop
.LdoubleBuffer:
    mov.l   .Lqueue,r2
    mov     #0,r1
    mov.l   r1,@(12,r2)
.LsetLatency:
    mov.l   .Lqueue,r1
    mov.l   @(12,r1),r4
    mov     r11,r1
    add     #64,r1
    mov.l   @(28,r1),r5
    mov.l   .LchangeLatency,r1
    jsr     @r1
    nop

    /* Align the caller's vertex buffer and split it between the frames. */
    mov.l   @(40,r11),r9
    mov.l   .LvertexInfo,r3
    mov.l   @(36,r11),r1
    mov.l   r1,@(8,r3)
    mov.l   @(8,r3),r0
    and     #31,r0
    tst     r0,r0
    bt      .Laligned
    add     #-32,r9
    mov.l   @(8,r3),r0
    and     #31,r0
    add     r0,r9
    mov.l   @(8,r3),r1
    add     #31,r1
    mov     #-32,r2
    and     r2,r1
    mov.l   r1,@(8,r3)
.Laligned:
    mov.l   .Lqueue,r1
    mov.l   @(12,r1),r1
    tst     r1,r1
    bf      .LclearSizes
    shlr    r9
.LclearSizes:
    mov     #0,r8
    mov     #4,r2
    mov     r14,r1
    add     #20,r1
    mov     #0,r3
.LclearSize:
    mov     r8,r0
    shll2   r0
    mov.l   r3,@(r0,r1)
    add     #1,r8
    cmp/hi  r2,r8
    bf      .LclearSize

    /* Scale the five display list percentages only if they exceed 100%. */
    mov     #0,r8
    mov     #4,r2
    mov     r11,r1
    add     #44,r1
.LsumPercent:
    mov     r8,r0
    shll2   r0
    fmov    @(r0,r1),fr1
    fadd    fr1,fr12
    add     #1,r8
    cmp/hi  r2,r8
    bf      .LsumPercent
    mova    .LfullPercent,r0
    fmov    @r0,fr1
    fcmp/gt fr1,fr12
    bf      .LcopyPercentages
    mov     #0,r8
    mov     #4,r2
    mov     r11,r1
    add     #44,r1
    fmov    fr1,fr2
.LscalePercent:
    mov     r8,r0
    shll2   r0
    fmov    @(r0,r1),fr1
    fmul    fr2,fr1
    fdiv    fr12,fr1
    fmov    fr1,@(r0,r14)
    add     #1,r8
    cmp/hi  r2,r8
    bf      .LscalePercent
    bra     .LcalculateSizes
    nop
    .align 5
.LcopyPercentages:
    mov     #0,r8
    mov     r11,r1
    add     #44,r1
    mov     #4,r2
.LcopyPercent:
    mov     r8,r0
    shll2   r0
    fmov    @(r0,r1),fr1
    fmov    fr1,@(r0,r14)
    add     #1,r8
    cmp/hi  r2,r8
    bf      .LcopyPercent
.LcalculateSizes:
    mov     #0,r8
    mov     r14,r13
    add     #20,r13
    mov     r9,r12
    shlr    r12
.LlistSize:
    mov     r8,r10
    shll2   r10
    cmp/pz  r9
    bf      .LunsignedSize
    lds     r9,fpul
    float   fpul,fr4
    bra     .LsizeFloat
    nop
.LallLists:          .short 0xff
    .align 2
.LinitFrameBuffer:   .long FUN_8c2115e0
.LdiscardPipeline:   .long _kmiDiscardRenderPipeline
.LbufferConfig:      .long _kmiDeviceExtension-0x40
.LskipSubmission:    .long 0x100000
.Lsubmission:        .long _kmiDeviceExtension+0x3fc
.LcontextFn:         .long FUN_8c20a340
.LdirectFlag:        .long 0x10000
.LdirectState:       .long _kmiHardwareResource-0x278
.Lqueue:             .long _kmiDeviceExtension+0x33c
.LchangeLatency:     .long _kmChangeLatencyModel
.LvertexInfo:        .long _kmiDeviceExtension+0x43c
.LfullPercent:       .float 100.0
    .align 5
.LunsignedSize:
    mov     #1,r1
    and     r9,r1
    or      r12,r1
    lds     r1,fpul
    float   fpul,fr4
    fadd    fr4,fr4
.LsizeFloat:
    mov     r8,r0
    shll2   r0
    fmov    @(r0,r14),fr1
    fmul    fr1,fr4
    mova    .LpercentDivisor,r0
    fmov    @r0,fr1
    fdiv    fr1,fr4
    mov.l   .Luint,r1
    jsr     @r1
    nop
    mov     #-8,r1
    and     r0,r1
    mov     r13,r0
    mov.l   r1,@(r0,r10)
    add     #1,r8
    mov     #4,r1
    cmp/hi  r1,r8
    bf      .LlistSize
    mov.l   .Ldevice,r1
    mov.l   @(8,r1),r0
    and     #64,r0
    tst     r0,r0
    bt      .LcheckSizes
    mov.l   @(20,r14),r2
    mov     #55,r1
    cmp/hi  r1,r2
    bt      .LcheckSizes
    mov     r2,r1
    add     #56,r1
    mov.l   r1,@(20,r14)

    /* Reduce the largest list when alignment makes the allocation too big. */
.LcheckSizes:
    mov     #0,r2
    mov     #-1,r3
    mov     #0,r8
    mov     r14,r7
    add     #20,r7
    mov     #4,r6
.LsumSizes:
    mov     r8,r0
    shll2   r0
    mov.l   @(r0,r7),r1
    add     r1,r2
    cmp/gt  r3,r1
    bf      .LnextSize
    mov     #84,r0
    mov.l   r8,@(r0,r14)
    mov     r1,r3
.LnextSize:
    add     #1,r8
    cmp/hi  r6,r8
    bf      .LsumSizes
    cmp/hi  r9,r2
    bf      .LreserveListEnd
    sub     r9,r2
    mov     r14,r3
    add     #20,r3
    mov     #84,r0
    mov.l   @(r0,r14),r0
    shll2   r0
    mov.l   @(r0,r3),r1
    sub     r2,r1
    mov     #-32,r2
    and     r2,r1
    mov.l   r1,@(r0,r3)
.LreserveListEnd:
    mov.l   @(20,r14),r1
    tst     r1,r1
    bt      .Lremaining
    add     #-16,r1
    mov.l   r1,@(20,r14)
.Lremaining:
    mov     #1,r8
    mov     r14,r2
    add     #20,r2
    mov     #4,r3
.Lreserve:
    mov     r8,r0
    shll2   r0
    mov.l   @(r0,r2),r1
    tst     r1,r1
    bt      .LnextList
    add     #-16,r1
    mov.l   r1,@(r0,r2)
.LnextList:
    add     #1,r8
    cmp/hi  r3,r8
    bf      .Lreserve
    mov.l   .Lconfig,r2
    mov.l   @(32,r11),r1
    mov.l   r1,@r2
    mov     r14,r1
    add     #20,r1
    mov.l   @(20,r14),r4
    mov.l   r4,@(4,r2)
    mov.l   @(4,r1),r5
    mov.l   r5,@(8,r2)
    mov.l   @(8,r1),r6
    mov.l   r6,@(12,r2)
    mov.l   @(12,r1),r7
    mov.l   r7,@(16,r2)
    mov.l   @(16,r1),r1
    mov.l   r1,@(20,r2)
    add     #-4,r15
    mov.l   r1,@r15
    mov.l   .LcheckActive,r1
    jsr     @r1
    nop
    mov.l   @(32,r11),r2
    mov.l   .Lvertex,r1
    mov.l   @(48,r1),r1
    mov.l   r1,@(16,r2)
    mov     #0,r8
    add     #4,r15
    mov     #4,r1
    mov.l   .Loffsets,r3
    mov     #0,r2
.LclearOffsets:
    mov     r8,r0
    shll2   r0
    mov.l   r2,@(r0,r3)
    add     #1,r8
    cmp/hi  r1,r8
    bf      .LclearOffsets

    .macro listArguments bytes
    add     #-\bytes,r15
    mov     r14,r1
    add     #20,r1
    mov.l   @(20,r14),r4
    mov.l   @(4,r1),r5
    mov.l   @(8,r1),r6
    mov.l   @(12,r1),r7
    mov.l   @(16,r1),r1
    mov.l   r1,@r15
    mov     #0,r1
    mov.l   r1,@(4,r15)
    .endm

    listArguments 8
    mov.l   .LpackOBP,r1
    jsr     @r1
    nop
    mov     r0,r9
    mov.l   .LnativeOBP,r1
    mov     r9,r4
    jsr     @r1
    nop
    mov.l   .LrenderQueue,r1
    add     #8,r15
    mov.l   @(12,r1),r0
    cmp/eq  #1,r0
    bf      .LgetBase
    mov     #64,r1
    add     r14,r1
    mov.l   r0,@(16,r1)
.LgetBase:
    listArguments 12
    mov     #80,r0
    mov.l   @(r0,r14),r2
    mov.l   r2,@(8,r15)
    mov.l   .LgetVertexBase,r1
    jsr     @r1
    nop

    /* Initialize current and saved list cursors from the first frame. */
    mov.l   .Lcurrent,r3
    mov.l   .Lbase,r2
    mov.l   @r2,r1
    mov.l   r1,@r3
    .irp offset,4,8,12,16
    mov.l   @(\offset,r2),r1
    mov.l   r1,@(\offset,r3)
    .endr
    mov     #0,r8
    add     #12,r15
    mov     #4,r2
    mov.l   .Lsaved,r7
.Lcursor:
    mov     r8,r0
    shll2   r0
    mov.l   @(r0,r3),r1
    mov.l   r1,@(r0,r7)
    add     #1,r8
    cmp/hi  r2,r8
    bf      .Lcursor
    mov.l   .Lcounters,r2
    mov     #0,r1
    mov.l   r1,@r2
    mov.l   r1,@(4,r2)
    mov.l   r1,@(8,r2)
    mov.l   r1,@(12,r2)
    mov.l   .LbaseSlot,r2
    mov.l   .Lbase,r1
    mov.l   r1,@r2
    mov.l   .LcurrentSlot,r2
    mov.l   .Lcurrent,r1
    mov.l   r1,@r2
    mov     #0,r8
    mov     #80,r0
    mov.l   @(r0,r14),r3
    cmp/hs  r3,r8
    bt      .LplaceDummy
    mov.l   .Lframes,r7
    mov     #20,r3
    mov.l   .Lbase,r2
.Lframe:
    mov     r8,r0
    shll2   r0
    mul.l   r3,r8
    sts     macl,r1
    add     r2,r1
    mov.l   r1,@(r0,r7)
    add     #1,r8
    mov     #80,r0
    mov.l   @(r0,r14),r6
    cmp/hs  r6,r8
    bf      .Lframe
.LplaceDummy:
    mov.l   .LcopyDummy,r1
    mov     #80,r0
    mov.l   @(r0,r14),r4
    jsr     @r1
    nop
    mov     #0,r8
    mov     #4,r7
    mov.l   .LcurrentSlot,r5
    mov.l   .Loffsets,r6
.Ladvance:
    mov.l   @r5,r3
    mov     r8,r0
    shll2   r0
    mov.l   @(r0,r6),r1
    shll2   r1
    mov.l   @(r0,r3),r2
    add     r2,r1
    mov.l   r1,@(r0,r3)
    add     #1,r8
    cmp/hi  r7,r8
    bf      .Ladvance
    bra     .LallocateTa
    nop
    .align 5

    /* For direct submission use the active list mask from the descriptor. */
.Ldirect:
    mov.l   .Lsubmit,r1
    mov     #1,r9
    mov.l   r9,@(56,r1)
    mov.l   .LdirectMode,r1
    mov.l   r9,@r1
    mov.l   .LrenderQueue,r2
    mov.l   @(36,r2),r1
    mov.l   r1,@(44,r2)
    mov.l   @(36,r2),r1
    mov     r1,r0
    shll2   r0
    mov     r2,r3
    add     #20,r3
    mov     #2,r1
    mov.l   r1,@(r0,r3)
    mov.l   .Lpipeline,r3
    mov     #0,r1
    mov.l   r1,@(20,r3)
    mov.l   r9,@(60,r2)
    mov     r14,r8
    add     #40,r8
    mov.l   @(32,r11),r1
    mov.l   @(16,r1),r0
    and     #1,r0
    mov.l   r0,@(40,r14)
    mov.l   @(16,r1),r0
    mov     #2,r7
    and     r0,r7
    mov.l   r7,@(4,r8)
    mov.l   @(16,r1),r0
    mov     #4,r3
    and     r0,r3
    mov.l   r3,@(8,r8)
    mov.l   @(16,r1),r0
    mov     #8,r2
    and     r0,r2
    mov.l   r2,@(12,r8)
    mov.l   @(16,r1),r0
    and     #16,r0
    mov.l   r0,@(16,r8)
    add     #-4,r15
    mov.l   @(40,r14),r4
    mov.l   r0,@r15
    mov.l   .LcheckActive,r1
    mov     r7,r5
    mov     r3,r6
    mov     r2,r7
    jsr     @r1
    nop
    add     #-4,r15
    mov.l   @(40,r14),r4
    mov.l   @(4,r8),r5
    mov.l   @(8,r8),r6
    mov.l   @(12,r8),r7
    mov.l   @(16,r8),r1
    mov.l   r1,@r15
    mov.l   r9,@(4,r15)
    mov.l   .LpackOBP,r1
    jsr     @r1
    nop
    mov     r0,r9
    mov.l   .LnativeOBP,r1
    mov     r9,r4
    jsr     @r1
    nop
    add     #8,r15

.LallocateTa:
    mov.l   .Lallocation,r3
    mov.l   @(28,r11),r2
    mov.l   r2,@(28,r3)
    mov     #7,r1
    and     r2,r1
    tst     r1,r1
    bt      .Lavailable
    mov     r2,r1
    add     #7,r1
    mov     #-8,r2
    and     r2,r1
    mov.l   r1,@(28,r3)
.Lavailable:
    mov.l   .Lallocation,r8
    mov.l   .Ldevice,r3
    mov.l   @(28,r8),r2
    shll2   r2
    mov.l   @(32,r8),r1
    add     r1,r1
    add     r1,r2
    mov.l   @(24,r3),r1
    sub     r2,r1
    shlr    r1
    mov.l   r1,@(24,r8)
    mov.l   .LprofileKey,r5
    mov.l   .LprofileInt,r1
    mov.l   .Lprofile,r4
    mov     #0,r6
    jsr     @r1
    nop
    cmp/eq  #1,r0
    bf      .LsmallLimit
    mov.l   @(24,r8),r1
    mov.l   .LfourMb,r2
    cmp/hi  r2,r1
    bf      .LcheckMinimum
    mov.l   r2,@(24,r8)
    bra     .LcheckMinimum
    nop
    .align 5
.LsmallLimit:
    mov.l   .Lallocation,r3
    mov.l   @(24,r3),r1
    mov.l   .LtwoMb,r2
    cmp/hi  r2,r1
    bf      .LcheckMinimum
    mov.l   r2,@(24,r3)
.LcheckMinimum:
    mov.l   .Lallocation,r1
    mov.l   @(24,r1),r2
    mov.l   @(36,r1),r1
    cmp/hs  r1,r2
    bt      .Lcreate
    mov     #3,r0
    bra     .Lreturn
    nop
.LpercentDivisor:    .float 100.0
.Luint:              .long ___fixunssfsi
.Ldevice:            .long _kmiDeviceExtension
.Lconfig:            .long _kmiDeviceExtension-0x80
.LcheckActive:       .long FUN_8c20cc20
.Lvertex:            .long _kmiDeviceExtension+0x43c
.Loffsets:           .long KM_LIST_DATA+0x60
.LpackOBP:           .long FUN_8c20cd20
.LnativeOBP:         .long FUN_8c20d060
.LrenderQueue:       .long _kmiDeviceExtension+0x33c
.LgetVertexBase:     .long FUN_8c20d120
.Lcurrent:           .long KM_LIST_DATA+0x30
.Lbase:              .long KM_LIST_DATA+8
.Lsaved:             .long KM_LIST_DATA+0x44
.Lcounters:          .long _kmiDeviceExtension-0x14
.LbaseSlot:          .long _kmiDeviceExtension-0x18
.LcurrentSlot:       .long _kmiCurrentVertexBuff
.Lframes:            .long KM_LIST_DATA
.LcopyDummy:         .long FUN_8c20ce80
.Lsubmit:            .long _kmiDeviceExtension+0x3fc
.LdirectMode:        .long _kmiHardwareResource-0x278
.Lpipeline:          .long _kmiDeviceExtension+0x1fc
.Lallocation:        .long _kmiDeviceExtension-0x40
.LprofileKey:        .long KM_CONFIG_PROFILE+12
.LprofileInt:        .long FUN_8c2150c0
.Lprofile:           .long KM_CONFIG_PROFILE
.LfourMb:            .long 0x400000
.LtwoMb:             .long 0x200000
    .align 5
.Lcreate:
    mov.l   .Lta,r1
    mov     r14,r5
    add     #60,r5
    mov     r5,r6
    add     #4,r6
    mov.l   .Lallocate,r2
    mov.l   @(24,r1),r4
    jsr     @r2
    nop
    tst     r0,r0
    bf      .Lreturn
    mov.l   .Lbuffers,r2
    mov.l   .Lta,r1
    mov.l   @(24,r1),r1
    mov.l   r1,@(32,r2)
    add     #-8,r15
    mov.l   .LdeviceBase,r8
    mov     r8,r1
    add     #64,r1
    mov.l   @(48,r1),r4
    mov     #-7,r2
    mov.l   @(52,r1),r5
    shld    r2,r5
    mov.l   @(56,r1),r6
    shld    r2,r6
    mov.l   @(60,r1),r7
    shld    r2,r7
    mov     #68,r0
    mov.l   @(r0,r14),r3
    not     r3,r1
    and     r9,r1
    mov.l   r1,@r15
    mov     #0,r1
    mov.l   r1,@(4,r15)
    mov.l   .LsetTa,r1
    shld    r2,r4
    jsr     @r1
    nop
    mov.l   @(4,r11),r2
    mov.l   .LdirectBit,r1
    add     #8,r15
    tst     r1,r2
    bt      .LsetDescriptor
    mov.w   .LpipelineOffset,r1
    mov     r8,r2
    add     r1,r2
    mov     #1,r1
    mov.l   r1,@(20,r2)

.LsetDescriptor:
    mov.l   @(32,r11),r2
    mov.l   .LcursorData,r1
    mov.l   r1,@r2
    mov.l   @(32,r11),r2
    mov.l   .LglobalWork,r1
    mov.l   r1,@(4,r2)
    mov.l   @(32,r11),r2
    mov.l   .LlistCounters,r1
    mov.l   r1,@(8,r2)
    mov.l   @(32,r11),r2
    mov.l   .LframeData,r1
    mov.l   r1,@(12,r2)
    mov.l   .Lsystem,r8
    mov     #68,r0
    mov.l   @(r0,r14),r6
    mov.l   r6,@(24,r8)
    mov.l   .LdeviceBase,r1
    mov.l   r6,@(56,r1)
    mov.l   @(8,r11),r1
    mov.l   @r1,r1
    mov.l   r1,@(28,r8)
    mov.l   @(16,r11),r1
    mov.l   r1,@(32,r8)
    mov.l   @(20,r11),r1
    mov.l   r1,@(36,r8)
    mov     #72,r0
    mov.l   @(r0,r14),r1
    mov.l   r1,@(40,r8)
    mov.l   @(8,r11),r1
    mov.l   @(4,r1),r1
    mov.l   r1,@(44,r8)
    mov.l   @(16,r11),r1
    mov.l   r1,@(48,r8)
    mov.l   @(20,r11),r1
    mov.l   r1,@(52,r8)
    mov.l   @(r0,r14),r2
    mov.l   r2,@(56,r8)
    mov.l   @(8,r11),r1
    mov.l   @r1,r1
    mov.l   r1,@(60,r8)
    add     #64,r8
    mov.l   @(8,r11),r1
    mov.l   @(4,r1),r1
    mov.l   r1,@(0,r8)
    mov     #76,r0
    mov.l   @(r0,r14),r3
    mov.l   r3,@(4,r8)
    mov.l   .LsetFlag,r1
    mov.l   .Lconfigured,r4
    jsr     @r1
    nop
    mov.l   .LallocateConfig,r1
    mov.l   @(20,r8),r4
    jsr     @r1
    nop
.Lreturn:
    add     #88,r14
    mov     r14,r15
    lds.l   @r15+,pr
    fmov    @r15+,fr12
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.LpipelineOffset:    .short 0x1fc
    .align 2
.Lta:                .long _kmiDeviceExtension-0x40
.Lallocate:          .long FUN_8c2119a0
.Lbuffers:           .long _kmiDeviceExtension+0x43c
.LdeviceBase:        .long _kmiDeviceExtension
.LsetTa:             .long FUN_8c219f40
.LdirectBit:         .long 0x10000
.LcursorData:        .long KM_LIST_DATA+0x30
.LglobalWork:        .long _kmiGlobalWork
.LlistCounters:      .long _kmiDeviceExtension-0x14
.LframeData:         .long KM_LIST_DATA
.Lsystem:            .long _kmiDeviceExtension-0x80
.LsetFlag:           .long FUN_8c20d560
.Lconfigured:        .long 0x80000000
.LallocateConfig:    .long _kmiAllocSysConfig
    .balign 32
    .size kmSetSystemConfiguration,.-kmSetSystemConfiguration

#endif
