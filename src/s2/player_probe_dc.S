#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
    .equ desiredYawProbeDistance, 0x10c
    .equ desiredProbeYaw, 0x14c
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    .equ currentYaw, 0x4c
#else
    .equ currentYaw, 0x4e
#endif

    .text
    .align 5
    .global _plymCheckDesiredProbeYaw
    .type _plymCheckDesiredProbeYaw,@function
_plymCheckDesiredProbeYaw:
    mov.l r14,@-r15
    mov.w .Ldistance,r0
    fmov @(r0,r4),fr2
    fldi1 fr1
    fcmp/gt fr1,fr2
    bt/s .Ldone
    mov r15,r14
    add #(desiredProbeYaw-desiredYawProbeDistance),r0
    mov r4,r1
    add #currentYaw,r1
    mov.w @(r0,r4),r2
    mov.w @r1,r1
    sub r1,r2
    exts.w r2,r2
    cmp/pz r2
.Ldone:
    mov r14,r15
    rts
    mov.l @r15+,r14
.Ldistance:
    .short desiredYawProbeDistance
    .size _plymCheckDesiredProbeYaw,.-_plymCheckDesiredProbeYaw
#endif
