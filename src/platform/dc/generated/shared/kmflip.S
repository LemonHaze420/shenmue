#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_END_MARKER _DAT_8c23d2a0
#define KM_START_DMA FUN_8c214b80
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_END_MARKER _DAT_0c230928
#define KM_START_DMA FUN_0c20aa20
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_END_MARKER _DAT_8c23bee0
#define KM_START_DMA FUN_8c214800
#else
#define KM_END_MARKER _DAT_8c2395a0
#define KM_START_DMA FUN_8c215d80
#endif

    .section .text.kmFlipFrameBuffer,"ax",@progbits
    .align 5
    .global kmFlipFrameBuffer
    .type kmFlipFrameBuffer,@function
kmFlipFrameBuffer:
    .irp reg,r8,r9,r10,r11,r12,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    add     #-4,r15
    mov     r15,r14
    mov.l   .Ldirect,r1
    mov.l   @r1,r1
    tst     r1,r1
    bf      .LcheckFlip
    mov.l   .Lqueue,r3
    mov.l   @(12,r3),r1
    tst     r1,r1
    bf      .Lsubmit
    mov.l   @(36,r3),r1
    mov     r1,r0
    shll2   r0
    mov     r3,r2
    add     #20,r2
    mov     #1,r1
    mov.l   r1,@(r0,r2)
    mov.l   r1,@(60,r3)
.LcheckFlip:
    bra     .Lwait
    nop
.Lsubmit:
    mov.l   .Lmetrics,r6
    mov     r6,r2
    add     #64,r2
    mov.l   .Ltimer,r1
    mov.l   @r1,r1
    mov.l   r1,@(8,r2)
    mov.l   .Lqueue,r2
    mov.l   @(36,r2),r11
    mov.l   r11,@(44,r2)
    mov.l   .Lpipeline,r1
    mov     #1,r7
    mov.l   r7,@(20,r1)
    mov     #0,r3
    mov.l   r3,@(52,r2)
    mov.l   .Lvertex,r1
    mov.l   @(48,r1),r1
    mov.l   r1,@(48,r2)
    mov.l   r7,@(60,r2)
    mov.l   r3,@(4,r6)
    mov     r11,r0
    shll2   r0
    add     #20,r2
    mov     #2,r1
    mov.l   r1,@(r0,r2)
    mov.l   .LsubmitMode,r1
    mov.l   @(40,r1),r0
    and     #32,r0
    tst     r0,r0
    bt      .Ldma

    /* The store queue path submits the final list marker directly. */
    mov.l   .Lqacr,r1
    mov     #16,r2
    mov.l   r2,@r1
    add     #4,r1
    mov.l   r2,@r1
    mov.l   .LstoreQueue,r8
    mov.l   .Lmarker,r5
    mov.l   .Lcopy,r1
    mov     r8,r4
    mov     #4,r6
    jsr     @r1
    nop
    pref    @r8
    mov.l   .LsubmitMode,r1
    mov.l   @(44,r1),r4
    mov.l   .LrestDma,r1
    jsr     @r1
    nop
    bra     .Lwait
    nop
    .align 5
.Ltimeout:
    mov     #1,r11
    bra     .Lretry
    nop
    .align 5
.Ldma:
    mov.l   .Lqueue,r3
    mov.l   @(36,r3),r1
    shll2   r1
    mov.l   .Lsources,r2
    mov     r1,r9
    add     r2,r9
    mov.l   @(36,r3),r1
    shll2   r1
    mov.l   .Lsizes,r2
    mov     r1,r8
    add     r2,r8
    mov.l   .LsubmitMode,r2
    mov.l   @(44,r2),r1
    shll2   r1
    shll2   r1
    add     r1,r8
    mov.l   @(44,r2),r1
    shll2   r1
    shll2   r1
    add     r1,r9
    mov     r14,r10
    mov.l   .LstartDma,r12
    mov.w   .Lbusy,r11
.LtryDma:
    add     #-4,r15
    mov.l   @r9,r5
    mov.l   @r8,r6
    add     #32,r6
    mov.l   r10,@r15
    mov.l   .LtaInput,r4
    mov     #16,r7
    jsr     @r12
    nop
    add     #4,r15
    cmp/eq  r11,r0
    bt      .LtryDma
    mov.l   .LsubmitMode,r1
    mov.l   @(44,r1),r4
    mov.l   .LrestDma,r1
    jsr     @r1
    nop

    /* Let the VSync callback drain the pending flip, with a bounded retry. */
.Lwait:
    mov.l   .Lqueue,r1
    mov     #0,r2
    mov.l   r2,@(56,r1)
    mov     #0,r11
    mov.l   @(60,r1),r1
    tst     r1,r1
    bt      .Lretry
    mov.l   .Lcallbacks,r10
    mov.l   .Lqueue,r9
    mov.l   .Lpipeline,r8
.LwaitForFlip:
    mov.l   @(52,r10),r4
    mov.l   @(48,r10),r1
    jsr     @r1
    nop
    mov.l   @(48,r8),r2
    mov.l   @(44,r8),r1
    add     r1,r2
    add     #1,r2
    mov.l   @(56,r9),r1
    cmp/hi  r2,r1
    bt      .Ltimeout
    mov.l   @(60,r9),r1
    tst     r1,r1
    bf      .LwaitForFlip
.Lretry:
    tst     r11,r11
    bt      .LnextFrame
    mov.l   .Lpipeline,r1
    mov     #0,r2
    mov.l   r2,@(16,r1)
    mov.l   .Lqueue,r1
    mov.l   r2,@(56,r1)
    mov     #0,r11
    mov     r1,r9
    mov.l   .Lcallbacks,r8
    mov     #20,r10
.LretryFlip:
    mov.l   @(60,r9),r1
    tst     r1,r1
    bt      .LcheckRetry
    mov.l   @(52,r8),r4
    mov.l   @(48,r8),r1
    jsr     @r1
    nop
    mov.l   @(56,r9),r1
    cmp/hi  r10,r1
    bf      .LretryFlip
    mov     #1,r11
.LcheckRetry:
    tst     r11,r11
    bt      .LnextFrame
    mov.l   .Lerror,r1
    mov     #4,r4
    jsr     @r1
    nop
.LnextFrame:
    mov.l   .Lqueue,r2
    mov.l   @(36,r2),r1
    add     #1,r1
    mov.l   r1,@(36,r2)
    mov.l   @(36,r2),r0
    and     #3,r0
    mov.l   r0,@(36,r2)
    mov.l   @(36,r2),r1
    mov     r1,r0
    shll2   r0
    mov     r2,r3
    add     #20,r3
    mov     #0,r1
    mov.l   r1,@(r0,r3)
    mov.l   @(12,r2),r0
    cmp/eq  #1,r0
    bt      .LsetBank
    mov.l   .Ldirect,r1
    mov.l   @r1,r0
    cmp/eq  #1,r0
    bf      .Ldone

    /* Reset the TA and select object-list and parameter-buffer addresses. */
.LsetBank:
    mov.l   .Lqueue,r12
    mov.l   @(36,r12),r0
    mov     #1,r11
    and     r0,r11
    mov.l   .Lwrite,r9
    mov     #8,r4
    mov     #1,r5
    jsr     @r9
    nop
    mov     #8,r4
    mov     #0,r5
    jsr     @r9
    nop
    mov     #32,r10
    .macro writeBank offset,reg
    mul.l   r10,r11
    sts     macl,r0
    .if \offset == 0
    mov.l   .Lbanks,r8
    .endif
    mov     r8,r1
    add     #\offset,r1
    mov.l   @(r0,r1),r5
    mov.w   \reg,r4
    jsr     @r9
    nop
    .endm
    writeBank 0,.LlistBase
    writeBank 4,.LlistEnd
    writeBank 12,.LparamBase
    writeBank 16,.LparamEnd
    mul.l   r10,r11
    sts     macl,r0
    add     #8,r8
    mov.l   @(r0,r8),r5
    mov.w   .LlistStart,r4
    jsr     @r9
    nop
    mov.w   .LinitList,r8
    mov.l   .LinitFlag,r5
    mov     r8,r4
    jsr     @r9
    nop
    mov.l   .Lread,r1
    mov     r8,r4
    jsr     @r1
    nop
    mov     #0,r1
    mov.l   r1,@(52,r12)
    mov.l   .Ldevice,r8
    mov.l   .Lvertex,r1
    mov.l   @(48,r1),r1
    mov.l   r1,@(48,r12)
    mov.l   .Ldirect,r1
    mov.l   @r1,r1
    tst     r1,r1
    bt      .Ldone
    mov.l   @(36,r12),r1
    mov.l   r1,@(44,r12)
    mov.l   @(36,r12),r1
    mov     r1,r0
    shll2   r0
    mov     r12,r2
    add     #20,r2
    mov     #2,r1
    mov.l   r1,@(r0,r2)
    mov.w   .Lpending,r0
    mov     #1,r2
    mov.l   r2,@(r0,r8)
    mov.w   .Lflip,r0
    mov.l   r2,@(r0,r8)
.Ldone:
    mov     #0,r0
    add     #4,r14
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.Lbusy:              .short 0x100
.LlistBase:          .short 0x124
.LlistEnd:           .short 0x12c
.LparamBase:         .short 0x128
.LparamEnd:          .short 0x130
.LlistStart:         .short 0x164
.LinitList:          .short 0x144
.Lpending:           .short 0x210
.Lflip:              .short 0x380
    .align 2
.Ldirect:            .long _kmiGlobalWork-0x90
.Lqueue:             .long _kmiDeviceExtension+0x33c
.Lmetrics:           .long _kmiDeviceExtension+0x508
.Ltimer:             .long 0xffd8000c
.Lpipeline:          .long _kmiDeviceExtension+0x1fc
.Lvertex:            .long _kmiDeviceExtension+0x43c
.LsubmitMode:        .long _kmiDeviceExtension+0x3fc
.Lqacr:              .long 0xff000038
.LstoreQueue:        .long 0xe0000000
.Lmarker:            .long KM_END_MARKER
.Lcopy:              .long _kmiMemCopy4
.LrestDma:           .long FUN_8c208b40
.Lsources:           .long _kmiDeviceExtension+0x384
.Lsizes:             .long _kmiDeviceExtension+0x3d4
.LstartDma:          .long KM_START_DMA
.LtaInput:           .long 0x10000000
.Lcallbacks:         .long _kmiDeviceExtension+0x23c
.Lerror:             .long FUN_8c2114e0
.Lwrite:             .long _kmiWriteRegister
.Lbanks:             .long _kmiDeviceExtension+0x47c
.LinitFlag:          .long 0x80000000
.Lread:              .long FUN_8c217900
.Ldevice:            .long _kmiDeviceExtension
    .balign 32
    .size kmFlipFrameBuffer,.-kmFlipFrameBuffer

#endif
