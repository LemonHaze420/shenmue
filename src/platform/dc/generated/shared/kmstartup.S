#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_VIDEO_PROFILE _DAT_8c23d2ac+32
#define KM_RENDER_PROFILE _DAT_8c23d524
#define KM_INIT_STATE FUN_8c2110c0_jp
#define KM_INIT_RENDERER FUN_8c209180
#define KM_RELEASE FUN_8c2155e0
#define KM_INIT_PVR FUN_8c217880
#define KM_INIT_TA FUN_8c219ee0
#define KM_ENABLE_PVR FUN_8c215540
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_VIDEO_PROFILE _DAT_0c230940+20
#define KM_RENDER_PROFILE _DAT_0c230bac
#define KM_INIT_STATE FUN_0c206f60_gamejam
#define KM_INIT_RENDERER FUN_0c1ff020
#define KM_RELEASE FUN_0c20b480
#define KM_INIT_PVR FUN_0c20d720
#define KM_INIT_TA FUN_0c20fd80
#define KM_ENABLE_PVR FUN_8c215540
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_VIDEO_PROFILE _DAT_8c23beec+32
#define KM_RENDER_PROFILE _DAT_8c23c164
#define KM_INIT_STATE FUN_8c210d40_us
#define KM_INIT_RENDERER FUN_8c208e00
#define KM_RELEASE FUN_8c215260
#define KM_INIT_PVR FUN_8c217500
#define KM_INIT_TA FUN_8c219b60
#define KM_ENABLE_PVR FUN_8c2151c0
#else
#define KM_VIDEO_PROFILE _DAT_8c2395ac+32
#define KM_RENDER_PROFILE _DAT_8c239824
#define KM_INIT_STATE FUN_8c2122c0_eu
#define KM_INIT_RENDERER FUN_8c20a380
#define KM_RELEASE FUN_8c2167e0
#define KM_INIT_PVR FUN_8c218a80
#define KM_INIT_TA FUN_8c21b0e0
#define KM_ENABLE_PVR FUN_8c2151c0
#endif

    .section .text.kmInitDevice,"ax",@progbits
    .align 5
    .global _kmInitDevice
    .type _kmInitDevice,@function
_kmInitDevice:
    mov.l   r8,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r8
    mov.l   .Ldriver,r1
    jsr     @r1
    nop
    mov     #2,r1
    cmp/hi  r1,r8
    bt      .LinvalidStandard
    mov.l   .LvideoMode,r5
    mov     r8,r0
    and     #3,r0
    mov.l   .LvideoLookup,r1
    mov.l   .LvideoProfile,r4
    mov     r0,r6
    jsr     @r1
    nop
    mov.l   .LvideoDevice,r1
    mov.l   r0,@(32,r1)
    mov.l   .Lhardware,r1
    jsr     @r1
    nop
    mov     #0,r0
    bra     .LdeviceReturn
    nop
    .align 4
.LinvalidStandard:
    mov     #2,r0
.LdeviceReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r8
    rts
    nop
    .align 2
.Ldriver:
    .long   kmiInitializeDriver
.LvideoMode:
    .long   KM_VIDEO_PROFILE+8
.LvideoLookup:
    .long   FUN_8c2150c0
.LvideoProfile:
    .long   KM_VIDEO_PROFILE
.LvideoDevice:
    .long   _kmiDeviceExtension
.Lhardware:
    .long   kmiInitializeHardware
    .balign 32
    .size _kmInitDevice,.-_kmInitDevice

    .section .text.kmiInitializeDriver,"ax",@progbits
    .align 5
    .type kmiInitializeDriver,@function
kmiInitializeDriver:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   .Lresource,r4
    mov.l   @r4,r1
    tst     r1,r1
    bf      .Lversion
    mov.l   .Ldevice,r1
    mov.l   r1,@r4
    mov.l   @r4,r4
    mov.w   .LdriverSize,r6
    mov.l   .Lclear,r1
    mov     #0,r5
    jsr     @r1
    nop
.Lversion:
    mov.l   .LversionInfo,r2
    mov     #2,r1
    mov.l   r1,@r2
    mov     #1,r12
    mov.l   r12,@(4,r2)
    mov     #6,r1
    mov.l   r1,@(8,r2)
    mov.l   r12,@(12,r2)
    mov.l   .LversionString,r1
    mov.l   r1,@(16,r2)
    mov.l   .Ldevice,r9
    mov.l   r2,@r9
    mov     #0,r8
    mov.l   r8,@(56,r9)
    mov.l   r8,@(60,r9)
    mov     r9,r1
    add     #64,r1
    mov.l   r8,@(0,r1)
    mov.l   r8,@(20,r1)
    mov.l   r8,@(24,r1)
    mov.w   .LbufferTable,r1
    mov     r9,r2
    add     r1,r2
    mov.w   .LfirstList,r1
    mov.l   r1,@(32,r2)
    .irp offset,36,40,44,48
    add     #16,r1
    mov.l   r1,@(\offset,r2)
    .endr
    mov.l   .LinitCallback,r1
    jsr     @r1
    nop
    mov.w   .LpipelineOffset,r1
    add     r9,r1
    mov.l   r8,@(16,r1)
    mov.l   r8,@(20,r1)
    mov.l   .LvsyncCount,r5
    mov.l   .Lrender,r4
    mov     r12,r6
    mov.l   .LgetInt,r1
    jsr     @r1
    nop
    mov.w   .LdisplayOffset,r1
    mov     r9,r2
    add     r1,r2
    mov     r0,r1
    add     #-1,r1
    mov.l   r1,@(44,r2)
    mov.l   @(44,r2),r1
    mov.l   r1,@(40,r2)
    mov.l   .LtextureAlign,r1
    mov.l   r1,@(20,r9)
    mov.l   .LvramSize,r1
    mov.l   r1,@(24,r9)
    mov.l   r1,@(28,r9)
    mov.l   r8,@(16,r2)
    mov.l   r8,@(12,r2)
    mov.l   r8,@(8,r2)
    mov     #3,r1
    mov.l   r1,@(36,r2)
    mov.w   .LinterruptOffset,r0
    mov.l   r12,@(r0,r9)
    mov.l   .LinitPlane,r1
    jsr     @r1
    nop

    /* Read the four per-bank TA allocation sizes, rounded down to 2 KiB. */
    mov.l   .LregionSize,r5
    mov.w   .LregionDefault,r6
    mov.l   .Lrender,r4
    mov.l   .LgetInt,r13
    jsr     @r13
    nop
    mov     r0,r11
    mov.l   .LobjListSize,r5
    mov.l   .LobjListDefault,r6
    mov.l   .Lrender,r4
    jsr     @r13
    nop
    mov     r0,r13
    mov.l   .LispSize,r5
    mov.l   .LparamDefault,r8
    mov.l   .Lrender,r4
    mov     r8,r6
    mov.l   .LgetInt,r1
    jsr     @r1
    nop
    mov     r0,r12
    mov.l   .LtspSize,r5
    mov.l   .Lrender,r4
    mov     r8,r6
    mov.l   .LgetInt,r1
    jsr     @r1
    nop
    mov     #11,r2
    mov     #-11,r1
    shld    r1,r11
    .irp reg,r13,r12,r0
    shld    r1,\reg
    shld    r2,\reg
    .endr
    add     #124,r9
    mov.l   r12,@(28,r9)
    mov.l   r0,@(32,r9)
    mov     r11,r5
    shld    r2,r5
    mov     r5,r6
    add     r13,r6
    mov     r6,r11
    add     r12,r11
    mov     #0,r2
    mov.l   .Ldevice,r1
    mov     r1,r10
    add     #112,r10
    mov.l   .LbankSize,r3
    mov     r1,r9
    add     #116,r9
    mov     r1,r8
    add     #120,r8
    mov     r1,r7
    add     #124,r7
    mov     r7,r4
    add     #20,r4
    mov     #1,r12
.LsetupBank:
    mov     r2,r0
    shll2   r0
    shll2   r0
    mul.l   r3,r2
    sts     macl,r1
    add     #0,r1
    mov.l   r1,@(r0,r10)
    sts     macl,r1
    add     r5,r1
    mov.l   r1,@(r0,r9)
    sts     macl,r1
    add     r6,r1
    mov.l   r1,@(r0,r8)
    sts     macl,r1
    add     r11,r1
    mov.l   r1,@(r0,r7)
    mov     r2,r0
    shll2   r0
    sts     macl,r1
    mov.l   .LbankEnd,r13
    sub     r1,r13
    mov     r13,r1
    mov.l   r1,@(r0,r4)
    add     #1,r2
    cmp/gt  r12,r2
    bf      .LsetupBank

    mov.l   .LrenderQueue,r2
    mov     #0,r9
    mov.l   r9,@(12,r2)
    mov.l   .Lsubmission,r3
    mov.l   r9,@(40,r3)
    mov.l   r9,@(20,r2)
    mov     #-1,r1
    mov.l   r1,@(24,r2)
    mov.l   r1,@(28,r2)
    mov.l   r1,@(32,r2)
    mov.l   r9,@(36,r2)
    mov.l   r9,@(40,r2)
    mov.l   r9,@(44,r2)
    mov.l   r9,@(52,r3)
    mov.l   r9,@(60,r3)
    mov     #1,r1
    mov.l   r1,@(56,r3)
    mov.l   .Lvertex,r11
    mov.l   .LvertexBase,r5
    mov.l   .LvertexDefault,r6
    mov.l   .LgetInt,r12
    mov     r11,r4
    jsr     @r12
    nop
    mov.l   .Ldevice,r13
    mov.l   .LvertexInfo,r8
    mov.l   r0,@(8,r8)
    mov.l   .LvertexSize,r5
    mov.l   .LbankSize,r6
    mov     r11,r4
    jsr     @r12
    nop
    mov.l   r0,@(12,r8)
    mov.l   .LrenderMode,r5
    mov.l   .Lrender,r4
    mov     #0,r6
    jsr     @r12
    nop
    mov     r13,r10
    add     #64,r10
    mov.l   r0,@(40,r10)
    mov.l   .Llimit0,r5
    mov.l   .Lrender,r4
    mov     #10,r6
    jsr     @r12
    nop
    mov.w   .LpipelineOffset,r1
    mov     r13,r8
    add     r1,r8
    mov.l   r0,@(44,r8)
    mov.l   .Llimit1,r5
    mov.l   .Lrender,r4
    mov     #10,r6
    jsr     @r12
    nop
    mov.l   r0,@(48,r8)
    mov.l   .Llimit2,r5
    mov.l   .Lrender,r4
    mov     #10,r6
    jsr     @r12
    nop
    mov.l   r0,@(52,r8)
    mov.w   .LdisplayOffset,r1
    add     r1,r13
    mov.l   r9,@(28,r13)
    mov     #1,r1
    mov.l   r1,@(32,r13)
    mov     #15,r1
    mov.l   r1,@(44,r10)
    mov.l   @(44,r10),r1
    mov.l   r1,@(44,r10)
    mov.l   r9,@(32,r8)
    mov.l   r9,@(36,r8)
    mov.l   .LinitState,r1
    jsr     @r1
    nop
    mov.l   .LinitRenderer,r1
    jsr     @r1
    nop
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.LdriverSize:        .short 0x4f4
.LbufferTable:       .short 0x4bc
.LfirstList:         .short 0x1f0
.LpipelineOffset:    .short 0x1fc
.LdisplayOffset:     .short 0x1bc
.LinterruptOffset:   .short 0x2ac
.LregionDefault:     .short 0x6000
.Lresource:          .long _kmiHardwareResource
.Ldevice:            .long _kmiDeviceExtension
.Lclear:             .long _memset
.LversionInfo:       .long _kmiDeviceExtension+0x4f4
.LversionString:     .long _kmiHardwareResource-0x270
.LinitCallback:      .long _kmiInitCallback
.LvsyncCount:        .long KM_RENDER_PROFILE+8
.Lrender:            .long KM_RENDER_PROFILE
.LgetInt:            .long FUN_8c2150c0
.LtextureAlign:      .long 0x10000
.LvramSize:          .long 0x800000
.LinitPlane:         .long _kmiInitializeBackGroundPlane
.LregionSize:        .long KM_RENDER_PROFILE+20
.LobjListSize:       .long KM_RENDER_PROFILE+32
.LobjListDefault:    .long 0x7a000
.LispSize:           .long KM_RENDER_PROFILE+44
.LparamDefault:      .long 0x180000
.LtspSize:           .long KM_RENDER_PROFILE+60
.LbankSize:          .long 0x400000
.LbankEnd:           .long 0x7d0000
.LrenderQueue:       .long _kmiDeviceExtension+0x33c
.Lsubmission:        .long _kmiDeviceExtension+0x3fc
.Lvertex:            .long KM_RENDER_PROFILE+76
.LvertexBase:        .long KM_RENDER_PROFILE+92
.LvertexDefault:     .long 0xacc00000
.LvertexInfo:        .long _kmiDeviceExtension+0x43c
.LvertexSize:        .long KM_RENDER_PROFILE+104
.LrenderMode:        .long KM_RENDER_PROFILE+116
.Llimit0:            .long KM_RENDER_PROFILE+132
.Llimit1:            .long KM_RENDER_PROFILE+148
.Llimit2:            .long KM_RENDER_PROFILE+164
.LinitState:         .long KM_INIT_STATE
.LinitRenderer:      .long KM_INIT_RENDERER
    .balign 32
    .size kmiInitializeDriver,.-kmiInitializeDriver

    .section .text.kmiReleaseHardware,"ax",@progbits
    .align 5
    .type kmiReleaseHardware,@function
kmiReleaseHardware:
    mov.l   r8,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   .LhwResource,r8
    mov.l   @r8,r1
    tst     r1,r1
    bt      .LreleaseDone
    mov.l   .Lshutdown,r1
    jsr     @r1
    nop
    mov     #0,r1
    mov.l   r1,@r8
.LreleaseDone:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r8
    rts
    nop
    .align 2
.LhwResource:        .long _kmiHardwareResource
.Lshutdown:          .long KM_RELEASE
    .balign 32
    .size kmiReleaseHardware,.-kmiReleaseHardware

    .section .text.kmiInitializeHardware,"ax",@progbits
    .align 5
    .type kmiInitializeHardware,@function
kmiInitializeHardware:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    .irp fn,Pvr,Registers,Ta,Framebuffer,Interrupts,Enable
    mov.l   .Lhw\fn,r1
    jsr     @r1
    nop
    .endr
    mov.l   .LhwBuffers,r2
    mov.l   .LhwDefault,r1
    mov.l   r1,@(32,r2)
    mov     r2,r1
    mov     #0,r3
    mov.l   r3,@(36,r1)
    mov.l   r3,@(40,r1)
    mov.l   r3,@(44,r1)
    add     #-8,r15
    mov.l   .LhwAllocation,r1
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
    mov.l   r3,@(4,r15)
    mov.l   .LhwEnvironment,r1
    shld    r2,r4
    jsr     @r1
    nop
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LhwPvr:             .long KM_INIT_PVR
.LhwRegisters:       .long FUN_8c2151a0
.LhwTa:              .long KM_INIT_TA
.LhwFramebuffer:     .long FUN_8c2115e0
.LhwInterrupts:      .long FUN_8c2165e0
.LhwEnable:          .long KM_ENABLE_PVR
.LhwBuffers:         .long _kmiDeviceExtension+0x43c
.LhwDefault:         .long 0x100000
.LhwAllocation:      .long _kmiDeviceExtension+64
.LhwEnvironment:     .long FUN_8c219f40
    .balign 32
    .size kmiInitializeHardware,.-kmiInitializeHardware

#endif
