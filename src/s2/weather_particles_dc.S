#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.weather_particles,"ax",@progbits
    .align 5

    .equ QACR0,0xff000038
    .equ SQ_BASE,0xe0000000
    .equ SQ_ADDRESS_MASK,0x03ffffff

    // r11 walks the groups; r14 points to the active pool's flags.
    // r1_bank and r2_bank hold the opaque and translucent store queue cursors.
    .macro draw_pool kind
    mov.l @r14,r1
    shll r1
    bf .LendPool\@
    mov.l @(16,r14),r13
    tst r13,r13
    bt .LendPool\@
    mov.l @(4,r14),r9
    tst r9,r9
    bt .LendPool\@
    mova .LprojectionScale,r0
    fmov @r0,fr12
    .ifc \kind,rain
    add #12,r0
    fmov @r0,fr13
    .endif
    mov r14,r0
    .ifc \kind,ripple
    add #48,r0
    fmov @r0,fr12
    .else
    add #68,r0
    .ifc \kind,rain
    fmov @r0+,fr8
    fmul fr8,fr12
    fmov @r0,fr9
    fmul fr9,fr13
    .else
    fmov @r0,fr8
    fmul fr8,fr12
    .endif
    .endif

    shll r1
    stc r2_bank,r12
    mov #1,r7
    mov #12,r3
    bt .Lselect\@
    stc r1_bank,r12
    mov #0,r7
    mov #16,r3
.Lselect\@:
    ldc r7,r3_bank
    mov.l .Lqacr\@,r7
    mov.l r3,@(0,r7)
    mov.l r3,@(4,r7)

    // Submit the four material words and the pool's packed colour.
    mov r14,r0
    .ifc \kind,ripple
    add #44,r0
    .else
    add #64,r0
    .endif
    mov.l @r0,r3
    add #-16,r0
    mov r0,r4
    add #20,r12
    mov.l r3,@-r12
    add #12,r4
    mov.l @r4,r7
    mov.l r7,@-r12
    .rept 3
    add #-4,r4
    mov.l @r4,r7
    mov.l r7,@-r12
    .endr
    pref @r12
    add #32,r12
    shll r1
    bf .Ldispatch\@
    mova .Lcallbacks,r0
    .ifc \kind,ripple
    mov #44,r8
    .else
    // The rain and snow paths pass the stride in r6, while the callback loop advances by r8.
    mov #32,r6
    .endif
    bra .Lrun\@
    mov r1,r2
    .align 2
.Lqacr\@:
    .long QACR0
.Ldispatch\@:
    mov #-28,r4
    shld r4,r1
    shll2 r1
    mova .Lrenderers,r0
    mov.l @(r0,r1),r0
    mov #0,r8
.Lrun\@:
    jsr @r0
    mov.l @(4,r9),r1
    stc r3_bank,r1
    cmp/pl r1
    bt .Ltranslucent\@
    bra .LendPool\@
    ldc r12,r1_bank
.Ltranslucent\@:
    ldc r12,r2_bank
.LendPool\@:
    .endm

    .global _WeatherParticle_Callback__Q27shenmue2s2Pv
    .type _WeatherParticle_Callback__Q27shenmue2s2Pv,@function
_WeatherParticle_Callback__Q27shenmue2s2Pv:
    mov.l r14,@-r15
    mov.l r13,@-r15
    mov.l r12,@-r15
    mov.l r11,@-r15
    mov.l r10,@-r15
    mov.l r9,@-r15
    mov.l r8,@-r15
    fmov fr15,@-r15
    fmov fr14,@-r15
    mova .Lviewport,r0
    fmov fr13,@-r15
    mov r4,r11
    fmov fr12,@-r15
    sts.l pr,@-r15

    // Build the screen transform from the viewport, then cache projected sizes.
    fmov @r0+,fr0
    fmov @r0+,fr1
    fmov @r0+,fr2
    mova .LscreenZ,r0
    fmul fr2,fr1
    fmov fr1,@-r0
    fmul fr2,fr0
    fneg fr1
    fmov fr0,@-r0
    mova .LscreenY,r0
    fmov fr1,@r0
    add #-20,r0
    fmov fr0,@r0
    mov.l .Lpush,r1
    jsr @r1
    mov r0,r4
    mov.l .LprePass,r1
    mov.l .LprojectionStack,r4
    jsr @r1
    mov.l @r4,r4
    mova .Lprojection,r0
    mov.l .Lcopy,r1
    mov #0,r5
    jsr @r1
    mov r0,r4
    fschg
    mova .LscaleEnd,r0
    fmov xd4,@-r0
    mov.l .Lprevious,r1
    fmov xd0,@-r0
    fschg
    jsr @r1
    nop

    mova .Lbuffer,r0
    mov.l @r0+,r7
    mov.l @r7,r3
    mov.l r3,@-r15
    mov.l @r3,r6
    mov.l @r0+,r2
    mov.l r2,@-r15
    and r2,r6
    mov.l @r0+,r5
    or r5,r6
    ldc r6,r1_bank
    mov.l @(8,r3),r6
    and r2,r6
    or r5,r6
    ldc r6,r2_bank
    mov r11,r14
.Lgroup:
    add #8,r14
    draw_pool rain
    add #124,r14
    draw_pool snow
    add #-27,r14
    add #127,r14
    draw_pool ripple
    mov.l @r11,r11
    mov #0,r0
    cmp/eq r11,r0
    bt .Lfinish
    bra .Lgroup
    mov r11,r14

.Lfinish:
    mov.l .Lpop,r1
    jsr @r1
    mov #1,r4
    stc r1_bank,r12
    mov.l @r15+,r2
    neg r2,r4
    and r2,r12
    mov.l @r15+,r3
    mov.l @r3,r1
    and r4,r1
    or r1,r12
    stc r2_bank,r12
    mov.l @(8,r3),r1
    and r2,r12
    and r4,r1
    or r1,r12
    mov.l r12,@(8,r3)
    mov.l .LrestoreQacr,r7
    mov #12,r3
    mov.l r3,@(0,r7)
    mov.l r3,@(4,r7)
    lds.l @r15+,pr
    fmov @r15+,fr12
    fmov @r15+,fr13
    fmov @r15+,fr14
    fmov @r15+,fr15
    mov.l @r15+,r8
    mov.l @r15+,r9
    mov.l @r15+,r10
    mov.l @r15+,r11
    mov.l @r15+,r12
    mov.l @r15+,r13
    rts
    mov.l @r15+,r14
.LrestoreQacr:
    .long QACR0

    .align 5
.Lbuffer:
    .long _kmiCurrentVertexBuff
    .long SQ_ADDRESS_MASK,SQ_BASE
.LprojectionStack:
    .long _shenmue_dc_matrix_stack+44
.Lpush:
    .long _Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4
.Lpop:
    .long _PopCurrentMatrix__Q27shenmue2s2l
.LprePass:
    .long _MultiplyWithPrePassMatrix__Q27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
.Lprevious:
    .long _MultiplyPreviousMatrix__Q27shenmue12matrix_stackv
.Lcopy:
    .long _CopyMatrix__Q27shenmue12matrix_stackPQ27shenmue9Matrix4x4PCQ27shenmue9Matrix4x4
    .long _DiscardMatrices__Q27shenmue12matrix_stackl

    .align 5
.Lviewport:
    .float 640.0,480.0,0.5
    .align 5
.Lscreen:
    .float 0.0,0.0,0.0,0.0
    .float 0.0
.LscreenY:
    .float 0.0,0.0,0.0
    .float 0.0,0.0,-0.5,0.0
    .float 0.0,0.0
.LscreenZ:
    .float 0.5,1.0
.LprojectionScale:
    .float 0.0,0.0,0.0,0.0
.LscaleEnd:
    .align 5
.Lrenderers:
    .long .Lunused,.Lrain,.Lunused,.Lripple
    .long .Lunused,.Lunused,.Lsnow,.Lsnow
    .long .Lunused,.LrainDraw,.Lunused,.LrippleDraw
    .long .Lunused,.Lunused,.LsnowDraw,.LsnowDraw
.Lprojection:
    .rept 4
    .float 0.0,0.0,0.0,0.0
    .endr
    .float 0.0
    .size _WeatherParticle_Callback__Q27shenmue2s2Pv,.-_WeatherParticle_Callback__Q27shenmue2s2Pv

    // Save the matrix bank backwards so a postincrement load can restore it.
    .macro save_projection
    fschg
    fmov xd0,@-r10
    fmov xd2,@-r10
    fmov xd4,@-r10
    fmov xd6,@-r10
    fmov xd8,@-r10
    fmov xd10,@-r10
    fmov xd12,@-r10
    fmov xd14,@-r10
    fschg
    .endm

    .macro restore_projection
    fschg
    fmov @r10+,xd14
    fmov @r10+,xd12
    fmov @r10+,xd10
    fmov @r10+,xd8
    fmov @r10+,xd6
    fmov @r10+,xd4
    fmov @r10+,xd2
    fmov @r10+,xd0
    fschg
    .endm

    .align 5
.Lcallbacks:
    sts.l pr,@-r15
    mov.l .LcallbackEndPtr,r10
    shll r2
    bt .LcallbacksDone
    save_projection
.LcallbackNext:
    mov r11,r5
    jsr @r1
    mov r9,r4
    add r8,r9
    pref @r9
    mov.l .LcallbackPtr,r10
    restore_projection
    dt r13
    bt.s .LcallbacksDone
    mov.l @(4,r9),r1
    bra .LcallbackNext
    nop
    .align 2
.LcallbackEndPtr:
    .long .LcallbackEnd
.LcallbackPtr:
    .long .LcallbackMatrix
.LcallbacksDone:
    lds.l @r15+,pr
    rts
    nop
    .align 5
.LcallbackMatrix:
    .rept 4
    .float 0.0,0.0,0.0,0.0
    .endr
.LcallbackEnd:
.Lunused:
    rts
    nop

    // Sprite records use two store queue lines each.
    .align 5
.LsnowDraw:
    mov #1,r8
.Lsnow:
    sts.l pr,@-r15
    mov.l .LsnowNear,r7
    fmov @r7,fr13
.LsnowNext:
    tst r8,r8
    bf.s .LsnowCheck
    mov r11,r5
    jsr @r1
    mov r9,r4
.LsnowCheck:
    mov.l @r9,r0
    shll r0
    bt .LsnowActive
    dt r13
    bra .LsnowPrefetch
    add #32,r9
    .align 2
.LsnowActive:
    add #8,r9
    fmov @r9+,fr4
    fmov @r9+,fr5
    fmov @r9+,fr6
    fldi1 fr7
    ftrv xmtrx,fv4
    fldi1 fr14
    fcmp/gt fr13,fr7
    bf.s .LsnowAdvance
    add #-12,r9
    fdiv fr7,fr14
    fmov fr12,fr8
    mov #-1,r7
    mov.l r7,@r12
    fmul fr14,fr4
    mova .LsnowWidth,r0
    fmov @r0,fr6
    fcmp/gt fr6,fr4
    bt .LsnowAdvance
    fmul fr14,fr5
    mova .LsnowHeight,r0
    fmov @r0,fr6
    fcmp/gt fr6,fr5
    bt .LsnowAdvance
    fldi0 fr6
    fcmp/gt fr6,fr4
    bf .LsnowAdvance
    fcmp/gt fr6,fr5
    bf .LsnowAdvance
    fmov fr14,fr7
    add #4,r12
    fmul fr7,fr8
    fmov fr4,@r12
    add #4,r12
    fmov fr5,@r12
    add #4,r12
    fmov fr7,@r12
    add #4,r12
    fsub fr8,fr5
    fmov fr4,@r12
    add #4,r12
    fmov fr5,@r12
    add #4,r12
    fmov fr7,@r12
    mova .LsnowUV,r0
    add #4,r12
    fadd fr8,fr4
    fmov fr4,@r12
    add #-28,r12
    pref @r12
    add #32,r12
    fmov fr5,@r12
    add #4,r12
    fmov fr7,@r12
    add #4,r12
    fadd fr8,fr5
    fmov fr4,@r12
    add #4,r12
    fmov fr5,@r12
    add #8,r12
    mov.l @r0+,r7
    mov.l r7,@r12
    add #4,r12
    mov.l @r0+,r7
    mov.l r7,@r12
    add #4,r12
    mov.l @r0,r7
    mov.l r7,@r12
    add #-28,r12
    pref @r12
    add #32,r12
.LsnowAdvance:
    dt r13
    add #24,r9
.LsnowPrefetch:
    pref @r9
    bf.s .LsnowNext
    mov.l @(4,r9),r1
    lds.l @r15+,pr
    rts
    nop
    .align 2
.LsnowNear:
    .long __Q27shenmue2s2.weatherParticleUnusedParameter
.LsnowWidth:
    .float 640.0
.LsnowHeight:
    .float 480.0
    .align 5
.LsnowUV:
    .long 0x00003f80,0,0x3f800000

    // Rain and ripples rotate a local quad about its transformed centre.
    // Rain takes the angles from the group. Ripples carry their own.
    .macro orient_quad near
    fschg
    fmov dr4,xd12
    fmov dr6,xd14
    fschg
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
    lds.l @r2+,fpul
    fschg
    fmov dr0,xd4
    fmov dr2,xd6
    fmov dr4,xd8
    fmov dr6,xd10
    fschg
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
    lds.l @r2+,fpul
    fschg
    fmov dr0,xd0
    fmov dr2,xd2
    fmov dr4,xd8
    fmov dr6,xd10
    fschg
    fsca fpul,dr4
    fldi0 fr2
    fldi0 fr3
    fldi0 fr7
    fmov fr5,fr0
    fmov fr4,fr1
    fneg fr4
    fmov fr0,fr6
    ftrv xmtrx,fv0
    fldi0 fr6
    ftrv xmtrx,fv4
    mov.l \near,r6
    fschg
    fmov dr0,xd0
    fmov dr2,xd2
    fmov dr4,xd4
    fmov dr6,xd6
    fschg
    .endm

    .macro project_corner textured,offset,u,v
    fmov fr0,fr4
    fmov fr1,fr5
    fmov fr2,fr6
    fldi1 fr7
    ftrv xmtrx,fv4
    .if \textured
    add #(\offset+4),r12
    mov.l r7,@-r12
    fmov \v,@-r12
    fmov \u,@-r12
    .else
    add #\offset,r12
    mov.l r7,@r12
    .endif
    fldi1 fr15
    fmov @r6,fr6
    .if \textured == 0
    add #-8,r12
    .endif
    fcmp/gt fr6,fr7
    .endm

    .macro write_corner
    fmov fr15,@-r12
    fmul fr15,fr5
    fmov fr5,@-r12
    fmul fr15,fr4
    fmov fr4,@-r12
    mov.l r12,@-r12
    .endm

    // Close the outstanding strip before rewinding the store queue cursor.
    .macro reject_corner rewind,done
    mov #-1,r6
    mov.l r6,@r10
    pref @r10
    add #-\rewind,r12
    bra \done
    nop
    .endm

    .macro draw_quad begin,draw,step,height,textured
    .align 5
\draw:
    mov #1,r8
\begin:
    sts.l pr,@-r15
    .if \textured == 0
    fmov fr8,fr12
    fmov fr9,fr13
    .endif
    mov.l .LendPtr\@,r10
    save_projection
.LquadNext\@:
    tst r8,r8
    .if \textured
    bf .Lcheck\@
    .else
    bf.s .Lcheck\@
    .endif
    mov r11,r5
    jsr @r1
    mov r9,r4
.Lcheck\@:
    mov.l @r9,r0
    shll r0
    bt .Lactive\@
    add #\step,r9
    bra .Lrestore\@
    pref @r9
.LendPtr\@:
    .long .LendMatrix\@
    nop
.Lactive\@:
    .if \textured
    fldi1 fr8
    fldi0 fr9
    .endif
    add #8,r9
    mov r9,r2
    fmov @r2+,fr4
    fmov @r2+,fr5
    fmov @r2+,fr6
    fldi1 fr7
    .if \textured
    ftrv xmtrx,fv4
    // The ripple angles immediately follow position.z.
    add #0,r2
    lds.l @r2+,fpul
    mov r9,r4
    add #28,r4
    pref @r4
    .else
    mov r14,r2
    add #76,r2
    ftrv xmtrx,fv4
    lds.l @r2+,fpul
    .endif
    orient_quad .Lnear\@

    .if \textured
    fmov fr12,@-r15
    fmov @r4,fr15
    fmul fr15,fr12
    add #-4,r4
    mov.l @r4,r7
    mov.l @r7,r7
    fldi0 fr0
    fldi0 fr1
    fldi0 fr2
    fsub fr12,fr0
    fadd fr12,fr1
    .else
    mov r14,r7
    fldi0 fr0
    add #64,r7
    mov.l @r7,r7
    fsub fr12,fr0
    fldi0 fr2
    fmov fr13,fr1
    .endif

    project_corner \textured,24,fr8,fr8
    bt.s .Lfirst\@
    add #(\step-8),r9
    add #-16,r12
    pref @r9
    bra .Ldone\@
    nop
.Lfirst\@:
    fdiv fr7,fr15
    pref @r9
    fsub \height,fr1
    fsub \height,fr1
    write_corner
    mov r12,r10

    project_corner \textured,56,fr8,fr9
    bt .Lsecond\@
    reject_corner 48,.Ldone\@
.Lsecond\@:
    pref @r10
    fdiv fr7,fr15
    fadd fr12,fr0
    fadd fr12,fr0
    fadd \height,fr1
    fadd \height,fr1
    write_corner
    mov r12,r10

    project_corner \textured,56,fr9,fr8
    bt .Lthird\@
    reject_corner 80,.Ldone\@
.Lthird\@:
    pref @r10
    fdiv fr7,fr15
    fsub \height,fr1
    fsub \height,fr1
    fldi1 fr3
    ftrv xmtrx,fv0
    fldi1 fr14
    fmov @r6,fr2
    fcmp/gt fr2,fr3
    bt .Lfourth\@
    mov r12,r10
    add #-16,r10
    reject_corner 80,.Ldone\@
.Lfourth\@:
    fdiv fr3,fr14
    write_corner
    pref @r12
    mov #-1,r6
    .if \textured
    add #60,r12
    mov.l r7,@-r12
    fmov fr9,@-r12
    fmov fr9,@-r12
    .else
    add #56,r12
    mov.l r7,@r12
    add #-8,r12
    .endif
    fmov fr14,@-r12
    fmul fr14,fr1
    fmov fr1,@-r12
    fmul fr14,fr0
    fmov fr0,@-r12
    mov.l r6,@-r12
    pref @r12
    add #32,r12
.Ldone\@:
    .if \textured
    fmov @r15+,fr12
    .endif
.Lrestore\@:
    mov.l .LmatrixPtr\@,r10
    restore_projection
    dt r13
    bt.s .Lreturn\@
    mov.l @(4,r9),r1
    bra .LquadNext\@
    nop
    .align 2
.LmatrixPtr\@:
    .long .Lmatrix\@
.Lreturn\@:
    lds.l @r15+,pr
    rts
    nop
    .align 5
.Lnear\@:
    .long __Q27shenmue2s2.weatherParticleUnusedParameter
    .align 5
.Lmatrix\@:
    .rept 4
    .float 0.0,0.0,0.0,0.0
    .endr
.LendMatrix\@:
    .endm

    draw_quad .Lrain,.LrainDraw,32,fr13,0
    draw_quad .Lripple,.LrippleDraw,44,fr12,1

#endif
