#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.kdcommand,"ax",@progbits
    .align 5
    .global _kdSetCallback
    .type _kdSetCallback,@function
_kdSetCallback:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     r4,r2
    add     r4,r2
    mov.l   .Lstate,r1
    mov.l   @r1,r1
    mov.w   .LcallbackBank,r0
    mov.l   @(r0,r1),r1
    add     r1,r2
    mov     #12,r1
    mul.l   r1,r2
    sts     macl,r0
    mov.l   .Lcallbacks,r2
    mov     r0,r1
    add     r2,r1
    mov.l   r5,@(8,r1)
    mov.l   r6,@(4,r1)
    mov.l   r4,@(r0,r2)
    mov     #0,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.LcallbackBank:
    .short  0x0fc0
.Lstate:
    .long   _mpdrvState
.Lcallbacks:
    .long   _kdCallbacks
    .size _kdSetCallback,.-_kdSetCallback

    /* The callback follows the driver's arguments, including any stack words. */
    .macro kd_request name, driver, args
    .align 5
    .global _\name
    .type _\name,@function
_\name:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
.if \args < 4
    mov.l   r10,@-r15
.endif
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r9
.if \args == 1
    mov     r5,r10
.elseif \args == 2
    mov     r6,r10
.elseif \args == 3
    mov     r7,r10
.endif
    mov.l   .Lsemaphore\@,r1
    mov.l   @r1,r1
    tas.b   @r1
    movt    r1
    tst     r1,r1
    bf      .Lsubmit\@
    mov.l   .Ldebug\@,r1
    mov.l   .Lbusy\@,r4
    jsr     @r1
    nop
    mov     #-2,r0
    bra     .Lreturn\@
    nop
    .align 5
.Lsubmit\@:
.if \args > 4
    add     #-(\args-4)*4,r15
    mov.l   @(16,r14),r1
    mov.l   r1,@r15
.endif
.if \args == 7
    mov.l   @(20,r14),r1
    mov.l   r1,@(4,r15)
    mov.l   @(24,r14),r1
    mov.l   r1,@(8,r15)
.endif
    mov.l   .Ldriver\@,r1
    mov     r9,r4
    jsr     @r1
    nop
    mov     r0,r8
.if \args > 4
    add     #(\args-4)*4,r15
.endif
    cmp/pl  r8
    bf      .Lunlock\@
    mov.l   .LsetCallback\@,r1
    mov     r9,r4
.if \args < 4
    mov     r10,r5
.else
    mov.l   @(\args*4,r14),r5
.endif
    mov     r8,r6
    jsr     @r1
    nop
.Lunlock\@:
    mov.l   .Lsemaphore\@,r1
    mov.l   @r1,r2
    mov     #0,r1
    mov.b   r1,@r2
    mov.l   .Lstate\@,r1
    mov.l   @r1,r1
    mov.w   .LpollDriver\@,r0
    mov.l   @(r0,r1),r1
    tst     r1,r1
    bt      .Ldone\@
    mov.l   .Lreceive\@,r1
    jsr     @r1
    nop
.Ldone\@:
    mov     r8,r0
.Lreturn\@:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
.if \args < 4
    mov.l   @r15+,r10
.endif
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LpollDriver\@:
    .short  0x10e8
    .align 2
.Lsemaphore\@:
    .long   _mpSemaphoreAddress
.Ldebug\@:
    .long   _mpdrv_dpf
.Lbusy\@:
    .long   _kdBusyMessage
.Ldriver\@:
    .long   _mpdrv_set_\driver\()_ns
.LsetCallback\@:
    .long   _kdSetCallback
.Lstate\@:
    .long   _mpdrvState
.Lreceive\@:
    .long   _kdRecvFrame
    .size _\name,.-_\name
    .endm

    kd_request kdSetDeviceRequestEx, dreq, 1
    kd_request kdSetAllStatusRequestEx, allstatreq, 1
    kd_request kdSetDeviceResetEx, dreset, 1
    kd_request kdSetDeviceKillEx, dkill, 1
    kd_request kdSetGetConditionEx, getcond, 2
    kd_request kdSetGetMediaInfoEx, getminfo, 3
    kd_request kdSetBlockReadEx, bread, 5
    kd_request kdSetBlockWriteEx, bwrite, 7
    kd_request kdSetGetLastErrorEx, getlerr, 5
    kd_request kdSetARControlEx, arctrl, 2
    kd_request kdSetFT4ControlEx, ft4ctrl, 2
    kd_request kdSetSetConditionEx, setcond, 4
    .balign 32, 0

#endif
