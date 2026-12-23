#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_CURRENT_OFFSET FUN_8c20c4c0
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_CURRENT_OFFSET FUN_0c202360
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_CURRENT_OFFSET FUN_8c20c140
#else
#define KM_CURRENT_OFFSET FUN_8c20d6c0
#endif

    .macro startSubmission
    .irp reg,r8,r9,r10,r11,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    mov     r15,r14
    .endm

    .macro finishSubmission
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
    .endm

    /* Each store queue writes a 32-byte line. Larger commands use both. */
    .macro flushQueues size
    pref    @r8
    mov     \size,r0
    cmp/eq  #64,r0
    bf      .Ldone\@
    mov     r8,r1
    add     #32,r1
    pref    @r1
.Ldone\@:
    .endm

    .macro submit prefix,size,src=
    mov.l   .L\prefix\()Qacr,r1
    mov     r8,r2
    shlr16  r2
    shlr8   r2
    mov.l   r2,@r1
    add     #4,r1
    mov.l   r2,@r1
    mov.l   .L\prefix\()Mask,r1
    and     r1,r8
    mov.l   .L\prefix\()Queue,r1
    or      r1,r8
    mov.l   .L\prefix\()Copy,r1
    mov     r8,r4
    .ifnb \src
    mov     \src,r5
    .endif
    mov     \size,r6
    jsr     @r1
    nop
    flushQueues \size
    .endm

    .macro queueAddresses prefix
.L\prefix\()Qacr:    .long 0xff000038
.L\prefix\()Mask:    .long 0x03ffffff
.L\prefix\()Queue:   .long 0xe0000000
.L\prefix\()Copy:    .long _kmyMemCopy
    .endm

    .section .text.kmStartVertexStrip,"ax",@progbits
    .align 5
    .global _kmStartVertexStrip
    .type _kmStartVertexStrip,@function
_kmStartVertexStrip:
    startSubmission
    mov     r4,r9
    mov.l   @(8,r9),r1
    mov.l   @r1,r11
    mov.l   @(4,r1),r10
    mov.l   @r9,r1
    mov     r11,r0
    shll2   r0
    mov.l   @(r0,r1),r8
    mov.l   @(4,r9),r5
    submit  strip,r10
    mov.l   @r9,r3
    mov     r11,r0
    shll2   r0
    mov     r10,r1
    shlr2   r1
    shll2   r1
    mov.l   @(r0,r3),r2
    add     r2,r1
    mov.l   r1,@(r0,r3)
    finishSubmission
    queueAddresses strip
    .balign 32
    .size _kmStartVertexStrip,.-_kmStartVertexStrip

    .section .text.kmSetVertex,"ax",@progbits
    .align 5
    .global _kmSetVertex
    .type _kmSetVertex,@function
_kmSetVertex:
    startSubmission
    mov     r4,r10
    mov     r7,r9
    mov.l   .LvertexState,r1
    mov.l   r6,@(8,r1)
    mov.l   @(8,r10),r1
    mov.l   @r1,r11
    mov.l   @r10,r1
    mov     r11,r0
    shll2   r0
    mov.l   @(r0,r1),r8
    submit  vertex,r9
    mov.l   @r10,r3
    mov     r11,r0
    shll2   r0
    mov     #-4,r1
    and     r9,r1
    mov.l   @(r0,r3),r2
    add     r2,r1
    mov.l   r1,@(r0,r3)
    finishSubmission
.LvertexState:       .long _kmiDeviceExtension-0x14
    queueAddresses vertex
    .balign 32
    .size _kmSetVertex,.-_kmSetVertex

    .macro advanceClip
    mov.l   @r10,r2
    mov     r12,r0
    shll2   r0
    mov.l   @(r0,r2),r1
    add     #32,r1
    mov.l   r1,@(r0,r2)
    .endm

    .section .text.kmSetUserClipping,"ax",@progbits
    .align 2
    .global _kmSetUserClipping
    .type _kmSetUserClipping,@function
_kmSetUserClipping:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    add     #-40,r15
    mov     r15,r14
    mov     r4,r10
    mov     r5,r12
    mov.l   r6,@(32,r14)
    mov.l   r7,@(36,r14)
    mov.l   .LcurrentOffset,r1
    mov     r12,r4
    jsr     @r1
    nop
    cmp/eq  #8,r0
    bt      .LclipRect

    /* Emit the dummy header and two dummy vertices before changing clip. */
    mov.l   @(4,r10),r1
    mov.l   @r1,r2
    mov     #32,r13
    mov     #1,r1
    and     r12,r1
    tst     r1,r1
    bt      .Lpolygon
    mov.l   .LdummyHeader,r3
    mov.l   .LheaderMask,r1
    and     r2,r1
    mov.l   .LmodifierHeader,r2
    bra     .Lheader
    nop
.Lpolygon:
    mov.l   .LdummyHeader,r3
    mov.l   .LheaderMask,r1
    and     r2,r1
    mov.l   .LpolyHeader,r2
.Lheader:
    or      r2,r1
    mov.l   r1,@r3
    mov.l   @r10,r1
    mov     r12,r0
    shll2   r0
    mov.l   @(r0,r1),r8
    mov.l   .LdummyHeader,r5
    submit  clip,r13
    advanceClip
    mov     #64,r13
    mov     #0,r11
    mov     r12,r9
    shll2   r9
.Ldummy:
    mov.l   @r10,r0
    mov.l   @(r0,r9),r8
    mov     r8,r2
    shlr16  r2
    shlr8   r2
    mov.l   .LclipQacr,r1
    mov.l   r2,@r1
    add     #4,r1
    mov.l   r2,@r1
    mov.l   .LclipMask,r1
    mov     r8,r2
    and     r1,r2
    mov.l   .LclipQueue,r1
    mov     r2,r8
    or      r1,r8
    mov     r8,r4
    mov.l   .LdummyVertex,r5
    mov     r13,r6
    mov.l   .LclipCopy,r2
    jsr     @r2
    nop
    flushQueues r13
    mov.l   @r10,r0
    mov.l   @(r0,r9),r1
    add     #64,r1
    mov.l   r1,@(r0,r9)
    add     #1,r11
    mov     #1,r1
    cmp/hi  r1,r11
    bf      .Ldummy
.LclipRect:
    mov     #32,r13
    mov.l   .LclipCommand,r1
    mov.l   r1,@r14
    mov.l   @(32,r14),r1
    mov.l   r1,@(16,r14)
    mov.l   @(36,r14),r2
    mov.l   r2,@(20,r14)
    mov     #64,r0
    add     r14,r0
    mov.l   @(8,r0),r1
    mov.l   r1,@(24,r14)
    mov.l   @(12,r0),r1
    mov.l   r1,@(28,r14)
    mov.l   @r10,r1
    mov     r12,r0
    shll2   r0
    mov.l   @(r0,r1),r8
    submit  clip,r13,r14
    advanceClip
    mov     #0,r0
    add     #40,r14
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
    .align 2
.LcurrentOffset:     .long KM_CURRENT_OFFSET
.LdummyHeader:       .long _kmiHardwareResource-0x2dc
.LheaderMask:        .long 0x00830000
.LmodifierHeader:    .long 0x81000040
.LpolyHeader:        .long 0xa0000000
    queueAddresses clip
.LdummyVertex:       .long _kmiHardwareResource-0x2bc
.LclipCommand:       .long 0x20000000
    .size _kmSetUserClipping,.-_kmSetUserClipping

#endif
