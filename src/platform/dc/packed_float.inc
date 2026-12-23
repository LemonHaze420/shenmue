    .macro decode_packed_float bias
    shll16 r4
    shll r4
    rotcl r0
    tst r4,r4
    bt .LpackedZero\@
    xor r2,r2
    shll r4
    rotcr r2
    shlr2 r2
    shlr r2
    mov.l \bias,r1
    sub r2,r1
    shlr2 r4
    shlr r4
    shlr r0
    rotcr r4
    add r1,r4
    lds r4,fpul
    rts
    fsts fpul,fr0
.LpackedZero\@:
    rts
    fldi0 fr0
    .endm
