#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.pdtmr,"ax",@progbits
    .align 5

    /* Each VMU has a pending time buffer, user parameter and completion callback. */
    .macro timer_request port, buffer, callback, param, numbers, slots
    mov.l   \numbers,r1
    mov     r1,r0
    mov.b   @(r0,\port),r1
    extu.b  r1,r1
    mov     #12,r2
    mul.l   r2,r1
    sts     macl,r0
    mov.l   \slots,r1
    mov     r0,r2
    add     r1,r2
    mov.l   \buffer,@(r0,r1)
    mov.l   \param,@(4,r2)
    mov.l   \callback,@(8,r2)
    .endm

    .macro timer_result callback, param, error, done
    cmp/pz  r0
    mov     #0,r0
    bt      \error
    mov     #-1,r0
\error:
    cmp/pz  r0
    bt      \done
    tst     \callback,\callback
    bt      \done
    mov     r0,r4
    mov     \param,r5
    jsr     @\callback
    nop
\done:
    mov     #0,r0
    .endm

    .global _pdTmrSetTime
    .type _pdTmrSetTime,@function
_pdTmrSetTime:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r11,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    add     #-8,r15
    mov     r15,r14
    mov     r4,r9
    mov     r5,r8
    mov     r6,r10
    mov     r7,r11
    timer_request r9,r8,r10,r11,.LsetNumbers,.LsetSlots
    mov.l   .LsetReady,r1
    jsr     @r1
    nop
    tst     r0,r0
    bf      .LencodeTime
    mov     #-2,r0
    bra     .LsetResult
    nop

.LencodeTime:
    /* Little-endian year, month, day, hour, minute, second, mapped weekday. */
    mov     r14,r2
    mov.b   @r8,r1
    mov.b   r1,@r14
    add     #1,r2
    mov     r8,r3
    mov.w   @r3+,r1
    shlr8   r1
    mov.b   r1,@r2
    add     #1,r2
    mov.b   @r3,r1
    mov.b   r1,@r2
    add     #1,r2
    .irp field,3,4,5,6
    mov     r8,r1
    add     #\field,r1
    mov.b   @r1,r1
    mov.b   r1,@r2
    add     #1,r2
    .endr
    mov.l   .LsetWeek,r3
    mov     r8,r1
    add     #7,r1
    mov.b   @r1,r0
    and     #7,r0
    mov.b   @(r0,r3),r1
    mov.b   r1,@r2
    add     #-16,r15
    mov     #0,r1
    mov.l   r1,@r15
    mov.l   r14,@(4,r15)
    mov     #2,r1
    mov.l   r1,@(8,r15)
    mov.l   .LsetCallback,r1
    mov.l   r1,@(12,r15)
    mov.l   .LwriteBlock,r1
    mov     r9,r4
    mov     #8,r5
    mov     #0,r6
    mov     #0,r7
    jsr     @r1
    nop
    add     #16,r15
    timer_result r10,r11,.LsetResult,.LsetDone
    add     #8,r14
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r11
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
    .align 2
.LsetNumbers:
    .long   _pdgTmrNo
.LsetSlots:
    .long   _pdgTmr
.LsetReady:
    .long   _pdTmrIsReady
.LsetWeek:
    .long   _pdgWeekTblSet
.LsetCallback:
    .long   _pdTmrSetTimeCallback
.LwriteBlock:
    .long   _kdSetBlockWriteEx
    .size _pdTmrSetTime,.-_pdTmrSetTime

    .align 5
    .global _pdTmrGetTimeCallback
    .type _pdTmrGetTimeCallback,@function
_pdTmrGetTimeCallback:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r0
    mov.l   .LreadNumbers,r1
    mov.b   @(r0,r1),r1
    extu.b  r1,r1
    mov     #12,r2
    mul.l   r2,r1
    sts     macl,r2
    mov.l   .LreadSlots,r1
    mov     r2,r5
    add     r1,r5
    mov.l   @r7,r0
    and     #4,r0
    tst     r0,r0
    bt      .LreadError
    mov     r6,r1
    add     #4,r1
    mov.b   @r1,r1
    mov     r1,r0
    cmp/eq  #8,r0
    bt      .LdecodeTime
.LreadError:
    mov     #-2,r4
    bra     .Lnotify
    nop
.LdecodeTime:
    mov.l   @(8,r6),r6
    add     #8,r6
    mov.l   @r5,r3
    mov     r6,r1
    add     #1,r1
    mov.b   @r1,r2
    extu.b  r2,r2
    shll8   r2
    mov.b   @r6,r1
    extu.b  r1,r1
    add     r2,r1
    mov.w   r1,@r3
    .irp field,2,3,4,5,6
    mov.l   @r5,r1
    add     #\field,r1
    mov     r6,r2
    add     #\field,r2
    mov.b   @r2,r2
    mov.b   r2,@r1
    .endr

    /* The SDK caps February at 29 here, independently of the year. */
    mov.l   @r5,r2
    mov     r2,r1
    add     #2,r1
    mov.b   @r1,r1
    mov     r1,r0
    cmp/eq  #2,r0
    bf      .Lweekday
    add     #3,r2
    mov.b   @r2,r1
    extu.b  r1,r1
    mov     #29,r3
    cmp/hi  r3,r1
    bf      .Lweekday
    mov.b   r3,@r2
.Lweekday:
    mov.l   @r5,r2
    add     #7,r2
    mov.l   .LgetWeek,r3
    mov     r6,r1
    add     #7,r1
    mov.b   @r1,r0
    and     #7,r0
    mov.b   @(r0,r3),r1
    mov.b   r1,@r2
    mov     #0,r4
.Lnotify:
    mov.l   @(8,r5),r1
    tst     r1,r1
    bt      .LreadDone
    mov.l   @(4,r5),r5
    jsr     @r1
    nop
.LreadDone:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LreadNumbers:
    .long   _pdgTmrNo
.LreadSlots:
    .long   _pdgTmr
.LgetWeek:
    .long   _pdgWeekTblGet
    .size _pdTmrGetTimeCallback,.-_pdTmrGetTimeCallback

    .align 5
    .global _pdTmrGetTime
    .type _pdTmrGetTime,@function
_pdTmrGetTime:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r8
    mov     r6,r9
    mov     r7,r10
    timer_request r8,r5,r9,r10,.LgetNumbers,.LgetSlots
    mov.l   .LgetReady,r1
    jsr     @r1
    nop
    tst     r0,r0
    bf      .LrequestTime
    mov     #-2,r0
    bra     .LgetResult
    nop
.LrequestTime:
    add     #-8,r15
    mov     #0,r1
    mov.l   r1,@r15
    mov.l   .LgetCallback,r1
    mov.l   r1,@(4,r15)
    mov.l   .LreadBlock,r1
    mov     r8,r4
    mov     #8,r5
    mov     #0,r6
    mov     #0,r7
    jsr     @r1
    nop
    add     #8,r15
    timer_result r9,r10,.LgetResult,.LgetDone
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LgetNumbers:
    .long   _pdgTmrNo
.LgetSlots:
    .long   _pdgTmr
.LgetReady:
    .long   _pdTmrIsReady
.LgetCallback:
    .long   _pdTmrGetTimeCallback
.LreadBlock:
    .long   _kdSetBlockReadEx
    .size _pdTmrGetTime,.-_pdTmrGetTime
    .balign 32, 0

#endif
