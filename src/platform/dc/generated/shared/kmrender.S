#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_END_MARKER _DAT_8c23d2a0
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_END_MARKER _DAT_0c230928
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_END_MARKER _DAT_8c23bee0
#else
#define KM_END_MARKER _DAT_8c2395a0
#endif

    /* Record a list's byte count and append the end marker. */
    .macro endList sizes,current,marker,copy=
    mov     r9,r8
    shll2   r8
    mov     \sizes,r0
    mov.l   @(r0,r8),r3
    mov.l   @\current,r2
    mov     r14,r0
    mov.l   @(r0,r8),r1
    mov     r8,r0
    mov.l   @(r0,r2),r2
    mov.l   @r1,r1
    sub     r1,r2
    mov     #-4,r1
    and     r1,r2
    mov.l   r2,@r3
    mov.l   @\current,r0
    .ifnb \copy
    mov.l   \copy,r1
    .endif
    mov.l   @(r0,r8),r4
    mov.l   \marker,r5
    .ifnb \copy
    jsr     @r1
    .else
    jsr     @r12
    .endif
    nop
    mov.l   @\current,r0
    mov.l   @(r0,r8),r1
    add     #32,r1
    mov.l   r1,@(r0,r8)
    .endm

    .macro checkList peak,limit,device,next
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r10),r1
    mov.l   \peak,r3
    mov.l   @r1,r2
    mov.l   @(r0,r3),r1
    cmp/hi  r1,r2
    bf      .LwithinPeak\@
    mov.l   r2,@(r0,r3)
.LwithinPeak\@:
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r10),r2
    mov.w   \limit,r1
    add     \device,r1
    mov.l   @r2,r2
    mov.l   @(r0,r1),r1
    cmp/hi  r1,r2
    bf      \next
    .endm

    /* Overflow recovery replaces each active list with a dummy polygon. */
    .macro dummyList mask,marker
    mov.l   @(40,r14),r1
    and     \mask,r1
    mov     r9,r2
    shll16  r2
    shll8   r2
    or      r2,r1
    mov.l   r1,@(40,r14)
    mov     r9,r8
    shll2   r8
    mov     r14,r0
    mov.l   @(r0,r8),r1
    mov.l   @r1,r4
    mov     r14,r5
    add     #40,r5
    mov     #32,r6
    jsr     @r11
    nop
    mov     r14,r0
    mov.l   @(r0,r8),r1
    mov.l   @r1,r4
    add     #32,r4
    mov.l   \marker,r5
    mov     #4,r6
    jsr     @r11
    nop
    mov     r10,r0
    mov.l   @(r0,r8),r2
    mov     #32,r1
    .endm

    .macro zeroSize
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r10),r2
    mov     #0,r1
    .endm

    .section .text.kmRender,"ax",@progbits
    .align 5
    .global kmRender
    .type kmRender,@function
kmRender:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    add     #-72,r15
    mov     r15,r14
    mov     r14,r2
    add     #40,r2
    mov.l   .Lpolygon,r1
    mov.l   r1,@(40,r14)
    mov     #0,r3
    mov.l   r3,@(4,r2)
    mov.l   .LtextureControl,r1
    mov.l   r1,@(8,r2)
    mov.l   r3,@(12,r2)
    mov     #-1,r1
    mov.l   r1,@(16,r2)
    mov.l   r1,@(20,r2)
    mov.l   r1,@(24,r2)
    mov.l   r1,@(28,r2)
    mov.l   .Ldevice,r2
    mov.l   @(8,r2),r0
    and     #64,r0
    tst     r0,r0
    bt      .Lframe
    mov.w   .Lopaque,r0
    mov.l   @(r0,r2),r1
    tst     r1,r1
    bt      .Lframe
    add     #8,r0
    mov.l   @(r0,r2),r1
    tst     r1,r1
    bt      .Lframe
    mov.w   .Lsort,r0
    mov.l   @(r0,r2),r1
    tst     r1,r1
    bt      .Lframe
    mov.l   .LsetOpaque,r1
    jsr     @r1
    nop

    /* Resolve the five start and size slots for the current frame. */
.Lframe:
    mov.l   .Lqueue,r7
    mov.l   @(36,r7),r2
    shll2   r2
    mov.l   .Lsource0,r1
    add     r2,r1
    mov.l   r1,@r14
    .irp n,1,2,3,4
    mov.l   .Lsource\n,r1
    add     r2,r1
    mov.l   r1,@(4*\n,r14)
    .endr
    mov     r14,r3
    add     #20,r3
    mov.l   .Lsize0,r1
    add     r2,r1
    mov.l   r1,@(20,r14)
    .irp n,1,2,3
    mov.l   .Lsize\n,r1
    add     r2,r1
    mov.l   r1,@(4*\n,r3)
    .endr
    mov.l   .Lsize4,r1
    add     r1,r2
    mov.l   r2,@(16,r3)
    mov.l   @r14,r3
    mov.l   .Lbase,r2
    mov.l   @r2,r1
    mov.l   @r1,r1
    mov.l   r1,@r3
    .irp offset,4,8,12,16
    mov.l   @(\offset,r14),r3
    mov.l   @r2,r1
    mov.l   @(\offset,r1),r1
    mov.l   r1,@r3
    .endr
    mov.l   @(12,r7),r1
    tst     r1,r1
    bt      .Lbuffered
    bra     .LlowLatency
    nop
.Lbuffered:
    mov     #0,r9
    mov     #4,r6
    mov.l   .Lvertex,r13
    mov     r14,r11
    add     #20,r11
    mov.l   .Lcurrent,r10
    mov.l   .Lcopy,r12
.LendActive:
    mov     #1,r1
    shld    r9,r1
    mov.l   @(48,r13),r2
    tst     r2,r1
    bt      .LnextActive
    endList r11,r10,.Lmarker
.LnextActive:
    add     #1,r9
    mov     #4,r6
    cmp/gt  r6,r9
    bf      .LendActive
    mov     #0,r9
    mov.l   .Lvertex,r5
    mov     #1,r6
    mov     r14,r3
    add     #20,r3
    mov     #4,r7
.LclearInactive:
    mov     r6,r2
    shld    r9,r2
    mov.l   @(48,r5),r1
    and     r1,r2
    tst     r2,r2
    bf      .LnextInactive
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r3),r1
    mov.l   r2,@r1
.LnextInactive:
    add     #1,r9
    cmp/gt  r7,r9
    bf      .LclearInactive
    mov     #0,r9
    mov.l   .Ldevice,r6
    mov.l   .Lvertex,r7
    mov     r14,r10
    add     #20,r10
.LcheckActive:
    mov     #1,r2
    shld    r9,r2
    mov.l   @(48,r7),r1
    tst     r1,r2
    bt      .Lchecked
    checkList .Lpeak,.Llimit,r6,.Lchecked
    mov     #0,r9
    mov.l   .Lvertex,r13
    mov.l   .Lmask,r12
    mov.l   .Lcopy,r11
.Lfallback:
    mov     #1,r2
    shld    r9,r2
    mov.l   @(48,r13),r1
    tst     r1,r2
    bt      .LnextFallback
    dummyList r12,.Lmarker
    mov.l   r1,@r2
.LnextFallback:
    add     #1,r9
    mov     #4,r1
    cmp/gt  r1,r9
    bf      .Lfallback
    bra     .Loverflow
    nop
    .align 5
.Lchecked:
    add     #1,r9
    mov     #4,r1
    cmp/gt  r1,r9
    bf      .LcheckActive
    bra     .Lfinish
    nop
.Lopaque:            .short 0x4b4
.Lsort:              .short 0x1c8
.Llimit:             .short 0x4c8
    .align 2
.Lpolygon:           .long 0x80000000
.LtextureControl:    .long 0x00800400
.Ldevice:            .long _kmiDeviceExtension
.LsetOpaque:         .long FUN_8c208900
.Lqueue:             .long _kmiDeviceExtension+0x33c
    .irp n,0,1,2,3,4
.Lsource\n:          .long _kmiDeviceExtension+0x384+16*\n
    .endr
    .irp n,0,1,2,3,4
.Lsize\n:            .long _kmiDeviceExtension+0x3d4+16*\n
    .endr
.Lbase:              .long _kmiDeviceExtension-0x18
.Lvertex:            .long _kmiDeviceExtension+0x43c
.Lcurrent:           .long _kmiCurrentVertexBuff
.Lcopy:              .long _kmiMemCopy4
.Lmarker:            .long KM_END_MARKER
.Lpeak:              .long _kmiDeviceExtension+0x534
.Lmask:              .long 0xf0ffffff
    .align 5

    /* A store queue list is already being sent to the TA. Finish the rest. */
.LlowLatency:
    mov.l   .Lsubmission,r1
    mov.l   @(40,r1),r0
    and     #32,r0
    tst     r0,r0
    bf      .LqueueMode
    bra     .Ldma
    nop
.LqueueMode:
    mov     #0,r9
    mov     #4,r6
    mov.l   .LqueueDevice,r12
    mov.l   .LqueueVertex,r13
    mov     r14,r10
    add     #20,r10
    mov.l   .LqueueCurrent,r11
.LqueueLoop:
    mov.w   .LdirectIndex,r0
    mov.l   @(r0,r12),r1
    cmp/eq  r1,r9
    bt      .LqueueNext
    mov     #1,r1
    shld    r9,r1
    mov.l   @(48,r13),r2
    tst     r2,r1
    bt      .LqueueInactive
    endList r10,r11,.LqueueMarker,.LqueueCopy
    mov     r10,r0
    mov.l   @(r0,r8),r1
    mov.l   .LqueuePeak,r3
    mov.l   @r1,r2
    mov     r3,r0
    mov.l   @(r0,r8),r1
    cmp/hi  r1,r2
    bf      .LqueueLimitCheck
    mov.l   r2,@(r0,r8)
.LqueueLimitCheck:
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r10),r2
    mov.w   .LqueueLimit,r1
    add     r12,r1
    mov.l   @r2,r2
    mov.l   @(r0,r1),r1
    cmp/hi  r1,r2
    bf      .LqueueNext
    mov     #0,r9
    mov.l   .Lsubmission,r13
    mov.l   .LqueueVertex,r12
    mov.l   .LqueueCopy,r11
    mov     r14,r10
    add     #20,r10
.LqueueFallback:
    mov.l   @(44,r13),r1
    cmp/eq  r1,r9
    bt      .Lempty
    mov     #1,r1
    shld    r9,r1
    mov.l   @(48,r12),r2
    tst     r2,r1
    bt      .Lempty
    mov.l   .LqueueMask,r2
    dummyList r2,.LqueueMarker
    bra     .LstoreSize
    nop
    .align 5
.Lempty:
    zeroSize
.LstoreSize:
    mov.l   r1,@r2
    add     #1,r9
    mov     #4,r1
    cmp/gt  r1,r9
    bf      .LqueueFallback
    mov.l   .LqueueError,r1
    mov     #2,r4
    jsr     @r1
    nop
    bra     .LdirectList
    nop
    .align 5
.LqueueInactive:
    zeroSize
    mov.l   r1,@r2
.LqueueNext:
    add     #1,r9
    mov     #4,r6
    cmp/gt  r6,r9
    bt      .LdirectList
    bra     .LqueueLoop
    nop
.LdirectList:
    mov.l   .Lsubmission,r3
    mov.l   @(44,r3),r2
    mov.l   .LqueueCurrent,r1
    mov.l   @r1,r7
    shll2   r2
    mov.l   @(44,r3),r1
    mov     r1,r0
    shll2   r0
    mov.l   @(r0,r14),r1
    mov     r2,r0
    mov.l   @(r0,r7),r2
    mov.l   @r1,r1
    cmp/eq  r1,r2
    bf      .LdirectDone
    mov.l   .Lqacr,r1
    mov     #16,r2
    mov.l   r2,@r1
    add     #4,r1
    mov.l   r2,@r1
    mov     r14,r5
    add     #40,r5
    mov.l   @(40,r14),r1
    mov.l   .LqueueMask,r2
    and     r2,r1
    mov.l   @(44,r3),r0
    and     #7,r0
    shll16  r0
    shll8   r0
    or      r0,r1
    mov.l   r1,@(40,r14)
    mov.l   @(44,r3),r1
    mov     r1,r0
    shll2   r0
    mov.l   @(r0,r7),r8
    mov.l   .LaddressMask,r1
    and     r1,r8
    mov.l   .LstoreQueue,r1
    or      r1,r8
    mov.l   .LqueueCopy,r1
    mov     r8,r4
    mov     #32,r6
    jsr     @r1
    nop
    pref    @r8
.LdirectDone:
    bra     .Lfinish
    nop
.LdirectIndex:       .short 0x428
.LqueueLimit:        .short 0x4c8
    .align 2
.Lsubmission:        .long _kmiDeviceExtension+0x3fc
.LqueueDevice:       .long _kmiDeviceExtension
.LqueueVertex:       .long _kmiDeviceExtension+0x43c
.LqueueCurrent:      .long _kmiCurrentVertexBuff
.LqueueCopy:         .long _kmiMemCopy4
.LqueueMarker:       .long KM_END_MARKER
.LqueuePeak:         .long _kmiDeviceExtension+0x534
.LqueueMask:         .long 0xf0ffffff
.LqueueError:        .long FUN_8c2114e0
.Lqacr:              .long 0xff000038
.LaddressMask:       .long 0x03ffffff
.LstoreQueue:        .long 0xe0000000
    .align 5

.Ldma:
    mov.l   .Lflush,r1
    jsr     @r1
    nop
    mov     #0,r9
    mov     #4,r6
    mov     r14,r10
    add     #20,r10
    mov.l   .LdmaCurrent,r11
    mov.l   .LdmaDevice,r13
    mov.l   .LdmaVertex,r12
.LdmaLoop:
    endList r10,r11,.LdmaMarker,.LdmaCopy
    mov     #1,r2
    shld    r9,r2
    mov.l   @(48,r12),r1
    and     r1,r2
    tst     r2,r2
    bf      .LdmaActive
    mov     r10,r0
    mov.l   @(r0,r8),r1
    mov.l   r2,@r1
.LdmaActive:
    mov     #1,r2
    shld    r9,r2
    mov.l   @(48,r12),r1
    tst     r1,r2
    bt      .LdmaNext
    checkList .LdmaPeak,.LdmaLimit,r13,.LdmaNext
    mov     #0,r9
    mov.l   .LdmaVertex,r13
    mov.l   .LdmaMask,r12
    mov.l   .LdmaCopy,r11
    mov     r14,r10
    add     #20,r10
.LdmaFallback:
    mov     #1,r2
    shld    r9,r2
    mov.l   @(48,r13),r1
    tst     r1,r2
    bt      .LdmaEmpty
    dummyList r12,.LdmaMarker
    bra     .LdmaSize
    nop
    .align 5
.LdmaEmpty:
    zeroSize
.LdmaSize:
    mov.l   r1,@r2
    add     #1,r9
    mov     #4,r1
    cmp/gt  r1,r9
    bf      .LdmaFallback
.Loverflow:
    mov.l   .Lerror,r1
    mov     #2,r4
    jsr     @r1
    nop
    bra     .Lfinish
    nop
    .align 5
.LdmaNext:
    add     #1,r9
    mov     #4,r6
    cmp/gt  r6,r9
    bt      .Lfinish
    bra     .LdmaLoop
    nop
.Lfinish:
    mov.l   .Ldirect,r2
    mov     #0,r1
    mov.l   r1,@r2
    mov.l   .LfinishTexture,r1
    jsr     @r1
    nop
    mov.l   .Lbuffer,r1
    mov.l   .LflipVertex,r2
    mov.l   @r1,r4
    jsr     @r2
    nop
    mov     #0,r0
    add     #72,r14
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.LdmaLimit:          .short 0x4c8
    .align 2
.Lflush:             .long FUN_8c20c1e0
.LdmaCurrent:        .long _kmiCurrentVertexBuff
.LdmaDevice:         .long _kmiDeviceExtension
.LdmaVertex:         .long _kmiDeviceExtension+0x43c
.LdmaCopy:           .long _kmiMemCopy4
.LdmaMarker:         .long KM_END_MARKER
.LdmaPeak:           .long _kmiDeviceExtension+0x534
.LdmaMask:           .long 0xf0ffffff
.Lerror:             .long FUN_8c2114e0
.Ldirect:            .long _kmiGlobalWork-0x90
.LfinishTexture:     .long FUN_8c208f00
.Lbuffer:            .long _kmiGlobalWork-0x94
.LflipVertex:        .long FUN_8c20c080
    .balign 32
    .size kmRender,.-kmRender

    .section .text.kmRenderDirect,"ax",@progbits
    .align 5
    .global kmRenderDirect
    .type kmRenderDirect,@function
kmRenderDirect:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .LdirectQueue,r1
    mov     #1,r3
    mov.l   r3,@(60,r1)
    mov.l   .LdirectState,r2
    mov     #0,r1
    mov.l   r1,@(4,r2)
    mov.l   .LdirectFlag,r1
    mov.l   r3,@r1
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LdirectQueue:       .long _kmiDeviceExtension+0x33c
.LdirectState:       .long _kmiDeviceExtension+0x37c
.LdirectFlag:        .long _kmiGlobalWork-0x90
    .balign 32
    .size kmRenderDirect,.-kmRenderDirect

#endif
