#include "platform/dc/packed_float.inc"

/* AM2 hand-written vector and matrix helpers that GameJam calls from game code. Straight-line SH-4 code with
   C linkage; each routine reproduces GameJam's instruction stream. */

    .text
    .little

    .macro squared_distance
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
    .endm

    .section .text.CalcMagnitude__Q27shenmuet8Vector3T1ZfRCQ27shenmuet8Vector3T1Zf,"ax",@progbits
    .align 2
    .global _CalcMagnitude__Q27shenmuet8Vector3T1ZfRCQ27shenmuet8Vector3T1Zf
    .type _CalcMagnitude__Q27shenmuet8Vector3T1ZfRCQ27shenmuet8Vector3T1Zf,@function
_CalcMagnitude__Q27shenmuet8Vector3T1ZfRCQ27shenmuet8Vector3T1Zf:
    fmov @r4+,fr4
    fmov @r4+,fr5
    fmov @r4+,fr6
    fldi0 fr7
    fipr fv4,fv4
    fmov fr7,fr0
    rts
    fsqrt fr0
    .size _CalcMagnitude__Q27shenmuet8Vector3T1ZfRCQ27shenmuet8Vector3T1Zf,.-_CalcMagnitude__Q27shenmuet8Vector3T1ZfRCQ27shenmuet8Vector3T1Zf

    .section .text.GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,"ax",@progbits
    .align 2
    .global _GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1
    .type _GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,@function
_GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1:
    squared_distance
    fmov fr7,fr0
    rts
    fsqrt fr0
    .size _GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,.-_GetEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1

    .section .text.GetSquaredDistanceXZ__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,"ax",@progbits
    .align 2
    .global _GetSquaredDistanceXZ__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1
    .type _GetSquaredDistanceXZ__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,@function
_GetSquaredDistanceXZ__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1:
    fmov @r4,fr0
    add #8,r4
    fmov @r5,fr1
    add #8,r5
    fsub fr1,fr0
    fmul fr0,fr0
    fmov @r4,fr1
    fmov @r5,fr2
    fsub fr2,fr1
    fmul fr1,fr1
    rts
    fadd fr1,fr0
    .size _GetSquaredDistanceXZ__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,.-_GetSquaredDistanceXZ__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1

    .global _am2SquaredMagnitude
    .type _am2SquaredMagnitude,@function
_am2SquaredMagnitude:
    fmov @r4+,fr4
    fmov @r4+,fr5
    fmov @r4+,fr6
    fldi0 fr7
    fipr fv4,fv4
    rts
    fmov fr7,fr0
    .size _am2SquaredMagnitude,.-_am2SquaredMagnitude

    .section .text.GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,"ax",@progbits
    .align 1
    .global _GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1
    .type _GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,@function
_GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1:
    squared_distance
    rts
    fmov	fr7,fr0
    .size _GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1,.-_GetSquaredEuclideanDistance__Q27shenmue2s2PCQ27shenmuet8Vector3T1ZfT1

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
    // MT7 uses the first 128 samples of the same octant table.
    .global __Q37shenmue2dc3sdk.g_mt7VertexAngleLookup
    .type __Q37shenmue2dc3sdk.g_mt7VertexAngleLookup,@object
__Q37shenmue2dc3sdk.g_mt7VertexAngleLookup:
    .byte 0,0,1,1,1,2,2,2,3,3,3,3,4,4,4,5
    .byte 5,5,6,6,6,7,7,7,8,8,8,8,9,9,9,10
    .byte 10,10,11,11,11,11,12,12,12,13,13,13,13,14,14,14
    .byte 15,15,15,15,16,16,16,17,17,17,17,18,18,18,18,19
    .byte 19,19,19,20,20,20,20,21,21,21,21,22,22,22,22,23
    .byte 23,23,23,23,24,24,24,24,25,25,25,25,25,26,26,26
    .byte 26,26,27,27,27,27,27,28,28,28,28,28,29,29,29,29
    .byte 29,29,30,30,30,30,30,31,31,31,31,31,31,32,32,32
    .size __Q37shenmue2dc3sdk.g_mt7VertexAngleLookup,.-__Q37shenmue2dc3sdk.g_mt7VertexAngleLookup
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

    .section .text.am2TriangleSinCos,"ax",@progbits
    .align 2
    .global _am2TriangleSinCos
    .type _am2TriangleSinCos,@function
_am2TriangleSinCos:
    fmov fr4,fr0
    fmul fr4,fr4
    fmul fr5,fr0
    fmul fr5,fr5
    fmul fr6,fr6
    fadd fr5,fr4
    fsub fr6,fr4
    fadd fr0,fr0
    fdiv fr0,fr4
    fldi1 fr1
    fcmp/gt fr1,fr4
    bf/s .Ltriangle_min
    fldi1 fr2
    bra .Ltriangle_sine
    fmov fr1,fr4
.Ltriangle_min:
    fneg fr2
    fcmp/gt fr4,fr2
    bf .Ltriangle_sine
    fmov fr2,fr4
.Ltriangle_sine:
    fmov fr4,@r6
    fmul fr4,fr4
    fsub fr4,fr1
    fsqrt fr1
    tst r4,r4
    bt/s .Ltriangle_done
    fneg fr1
    fneg fr1
.Ltriangle_done:
    rts
    fmov fr1,@r5
    .size _am2TriangleSinCos,.-_am2TriangleSinCos

    .align 2
    .global _am2AlignXAxis
    .type _am2AlignXAxis,@function
_am2AlignXAxis:
    fmov fr12,@-r15
    fmov @r4+,fr0
    fmov fr13,@-r15
    fmov @r4+,fr1
    fmov fr14,@-r15
    fmov @r4+,fr2
    fmov fr15,@-r15
    fldi0 fr3
    fschg
    fmov dr0,dr4
    fmov dr2,dr6
    fmov dr0,dr8
    fmov dr2,dr10
    fmov xd12,dr12
    fmov xd14,dr14
    fldi0 fr6
    fschg
    fipr fv8,fv8
    fsrra fr11
    fipr fv4,fv4
    fmov fr7,fr10
    fsrra fr7
    fsqrt fr10
    fmul fr7,fr1
    fmul fr7,fr0
    fneg fr2
    fmul fr11,fr2
    fmul fr11,fr10
    fmov fr0,fr5
    fsub fr11,fr11
    fmov fr1,fr4
    fsub fr7,fr7
    fmov fr10,fr0
    fmul fr5,fr0
    fmov fr10,fr1
    fmul fr4,fr1
    fmov fr2,fr8
    fmul fr5,fr8
    fmov fr2,fr9
    fmul fr4,fr9
    fneg fr2
    ftrv xmtrx,fv0
    fneg fr4
    ftrv xmtrx,fv4
    ftrv xmtrx,fv8
    frchg
    fmov @r15+,fr15
    fmov @r15+,fr14
    fmov @r15+,fr13
    rts
    fmov @r15+,fr12
    .size _am2AlignXAxis,.-_am2AlignXAxis

    .align 2
    .global _am2ProjectNegativeFixedAngle
    .type _am2ProjectNegativeFixedAngle,@function
_am2ProjectNegativeFixedAngle:
    lds r5,fpul
    fsca fpul,dr0
    fneg fr0
    fmul fr4,fr0
    fneg fr1
    fmul fr4,fr1
    add #8,r4
    fmov fr1,@-r4
    rts
    fmov fr0,@-r4
    .size _am2ProjectNegativeFixedAngle,.-_am2ProjectNegativeFixedAngle

    .section .text.am2VectorDifference,"ax",@progbits
    .align 1
    .global _am2VectorDifference
    .type _am2VectorDifference,@function
_am2VectorDifference:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l .Lfpscr_flush_denormals,r0
    lds r0,fpscr
#endif
    fmov @r4+,fr4
    fmov @r5+,fr5
    fsub fr5,fr4
    fmov fr4,@r6
    add #4,r6
    fmov @r4+,fr4
    fmov @r5+,fr5
    fsub fr5,fr4
    fmov fr4,@r6
    add #4,r6
    fmov @r4+,fr4
    fmov @r5+,fr5
    fsub fr5,fr4
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    fmov fr4,@r6
    mov.w .Lfpscr_default,r0
    rts
    lds r0,fpscr
.Lfpscr_default:
    .short 0x0401
    .align 2
.Lfpscr_flush_denormals:
    .long 0x040401
#else
    rts
    fmov fr4,@r6
#endif
    .size _am2VectorDifference,.-_am2VectorDifference

    .section .text.am2StoreXmtrxSingle,"ax",@progbits
    .align 2
    .global _am2StoreXmtrxSingle
    .type _am2StoreXmtrxSingle,@function
_am2StoreXmtrxSingle:
    add #64,r4
    frchg
    fmov fr15,@-r4
    fmov fr14,@-r4
    fmov fr13,@-r4
    fmov fr12,@-r4
    fmov fr11,@-r4
    fmov fr10,@-r4
    fmov fr9,@-r4
    fmov fr8,@-r4
    fmov fr7,@-r4
    fmov fr6,@-r4
    fmov fr5,@-r4
    fmov fr4,@-r4
    fmov fr3,@-r4
    fmov fr2,@-r4
    fmov fr1,@-r4
    fmov fr0,@-r4
    rts
    frchg
    .size _am2StoreXmtrxSingle,.-_am2StoreXmtrxSingle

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

    .section .text.F16ToF32__Q37shenmue2s213motion_details,"ax",@progbits
    .align 2
    .global _F16ToF32__Q37shenmue2s213motion_details
    .type _F16ToF32__Q37shenmue2s213motion_details,@function
_F16ToF32__Q37shenmue2s213motion_details:
    shll16 r4
    shll r4
    rotcl r0
    tst r4,r4
    bt .LhalfZero
    mov.l .LhalfBias,r1
    shlr2 r4
    shlr r4
    shlr r0
    rotcr r4
    add r1,r4
    lds r4,fpul
    rts
    fsts fpul,fr0
.LhalfZero:
    rts
    fldi0 fr0
    .size _F16ToF32__Q37shenmue2s213motion_details,.-_F16ToF32__Q37shenmue2s213motion_details

    .global _am2DecodePackedFloat
    .type _am2DecodePackedFloat,@function
_am2DecodePackedFloat:
    decode_packed_float .LhalfBias
    .size _am2DecodePackedFloat,.-_am2DecodePackedFloat

    .global _F32ToF16__Q37shenmue2s213motion_detailf
    .type _F32ToF16__Q37shenmue2s213motion_detailf,@function
_F32ToF16__Q37shenmue2s213motion_detailf:
    flds fr4,fpul
    sts fpul,r0
    mov r0,r1
    mov.l .LhalfBias,r2
    shll r1
    sub r2,r0
    shll2 r0
    shll2 r0
    rotcr r0
    tst r1,r1
    bt .LfloatZero
    shlr16 r0
    rts
    exts.w r0,r0
.LfloatZero:
    rts
    xor r0,r0
    .size _F32ToF16__Q37shenmue2s213motion_detailf,.-_F32ToF16__Q37shenmue2s213motion_detailf
.LhalfBias:
    .long 0x38000000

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

    .section .text.CalculateFixedSinCos__7shenmueUlPQ27shenmuet8Vector2T1Zf,"ax",@progbits
    .align 1
    .global _CalculateFixedSinCos__7shenmueUlPQ27shenmuet8Vector2T1Zf
    .type _CalculateFixedSinCos__7shenmueUlPQ27shenmuet8Vector2T1Zf,@function
_CalculateFixedSinCos__7shenmueUlPQ27shenmuet8Vector2T1Zf:
    lds r4,fpul
    add #8,r5
    fsca fpul,dr4
    fmov fr5,@-r5
    rts
    fmov fr4,@-r5
    .size _CalculateFixedSinCos__7shenmueUlPQ27shenmuet8Vector2T1Zf,.-_CalculateFixedSinCos__7shenmueUlPQ27shenmuet8Vector2T1Zf

    .global _am2ProjectFixedAngle
    .type _am2ProjectFixedAngle,@function
_am2ProjectFixedAngle:
    lds r4,fpul
    fsca fpul,dr0
    fmul fr4,fr0
    fmul fr5,fr1
    rts
    fadd fr1,fr0
    .size _am2ProjectFixedAngle,.-_am2ProjectFixedAngle

    .section .text.FixedAngleTangent__Q27shenmue2s2l,"ax",@progbits
    .align 1
    .global _FixedAngleTangent__Q27shenmue2s2l
    .type _FixedAngleTangent__Q27shenmue2s2l,@function
_FixedAngleTangent__Q27shenmue2s2l:
    lds r4,fpul
    fldi0 fr0
    fsca fpul,dr4
    fcmp/eq fr0,fr5
    bt .LtangentZero
    fdiv fr5,fr4
    rts
    fmov fr4,fr0
.LtangentZero:
    rts
    nop
    .size _FixedAngleTangent__Q27shenmue2s2l,.-_FixedAngleTangent__Q27shenmue2s2l

    .section .text.CalculatePlanarDistanceBetweenPoints__7shenmuePCQ27shenmuet8Vector3T1ZfT1,"ax",@progbits
    .align 1
    .global _CalculatePlanarDistanceBetweenPoints__7shenmuePCQ27shenmuet8Vector3T1ZfT1
    .type _CalculatePlanarDistanceBetweenPoints__7shenmuePCQ27shenmuet8Vector3T1ZfT1,@function
_CalculatePlanarDistanceBetweenPoints__7shenmuePCQ27shenmuet8Vector3T1ZfT1:
    fmov @r4,fr4
    add #8,r4
    fmov @r5,fr0
    add #8,r5
    fsub fr0,fr4
    fmov @r4,fr5
    fmov @r5,fr0
    fsub fr0,fr5
    .size _CalculatePlanarDistanceBetweenPoints__7shenmuePCQ27shenmuet8Vector3T1ZfT1,.-_CalculatePlanarDistanceBetweenPoints__7shenmuePCQ27shenmuet8Vector3T1ZfT1

    .global _CalculatePlanarMagnitude__7shenmueff
    .type _CalculatePlanarMagnitude__7shenmueff,@function
_CalculatePlanarMagnitude__7shenmueff:
    fmul fr4,fr4
    fmov fr4,fr0
    fmul fr5,fr5
    fadd fr5,fr0
    rts
    fsqrt fr0
    .size _CalculatePlanarMagnitude__7shenmueff,.-_CalculatePlanarMagnitude__7shenmueff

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

    .section .text.am2ParentConstraint,"ax",@progbits
    .align 3
    .global _am2ParentConstraint
    .type _am2ParentConstraint,@function
_am2ParentConstraint:
    /* Project the parent onto the strand. fr4 holds the requested strand length. */
    fmov fr12,@-r15
    fmov @r4+,fr5
    fmov @r5+,fr10
    fmov @r4+,fr6
    fmov @r5+,fr11
    fmov @r4+,fr7
    fmov @r5+,fr12
    fsub fr5,fr10
    fmov @r6+,fr1
    fsub fr6,fr11
    fmov @r6+,fr2
    fsub fr7,fr12
    fmov @r6+,fr3
    fsub fr1,fr5
    fmov fr10,fr8
    fsub fr2,fr6
    fsub fr3,fr7
    fmov fr5,fr9
    fmul fr10,fr8
    fmul fr10,fr9
    fmov fr11,fr0
    fmac fr0,fr11,fr8
    fmac fr0,fr6,fr9
    fmov fr12,fr0
    fmac fr0,fr12,fr8
    mov.l .LparentLimitsPtr,r0
    fmac fr0,fr7,fr9
    fneg fr8
    fmov @r0+,fr0
    fdiv fr8,fr9
    fcmp/gt fr0,fr9
    bt .LapplyParentConstraint
    rts
    fmov @r15+,fr12
.LparentLimitsPtr:
    .long .LparentLimits

.LapplyParentConstraint:
    /* Restore the distance from the parent before clamping to the strand origin. */
    fmov fr5,fr8
    fmul fr5,fr8
    fmov fr6,fr0
    fmac fr0,fr6,fr8
    fmov fr7,fr0
    fmac fr0,fr7,fr8
    fmov fr9,fr0
    fmac fr0,fr10,fr5
    add #-12,r4
    fmac fr0,fr11,fr6
    fmov @r0+,fr10
    fmac fr0,fr12,fr7
    fsqrt fr8
    fmov fr5,fr9
    fmul fr5,fr9
    fmov fr6,fr0
    fmac fr0,fr6,fr9
    fmov fr7,fr0
    fmac fr0,fr7,fr9
    fsqrt fr9
    fmov fr8,fr0
    fcmp/gt fr9,fr10
    bf .LscaleParentDistance
    fmov fr10,fr9
.LscaleParentDistance:
    fdiv fr9,fr0
    fmac fr0,fr7,fr3
    fmov @r15+,fr12
    fmac fr0,fr6,fr2
    fmov fr3,@-r5
    fmac fr0,fr5,fr1
    fmov fr2,@-r5
    bra .LclampDistance
    fmov fr1,@-r5
    .align 3
.LparentLimits:
    .float 0.2,0.0001
    .size _am2ParentConstraint,.-_am2ParentConstraint

    .global _am2ProjectEnabled
    .type _am2ProjectEnabled,@function
_am2ProjectEnabled:
    mov.l r9,@-r15
    mov.l r10,@-r15
    mov.l r11,@-r15
    mov.l r12,@-r15
    mov.l r13,@-r15
    fmov fr12,@-r15
    fmov fr13,@-r15
    sts.l pr,@-r15
    mov #1,r13
    mov #0,r9
    mov r4,r10
    mov r5,r11
    mov r6,r12
    fmov fr4,fr12
    fmov fr5,fr13
    tst r13,r7
    bt .LnextSurface
    mov r12,r5
    mov #2,r6
    bsr .LprojectSurface
    fmov fr13,fr4
    tst r0,r0
    bt .LnextSurface
    or r0,r9
    mov r11,r4
    mov r12,r5
    bsr .LclampDistance
    fmov fr12,fr4
.LnextSurface:
    .macro project_surface stride, count
    shll r13
    tst r13,r7
    bt/s 1f
    add #\stride,r10
    mov r12,r5
    mov #\count,r6
    mov r10,r4
    bsr .LprojectSurface
    fmov fr13,fr4
    tst r0,r0
    bt 1f
    or r0,r9
    mov r11,r4
    mov r12,r5
    bsr .LclampDistance
    fmov fr12,fr4
1:
    .endm
    project_surface 32,2
    project_surface 32,4
    project_surface 64,2
    .rept 5
    project_surface 32,2
    .endr
    project_surface 32,4
    project_surface 64,2
    project_surface 32,2
    .purgem project_surface
    mov r9,r0
    lds.l @r15+,pr
    fmov @r15+,fr13
    fmov @r15+,fr12
    mov.l @r15+,r13
    mov.l @r15+,r12
    mov.l @r15+,r11
    mov.l @r15+,r10
    rts
    mov.l @r15+,r9
    .size _am2ProjectEnabled,.-_am2ProjectEnabled

    .global _am2ClampDistance
    .type _am2ClampDistance,@function
_am2ClampDistance:
.LclampDistance:
    fmov fr4,fr0
    fmov @r4+,fr1
    fmov @r5+,fr4
    fmov @r4+,fr2
    fmov @r5+,fr5
    fmov @r4+,fr3
    fmov @r5+,fr6
    fldi0 fr7
    fsub fr1,fr4
    fsub fr2,fr5
    fsub fr3,fr6
    fipr fv4,fv4
    mov.l .LminLengthPtr,r0
    fmov @r0,fr8
    fcmp/gt fr8,fr7
    bt .LscaleDistance
    fmov fr8,fr7
.LscaleDistance:
    fsrra fr7
    fmul fr7,fr0
    fmac fr0,fr6,fr3
    fmov fr3,@-r5
    fmac fr0,fr5,fr2
    fmov fr2,@-r5
    fmac fr0,fr4,fr1
    rts
    fmov fr1,@-r5
    .size _am2ClampDistance,.-_am2ClampDistance
.LminLengthPtr:
    .long .LminLength
    .balignw 8,0x0009
.LminLength:
    .float 0.0000001

    .global _am2ProjectSurface
    .type _am2ProjectSurface,@function
_am2ProjectSurface:
.LprojectSurface:
    fmov fr12,@-r15
    fmov fr13,@-r15
    fmov fr14,@-r15
    fmov fr15,@-r15
    fmov fr4,@-r15
    mov.l .LlimitsPtr,r2
    fmov @r4+,fr5
    fmov @r2+,fr12
    fmov @r4+,fr6
    fmov @r2+,fr13
    fmov @r4+,fr7
    fmov @r2+,fr14
    fmov @r4+,fr8
    fmov @r2+,fr15
    fldi1 fr11
    mov #2,r0
    mov #1,r1
    cmp/gt r0,r6
    bt .Lsegment
    xor r1,r1
.Lsegment:
    add #-1,r6
    cmp/pl r6
    bf .LprojectPoint
    fmov fr5,fr1
    fmov fr6,fr2
    fmov fr7,fr3
    fmov fr8,fr4
    fmov @r4+,fr5
    fmov @r4+,fr6
    fsub fr5,fr1
    fmov @r4+,fr7
    fsub fr6,fr2
    fmov @r4+,fr8
    fsub fr7,fr3
    fmov fr1,fr9
    fsub fr8,fr4
    fmul fr1,fr9
    fmov fr2,fr0
    fmac fr0,fr2,fr9
    fmov fr3,fr0
    fmac fr0,fr3,fr9
    fcmp/gt fr9,fr15
    bf .LsegmentRatio
    fmov fr15,fr9
.LsegmentRatio:
    fmov @r5+,fr10
    fmov @r5+,fr0
    fsub fr5,fr10
    fmul fr1,fr10
    fsub fr6,fr0
    fmac fr0,fr2,fr10
    fmov @r5+,fr0
    fsub fr7,fr0
    fmac fr0,fr3,fr10
    add #-12,r5
    fmov fr10,fr0
    fldi0 fr10
    fdiv fr9,fr0
    tst r1,r1
    bt .LreduceRatio
    fcmp/gt fr14,fr0
    bt .LreduceRatio
    fcmp/gt fr0,fr13
    bf .LlimitRatio
    bra .LlimitRatio
    fadd fr12,fr0
    .align 2
.LlimitsPtr:
    .long .LsurfaceLimits
.LreduceRatio:
    fsub fr12,fr0
.LlimitRatio:
    fcmp/gt fr0,fr10
    bf .LupperRatio
    fmov fr10,fr0
.LupperRatio:
    fcmp/gt fr11,fr0
    bf .LinterpSurface
    fmov fr11,fr0
.LinterpSurface:
    fmac fr0,fr1,fr5
    fmac fr0,fr2,fr6
    fmac fr0,fr3,fr7
    bra .Lsegment
    fmac fr0,fr4,fr8
.LprojectPoint:
    fmov @r5+,fr0
    fmov @r5+,fr1
    fsub fr5,fr0
    fmov @r5+,fr2
    fsub fr6,fr1
    fldi0 fr3
    fsub fr7,fr2
    fipr fv0,fv0
    fmov @r15+,fr4
    fadd fr8,fr4
    fmov @r2+,fr10
    fmov fr4,fr8
    fmul fr4,fr4
    xor r0,r0
    fcmp/gt fr3,fr4
    bf .LprojectionDone
    fcmp/gt fr3,fr10
    bf .LscaleRadius
    fmov fr10,fr3
.LscaleRadius:
    fsrra fr3
    mov #1,r0
    fmul fr3,fr8
    fmov fr0,fr3
    fmov fr8,fr0
    fmac fr0,fr2,fr7
    fmac fr0,fr1,fr6
    fmov fr7,@-r5
    fmac fr0,fr3,fr5
    fmov fr6,@-r5
    fmov fr5,@-r5
.LprojectionDone:
    fmov @r15+,fr15
    fmov @r15+,fr14
    fmov @r15+,fr13
    rts
    fmov @r15+,fr12
    .size _am2ProjectSurface,.-_am2ProjectSurface
    .balignw 8,0x0009
.LsurfaceLimits:
    .float 0.1,0.4,0.6,0.0000001,0.0000001

    .global _am2AlignEndpoint
    .type _am2AlignEndpoint,@function
_am2AlignEndpoint:
    sts.l pr,@-r15
    fmov @r5+,fr0
    fmov @r5+,fr1
    fmov @r5+,fr2
    fmov @r4+,fr4
    fmov @r4+,fr5
    fmov @r4+,fr6
    fsub fr4,fr0
    fsub fr5,fr1
    fsub fr6,fr2
    fldi1 fr7
    ftrv xmtrx,fv4
    fschg
    fmov dr4,xd12
    fmov dr6,xd14
    fschg
    fldi0 fr3
    fipr fv0,fv0
    fsrra fr3
    fmul fr3,fr0
    fmul fr3,fr1
    fmul fr3,fr2
    mov.l .LdownPtr,r4
    mov.l .LdirectionEndPtr,r5
    fmov fr2,@-r5
    fmov fr1,@-r5
    mov.l .LbuildRotation,r0
    jsr @r0
    fmov fr0,@-r5
    lds.l @r15+,pr
    rts
    nop
    .size _am2AlignEndpoint,.-_am2AlignEndpoint
.LdownPtr:
    .long .Ldown
.LdirectionEndPtr:
    .long .LdirectionEnd
.LbuildRotation:
    .long _Matrix4x4_BuildRotationMatrix__Q27shenmue2s2RCQ27shenmuet8Vector3T1ZfT1
.Ldown:
    .float 0.0,-1.0,0.0
.Ldirection:
    .float 0.0,0.0,0.0
.LdirectionEnd:
