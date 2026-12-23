#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.field_visibility,"ax",@progbits
    .align 5

    .macro visibility_function name
    .align 2
    .global _\name
    .type _\name,@function
_\name:
    .endm

    .macro end_visibility_function name
    .size _\name,.-_\name
    .endm

    visibility_function shenSetDepthScale__Q27shenmue2s2fffff
    mova .LdepthScale,r0
    add #16,r0
    fmov fr8,@-r0
    fmov fr7,@-r0
    fmov fr5,@-r0
    fmov fr4,@-r0
    mova .LsavedScale,r0
    add #12,r0
    fmov fr8,@-r0
    fmov fr7,@-r0
    fmov fr6,@-r0
    rts
    nop
    end_visibility_function shenSetDepthScale__Q27shenmue2s2fffff

    .macro transform_centre
    fmov @r4+,fr4
    fmov @r4+,fr5
    fldi1 fr7
    fmov @r4+,fr6
    ftrv xmtrx,fv4
    fldi0 fr8
    .endm

// The lower edge is open and the upper edge is closed.
    .macro test_axis component,extent,radius,limit,reject
    fmov @r0+,\limit
    fmul \extent,\limit
    fadd \radius,\limit
    fcmp/gt \limit,\component
    bt \reject
    fneg \limit
    fcmp/gt \limit,\component
    bf \reject
    .endm

    visibility_function PublishFieldDepthSphere__Q27shenmue2s2RCQ27shenmue7Vector4Ul
    sts.l pr,@-r15
    transform_centre
    fcmp/gt fr6,fr8
    bf .LpublishDone
    fmov @r4+,fr7
    fneg fr6
    fmov fr7,fr9
    fadd fr6,fr9
    fcmp/gt fr9,fr8
    bt .LpublishDone
    mova .LdepthScale,r0
    fmov fr6,fr8
    fsub fr7,fr8
    fmov @r0+,fr10
    fcmp/gt fr10,fr8
    bt .LpublishDone
    add #4,r0
    test_axis fr4,fr9,fr7,fr10,.LpublishDone
    test_axis fr5,fr9,fr7,fr10,.LpublishDone
    fmov fr6,fr5
    mov r5,r4
    mov.l .LpublishSpan,r0
    jsr @r0
    fmov fr7,fr6
.LpublishDone:
    lds.l @r15+,pr
    rts
    nop
.LpublishSpan:
    .long _PublishFieldDepthSphereSpan__Q27shenmue2s2fffUl
    end_visibility_function PublishFieldDepthSphere__Q27shenmue2s2RCQ27shenmue7Vector4Ul

// Store the transformed coordinates even when the point is outside.
    .type classify_field_depth_point,@function
classify_field_depth_point:
    transform_centre
    fneg fr6
    mov #0,r6
    add #12,r5
    fmov fr6,@-r5
    fmov fr5,@-r5
    fmov fr4,@-r5
    fcmp/gt fr6,fr8
    bt .Lbehind
    mova .LdepthScale,r0
    fmov @r0+,fr9
    fcmp/gt fr9,fr6
    bt .Lbeyond
    add #4,r0
    fmov @r0+,fr10
    fmul fr6,fr10
    fcmp/gt fr10,fr4
    bt .Lright
    fneg fr10
    fcmp/gt fr10,fr4
    bt .Lclassified
    add #1,r6
.Lright:
    add #1,r6
.Lbeyond:
    add #1,r6
.Lbehind:
    add #1,r6
.Lclassified:
    rts
    mov r6,r0
    .size classify_field_depth_point,.-classify_field_depth_point

    .macro transform_sphere extent
    fmov @r4+,fr8
    fmov @r4+,fr9
    fmov @r4+,fr10
    fldi1 fr11
    ftrv xmtrx,fv8
    fneg fr10
    fmov fr4,\extent
    mov #0,r5
    .endm

    .macro check_front extent
    fadd fr10,\extent
    fldi0 fr6
    fcmp/gt \extent,fr6
    bt 1f
    .endm

    .macro check_bounds extent,vertical=1
    test_axis fr8,\extent,fr4,fr6,1f
    .if \vertical
    test_axis fr9,\extent,fr4,fr6,1f
    .endif
    mov #1,r5
1:
    rts
    mov r5,r0
    .endm

    visibility_function camCtrlIsInsideDepthScaledRect__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    transform_sphere fr5
    check_front fr5
    mova .LsavedScale+4,r0
    check_bounds fr5
    end_visibility_function camCtrlIsInsideDepthScaledRect__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    visibility_function camCtrlIsInsideHorizontalDepthRect__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    transform_sphere fr5
    check_front fr5
    mova .LsavedScale+4,r0
    check_bounds fr5,0
    end_visibility_function camCtrlIsInsideHorizontalDepthRect__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
#endif

    visibility_function ScreenVisCheck__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zfff
    transform_sphere fr3
    check_front fr3
    fmov fr10,fr7
    fsub fr4,fr7
    fcmp/gt fr5,fr7
    bt 1f
    mova .LdepthScale,r0
    add #8,r0
    check_bounds fr3
    end_visibility_function ScreenVisCheck__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zfff

    visibility_function camCtrlIsSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    transform_sphere fr5
    check_front fr5
    mova .LdepthScale,r0
    fmov fr10,fr7
    fsub fr4,fr7
    fmov @r0+,fr6
    fcmp/gt fr6,fr7
    bt 1f
    add #4,r0
    check_bounds fr5
    end_visibility_function camCtrlIsSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff

    visibility_function camCtrlIsNearSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    transform_sphere fr5
    check_front fr5
    mova .LdepthScale,r0
    fmov fr10,fr7
    add #4,r0
    fmov @r0+,fr6
    fsub fr4,fr7
    fcmp/gt fr6,fr7
    bt 1f
    check_bounds fr5
    end_visibility_function camCtrlIsNearSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff

    visibility_function camCtrlIsScreenSpaceVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    transform_sphere fr5
    check_front fr5
    mova .LdepthScale,r0
    add #8,r0
    check_bounds fr5
    end_visibility_function camCtrlIsScreenSpaceVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff

    visibility_function camCtrlIsFarSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    transform_sphere fr5
    mova .LdepthScale,r0
    fmov fr10,fr7
    fsub fr4,fr7
    fmov @r0+,fr6
    fcmp/gt fr6,fr7
    bt 1f
    fadd fr10,fr5
    fmov @r0+,fr6
    fcmp/gt fr5,fr6
    bt 1f
    check_bounds fr5
    end_visibility_function camCtrlIsFarSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff

    .align 5
    .global __Q27shenmue2s2.fieldDepthScale
    .type __Q27shenmue2s2.fieldDepthScale,@object
__Q27shenmue2s2.fieldDepthScale:
.LdepthScale:
    .float 0.0,0.0,0.0,0.0
    .size __Q27shenmue2s2.fieldDepthScale,.-__Q27shenmue2s2.fieldDepthScale

    .align 5
.LsavedScale:
    .global __Q27shenmue2s2.fieldDepthSavedScale
    .type __Q27shenmue2s2.fieldDepthSavedScale,@object
__Q27shenmue2s2.fieldDepthSavedScale:
    .float 0.0,0.0,0.0
    .size __Q27shenmue2s2.fieldDepthSavedScale,.-__Q27shenmue2s2.fieldDepthSavedScale

    .macro cache_matrix name, matrix
    .global _\name
    .type _\name,@function
_\name:
    mova .Lend\@,r0
    fschg
    fmov xd14,@-r0
    fmov xd12,@-r0
    fmov xd10,@-r0
    fmov xd8,@-r0
    fmov xd6,@-r0
    fmov xd4,@-r0
    fmov xd2,@-r0
    fmov xd0,@-r0
    rts
    fschg
    .size _\name,.-_\name

    .align 5
    .global __Q27shenmue2s2.\matrix
    .type __Q27shenmue2s2.\matrix,@object
__Q27shenmue2s2.\matrix:
.L\matrix:
    .rept 4
    .float 0.0,0.0,0.0,0.0
    .endr
.Lend\@:
    .size __Q27shenmue2s2.\matrix,.-__Q27shenmue2s2.\matrix
    .endm

    // Multiply the two affected columns of XMTRX by the axis rotation.
    .macro rotate_z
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
    fmov dr0,xd0
    fmov dr2,xd2
    fmov dr4,xd4
    fmov dr6,xd6
    fschg
    .endm

    .macro rotate_y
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
    fmov dr0,xd0
    fmov dr2,xd2
    fmov dr4,xd8
    fmov dr6,xd10
    fschg
    .endm

    .macro rotate_x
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
    fmov dr0,xd4
    fmov dr2,xd6
    fmov dr4,xd8
    fmov dr6,xd10
    fschg
    .endm

    // r9 walks the routing array, r10 is the clip record and r11 the MT7 node.
    .macro draw_records name, matrix, alpha=0, depth=0, screen=0
    .global _\name
    .type _\name,@function
_\name:
    mov.l r8,@-r15
    mov.l r9,@-r15
    mov.l r10,@-r15
    .if \alpha
    fmov fr4,fr12
    .endif
    mov.l r11,@-r15
    mov.l r12,@-r15
    mov r4,r9
    mov.l r13,@-r15
    mov.l r14,@-r15
    mov r5,r12
    sts.l pr,@-r15
    fschg
.Lnext\@:
    mov.l @r9+,r10
    mova .L\matrix,r0
    mov.l @(20,r10),r11
    fmov @r0+,xd0
    mov r11,r14
    mov.l @(40,r11),r8
    fmov @r0+,xd2
    tst r8,r8
    fmov @r0+,xd4
    fmov @r0+,xd6
    fmov @r0+,xd8
    fmov @r0+,xd10
    fmov @r0+,xd12
    fmov @r0+,xd14
    bt.s .Lskip\@
    fschg

    // Translate the cached matrix, then apply the node's Z, Y, X rotations.
    mov r11,r13
    add #4,r13
    fmov @r13+,fr4
    fmov @r13+,fr5
    fmov @r13,fr6
    fldi1 fr7
    ftrv xmtrx,fv4
    fschg
    fmov dr4,xd12
    fmov dr6,xd14
    fschg
    mov.l @(24,r11),r4
    tst r4,r4
    bt .Ly\@
    .if \screen && (\alpha == 0)
    rotate_z
    .else
    mov.l .LrotateZ\@,r0
    jsr @r0
    nop
    .endif
.Ly\@:
    mov.l @(20,r11),r4
    tst r4,r4
    bt .Lx\@
    .if \alpha
    mov.l .LrotateY\@,r0
    jsr @r0
    nop
    .else
    rotate_y
    .endif
.Lx\@:
    mov.l @(16,r11),r4
    tst r4,r4
    bt .LcheckScale\@
    .if \screen && (\alpha == 0)
    rotate_x
    .else
    mov.l .LrotateX\@,r0
    jsr @r0
    nop
    .endif
.LcheckScale\@:
    add #28,r11
    fldi1 fr7
    fmov @r11+,fr4
    fmov @r11+,fr5
    fcmp/eq fr7,fr4
    bf.s .LapplyScale\@
    fmov @r11,fr6
    fcmp/eq fr7,fr5
    bf .LapplyScale\@
    fcmp/eq fr7,fr6
    bt .Lclip\@
.LapplyScale\@:
    mov.l .Lscale\@,r0
    jsr @r0
    nop

.Lclip\@:
    .if \screen
    mov r10,r4
    add #12,r10
    bsr _camCtrlIsScreenSpaceVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    .else
    mov r10,r13
    add #24,r13
    mov.l .Ltests\@,r11
    mov.l @r13,r0
    mov r10,r4
    add #12,r10
    mov.l @(r0,r11),r0
    jsr @r0
    .endif
    fmov @r10,fr4
    tst r0,r0
    bt .Lskip\@
    .if \depth
    mov.l @r13,r13
    mov #4,r5
    cmp/eq r5,r13
    bt .Ldraw\@
    mov r14,r5
    add #-12,r10
    mov r10,r4
    add #12,r10
    mov.l .Ldepth\@,r0
    jsr @r0
    fmov @r10,fr4
    tst r0,r0
    bt .Lskip\@
    .endif
.Ldraw\@:
    .if \depth || \screen
    add #16,r10
    mov.l .LmodelScale\@,r0
    jsr @r0
    fmov @r10,fr4
    .else
    add #4,r13
    mov.l .LmodelScale\@,r0
    jsr @r0
    fmov @r13,fr4
    .endif
    .if \alpha
    fmov fr12,fr4
    .endif
    mov.l .LmeshDraw\@,r1
    mov.l @r1,r1
    jsr @r1
    mov r8,r4
.Lskip\@:
    dt r12
    bf.s .Lnext\@
    fschg

    // Leave the cached matrix active for the caller.
    mova .L\matrix,r0
    fmov @r0+,xd0
    fmov @r0+,xd2
    fmov @r0+,xd4
    fmov @r0+,xd6
    fmov @r0+,xd8
    fmov @r0+,xd10
    fmov @r0+,xd12
    fmov @r0+,xd14
    fschg
    lds.l @r15+,pr
    mov.l @r15+,r14
    mov.l @r15+,r13
    mov.l @r15+,r12
    mov.l @r15+,r11
    mov.l @r15+,r10
    mov.l @r15+,r9
    rts
    mov.l @r15+,r8

    .align 2
    .if (\screen == 0) || \alpha
.LrotateZ\@: .long _RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l
    .if \alpha
.LrotateY\@: .long _RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l
    .endif
.LrotateX\@: .long _RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l
    .endif
.Lscale\@: .long _Scale__Q27shenmue9Matrix4x4fff
    .if \screen == 0
.Ltests\@: .long .LvisibilityTests
    .endif
    .if \depth
.Ldepth\@: .long _camCtrlIsModelDepthVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1ZfRCQ37shenmue2s27MT7Nodef
    .endif
.LmodelScale\@: .long _SetModelScale__Q37shenmue2dc3sdkf
    .if \alpha
.LmeshDraw\@: .long __Q27shenmue2s2.g_mapMeshAlphaDraw
    .else
.LmeshDraw\@: .long __Q27shenmue2s2.g_mapMeshDraw
    .endif
    .size _\name,.-_\name
    .endm

    draw_records DrawMapCommandRecords__Q27shenmue2s2PCPQ37shenmue2s218MapModelClipRecordl, mapCommandMatrix
    draw_records DrawMapDepthCommandRecords__Q27shenmue2s2PCPQ37shenmue2s218MapModelClipRecordl, mapCommandMatrix, depth=1
    draw_records DrawMapScreenCommandRecords__Q27shenmue2s2PCPQ37shenmue2s218MapModelClipRecordl, mapCommandMatrix, screen=1
    cache_matrix CacheMapCommandMatrix__Q27shenmue2s2v, mapCommandMatrix

    draw_records DrawMapAlphaCommandRecords__Q27shenmue2s2PCPQ37shenmue2s218MapModelClipRecordlf, mapAlphaCommandMatrix, alpha=1, depth=1
    draw_records DrawMapScreenAlphaCommandRecords__Q27shenmue2s2PCPQ37shenmue2s218MapModelClipRecordlf, mapAlphaCommandMatrix, alpha=1, screen=1

    // The command type is a byte offset into this dispatch table.
.LvisibilityTests:
    .long _camCtrlIsSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    .long _camCtrlIsSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    .long _camCtrlIsNearSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    .long _camCtrlIsFarSphereVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff
    .long _camCtrlIsScreenSpaceVisible__Q27shenmue2s2RCQ27shenmuet8Vector3T1Zff

    cache_matrix CacheAlphaMapCommandMatrix__Q27shenmue2s2v, mapAlphaCommandMatrix

#endif
