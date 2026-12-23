    .text
    .align 2

    .macro blend_channel first
    mov r5,r0
    .if \first
    shll2 r6
    .endif
    and r3,r0
    mov r4,r1
    add r6,r0
    and r3,r1
    mov.b @(r0,r2),r0
    add r1,r0
    cmp/hs r0,r3
    bt .Lchannel_done\@
    mov r3,r0
.Lchannel_done\@:
    .endm

    .type _AddScaledArgb4444,@function
_AddScaledArgb4444:
    mov.l .Ltable,r2
    mov #15,r3
    shll2 r6
    blend_channel 1
    .rept 3
    mov.l r0,@-r15
    shlr2 r4
    shlr2 r5
    shlr2 r4
    shlr2 r5
    blend_channel 0
    .endr
    shll8 r0
    mov.l @r15+,r1
    shll2 r0
    mov.l @r15+,r2
    shll2 r0
    mov.l @r15+,r3
    shll8 r1
    or r3,r0
    shll2 r2
    or r1,r0
    shll2 r2
    rts
    or r2,r0

.Ltable:
    .long .Lscale
.Lscale:
    .set .Lfactor,0
    .rept 16
    .set .Lchannel,0
    .rept 16
    .byte .Lfactor * .Lchannel / 15
    .set .Lchannel,.Lchannel+1
    .endr
    .set .Lfactor,.Lfactor+1
    .endr
    .size _AddScaledArgb4444, .-_AddScaledArgb4444
