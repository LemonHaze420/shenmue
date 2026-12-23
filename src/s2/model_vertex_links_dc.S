#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_KIND != SHENMUE_KIND_GAMEJAM

    .section .text.ApplyMT7ParentLinkedVertices__Q27shenmue2s2PCQ37shenmue2s27MT7NodeT1PCQ27shenmue9Matrix4x4T3,"ax",@progbits
    .align 2
    .global _ApplyMT7ParentLinkedVertices__Q27shenmue2s2PCQ37shenmue2s27MT7NodeT1PCQ27shenmue9Matrix4x4T3
    .type _ApplyMT7ParentLinkedVertices__Q27shenmue2s2PCQ37shenmue2s27MT7NodeT1PCQ27shenmue9Matrix4x4T3,@function
// @verified - d
_ApplyMT7ParentLinkedVertices__Q27shenmue2s2PCQ37shenmue2s27MT7NodeT1PCQ27shenmue9Matrix4x4T3:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    fmov	fr15,@-r15
    sts.l	pr,@-r15
    mov.l	.Llink_40,r0
    mov	r4,r11
    mov.l	@r0,r0
    mov	r5,r12
    tst	r0,r0
    bt.s	.Llink_3c
    mov	r11,r9
    mov.l	.Llink_44,r2
    add	#64,r9
    mov.l	@r9,r0
    cmp/eq	r0,r2
    bf.s	.Llink_3c
    add	#68,r9
    mov.l	@r9+,r8
    mov	r6,r13
    tst	r8,r8
    bf.s	.Llink_48
    mov	r7,r14
.Llink_3c:
    bra	.Llink_21a
    nop
.Llink_40:
    .long	__Q27shenmue2s2.g_characterLinkedVerticesEnabled
.Llink_44:
    .long	0x3743444d
.Llink_48:
    mov.l	.Llink_f4,r3
    mov.l	.Llink_f8,r4
    mov	r13,r5
    add	#48,r3
    fmov	@r5+,fr0
    fmov	@r5+,fr1
    fmov	@r5+,fr2
    fmov	@r5+,fr3
    fmov	@r5+,fr4
    fmov	@r5+,fr5
    fmov	@r5+,fr6
    fmov	@r5+,fr7
    fmov	@r5+,fr8
    fmov	@r5+,fr9
    fmov	@r5+,fr10
    fmov	@r5+,fr11
    fmov	@r5+,fr12
    fmov	@r5+,fr13
    fmov	@r5+,fr14
    fmov	@r5+,fr15
    fschg
    fmov	fr10,@-r3
    fmov	fr8,@-r3
    fmov	fr6,@-r3
    fmov	fr4,@-r3
    fmov	fr2,@-r3
    fmov	fr0,@-r3
    fschg
    fldi0	fr0
    add	#64,r3
    fmov	fr15,@-r3
    fmov	fr0,@-r3
    fmov	fr0,@-r3
    fmov	fr0,@-r3
    mov	r14,r5
    add	#48,r4
    fmov	@r5+,fr0
    fmov	@r5+,fr1
    fmov	@r5+,fr2
    fmov	@r5+,fr3
    fmov	@r5+,fr4
    fmov	@r5+,fr5
    fmov	@r5+,fr6
    fmov	@r5+,fr7
    fmov	@r5+,fr8
    fmov	@r5+,fr9
    fmov	@r5+,fr10
    fmov	@r5+,fr11
    fschg
    fmov	fr10,@-r4
    fmov	fr8,@-r4
    fmov	fr6,@-r4
    fmov	fr4,@-r4
    fmov	fr2,@-r4
    fmov	fr0,@-r4
    fschg
    fmov	@r5+,fr8
    fmov	@r5+,fr9
    fmov	@r5+,fr10
    fmov	@r5+,fr11
    fsub	fr14,fr10
    add	#64,r4
    fsub	fr13,fr9
    fmov	fr11,@-r4
    fsub	fr12,fr8
    fmov	fr10,@-r4
    fmov	fr9,@-r4
    fmov	fr8,@-r4
    mov.l	.Llink_fc,r0
    mov.l	.Llink_f4,r4
    jsr	@r0
    nop
    mov.l	.Llink_100,r0
    jsr	@r0
    nop
    mov.l	.Llink_104,r0
    mov.l	.Llink_f8,r4
    jsr	@r0
    nop
    add	#40,r11
    add	#40,r12
    mov.l	@r11,r2
    shlr	r8
    mov.l	@r12,r1
    bra	.Llink_128
    movt	r7
.Llink_f4:
    .long	__Q27shenmue2s2.g_characterNodeRelativeTransform
.Llink_f8:
    .long	__Q27shenmue2s2.g_characterParentRelativeTransform
.Llink_fc:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.Llink_100:
    .long	_NormalizeAndSetTransformMatrix__Q27shenmue9Matrix4x4
.Llink_104:
    .long	_MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Llink_108:
    fmov	fr2,@-r5
    fmov	fr1,@-r5
    fmov	fr0,@-r5
    ftrv	xmtrx,fv4
    mov.l	@r5,r0
    nop
    mov	#1,r7
    or	#1,r0
    mov.l	r0,@r5
    add	#-1,r8
    fmov	fr6,@-r6
    nop
    fmov	fr5,@-r6
    nop
    fmov	fr4,@-r6
    nop
.Llink_128:
    mov.l	@r9+,r4
    nop
    fldi1	fr3
    nop
    mov.l	@r9+,r5
    add	r1,r4
    fmov	@r4+,fr0
    nop
    add	r2,r5
    fmov	@r4+,fr1
    mov	r5,r6
    fmov	@r4+,fr2
    fldi0	fr7
    add	#12,r5
    fmov	@r4+,fr4
    add	#24,r6
    fmov	@r4+,fr5
    ftrv	xmtrx,fv0
    fmov	@r4,fr6
    tst	r7,r7
    bt.s	.Llink_108
    nop
    tst	r8,r8
    bt.s	.Llink_1de
    nop
.Llink_15a:
    fmov	fr2,@-r5
    nop
    fldi1	fr11
    nop
    fmov	fr1,@-r5
    nop
    mov.l	@r9+,r4
    nop
    fmov	fr0,@-r5
    ftrv	xmtrx,fv4
    mov.l	@r5,r0
    add	r1,r4
    fmov	@r4+,fr8
    nop
    or	#1,r0
    mov.l	@r9+,r7
    mov.l	r0,@r5
    nop
    add	r2,r7
    fmov	fr6,@-r6
    fldi0	fr15
    mov	r7,r10
    fmov	@r4+,fr9
    add	#12,r7
    fmov	fr5,@-r6
    fmov	@r4+,fr10
    fmov	fr4,@-r6
    add	#24,r10
    fmov	@r4+,fr12
    ftrv	xmtrx,fv8
    fmov	@r4+,fr13
    fmov	@r4,fr14
    mov.l	@r9+,r4
    nop
    fldi1	fr3
    nop
    mov.l	@r9+,r5
    add	r1,r4
    fmov	@r4+,fr0
    nop
    add	r2,r5
    fmov	@r4+,fr1
    mov	r5,r6
    fmov	@r4+,fr2
    fldi0	fr7
    nop
    fmov	@r4+,fr4
    nop
    fmov	@r4+,fr5
    ftrv	xmtrx,fv0
    fmov	@r4,fr6
    add	#12,r5
    fmov	fr10,@-r7
    add	#24,r6
    fmov	fr9,@-r7
    nop
    fmov	fr8,@-r7
    ftrv	xmtrx,fv12
    mov.l	@r7,r0
    dt	r8
    or	#1,r0
    mov.l	r0,@r7
    fmov	fr14,@-r10
    fmov	fr13,@-r10
    bf.s	.Llink_15a
    fmov	fr12,@-r10
.Llink_1de:
    fmov	fr2,@-r5
    fmov	fr1,@-r5
    fmov	fr0,@-r5
    ftrv	xmtrx,fv4
    mov.l	@r5,r0
    nop
    or	#1,r0
    nop
    mov.l	r0,@r5
    nop
    fmov	fr6,@-r6
    nop
    fmov	fr5,@-r6
    nop
    fmov	fr4,@-r6
    nop
    mov.l	.Llink_234,r0
    mov.l	@r0,r0
    tst	r0,r0
    bt.s	.Llink_214
    mov.l	@r9,r1
    tst	r1,r1
    bt.s	.Llink_214
    mov	r11,r4
    add	#-40,r4
    bsr	_ApplyMT7BlendedVerticesAsm
    mov	r9,r5
.Llink_214:
    mov.l	.Llink_238,r0
    jsr	@r0
    mov	#1,r4
.Llink_21a:
    lds.l	@r15+,pr
    fmov	@r15+,fr15
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.Llink_234:
    .long	__Q27shenmue2s2.g_characterVertexBlendEnabled
.Llink_238:
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .size _ApplyMT7ParentLinkedVertices__Q27shenmue2s2PCQ37shenmue2s27MT7NodeT1PCQ27shenmue9Matrix4x4T3,.-_ApplyMT7ParentLinkedVertices__Q27shenmue2s2PCQ37shenmue2s27MT7NodeT1PCQ27shenmue9Matrix4x4T3

    .global _ApplyMT7BlendedVerticesAsm
    .type _ApplyMT7BlendedVerticesAsm,@function
// @verified - d
_ApplyMT7BlendedVerticesAsm:
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r4,r14
    mov	r4,r13
    add	#68,r13
    fldi1	fr2
    mov	r5,r10
    mov.l	@r10+,r9
    mov.l	.Llink_29c,r4
    add	#64,r4
    fschg
    fmov	fr15,@-r4
    fmov	fr13,@-r4
    fmov	fr11,@-r4
    fmov	fr9,@-r4
    fmov	fr7,@-r4
    fmov	fr5,@-r4
    fmov	fr3,@-r4
    fmov	fr1,@-r4
    fschg
    mov.w	@r14,r0
    cmp/eq	#7,r0
    bt	.Llink_27a
    cmp/eq	#12,r0
    bf.s	.Llink_27c
    mov	#2,r7
.Llink_27a:
    mov	#3,r7
.Llink_27c:
    mov.l	@(40,r14),r11
.Llink_27e:
    mov.l	@r10+,r12
    fmov	@r10+,fr3
    fcmp/eq	fr3,fr2
    bt	.Llink_2bc
    mov	#2,r0
    mov.l	.Llink_29c,r4
    mov.l	.Llink_2a0,r6
    mov	r13,r5
    cmp/eq	r0,r7
    bt	.Llink_2a4
    bsr	_shenmue_dc_blend_normalized_mt7_vertex_matrices
    fmov	fr3,fr4
    bra	.Llink_2a8
    nop
    nop
.Llink_29c:
    .long	__Q27shenmue2s2.g_characterNodeRelativeTransform
.Llink_2a0:
    .long	__Q27shenmue2s2.g_characterVertexBlendTransform
.Llink_2a4:
    bsr	_shenmue_dc_blend_mt7_vertex_matrices
    fmov	fr3,fr4
.Llink_2a8:
    fschg
    fmov	@r6+,fr1
    fmov	@r6+,fr3
    fmov	@r6+,fr5
    fmov	@r6+,fr7
    fmov	@r6+,fr9
    fmov	@r6+,fr11
    fmov	@r6+,fr13
    fmov	@r6+,fr15
    fschg
.Llink_2bc:
    fldi1	fr7
    fldi0	fr11
    fmov	@r10+,fr4
    fmov	@r10+,fr5
    fmov	@r10+,fr6
    fmov	@r10+,fr8
    fmov	@r10+,fr9
    fmov	@r10+,fr10
    ftrv	xmtrx,fv8
    ftrv	xmtrx,fv4
    add	r11,r12
    add	#24,r12
    fipr	fv8,fv8
    fsrra	fr11
    flds	fr4,fpul
    sts	fpul,r0
    or	#1,r0
    fmul	fr11,fr10
    fmul	fr11,fr9
    fmul	fr11,fr8
    fmov	fr10,@-r12
    fmov	fr9,@-r12
    fmov	fr8,@-r12
    fmov	fr6,@-r12
    fmov	fr5,@-r12
    mov.l	r0,@-r12
    dt	r9
    bf.s	.Llink_27e
    fmov	fr3,fr2
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    rts
    mov.l	@r15+,r9
    .size _ApplyMT7BlendedVerticesAsm,.-_ApplyMT7BlendedVerticesAsm

    .type _shenmue_dc_blend_mt7_vertex_matrices,@function
// @verified - d
_shenmue_dc_blend_mt7_vertex_matrices:
    mov	r6,r1
    fldi1	fr0
    mov	#16,r0
    fsub	fr4,fr0
.Llink_30e:
    fmov	@r4+,fr5
    fmov	@r5+,fr1
    fmul	fr4,fr1
    fmac	fr0,fr5,fr1
    fmov	fr1,@r6
    dt	r0
    bf.s	.Llink_30e
    add	#4,r6
    rts
    mov	r1,r6
    .size _shenmue_dc_blend_mt7_vertex_matrices,.-_shenmue_dc_blend_mt7_vertex_matrices

    .type _shenmue_dc_blend_normalized_mt7_vertex_matrices,@function
// @verified - d
_shenmue_dc_blend_normalized_mt7_vertex_matrices:
    sts.l	pr,@-r15
    mov	r6,r1
    fldi1	fr0
    mov	#16,r0
    fsub	fr4,fr0
.Llink_32c:
    fmov	@r4+,fr5
    fmov	@r5+,fr1
    fmul	fr4,fr1
    fmac	fr0,fr5,fr1
    fmov	fr1,@r6
    dt	r0
    bf.s	.Llink_32c
    add	#4,r6
    add	#-64,r6
    mov.l	.Llink_358,r0
    jsr	@r0
    mov	r6,r4
    add	#16,r6
    jsr	@r0
    mov	r6,r4
    add	#16,r6
    jsr	@r0
    mov	r6,r4
    lds.l	@r15+,pr
    rts
    mov	r1,r6
    nop
.Llink_358:
    .long	_am2Vector3NormalizeFast
    .size _shenmue_dc_blend_normalized_mt7_vertex_matrices,.-_shenmue_dc_blend_normalized_mt7_vertex_matrices

    .section .text.AccumulateMT7VertexInfluences,"ax",@progbits
    .align 1
    .global _AccumulateMT7VertexInfluences
    .type _AccumulateMT7VertexInfluences,@function
// r4 = weighted vertices, r5 = influences, r6 = count. XMTRX holds the bone transform.
_AccumulateMT7VertexInfluences:
    fmov    fr12,@-r15
    fmov    fr13,@-r15
    fmov    fr14,@-r15
    fmov    fr15,@-r15
    mov     r6,r0
    mov     r4,r1
    cmp/eq  #0,r0
    bt      .Lwbtr_done
.Lwbtr_next:
    mov     #48,r4
    mov.l   @r5,r2
    mul.l   r4,r2
    sts     macl,r4
    add     r1,r4
    // Use w = 1 for positions and w = 0 for normals.
    fldi1   fr3
    add     #4,r5
    fldi0   fr7
    fmov    @r4+,fr0
    fmov    @r4+,fr1
    fmov    @r4+,fr2
    fmov    @r4+,fr4
    fmov    @r4+,fr5
    fmov    @r4+,fr6
    ftrv    xmtrx,fv0
    fmov    @r5,fr11
    fmov    @r4+,fr8
    fmov    @r4+,fr9
    fmov    @r4+,fr10
    ftrv    xmtrx,fv4
    // FMAC uses fr0 for the weight. Save the transformed x coordinate in fr15.
    fmov    fr0,fr15
    fmov    fr11,fr0
    fmov    @r4+,fr12
    fmov    @r4+,fr13
    fmov    @r4+,fr14
    fmac    fr0,fr2,fr10
    fmac    fr0,fr6,fr14
    fmac    fr0,fr5,fr13
    fmac    fr0,fr4,fr12
    fmov    fr14,@-r4
    fmac    fr0,fr1,fr9
    fmov    fr13,@-r4
    fmac    fr0,fr15,fr8
    fmov    fr12,@-r4
    fmov    fr10,@-r4
    fmov    fr9,@-r4
    fmov    fr8,@-r4
    dt      r6
    bf.s    .Lwbtr_next
    add     #4,r5
.Lwbtr_done:
    fmov    @r15+,fr15
    fmov    @r15+,fr14
    fmov    @r15+,fr13
    rts
    fmov    @r15+,fr12
    .size _AccumulateMT7VertexInfluences,.-_AccumulateMT7VertexInfluences

#endif
