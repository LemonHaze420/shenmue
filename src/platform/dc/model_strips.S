#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_KIND != SHENMUE_KIND_GAMEJAM

    .section .text.shenmue_dc_model_strip_punchthrough,"ax",@progbits
    .align 5
    .global _shenmue_dc_model_strip_punchthrough
    .type _shenmue_dc_model_strip_punchthrough,@function
    .global _shenmue_dc_model_strip_translucent
    .type _shenmue_dc_model_strip_translucent,@function
    .global _shenmue_dc_model_strip_opaque
    .type _shenmue_dc_model_strip_opaque,@function
    .global _shenmue_dc_model_clipped_strip_punchthrough
    .type _shenmue_dc_model_clipped_strip_punchthrough,@function
    .global _shenmue_dc_model_clipped_strip_translucent
    .type _shenmue_dc_model_clipped_strip_translucent,@function
    .global _shenmue_dc_model_clipped_strip_opaque
    .type _shenmue_dc_model_clipped_strip_opaque,@function
    .global _shenmue_dc_model_clip_emit_triangle
    .type _shenmue_dc_model_clip_emit_triangle,@function
    .global _shenmue_dc_model_clip_emit_vertex
    .type _shenmue_dc_model_clip_emit_vertex,@function
    .global _shenmue_dc_model_clip_near_edges
    .type _shenmue_dc_model_clip_near_edges,@function
    .global _shenmue_dc_model_clip_load_vertex
    .type _shenmue_dc_model_clip_load_vertex,@function
    .global _shenmue_dc_model_clip_edge_vertex
    .type _shenmue_dc_model_clip_edge_vertex,@function
    .global _shenmue_dc_model_clip_store_vertex
    .type _shenmue_dc_model_clip_store_vertex,@function
    .global _shenmue_dc_model_clip_interpolate
    .type _shenmue_dc_model_clip_interpolate,@function
    .global _shenmue_dc_model_strip_material
    .type _shenmue_dc_model_strip_material,@function
    .global _shenmue_dc_model_strip_texture_scale
    .type _shenmue_dc_model_strip_texture_scale,@function
    .global _shenmue_dc_draw_model_strips
    .type _shenmue_dc_draw_model_strips,@function
_shenmue_dc_model_strip_punchthrough:
    mov.l	@(80,gbr),r0
    mov	r0,r12
    mov.l	.L904c,r1
    bra	.L9058
    mov	#16,r0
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
_shenmue_dc_model_strip_translucent:
    mov.l	@(88,gbr),r0
    mov	r0,r12
    mov.l	.L9050,r1
    bra	.L9058
    mov	#8,r0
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
_shenmue_dc_model_strip_opaque:
    mov.l	@(72,gbr),r0
    mov	r0,r12
    mov.l	.L9054,r1
    bra	.L9058
    mov	#0,r0
    nop
.L904c:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x50
.L9050:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x58
.L9054:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x48
.L9058:
    ldc	r1,r3_bank
    mov.l	.L9090,r1
    mov.l	.L90a0,r2
    mov.l	@r2,r2
    mov.l	@(r0,r2),r2
    shlr16	r2
    shlr8	r2
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    add	#4,r4
    mov.l	@(0,r4),r1
    mov	#48,r0
    not	r0,r0
    and	r0,r1
    mov	r12,r7
    mov.l	@(4,r4),r2
    add	#32,r7
    mov.l	@(8,r4),r3
    mov.l	@(12,r4),r5
    mov.l	.L90a4,r6
    mov.l	r1,@(0,r12)
    mov.l	r2,@(4,r12)
    mov.l	r3,@(8,r12)
    add	#16,r4
    mov.l	r5,@(12,r12)
    pref	@r12
    bra	.L90ac
    add	#32,r12
.L9090:
    .long	0xff000038
    nop
    nop
    nop
    nop
    nop
    nop
.L90a0:
    .long	_kmiCurrentVertexBuff
.L90a4:
    .long	.L9b08
    .long	.L9b04
.L90ac:
    mov	#-1,r5
    mov.l	@r4+,r11
.L90b0:
    mov.l	@r4+,r8
    cmp/pz	r8
    bt	.L90b8
    neg	r8,r8
.L90b8:
    mov	r4,r13
    mov.l	@r4,r0
    tst	#1,r0
    bf.s	.L90c6
    add	#36,r4
    add	#-32,r4
    sub	r0,r13
.L90c6:
    fmov	@r13+,fr8
    fmov	@r13+,fr9
    fmov	@r13+,fr10
    fldi1	fr11
    ftrv	xmtrx,fv8
    add	#12,r13
    fldi1	fr10
    mov.w	@r13+,r2
    mov.w	@r13+,r3
    mov.l	@r13+,r6
    mov.l	@r13,r7
    fdiv	fr11,fr10
    add	#32,r12
    lds	r2,fpul
    float	fpul,fr12
    lds	r3,fpul
    float	fpul,fr13
    mov.l	r7,@-r12
    mov.l	r6,@-r12
    fmul	fr3,fr12
    fmul	fr3,fr13
    dt	r8
    fmul	fr10,fr8
    fmul	fr10,fr9
    fmov	fr12,@-r12
    fmov	fr13,@-r12
    fmov	fr10,@-r12
    fmov	fr9,@-r12
    fmov	fr8,@-r12
    bt	.L910a
    mov.l	r12,@-r12
    pref	@r12
    bra	.L90b8
    add	#32,r12
.L910a:
    mov.l	r5,@-r12
    dt	r11
    pref	@r12
    bf.s	.L90b0
    add	#32,r12
    stc	r3_bank,r3
    rts
    mov.l	r12,@r3
    .short	0x0
    .long	0x0
_shenmue_dc_model_clipped_strip_punchthrough:
    mov.l	@(80,gbr),r0
    mov	r0,r12
    mov.l	.L916c,r1
    bra	.L91cc
    mov	#16,r0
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
_shenmue_dc_model_clipped_strip_translucent:
    mov.l	@(88,gbr),r0
    mov	r0,r12
    mov.l	.L9170,r1
    bra	.L91cc
    mov	#8,r0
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
_shenmue_dc_model_clipped_strip_opaque:
    mov.l	@(72,gbr),r0
    mov	r0,r12
    mov.l	.L9174,r1
    bra	.L91cc
    mov	#0,r0
    nop
.L916c:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x50
.L9170:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x58
.L9174:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x48
    ldc	r1,r3_bank
    mov.l	.L91c0,r1
    mov.l	.L9220,r2
    mov.l	@r2,r2
    mov.l	@(r0,r2),r2
    shlr16	r2
    shlr8	r2
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    add	#4,r4
    mov.l	@(0,r4),r1
    mov	#48,r0
    not	r0,r0
    and	r0,r1
    mov	#2,r0
    mov	r12,r7
    shll16	r0
    mov.l	@(4,r4),r2
    add	#32,r7
    mov.l	@(8,r4),r3
    shll8	r0
    mov.l	@(12,r4),r5
    or	r0,r2
    mov.l	.L91c4,r0
    and	r0,r3
    mov.l	.L91c8,r0
    or	r0,r3
    mov.l	.L9224,r6
    mov.l	r1,@(0,r12)
    mov.l	.L9228,r0
    mov.l	r2,@(4,r12)
    mov.l	r3,@(8,r12)
    mov.l	r5,@(12,r12)
    pref	@r12
    bra	.L922c
    add	#32,r12
.L91c0:
    .long	0xff000038
.L91c4:
    .long	0x3ffffff
.L91c8:
    .long	0x941000c0
.L91cc:
    ldc	r1,r3_bank
    mov.l	.L9204,r1
    mov.l	.L9220,r2
    mov.l	@r2,r2
    mov.l	@(r0,r2),r2
    shlr16	r2
    shlr8	r2
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    add	#4,r4
    mov.l	@(0,r4),r1
    mov	#48,r0
    not	r0,r0
    and	r0,r1
    mov	r12,r7
    mov.l	@(4,r4),r2
    add	#32,r7
    mov.l	@(8,r4),r3
    mov.l	@(12,r4),r5
    mov.l	.L9224,r6
    mov.l	r1,@(0,r12)
    mov.l	r2,@(4,r12)
    mov.l	r3,@(8,r12)
    add	#16,r4
    mov.l	r5,@(12,r12)
    pref	@r12
    bra	.L922c
    add	#32,r12
.L9204:
    .long	0xff000038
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
.L9220:
    .long	_kmiCurrentVertexBuff
.L9224:
    .long	.L9b08
.L9228:
    .long	.L9b04
.L922c:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    pref	@r4
    mov	r4,r14
    add	#32,r4
    mova	.L9418,r0
    mov	r0,r8
    add	#-16,r8
    bra	.L9244
    nop
.L9240:
    bra	.L93f6
    dt	r11
.L9244:
    mov.l	@r14+,r11
.L9246:
    mov.l	@r14+,r7
    cmp/pz	r7
    pref	@r14
    bt.s	.L9254
    mov	#-1,r5
    not	r5,r5
    neg	r7,r7
.L9254:
    mov	r14,r13
    mov.l	@r14,r1
    rotcr	r1
    bt.s	.L9264
    add	#36,r14
    shll	r1
    add	#-32,r14
    sub	r1,r13
.L9264:
    mov.l	r13,@(20,r8)
    fmov	@r13+,fr8
    fmov	@r13+,fr9
    fmov	@r13+,fr10
    fldi1	fr11
    mov	r14,r0
    ftrv	xmtrx,fv8
    fldi1	fr10
    add	#32,r0
    pref	@r14
    pref	@r0
    fdiv	fr11,fr10
    flds	fr10,fpul
    add	#16,r13
    fmov	@r13,fr11
    sts	fpul,r3
    fmul	fr10,fr8
    fmul	fr10,fr9
    cmp/hi	r10,r3
    movt	r4
    cmp/pz	r3
    movt	r9
    bf	.L9294
    not	r5,r5
.L9294:
    mov.l	@r14,r1
    dt	r7
    bt.s	.L9240
    mov	r14,r13
    rotcr	r1
    bt.s	.L92a8
    add	#36,r14
    shll	r1
    add	#-32,r14
    sub	r1,r13
.L92a8:
    mov.l	r13,@(24,r8)
    fmov	@r13+,fr12
    fmov	@r13+,fr13
    fmov	@r13+,fr14
    fldi1	fr15
    mov	r14,r0
    ftrv	xmtrx,fv12
    add	#32,r0
    pref	@r14
    fldi1	fr14
    pref	@r0
    fdiv	fr15,fr14
    add	#16,r13
    fmov	@r13,fr15
    fmul	fr14,fr12
    flds	fr14,fpul
    fmul	fr14,fr13
    sts	fpul,r3
    cmp/hi	r10,r3
    rotcl	r4
    cmp/pz	r3
    bf	.L92d6
    not	r5,r5
.L92d6:
    rotcl	r9
.L92d8:
    mov	#0,r6
    mov	r4,r0
.L92dc:
    dt	r7
    bt	.L9240
    fschg
    fmov	fr8,fr4
    mov.l	@r14,r1
    mov	#4,r2
    mov.l	@(20,r8),r13
    mov.l	@(24,r8),r3
    mov.l	r13,@(16,r8)
    mov.l	r3,@(20,r8)
    mov	r14,r13
    fmov	fr10,fr6
    fmov	fr12,fr8
    fmov	fr14,fr10
    rotcr	r1
    fschg
    bt.s	.L9306
    add	#36,r14
    shll	r1
    add	#-32,r14
    sub	r1,r13
.L9306:
    mov.l	r13,@(24,r8)
    tst	r2,r9
    subc	r2,r2
    xor	r2,r5
    fmov	@r13+,fr12
    fmov	@r13+,fr13
    fmov	@r13+,fr14
    fldi1	fr15
    pref	@r14
    mov	r14,r1
    ftrv	xmtrx,fv12
    fldi1	fr14
    add	#32,r1
    pref	@r1
    fdiv	fr15,fr14
    add	#16,r13
    fmov	@r13,fr15
    stc	r7_bank,r13
    flds	fr14,fpul
    fmul	fr14,fr12
    sts	fpul,r3
    fmul	fr14,fr13
    lds	r13,fpul
    cmp/hi	r10,r3
    rotcl	r0
    cmp/pz	r3
    and	#7,r0
    bf.s	.L9342
    nop
    not	r5,r5
.L9342:
    rotcl	r9
    cmp/eq	#7,r0
    bt	.L92dc
    cmp/eq	#0,r0
    bf.s	.L93c2
    fsts	fpul,fr3
    mov	r12,r6
    bsr	_shenmue_dc_model_clip_emit_triangle
    nop
    mov	#4,r2
.L9356:
    dt	r7
    bt.s	.L93e8
    nop
    mov.l	@r14,r1
    fschg
    tst	r2,r9
    fmov	fr8,fr4
    mov.l	@(20,r8),r13
    mov.l	@(24,r8),r3
    mov.l	r13,@(16,r8)
    mov.l	r3,@(20,r8)
    mov	r14,r13
    fmov	fr10,fr6
    subc	r2,r2
    fmov	fr12,fr8
    xor	r2,r5
    fmov	fr14,fr10
    rotcr	r1
    fschg
    bt.s	.L9386
    add	#36,r14
    shll	r1
    add	#-32,r14
    sub	r1,r13
.L9386:
    mov.l	r13,@(24,r8)
    fmov	@r13+,fr12
    fmov	@r13+,fr13
    fmov	@r13+,fr14
    pref	@r14
    fldi1	fr15
    mov	r14,r1
    ftrv	xmtrx,fv12
    add	#32,r1
    fldi1	fr14
    fdiv	fr15,fr14
    pref	@r1
    add	#16,r13
    fmov	@r13,fr15
    stc	r7_bank,r13
    flds	fr14,fpul
    fmul	fr14,fr12
    sts	fpul,r3
    lds	r13,fpul
    fmul	fr14,fr13
    cmp/hi	r10,r3
    rotcl	r4
    fsts	fpul,fr3
    tst	r4,r4
    bf	.L93cc
    bsr	_shenmue_dc_model_clip_emit_vertex
    nop
    mov	#4,r2
    bra	.L9356
    nop
.L93c2:
    mov.l	.L95f0,r2
    jsr	@r2
    mov	r0,r4
    bra	.L92d8
    nop
.L93cc:
    mov	#-1,r0
    mov.l	r0,@r12
    pref	@r12
    add	#32,r12
    mov.l	.L95f0,r2
    jsr	@r2
    mov	#1,r4
    bra	.L92d8
    nop
    mov	#-1,r0
    mov.l	r0,@r12
    pref	@r12
    bra	.L92d8
    add	#32,r12
.L93e8:
    tst	r6,r6
    bt.s	.L93f6
    dt	r11
    mov	#-1,r0
    mov.l	r0,@r12
    pref	@r12
    add	#32,r12
.L93f6:
    bt	.L93fa
    bra	.L9246
.L93fa:
    nop
    stc	r3_bank,r3
    mov.l	r12,@r3
    mov	r14,r4
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .long	0x0
    .long	0x0
    .long	0x0
    .long	0x0
.L9418:
    .long	0x0
    .long	0x0
    .long	0x0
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
_shenmue_dc_model_clip_emit_triangle:
    mov	r0,r4
    mov.l	@(16,r8),r1
    add	#16,r12
    mov.l	@(24,r1),r3
    extu.w	r3,r2
    fmov	fr6,@-r12
    shlr16	r3
    lds	r2,fpul
    fmov	fr5,@-r12
    float	fpul,fr1
    lds	r3,fpul
    mov	#28,r0
    fmov	fr4,@-r12
    float	fpul,fr2
    mov.l	r6,@-r12
    fmul	fr3,fr1
    fmul	fr3,fr2
    flds	fr7,fpul
    mov.l	@(32,r1),r1
    sts	fpul,r2
    mov.l	r2,@(24,r12)
    mov.l	r1,@(28,r12)
    mov	#20,r0
    mov	#16,r2
    fmov	fr1,@(r0,r12)
    mov	r2,r0
    fmov	fr2,@(r0,r12)
    pref	@r12
    mov.l	@(20,r8),r1
    add	#48,r12
    mov.l	@(24,r1),r3
    extu.w	r3,r2
    fmov	fr10,@-r12
    shlr16	r3
    lds	r2,fpul
    fmov	fr9,@-r12
    float	fpul,fr1
    lds	r3,fpul
    mov	#28,r0
    fmov	fr8,@-r12
    float	fpul,fr2
    mov.l	r6,@-r12
    fmul	fr3,fr1
    fmul	fr3,fr2
    flds	fr11,fpul
    mov.l	@(32,r1),r1
    sts	fpul,r2
    mov.l	r2,@(24,r12)
    mov.l	r1,@(28,r12)
    mov	#16,r2
    mov	#20,r0
    fmov	fr1,@(r0,r12)
    mov	r2,r0
    fmov	fr2,@(r0,r12)
    pref	@r12
    mov.l	@(24,r8),r1
    add	#48,r12
    mov.l	@(24,r1),r3
    extu.w	r3,r2
    fmov	fr14,@-r12
    shlr16	r3
    lds	r2,fpul
    fmov	fr13,@-r12
    float	fpul,fr1
    lds	r3,fpul
    mov	#28,r0
    fmov	fr12,@-r12
    float	fpul,fr2
    mov.l	r6,@-r12
    fmul	fr3,fr1
    fmul	fr3,fr2
    flds	fr15,fpul
    mov.l	@(32,r1),r1
    sts	fpul,r2
    mov.l	r2,@(24,r12)
    mov.l	r1,@(28,r12)
    mov	#16,r2
    mov	#20,r0
    fmov	fr1,@(r0,r12)
    mov	r2,r0
    rts
    fmov	fr2,@(r0,r12)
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
_shenmue_dc_model_clip_emit_vertex:
    pref	@r12
    mov.l	@(24,r8),r1
    add	#48,r12
    mov.l	@(24,r1),r3
    extu.w	r3,r2
    fmov	fr14,@-r12
    shlr16	r3
    lds	r2,fpul
    fmov	fr13,@-r12
    float	fpul,fr1
    lds	r3,fpul
    mov	#28,r0
    fmov	fr12,@-r12
    float	fpul,fr2
    mov.l	r6,@-r12
    fmul	fr3,fr1
    fmul	fr3,fr2
    mov	#0,r3
    flds	fr15,fpul
    mov.l	@(32,r1),r1
    sts	fpul,r2
    mov.l	r2,@(24,r12)
    mov.l	r1,@(28,r12)
    mov	#20,r0
    mov	#16,r2
    fmov	fr1,@(r0,r12)
    mov	r2,r0
    rts
    fmov	fr2,@(r0,r12)
    nop
    .long	__Q37shenmue2dc3sdk.g_lightSpecularEnabled
    .long	__Q37shenmue2dc3sdk.g_ambientLight
    .long	__Q37shenmue2dc3sdk.g_lightRecords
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
_shenmue_dc_model_clip_near_edges:
    mov.l	r13,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r7,@-r15
    mov.l	r6,@-r15
    mov.l	r5,@-r15
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    mov.l	r14,@-r15
    mov.l	r4,@-r15
    mov.l	r3,@-r15
    mov.l	r2,@-r15
    mov.l	r1,@-r15
    mov.l	r0,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    stc	r7_bank,r1
    mov	#7,r2
    and	r2,r4
    lds	r1,fpul
    mova	.L95f4,r0
    fsts	fpul,fr14
    shll2	r4
    add	r4,r0
    mov.l	@r0,r0
    jsr	@r0
    nop
    lds.l	@r15+,pr
    mov.l	@r15+,r0
    mov.l	@r15+,r1
    mov.l	@r15+,r2
    mov.l	@r15+,r3
    mov.l	@r15+,r4
    mov.l	@r15+,r14
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    mov.l	@r15+,r5
    mov.l	@r15+,r6
    mov.l	@r15+,r7
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    rts
    mov.l	@r15+,r13
    nop
.L95f0:
    .long	_shenmue_dc_model_clip_near_edges
.L95f4:
    .long	0x0
    .long	.L9620
    .long	.L9660
    .long	.L96a0
    .long	.L96e0
    .long	.L9720
    .long	.L9760
    .long	.L97a0
    nop
    nop
    nop
    nop
    nop
    nop
.L9620:
    sts.l	pr,@-r15
    mov	r12,r4
    mov	#44,r11
    mov	#16,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    mov	#60,r11
    mov	#20,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    mov	#44,r11
    mov	#16,r1
    mov	#76,r2
    mov	#24,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#-1,r4
    mov	#60,r11
    mov	#20,r1
    mov	#76,r2
    mov	#24,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    lds.l	@r15+,pr
    rts
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L9660:
    sts.l	pr,@-r15
    mov	r12,r4
    mov	#44,r11
    mov	#16,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    mov	#44,r11
    mov	#16,r1
    mov	#60,r2
    mov	#20,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#76,r11
    mov	#24,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    mov	#-1,r4
    mov	#76,r11
    mov	#24,r1
    mov	#60,r2
    mov	#20,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    lds.l	@r15+,pr
    rts
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L96a0:
    sts.l	pr,@-r15
    mov	r12,r4
    mov	#44,r11
    mov	#16,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    mov	#44,r11
    mov	#16,r1
    mov	#60,r2
    mov	#20,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#-1,r4
    mov	#44,r11
    mov	#16,r1
    mov	#76,r2
    mov	#24,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    lds.l	@r15+,pr
    rts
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
.L96e0:
    sts.l	pr,@-r15
    mov	r12,r4
    mov	#60,r11
    mov	#20,r1
    mov	#44,r2
    mov	#16,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#60,r11
    mov	#20,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    mov	#76,r11
    mov	#24,r1
    mov	#44,r2
    mov	#16,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#-1,r4
    mov	#76,r11
    mov	#24,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    lds.l	@r15+,pr
    rts
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L9720:
    sts.l	pr,@-r15
    mov	r12,r4
    mov	#60,r11
    mov	#20,r1
    mov	#44,r2
    mov	#16,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#60,r11
    mov	#20,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    mov	#-1,r4
    mov	#60,r11
    mov	#20,r1
    mov	#76,r2
    mov	#24,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    lds.l	@r15+,pr
    rts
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
.L9760:
    sts.l	pr,@-r15
    mov	r12,r4
    mov	#76,r11
    mov	#24,r1
    mov	#44,r2
    mov	#16,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#76,r11
    mov	#24,r1
    mov	#60,r2
    mov	#20,r3
    bsr	_shenmue_dc_model_clip_edge_vertex
    nop
    mov	#-1,r4
    mov	#76,r11
    mov	#24,r1
    bsr	_shenmue_dc_model_clip_load_vertex
    nop
    lds.l	@r15+,pr
    rts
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
.L97a0:
    trapa	#30
    bra	.L9760
    nop
    rts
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
_shenmue_dc_model_clip_load_vertex:
    add	r8,r1
    mov.l	@r1,r1
    add	r14,r11
    mov.l	@(24,r1),r2
    fmov	@r11+,fr4
    extu.w	r2,r3
    fmov	@r11+,fr5
    shlr16	r2
    fmov	@r11+,fr6
    lds	r2,fpul
    float	fpul,fr8
    lds	r3,fpul
    fmov	@r11,fr15
    float	fpul,fr9
    add	#32,r1
    bra	_shenmue_dc_model_clip_store_vertex
    fmov	@r1+,fr11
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
    nop
_shenmue_dc_model_clip_edge_vertex:
    sts.l	pr,@-r15
    add	r8,r1
    mov.l	@r1,r1
    add	r14,r11
    mov.l	@(24,r1),r6
    extu.w	r6,r7
    fmov	@r11+,fr4
    shlr16	r6
    lds	r7,fpul
    fmov	@r11+,fr5
    float	fpul,fr1
    lds	r6,fpul
    fmov	@r11+,fr6
    float	fpul,fr0
    add	r8,r3
    mov.l	@r3,r3
    add	r14,r2
    mov.l	@(24,r3),r6
    extu.w	r6,r7
    fmov	@r2+,fr8
    shlr16	r6
    lds	r7,fpul
    fmov	@r2+,fr9
    float	fpul,fr12
    lds	r6,fpul
    fmov	@r2+,fr10
    float	fpul,fr11
    mov.l	.L9a18,r5
    bsr	_shenmue_dc_model_clip_interpolate
    fmov	@r5,fr3
    bsr	_shenmue_dc_model_clip_store_vertex
    fldi0	fr11
    lds.l	@r15+,pr
    rts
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
_shenmue_dc_model_clip_store_vertex:
    fmul	fr14,fr8
    add	#32,r12
    fmul	fr14,fr9
    fmov	fr11,@-r12
    fmov	fr15,@-r12
    fmov	fr9,@-r12
    fmov	fr8,@-r12
    fmov	fr6,@-r12
    fmov	fr5,@-r12
    fmov	fr4,@-r12
    mov.l	r4,@-r12
    pref	@r12
    rts
    add	#32,r12
    nop
    nop
_shenmue_dc_model_clip_interpolate:
    fldi1	fr2
    fdiv	fr6,fr2
    fmov	fr2,fr7
    fmul	fr2,fr4
    fmul	fr2,fr5
    fldi1	fr2
    fdiv	fr10,fr2
    fmov	fr2,fr13
    fmul	fr2,fr8
    fmul	fr2,fr9
    fsub	fr3,fr7
    fsub	fr3,fr13
    fabs	fr7
    fabs	fr13
    fmov	fr7,fr2
    fadd	fr13,fr2
    fdiv	fr2,fr7
    fdiv	fr2,fr13
    fmul	fr13,fr4
    fmul	fr13,fr5
    fmul	fr7,fr8
    fmul	fr7,fr9
    fadd	fr8,fr4
    fadd	fr9,fr5
    fldi1	fr6
    fdiv	fr3,fr6
    fmul	fr6,fr4
    fmul	fr6,fr5
    fmul	fr13,fr0
    fmul	fr13,fr1
    fmul	fr7,fr11
    fmul	fr7,fr12
    fadd	fr0,fr11
    fadd	fr1,fr12
    fmov	fr11,fr8
    fmov	fr12,fr9
    mov.l	@r11,r6
    mova	.L9a14,r0
    fmov	@r0,fr2
    fmul	fr2,fr13
    mov	#-1,r0
    extu.b	r0,r0
    ftrc	fr13,fpul
    mov	r0,r13
    shll16	r0
    sts	fpul,r10
    or	r0,r13
    mov	r6,r5
    and	r13,r6
    mul.l	r10,r6
    sts	macl,r6
    shlr8	r6
    and	r13,r6
    shlr8	r5
    and	r13,r5
    mul.l	r10,r5
    sts	macl,r5
    shlr8	r5
    and	r13,r5
    shll8	r5
    add	r5,r6
    fmul	fr2,fr7
    ftrc	fr7,fpul
    sts	fpul,r10
    mov.l	@r2,r0
    mov	r0,r5
    and	r13,r0
    mul.l	r10,r0
    sts	macl,r0
    shlr8	r0
    and	r13,r0
    shlr8	r5
    and	r13,r5
    mul.l	r10,r5
    sts	macl,r5
    shlr8	r5
    and	r13,r5
    shll8	r5
    add	r0,r5
    mov	#1,r0
    shll8	r0
    or	#1,r0
    shll8	r0
    or	#1,r0
    shll8	r0
    not	r0,r0
    clrt
    and	r0,r6
    and	r0,r5
    addc	r6,r5
    not	r0,r0
    mov	#-1,r10
    bf.s	.L9948
    extu.b	r10,r10
    mov	r10,r13
    shll8	r5
    shll16	r13
    shlr8	r5
    shll8	r13
    or	r13,r5
.L9948:
    tst	r5,r0
    bt	.L9968
    extu.w	r0,r0
    tst	r5,r0
    bt	.L9954
    or	r10,r5
.L9954:
    shll8	r0
    shll8	r10
    tst	r5,r0
    bt	.L995e
    or	r10,r5
.L995e:
    shll8	r0
    shll8	r10
    tst	r5,r0
    bt	.L9968
    or	r10,r5
.L9968:
    lds	r5,fpul
    fsts	fpul,fr15
    mov.l	@(32,r1),r6
    mova	.L9a14,r0
    fmov	@r0,fr2
    fmul	fr2,fr13
    mov	#-1,r0
    extu.b	r0,r0
    ftrc	fr13,fpul
    mov	r0,r13
    shll16	r0
    sts	fpul,r10
    or	r0,r13
    mov	r6,r5
    and	r13,r6
    mul.l	r10,r6
    sts	macl,r6
    shlr8	r6
    and	r13,r6
    shlr8	r5
    and	r13,r5
    mul.l	r10,r5
    sts	macl,r5
    shlr8	r5
    and	r13,r5
    shll8	r5
    add	r5,r6
    fmul	fr2,fr7
    ftrc	fr7,fpul
    sts	fpul,r10
    mov.l	@(32,r3),r0
    mov	r0,r5
    and	r13,r0
    mul.l	r10,r0
    sts	macl,r0
    shlr8	r0
    and	r13,r0
    shlr8	r5
    and	r13,r5
    mul.l	r10,r5
    sts	macl,r5
    shlr8	r5
    and	r13,r5
    shll8	r5
    add	r0,r5
    mov	#1,r0
    shll8	r0
    or	#1,r0
    shll8	r0
    or	#1,r0
    shll8	r0
    not	r0,r0
    clrt
    and	r0,r6
    and	r0,r5
    addc	r6,r5
    not	r0,r0
    mov	#-1,r10
    bf.s	.L99ec
    extu.b	r10,r10
    mov	r10,r13
    shll8	r5
    shll16	r13
    shlr8	r5
    shll8	r13
    or	r13,r5
.L99ec:
    tst	r5,r0
    bt	.L9a0c
    extu.w	r0,r0
    tst	r5,r0
    bt	.L99f8
    or	r10,r5
.L99f8:
    shll8	r0
    shll8	r10
    tst	r5,r0
    bt	.L9a02
    or	r10,r5
.L9a02:
    shll8	r0
    shll8	r10
    tst	r5,r0
    bt	.L9a0c
    or	r10,r5
.L9a0c:
    lds	r5,fpul
    fsts	fpul,fr11
    rts
    nop
.L9a14:
    .long	0x437f0000
.L9a18:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x1c
    nop
    nop
_shenmue_dc_model_strip_material:
    mov.l	.L9abc,r2
    mova	.L9ac0,r0
    add	#4,r4
    fmov	@r0,fr7
    mov.l	@r4+,r5
    extu.w	r5,r6
    shlr16	r5
    fmov	@r2+,fr4
    fmov	@r2+,fr5
    fmov	@r2,fr6
    swap.w	r5,r0
    fmul	fr7,fr4
    xtrct	r6,r0
    fmul	fr7,fr5
    mov.l	r0,@(96,gbr)
    fmul	fr7,fr6
    extu.b	r5,r2
    lds	r2,fpul
    shlr8	r5
    float	fpul,fr0
    mov.l	.L9ac4,r1
    extu.b	r5,r5
    lds	r5,fpul
    float	fpul,fr1
    fmul	fr6,fr0
    mov.l	@r4+,r5
    extu.b	r6,r2
    lds	r2,fpul
    extu.w	r5,r3
    float	fpul,fr2
    shlr16	r5
    shlr8	r6
    fmul	fr5,fr1
    fmov	fr0,@r1
    extu.b	r6,r6
    lds	r6,fpul
    float	fpul,fr0
    extu.b	r5,r2
    fmul	fr4,fr2
    shlr8	r5
    lds	r2,fpul
    extu.b	r5,r5
    fmov	fr1,@-r1
    float	fpul,fr1
    lds	r5,fpul
    fmul	fr7,fr0
    fmov	fr2,@-r1
    extu.b	r3,r2
    float	fpul,fr2
    lds	r2,fpul
    fmov	fr0,@-r1
    float	fpul,fr0
    add	#28,r1
    fmul	fr6,fr1
    fmul	fr5,fr2
    fmul	fr4,fr0
    fmov	fr1,@r1
    mov	#0,r0
    fmov	fr2,@-r1
    shlr8	r3
    fmov	fr0,@-r1
    mov.l	r0,@-r1
    extu.b	r3,r3
    mov	#17,r1
    cmp/ge	r1,r3
    bf	.L9aa8
    bra	.L9ab0
    mov	#10,r3
.L9aa8:
    mov	#9,r1
    cmp/ge	r1,r3
    bf	.L9ab0
    mov	r1,r3
.L9ab0:
    shll2	r3
    mov.l	.L9ab8,r1
    rts
    mov.l	r3,@r1
.L9ab8:
    .long	_ShadeSingleLightVertices+0x120
.L9abc:
    .long	__Q37shenmue2dc3sdk.g_lightRecords+0x18
.L9ac0:
    .long	0x3b808080
.L9ac4:
    .long	.L9b14
    .long	.L9b24
    .long	.L9b28
    .long	.L9b2c
    nop
    nop
    nop
    nop
    nop
    nop
_shenmue_dc_model_strip_texture_scale:
    mov.l	@(4,r4),r0
    add	r1,r4
    lds	r0,fpul
    float	fpul,fr0
    fldi1	fr3
    fdiv	fr0,fr3
    flds	fr3,fpul
    sts	fpul,r0
    rts
    ldc	r0,r7_bank
    .long	0x0
    .long	0x0
    .long	0x0
.L9b00:
    .long	0x0
.L9b04:
    .long	0x0
.L9b08:
    .long	0x0
    .long	0x0
    .long	0x0
.L9b14:
    .long	0x0
    .long	0x0
    .long	0x0
    .long	0x0
.L9b24:
    .long	0x0
.L9b28:
    nop
    nop
.L9b2c:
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
_shenmue_dc_draw_model_strips:
    mov.l	.L9b98,r0
    mov	#0,r1
    mov.l	r1,@r0
    mov.l	.L9b9c,r1
    mov.l	r14,@-r15
    mov	#-32,r7
    mov.l	r13,@-r15
    shll16	r7
    mov.l	r12,@-r15
    shll8	r7
    mov.l	r11,@-r15
    not	r7,r2
    mov.l	@r1,r1
    mov.l	r10,@-r15
    shlr	r2
    mov.l	r9,@-r15
    shlr2	r2
    mov.l	r8,@-r15
    mova	.L9ca8,r0
    sts.l	pr,@-r15
    stc.l	gbr,@-r15
    mov.l	@(0,r1),r12
    mov.l	@(16,r1),r11
    mov	r0,r3
    mov.l	@(8,r1),r0
    ldc.l	@r3+,gbr
    lds	r3,pr
    and	r2,r12
    and	r2,r11
    fmov	fr15,@-r15
    and	r2,r0
    fmov	fr14,@-r15
    or	r7,r12
    or	r7,r11
    fmov	fr13,@-r15
    or	r7,r0
    fmov	fr12,@-r15
    mov.l	r0,@(80,gbr)
    mov	r11,r0
    mov.l	r0,@(88,gbr)
    mov	r12,r0
    bra	.L9ba0
    mov.l	r0,@(72,gbr)
    nop
.L9b98:
    .long	.L9b00
.L9b9c:
    .long	_kmiCurrentVertexBuff
.L9ba0:
    mov	#0,r14
    mov	r4,r13
    add	#16,r4
    mov.l	@(40,gbr),r0
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fldi1	fr3
    fmov	@r4,fr4
    mov.l	.L9c70,r3
    ftrv	xmtrx,fv0
    lds	r0,fpul
    fsts	fpul,fr6
    fmov	@r3,fr5
    fmov	fr2,fr15
    fneg	fr2
    fmul	fr6,fr4
    mov.l	.L9c74,r3
    fmov	@r3,fr9
    fmov	fr2,fr7
    fmov	fr2,fr8
    fadd	fr4,fr7
    fsub	fr4,fr8
    fcmp/gt	fr9,fr8
    bf	.L9bd8
    sett
    rotcl	r14
    shll2	r14
.L9bd8:
    fcmp/gt	fr7,fr9
    bf	.L9be0
    bra	.L9c62
    nop
.L9be0:
    fcmp/gt	fr5,fr8
    bf	.L9be8
    bra	.L9c62
    nop
.L9be8:
    mova	.L9c88,r0
    mov.l	@r0,r0
    mov	#4,r3
    fmov	fr15,fr2
    fmov	fr4,fr15
.L9bf2:
    fschg
    fmov	@r0+,fr4
    fmov	@r0+,fr6
    fipr	fv0,fv4
    fcmp/gt	fr7,fr15
    fschg
    bf	.L9c62
    dt	r3
    bf	.L9bf2
    sts.l	pr,@-r15
    mov.l	.L9c78,r3
    jsr	@r3
    mov	#0,r4
    mova	.L9c80,r0
    mov.l	.L9c7c,r3
    mov.l	@r0+,r1
    fmov	@r1,fr4
    mov.l	@r0+,r1
    jsr	@r3
    fmov	@r1,fr5
    mov.l	.L9c8c,r1
    mov.l	@(68,gbr),r0
    mov	r0,r3
    mov.l	@(16,gbr),r0
    mov.l	@(4,r13),r4
    mov.l	@(8,r13),r6
    mov	r13,r7
    mova	.L9c98,r0
    mov.l	.L9c9c,r10
    fmov	@r0,fr3
    mov	#-16,r1
    mova	.L9c68,r0
    mov.l	@(r0,r14),r14
    shll16	r1
    mov.l	@(12,r13),r4
    shll8	r1
    mov.l	@r10,r10
    mov	#0,r2
    ldc	r2,r3_bank
    ldc	r1,r4_bank
    mov.l	@r4,r0
.L9c44:
    mov	r0,r1
    shlr8	r1
    exts.b	r0,r0
    cmp/pz	r0
    bf.s	.L9c5a
    shll2	r0
    mov.l	@(r0,r14),r3
    jsr	@r3
    nop
    bra	.L9c44
    mov.l	@r4,r0
.L9c5a:
    mov.l	.L9ca0,r3
    lds.l	@r15+,pr
    jmp	@r3
    mov	#1,r4
.L9c62:
    rts
    nop
    nop
.L9c68:
    .long	.L9d10
    .long	.L9d30
.L9c70:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x20
.L9c74:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x1c
.L9c78:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.L9c7c:
    .long	_PrepareShadowVolumeProjection__Q27shenmue2s2v
.L9c80:
    .long	__Q27shenmue12matrix_stack.g_projectionViewportWidth
    .long	__Q27shenmue12matrix_stack.g_projectionViewportHeight
.L9c88:
    .long	__Q37shenmue2dc3sdk.g_mt7ProjectionFrustumPlanes
.L9c8c:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x2c
    .long	_kmiCurrentVertexBuff
    .long	0x3ffffff
.L9c98:
    .long	0x3b800000
.L9c9c:
    .long	__Q37shenmue2dc3sdk.g_graphicsState+0x24
.L9ca0:
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .long	__Q37shenmue2dc3sdk.g_lightProcessingEnabled
.L9ca8:
    .long	__Q37shenmue2dc3sdk.g_graphicsState
.L9cac:
    mov.l	.L9d0c,r1
    mov	#-1,r5
    mov.l	@(72,gbr),r0
    shlr2	r5
    fmov	@r15+,fr12
    shlr2	r5
    fmov	@r15+,fr13
    mov	r0,r6
    mov.l	@(88,gbr),r0
    mov	r0,r9
    mov.l	@(80,gbr),r0
    shlr2	r5
    mov.l	@r1,r1
    not	r5,r2
    fmov	@r15+,fr14
    mov	#127,r7
    fmov	@r15+,fr15
    shll16	r7
    mov.l	@(0,r1),r3
    shll8	r7
    mov.l	@(8,r1),r4
    mov.l	@(16,r1),r8
    shlr	r7
    ldc.l	@r15+,gbr
    and	r2,r3
    and	r2,r4
    and	r2,r8
    and	r5,r6
    and	r5,r0
    and	r5,r9
    or	r3,r6
    mov.l	r6,@(0,r1)
    or	r4,r0
    mov.l	r0,@(8,r1)
    or	r8,r9
    mov.l	r9,@(16,r1)
    mov	r7,r0
    mov.l	r0,@(40,gbr)
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    nop
.L9d0c:
    .long	_kmiCurrentVertexBuff
.L9d10:
    .long	_shenmue_dc_model_clipped_strip_opaque
    .long	_shenmue_dc_model_clipped_strip_punchthrough
    .long	_shenmue_dc_model_clipped_strip_translucent
    .long	_shenmue_dc_model_clipped_strip_opaque
    .long	_shenmue_dc_model_clipped_strip_punchthrough
    .long	_shenmue_dc_model_clipped_strip_translucent
    .long	_shenmue_dc_model_strip_material
    .long	_shenmue_dc_model_strip_texture_scale
.L9d30:
    .long	_shenmue_dc_model_strip_opaque
    .long	_shenmue_dc_model_strip_punchthrough
    .long	_shenmue_dc_model_strip_translucent
    .long	_shenmue_dc_model_strip_opaque
    .long	_shenmue_dc_model_strip_punchthrough
    .long	_shenmue_dc_model_strip_translucent
    .long	_shenmue_dc_model_strip_material
    .long	_shenmue_dc_model_strip_texture_scale
    .long	0x0
    .long	0x0
    .long	0x0
    .long	0x0
    .size _shenmue_dc_model_strip_punchthrough,_shenmue_dc_model_strip_translucent-_shenmue_dc_model_strip_punchthrough
    .size _shenmue_dc_model_strip_translucent,_shenmue_dc_model_strip_opaque-_shenmue_dc_model_strip_translucent
    .size _shenmue_dc_model_strip_opaque,_shenmue_dc_model_clipped_strip_punchthrough-_shenmue_dc_model_strip_opaque
    .size _shenmue_dc_model_clipped_strip_punchthrough,_shenmue_dc_model_clipped_strip_translucent-_shenmue_dc_model_clipped_strip_punchthrough
    .size _shenmue_dc_model_clipped_strip_translucent,_shenmue_dc_model_clipped_strip_opaque-_shenmue_dc_model_clipped_strip_translucent
    .size _shenmue_dc_model_clipped_strip_opaque,_shenmue_dc_model_clip_emit_triangle-_shenmue_dc_model_clipped_strip_opaque
    .size _shenmue_dc_model_clip_emit_triangle,_shenmue_dc_model_clip_emit_vertex-_shenmue_dc_model_clip_emit_triangle
    .size _shenmue_dc_model_clip_emit_vertex,_shenmue_dc_model_clip_near_edges-_shenmue_dc_model_clip_emit_vertex
    .size _shenmue_dc_model_clip_near_edges,_shenmue_dc_model_clip_load_vertex-_shenmue_dc_model_clip_near_edges
    .size _shenmue_dc_model_clip_load_vertex,_shenmue_dc_model_clip_edge_vertex-_shenmue_dc_model_clip_load_vertex
    .size _shenmue_dc_model_clip_edge_vertex,_shenmue_dc_model_clip_store_vertex-_shenmue_dc_model_clip_edge_vertex
    .size _shenmue_dc_model_clip_store_vertex,_shenmue_dc_model_clip_interpolate-_shenmue_dc_model_clip_store_vertex
    .size _shenmue_dc_model_clip_interpolate,_shenmue_dc_model_strip_material-_shenmue_dc_model_clip_interpolate
    .size _shenmue_dc_model_strip_material,_shenmue_dc_model_strip_texture_scale-_shenmue_dc_model_strip_material
    .size _shenmue_dc_model_strip_texture_scale,_shenmue_dc_draw_model_strips-_shenmue_dc_model_strip_texture_scale
    .size _shenmue_dc_draw_model_strips,.-_shenmue_dc_draw_model_strips

#endif
