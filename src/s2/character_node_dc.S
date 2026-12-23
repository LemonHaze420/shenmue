#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
    .section .text.ApplyRecursiveCharacterNodeTransforms__Q27shenmue2s2PCQ37shenmue2s213CharacterNode,"ax",@progbits
    .align 2

    .macro entry symbol
    .global \symbol
    .type \symbol,@function
\symbol:
    .endm

    .macro end_entry symbol
    .size \symbol,.-\symbol
    .endm

    .macro store_matrix limit
    mov.l \limit,r0
    fschg
    fmov xd14,@-r0
    fmov xd12,@-r0
    pref @r0
    fmov xd10,@-r0
    fmov xd8,@-r0
    pref @r0
    fmov xd6,@-r0
    fmov xd4,@-r0
    pref @r0
    fmov xd2,@-r0
    fmov xd0,@-r0
    pref @r0
    fschg
    .endm

    .macro load_matrix base
    mov.l \base,r0
    fschg
    pref @r0
    fmov @r0+,xd0
    fmov @r0+,xd2
    pref @r0
    fmov @r0+,xd4
    fmov @r0+,xd6
    pref @r0
    fmov @r0+,xd8
    fmov @r0+,xd10
    pref @r0
    fmov @r0+,xd12
    fmov @r0+,xd14
    fschg
    .endm

    .macro matrix_bounds limit,base
    .align 2
\limit:
    .long __Q27shenmue2s2.g_characterNodeSavedTransform + 64
\base:
    .long __Q27shenmue2s2.g_characterNodeSavedTransform
    .endm

    .macro build_transform routine
    fschg
    fldi0 fr0
    fldi0 fr1
    fldi1 fr2
    fldi0 fr3
    fldi0 fr4
    fldi1 fr5
    fmov dr2,xd0
    fmov dr0,xd2
    fmov dr4,xd4
    fmov dr0,xd6
    fmov dr0,xd8
    fmov dr2,xd10
    fmov dr0,xd12
    fmov dr4,xd14
    fschg
    sts.l pr,@-r15
    bsr \routine
    mov.l r5,@-r15
    mov.l @r15+,r5
    lds.l @r15+,pr
    .endm

    .macro finish_rotation
    mov.l @(8,r4),r6
    mov.l @(4,r4),r5
    mov.l .Lrotation\@,r0
    jmp @r0
    mov.l @(0,r4),r4
    .align 2
.Lrotation\@:
    .long _SetViewMatrixFromEuler__Q27shenmue9Matrix4x4lll
    .endm

    entry _ApplyRecursiveCharacterNodeTransforms__Q27shenmue2s2PCQ37shenmue2s213CharacterNode
.Lapply_node:
    mov.l @r4+,r0
    tst r0,r0
    bt .Ltranslate
    sts.l pr,@-r15
    mov.l r4,@-r15
    bsr .Lapply_node
    mov r0,r4
    mov.l @r15+,r4
    lds.l @r15+,pr
.Ltranslate:
    fmov @r4+,fr0
    fldi1 fr3
    fmov @r4+,fr1
    fmov @r4+,fr2
    ftrv xmtrx,fv0
    fschg
    fmov dr0,xd12
    fmov dr2,xd14
    fschg
    finish_rotation
    end_entry _ApplyRecursiveCharacterNodeTransforms__Q27shenmue2s2PCQ37shenmue2s213CharacterNode

    entry _ApplyRecursiveCharacterNodeRotations__Q27shenmue2s2PCQ37shenmue2s213CharacterNode
.Lapply_rotation:
    mov.l @r4+,r0
    tst r0,r0
    bt.s .Lrotate
    add #12,r4
    sts.l pr,@-r15
    mov.l r4,@-r15
    bsr .Lapply_rotation
    mov r0,r4
    mov.l @r15+,r4
    lds.l @r15+,pr
.Lrotate:
    finish_rotation
    end_entry _ApplyRecursiveCharacterNodeRotations__Q27shenmue2s2PCQ37shenmue2s213CharacterNode

    .macro return_position
    fmov fr2,@-r5
    fmov fr1,@-r5
    rts
    fmov fr0,@-r5
    .endm

    entry _GetNodeWorldPosition__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf
    mov.l @(0,r4),r0
    tst r0,r0
    bf.s .Lworld_position
    add #12,r5
    mov.l @(12,r4),r0
    mov.l r0,@-r5
    mov.l @(8,r4),r0
    mov.l r0,@-r5
    mov.l @(4,r4),r0
    rts
    mov.l r0,@-r5
.Lworld_position:
    store_matrix .Lposition_limit
    build_transform .Lapply_node
    fschg
    fmov xd12,dr0
    fmov xd14,dr2
    fschg
    load_matrix .Lposition_base
    return_position
    matrix_bounds .Lposition_limit,.Lposition_base
    end_entry _GetNodeWorldPosition__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf

    .macro enter_node_matrix base
    fmov fr12,@-r15
    fmov fr13,@-r15
    fmov fr14,@-r15
    fmov fr15,@-r15
    frchg
    load_matrix \base
    .endm

    .macro inverse_position output
    fmov @r5+,fr15
    fneg fr12
    fadd fr15,fr12
    fmov @r5+,fr15
    fneg fr13
    fadd fr15,fr13
    fmov @r5+,fr15
    fneg fr14
    fadd fr15,fr14
    fldi0 fr15
    .ifc \output,r4
    add #16,r4
    .endif
    fipr fv12,fv8
    fmov fr11,@-\output
    fipr fv12,fv4
    fmov fr7,@-\output
    fipr fv12,fv0
    fmov @r15+,fr15
    fmov fr3,@-\output
    fmov @r15+,fr14
    fmov @r15+,fr13
    rts
    fmov @r15+,fr12
    .endm

    entry _shenApplyTranslationToAll__Q27shenmue2s2PQ37shenmue2s213CharacterNodeRCQ27shenmuet8Vector3T1Zf
    mov.l @(0,r4),r0
    tst r0,r0
    bf .Lparent_space
    mov.l @(0,r5),r0
    mov.l r0,@(4,r4)
    mov.l @(4,r5),r0
    mov.l r0,@(8,r4)
    mov.l @(8,r5),r0
    rts
    mov.l r0,@(12,r4)
.Lparent_space:
    mov.l r4,@-r15
    mov r0,r4
    store_matrix .Lparent_limit
    build_transform .Lapply_node
    mov.l @r15+,r4
    enter_node_matrix .Lparent_base
    inverse_position r4
    matrix_bounds .Lparent_limit,.Lparent_base
    end_entry _shenApplyTranslationToAll__Q27shenmue2s2PQ37shenmue2s213CharacterNodeRCQ27shenmuet8Vector3T1Zf

    entry _TransformPointByCharacterNode__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf
    store_matrix .Lpoint_limit
    build_transform .Lapply_node
    fmov @r5+,fr0
    fmov @r5+,fr1
    fmov @r5+,fr2
    fldi1 fr3
    ftrv xmtrx,fv0
    load_matrix .Lpoint_base
    return_position
    matrix_bounds .Lpoint_limit,.Lpoint_base
    end_entry _TransformPointByCharacterNode__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf

    .macro invert_transform routine
    store_matrix .Linverse_limit\@
    build_transform \routine
    enter_node_matrix .Linverse_base\@
    inverse_position r5
    matrix_bounds .Linverse_limit\@,.Linverse_base\@
    .endm

    entry _InverseTransformPointByCharacterNode__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf
    invert_transform .Lapply_node
    end_entry _InverseTransformPointByCharacterNode__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf

    entry _InverseRotateVectorByCharacterNode__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf
    invert_transform .Lapply_rotation
    end_entry _InverseRotateVectorByCharacterNode__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zf

    entry _GetNodeWorldRotation__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zl
    mov.l @(0,r4),r0
    tst r0,r0
    bf .Lworld_rotation
    mov.l @(16,r4),r0
    mov.l r0,@(0,r5)
    mov.l @(20,r4),r0
    mov.l r0,@(4,r5)
    mov.l @(24,r4),r0
    rts
    mov.l r0,@(8,r5)
.Lworld_rotation:
    store_matrix .Lrotation_limit
    build_transform .Lapply_node
    enter_node_matrix .Lrotation_base
    frchg
    store_matrix .Lrotation_limit
    mov.l .Lextract_euler,r0
    mov.l .Lrotation_base,r4
    frchg
    fmov @r15+,fr15
    fmov @r15+,fr14
    fmov @r15+,fr13
    jmp @r0
    fmov @r15+,fr12
    matrix_bounds .Lrotation_limit,.Lrotation_base
.Lextract_euler:
    .long _ExtractMatrixEulerAnglesFixed__Q27shenmue2s2PCQ27shenmue9Matrix4x4PQ27shenmuet8Vector3T1Zl
    end_entry _GetNodeWorldRotation__Q27shenmue2s2PCQ37shenmue2s213CharacterNodePQ27shenmuet8Vector3T1Zl

    .section .text.name_tree,"ax",@progbits
    .align 2
    .equ TREE_HIGHER,0
    .equ TREE_LOWER,4
    .equ TREE_NAME,8

    entry _InsertNameTree__Q27shenmue2s2PPQ37shenmue2s212NameTreeNodePQ37shenmue2s212NameTreeNode
    xor r0,r0
    mov.l r0,@(TREE_HIGHER,r5)
    mov.l r0,@(TREE_LOWER,r5)
    bra .Linsert_link
    mov.l @(TREE_NAME,r5),r1
.Linsert_compare:
    mov.l @(TREE_NAME,r2),r0
    cmp/eq r0,r1
    bt.s .Linsert_duplicate
    cmp/gt r0,r1
    bt.s .Linsert_link
    mov r2,r4
    add #TREE_LOWER,r4
.Linsert_link:
    mov.l @r4,r2
    tst r2,r2
    bf .Linsert_compare
    mov.l r5,@r4
    rts
    mov #1,r0
.Linsert_duplicate:
    rts
    xor r0,r0
    end_entry _InsertNameTree__Q27shenmue2s2PPQ37shenmue2s212NameTreeNodePQ37shenmue2s212NameTreeNode

    entry _RemoveNameTree__Q27shenmue2s2PPQ37shenmue2s212NameTreeNodePQ37shenmue2s212NameTreeNode
    mov.l @(TREE_NAME,r5),r1
.Lremove_link:
    mov.l @r4,r2
    cmp/eq r2,r5
    bt.s .Lremove_node
    mov.l @(TREE_NAME,r2),r0
    cmp/eq r0,r1
    bt.s .Lremove_duplicate
    cmp/gt r0,r1
    bt.s .Lremove_link
    mov r2,r4
    bra .Lremove_link
    add #TREE_LOWER,r4
.Lremove_duplicate:
    rts
    xor r0,r0
.Lremove_node:
    mov.l @r5,r0
    tst r0,r0
    bf.s .Lremove_has_higher
    mov.l @(TREE_LOWER,r5),r1
    bra .Lremoved
    mov.l r1,@r4
.Lremove_has_higher:
    tst r1,r1
    bf .Lremove_both
    bra .Lremoved
    mov.l r0,@r4
.Lremove_both:
    mov r5,r0
    add #TREE_LOWER,r0
.Lpredecessor:
    mov.l @r0,r1
    mov.l @r1,r2
    tst r2,r2
    bt .Lreplace_node
    bra .Lpredecessor
    mov r1,r0
.Lreplace_node:
    mov.l @(TREE_LOWER,r1),r2
    mov.l r2,@r0
    mov.l @(TREE_LOWER,r5),r2
    mov.l r2,@(TREE_LOWER,r1)
    mov.l @r5,r2
    mov.l r2,@r1
    mov.l r1,@r4
.Lremoved:
    rts
    mov #1,r0
    end_entry _RemoveNameTree__Q27shenmue2s2PPQ37shenmue2s212NameTreeNodePQ37shenmue2s212NameTreeNode

    .align 2
    entry _FindNameTree__Q27shenmue2s2PQ37shenmue2s212NameTreeNodeUl
    mov r4,r0
.Lfind_node:
    tst r0,r0
    bt .Lfind_done
    mov.l @(TREE_NAME,r0),r1
    cmp/eq r1,r5
    bt .Lfind_done
    cmp/gt r1,r5
    bf .Lfind_lower
    bra .Lfind_node
    mov.l @r0,r0
.Lfind_lower:
    bra .Lfind_node
    mov.l @(TREE_LOWER,r0),r0
.Lfind_done:
    rts
    nop
    end_entry _FindNameTree__Q27shenmue2s2PQ37shenmue2s212NameTreeNodeUl
#endif
