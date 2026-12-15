#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.SelectSphereLights,"ax",@progbits
    .align 2
    .global _SelectSphereLights
    .type _SelectSphereLights,@function
// @verified - d
_SelectSphereLights:
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov	#1,r12
    mov.l	.Lselect8,r13
    mov.l	r11,@-r15
    mov	#0,r11
    mov.l	.Lselect9,r14
    mov.w	.Lselect7,r1
    mov.l	@r13,r13
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    shlr	r13
    fmov	@r4+,fr7
.Lselect1:
    bf	.Lselect5
    mov.w	@(2,r14),r0
    mov	r14,r5
    add	#116,r5
    cmp/eq	#2,r0
    mov.w	.Lselect6,r4
    bt	.Lselect4
    cmp/eq	#3,r0
    bt	.Lselect2
    cmp/eq	#4,r0
.Lselect2:
    bf	.Lselect5
    fmov	@r5+,fr0
    fmov	@r5+,fr1
    add	r14,r4
    fmov	@r5+,fr2
    fsub	fr4,fr0
    pref	@r4
    fsub	fr5,fr1
    fldi0	fr3
    fsub	fr6,fr2
    fmov	@r4,fr12
    fadd	fr7,fr12
    fipr	fv0,fv0
    cmp/eq	#3,r0
    fsqrt	fr3
    bt.s	.Lselect3
    fcmp/gt	fr12,fr3
    bt	.Lselect5
    fcmp/gt	fr3,fr7
    fldi0	fr11
    bt	.Lselect4
    mov	#-128,r0
    fldi1	fr13
    extu.b	r0,r0
    fdiv	fr3,fr13
    add	r14,r0
    fmov	@r0+,fr8
    fmov	@r0+,fr9
    fsub	fr3,fr3
    fmov	@r0+,fr10
    fipr	fv0,fv8
    fneg	fr11
    fcmp/gt	fr11,fr3
    bt	.Lselect5
    add	#-52,r0
    fmul	fr13,fr11
    fmov	@r0,fr8
    add	#76,r0
    fcmp/gt	fr11,fr8
    fmov	@r0+,fr9
    bt	.Lselect4
    fmul	fr7,fr13
    fmul	fr13,fr9
    fldi1	fr10
    fmul	fr13,fr13
    fsub	fr13,fr10
    fsqrt	fr10
    fmul	fr10,fr8
    fsub	fr9,fr8
    fcmp/gt	fr11,fr8
.Lselect3:
    bt	.Lselect5
.Lselect4:
    or	r12,r11
.Lselect5:
    shll	r12
    add	r1,r14
    tst	r13,r13
    bf.s	.Lselect1
    shlr	r13
    mov	r11,r0
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    mov.l	@r15+,r14
    fmov	@r15+,fr13
    rts
    fmov	@r15+,fr12
    nop
    nop
    nop
    nop
.Lselect6:
    .short	0xa0
.Lselect7:
    .short	0xb0
.Lselect8:
    .long	__Q37shenmue2dc3sdk.g_enabledLightMask
.Lselect9:
    .long	__Q37shenmue2dc3sdk.g_lightRecords
    .long	_am2Vector3Distance
    .size _SelectSphereLights,.-_SelectSphereLights

    .global _ProjectVertices
    .type _ProjectVertices,@function
// @verified - d
_ProjectVertices:
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    pref	@r4
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4,fr2
    add	#16,r4
    fldi1	fr3
    pref	@r4
    dt	r6
    ftrv	xmtrx,fv0
    bt	.Lproject3
    fldi1	fr12
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4,fr6
    add	#16,r4
    fldi1	fr7
    pref	@r4
    fdiv	fr3,fr12
    dt	r6
    ftrv	xmtrx,fv4
    bt	.Lproject2
.Lproject1:
    pref	@r5
    fldi1	fr13
    fmov	@r4+,fr8
    fmov	@r4+,fr9
    fmov	@r4,fr10
    add	#16,r4
    fldi1	fr11
    pref	@r4
    fdiv	fr7,fr13
    dt	r6
    fmul	fr12,fr1
    add	#12,r5
    fmul	fr12,fr0
    ftrv	xmtrx,fv8
    fmov	fr12,@-r5
    fmov	fr1,@-r5
    fmov	fr0,@-r5
    bt.s	.Lproject4
    add	#16,r5
    pref	@r5
    fldi1	fr14
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4,fr2
    add	#16,r4
    fldi1	fr3
    pref	@r4
    fdiv	fr11,fr14
    dt	r6
    fmul	fr13,fr5
    add	#12,r5
    fmul	fr13,fr4
    ftrv	xmtrx,fv0
    fmov	fr13,@-r5
    fmov	fr5,@-r5
    fmov	fr4,@-r5
    bt.s	.Lproject5
    add	#16,r5
    pref	@r5
    fldi1	fr12
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4,fr6
    add	#16,r4
    fldi1	fr7
    pref	@r4
    fdiv	fr3,fr12
    dt	r6
    fmul	fr14,fr9
    add	#12,r5
    fmul	fr14,fr8
    ftrv	xmtrx,fv4
    fmov	fr14,@-r5
    fmov	fr9,@-r5
    fmov	fr8,@-r5
    bf.s	.Lproject1
    add	#16,r5
.Lproject2:
    pref	@r5
    fldi1	fr13
    fdiv	fr7,fr13
    fmul	fr12,fr1
    add	#12,r5
    fmul	fr12,fr0
    fmov	fr12,@-r5
    fmov	fr1,@-r5
    fmov	fr0,@-r5
    fmov	@r15+,fr14
    fmul	fr13,fr5
    add	#28,r5
    fmul	fr13,fr4
    fmov	fr13,@-r5
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    fmov	fr5,@-r5
    rts
    fmov	fr4,@-r5
.Lproject3:
    fldi1	fr12
    fdiv	fr3,fr12
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmul	fr12,fr1
    add	#12,r5
    fmul	fr12,fr0
    fmov	fr12,@-r5
    fmov	@r15+,fr12
    fmov	fr1,@-r5
    rts
    fmov	fr0,@-r5
.Lproject4:
    pref	@r5
    fldi1	fr14
    fdiv	fr11,fr14
    fmul	fr13,fr5
    add	#12,r5
    fmul	fr13,fr4
    fmov	fr13,@-r5
    fmov	fr5,@-r5
    fmov	fr4,@-r5
    fmul	fr14,fr9
    add	#28,r5
    fmul	fr14,fr8
    fmov	fr14,@-r5
    fmov	fr9,@-r5
    fmov	fr8,@-r5
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    rts
    fmov	@r15+,fr12
.Lproject5:
    pref	@r5
    fldi1	fr12
    fdiv	fr3,fr12
    fmul	fr14,fr9
    add	#12,r5
    fmul	fr14,fr8
    fmov	fr14,@-r5
    fmov	fr9,@-r5
    fmov	fr8,@-r5
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmul	fr12,fr1
    add	#28,r5
    fmul	fr12,fr0
    fmov	fr12,@-r5
    fmov	@r15+,fr12
    fmov	fr1,@-r5
    rts
    fmov	fr0,@-r5
    rts
    nop
    .size _ProjectVertices,.-_ProjectVertices

#endif
