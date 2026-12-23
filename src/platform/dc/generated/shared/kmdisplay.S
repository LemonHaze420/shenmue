#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_VIDEO_PROFILE _DAT_8c23d2ac+32
#define KM_INIT_VGA FUN_8c2164a0
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_VIDEO_PROFILE _DAT_0c230940+20
#define KM_INIT_VGA FUN_0c20c340
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_VIDEO_PROFILE _DAT_8c23beec+32
#define KM_INIT_VGA FUN_8c216120
#else
#define KM_VIDEO_PROFILE _DAT_8c2395ac+32
#define KM_INIT_VGA FUN_8c2176a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.kmiWaitVlank,"ax",@progbits
    .align 5
    .global _kmiWaitVlank
    .type _kmiWaitVlank,@function
_kmiWaitVlank:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .Lqueue,r1
    mov.l   @(56,r1),r2
    mov     r1,r3
.Lwait:
    mov.l   @(56,r3),r1
    cmp/eq  r1,r2
    bt      .Lwait
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.Lqueue:             .long _kmiDeviceExtension+0x33c
    .balign 32
    .size _kmiWaitVlank,.-_kmiWaitVlank
#endif

    .section .text.kmSetDisplayMode,"ax",@progbits
    .align 5
    .global _kmSetDisplayMode
    .type _kmSetDisplayMode,@function
_kmSetDisplayMode:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    add     #-16,r15
    mov     r15,r14
    mov     r4,r10
    mov.l   r5,@(8,r14)
    mov     r6,r13
    mov     r7,r11
    mov     #0,r12
    mov.l   .Ldiscard,r1
    jsr     @r1
    nop
    mov.l   .LvideoProfile,r8
    mov.l   .Lmode,r5
    mov.l   .LgetInt,r9
    mov     r8,r4
    mov     r10,r6
    jsr     @r9
    nop
    mov     r0,r10
    mov.l   .LantiAlias,r5
    mov     r8,r4
    mov     r11,r6
    jsr     @r9
    nop
    mov     r0,r11
    mov.l   .Ldither,r5
    mov     r8,r4
    mov     r13,r6
    jsr     @r9
    nop
    mov     r0,r13
    mov.l   .Ldevice,r9
    mov     #3,r1
    and     r10,r1
    mov.l   r1,@(32,r9)

    /* The PAL extension callback selects one of five supported heights. */
    mov     r10,r0
    and     #66,r0
    cmp/eq  #66,r0
    bf      .LcheckFormat
    mov.l   r10,@r14
    mov.w   .LpalCallback,r0
    mov     r14,r8
    mov.l   @(r0,r9),r1
    mov     r8,r4
    jsr     @r1
    nop
    mov.l   @(4,r8),r1
    mov.l   r1,@(52,r9)
    mov.l   @(52,r9),r1
    cmp/pz  r1
    bf      .LpalDefault
    mov.l   @(52,r9),r2
    mov     #4,r1
    cmp/gt  r1,r2
    bf      .LcheckFormat
.LpalDefault:
    mov.l   .Ldevice,r2
    mov     #1,r1
    mov.l   r1,@(52,r2)
.LcheckFormat:
    mov     #5,r1
    mov.l   @(8,r14),r0
    cmp/hi  r1,r0
    bt      .LinvalidFormat
    mov     r0,r1
    mova    .LpixelFormats,r0
    mov.b   @(r0,r1),r1
    braf    r1
    nop
.LpixelFormats:
    .byte   .LformatOk-.LpixelFormats       /* RGB565 */
    .byte   .LformatOk-.LpixelFormats       /* RGB555 */
    .byte   .LinvalidFormat-.LpixelFormats
    .byte   .LformatOk-.LpixelFormats       /* ARGB1555 */
    .byte   .LformatOk-.LpixelFormats       /* RGB888 */
    .byte   .LformatOk-.LpixelFormats       /* ARGB8888 */
.LinvalidFormat:
    mov     #1,r12
.LformatOk:
    tst     r11,r11
    mov     #-1,r1
    negc    r1,r2
    mov.l   r2,@(12,r14)
    tst     r13,r13
    negc    r1,r11
    tst     r12,r12
    bt      .Lconfigure
    bra     .Lreturn
    nop
.Lconfigure:
    mov.l   .Ldevice,r2
    mov.l   r10,@(36,r2)
    mov.l   @(8,r14),r3
    mov.l   r3,@(40,r2)
    mov.l   r11,@(44,r2)
    mov.l   @(12,r14),r0
    mov.l   r0,@(48,r2)
    mov.l   @(36,r2),r0
    cmp/eq  #1,r0
    bf      .LdecodeMode
    mov.w   .Lwidth640,r9
    mov.w   .Lheight480,r8
    mov     #0,r10
    mov.w   .LlinesOffset,r0
    mov.l   r8,@(r0,r2)
    bra     .LselectOutput
    nop
.LdecodeMode:
    mov.l   .Ldevice,r1
    mov.l   @(36,r1),r0
    and     #1,r0
    tst     r0,r0
    mov     #0,r10
    bf      .LdecodeWidth
    mov.l   @(36,r1),r0
    tst     #44,r0
    mov     #-1,r1
    negc    r1,r10
.LdecodeWidth:
    mov.l   .Ldevice,r1
    mov.l   @(36,r1),r0
    and     #16,r0
    tst     r0,r0
    mov.w   .Lwidth320,r9
    bt      .LdecodeHeight
    mov.w   .Lwidth640,r9
.LdecodeHeight:
    mov.l   .Ldevice,r2
    mov.l   @(36,r2),r0
    and     #32,r0
    tst     r0,r0
    bt      .LshortFrame
    mov.l   @(36,r2),r0
    and     #66,r0
    cmp/eq  #66,r0
    bf      .LstandardHeight
    mov.l   @(52,r2),r1
    mov     r1,r0
    shll2   r0
    mov.w   .LpalTable,r1
    add     r2,r1
    mov.l   @(r0,r1),r8
    bra     .LfieldHeight
    nop
.LstandardHeight:
    mov.w   .Lheight480,r8
.LfieldHeight:
    mov.l   .Loutput,r2
    mov     r8,r1
    shll    r1
    subc    r1,r1
    mov     r8,r3
    sub     r1,r3
    mov     r3,r1
    shar    r1
    mov.l   r1,@(40,r2)
    bra     .LselectOutput
    nop
    .align 5
.LshortFrame:
    mov.l   .Ldevice,r2
    mov.l   @(36,r2),r0
    and     #66,r0
    cmp/eq  #66,r0
    bf      .LhalfHeight
    mov.l   @(52,r2),r1
    mov     r1,r0
    shll2   r0
    mov.w   .LpalTable,r1
    add     r2,r1
    mov.l   @(r0,r1),r1
    mov     r1,r2
    shll    r2
    subc    r2,r2
    sub     r2,r1
    mov     r1,r8
    shar    r8
    bra     .LsetLines
    nop
.LhalfHeight:
    mov.w   .Lheight240,r8
.LsetLines:
    mov.l   .Loutput,r1
    mov.l   r8,@(40,r1)
.LselectOutput:
    mov.l   .Ldevice,r1
    mov.l   @(32,r1),r0
    cmp/eq  #1,r0
    bt      .Lvga
    mov     #1,r1
    cmp/hs  r1,r0
    bf      .Lntsc
    cmp/eq  #2,r0
    bt      .Lpal
    bra     .LinvalidStandard
    nop
    .align 5
.Lvga:
    mov     #0,r12
    mov.l   .LinitVga,r1
    jsr     @r1
    nop
    bra     .Lapply
    nop
    .align 5
.Lntsc:
    mov     #0,r12
    mov.l   .LinitNtsc,r1
    jsr     @r1
    nop
    bra     .Lapply
    nop
    .align 5
.Lpal:
    mov     #0,r12
    mov.l   .LinitPal,r1
    jsr     @r1
    nop
    bra     .Lapply
    nop
.LpalCallback:       .short 0x27c
.Lwidth640:          .short 640
.Lheight480:         .short 480
.LlinesOffset:       .short 0x324
.Lwidth320:          .short 320
.LpalTable:          .short 0x4dc
.Lheight240:         .short 240
    .align 2
.Ldiscard:           .long _kmiDiscardRenderPipeline
.LvideoProfile:      .long KM_VIDEO_PROFILE
.Lmode:              .long KM_VIDEO_PROFILE+20
.LgetInt:            .long FUN_8c2150c0
.LantiAlias:         .long KM_VIDEO_PROFILE+32
.Ldither:            .long KM_VIDEO_PROFILE+44
.Ldevice:            .long _kmiDeviceExtension
.Loutput:            .long _kmiDeviceExtension+0x2fc
.LinitVga:           .long KM_INIT_VGA
.LinitNtsc:          .long FUN_8c2162a0
.LinitPal:           .long FUN_8c215fe0
    .align 5
.LinvalidStandard:
    mov     #1,r12
.Lapply:
    add     #-8,r15
    mov.l   r11,@r15
    mov.l   @(12,r14),r0
    mov.l   r0,@(4,r15)
    mov.l   .LinitDisplay,r1
    mov     r9,r4
    mov     r8,r5
    mov.l   @(8,r14),r6
    mov     r10,r7
    jsr     @r1
    nop
    mov.l   .Lrefresh,r1
    jsr     @r1
    nop
.Lreturn:
    mov     r12,r0
    add     #16,r14
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.LinitDisplay:       .long FUN_8c215780
.Lrefresh:           .long FUN_8c20df60
    .size _kmSetDisplayMode,.-_kmSetDisplayMode

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_WAIT_VBLANK _kmiWaitVlank
#else
#define KM_WAIT_VBLANK FUN_8c20e000
#endif

    .section .text.kmStopDisplayFrameBuffer,"ax",@progbits
    .align 5
    .global kmStopDisplayFrameBuffer
    .type kmStopDisplayFrameBuffer,@function
kmStopDisplayFrameBuffer:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LkmStopDisplayFrameBuffer_78,r12
    mov.l	@(16,r12),r5
    mov	#-2,r10
    and	r10,r5
    mov.l	.LkmStopDisplayFrameBuffer_7c,r8
    mov	#68,r4
    jsr	@r8
    nop
    mov.w	.LkmStopDisplayFrameBuffer_74,r11
    mov.l	.LkmStopDisplayFrameBuffer_80,r9
    mov.l	@(12,r9),r0
    or	#8,r0
    mov	r11,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov.l	.LkmStopDisplayFrameBuffer_84,r1
    jsr	@r1
    nop
    mov.l	.LkmStopDisplayFrameBuffer_88,r1
    jsr	@r1
    nop
    mov.l	@(16,r12),r5
    and	r10,r5
    mov	#68,r4
    jsr	@r8
    nop
    mov.l	@(12,r9),r0
    or	#8,r0
    mov	r11,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov.l	.LkmStopDisplayFrameBuffer_8c,r1
    jsr	@r1
    nop
    mov.l	.LkmStopDisplayFrameBuffer_90,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LkmStopDisplayFrameBuffer_74:
    .short	0x00e8
    nop
.LkmStopDisplayFrameBuffer_78:
    .long	_kmiDeviceExtension+0x2bc
.LkmStopDisplayFrameBuffer_7c:
    .long	_kmiWriteRegister
.LkmStopDisplayFrameBuffer_80:
    .long	_kmiDeviceExtension+0x2fc
.LkmStopDisplayFrameBuffer_84:
    .long	_kmiDiscardRenderPipeline
.LkmStopDisplayFrameBuffer_88:
    .long	FUN_8c215140
.LkmStopDisplayFrameBuffer_8c:
    .long	KM_WAIT_VBLANK
.LkmStopDisplayFrameBuffer_90:
    .long	_kmiDeviceExtension+0x27c
    .balign 32
    .size kmStopDisplayFrameBuffer,.-kmStopDisplayFrameBuffer

    .section .text.kmAdjustDisplayCenter,"ax",@progbits
    .align 5
    .global kmAdjustDisplayCenter
    .type kmAdjustDisplayCenter,@function
kmAdjustDisplayCenter:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    mov	#0,r11
    mov.l	.LkmAdjustDisplayCenter_1a8,r3
    mov	r3,r7
    add	#64,r7
    mov.l	@(28,r7),r1
    mov	r4,r2
    add	r1,r2
    mov	#10,r1
    cmp/gt	r1,r2
    bf	.LkmAdjustDisplayCenter_60
    mov.l	@(20,r7),r1
    cmp/eq	r4,r1
    bt	.LkmAdjustDisplayCenter_62
    mov.l	r4,@(20,r7)
    mov.w	.LkmAdjustDisplayCenter_196,r1
    add	r1,r3
    mov.l	@(28,r7),r1
    mov.l	@(20,r7),r2
    add	r2,r1
    mov.l	r1,@(16,r3)
    mov.l	@(16,r3),r5
    mov.l	.LkmAdjustDisplayCenter_1ac,r1
    mov.w	.LkmAdjustDisplayCenter_198,r4
    jsr	@r1
    nop
    bra	.LkmAdjustDisplayCenter_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmAdjustDisplayCenter_60:
    mov	#18,r11
.LkmAdjustDisplayCenter_62:
    mov.l	.LkmAdjustDisplayCenter_1b0,r2
    mov.l	@(32,r2),r1
    add	r9,r1
    cmp/pl	r1
    bt	.LkmAdjustDisplayCenter_78
    mov.l	@(36,r2),r1
    add	r9,r1
    cmp/pl	r1
    bt	.LkmAdjustDisplayCenter_78
    bra	.LkmAdjustDisplayCenter_180
    nop
.LkmAdjustDisplayCenter_78:
    mov.l	.LkmAdjustDisplayCenter_1a8,r10
    mov	r10,r8
    add	#64,r8
    mov.l	@(24,r8),r1
    cmp/eq	r9,r1
    bt	.LkmAdjustDisplayCenter_170
    mov.w	.LkmAdjustDisplayCenter_196,r1
    mov	r10,r3
    add	r1,r3
    mov.l	@(32,r8),r1
    mov	r9,r2
    add	r1,r2
    mov.l	@(36,r8),r1
    add	r9,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(20,r3)
    mov.l	@(20,r3),r5
    mov.l	.LkmAdjustDisplayCenter_1ac,r1
    mov.w	.LkmAdjustDisplayCenter_19a,r4
    jsr	@r1
    nop
    mov.w	.LkmAdjustDisplayCenter_19c,r0
    mov.l	@(r0,r10),r2
    mov.l	.LkmAdjustDisplayCenter_1b4,r1
    mov	r2,r3
    and	r1,r3
    cmp/pl	r9
    bf	.LkmAdjustDisplayCenter_100
    mov.l	@(8,r8),r7
    mov.l	@(0,r8),r1
    cmp/ge	r9,r1
    bt	.LkmAdjustDisplayCenter_c0
    sub	r9,r7
    bra	.LkmAdjustDisplayCenter_c6
    nop
.LkmAdjustDisplayCenter_c0:
    mov.l	.LkmAdjustDisplayCenter_1b0,r1
    mov.l	@(0,r1),r1
    sub	r1,r7
.LkmAdjustDisplayCenter_c6:
    mov	r7,r2
    add	r9,r2
    mov.l	.LkmAdjustDisplayCenter_1b0,r6
    mov.l	@(8,r6),r1
    cmp/hi	r1,r2
    bf	.LkmAdjustDisplayCenter_da
    mov.l	@(8,r6),r2
    mov.l	@(0,r6),r1
    mov	r2,r7
    sub	r1,r7
.LkmAdjustDisplayCenter_da:
    mov.l	.LkmAdjustDisplayCenter_1b0,r2
    mov.l	@(8,r2),r1
    cmp/hs	r7,r1
    bt	.LkmAdjustDisplayCenter_13a
    mov.l	r7,@(8,r2)
    bra	.LkmAdjustDisplayCenter_13a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmAdjustDisplayCenter_100:
    mov.l	.LkmAdjustDisplayCenter_1a8,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LkmAdjustDisplayCenter_110
    mov.w	.LkmAdjustDisplayCenter_19e,r7
    bra	.LkmAdjustDisplayCenter_13a
    nop
.LkmAdjustDisplayCenter_110:
    mov.l	.LkmAdjustDisplayCenter_1a8,r2
    mov.l	@(36,r2),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LkmAdjustDisplayCenter_138
    mov.l	@(52,r2),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LkmAdjustDisplayCenter_1a0,r1
    add	r2,r1
    mov.l	@(r0,r1),r1
    mov	r1,r2
    shll	r2
    subc	r2,r2
    sub	r2,r1
    mov	r1,r7
    shar	r7
    add	#-2,r7
    bra	.LkmAdjustDisplayCenter_13a
    nop
.LkmAdjustDisplayCenter_138:
    mov.w	.LkmAdjustDisplayCenter_1a2,r7
.LkmAdjustDisplayCenter_13a:
    mov.l	.LkmAdjustDisplayCenter_1a8,r8
    mov	r8,r1
    add	#64,r1
    mov.l	r9,@(24,r1)
    mov.w	.LkmAdjustDisplayCenter_1a4,r1
    add	r1,r8
    mov.w	.LkmAdjustDisplayCenter_1a6,r1
    and	r7,r1
    shll8	r1
    shll2	r1
    or	r3,r1
    mov.l	r1,@(8,r8)
    mov.l	@(16,r8),r5
    mov	#-2,r1
    and	r1,r5
    mov.l	.LkmAdjustDisplayCenter_1ac,r9
    mov	#68,r4
    jsr	@r9
    nop
    mov.l	@(8,r8),r5
    mov	#92,r4
    jsr	@r9
    nop
    mov.l	@(16,r8),r5
    mov	#68,r4
    jsr	@r9
    nop
.LkmAdjustDisplayCenter_170:
    bra	.LkmAdjustDisplayCenter_182
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmAdjustDisplayCenter_180:
    mov	#18,r11
.LkmAdjustDisplayCenter_182:
    mov	r11,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LkmAdjustDisplayCenter_196:
    .short	0x02fc
.LkmAdjustDisplayCenter_198:
    .short	0x00ec
.LkmAdjustDisplayCenter_19a:
    .short	0x00f0
.LkmAdjustDisplayCenter_19c:
    .short	0x02c4
.LkmAdjustDisplayCenter_19e:
    .short	0x01de
.LkmAdjustDisplayCenter_1a0:
    .short	0x04dc
.LkmAdjustDisplayCenter_1a2:
    .short	0x00ee
.LkmAdjustDisplayCenter_1a4:
    .short	0x02bc
.LkmAdjustDisplayCenter_1a6:
    .short	0x03ff
.LkmAdjustDisplayCenter_1a8:
    .long	_kmiDeviceExtension
.LkmAdjustDisplayCenter_1ac:
    .long	_kmiWriteRegister
.LkmAdjustDisplayCenter_1b0:
    .long	_kmiDeviceExtension+0x40
.LkmAdjustDisplayCenter_1b4:
    .long	0xfff003ff
    .balign 32, 0
    .size kmAdjustDisplayCenter,.-kmAdjustDisplayCenter

#endif

#endif
