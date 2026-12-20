/* AM2 hand-written vector and matrix helpers that GameJam calls from game code. Straight-line SH-4 code with
   C linkage; each routine reproduces GameJam's instruction stream. */

    .text
    .little

    .section .text.GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,"ax",@progbits
    .align 1
    .global _GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1
    .type _GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,@function
_GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1:
    fmov	@r4+,fr4
    fmov	@r5+,fr8
    fmov	@r4+,fr5
    fmov	@r5+,fr9
    fmov	@r4+,fr6
    fmov	@r5+,fr10
    fldi0	fr7
    fsub	fr8,fr4
    fldi0	fr11
    fsub	fr9,fr5
    fsub	fr10,fr6
    fipr	fv4,fv4
    rts
    fmov	fr7,fr0

    .section .text.am2NegativeSineFixed,"ax",@progbits
    .align 1
    .global _am2NegativeSineFixed
    .type _am2NegativeSineFixed,@function
_am2NegativeSineFixed:
    lds	r4,fpul
    fsca	fpul,dr0
    rts
    fneg	fr0

    .section .text.am2NegativeCosineFixed,"ax",@progbits
    .align 1
    .global _am2NegativeCosineFixed
    .type _am2NegativeCosineFixed,@function
_am2NegativeCosineFixed:
    lds	r4,fpul
    fsca	fpul,dr0
    fmov	fr1,fr0
    rts
    fneg	fr0

    .section .text.shenmue_dc_arctan2_byte,"ax",@progbits
    .align 2
    .global _shenmue_dc_arctan2_byte
    .type _shenmue_dc_arctan2_byte,@function
// @verified - d
_shenmue_dc_arctan2_byte:
    fldi0	fr0
    fcmp/gt	fr4,fr0
    bf	1f
    fneg	fr4
1:
    movt	r2
    fcmp/gt	fr5,fr0
    bf	2f
    fneg	fr5
2:
    movt	r0
    fcmp/gt	fr5,fr4
    fmov	fr4,fr0
    shll2	r2
    bf	3f
    fmov	fr5,fr4
    fmov	fr0,fr5
    or	#2,r0
3:
    fdiv	fr5,fr4
    or	r0,r2
    shll	r2
    mova	.Larctan2_byte_octants,r0
    mov.w	@(r0,r2),r2
    mova	.Larctan2_byte_scale,r0
    fmov.s	@r0+,fr0
    shlr	r2
    fmov.s	@r0+,fr5
    fmac	fr0,fr4,fr5
    ftrc	fr5,fpul
    sts	fpul,r1
    extu.b	r1,r1
    mov.b	@(r0,r1),r0
    bf	4f
    neg	r0,r0
4:
    rts
    add	r2,r0
    .align 2
.Larctan2_byte_octants:
    .short 0x0000,0x0101,0x0081,0x0080,0x0201,0x0100,0x0180,0x0181
.Larctan2_byte_scale:
    .long 0x43000000,0x3f000000
    .byte 0,0,1,1,1,2,2,2,3,3,3,3,4,4,4,5
    .byte 5,5,6,6,6,7,7,7,8,8,8,8,9,9,9,10
    .byte 10,10,11,11,11,11,12,12,12,13,13,13,13,14,14,14
    .byte 15,15,15,15,16,16,16,17,17,17,17,18,18,18,18,19
    .byte 19,19,19,20,20,20,20,21,21,21,21,22,22,22,22,23
    .byte 23,23,23,23,24,24,24,24,25,25,25,25,25,26,26,26
    .byte 26,26,27,27,27,27,27,28,28,28,28,28,29,29,29,29
    .byte 29,29,30,30,30,30,30,31,31,31,31,31,31,32,32,32
    .byte 32
    .align 2
    .size _shenmue_dc_arctan2_byte,.-_shenmue_dc_arctan2_byte

    .section .text.njSin,"ax",@progbits
    .align 1
    .global _njSin
    .type _njSin,@function
// @verified - d
_njSin:
    lds	r4,fpul
    rts
    fsca	fpul,dr0

    .section .text.njCos,"ax",@progbits
    .align 1
    .global _njCos
    .type _njCos,@function
// @verified - d
_njCos:
    lds	r4,fpul
    fsca	fpul,dr0
    rts
    fmov	fr1,fr0

    .section .text.CalculateItemLookSinCos__Q27shenmue2s2lPfT2,"ax",@progbits
    .align 1
    .global _CalculateItemLookSinCos__Q27shenmue2s2lPfT2
    .type _CalculateItemLookSinCos__Q27shenmue2s2lPfT2,@function
// @verified - d
_CalculateItemLookSinCos__Q27shenmue2s2lPfT2:
    lds	r4,fpul
    fsca	fpul,dr0
    fmov	fr0,@r5
    rts
    fmov	fr1,@r6

    .section .text.am2StoreXmtrx,"ax",@progbits
    .align 1
    .global _am2StoreXmtrx
    .type _am2StoreXmtrx,@function
_am2StoreXmtrx:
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
    rts
    fschg

    .section .text.am2LoadXmtrx,"ax",@progbits
    .align 1
    .global _am2LoadXmtrx
    .type _am2LoadXmtrx,@function
_am2LoadXmtrx:
    frchg
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fmov	@r4+,fr3
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fmov	@r4+,fr7
    fmov	@r4+,fr8
    fmov	@r4+,fr9
    fmov	@r4+,fr10
    fmov	@r4+,fr11
    fmov	@r4+,fr12
    fmov	@r4+,fr13
    fmov	@r4+,fr14
    fmov	@r4+,fr15
    rts
    frchg

    .section .text.am2LoadXmtrxPairs,"ax",@progbits
    .align 1
    .global _am2LoadXmtrxPairs
    .type _am2LoadXmtrxPairs,@function
_am2LoadXmtrxPairs:
    fschg
    fmov	@r4+,fr1
    fmov	@r4+,fr3
    fmov	@r4+,fr5
    fmov	@r4+,fr7
    fmov	@r4+,fr9
    fmov	@r4+,fr11
    fmov	@r4+,fr13
    fmov	@r4+,fr15
    rts
    fschg

    .section .text.hmtStoreXmtrx,"ax",@progbits
    .align 1
    .global _hmtStoreXmtrx
    .type _hmtStoreXmtrx,@function
_hmtStoreXmtrx:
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
    rts
    fschg

    .section .text.hmtLoadXmtrxPairs,"ax",@progbits
    .align 1
    .global _hmtLoadXmtrxPairs
    .type _hmtLoadXmtrxPairs,@function
_hmtLoadXmtrxPairs:
    fschg
    fmov	@r4+,fr1
    fmov	@r4+,fr3
    fmov	@r4+,fr5
    fmov	@r4+,fr7
    fmov	@r4+,fr9
    fmov	@r4+,fr11
    fmov	@r4+,fr13
    fmov	@r4+,fr15
    rts
    fschg

    .section .text.am2ReadUnalignedLe32,"ax",@progbits
    .align 1
    .global _am2ReadUnalignedLe32
    .type _am2ReadUnalignedLe32,@function
_am2ReadUnalignedLe32:
    add	r5,r4
    add	#-4,r4
    mov	#0,r1
    mov.b	@(3,r4),r0
    extu.b	r0,r1
    swap.b	r1,r1
    mov.b	@(2,r4),r0
    extu.b	r0,r0
    or	r0,r1
    swap.w	r1,r1
    mov.b	@(1,r4),r0
    extu.b	r0,r0
    or	r0,r1
    swap.b	r1,r1
    mov.b	@(0,r4),r0
    extu.b	r0,r0
    rts
    or	r1,r0

    .section .text.am2ScaleXmtrxRows,"ax",@progbits
    .align 1
    .global _am2ScaleXmtrxRows
    .type _am2ScaleXmtrxRows,@function
_am2ScaleXmtrxRows:
    frchg
    flds	fr15,fpul
    fmov	@r4+,fr15
    fmul	fr15,fr0
    fmul	fr15,fr1
    fmul	fr15,fr2
    fmul	fr15,fr3
    fmov	@r4+,fr15
    fmul	fr15,fr4
    fmul	fr15,fr5
    fmul	fr15,fr6
    fmul	fr15,fr7
    fmov	@r4+,fr15
    fmul	fr15,fr8
    fmul	fr15,fr9
    fmul	fr15,fr10
    fmul	fr15,fr11
    fsts	fpul,fr15
    rts
    frchg

    .section .text.am2Vector3AddInPlace,"ax",@progbits
    .align 1
    .global _am2Vector3AddInPlace
    .type _am2Vector3AddInPlace,@function
_am2Vector3AddInPlace:
    fmov	@r4+,fr0
    mov	#-8,r0
    fmov	@r5+,fr4
    fmov	@r4+,fr1
    fmov	@r5+,fr5
    fadd	fr4,fr0
    fmov	@r4,fr2
    fmov	@r5,fr6
    fadd	fr5,fr1
    fmov	fr0,@(r0,r4)
    mov	#-4,r0
    fadd	fr6,fr2
    fmov	fr1,@(r0,r4)
    rts
    fmov	fr2,@r4

    .section .text.am2Vector3Add,"ax",@progbits
    .align 1
    .global _am2Vector3Add
    .type _am2Vector3Add,@function
_am2Vector3Add:
    fmov	@r5+,fr0
    fmov	@r6+,fr4
    fmov	@r5+,fr1
    fmov	@r6+,fr5
    fadd	fr4,fr0
    fmov	@r5,fr2
    fmov	@r6,fr6
    fadd	fr5,fr1
    fmov	fr0,@r4
    add	#4,r4
    fadd	fr6,fr2
    fmov	fr1,@r4
    add	#4,r4
    rts
    fmov	fr2,@r4

    .section .text.am2Vector3Combine,"ax",@progbits
    .align 1
    .global _am2Vector3Combine
    .type _am2Vector3Combine,@function
_am2Vector3Combine:
    fmov	fr5,fr0
    fmov	@r4+,fr1
    mov	#-4,r0
    fmov	@r4+,fr2
    fmov	@r4,fr3
    fmul	fr4,fr1
    fmov	@r5+,fr5
    fmul	fr4,fr2
    fmov	@r5+,fr6
    fmul	fr4,fr3
    fmov	@r5,fr7
    fmac	fr0,fr5,fr1
    add	#4,r6
    fmac	fr0,fr6,fr2
    fmov	fr1,@(r0,r6)
    fmac	fr0,fr7,fr3
    fmov	fr2,@r6
    add	#4,r6
    rts
    fmov	fr3,@r6

    .section .text.njInnerProduct,"ax",@progbits
    .align 1
    .global _njInnerProduct
    .type _njInnerProduct,@function
    .global _am2Vector3Dot
    .set _am2Vector3Dot,_njInnerProduct
_njInnerProduct:
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fldi0	fr3
    fmov	@r5+,fr4
    fmov	@r5+,fr5
    fmov	@r5+,fr6
    fldi0	fr7
    fipr	fv0,fv4
    rts
    fmov	fr7,fr0

    .section .text.am2Vector3Distance,"ax",@progbits
    .align 1
    .global _am2Vector3Distance
    .type _am2Vector3Distance,@function
    .global _nlLength
    .set _nlLength,_am2Vector3Distance
_am2Vector3Distance:
    fmov	@r4+,fr0
    fmov	@r5+,fr4
    fmov	@r4+,fr1
    fmov	@r5+,fr5
    fsub	fr4,fr0
    fmov	@r4,fr2
    fmov	@r5,fr6
    fsub	fr5,fr1
    fldi0	fr3
    fsub	fr6,fr2
    fipr	fv0,fv0
    fmov	fr3,fr0
    rts
    fsqrt	fr0

    .section .text.njOuterProduct,"ax",@progbits
    .align 1
    .global _njOuterProduct
    .type _njOuterProduct,@function
    .global _am2Vector3Cross
    .set _am2Vector3Cross,_njOuterProduct
_njOuterProduct:
    fmov	@r4+,fr0
    fmov	@r4+,fr5
    fmov	@r4,fr6
    fmov	@r5+,fr8
    fmov	@r5+,fr9
    fmov	@r5,fr10
    add	#12,r6
    fmov	fr5,fr3
    fmul	fr8,fr3
    fmov	fr0,fr2
    fmul	fr10,fr2
    fmov	fr6,fr1
    fmul	fr9,fr1
    fneg	fr3
    fmac	fr0,fr9,fr3
    fneg	fr2
    fmov	fr6,fr0
    fmac	fr0,fr8,fr2
    fneg	fr1
    fmov	fr3,@-r6
    fmov	fr5,fr0
    fmac	fr0,fr10,fr1
    fmov	fr2,@-r6
    rts
    fmov	fr1,@-r6

    .section .text.am2Vector3CrossLength,"ax",@progbits
    .align 1
    .global _am2Vector3CrossLength
    .type _am2Vector3CrossLength,@function
_am2Vector3CrossLength:
    fmov	@r4+,fr0
    fmov	@r4+,fr5
    fmov	@r4,fr6
    fmov	@r5+,fr8
    fmov	@r5+,fr9
    fmov	@r5,fr10
    fmov	fr5,fr3
    fmul	fr8,fr3
    fmov	fr0,fr2
    fmul	fr10,fr2
    fmov	fr6,fr1
    fmul	fr9,fr1
    fneg	fr3
    fmac	fr0,fr9,fr3
    fneg	fr2
    fmov	fr6,fr0
    fmac	fr0,fr8,fr2
    fneg	fr1
    fmov	fr5,fr0
    fmac	fr0,fr10,fr1
    fldi0	fr0
    fipr	fv0,fv0
    fmov	fr3,fr0
    rts
    fsqrt	fr0

    .section .text.am2Vector3Scale,"ax",@progbits
    .align 1
    .global _am2Vector3Scale
    .type _am2Vector3Scale,@function
_am2Vector3Scale:
    fmov	@r5+,fr0
    mov	#-4,r0
    fmov	@r5+,fr1
    add	#4,r4
    fmov	@r5,fr2
    fmul	fr4,fr0
    fmul	fr4,fr1
    fmul	fr4,fr2
    fmov	fr0,@(r0,r4)
    fmov	fr1,@r4
    add	#4,r4
    rts
    fmov	fr2,@r4

    .section .text.njScalor,"ax",@progbits
    .align 1
    .global _njScalor
    .type _njScalor,@function
    .global _am2Vector3Length
    .set _am2Vector3Length,_njScalor
_njScalor:
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fldi0	fr3
    fipr	fv0,fv0
    fmov	fr3,fr0
    rts
    fsqrt	fr0

    .section .text.am2Vector3LengthSquared,"ax",@progbits
    .align 1
    .global _am2Vector3LengthSquared
    .type _am2Vector3LengthSquared,@function
_am2Vector3LengthSquared:
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fldi0	fr3
    fipr	fv0,fv0
    rts
    fmov	fr3,fr0

    .section .text.am2Vector3SubtractInPlace,"ax",@progbits
    .align 1
    .global _am2Vector3SubtractInPlace
    .type _am2Vector3SubtractInPlace,@function
_am2Vector3SubtractInPlace:
    fmov	@r4+,fr0
    mov	#-8,r0
    fmov	@r5+,fr4
    fmov	@r4+,fr1
    fmov	@r5+,fr5
    fsub	fr4,fr0
    fmov	@r4,fr2
    fmov	@r5,fr6
    fsub	fr5,fr1
    fmov	fr0,@(r0,r4)
    mov	#-4,r0
    fsub	fr6,fr2
    fmov	fr1,@(r0,r4)
    rts
    fmov	fr2,@r4

    .section .text.am2Vector3Subtract,"ax",@progbits
    .align 1
    .global _am2Vector3Subtract
    .type _am2Vector3Subtract,@function
_am2Vector3Subtract:
    fmov	@r5+,fr0
    fmov	@r6+,fr4
    fmov	@r5+,fr1
    fmov	@r6+,fr5
    fsub	fr4,fr0
    fmov	@r5,fr2
    fmov	@r6,fr6
    fsub	fr5,fr1
    fmov	fr0,@r4
    add	#4,r4
    fsub	fr6,fr2
    fmov	fr1,@r4
    add	#4,r4
    rts
    fmov	fr2,@r4

    .section .text.njUnitVector,"ax",@progbits
    .align 1
    .global _njUnitVector
    .type _njUnitVector,@function
    .global _am2Vector3NormalizeInPlace
    .set _am2Vector3NormalizeInPlace,_njUnitVector
    .global _NormalizeInPlace__Q27shenmuet8Vector3T1ZfRQ27shenmuet8Vector3T1Zf
    .set _NormalizeInPlace__Q27shenmuet8Vector3T1ZfRQ27shenmuet8Vector3T1Zf,_njUnitVector
_njUnitVector:
    mov	r4,r5
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fldi0	fr7
    add	#12,r5
    fipr	fv4,fv4
    fmov	fr7,fr0
    fsqrt	fr0
    fsrra	fr7
    fmul	fr7,fr6
    fmul	fr7,fr5
    fmul	fr7,fr4
    fmov	fr6,@-r5
    fmov	fr5,@-r5
    rts
    fmov	fr4,@-r5

    .section .text.am2Vector3Normalize,"ax",@progbits
    .align 1
    .global _am2Vector3Normalize
    .type _am2Vector3Normalize,@function
_am2Vector3Normalize:
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fldi0	fr7
    add	#12,r5
    fipr	fv4,fv4
    fmov	fr7,fr0
    fsqrt	fr0
    fsrra	fr7
    fmul	fr7,fr6
    fmul	fr7,fr5
    fmul	fr7,fr4
    fmov	fr6,@-r5
    fmov	fr5,@-r5
    rts
    fmov	fr4,@-r5

    .section .text.am2Vector3NormalizeFast,"ax",@progbits
    .align 1
    .global _am2Vector3NormalizeFast
    .type _am2Vector3NormalizeFast,@function
_am2Vector3NormalizeFast:
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fldi0	fr7
    fipr	fv4,fv4
    fsrra	fr7
    fmul	fr7,fr6
    fmul	fr7,fr5
    fmul	fr7,fr4
    fmov	fr6,@-r4
    fmov	fr5,@-r4
    rts
    fmov	fr4,@-r4

    .section .text.am2MultiplyPlaneProjection,"ax",@progbits
    .align 2
    .global _am2MultiplyPlaneProjection
    .type _am2MultiplyPlaneProjection,@function
_am2MultiplyPlaneProjection:
    fmov	fr12,@-r15
    fmov	@r5+,fr0
    fmov	fr13,@-r15
    fmov	@r4+,fr8
    fmov	fr14,@-r15
    fmov	@r5+,fr1
    fmov	fr15,@-r15
    fmov	@r4+,fr9
    fmov	@r5+,fr2
    fmov	@r4+,fr10
    fldi0	fr3
    fmov	@r4+,fr4
    fldi0	fr11
    fmov	@r4+,fr5
    fldi0	fr7
    fmov	@r4+,fr6
    fipr	fv0,fv4
    fldi1	fr3
    fdiv	fr7,fr3
    mova	.Lam2PlaneProjectionEnd,r0
    fipr	fv8,fv4
    fmov	fr0,fr12
    fmul	fr3,fr7
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi1	fr15
    fmul	fr7,fr14
    fschg
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fschg
    fneg	fr3
    fmov	fr6,fr7
    fldi1	fr11
    fmov	fr0,fr12
    fmul	fr3,fr7
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi0	fr15
    fmul	fr7,fr14
    fadd	fr11,fr14
    fschg
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fschg
    fmov	fr5,fr7
    fmul	fr3,fr7
    fmov	fr0,fr12
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi0	fr15
    fmul	fr7,fr14
    fadd	fr11,fr13
    fschg
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fschg
    fmov	fr4,fr7
    fmul	fr3,fr7
    fmov	fr0,fr12
    fmov	fr1,fr13
    fmul	fr7,fr12
    fmov	fr2,fr14
    fmul	fr7,fr13
    fldi0	fr15
    fmul	fr7,fr14
    fadd	fr11,fr12
    fschg
    fmov	fr12,fr0
    fmov	fr14,fr2
    fmov	@r0+,fr4
    fmov	@r0+,fr6
    fmov	@r0+,fr8
    fmov	@r0+,fr10
    fmov	@r0+,fr12
    fmov	@r0+,fr14
    fschg
    ftrv	xmtrx,fv0
    ftrv	xmtrx,fv4
    ftrv	xmtrx,fv8
    ftrv	xmtrx,fv12
    frchg
    add	#-12,r5
    fmov	@r5+,fr0
    fmov	@r5+,fr1
    fldi1	fr3
    fmov	@r5+,fr2
    ftrv	xmtrx,fv0
    fschg
    fmov	fr0,fr13
    fmov	fr2,fr15
    fschg
    fmov	@r15+,fr15
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    rts
    fmov	@r15+,fr12
    .align 2
.Lam2PlaneProjectionMatrix:
    .space 64
.Lam2PlaneProjectionEnd:

    .section .text.RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l,"ax",@progbits
    .align 4
    .global _RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l
    .type _RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l,@function
_RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l:
    lds r4,fpul
    fsca fpul,dr4
    fldi0 fr0
    fldi0 fr3
    fldi0 fr7
    fmov fr5,fr1
    fmov fr4,fr2
    fmov fr2,fr5
    fneg fr5
    fmov fr1,fr6
    ftrv xmtrx,fv0
    fldi0 fr4
    ftrv xmtrx,fv4
    fschg
    fmov fr0,fr5
    fmov fr2,fr7
    fmov fr4,fr9
    fmov fr6,fr11
    rts
    fschg
    .size _RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l,.-_RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l
    .balignw 16,0x0009

    .section .text.RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l,"ax",@progbits
    .align 4
    .global _RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l
    .type _RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l,@function
_RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l:
    lds r4,fpul
    fsca fpul,dr4
    fldi0 fr1
    fldi0 fr3
    fldi0 fr7
    fmov fr5,fr0
    fmov fr4,fr2
    fneg fr2
    fmov fr0,fr6
    ftrv xmtrx,fv0
    fldi0 fr5
    ftrv xmtrx,fv4
    fschg
    fmov fr0,fr1
    fmov fr2,fr3
    fmov fr4,fr9
    fmov fr6,fr11
    rts
    fschg
    .size _RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l,.-_RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l
    .balignw 16,0x0009

    .section .text.RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l,"ax",@progbits
    .align 4
    .global _RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l
    .type _RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l,@function
_RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l:
    lds r4,fpul
    fsca fpul,dr4
    fldi0 fr2
    fldi0 fr3
    fldi0 fr6
    fmov fr5,fr0
    fmov fr4,fr1
    fneg fr4
    ftrv xmtrx,fv0
    fldi0 fr7
    ftrv xmtrx,fv4
    fschg
    fmov fr0,fr1
    fmov fr2,fr3
    fmov fr4,fr5
    fmov fr6,fr7
    rts
    fschg
    .size _RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l,.-_RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l
    .balignw 16,0x0009

    .section .text.CalculateFixedSine__7shenmueUl,"ax",@progbits
    .align 1
    .global _CalculateFixedSine__7shenmueUl
    .type _CalculateFixedSine__7shenmueUl,@function
_CalculateFixedSine__7shenmueUl:
    lds r4,fpul
    fsca fpul,dr4
    rts
    fmov fr4,fr0
    .size _CalculateFixedSine__7shenmueUl,.-_CalculateFixedSine__7shenmueUl

    .section .text.CalculateFixedCosine__7shenmueUl,"ax",@progbits
    .align 1
    .global _CalculateFixedCosine__7shenmueUl
    .type _CalculateFixedCosine__7shenmueUl,@function
_CalculateFixedCosine__7shenmueUl:
    lds r4,fpul
    fsca fpul,dr4
    rts
    fmov fr5,fr0
    .size _CalculateFixedCosine__7shenmueUl,.-_CalculateFixedCosine__7shenmueUl

    .section .text.Scale__Q27shenmue9Matrix4x4fff,"ax",@progbits
    .align 4
    .global _Scale__Q27shenmue9Matrix4x4fff
    .type _Scale__Q27shenmue9Matrix4x4fff,@function
_Scale__Q27shenmue9Matrix4x4fff:
    fmov fr6,@-r15
    fmov fr5,@-r15
    fmov fr4,@-r15
    frchg
    flds fr15,fpul
    fmov @r15+,fr15
    fmul fr15,fr0
    fmul fr15,fr1
    fmul fr15,fr2
    fmul fr15,fr3
    fmov @r15+,fr15
    fmul fr15,fr4
    fmul fr15,fr5
    fmul fr15,fr6
    fmul fr15,fr7
    fmov @r15+,fr15
    fmul fr15,fr8
    fmul fr15,fr9
    fmul fr15,fr10
    fmul fr15,fr11
    fsts fpul,fr15
    rts
    frchg
    .size _Scale__Q27shenmue9Matrix4x4fff,.-_Scale__Q27shenmue9Matrix4x4fff
    .balignw 16,0x0009
