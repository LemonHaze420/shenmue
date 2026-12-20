#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.shenmue_dc_store_xmtrx,"ax",@progbits
    .align 4
    .global _shenmue_dc_store_xmtrx
    .type _shenmue_dc_store_xmtrx,@function
// @verified - d
_shenmue_dc_store_xmtrx:
    add	#64,r4
    frchg
    fmov	fr15,@-r4
    fmov	fr14,@-r4
    fmov	fr13,@-r4
    fmov	fr12,@-r4
    fmov	fr11,@-r4
    fmov	fr10,@-r4
    fmov	fr9,@-r4
    fmov	fr8,@-r4
    fmov	fr7,@-r4
    fmov	fr6,@-r4
    fmov	fr5,@-r4
    fmov	fr4,@-r4
    fmov	fr3,@-r4
    fmov	fr2,@-r4
    fmov	fr1,@-r4
    fmov	fr0,@-r4
    frchg
    rts
    mov	r4,r0
    nop
    nop
    nop
    .size _shenmue_dc_store_xmtrx,.-_shenmue_dc_store_xmtrx

    .section .text.shenmue_dc_store_xmtrx3x3,"ax",@progbits
    .align 4
    .global _shenmue_dc_store_xmtrx3x3
    .type _shenmue_dc_store_xmtrx3x3,@function
// @verified - d
_shenmue_dc_store_xmtrx3x3:
    add	#36,r4
    frchg
    fmov	fr10,@-r4
    fmov	fr9,@-r4
    fmov	fr8,@-r4
    fmov	fr6,@-r4
    fmov	fr5,@-r4
    fmov	fr4,@-r4
    fmov	fr2,@-r4
    fmov	fr1,@-r4
    fmov	fr0,@-r4
    frchg
    rts
    mov	r4,r0
    nop
    nop
    .size _shenmue_dc_store_xmtrx3x3,.-_shenmue_dc_store_xmtrx3x3

    .section .text.shenmue_dc_store_xmtrx_basis,"ax",@progbits
    .align 4
    .global _shenmue_dc_store_xmtrx_basis
    .type _shenmue_dc_store_xmtrx_basis,@function
// @verified - d
_shenmue_dc_store_xmtrx_basis:
    add	#44,r4
    frchg
    fmov	fr10,@-r4
    fmov	fr9,@-r4
    fmov	fr8,@-r4
    add	#-4,r4
    fmov	fr6,@-r4
    fmov	fr5,@-r4
    fmov	fr4,@-r4
    add	#-4,r4
    fmov	fr2,@-r4
    fmov	fr1,@-r4
    fmov	fr0,@-r4
    frchg
    rts
    mov	r4,r0
    .size _shenmue_dc_store_xmtrx_basis,.-_shenmue_dc_store_xmtrx_basis

    .section .text.shenmue_dc_store_xmtrx4x3,"ax",@progbits
    .align 4
    .global _shenmue_dc_store_xmtrx4x3
    .type _shenmue_dc_store_xmtrx4x3,@function
// @verified - d
_shenmue_dc_store_xmtrx4x3:
    add	#48,r4
    frchg
    fmov	fr14,@-r4
    fmov	fr13,@-r4
    fmov	fr12,@-r4
    fmov	fr10,@-r4
    fmov	fr9,@-r4
    fmov	fr8,@-r4
    fmov	fr6,@-r4
    fmov	fr5,@-r4
    fmov	fr4,@-r4
    fmov	fr2,@-r4
    fmov	fr1,@-r4
    fmov	fr0,@-r4
    frchg
    rts
    mov	r4,r0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_store_xmtrx4x3,.-_shenmue_dc_store_xmtrx4x3

    .section .text.shenmue_dc_store_xmtrx_pairs,"ax",@progbits
    .align 4
    .global _shenmue_dc_store_xmtrx_pairs
    .type _shenmue_dc_store_xmtrx_pairs,@function
// @verified - d
_shenmue_dc_store_xmtrx_pairs:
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
    rts
    mov	r4,r0
    nop
    nop
    nop
    .size _shenmue_dc_store_xmtrx_pairs,.-_shenmue_dc_store_xmtrx_pairs

    .section .text.GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf,"ax",@progbits
    .align 4
    .global _GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf
    .type _GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf,@function
// @verified - d
_GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf:
    add	#12,r4
    frchg
    fmov	fr14,@-r4
    fmov	fr13,@-r4
    fmov	fr12,@-r4
    rts
    frchg
    nop
    .size _GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf,.-_GetTranslation__Q27shenmue12matrix_stackPQ27shenmuet8Vector3T1Zf

    .section .text.shenmue_dc_load_xmtrx3x3,"ax",@progbits
    .align 4
    .global _shenmue_dc_load_xmtrx3x3
    .type _shenmue_dc_load_xmtrx3x3,@function
// @verified - d
_shenmue_dc_load_xmtrx3x3:
    frchg
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fmov	@r4+,fr8
    fmov	@r4+,fr9
    fmov	@r4+,fr10
    fldi0	fr3
    fldi0	fr7
    fldi0	fr11
    rts
    frchg
    nop
    .size _shenmue_dc_load_xmtrx3x3,.-_shenmue_dc_load_xmtrx3x3

    .section .text.shenmue_dc_load_xmtrx_basis,"ax",@progbits
    .align 4
    .global _shenmue_dc_load_xmtrx_basis
    .type _shenmue_dc_load_xmtrx_basis,@function
// @verified - d
_shenmue_dc_load_xmtrx_basis:
    frchg
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4,fr2
    add	#8,r4
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4,fr6
    add	#8,r4
    fmov	@r4+,fr8
    fmov	@r4+,fr9
    fmov	@r4,fr10
    fldi0	fr3
    fldi0	fr7
    fldi0	fr11
    rts
    frchg
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_load_xmtrx_basis,.-_shenmue_dc_load_xmtrx_basis

    .section .text.shenmue_dc_load_xmtrx4x3,"ax",@progbits
    .align 4
    .global _shenmue_dc_load_xmtrx4x3
    .type _shenmue_dc_load_xmtrx4x3,@function
// @verified - d
_shenmue_dc_load_xmtrx4x3:
    frchg
    fmov	@r4+,fr0
    fmov	@r4+,fr1
    fmov	@r4+,fr2
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fmov	@r4+,fr8
    fmov	@r4+,fr9
    fmov	@r4+,fr10
    fmov	@r4+,fr12
    fmov	@r4+,fr13
    fmov	@r4+,fr14
    fldi0	fr3
    fldi0	fr7
    fldi0	fr11
    fldi1	fr15
    rts
    frchg
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_load_xmtrx4x3,.-_shenmue_dc_load_xmtrx4x3

    .section .text.shenmue_dc_load_xmtrx,"ax",@progbits
    .align 4
    .global _shenmue_dc_load_xmtrx
    .type _shenmue_dc_load_xmtrx,@function
// @verified - d
_shenmue_dc_load_xmtrx:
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
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_load_xmtrx,.-_shenmue_dc_load_xmtrx

    .section .text.shenmue_dc_load_xmtrx_pairs,"ax",@progbits
    .align 4
    .global _shenmue_dc_load_xmtrx_pairs
    .type _shenmue_dc_load_xmtrx_pairs,@function
// @verified - d
_shenmue_dc_load_xmtrx_pairs:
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
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_load_xmtrx_pairs,.-_shenmue_dc_load_xmtrx_pairs

    .section .text.shenmue_dc_pop_matrix_stack_entry,"ax",@progbits
    .align 4
    .global _shenmue_dc_pop_matrix_stack_entry
    .type _shenmue_dc_pop_matrix_stack_entry,@function
// @verified - d
_shenmue_dc_pop_matrix_stack_entry:
    cmp/pl	r4
    mov.w	@r5+,r6
    bt	.L6ca8
    mov	#1,r4
.L6ca8:
    mov.w	@r5,r2
    add	#-2,r5
    cmp/ge	r4,r6
    sub	r4,r6
    bt	.L6cb4
    mov	#0,r6
.L6cb4:
    movt	r0
    mov.l	@(4,r5),r7
    mov	r6,r4
    shll8	r4
    cmp/ge	r2,r6
    shlr2	r4
    mov.w	r6,@r5
    add	r4,r7
    bt	.L6cc8
    mov.l	r7,@(8,r5)
.L6cc8:
    rts
    nop
    nop
    nop
    .size _shenmue_dc_pop_matrix_stack_entry,.-_shenmue_dc_pop_matrix_stack_entry

    .section .text.PopCurrentMatrix__Q27shenmue2s2l,"ax",@progbits
    .align 4
    .global _PopCurrentMatrix__Q27shenmue2s2l
    .type _PopCurrentMatrix__Q27shenmue2s2l,@function
// @verified - d
_PopCurrentMatrix__Q27shenmue2s2l:
    mov.l	.L6d10,r3
    cmp/pl	r4
    bt	.L6cd8
    mov	#1,r4
.L6cd8:
    mov.w	@r3+,r6
    fschg
    mov.w	@r3,r2
    add	#-2,r3
    cmp/ge	r4,r6
    sub	r4,r6
    bt	.L6ce8
    mov	#0,r6
.L6ce8:
    movt	r0
    mov.l	@(4,r3),r7
    mov	r6,r4
    shll8	r4
    cmp/ge	r2,r6
    shlr2	r4
    mov.w	r6,@r3
    add	r4,r7
    bt	.L6cfc
    mov.l	r7,@(8,r3)
.L6cfc:
    fmov	@r7+,fr1
    fmov	@r7+,fr3
    fmov	@r7+,fr5
    fmov	@r7+,fr7
    fmov	@r7+,fr9
    fmov	@r7+,fr11
    fmov	@r7+,fr13
    fmov	@r7+,fr15
    rts
    fschg
.L6d10:
    .long	_shenmue_dc_matrix_stack
    nop
    nop
    nop
    nop
    nop
    nop
    .size _PopCurrentMatrix__Q27shenmue2s2l,.-_PopCurrentMatrix__Q27shenmue2s2l

    .section .text.Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4,"ax",@progbits
    .align 4
    .global _Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
    .type _Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4,@function
// @verified - d
_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4:
    mov.l	.L6d5c,r3
    frchg
    fschg
    mov.l	@(8,r3),r1
    mov.l	@r3,r2
    mov	r1,r7
    add	#64,r1
    fmov	fr14,@-r1
    exts.w	r2,r6
    fmov	fr12,@-r1
    swap.w	r2,r2
    fmov	fr10,@-r1
    exts.w	r2,r2
    fmov	fr8,@-r1
    cmp/gt	r6,r2
    fmov	fr6,@-r1
    movt	r0
    fmov	fr4,@-r1
    add	#1,r6
    fmov	fr2,@-r1
    add	#64,r7
    fmov	fr0,@-r1
    bf.s	.L6d50
    mov.l	r7,@(8,r3)
.L6d50:
    tst	r4,r4
    bf.s	.L6d60
    mov.w	r6,@r3
    fschg
    rts
    frchg
.L6d5c:
    .long	_shenmue_dc_matrix_stack
.L6d60:
    mov	#4,r1
    pref	@r4
    tst	r1,r4
    bt	.L6d8e
    fschg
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
.L6d8e:
    fmov	@r4+,fr0
    fmov	@r4+,fr2
    fmov	@r4+,fr4
    fmov	@r4+,fr6
    fmov	@r4+,fr8
    fmov	@r4+,fr10
    fmov	@r4+,fr12
    fmov	@r4+,fr14
    fschg
    rts
    frchg
    nop
    nop
    nop
    nop
    nop
    nop
    .size _Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4,.-_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4

    .section .text.shenmue_dc_rotate_x_inverse_sincos,"ax",@progbits
    .align 4
    .global _shenmue_dc_rotate_x_inverse_sincos
    .type _shenmue_dc_rotate_x_inverse_sincos,@function
// @verified - d
_shenmue_dc_rotate_x_inverse_sincos:
    fmov	fr5,fr1
    fmov	fr4,fr2
    fldi0	fr0
    fldi0	fr3
    fmov	fr5,fr6
    fmov	fr4,fr5
    ftrv	xmtrx,fv0
    fldi0	fr4
    fldi0	fr7
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr5
    fmov	fr2,fr7
    fmov	fr4,fr9
    fmov	fr6,fr11
    rts
    fschg
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_rotate_x_inverse_sincos,.-_shenmue_dc_rotate_x_inverse_sincos

    .section .text.shenmue_dc_rotate_x_inverse,"ax",@progbits
    .align 4
    .global _shenmue_dc_rotate_x_inverse
    .type _shenmue_dc_rotate_x_inverse,@function
// @verified - d
_shenmue_dc_rotate_x_inverse:
    lds	r4,fpul
    fsca	fpul,dr4
    fldi0	fr0
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr1
    fmov	fr4,fr5
    fmov	fr5,fr2
    fneg	fr2
    fmov	fr1,fr6
    ftrv	xmtrx,fv0
    fldi0	fr4
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr5
    fmov	fr2,fr7
    fmov	fr4,fr9
    fmov	fr6,fr11
    rts
    fschg
    nop
    nop
    nop
    nop
    .size _shenmue_dc_rotate_x_inverse,.-_shenmue_dc_rotate_x_inverse

    .section .text.shenmue_dc_rotate_y_inverse_sincos,"ax",@progbits
    .align 4
    .global _shenmue_dc_rotate_y_inverse_sincos
    .type _shenmue_dc_rotate_y_inverse_sincos,@function
// @verified - d
_shenmue_dc_rotate_y_inverse_sincos:
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr4
    fmov	fr0,fr6
    fldi0	fr1
    fldi0	fr3
    ftrv	xmtrx,fv0
    fldi0	fr5
    fldi0	fr7
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    rts
    fschg
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_rotate_y_inverse_sincos,.-_shenmue_dc_rotate_y_inverse_sincos

    .section .text.shenmue_dc_rotate_y_inverse,"ax",@progbits
    .align 4
    .global _shenmue_dc_rotate_y_inverse
    .type _shenmue_dc_rotate_y_inverse,@function
// @verified - d
_shenmue_dc_rotate_y_inverse:
    lds	r4,fpul
    fsca	fpul,dr4
    fldi0	fr1
    fldi0	fr3
    fldi0	fr7
    fmov	fr5,fr0
    fmov	fr4,fr2
    fneg	fr4
    fmov	fr0,fr6
    ftrv	xmtrx,fv0
    fldi0	fr5
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr9
    fmov	fr6,fr11
    rts
    fschg
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_rotate_y_inverse,.-_shenmue_dc_rotate_y_inverse

    .section .text.shenmue_dc_rotate_z_inverse_sincos,"ax",@progbits
    .align 4
    .global _shenmue_dc_rotate_z_inverse_sincos
    .type _shenmue_dc_rotate_z_inverse_sincos,@function
// @verified - d
_shenmue_dc_rotate_z_inverse_sincos:
    fmov	fr4,fr1
    fneg	fr1
    fmov	fr5,fr0
    fldi0	fr2
    fldi0	fr3
    ftrv	xmtrx,fv0
    fldi0	fr6
    fldi0	fr7
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    rts
    fschg
    .size _shenmue_dc_rotate_z_inverse_sincos,.-_shenmue_dc_rotate_z_inverse_sincos

    .section .text.shenmue_dc_rotate_z_inverse,"ax",@progbits
    .align 4
    .global _shenmue_dc_rotate_z_inverse
    .type _shenmue_dc_rotate_z_inverse,@function
// @verified - d
_shenmue_dc_rotate_z_inverse:
    lds	r4,fpul
    fsca	fpul,dr4
    fldi0	fr2
    fldi0	fr3
    fldi0	fr6
    fmov	fr5,fr0
    fmov	fr4,fr1
    fneg	fr1
    ftrv	xmtrx,fv0
    fldi0	fr7
    ftrv	xmtrx,fv4
    fschg
    fmov	fr0,fr1
    fmov	fr2,fr3
    fmov	fr4,fr5
    fmov	fr6,fr7
    rts
    fschg
    nop
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_rotate_z_inverse,.-_shenmue_dc_rotate_z_inverse

    .section .text.shenmue_dc_transform_vector4,"ax",@progbits
    .align 4
    .global _shenmue_dc_transform_vector4
    .type _shenmue_dc_transform_vector4,@function
// @verified - d
_shenmue_dc_transform_vector4:
    fmov	@r4+,fr4
    fmov	@r4+,fr5
    fmov	@r4+,fr6
    fmov	@r4+,fr7
    ftrv	xmtrx,fv4
    add	#16,r5
    fmov	fr7,@-r5
    fmov	fr6,@-r5
    fmov	fr5,@-r5
    rts
    fmov	fr4,@-r5
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_transform_vector4,.-_shenmue_dc_transform_vector4

    .section .text.shenmue_dc_negate_xmtrx_rows_yz,"ax",@progbits
    .align 4
    .global _shenmue_dc_negate_xmtrx_rows_yz
    .type _shenmue_dc_negate_xmtrx_rows_yz,@function
// @verified - d
_shenmue_dc_negate_xmtrx_rows_yz:
    frchg
    fneg	fr4
    fneg	fr5
    fneg	fr6
    fneg	fr7
    fneg	fr8
    fneg	fr9
    fneg	fr10
    fneg	fr11
    rts
    frchg
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_negate_xmtrx_rows_yz,.-_shenmue_dc_negate_xmtrx_rows_yz

    .section .text.shenmue_dc_negate_xmtrx_row_z,"ax",@progbits
    .align 4
    .global _shenmue_dc_negate_xmtrx_row_z
    .type _shenmue_dc_negate_xmtrx_row_z,@function
// @verified - d
_shenmue_dc_negate_xmtrx_row_z:
    frchg
    fneg	fr8
    fneg	fr9
    fneg	fr10
    fneg	fr11
    rts
    frchg
    nop
    .size _shenmue_dc_negate_xmtrx_row_z,.-_shenmue_dc_negate_xmtrx_row_z

    .section .text.shenmue_dc_negate_xmtrx_rows_xz,"ax",@progbits
    .align 4
    .global _shenmue_dc_negate_xmtrx_rows_xz
    .type _shenmue_dc_negate_xmtrx_rows_xz,@function
// @verified - d
_shenmue_dc_negate_xmtrx_rows_xz:
    frchg
    fneg	fr0
    fneg	fr1
    fneg	fr2
    fneg	fr3
    fneg	fr8
    fneg	fr9
    fneg	fr10
    fneg	fr11
    rts
    frchg
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_negate_xmtrx_rows_xz,.-_shenmue_dc_negate_xmtrx_rows_xz

    .section .text.shenmue_dc_negate_xmtrx_row_x,"ax",@progbits
    .align 4
    .global _shenmue_dc_negate_xmtrx_row_x
    .type _shenmue_dc_negate_xmtrx_row_x,@function
// @verified - d
_shenmue_dc_negate_xmtrx_row_x:
    frchg
    fneg	fr0
    fneg	fr1
    fneg	fr2
    fneg	fr3
    rts
    frchg
    nop
    .size _shenmue_dc_negate_xmtrx_row_x,.-_shenmue_dc_negate_xmtrx_row_x

    .section .text.shenmue_dc_negate_xmtrx_rows_xy,"ax",@progbits
    .align 4
    .global _shenmue_dc_negate_xmtrx_rows_xy
    .type _shenmue_dc_negate_xmtrx_rows_xy,@function
// @verified - d
_shenmue_dc_negate_xmtrx_rows_xy:
    frchg
    fneg	fr0
    fneg	fr1
    fneg	fr2
    fneg	fr3
    fneg	fr4
    fneg	fr5
    fneg	fr6
    fneg	fr7
    rts
    frchg
    nop
    nop
    nop
    nop
    nop
    .size _shenmue_dc_negate_xmtrx_rows_xy,.-_shenmue_dc_negate_xmtrx_rows_xy

    .section .text.shenmue_dc_negate_xmtrx_row_y,"ax",@progbits
    .align 4
    .global _shenmue_dc_negate_xmtrx_row_y
    .type _shenmue_dc_negate_xmtrx_row_y,@function
// @verified - d
_shenmue_dc_negate_xmtrx_row_y:
    frchg
    fneg	fr4
    fneg	fr5
    fneg	fr6
    fneg	fr7
    rts
    frchg
    nop
    .size _shenmue_dc_negate_xmtrx_row_y,.-_shenmue_dc_negate_xmtrx_row_y

    .section .text.shenmue_dc_unit_xmtrx3x3,"ax",@progbits
    .align 2
    .global _shenmue_dc_unit_xmtrx3x3
    .type _shenmue_dc_unit_xmtrx3x3,@function
// @verified - d
_shenmue_dc_unit_xmtrx3x3:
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
    rts
    frchg
    .size _shenmue_dc_unit_xmtrx3x3,.-_shenmue_dc_unit_xmtrx3x3

#endif
