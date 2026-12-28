#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.SetPaletteData,"ax",@progbits
    .align 2
    .global _SetPaletteData
    .type _SetPaletteData,@function
// @verified - d
_SetPaletteData:
    mov.b	@(1,gbr),r0
    mov.l	.Lshadow,r2
    cmp/eq	#3,r0
    shll2	r4
    mov	r2,r0
    bt	.Lwords
.Lhalves:
    mov.w	@r5+,r1
    dt	r6
    mov.w	r1,@(r0,r4)
    bf.s	.Lhalves
    add	#4,r4
    mov	#1,r0
    rts
    mov.b	r0,@(0,gbr)
.Lwords:
    mov.l	@r5+,r1
    dt	r6
    mov.l	r1,@(r0,r4)
    bf.s	.Lwords
    add	#4,r4
    mov	#1,r0
    rts
    mov.b	r0,@(0,gbr)
    .align 2
.Lshadow:
    .long	__Q37shenmue2dc3sdk.g_paletteShadow
    .size _SetPaletteData,.-_SetPaletteData

    .section .text.TransformLightState__Q37shenmue2dc3sdkv,"ax",@progbits
    .align 2
    .global _TransformLightState__Q37shenmue2dc3sdkv
    .type _TransformLightState__Q37shenmue2dc3sdkv,@function
// @verified - d
_TransformLightState__Q37shenmue2dc3sdkv:
    sts.l	pr,@-r15
    mov.l	.Lstate6,r0
    mov.l	@r0,r1
    cmp/pl	r1
    mov.l	.Lstate5,r0
    bt.s	.Lstate1
    mov	r0,r4
    add	#64,r4
    mov	r0,r5
    mov.l	.Lstate7,r3
    jsr	@r3
    add	#104,r5
    mov.l	.Lstate9,r0
    mov.l	.Lstate11,r1
    mov.l	.Lstate13,r2
    mov.l	r0,@(16,gbr)
    mov	r1,r0
    mov.l	r0,@(20,gbr)
    mov	r2,r0
    bra	.Lstate4
    mov.l	r0,@(12,gbr)
.Lstate1:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov	r0,r14
    mov	#16,r13
.Lstate2:
    mov.l	@r14,r1
    cmp/pl	r1
    bf.s	.Lstate3
    mov	r14,r4
    add	#64,r4
    mov	r14,r5
    mov.l	.Lstate7,r3
    jsr	@r3
    add	#104,r5
    mov	r14,r4
    add	#52,r4
    mov	r14,r5
    mov.l	.Lstate8,r3
    jsr	@r3
    add	#92,r5
.Lstate3:
    mov	#-80,r3
    extu.b	r3,r2
    dt	r13
    bf.s	.Lstate2
    add	r2,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r14
    mov.l	.Lstate10,r0
    mov	#-128,r3
    mov.l	.Lstate12,r1
    extu.b	r3,r3
    mov.l	.Lstate13,r2
    mov.l	r0,@(16,gbr)
    mov	r1,r0
    mov.l	r0,@(20,gbr)
    mov	r2,r0
    add	r3,r0
    mov.l	r0,@(12,gbr)
.Lstate4:
    lds.l	@r15+,pr
    rts
    nop
    nop
.Lstate5:
    .long	__Q37shenmue2dc3sdk.g_lightRecords
.Lstate6:
    .long	__Q37shenmue2dc3sdk.g_lightProcessingEnabled
.Lstate7:
    .long	_Transform__Q27shenmue9Matrix4x4RCQ27shenmuet8Vector3T1ZfRQ27shenmuet8Vector3T1Zf
.Lstate8:
    .long	_TransformPoint__Q27shenmue9Matrix4x4RCQ27shenmuet8Vector3T1ZfRQ27shenmuet8Vector3T1Zf
.Lstate9:
    .long	_ShadeSingleLightVertices
.Lstate10:
    .long	_nlScreenTransLight
    .long	_nlScreenTrans
.Lstate11:
    .long	_TransformSingleLightRecord__Q37shenmue2dc3sdkv
.Lstate12:
    .long	_TransformLightRecords__Q37shenmue2dc3sdkv
.Lstate13:
    .long	0
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x10
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x14
    .long	0
    .size _TransformLightState__Q37shenmue2dc3sdkv,.-_TransformLightState__Q37shenmue2dc3sdkv

    .global _ShadeSingleLightVertices
    .type _ShadeSingleLightVertices,@function
// @verified - d
_ShadeSingleLightVertices:
    pref	@r4
    mova	.Lsingle10,r0
    mov.l	@r0+,r5
    mov.l	@r5,r5
    add	#-16,r5
    mov.l	.Lsingle14,r1
    fmov	@r1,fr0
    fldi1	fr1
    fdiv	fr0,fr1
    mov.l	.Lsingle9,r2
    mov	#-128,r1
    extu.b	r1,r1
    add	r1,r2
    fmov	@r2+,fr8
    fmov	@r2+,fr9
    fmov	@r2+,fr10
    fmul	fr1,fr8
    fmul	fr1,fr9
    fmul	fr1,fr10
    mov.l	@(0,r7),r0
    mov.l	.Lsingle3,r2
    mov	#4,r1
    tst	r0,r1
    bf	.Lsingle4
    mov	#0,r0
    mov.l	r0,@r2
    mov.l	.Lsingle8,r0
    fmov	@r0,fr15
.Lsingle1:
    fmov	@r4+,fr4
    add	#28,r5
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fldi1	fr7
    pref	@r5
    ftrv	xmtrx,fv4
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fldi0	fr3
    fipr	fv0,fv8
    fldi1	fr6
    fdiv	fr7,fr6
    pref	@r4
    fcmp/gt	fr11,fr3
    bf.s	.Lsingle2
    nop
    fldi0	fr11
.Lsingle2:
    fadd	fr15,fr11
    fmov	fr11,@r5
    dt	r6
    fmov	fr6,@-r5
    fmul	fr6,fr5
    nop
    fmul	fr6,fr4
    fmov	fr5,@-r5
    bf.s	.Lsingle1
    fmov	fr4,@-r5
    mov.l	.Lsingle12,r0
    add	#16,r5
    mov.l	r5,@r0
    rts
    nop
.Lsingle3:
    .long	__Q37shenmue2dc3sdk.g_lightSpecularEnabled
.Lsingle4:
    mov	#1,r0
    mov.l	r0,@r2
    mov.l	.Lsingle7,r0
    fmov	@r0+,fr12
    fmov	@r0+,fr13
    fmov	@r0+,fr14
    fmul	fr1,fr12
    fmul	fr1,fr13
    fmul	fr1,fr14
    fadd	fr8,fr12
    fadd	fr9,fr13
    fadd	fr10,fr14
    fldi0	fr15
    fipr	fv12,fv12
    fsrra	fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    fmul	fr15,fr14
    mov.l	.Lsingle11,r0
    mov.l	@r0+,r3
    mov.l	.Lsingle8,r0
    fmov	@r0,fr15
    add	#4,r3
    nop
.Lsingle5:
    fmov	@r4+,fr4
    add	#28,r5
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fldi1	fr7
    pref	@r5
    ftrv	xmtrx,fv4
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fldi0	fr3
    fipr	fv0,fv8
    fldi1	fr6
    fdiv	fr7,fr6
    pref	@r4
    fcmp/gt	fr11,fr3
    bf.s	.Lsingle6
    nop
    fldi0	fr11
.Lsingle6:
    fadd	fr15,fr11
    fmov	fr11,@r5
    fipr	fv12,fv0
    fmov	fr3,@r3
    add	#8,r3
    dt	r6
    fmov	fr6,@-r5
    fmul	fr6,fr5
    nop
    fmul	fr6,fr4
    fmov	fr5,@-r5
    bf.s	.Lsingle5
    fmov	fr4,@-r5
    mov.l	.Lsingle12,r0
    mov.l	.Lsingle13,r1
    add	#16,r5
    mov.l	r5,@r0
    mov.l	r3,@r1
    rts
    nop
    nop
.Lsingle7:
    .long	__Q37shenmue2dc3sdk.g_lightViewDirection
.Lsingle8:
    .long	__Q37shenmue2dc3sdk.g_ambientLight
.Lsingle9:
    .long	__Q37shenmue2dc3sdk.g_lightRecords
.Lsingle10:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x2c
.Lsingle11:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x38
.Lsingle12:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x30
.Lsingle13:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x3c
.Lsingle14:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x28
    .long	0
    .size _ShadeSingleLightVertices,.-_ShadeSingleLightVertices

    .section .text.WaitForVblankCounter,"ax",@progbits
    .align 2
    .global _WaitForVblankCounter__Q27shenmue2s2Ul
    .type _WaitForVblankCounter__Q27shenmue2s2Ul,@function
_WaitForVblankCounter__Q27shenmue2s2Ul:
    mov.l .LvblankCounter,r1
.LwaitVblank:
    mov.l @r1,r0
    cmp/hi r0,r4
    bt .LwaitVblank
    rts
    nop
.LvblankCounter:
    .long __Q27shenmue2s2.g_vblankCounter
    .size _WaitForVblankCounter__Q27shenmue2s2Ul,.-_WaitForVblankCounter__Q27shenmue2s2Ul

#endif
