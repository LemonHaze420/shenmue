    .text
    .align 2

    .global _CubicHermiteEvaluate__Q27shenmue2s2PfflPCfN24
    .type _CubicHermiteEvaluate__Q27shenmue2s2PfflPCfN24,@function
_CubicHermiteEvaluate__Q27shenmue2s2PfflPCfN24:
    fmov @r6,fr1
    fcmp/gt fr4,fr1
    bt .Lfirst
    mov #2,r0
    cmp/gt r5,r0
    bf .Lfind
.Lfirst:
    mov.l @r7,r1
    mov #-1,r0
    rts
    mov.l r1,@r4

.Lfind:
    mov r6,r0
    mov r6,r1
    shll2 r5
    bra .Lnext
    add r5,r1
.Lcompare:
    fcmp/gt fr4,fr1
    bt/s .Linterpolate
.Lnext:
    add #4,r0
    fmov fr1,fr0
    cmp/gt r0,r1
    bt/s .Lcompare
    fmov @r0,fr1
    add r5,r7
    add #-4,r7
    mov.l @r7,r1
    xor r0,r0
    rts
    mov.l r1,@r4

.Linterpolate:
    fmov fr1,fr2
    fsub fr4,fr2
    fmov fr4,fr5
    fsub fr0,fr5
    fmov fr2,fr3
    fmul fr2,fr3
    fmov fr3,fr4
    fmul fr2,fr4
    fmov fr5,fr6
    fmul fr5,fr6
    fmov fr5,fr7
    fmul fr6,fr7
    fmul fr5,fr3
    fmul fr2,fr6
    fsub fr0,fr1
    fmov fr1,fr0
    fmul fr1,fr1
    fmul fr0,fr1
    sub r6,r0
    add #-4,r0
    add r0,r7
    add #-4,r7
    fmov @r7+,fr2
    fmul fr2,fr4
    fmov @r7,fr5
    fmul fr5,fr7
    add r0,r0
    fadd fr7,fr4
    mov.l @r15,r1
    add r0,r1
    fmov @r1+,fr0
    fmul fr0,fr3
    fmov @r1,fr2
    fadd fr3,fr4
    fmul fr2,fr6
    fadd fr6,fr4
    fdiv fr1,fr4
    shlr r0
    fmov fr4,@r4
    rts
    shlr2 r0
    .align 2
    .size _CubicHermiteEvaluate__Q27shenmue2s2PfflPCfN24, .-_CubicHermiteEvaluate__Q27shenmue2s2PfflPCfN24

    .global _AllocSPLI__Q27shenmue2dcPflPCfN23
    .type _AllocSPLI__Q27shenmue2dcPflPCfN23,@function
_AllocSPLI__Q27shenmue2dcPflPCfN23:
    mov.l @r15,r0
    mov.l r8,@-r15
    sts.l pr,@-r15
    mov.l r9,@-r15
    mov.l r10,@-r15
    mov.l r11,@-r15
    mov.l r12,@-r15
    mov.l r13,@-r15
    mov.l r14,@-r15
    mov.l r0,@-r15
    mov.l r4,@-r15
    mov.l r5,@-r15
    mov.l r6,@-r15
    mov.l r7,@-r15
    bsr TruncateSplineAtRepeatedTime
    mov r15,r14
    mov.l @(8,r14),r0
    mov.w .Lkey_limit,r1
    cmp/ge r1,r0
    bf/s .Lallocate
    mov #2,r1
    trapa #49
.Lallocate:
    cmp/gt r0,r1
    bt .Lfinish
    mov.l @(8,r14),r0
    shll2 r0
    mov r0,r1
    shll2 r1
    shll r1
    sub r0,r1
    sub r1,r15
    mov r15,r13
    mov r13,r12
    add r0,r12
    mov r12,r11
    add r0,r11
    mov r11,r10
    add r0,r10
    mov r10,r9
    add r0,r9
    mov r9,r8
    add r0,r8
    mov r8,r7
    bsr PrepareSplineSpans
    add r0,r7
    mov.l @(16,r14),r1
    mov.l @(8,r14),r0
    add #-1,r0
    tst r1,r1
    bf/s .Ltangents
    shll2 r0
    mov.l r1,@r7
    bra .Lderivatives
    mov.l r1,@(r0,r7)
.Ltangents:
    mov.l @r1,r2
    mov.l r2,@r7
    mov.l @(r0,r1),r2
    mov.l r2,@(r0,r7)
.Lderivatives:
    mov.l @(8,r14),r0
    mov #3,r1
    cmp/ge r1,r0
    bf .Lstore
    bsr SolveSplineFirstDerivatives
    nop
.Lstore:
    bsr StoreSplineBezierCoefficients
    nop
    mov.l @(8,r14),r0
.Lfinish:
    mov r14,r15
    add #20,r15
    mov.l @r15+,r14
    mov.l @r15+,r13
    mov.l @r15+,r12
    mov.l @r15+,r11
    mov.l @r15+,r10
    mov.l @r15+,r9
    lds.l @r15+,pr
    rts
    mov.l @r15+,r8
.Lkey_limit:
    .short 200
    .align 2
    .size _AllocSPLI__Q27shenmue2dcPflPCfN23, .-_AllocSPLI__Q27shenmue2dcPflPCfN23

    .type TruncateSplineAtRepeatedTime,@function
TruncateSplineAtRepeatedTime:
    mov.l @(8,r14),r0
    add #-1,r0
    cmp/pl r0
    bt .Lscan
    rts
    nop
.Lscan:
    mov.l @(4,r14),r1
    xor r2,r2
    fmov @r1+,fr1
.Ltime:
    fmov @r1+,fr0
    fcmp/eq fr0,fr1
    bt/s .Ltruncate
    add #1,r2
    dt r0
    bf/s .Ltime
    fmov fr0,fr1
    rts
    nop
.Ltruncate:
    rts
    mov.l r2,@(8,r14)
    .size TruncateSplineAtRepeatedTime, .-TruncateSplineAtRepeatedTime

    .type PrepareSplineSpans,@function
PrepareSplineSpans:
    mov r13,r1
    mov r12,r2
    mov r9,r3
    mov.l @(0,r14),r4
    mov.l @(4,r14),r5
    mov.l @(8,r14),r0
    add #-2,r0
    fmov @r5+,fr1
    fmov @r5+,fr2
    cmp/pl r0
    bt/s .Lspans
    fmov @r4+,fr4
    fmov @r4+,fr5
    fsub fr1,fr2
    fmov fr2,@r1
    fsub fr4,fr5
    rts
    fmov fr2,@r1
.Lspans:
    fmov fr1,fr0
    fmov fr2,fr1
    fmov @r5+,fr2
    fmov fr4,fr3
    fmov @r4+,fr4
    fmov fr1,fr5
    fsub fr0,fr5
    fmov fr5,@r1
    add #4,r1
    fmov fr2,fr5
    fsub fr0,fr5
    fadd fr5,fr5
    fmov fr5,@r2
    add #4,r2
    fmov fr4,fr5
    fsub fr3,fr5
    fmov fr5,@r3
    dt r0
    bf/s .Lspans
    add #4,r3
    fsub fr1,fr2
    fmov fr2,@r1
    fmov @r4,fr5
    fsub fr4,fr5
    rts
    fmov fr5,@r3
    .size PrepareSplineSpans, .-PrepareSplineSpans

    .type SolveSplineFirstDerivatives,@function
SolveSplineFirstDerivatives:
    mov r10,r0
    mov r13,r1
    mov r11,r2
    mov r12,r3
    mov.l @(8,r14),r4
    add #-3,r4
    fmov @r3+,fr1
    add #4,r0
    cmp/pl r4
    bf/s .Lrhs
    fmov fr1,@r2
    add #4,r2
    fmov @r1+,fr5
    fmov @r1+,fr4
.Ldiagonal:
    fmov fr1,fr0
    fmov fr4,fr3
    fmov fr5,fr4
    fmov @r1+,fr5
    fmov fr5,fr6
    fdiv fr0,fr6
    fmov fr6,@r0
    add #4,r0
    fmov @r3+,fr1
    fmul fr3,fr6
    fsub fr6,fr1
    fmov fr1,@r2
    dt r4
    bf/s .Ldiagonal
    add #4,r2
.Lrhs:
    mov r8,r0
    mov r13,r1
    mov r9,r2
    mov r10,r3
    mov.l @(8,r14),r4
    add #-3,r4
    fmov @r1+,fr0
    fmov @r1+,fr1
    fmov @r2+,fr2
    fmov @r2+,fr3
    add #4,r3
    fmov fr0,fr4
    fmul fr3,fr4
    fmov fr1,fr5
    fdiv fr1,fr4
    fmul fr2,fr5
    fdiv fr0,fr5
    fadd fr5,fr4
    fmov fr4,fr5
    fadd fr4,fr5
    fadd fr4,fr5
    cmp/pl r4
    bf/s .Lbackward
    fmov fr5,@r0
    add #4,r0
.Lforward:
    fmov fr1,fr0
    fmov @r1+,fr1
    fmov fr3,fr2
    fmov @r2+,fr3
    fmov @r3+,fr4
    fmul fr5,fr4
    fmov fr0,fr6
    fmul fr3,fr6
    fdiv fr1,fr6
    fmov fr1,fr5
    fmul fr2,fr5
    fdiv fr0,fr5
    fadd fr6,fr5
    fmov fr5,fr6
    fadd fr6,fr5
    fadd fr6,fr5
    fsub fr4,fr5
    fmov fr5,@r0
    dt r4
    bf/s .Lforward
    add #4,r0
.Lbackward:
    mov r8,r0
    mov r13,r1
    mov r11,r2
    mov r7,r3
    mov.l @(8,r14),r4
    add #-3,r4
    mov r4,r5
    shll2 r5
    add r5,r0
    add r5,r1
    add #-4,r1
    add r5,r2
    add r5,r3
    add #8,r3
    fmov @r0,fr0
    add #-4,r0
    fmov @r2,fr1
    add #-4,r2
    fdiv fr1,fr0
    cmp/pl r4
    bf/s .Lsolved
    fmov fr0,@-r3
.Lsubstitute:
    fmov @r1,fr1
    add #-4,r1
    fmul fr0,fr1
    fmov @r0,fr0
    add #-4,r0
    fsub fr1,fr0
    fmov @r2,fr1
    add #-4,r2
    fdiv fr1,fr0
    dt r4
    bf/s .Lsubstitute
    fmov fr0,@-r3
.Lsolved:
    rts
    nop
    .align 2
    .size SolveSplineFirstDerivatives, .-SolveSplineFirstDerivatives

    .type StoreSplineBezierCoefficients,@function
StoreSplineBezierCoefficients:
    mov.l @(12,r14),r1
    mov r13,r4
    mov r7,r5
    xor r0,r0
    mov.l r0,@r1
    add #8,r1
    mov.l @(8,r14),r2
    add #-1,r2
    mov.l @(0,r14),r3
    fmov @r3+,fr0
    fmov fr0,fr3
    fadd fr0,fr3
    fmov @r5+,fr1
    fadd fr0,fr3
.Lcoefficients:
    fmov fr3,fr2
    fmov @r3+,fr5
    fmov fr5,fr3
    fadd fr5,fr3
    fmov @r4+,fr4
    fadd fr5,fr3
    fmov fr1,fr0
    fmov @r5+,fr1
    fmul fr4,fr0
    fadd fr2,fr0
    fmov fr0,@r1
    add #4,r1
    fmul fr1,fr4
    fmov fr3,fr5
    fsub fr4,fr5
    fmov fr5,@r1
    dt r2
    bf/s .Lcoefficients
    add #4,r1
    rts
    nop
    .size StoreSplineBezierCoefficients, .-StoreSplineBezierCoefficients
    .align 2,0
