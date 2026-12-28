#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.dc_mt7_matrix,"ax"


    .balign 4
    .global _shenmue_dc_mt7_multiply_projection_rows
    .type _shenmue_dc_mt7_multiply_projection_rows,@function
// @verified - d
_shenmue_dc_mt7_multiply_projection_rows:
    fmov.s fr15,@-r15
    fmov.s fr14,@-r15
    fmov.s fr13,@-r15
    fmov.s fr12,@-r15
    fschg
    fmov.s @r4+,fr0
    fmov.s @r4+,fr2
    fmov.s @r4+,fr4
    fmov.s @r4+,fr6
    ftrv xmtrx,fv0
    fmov.s @r4+,fr8
    fmov.s @r4+,fr10
    ftrv xmtrx,fv4
    fmov.s @r4+,fr12
    fmov.s @r4+,fr14
    ftrv xmtrx,fv8
    ftrv xmtrx,fv12
    fschg
    frchg
    fmov.s @r15+,fr12
    fmov.s @r15+,fr13
    fmov.s @r15+,fr14
    rts
    fmov.s @r15+,fr15
    .size _shenmue_dc_mt7_multiply_projection_rows,.-_shenmue_dc_mt7_multiply_projection_rows

    .global _shenmue_dc_mt7_multiply_work_matrix
    .type _shenmue_dc_mt7_multiply_work_matrix,@function
// @verified - d
_shenmue_dc_mt7_multiply_work_matrix:
    fmov.s fr15,@-r15
    fmov.s fr14,@-r15
    fmov.s fr13,@-r15
    fmov.s fr12,@-r15
    fschg
    fmov.s @r4+,fr0
    fmov.s @r4+,fr2
    fmov.s @r4+,fr4
    fmov.s @r4+,fr6
    fmov.s @r4+,fr8
    fmov.s @r4+,fr10
    fmov.s @r4+,fr12
    fmov.s @r4+,fr14
    frchg
    fschg
    ftrv xmtrx,fv0
    ftrv xmtrx,fv4
    ftrv xmtrx,fv8
    ftrv xmtrx,fv12
    frchg
    fmov.s @r15+,fr12
    fmov.s @r15+,fr13
    fmov.s @r15+,fr14
    rts
    fmov.s @r15+,fr15
    .size _shenmue_dc_mt7_multiply_work_matrix,.-_shenmue_dc_mt7_multiply_work_matrix

    .section .text.shenmue_dc_mt7_multiply_xmtrx_pair,"ax"
    .align 1
    .global _shenmue_dc_mt7_multiply_xmtrx_pair
    .type _shenmue_dc_mt7_multiply_xmtrx_pair,@function
// @verified - d
_shenmue_dc_mt7_multiply_xmtrx_pair:
    fmov.s fr15,@-r15
    fmov.s fr14,@-r15
    fmov.s fr13,@-r15
    fmov.s fr12,@-r15
    fschg
    fmov.s @r4+,fr0
    fmov.s @r4+,fr2
    fmov.s @r4+,fr4
    fmov.s @r4+,fr6
    fmov.s @r4+,fr8
    fmov.s @r4+,fr10
    fmov.s @r4+,fr12
    fmov.s @r4+,fr14
    fschg
    frchg
    mov r5,r4
    pref @r4
    ftrv xmtrx,fv0
    add #32,r4
    ftrv xmtrx,fv4
    ftrv xmtrx,fv8
    ftrv xmtrx,fv12
    pref @r4
    frchg
    fmov.s @r5+,fr0
    fmov.s @r5+,fr1
    fmov.s @r5+,fr2
    fmov.s @r5+,fr3
    fmov.s @r5+,fr4
    fmov.s @r5+,fr5
    fmov.s @r5+,fr6
    fmov.s @r5+,fr7
    fmov.s @r5+,fr8
    fmov.s @r5+,fr9
    fmov.s @r5+,fr10
    fmov.s @r5+,fr11
    fmov.s @r5+,fr12
    fmov.s @r5+,fr13
    fmov.s @r5+,fr14
    fmov.s @r5+,fr15
    frchg
    ftrv xmtrx,fv0
    ftrv xmtrx,fv4
    ftrv xmtrx,fv8
    ftrv xmtrx,fv12
    frchg
    fmov.s @r15+,fr12
    fmov.s @r15+,fr13
    fmov.s @r15+,fr14
    rts
    fmov.s @r15+,fr15
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_mt7_multiply_xmtrx_pair,.-_shenmue_dc_mt7_multiply_xmtrx_pair

    .section .text.shenmue_dc_mt7_load_raster_matrix,"ax"
    .align 1
    .global _shenmue_dc_mt7_load_raster_matrix
    .type _shenmue_dc_mt7_load_raster_matrix,@function
// @verified - d
_shenmue_dc_mt7_load_raster_matrix:
    frchg
    fmov.s @r4+,fr1
    fmov.s @r4,fr2
    add #8,r4
    fmov.s @r4,fr3
    fmov.s @r4+,fr0
    fneg fr3
    fmov.s @r4+,fr5
    fmov.s @r4,fr6
    add #8,r4
    fmov.s @r4,fr7
    fmov.s @r4+,fr4
    fneg fr7
    fmov.s @r4+,fr9
    fmov.s @r4,fr10
    add #8,r4
    fmov.s @r4,fr11
    fmov.s @r4+,fr8
    fneg fr11
    fmov.s @r4+,fr13
    fmov.s @r4,fr14
    add #8,r4
    fmov.s @r4,fr15
    fmov.s @r4+,fr12
    fneg fr15
    rts
    frchg
    .size _shenmue_dc_mt7_load_raster_matrix,.-_shenmue_dc_mt7_load_raster_matrix

#endif
