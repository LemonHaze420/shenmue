#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.shenmue_dc_draw_particle_channels,"ax",@progbits
    .align 5
    .global _shenmue_dc_draw_particle_channels
    .type _shenmue_dc_draw_particle_channels,@function
_shenmue_dc_draw_particle_channels:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    mova	.Lpd01e0,r0
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    sts.l	pr,@-r15
    fmov	@r0+,fr0
    fmov	@r0+,fr1
    fmov	@r0+,fr2
    mova	.Lpd0238,r0
    fmul	fr2,fr1
    fmov	fr1,@-r0
    fmul	fr2,fr0
    fneg	fr1
    fmov	fr0,@-r0
    mova	.Lpd0214,r0
    fmov	fr1,@r0
    add	#-20,r0
    fmov	fr0,@r0
    mov.l	.Lpd01b0,r1
    jsr	@r1
    mov	r0,r4
    mov.l	.Lpd01b8,r1
    mov.l	.Lpd01ac,r4
    jsr	@r1
    mov.l	@r4,r4
    mova	.Lpd02c0,r0
    mov.l	.Lpd01c0,r1
    mov	#0,r5
    jsr	@r1
    mov	r0,r4
    fschg
    mova	.Lpd0250,r0
    fmov	fr5,@-r0
    mov.l	.Lpd01bc,r1
    fmov	fr1,@-r0
    fschg
    jsr	@r1
    nop
    mova	.Lpd01a0,r0
    mov.l	@r0+,r7
    mov.l	@r7,r3
    mov.l	r3,@-r15
    mov.l	@r3,r6
    mov.l	@r0+,r2
    mov.l	r2,@-r15
    and	r2,r6
    mov.l	@r0+,r5
    or	r5,r6
    ldc	r6,r1_bank
    mov.l	@(8,r3),r6
    and	r2,r6
    or	r5,r6
    ldc	r6,r2_bank
    mov	#16,r11
    mov.l	.Lpd0180,r14
.Lpd007e:
    mov.l	@r14,r1
    shll	r1
    mov.l	@(4,r14),r13
    bf.s	.Lpd012c
    mov.l	@(8,r14),r9
    mova	.Lpd0240,r0
    fmov	@r0,fr12
    add	#12,r0
    fmov	@r0,fr13
    mov	r14,r0
    add	#84,r0
    fmov	@r0+,fr8
    fmul	fr8,fr12
    fmov	@r0,fr9
    fmul	fr9,fr13
    shll	r1
    mov	r1,r8
    stc	r2_bank,r12
    mov	#1,r7
    mov	#12,r3
    bt	.Lpd00ae
    stc	r1_bank,r12
    mov	#0,r7
    mov	#16,r3
.Lpd00ae:
    ldc	r7,r3_bank
    mov.l	.Lpd00f8,r7
    mov.l	r3,@(0,r7)
    mov.l	r3,@(4,r7)
    mov	r14,r0
    add	#92,r0
    mov.l	@r0,r3
    add	#-80,r0
    mov	r0,r4
    add	#20,r12
    mov.l	r3,@-r12
    add	#12,r4
    mov.l	@r4,r7
    mov.l	r7,@-r12
    add	#-4,r4
    mov.l	@r4,r7
    mov.l	r7,@-r12
    add	#-4,r4
    mov.l	@r4,r7
    mov.l	r7,@-r12
    add	#-4,r4
    mov.l	@r4,r7
    mov.l	r7,@-r12
    pref	@r12
    add	#32,r12
    mov.l	.Lpd00fc,r0
    and	r1,r0
    cmp/pl	r0
    bf	.Lpd0100
    mov	#-31,r4
    shld	r4,r8
    shll2	r8
    mova	.Lpd02a0,r0
    mov.l	@(r0,r8),r8
    bra	.Lpd011c
    mov	r1,r0
    nop
.Lpd00f8:
    .long	0xff000038
.Lpd00fc:
    .long	0x10000000
.Lpd0100:
    mov	#-27,r4
    shld	r4,r8
    shlr	r8
    bf	.Lpd0114
    shlr	r8
    shll2	r8
    mova	.Lpd0280,r0
    mov.l	@(r0,r8),r8
    bra	.Lpd011c
    nop
.Lpd0114:
    shlr	r8
    shll2	r8
    mova	.Lpd0260,r0
    mov.l	@(r0,r8),r8
.Lpd011c:
    jsr	@r8
    mov.l	@(28,r9),r1
    stc	r3_bank,r1
    cmp/pl	r1
    bt	.Lpd012a
    bra	.Lpd012c
    ldc	r12,r1_bank
.Lpd012a:
    ldc	r12,r2_bank
.Lpd012c:
    dt	r11
    bf.s	.Lpd007e
    add	#104,r14
    mov.l	.Lpd01b4,r1
    jsr	@r1
    mov	#1,r4
    stc	r1_bank,r12
    mov.l	@r15+,r2
    neg	r2,r4
    and	r2,r12
    mov.l	@r15+,r3
    mov.l	@r3,r1
    and	r4,r1
    or	r1,r12
    stc	r2_bank,r12
    mov.l	@(8,r3),r1
    and	r2,r12
    and	r4,r1
    or	r1,r12
    mov.l	r12,@(8,r3)
    mov.l	.Lpd0178,r7
    mov	#12,r3
    mov.l	r3,@(0,r7)
    mov.l	r3,@(4,r7)
    lds.l	@r15+,pr
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    nop
.Lpd0178:
    .long	0xff000038
    .long	0x00090009
.Lpd0180:
    .long	_shenmue_dc_particle_channels
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd01a0:
    .long	_kmiCurrentVertexBuff
    .long	0x03ffffff
    .long	0xe0000000
.Lpd01ac:
    .long	_shenmue_dc_matrix_stack+44
.Lpd01b0:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.Lpd01b4:
    .long	_PopCurrentMatrix__Q27shenmue2s2l
.Lpd01b8:
    .long	_MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd01bc:
    .long	_MultiplyPreviousMatrix__Q27shenmue12matrix_stackv
.Lpd01c0:
    .long	_CopyMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
    .long	_DiscardMatrices__Q27shenmue12matrix_stackl
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd01e0:
    .long	0x44200000
    .long	0x43f00000
    .long	0x3f000000
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0214:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0xbf000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0238:
    .long	0x3f000000
    .long	0x3f800000
.Lpd0240:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0250:
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd0260:
    .long	.Lpd07a0
    .long	.Lpd0be0
    .long	.Lpd04a0
    .long	.Lpd0e40
    .long	.Lpd0b40
    .long	.Lpd0b40
    .long	.Lpd0aa0
    .long	.Lpd0aa0
.Lpd0280:
    .long	.Lpd13c0
    .long	.Lpd1800
    .long	.Lpd10c0
    .long	.Lpd1a60
    .long	.Lpd1760
    .long	.Lpd1760
    .long	.Lpd16c0
    .long	.Lpd16c0
.Lpd02a0:
    .long	.Lpd0320
    .long	.Lpd03c0
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd02c0:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd0320:
    .long	0xda114f22
    .long	0xfa1bf3fd
    .long	0xfa5bfa3b
    .long	0xfa9bfa7b
    .long	0xfadbfabb
    .long	0xf3fdfafb
    .long	0xd00c6203
    .long	0x40152029
    .long	0x79408b1b
    .long	0xda0a0983
    .long	0xffa9f3fd
    .long	0xfba9fda9
    .long	0xf7a9f9a9
    .long	0xf3a9f5a9
    .long	0xf3fdf1a9
    .long	0x8d094d10
    .long	0xafee5197
    .long	0x00090009
    .long	.Lpd04a0
    .long	0x08000000
    .long	.Lpd0460
    .long	0x000b4f26
    .long	0x65e30009
    .long	0x6493410b
    .long	0x09837940
    .long	0xf3fdda07
    .long	0xfda9ffa9
    .long	0xf9a9fba9
    .long	0xf5a9f7a9
    .long	0xf1a9f3a9
    .long	0x4d10f3fd
    .long	0x51978d04
    .long	0x0009afeb
    .long	.Lpd0460
    .long	0x000b4f26
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd03c0:
    .long	0xda114f22
    .long	0xfa1bf3fd
    .long	0xfa5bfa3b
    .long	0xfa9bfa7b
    .long	0xfadbfabb
    .long	0xf3fdfafb
    .long	0xd00c6203
    .long	0x40152029
    .long	0x79208b1b
    .long	0xda0a0983
    .long	0xffa9f3fd
    .long	0xfba9fda9
    .long	0xf7a9f9a9
    .long	0xf3a9f5a9
    .long	0xf3fdf1a9
    .long	0x8d094d10
    .long	0xafee5197
    .long	0x00090009
    .long	.Lpd04a0
    .long	0x08000000
    .long	.Lpd0460
    .long	0x000b4f26
    .long	0x65e30009
    .long	0x6493410b
    .long	0x09837920
    .long	0xf3fdda07
    .long	0xfda9ffa9
    .long	0xf9a9fba9
    .long	0xf5a9f7a9
    .long	0xf1a9f3a9
    .long	0x4d10f3fd
    .long	0x51978d04
    .long	0x0009afeb
    .long	.Lpd0460
    .long	0x000b4f26
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd0460:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd04a0:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    fldi1	fr8
    mov.l	.Lpd04fc,r10
    fldi0	fr9
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
    mov.l	r1,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mova	.Lpd0720,r0
    mov.l	.Lpd0760,r6
    jsr	@r6
    mov	r0,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r1
.Lpd04d4:
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	r1,@-r15
    mov.l	.Lpd0760,r6
    jsr	@r6
    mov	#0,r4
    mov.l	@r15+,r1
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov	r14,r5
    jsr	@r1
    mov	r9,r4
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd0500
    shlr	r1
    add	#60,r9
    bra	.Lpd067e
    pref	@r9
.Lpd04fc:
    .long	.Lpd0720
.Lpd0500:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#20,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    frchg
    fldi1	fr0
    fldi0	fr1
    fldi0	fr2
    fldi0	fr4
    fldi1	fr5
    fldi0	fr6
    fldi0	fr8
    fldi0	fr9
    fldi1	fr10
    frchg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    mov.l	r4,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	.Lpd06c0,r4
    mov.l	.Lpd0770,r7
    jsr	@r7
    nop
    mov.l	.Lpd0764,r7
    jsr	@r7
    nop
    mov.l	.Lpd077c,r7
    jsr	@r7
    mov	#1,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r4
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fmov	fr12,fr0
    fneg	fr0
    fmov	fr13,fr1
    fschg
    fmov	fr0,fr4
    fmov	fr2,fr6
    fschg
    fldi1	fr7
    fsub	fr13,fr1
    fldi0	fr3
    fsub	fr13,fr1
    fschg
    ftrv	xmtrx,fv4
    fmov	fr0,fr8
    fmov	fr2,fr10
    fschg
    fldi1	fr11
    ftrv	xmtrx,fv8
    fcmp/gt	fr2,fr7
    bf	.Lpd0666
    fldi1	fr6
    fdiv	fr7,fr6
    fcmp/gt	fr2,fr11
    bf	.Lpd0666
    fldi1	fr10
    fdiv	fr11,fr10
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    add	#28,r12
    add	#60,r9
    pref	@r9
    fmov	fr6,fr7
    fmul	fr6,fr4
    fmul	fr5,fr6
    fschg
    mov.l	r7,@-r12
    fmov	fr2,@-r12
    fmov	fr6,@-r12
    fschg
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    fschg
    fmov	fr0,fr4
    fmov	fr2,fr6
    fschg
    fldi1	fr7
    pref	@r12
    add	#60,r12
    ftrv	xmtrx,fv4
    fmov	fr10,fr11
    fmul	fr10,fr8
    fmul	fr9,fr10
    mov.l	r7,@-r12
    fcmp/gt	fr2,fr7
    bf	.Lpd066e
    fldi1	fr6
    fdiv	fr7,fr6
    fsub	fr13,fr1
    fsub	fr13,fr1
    fldi1	fr3
    fschg
    fmov	fr2,@-r12
    fmov	fr10,@-r12
    fschg
    fmov	fr8,@-r12
    mov.l	r12,@-r12
    fschg
    fmov	fr0,fr8
    fmov	fr2,fr10
    fschg
    fldi1	fr11
    pref	@r12
    add	#60,r12
    ftrv	xmtrx,fv8
    fmov	fr6,fr7
    fmul	fr6,fr4
    fmul	fr5,fr6
    mov.l	r7,@-r12
    fcmp/gt	fr2,fr11
    bf	.Lpd0674
    fldi1	fr10
    fdiv	fr11,fr10
    fldi1	fr2
    fldi0	fr3
    fschg
    fmov	fr2,@-r12
    fmov	fr6,@-r12
    fschg
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    pref	@r12
    add	#60,r12
    fmov	fr10,fr11
    fmul	fr10,fr8
    fmul	fr9,fr10
    fschg
    mov.l	r7,@-r12
    fldi1	fr3
    fmov	fr2,@-r12
    fmul	fr14,fr1
    fmul	fr14,fr0
    fmov	fr10,@-r12
    fschg
    mov	#-1,r8
    fmov	fr8,@-r12
    mov.l	r8,@-r12
    pref	@r12
    bra	.Lpd067a
    add	#32,r12
.Lpd0666:
    add	#60,r9
    pref	@r9
    bra	.Lpd067a
    nop
.Lpd066e:
    add	#-56,r12
    bra	.Lpd067a
    nop
.Lpd0674:
    add	#-88,r12
    bra	.Lpd067a
    nop
.Lpd067a:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd067e:
    mov.l	.Lpd06a0,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd06a4
    mov.l	@(28,r9),r1
    bra	.Lpd04d4
    nop
    nop
.Lpd06a0:
    .long	.Lpd06e0
.Lpd06a4:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd06c0:
    .long	.Lpd02c0
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd06e0:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0720:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0760:
    .long	_shenmue_dc_get_previous_particle_matrix
.Lpd0764:
    .long	_MultiplyPreviousMatrix__Q27shenmue12matrix_stackv
    .long	_InvertMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4
    .long	_MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd0770:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .long	_CopyMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd077c:
    .long	_DiscardMatrices__Q27shenmue12matrix_stackl
    .long	_PrepareShadowVolumeProjection__Q27shenmue2s2v
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd07a0:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    mov.l	.Lpd07f8,r10
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
    mov.l	r1,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mova	.Lpd0a20,r0
    mov.l	.Lpd0a60,r6
    jsr	@r6
    mov	r0,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r1
.Lpd07d0:
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	r1,@-r15
    mov.l	.Lpd0a60,r6
    jsr	@r6
    mov	#0,r4
    mov.l	@r15+,r1
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov	r14,r5
    jsr	@r1
    mov	r9,r4
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd07fc
    shlr	r1
    add	#60,r9
    bra	.Lpd097e
    pref	@r9
.Lpd07f8:
    .long	.Lpd0a20
.Lpd07fc:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#20,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    frchg
    fldi1	fr0
    fldi0	fr1
    fldi0	fr2
    fldi0	fr4
    fldi1	fr5
    fldi0	fr6
    fldi0	fr8
    fldi0	fr9
    fldi1	fr10
    frchg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    add	#-4,r6
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr2
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    mov.l	r4,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	.Lpd09c0,r4
    mov.l	.Lpd0a70,r7
    jsr	@r7
    nop
    mov.l	.Lpd0a64,r7
    jsr	@r7
    nop
    mov.l	.Lpd0a7c,r7
    jsr	@r7
    mov	#1,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r4
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fsub	fr12,fr0
    fadd	fr13,fr1
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#24,r12
    mov.l	r7,@r12
    fldi1	fr15
    fldi0	fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd08d0
    add	#-16,r12
    add	#60,r9
    pref	@r9
    bra	.Lpd097a
    nop
.Lpd08d0:
    fdiv	fr7,fr15
    add	#60,r9
    pref	@r9
    fsub	fr13,fr1
    fsub	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    pref	@r12
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    fldi0	fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd0906
    add	#-48,r12
    bra	.Lpd097a
    nop
.Lpd0906:
    fdiv	fr7,fr15
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    pref	@r12
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    fldi0	fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd093a
    add	#-80,r12
    bra	.Lpd097a
.Lpd093a:
    fdiv	fr7,fr15
    .long	0xf1d1f1d1
    .long	0xf1fdf39d
    .long	0xf28dfe9d
    .long	0x8902f325
    .long	0xa0147cb0
    .long	0xfe330009
    .long	0xf5f2fcfb
    .long	0xf4f2fc5b
    .long	0x2cc6fc4b
    .long	0xe8ff0c83
    .long	0x2c727c38
    .long	0xfceb7cf8
    .long	0xfc1bf1e2
    .long	0xfc0bf0e2
    .long	0x0c832c86
    .word	0x7c20
.Lpd097a:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd097e:
    mov.l	.Lpd09a0,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd09a4
    mov.l	@(28,r9),r1
    bra	.Lpd07d0
    nop
    nop
.Lpd09a0:
    .long	.Lpd09e0
.Lpd09a4:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd09c0:
    .long	.Lpd02c0
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd09e0:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0a20:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0a60:
    .long	_shenmue_dc_get_previous_particle_matrix
.Lpd0a64:
    .long	_MultiplyPreviousMatrix__Q27shenmue12matrix_stackv
    .long	_InvertMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4
    .long	_MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd0a70:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .long	_CopyMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd0a7c:
    .long	_DiscardMatrices__Q27shenmue12matrix_stackl
    .long	_PrepareShadowVolumeProjection__Q27shenmue2s2v
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd0aa0:
    sts.l	pr,@-r15
.Lpd0aa2:
    mov	r14,r5
    jsr	@r1
    mov	r9,r4
    mov.l	@r9+,r1
    fldi1	fr7
    fmov	@r9+,fr4
    fmov	@r9+,fr5
    fmov	@r9+,fr6
    shll	r1
    ftrv	xmtrx,fv4
    fldi1	fr14
    bf.s	.Lpd0b28
    shlr	r1
    fldi0	fr6
    fcmp/gt	fr6,fr7
    add	#-12,r9
    bf.s	.Lpd0b18
    fdiv	fr7,fr14
    mova	.Lpd0bcc,r0
    fmov	fr12,fr8
    fmov	fr13,fr9
    mov	#-1,r8
    add	#32,r12
    fmov	fr14,fr7
    fmul	fr7,fr4
    fmul	fr7,fr5
    fmov	fr7,fr0
    fmul	fr7,fr8
    fmov	fr7,fr3
    fmul	fr7,fr9
    fmov	fr4,fr15
    fmov	fr4,fr1
    fadd	fr8,fr1
    fmov	fr5,fr6
    fsub	fr9,fr5
    fschg
    fmov	fr0,@-r12
    fmov	fr4,@-r12
    fmov	fr6,@-r12
    fschg
    fmov	fr15,@-r12
    mov.l	r8,@-r12
    pref	@r12
    add	#64,r12
    fmov	fr5,fr2
    fmov	fr1,fr10
    fmov	fr2,fr11
    fadd	fr9,fr11
    fmov	@r0+,fr5
    fldi0	fr6
    fmov	@r0,fr7
    fschg
    fmov	fr6,@-r12
    fmov	fr4,@-r12
    fmov	fr10,@-r12
    fmov	fr2,@-r12
    fschg
    pref	@r12
    add	#32,r12
.Lpd0b18:
    dt	r13
    add	#28,r9
    pref	@r9
    bf.s	.Lpd0aa2
    mov.l	@(28,r9),r1
    lds.l	@r15+,pr
    rts
    nop
.Lpd0b28:
    add	#-12,r9
    dt	r13
    add	#28,r9
    pref	@r9
    bf.s	.Lpd0aa2
    mov.l	@(28,r9),r1
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
.Lpd0b40:
    sts.l	pr,@-r15
.Lpd0b42:
    mov	r14,r5
    jsr	@r1
    mov	r9,r4
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bf.s	.Lpd0bba
    shlr	r1
    fmov	@r9+,fr4
    fldi1	fr7
    fmov	@r9+,fr5
    fmov	@r9+,fr6
    ftrv	xmtrx,fv4
    fldi1	fr14
    fldi0	fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd0b6a
    add	#-12,r9
    bra	.Lpd0bba
    nop
.Lpd0b6a:
    fdiv	fr7,fr14
    add	#-12,r9
    fmov	fr12,fr8
    fmov	fr13,fr9
    mov	#-1,r7
    mov.l	r7,@r12
    add	#4,r12
    fmov	fr14,fr7
    fmul	fr7,fr4
    fmul	fr7,fr5
    fmul	fr7,fr8
    fmul	fr7,fr9
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fsub	fr9,fr5
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fadd	fr8,fr4
    fmov	fr4,@r12
    add	#-28,r12
    pref	@r12
    add	#32,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fadd	fr9,fr5
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    pref	@r12
    add	#20,r12
.Lpd0bba:
    dt	r13
    add	#28,r9
    pref	@r9
    bf.s	.Lpd0b42
    mov.l	@(28,r9),r1
    lds.l	@r15+,pr
    rts
    nop
    nop
.Lpd0bcc:
    .long	0x00003f80
    .long	0x3f800000
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd0be0:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    mov.l	.Lpd0c14,r10
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
.Lpd0bfc:
    mov	r14,r5
    jsr	@r1
    mov	r9,r4
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd0c18
    shlr	r1
    add	#60,r9
    bra	.Lpd0dac
    pref	@r9
    nop
.Lpd0c14:
    .long	.Lpd0e40
.Lpd0c18:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#16,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    fsca	fpul,dr4
    fldi0	fr0
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr1
    fmov	fr4,fr2
    fmov	fr2,fr5
    fneg	fr5
    fmov	fr1,fr6
    ftrv	xmtrx,fv0
    fldi0	fr4
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr5
    fmov	fr2,fr7
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr2
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fsub	fr12,fr0
    fadd	fr13,fr1
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#24,r12
    mov.l	r7,@r12
    fldi1	fr15
    mov.l	.Lpd0de0,r8
    fmov	@r8,fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd0cde
    add	#-16,r12
    add	#60,r9
    pref	@r9
    bra	.Lpd0da8
    nop
.Lpd0cde:
    fdiv	fr7,fr15
    add	#60,r9
    pref	@r9
    fsub	fr13,fr1
    fsub	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    mov.l	.Lpd0de0,r8
    fmov	@r8,fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd0d1c
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-48,r12
    bra	.Lpd0da8
    nop
.Lpd0d1c:
    pref	@r10
    fdiv	fr7,fr15
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    mov.l	.Lpd0de0,r8
    fmov	@r8,fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd0d5a
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-80,r12
    bra	.Lpd0da8
.Lpd0d5a:
    pref	@r10
    .long	0xf1d1ff73
    .long	0xf39df1d1
    .long	0xfe9df1fd
    .long	0xf288d81d
    .long	0x8907f325
    .long	0x7af06ac3
    .long	0x2a82e8ff
    .long	0x7cb00a83
    .long	0x0009a014
    .long	0xfcfbfe33
    .long	0xfc5bf5f2
    .long	0xfc4bf4f2
    .long	0x0c832cc6
    .long	0x7c38e8ff
    .long	0x7cf82c72
    .long	0xf1e2fceb
    .long	0xf0e2fc1b
    .long	0x2c86fc0b
    .long	0x7c200c83
.Lpd0da8:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd0dac:
    mov.l	.Lpd0dcc,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd0dd0
    mov.l	@(28,r9),r1
    bra	.Lpd0bfc
    nop
.Lpd0dcc:
    .long	.Lpd0e00
.Lpd0dd0:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
    .long	0x00090009
.Lpd0de0:
    .long	_shenmue_dc_particle_depth_threshold
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd0e00:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd0e40:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    fldi1	fr8
    mov.l	.Lpd0e78,r10
    fldi0	fr9
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
.Lpd0e60:
    mov	r14,r5
    jsr	@r1
    mov	r9,r4
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd0e7c
    shlr	r1
    add	#60,r9
    bra	.Lpd1018
    pref	@r9
    nop
.Lpd0e78:
    .long	.Lpd10c0
.Lpd0e7c:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#16,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    fsca	fpul,dr4
    fldi0	fr0
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr1
    fmov	fr4,fr2
    fmov	fr2,fr5
    fneg	fr5
    fmov	fr1,fr6
    ftrv	xmtrx,fv0
    fldi0	fr4
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr5
    fmov	fr2,fr7
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr2
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fsub	fr12,fr0
    fadd	fr13,fr1
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#28,r12
    mov.l	r7,@-r12
    fmov	fr8,@-r12
    fmov	fr8,@-r12
    fldi1	fr15
    mov.l	.Lpd1060,r8
    fmov	@r8,fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd0f44
    add	#-16,r12
    add	#60,r9
    pref	@r9
    bra	.Lpd1014
    nop
.Lpd0f44:
    fdiv	fr7,fr15
    add	#60,r9
    pref	@r9
    fsub	fr13,fr1
    fsub	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#60,r12
    mov.l	r7,@-r12
    fmov	fr9,@-r12
    fmov	fr8,@-r12
    fldi1	fr15
    mov.l	.Lpd1060,r8
    fmov	@r8,fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd0f84
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-48,r12
    bra	.Lpd1014
    nop
.Lpd0f84:
    pref	@r10
    fdiv	fr7,fr15
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#60,r12
    mov.l	r7,@-r12
    fmov	fr8,@-r12
    fmov	fr9,@-r12
    fldi1	fr15
    mov.l	.Lpd1060,r8
    fmov	@r8,fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd0fc4
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-80,r12
    bra	.Lpd1014
.Lpd0fc4:
    pref	@r10
    .word	0xff73
    .long	0xf1d1f1d1
    .long	0xf1fdf39d
    .long	0xd823fe9d
    .long	0xf325f288
    .long	0x6ac38907
    .long	0xe8ff7af0
    .long	0x0a832a82
    .long	0xa0157cb0
    .long	0xfe330009
    .long	0xf5f2fcfb
    .long	0xf4f2fc5b
    .long	0x2cc6fc4b
    .long	0xe8ff0c83
    .long	0x2c767c3c
    .long	0xfc9bfc9b
    .long	0xf1e2fceb
    .long	0xf0e2fc1b
    .long	0x2c86fc0b
    .long	0x7c200c83
.Lpd1014:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd1018:
    mov.l	.Lpd1038,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd103c
    mov.l	@(28,r9),r1
    bra	.Lpd0e60
    nop
.Lpd1038:
    .long	.Lpd1080
.Lpd103c:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1060:
    .long	_shenmue_dc_particle_depth_threshold
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1080:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd10c0:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    fldi1	fr8
    mov.l	.Lpd1118,r10
    fldi0	fr9
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
    mov.l	r1,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mova	.Lpd1340,r0
    mov.l	.Lpd1380,r6
    jsr	@r6
    mov	r0,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r1
.Lpd10f4:
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	r1,@-r15
    mov.l	.Lpd1380,r6
    jsr	@r6
    mov	#0,r4
    mov.l	@r15+,r1
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd111c
    shlr	r1
    add	#60,r9
    bra	.Lpd12a6
    pref	@r9
    nop
.Lpd1118:
    .long	.Lpd1340
.Lpd111c:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#20,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    frchg
    fldi1	fr0
    fldi0	fr1
    fldi0	fr2
    fldi0	fr4
    fldi1	fr5
    fldi0	fr6
    fldi0	fr8
    fldi0	fr9
    fldi1	fr10
    frchg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    add	#-4,r6
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr2
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    mov.l	r4,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	.Lpd12e0,r4
    mov.l	.Lpd1390,r7
    jsr	@r7
    nop
    mov.l	.Lpd1384,r7
    jsr	@r7
    nop
    mov.l	.Lpd139c,r7
    jsr	@r7
    mov	#1,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r4
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fsub	fr12,fr0
    fadd	fr13,fr1
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#28,r12
    mov.l	r7,@-r12
    fldi1	fr15
    fldi0	fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd11ee
    add	#-24,r12
    add	#60,r9
    pref	@r9
    bra	.Lpd12a2
    nop
.Lpd11ee:
    fdiv	fr7,fr15
    add	#60,r9
    pref	@r9
    fmov	fr9,@-r12
    fmov	fr9,@-r12
    fsub	fr13,fr1
    fsub	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    pref	@r12
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#60,r12
    mov.l	r7,@-r12
    fldi1	fr15
    fldi0	fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd1226
    add	#-56,r12
    bra	.Lpd12a2
    nop
.Lpd1226:
    fdiv	fr7,fr15
    fmov	fr8,@-r12
    fmov	fr9,@-r12
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    pref	@r12
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#60,r12
    mov.l	r7,@-r12
    fldi1	fr15
    fldi0	fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd125c
    add	#-88,r12
    bra	.Lpd12a2
.Lpd125c:
    fdiv	fr7,fr15
    .word	0xfc9b
    .long	0xf1d1fc8b
    .long	0xf39df1d1
    .long	0xfe9df1fd
    .long	0xf325f28d
    .long	0x7ca88902
    .long	0x0009a015
    .long	0xfcfbfe33
    .long	0xfc5bf5f2
    .long	0xfc4bf4f2
    .long	0x0c832cc6
    .long	0x7c3ce8ff
    .long	0xfc8b2c76
    .long	0xfcebfc8b
    .long	0xfc1bf1e2
    .long	0xfc0bf0e2
    .long	0x0c832c86
    .word	0x7c20
.Lpd12a2:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd12a6:
    mov.l	.Lpd12c8,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd12cc
    mov.l	@(28,r9),r1
    bra	.Lpd10f4
    nop
    nop
.Lpd12c8:
    .long	.Lpd1300
.Lpd12cc:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd12e0:
    .long	.Lpd02c0
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1300:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd1340:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd1380:
    .long	_shenmue_dc_get_previous_particle_matrix
.Lpd1384:
    .long	_MultiplyPreviousMatrix__Q27shenmue12matrix_stackv
    .long	_InvertMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4
    .long	_MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd1390:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .long	_CopyMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd139c:
    .long	_DiscardMatrices__Q27shenmue12matrix_stackl
    .long	_PrepareShadowVolumeProjection__Q27shenmue2s2v
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd13c0:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    mov.l	.Lpd1414,r10
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
    mov.l	r1,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mova	.Lpd1640,r0
    mov.l	.Lpd1680,r6
    jsr	@r6
    mov	r0,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r1
.Lpd13f0:
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	r1,@-r15
    mov.l	.Lpd1680,r6
    jsr	@r6
    mov	#0,r4
    mov.l	@r15+,r1
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd1418
    shlr	r1
    add	#60,r9
    bra	.Lpd159a
    pref	@r9
    nop
.Lpd1414:
    .long	.Lpd1640
.Lpd1418:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#20,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    frchg
    fldi1	fr0
    fldi0	fr1
    fldi0	fr2
    fldi0	fr4
    fldi1	fr5
    fldi0	fr6
    fldi0	fr8
    fldi0	fr9
    fldi1	fr10
    frchg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    add	#-4,r6
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr2
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    mov.l	r4,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    mov.l	.Lpd15e0,r4
    mov.l	.Lpd1690,r7
    jsr	@r7
    nop
    mov.l	.Lpd1684,r7
    jsr	@r7
    nop
    mov.l	.Lpd169c,r7
    jsr	@r7
    mov	#1,r4
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    mov.l	@r15+,r4
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fsub	fr12,fr0
    fadd	fr13,fr1
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#24,r12
    mov.l	r7,@r12
    fldi1	fr15
    fldi0	fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd14ec
    add	#-16,r12
    add	#60,r9
    pref	@r9
    bra	.Lpd1596
    nop
.Lpd14ec:
    fdiv	fr7,fr15
    add	#60,r9
    pref	@r9
    fsub	fr13,fr1
    fsub	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    pref	@r12
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    fldi0	fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd1522
    add	#-48,r12
    bra	.Lpd1596
    nop
.Lpd1522:
    fdiv	fr7,fr15
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    pref	@r12
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    fldi0	fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd1556
    add	#-80,r12
    bra	.Lpd1596
.Lpd1556:
    fdiv	fr7,fr15
    .long	0xf1d1f1d1
    .long	0xf1fdf39d
    .long	0xf28dfe9d
    .long	0x8902f325
    .long	0xa0147cb0
    .long	0xfe330009
    .long	0xf5f2fcfb
    .long	0xf4f2fc5b
    .long	0x2cc6fc4b
    .long	0xe8ff0c83
    .long	0x2c727c38
    .long	0xfceb7cf8
    .long	0xfc1bf1e2
    .long	0xfc0bf0e2
    .long	0x0c832c86
    .word	0x7c20
.Lpd1596:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd159a:
    mov.l	.Lpd15bc,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd15c0
    mov.l	@(28,r9),r1
    bra	.Lpd13f0
    nop
    nop
.Lpd15bc:
    .long	.Lpd1600
.Lpd15c0:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd15e0:
    .long	.Lpd02c0
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1600:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd1640:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd1680:
    .long	_shenmue_dc_get_previous_particle_matrix
.Lpd1684:
    .long	_MultiplyPreviousMatrix__Q27shenmue12matrix_stackv
    .long	_InvertMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4
    .long	_MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd1690:
    .long	_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
    .long	_PopCurrentMatrix__Q27shenmue2s2l
    .long	_CopyMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lpd169c:
    .long	_DiscardMatrices__Q27shenmue12matrix_stackl
    .long	_PrepareShadowVolumeProjection__Q27shenmue2s2v
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd16c0:
    sts.l	pr,@-r15
.Lpd16c2:
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bf.s	.Lpd174a
    shlr	r1
    fmov	@r9+,fr4
    fldi1	fr7
    fmov	@r9+,fr5
    fmov	@r9+,fr6
    ftrv	xmtrx,fv4
    fldi1	fr14
    fldi0	fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd16e4
    add	#-12,r9
    bra	.Lpd174a
    nop
.Lpd16e4:
    fdiv	fr7,fr14
    add	#-12,r9
    mova	.Lpd17e4,r0
    fmov	fr12,fr8
    fmov	fr13,fr9
    mov	#-1,r7
    mov.l	r7,@r12
    add	#4,r12
    fmov	fr14,fr7
    fmul	fr7,fr4
    fmul	fr7,fr5
    fmul	fr7,fr8
    fmul	fr7,fr9
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fsub	fr9,fr5
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fadd	fr8,fr4
    fmov	fr4,@r12
    add	#-28,r12
    pref	@r12
    add	#32,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fadd	fr9,fr5
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    add	#8,r12
    mov.l	@r0+,r7
    mov.l	r7,@r12
    add	#4,r12
    mov.l	@r0+,r7
    mov.l	r7,@r12
    add	#4,r12
    mov.l	@r0,r7
    mov.l	r7,@r12
    add	#-28,r12
    pref	@r12
    add	#32,r12
.Lpd174a:
    dt	r13
    add	#28,r9
    pref	@r9
    bf.s	.Lpd16c2
    mov.l	@(28,r9),r1
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
.Lpd1760:
    sts.l	pr,@-r15
.Lpd1762:
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bf.s	.Lpd17d4
    shlr	r1
    fmov	@r9+,fr4
    fldi1	fr7
    fmov	@r9+,fr5
    fmov	@r9+,fr6
    ftrv	xmtrx,fv4
    fldi1	fr14
    fldi0	fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd1784
    add	#-12,r9
    bra	.Lpd17d4
    nop
.Lpd1784:
    fdiv	fr7,fr14
    add	#-12,r9
    fmov	fr12,fr8
    fmov	fr13,fr9
    mov	#-1,r7
    mov.l	r7,@r12
    add	#4,r12
    fmov	fr14,fr7
    fmul	fr7,fr4
    fmul	fr7,fr5
    fmul	fr7,fr8
    fmul	fr7,fr9
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fsub	fr9,fr5
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fadd	fr8,fr4
    fmov	fr4,@r12
    add	#-28,r12
    pref	@r12
    add	#32,r12
    fmov	fr5,@r12
    add	#4,r12
    fmov	fr7,@r12
    add	#4,r12
    fadd	fr9,fr5
    fmov	fr4,@r12
    add	#4,r12
    fmov	fr5,@r12
    pref	@r12
    add	#20,r12
.Lpd17d4:
    dt	r13
    add	#28,r9
    pref	@r9
    bf.s	.Lpd1762
    mov.l	@(28,r9),r1
    lds.l	@r15+,pr
    rts
    nop
.Lpd17e4:
    .long	0x00003f80
    .long	0x00000000
    .long	0x3f800000
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1800:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    mov.l	.Lpd182c,r10
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
.Lpd181c:
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd1830
    shlr	r1
    add	#60,r9
    bra	.Lpd19c4
    pref	@r9
.Lpd182c:
    .long	.Lpd1a60
.Lpd1830:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#16,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    fsca	fpul,dr4
    fldi0	fr0
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr1
    fmov	fr4,fr2
    fmov	fr2,fr5
    fneg	fr5
    fmov	fr1,fr6
    ftrv	xmtrx,fv0
    fldi0	fr4
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr5
    fmov	fr2,fr7
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr2
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fsub	fr12,fr0
    fadd	fr13,fr1
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#24,r12
    mov.l	r7,@r12
    fldi1	fr15
    mov.l	.Lpd1a00,r8
    fmov	@r8,fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd18f6
    add	#-16,r12
    add	#60,r9
    pref	@r9
    bra	.Lpd19c0
    nop
.Lpd18f6:
    fdiv	fr7,fr15
    add	#60,r9
    pref	@r9
    fsub	fr13,fr1
    fsub	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    mov.l	.Lpd1a00,r8
    fmov	@r8,fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd1934
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-48,r12
    bra	.Lpd19c0
    nop
.Lpd1934:
    pref	@r10
    fdiv	fr7,fr15
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#56,r12
    mov.l	r7,@r12
    fldi1	fr15
    mov.l	.Lpd1a00,r8
    fmov	@r8,fr6
    add	#-8,r12
    fcmp/gt	fr6,fr7
    bt	.Lpd1972
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-80,r12
    bra	.Lpd19c0
.Lpd1972:
    pref	@r10
    .long	0xf1d1ff73
    .long	0xf39df1d1
    .long	0xfe9df1fd
    .long	0xf288d81f
    .long	0x8907f325
    .long	0x7af06ac3
    .long	0x2a82e8ff
    .long	0x7cb00a83
    .long	0x0009a014
    .long	0xfcfbfe33
    .long	0xfc5bf5f2
    .long	0xfc4bf4f2
    .long	0x0c832cc6
    .long	0x7c38e8ff
    .long	0x7cf82c72
    .long	0xf1e2fceb
    .long	0xf0e2fc1b
    .long	0x2c86fc0b
    .long	0x7c200c83
.Lpd19c0:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd19c4:
    mov.l	.Lpd19e4,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd19e8
    mov.l	@(28,r9),r1
    bra	.Lpd181c
    nop
.Lpd19e4:
    .long	.Lpd1a20
.Lpd19e8:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1a00:
    .long	_shenmue_dc_particle_depth_threshold
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1a20:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd1a60:
    sts.l	pr,@-r15
    fmov	fr8,fr12
    fmov	fr9,fr13
    fldi1	fr8
    mov.l	.Lpd1a90,r10
    fldi0	fr9
    fschg
    fmov	fr1,@-r10
    fmov	fr3,@-r10
    fmov	fr5,@-r10
    fmov	fr7,@-r10
    fmov	fr9,@-r10
    fmov	fr11,@-r10
    fmov	fr13,@-r10
    fmov	fr15,@-r10
    fschg
.Lpd1a80:
    mov.l	@r9,r1
    shll	r1
    add	#4,r9
    bt.s	.Lpd1a94
    shlr	r1
    add	#60,r9
    bra	.Lpd1c30
    pref	@r9
.Lpd1a90:
    .long	.Lpd1cc0
.Lpd1a94:
    mov	r9,r6
    fmov	@r6+,fr4
    fmov	@r6+,fr5
    fmov	@r6+,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#16,r6
    lds.l	@r6+,fpul
    mov	r9,r4
    add	#56,r4
    pref	@r4
    fschg
    fmov	fr4,fr13
    fmov	fr6,fr15
    fschg
    fsca	fpul,dr4
    fldi0	fr0
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr1
    fmov	fr4,fr2
    fmov	fr2,fr5
    fneg	fr5
    fmov	fr1,fr6
    ftrv	xmtrx,fv0
    fldi0	fr4
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr5
    fmov	fr2,fr7
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr2
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    lds.l	@r6+,fpul
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    fschg
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr4
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr6
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    fschg
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	@r4,fr15
    fmul	fr15,fr12
    fmul	fr15,fr13
    fldi0	fr0
    fldi0	fr1
    fldi0	fr2
    add	#-4,r4
    mov.l	@r4,r7
    fsub	fr12,fr0
    fadd	fr13,fr1
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#28,r12
    mov.l	r7,@-r12
    fmov	fr8,@-r12
    fmov	fr8,@-r12
    fldi1	fr15
    mov.l	.Lpd1c60,r8
    fmov	@r8,fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd1b5c
    add	#-16,r12
    add	#60,r9
    pref	@r9
    bra	.Lpd1c2c
    nop
.Lpd1b5c:
    fdiv	fr7,fr15
    add	#60,r9
    pref	@r9
    fsub	fr13,fr1
    fsub	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#60,r12
    mov.l	r7,@-r12
    fmov	fr9,@-r12
    fmov	fr8,@-r12
    fldi1	fr15
    mov.l	.Lpd1c60,r8
    fmov	@r8,fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd1b9c
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-48,r12
    bra	.Lpd1c2c
    nop
.Lpd1b9c:
    pref	@r10
    fdiv	fr7,fr15
    fadd	fr12,fr0
    fadd	fr12,fr0
    fadd	fr13,fr1
    fadd	fr13,fr1
    fmov	fr15,@-r12
    fmul	fr15,fr5
    fmov	fr5,@-r12
    fmul	fr15,fr4
    fmov	fr4,@-r12
    mov.l	r12,@-r12
    mov	r12,r10
    fmov	fr0,fr4
    fmov	fr1,fr5
    fmov	fr2,fr6
    fldi1	fr7
    ftrv	xmtrx,fv4
    add	#60,r12
    mov.l	r7,@-r12
    fmov	fr8,@-r12
    fmov	fr9,@-r12
    fldi1	fr15
    mov.l	.Lpd1c60,r8
    fmov	@r8,fr6
    fcmp/gt	fr6,fr7
    bt	.Lpd1bdc
    mov	#-1,r8
    mov.l	r8,@r10
    pref	@r10
    add	#-80,r12
    bra	.Lpd1c2c
.Lpd1bdc:
    pref	@r10
    .word	0xff73
    .long	0xf1d1f1d1
    .long	0xf1fdf39d
    .long	0xd81dfe9d
    .long	0xf325f288
    .long	0x6ac38907
    .long	0xe8ff7af0
    .long	0x0a832a82
    .long	0xa0157cb0
    .long	0xfe330009
    .long	0xf5f2fcfb
    .long	0xf4f2fc5b
    .long	0x2cc6fc4b
    .long	0xe8ff0c83
    .long	0x2c767c3c
    .long	0xfc9bfc9b
    .long	0xf1e2fceb
    .long	0xf0e2fc1b
    .long	0x2c86fc0b
    .long	0x7c200c83
.Lpd1c2c:
    fmov	@r15+,fr13
    fmov	@r15+,fr12
.Lpd1c30:
    mov.l	.Lpd1c50,r10
    fschg
    fmov	@r10+,fr15
    fmov	@r10+,fr13
    fmov	@r10+,fr11
    fmov	@r10+,fr9
    fmov	@r10+,fr7
    fmov	@r10+,fr5
    fmov	@r10+,fr3
    fmov	@r10+,fr1
    fschg
    dt	r13
    bt.s	.Lpd1c54
    mov.l	@(28,r9),r1
    bra	.Lpd1a80
    nop
.Lpd1c50:
    .long	.Lpd1c80
.Lpd1c54:
    lds.l	@r15+,pr
    rts
    nop
    nop
    .long	0x00090009
.Lpd1c60:
    .long	_shenmue_dc_particle_depth_threshold
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.Lpd1c80:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
.Lpd1cc0:
    .long	0x0009000b
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .size _shenmue_dc_draw_particle_channels,.-_shenmue_dc_draw_particle_channels

#endif
