#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.kmSetHSyncLine,"ax",@progbits
    .align 5
    .global _kmSetHSyncLine
    .type _kmSetHSyncLine,@function
_kmSetHSyncLine:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   .Ldevice,r3
    mov     r3,r1
    add     #64,r1
    mov.l   @(32,r1),r2
    mov.l   @(24,r1),r1
    add     r1,r2
    mov.l   @(36,r3),r0
    and     #1,r0
    tst     r0,r0
    bf      .Lprogressive
    mov.l   @(36,r3),r0
    tst     #44,r0
    bt      .Lprogressive
    mov.w   .LtotalOffset,r0
    mov.l   @(r0,r3),r1
    mov     r1,r3
    shlr16  r3
    shlr    r3
    bra     .Linterlace
    nop
.Lprogressive:
    mov.l   .Ltiming,r1
    mov.l   @(56,r1),r1
    mov     r1,r3
    shlr16  r3
.Linterlace:
    mov.l   .Ldevice,r1
    mov.l   @(36,r1),r0
    and     #1,r0
    tst     r0,r0
    bf      .Ladjust
    mov.l   .Ldevice,r1
    mov.l   @(36,r1),r0
    and     #32,r0
    tst     r0,r0
    bt      .Ladjust
    mov     r4,r1
    shll    r1
    subc    r1,r1
    sub     r1,r4
    mov     r4,r1
    shar    r4
.Ladjust:
    add     r2,r4
    cmp/pz  r4
    bt      .Lupper
    add     r3,r4
.Lupper:
    cmp/gt  r3,r4
    bf      .Llower
    mov     r3,r4
.Llower:
    cmp/pz  r4
    bt      .LwriteLine
    mov     #0,r4
.LwriteLine:
    mov.w   .LlineMask,r1
    and     r1,r4
    mov.l   .Ltiming,r2
    mov.l   @(44,r2),r5
    mov.l   .Lpreserve,r1
    and     r1,r5
    or      r4,r5
    mov.l   r5,@(44,r2)
    mov.l   .Lwrite,r1
    mov.w   .LhblankInterrupt,r4
    jsr     @r1
    nop
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
.LtotalOffset:       .short 0x2f4
.LlineMask:          .short 0x3ff
.LhblankInterrupt:   .short 0xc8
.Ldevice:            .long _kmiDeviceExtension
.Ltiming:            .long _kmiDeviceExtension+0x2bc
.Lpreserve:          .long 0x03ff0000
.Lwrite:             .long _kmiWriteRegister
    .balign 32
    .size _kmSetHSyncLine,.-_kmSetHSyncLine

    .section .text.kmGetCurrentScanline,"ax",@progbits
    .align 5
    .global _kmGetCurrentScanline
    .type _kmGetCurrentScanline,@function
_kmGetCurrentScanline:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r9
    mov.l   .LscanDevice,r1
    mov.l   @(8,r1),r0
    and     #2,r0
    tst     r0,r0
    bt      .LnoStatus
    mov.l   .Lread,r1
    mov.w   .Lstatus,r4
    jsr     @r1
    nop
    mov     r0,r8
    mov.w   .LscanMask,r1
    mov     r8,r7
    and     r1,r7
    bra     .Lfield
    nop
    .align 5
.LnoStatus:
    mov     #0,r7
.Lfield:
    fldi1   fr2
    mov.l   .LscanDevice,r3
    mov     r3,r1
    add     #64,r1
    mov.l   @(32,r1),r2
    mov.l   @(24,r1),r1
    add     r1,r2
    mov.l   @(36,r3),r0
    and     #1,r0
    tst     r0,r0
    bt      .Ltv
    mov.w   .Lheight480,r5
    bra     .Ltotal
    nop
.Ltv:
    mov.l   .LscanDevice,r1
    mov.l   @(36,r1),r0
    and     #1,r0
    tst     r0,r0
    bf      .LshortFrame
    mov.l   @(36,r1),r0
    tst     #44,r0
    bt      .LshortFrame
    mov.l   @(36,r1),r0
    and     #32,r0
    tst     r0,r0
    bt      .Lhalf
    mov.w   .Lheight480,r5
    fldi1   fr2
    add     r2,r2
    bra     .Ltotal
    nop
    .align 5
.Lhalf:
    add     r2,r2
    mova    .LhalfScale,r0
    fmov    @r0,fr2
.LshortFrame:
    mov.w   .Lheight240,r5
.Ltotal:
    mov.l   .LscanDevice,r3
    mov.l   .LscanTiming,r1
    mov.l   @(56,r1),r1
    mov     r1,r6
    shlr16  r6
    mov.l   @(36,r3),r0
    and     #1,r0
    tst     r0,r0
    bf      .Lscale
    mov.l   @(36,r3),r0
    tst     #44,r0
    bt      .Lscale
    mov.l   .LfieldFlag,r1
    tst     r1,r8
    bt      .Lscale
    add     #1,r7
.Lscale:
    sub     r2,r7
    lds     r7,fpul
    float   fpul,fr1
    fmul    fr2,fr1
    ftrc    fr1,fpul
    sts     fpul,r7
    cmp/gt  r5,r7
    bt      .Lwrap
    mov.l   r7,@r9
    bra     .Lreturn
    nop
.Lwrap:
    mov     r7,r1
    sub     r6,r1
    mov.l   r1,@r9
.Lreturn:
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.Lstatus:            .short 0x10c
.LscanMask:          .short 0x3ff
.Lheight480:         .short 480
.Lheight240:         .short 240
.LscanDevice:        .long _kmiDeviceExtension
.Lread:              .long FUN_8c217900
.LhalfScale:         .float 0.5
.LscanTiming:        .long _kmiDeviceExtension+0x2bc
.LfieldFlag:         .long 0x40000
    .balign 32
    .size _kmGetCurrentScanline,.-_kmGetCurrentScanline

    .section .text.kmGetGunTriggerPos,"ax",@progbits
    .align 5
    .global _kmGetGunTriggerPos
    .type _kmGetGunTriggerPos,@function
_kmGetGunTriggerPos:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r8
    mov     r5,r9
    mov.l   .LreadPosition,r1
    mov.w   .Lposition,r4
    jsr     @r1
    nop
    mov.w   .LcoordinateMask,r2
    mov     r0,r1
    and     r2,r1
    mov.l   r1,@r8
    mov     r0,r1
    shlr16  r1
    and     r2,r1
    mov.l   r1,@r9
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.Lposition:          .short 0xc4
.LcoordinateMask:    .short 0x3ff
    .align 2
.LreadPosition:      .long FUN_8c217900
    .size _kmGetGunTriggerPos,.-_kmGetGunTriggerPos

    .section .text.kmQueryFinishLastTextureDMA,"ax",@progbits
    .align 2
    .global _kmQueryFinishLastTextureDMA
    .type _kmQueryFinishLastTextureDMA,@function
_kmQueryFinishLastTextureDMA:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   .Ldma,r1
    mov.l   @(56,r1),r0
    cmp/eq  #1,r0
    bt      .Lfinished
    mov.l   .Ldma,r1
    mov.l   @(52,r1),r4
    mov.l   .Lquery,r1
    jsr     @r1
    nop
    cmp/eq  #1,r0
    bt      .Lfinished
    mov     #17,r0
    bra     .LdmaReturn
    nop
.Lfinished:
    mov     #0,r0
.LdmaReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.Ldma:               .long _kmiDeviceExtension+0x3fc
.Lquery:             .long FUN_8c214fa0
    .size _kmQueryFinishLastTextureDMA,.-_kmQueryFinishLastTextureDMA

#endif
