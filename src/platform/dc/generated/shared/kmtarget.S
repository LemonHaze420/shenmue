#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_TEXTURE_END _DAT_8c23d2a8
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_TEXTURE_END _DAT_0c230930
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_TEXTURE_END _DAT_8c23bee8
#else
#define KM_TEXTURE_END _DAT_8c2395a8
#endif

    .macro enterRender
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    .endm

    .macro leaveRender
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
    .endm

    .macro flipVertex prefix
    mov.l   .L\prefix\()Buffer,r1
    mov.l   .L\prefix\()Flip,r2
    mov.l   @r1,r4
    jsr     @r2
    nop
    .endm

    /* Poll the pipeline stage until completion or its VSync limit. */
    .macro waitStage state,callback,queue,flag,stage,limit
.Lpoll\@:
    mov.l   @(\stage,\state),r1
    tst     r1,r1
    bt      .Lready\@
    mov.l   @(52,\callback),r4
    mov.l   @(48,\callback),r1
    jsr     @r1
    nop
    mov.l   @(56,\queue),r2
    mov.l   @(\limit,\state),r1
    cmp/hi  r1,r2
    bf      .Lpoll\@
    mov     #1,\flag
.Lready\@:
    tst     \flag,\flag
    .endm

    .macro waitRender prefix
    mov     #0,r1
    mov.l   r1,@(56,r2)
    mov     #0,r8
    mov.l   .L\prefix\()Pipeline,r10
    mov.l   .L\prefix\()Callbacks,r9
    mov     r2,r11
    waitStage r10,r9,r11,r8,16,44
    .endm

    /* Indirect submission stores the bank index on the stack. The direct
       and reset paths keep the index in r11. */
    .macro bankAddress prefix,source,offset,reg,onStack,base
    .if \onStack
    mov     #72,r0
    mov.l   @(r0,r14),\source
    mul.l   r10,\source
    .else
    mul.l   r10,r11
    .endif
    sts     macl,r0
    .if \offset == 0
    .if \base
    mov.w   .L\prefix\()BankOffset,r1
    .if \base == 2
    mov     r13,r8
    .endif
    add     r1,r8
    .else
    mov.l   .L\prefix\()Banks,r8
    .endif
    .endif
    .if \offset == 8
    add     #8,r8
    mov.l   @(r0,r8),r5
    .else
    mov     r8,r1
    add     #\offset,r1
    mov.l   @(r0,r1),r5
    .endif
    mov.w   .L\prefix\()\reg,r4
    jsr     @r9
    nop
    .endm

    .macro selectBank prefix,onStack,base
    mov.l   .L\prefix\()Write,r9
    mov     #8,r4
    .if \base == 2
    mov     r1,r5
    .elseif \base == 0
    mov     #1,r5
    .endif
    jsr     @r9
    nop
    mov     #8,r4
    mov     #0,r5
    jsr     @r9
    nop
    mov     #32,r10
    bankAddress \prefix,r1,0,ListBase,\onStack,\base
    bankAddress \prefix,r2,4,ListEnd,\onStack,\base
    bankAddress \prefix,r3,12,ParamBase,\onStack,\base
    bankAddress \prefix,r0,16,ParamEnd,\onStack,\base
    bankAddress \prefix,r1,8,ListStart,\onStack,\base
    mov.w   .L\prefix\()InitList,r8
    mov.l   .L\prefix\()InitFlag,r5
    mov     r8,r4
    jsr     @r9
    nop
    mov.l   .L\prefix\()Read,r1
    mov     r8,r4
    jsr     @r1
    nop
    .endm

    .macro bankRegisters prefix
.L\prefix\()ListBase:   .short 0x124
.L\prefix\()ListEnd:    .short 0x12c
.L\prefix\()ParamBase:  .short 0x128
.L\prefix\()ParamEnd:   .short 0x130
.L\prefix\()ListStart:  .short 0x164
.L\prefix\()InitList:   .short 0x144
    .endm

    .macro textureClip prefix
    mov.l   .L\prefix\()Clip,r1
    mov     #0,r4
    mov     #0,r5
    jsr     @r1
    nop
    mov.l   .L\prefix\()Target,r4
    mov.l   .L\prefix\()X,r3
    mov.l   @(60,r3),r1
    mov.l   r1,@(12,r4)
    mov.l   .L\prefix\()Y,r2
    mov.l   @(0,r2),r1
    mov.l   r1,@(16,r4)
    mov.l   r9,@(60,r3)
    mov.l   r8,@(0,r2)
    mov.l   .L\prefix\()Draw,r1
    jsr     @r1
    nop
    .endm

    .section .text.kmRenderTexture,"ax",@progbits
    .align 5
    .global kmRenderTexture
    .type kmRenderTexture,@function
kmRenderTexture:
    enterRender
    add     #-80,r15
    mov     r15,r14
    mov     #64,r0
    mov.l   r4,@(r0,r14)
    mov     r14,r5
    add     #32,r5
    mov.l   .Lpolygon,r1
    mov.l   r1,@(32,r14)
    mov     #0,r2
    mov.l   r2,@(4,r5)
    mov.l   .LtextureControl,r1
    mov.l   r1,@(8,r5)
    mov.l   r2,@(12,r5)
    mov     #-1,r1
    mov.l   r1,@(16,r5)
    mov.l   r1,@(20,r5)
    mov.l   r1,@(24,r5)
    mov.l   r1,@(28,r5)
    mov.l   .Ldevice,r3
    mov.l   .Lqueue,r1
    mov.l   @(12,r1),r0
    cmp/eq  #1,r0
    bf      .Lstart
    mov.l   .Lqacr,r1
    mov     #16,r2
    mov.l   r2,@r1
    add     #4,r1
    mov.l   r2,@r1
    mov.l   @(32,r14),r2
    mov.l   .Lmask,r1
    and     r1,r2
    mov.w   .Lsubmission,r1
    add     r3,r1
    mov.l   @(44,r1),r0
    and     #7,r0
    shll16  r0
    shll8   r0
    or      r0,r2
    mov.l   r2,@(32,r14)
    mov.l   @(44,r1),r2
    mov.l   .Lcurrent,r1
    mov.l   @r1,r1
    mov     r2,r0
    shll2   r0
    mov.l   @(r0,r1),r8
    mov.l   .LaddressMask,r1
    and     r1,r8
    mov.l   .LstoreQueue,r1
    or      r1,r8
    mov.l   .Lcopy,r1
    mov     r8,r4
    mov     #32,r6
    jsr     @r1
    nop
    pref    @r8
.Lstart:
    mov.l   .Lenter,r1
    mov     #64,r0
    mov.l   @(r0,r14),r4
    jsr     @r1
    nop
    mov     r0,r8
    tst     r8,r8
    bt      .Lstride
    flipVertex start
    mov     r8,r0
    bra     .Lreturn
    nop
    .align 5
.Lstride:
    mov     #64,r0
    mov.l   @(r0,r14),r3
    mov.l   @(24,r3),r0
    and     #16,r0
    tst     r0,r0
    bt      .LfromWidth
    mov.l   .Lread,r1
    mov.w   .LstrideRegister,r4
    jsr     @r1
    nop
    mov.l   .Ltarget,r2
    mov     r0,r1
    shll2   r1
    add     r1,r1
    extu.b  r1,r1
    bra     .LsetStride
    nop
    .align 5
.LfromWidth:
    mov.l   .Ltarget,r2
    mov     #64,r0
    mov.l   @(r0,r14),r0
    mov.l   @(12,r0),r1
    shlr2   r1
.LsetStride:
    mov.l   r1,@(4,r2)
    mov.l   .Ltarget,r3
    mov     #64,r0
    mov.l   @(r0,r14),r2
    mov.l   @(28,r2),r1
    mov.l   .LrenderFlag,r2
    or      r2,r1
    mov.l   r1,@(8,r3)
    mov.l   .Lqueue,r3
    mov.l   @(36,r3),r1
    mov     #76,r0
    mov.l   r1,@(r0,r14)
    mov     #64,r1
    add     r14,r1
    mov.l   @(12,r1),r0
    and     #1,r0
    mov.l   r0,@(8,r1)
    mov.l   @(12,r1),r2
    shll2   r2
    mov.l   .Lsources,r1
    mov     r2,r12
    add     r1,r12
    mov.l   .Lsizes,r1
    mov     r2,r11
    add     r1,r11
    mov.l   @(12,r3),r1
    tst     r1,r1
    bf      .Llists
    mov.l   r1,@(56,r3)
    mov     #0,r8
    mov.l   .Lpipeline,r10
    mov.l   .Lcallbacks,r9
    mov     r3,r13
    waitStage r10,r9,r13,r8,20,48
    bt      .Llists
    mov.l   .Lrendering,r1
    mov     #0,r2
    mov.l   r2,@(0,r1)
    mov.l   .Lpipeline,r1
    mov.l   r2,@(20,r1)
    bra     .Ltimeout
    nop
.Lsubmission:        .short 0x3fc
.LstrideRegister:    .short 0xe4
    .align 2
.Lpolygon:           .long 0x80000000
.LtextureControl:    .long 0x00800400
.Ldevice:            .long _kmiDeviceExtension
.Lqueue:             .long _kmiDeviceExtension+0x33c
.Lqacr:              .long 0xff000038
.Lmask:              .long 0xf0ffffff
.Lcurrent:           .long _kmiCurrentVertexBuff
.LaddressMask:       .long 0x03ffffff
.LstoreQueue:        .long 0xe0000000
.Lcopy:              .long _kmiMemCopy4
.Lenter:             .long FUN_8c2090a0
.LstartBuffer:       .long _kmiGlobalWork-0x94
.LstartFlip:         .long FUN_8c20c080
.Lread:              .long FUN_8c217900
.Ltarget:            .long _kmiCurrentVertexBuff-0x18
.LrenderFlag:        .long 0x01000000
.Lsources:           .long _kmiDeviceExtension+0x384
.Lsizes:             .long _kmiDeviceExtension+0x3d4
.Lpipeline:          .long _kmiDeviceExtension+0x1fc
.Lcallbacks:         .long _kmiDeviceExtension+0x23c
.Lrendering:         .long _kmiDeviceExtension+0x37c
    .align 5

.Llists:
    mov     #76,r0
    mov.l   @(r0,r14),r0
    shll2   r0
    mov.l   .LlistState,r2
    mov     r2,r3
    add     #8,r3
    mov.l   .Lbase,r1
    mov.l   @r1,r7
    mov.l   @r7,r1
    mov.l   r1,@(r0,r3)
    add     #16,r3
    mov.l   @(4,r7),r1
    mov.l   r1,@(r0,r3)
    add     #16,r3
    mov.l   @(8,r7),r1
    mov.l   r1,@(r0,r3)
    add     #56,r2
    mov.l   @(12,r7),r1
    mov.l   r1,@(r0,r2)
    mov.l   .LlastSource,r2
    mov.l   @(16,r7),r1
    mov.l   r1,@(r0,r2)
    mov     #0,r9
    mov.l   .LlistCurrent,r13
.Llist:
    mov.l   @r13,r1
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r1),r1
    mov.l   @r12,r2
    sub     r2,r1
    mov     #-4,r2
    and     r2,r1
    mov.l   r1,@r11
    mov.l   .LlistQueue,r3
    mov.l   @(12,r3),r1
    tst     r1,r1
    bt      .LcheckActive
    mov.l   .LlistMode,r0
    mov.l   @(44,r0),r1
    cmp/eq  r1,r9
    bt      .LnextList
.LcheckActive:
    mov.l   .LlistDevice,r10
    mov     #1,r1
    shld    r9,r1
    mov.l   .LlistVertex,r3
    mov.l   @(48,r3),r2
    tst     r2,r1
    bt      .LnextList
    mov.l   @r13,r0
    mov     r9,r8
    shll2   r8
    mov.l   .LlistCopy,r1
    mov.l   @(r0,r8),r4
    mov.l   .LlistMarker,r5
    mov     #4,r6
    jsr     @r1
    nop
    mov.l   @r13,r0
    mov.l   @(r0,r8),r1
    add     #32,r1
    mov.l   r1,@(r0,r8)
    mov.w   .Llimit,r0
    mov.l   @r11,r2
    add     r10,r0
    mov.l   @(r0,r8),r1
    cmp/hi  r1,r2
    bf      .LnextList
    mov.l   .Lerror,r1
    mov     #2,r4
    jsr     @r1
    nop
.LnextList:
    add     #16,r11
    add     #16,r12
    add     #1,r9
    mov     #4,r1
    cmp/hi  r1,r9
    bf      .Llist
    mov.l   .LlistBackground,r1
    mov.l   @(60,r1),r12
    mov.l   .LlistQueue,r2
    waitRender list
    bt      .Lbegin
    mov.l   .LlistPipeline,r2
    mov     #0,r1
    mov.l   r1,@(20,r2)
.Ltimeout:
    flipVertex list
    mov     #-1,r0
    bra     .Lreturn
    nop
    .align 5
.Lbegin:
    mov.l   .LlistState,r1
    mov     #1,r5
    mov.l   r5,@(0,r1)
    mov.l   .LlistPipeline,r1
    mov.l   r5,@(20,r1)
    mov.l   .LlistDevice,r8
    mov.l   .LlistQueue,r1
    mov.l   @(12,r1),r1
    tst     r1,r1
    bf      .Lready
    selectBank list,1,1
.Lready:
    mov.l   .LlistQueue,r2
    waitRender list
    bt      .Lsubmit
    mov.l   .LlistState,r2
    mov     #0,r1
    mov.l   r1,@(0,r2)
    flipVertex list
    mov     #-2,r0
    bra     .Lreturn
    nop
    .align 5
.Lsubmit:
    mov.l   .LlistQueue,r2
    mov     #76,r0
    mov.l   @(r0,r14),r3
    mov.l   r3,@(44,r2)
    mov.l   .LlistVertex,r1
    mov.l   @(48,r1),r1
    mov.l   r1,@(48,r2)
    mov     #0,r1
    mov.l   r1,@(52,r2)
    mov.l   @(12,r2),r1
    tst     r1,r1
    bf      .LendQueue
    mov.l   .Lrequest,r1
    mov.w   .Lall,r4
    jsr     @r1
    nop
    bra     .Lclip
    nop
.Llimit:             .short 0x4c8
.LlistBankOffset:    .short 0x47c
    bankRegisters list
.Lall:               .short 0xff
    .align 2
.LlistState:         .long _kmiDeviceExtension+0x37c
.Lbase:              .long _kmiDeviceExtension-0x18
.LlastSource:        .long _kmiDeviceExtension+0x3c4
.LlistCurrent:       .long _kmiCurrentVertexBuff
.LlistQueue:         .long _kmiDeviceExtension+0x33c
.LlistMode:          .long _kmiDeviceExtension+0x3fc
.LlistDevice:        .long _kmiDeviceExtension
.LlistVertex:        .long _kmiDeviceExtension+0x43c
.LlistCopy:          .long _kmiMemCopy4
.LlistMarker:        .long KM_TEXTURE_END
.Lerror:             .long FUN_8c2114e0
.LlistBackground:    .long _kmiDeviceExtension+0x17c
.LlistPipeline:      .long _kmiDeviceExtension+0x1fc
.LlistCallbacks:     .long _kmiDeviceExtension+0x23c
.LlistBuffer:        .long _kmiGlobalWork-0x94
.LlistFlip:          .long FUN_8c20c080
.LlistWrite:         .long _kmiWriteRegister
.LlistInitFlag:      .long 0x80000000
.LlistRead:          .long FUN_8c217900
.Lrequest:           .long FUN_8c208b40
    .align 5

.LendQueue:
    mov.l   .LqueueControl,r1
    mov     #16,r2
    mov.l   r2,@r1
    add     #4,r1
    mov.l   r2,@r1
    mov.l   .Lmode,r1
    mov.l   @(44,r1),r2
    mov.l   .Lcursor,r1
    mov.l   @r1,r1
    mov     r2,r0
    shll2   r0
    mov.l   @(r0,r1),r8
    mov.l   .LqueueMask,r1
    and     r1,r8
    mov.l   .LqueueAddress,r1
    or      r1,r8
    mov.l   .LqueueEnd,r5
    mov.l   .LqueueCopy,r1
    mov     r8,r4
    mov     #4,r6
    jsr     @r1
    nop
    pref    @r8
    mov.l   .Lmode,r1
    mov.l   @(44,r1),r4
    mov.l   .LqueueRest,r1
    jsr     @r1
    nop

    /* Save the display clip rectangle and intersect it with the texture. */
.Lclip:
    mov.l   .LdrawX,r1
    mov.l   @(60,r1),r9
    mov.l   .LdrawY,r1
    mov.l   @(0,r1),r8
    mov.l   .Ldimensions,r6
    mov     #64,r0
    mov.l   @(r0,r14),r0
    mov.l   @(12,r0),r2
    mov.l   @(12,r6),r1
    cmp/hi  r1,r2
    bf      .LtextureWidth
    mov.l   @(12,r6),r6
    bra     .Lheight
    nop
.LtextureWidth:
    mov     #64,r0
    mov.l   @(r0,r14),r2
    mov.l   @(12,r2),r1
    mov     r1,r6
    add     #-1,r6
.Lheight:
    mov.l   .Ldimensions,r7
    mov     #64,r0
    mov.l   @(r0,r14),r3
    mov.l   @(16,r3),r2
    mov.l   @(16,r7),r1
    cmp/hi  r1,r2
    bf      .LtextureHeight
    mov.l   @(16,r7),r7
    bra     .Ldraw
    nop
.LtextureHeight:
    mov     #64,r0
    mov.l   @(r0,r14),r0
    mov.l   @(16,r0),r1
    mov     r1,r7
    add     #-1,r7
.Ldraw:
    textureClip draw
    mov.l   .Lbackground,r1
    mov.l   r12,@(60,r1)
    flipVertex draw
    mov.l   .LdrawQueue,r2
    mov.l   @(12,r2),r0
    cmp/eq  #1,r0
    bf      .Lfinish
    waitRender draw
    bt      .Lrestore
    mov.l   .LdrawState,r2
    mov     #0,r1
    mov.l   r1,@(0,r2)
    mov     #-3,r0
    bra     .Lreturn
    nop
.Lrestore:
    selectBank draw,1,0
.Lfinish:
    mov.l   .LdirectMode,r1
    mov     #0,r2
    mov.l   r2,@r1
    mov.l   .LdrawX,r1
    mov     #68,r0
    mov.l   @(r0,r14),r2
    mov.l   r2,@(12,r1)
    mov     #0,r0
.Lreturn:
    add     #80,r14
    leaveRender
    bankRegisters draw
    .align 2
.LqueueControl:      .long 0xff000038
.Lmode:              .long _kmiDeviceExtension+0x3fc
.Lcursor:            .long _kmiCurrentVertexBuff
.LqueueMask:         .long 0x03ffffff
.LqueueAddress:      .long 0xe0000000
.LqueueEnd:          .long KM_TEXTURE_END
.LqueueCopy:         .long _kmiMemCopy4
.LqueueRest:         .long FUN_8c208b40
.LdrawX:             .long _kmiDeviceExtension+0x27c
.LdrawY:             .long _kmiDeviceExtension+0x2bc
.Ldimensions:        .long _kmiDeviceExtension+64
.LdrawClip:          .long _kmSetPixelClipping
.LdrawTarget:        .long _kmiCurrentVertexBuff-0x18
.LdrawDraw:          .long FUN_8c208f20
.Lbackground:        .long _kmiDeviceExtension+0x17c
.LdrawBuffer:        .long _kmiGlobalWork-0x94
.LdrawFlip:          .long FUN_8c20c080
.LdrawQueue:         .long _kmiDeviceExtension+0x33c
.LdrawPipeline:      .long _kmiDeviceExtension+0x1fc
.LdrawCallbacks:     .long _kmiDeviceExtension+0x23c
.LdrawState:         .long _kmiDeviceExtension+0x37c
.LdrawWrite:         .long _kmiWriteRegister
.LdrawBanks:         .long _kmiDeviceExtension+0x47c
.LdrawInitFlag:      .long 0x80000000
.LdrawRead:          .long FUN_8c217900
.LdirectMode:        .long _kmiGlobalWork-0x90
    .balign 32
    .size kmRenderTexture,.-kmRenderTexture

    .section .text.kmRenderTextureDirect,"ax",@progbits
    .align 5
    .global kmRenderTextureDirect
    .type kmRenderTextureDirect,@function
kmRenderTextureDirect:
    enterRender
    mov     r15,r14
    mov     r4,r12
    mov.l   .LdirectStart,r1
    jsr     @r1
    nop
    mov     r0,r8
    tst     r8,r8
    bt      .LdirectSetup
    flipVertex direct
    mov     r8,r0
.LdirectExit:
    bra     .LdirectReturn
    nop
    .align 5
.LdirectSetup:
    mov.l   .LdirectTarget,r3
    mov.l   @(12,r12),r1
    shlr2   r1
    mov.l   r1,@(4,r3)
    mov.l   @(28,r12),r1
    mov.l   .LdirectFlag,r2
    or      r2,r1
    mov.l   r1,@(8,r3)
    mov.l   .LdirectQueue,r2
    mov.l   @(36,r2),r11
    mov     #0,r1
    mov.l   r1,@(56,r2)
    mov     #0,r10
    mov.l   .LdirectPipeline,r9
    mov.l   .LdirectCallbacks,r8
    mov     r2,r13
    waitStage r9,r8,r13,r10,20,48
    bf      .LdirectExit
    mov.l   .LdirectQueue,r1
    mov.l   r10,@(56,r1)
    mov.l   .LdirectPipeline,r9
    mov.l   .LdirectCallbacks,r8
    mov     r1,r13
    waitStage r9,r8,r13,r10,16,44
    bt      .LdirectClipRect
    mov.l   .LdirectPipeline,r2
    mov     #0,r1
    mov.l   r1,@(16,r2)
    bra     .LdirectReturn
    nop
.LdirectClipRect:
    mov.l   .LdirectState,r2
    mov     #1,r1
    mov.l   r1,@(0,r2)
    mov.l   .LdirectX,r1
    mov.l   @(60,r1),r9
    mov.l   .LdirectY,r1
    mov.l   @(0,r1),r8
    mov.l   .LdirectDimensions,r1
    mov.l   @(12,r12),r6
    mov.l   @(12,r1),r1
    cmp/hi  r1,r6
    bf      .LdirectHeight
    mov.l   .LdirectDimensions,r1
    mov.l   @(12,r1),r6
.LdirectHeight:
    mov.l   .LdirectDimensions,r1
    mov.l   @(16,r12),r7
    mov.l   @(16,r1),r1
    cmp/hi  r1,r7
    bf      .LdirectSubmit
    mov.l   .LdirectDimensions,r1
    mov.l   @(16,r1),r7
.LdirectSubmit:
    textureClip direct
    mov.l   .LdirectQueue,r2
    mov     #0,r1
    mov.l   r1,@(56,r2)
    mov     #0,r10
    mov.l   .LdirectPipeline,r9
    mov.l   .LdirectCallbacks,r8
    mov     r2,r12
    waitStage r9,r8,r12,r10,16,44
    bt      .LdirectRestore
    mov.l   .LdirectState,r2
    mov     #0,r1
    mov.l   r1,@(0,r2)
    bra     .LdirectReturn
    nop
.LdirectRestore:
    mov     #1,r1
    and     r1,r11
    selectBank direct,0,0
    mov.l   .LdirectQueue,r2
    mov     #0,r1
    mov.l   r1,@(52,r2)
    mov.l   .LdirectVertex,r1
    mov.l   @(48,r1),r1
    mov.l   r1,@(48,r2)
    mov.l   @(36,r2),r1
    mov.l   r1,@(44,r2)
    mov.l   .LdirectPipeline,r1
    mov     #1,r3
    mov.l   r3,@(20,r1)
    mov.l   .LdirectState,r1
    mov.l   r3,@(4,r1)
    mov.l   @(36,r2),r1
    mov     r1,r0
    shll2   r0
    add     #20,r2
    mov     #2,r1
    mov.l   r1,@(r0,r2)
    mov     #0,r0
.LdirectReturn:
    leaveRender
    bankRegisters direct
.LdirectStart:       .long FUN_8c2090a0
.LdirectBuffer:      .long _kmiGlobalWork-0x94
.LdirectFlip:        .long FUN_8c20c080
.LdirectTarget:      .long _kmiCurrentVertexBuff-0x18
.LdirectFlag:        .long 0x01000000
.LdirectQueue:       .long _kmiDeviceExtension+0x33c
.LdirectPipeline:    .long _kmiDeviceExtension+0x1fc
.LdirectCallbacks:   .long _kmiDeviceExtension+0x23c
.LdirectState:       .long _kmiDeviceExtension+0x37c
.LdirectX:           .long _kmiDeviceExtension+0x27c
.LdirectY:           .long _kmiDeviceExtension+0x2bc
.LdirectDimensions:  .long _kmiDeviceExtension+64
.LdirectClip:        .long _kmSetPixelClipping
.LdirectDraw:        .long FUN_8c208f20
.LdirectWrite:       .long _kmiWriteRegister
.LdirectBanks:       .long _kmiDeviceExtension+0x47c
.LdirectInitFlag:    .long 0x80000000
.LdirectRead:        .long FUN_8c217900
.LdirectVertex:      .long _kmiDeviceExtension+0x43c
    .balign 32
    .size kmRenderTextureDirect,.-kmRenderTextureDirect

    .section .text.kmSetFramebufferTexture,"ax",@progbits
    .align 5
    .global kmSetFramebufferTexture
    .type kmSetFramebufferTexture,@function
kmSetFramebufferTexture:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .LframeDevice,r1
    mov.l   @(32,r1),r0
    cmp/eq  #1,r0
    bf      .LframeWidth
    mov.w   .Lwidth640,r7
    bra     .LfullHeight
    nop
.LframeWidth:
    mov.l   .LframeDevice,r1
    mov.l   @(36,r1),r0
    and     #16,r0
    tst     r0,r0
    mov.w   .Lwidth320,r7
    bt      .LframeHeight
    mov.w   .Lwidth640,r7
.LframeHeight:
    mov.l   .LframeDevice,r1
    mov.l   @(36,r1),r0
    and     #32,r0
    tst     r0,r0
    mov.w   .Lheight240,r3
    bt      .Lformat
.LfullHeight:
    mov.w   .Lheight480,r3
.Lformat:
    mov.l   .LframeDevice,r1
    mov.l   @(40,r1),r2
    mov     #5,r1
    cmp/hi  r1,r2
    bt      .Lunsupported
    mova    .Lformats,r0
    mov.b   @(r0,r2),r1
    braf    r1
    nop
.Lformats:
    .byte   .Lrgb565-.Lformats
    .byte   .Lrgb555-.Lformats
    .byte   .Lunsupported-.Lformats
    .byte   .Lrgb555-.Lformats
    .byte   .Lunsupported-.Lformats
    .byte   .Lunsupported-.Lformats
.Lrgb565:
    mov     #1,r1
    mov.l   r1,@(4,r4)
    mov.l   .Lrgb565Flag,r1
    mov.l   r1,@(8,r4)
    bra     .Ldescriptor
    nop
    .align 5
.Lrgb555:
    mov     #1,r1
    mov.l   r1,@(4,r4)
    mov     #0,r1
    mov.l   r1,@(8,r4)
    bra     .Ldescriptor
    nop
    .align 5
.Lunsupported:
    mov     #4,r0
    bra     .LframeReturn
    nop
.Ldescriptor:
    mov     #2,r1
    mov.l   r1,@r4
    mov.w   .Ldimension,r1
    mov.l   r1,@(12,r4)
    mov.l   r1,@(16,r4)
    mul.l   r3,r7
    sts     macl,r1
    add     r1,r1
    mov.l   r1,@(20,r4)
    mov     #16,r1
    mov.l   r1,@(24,r4)
    mov.l   .LframeIndex,r1
    mov.l   @r1,r1
    mov     r1,r0
    shll2   r0
    mov.l   .LframeAddresses,r1
    mov.l   @(r0,r1),r1
    shll2   r1
    add     r1,r1
    mov.l   r1,@(28,r4)
    mov     #0,r0
.LframeReturn:
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.Lwidth640:          .short 640
.Lwidth320:          .short 320
.Lheight240:         .short 240
.Lheight480:         .short 480
.Ldimension:         .short 1024
    .align 2
.LframeDevice:       .long _kmiDeviceExtension
.Lrgb565Flag:        .long 0x08000000
.LframeIndex:        .long _kmiGlobalWork-0x94
.LframeAddresses:    .long _kmiDeviceExtension+0x338
    .balign 32
    .size kmSetFramebufferTexture,.-kmSetFramebufferTexture

    .section .text.kmResetPointer,"ax",@progbits
    .align 2
    .global kmResetPointer
    .type kmResetPointer,@function
kmResetPointer:
    enterRender
    mov     r15,r14
    mov.l   .LresetDevice,r13
    mov.l   .LresetQueue,r12
    mov.l   @(12,r12),r1
    mov     r1,r0
    cmp/eq  #1,r0
    bf      .LresetFlipBuffer
    mov.l   @(36,r12),r0
    mov     #1,r11
    and     r0,r11
    selectBank reset,0,2
    mov     #0,r1
    mov.l   r1,@(52,r12)
    mov.w   .LactiveLists,r0
    mov.l   @(r0,r13),r1
    mov.l   r1,@(48,r12)
.LresetFlipBuffer:
    flipVertex reset
    leaveRender
.LresetBankOffset:   .short 0x47c
    bankRegisters reset
.LactiveLists:       .short 0x46c
.LresetDevice:       .long _kmiDeviceExtension
.LresetQueue:        .long _kmiDeviceExtension+0x33c
.LresetWrite:        .long _kmiWriteRegister
.LresetInitFlag:     .long 0x80000000
.LresetRead:         .long FUN_8c217900
.LresetBuffer:       .long _kmiGlobalWork-0x94
.LresetFlip:         .long FUN_8c20c080
    .size kmResetPointer,.-kmResetPointer

#endif
