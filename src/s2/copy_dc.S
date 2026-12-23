#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
    .section .text.s2_dc_copy,"ax",@progbits
    .align 2
    .global s2_dc_copy
    .type s2_dc_copy,@function
s2_dc_copy:
    mov.l .Lcopy_table_ptr,r1
    mov r4,r0
    or r5,r0
    or r6,r0
    and #3,r0
    shll r0
    mov.w @(r0,r1),r0
    braf r0
    nop

    .align 2
.Lcopy_table_ptr:
    .long .Lcopy_table
.Lcopy_table:
    .word s2_dc_copy_event_words - .Lcopy_table
    .word s2_dc_copy_bytes - .Lcopy_table
    .word s2_dc_copy_halfwords - .Lcopy_table
    .word s2_dc_copy_bytes - .Lcopy_table
    .size s2_dc_copy,.-s2_dc_copy

    .align 2
    .global s2_dc_copy_bytes
    .type s2_dc_copy_bytes,@function
s2_dc_copy_bytes:
    mov.b @r5+,r0
    dt r6
    mov.b r0,@r4
    bf/s s2_dc_copy_bytes
    add #1,r4
    rts
    nop
    .size s2_dc_copy_bytes,.-s2_dc_copy_bytes

    .align 2
    .global s2_dc_copy_halfwords
    .type s2_dc_copy_halfwords,@function
s2_dc_copy_halfwords:
    add #1,r6
    shlr r6
.Lcopy_halfwords:
    mov.w @r5+,r0
    dt r6
    mov.w r0,@r4
    bf/s .Lcopy_halfwords
    add #1,r4
    rts
    nop
    .size s2_dc_copy_halfwords,.-s2_dc_copy_halfwords

    .align 2
    .global s2_dc_copy_event_words
    .type s2_dc_copy_event_words,@function
s2_dc_copy_event_words:
    add #3,r6
    shlr2 r6
.Levent_copy_words:
    mov.l @r5+,r0
    dt r6
    mov.l r0,@r4
    bf/s .Levent_copy_words
    add #4,r4
    rts
    nop
    .size s2_dc_copy_event_words,.-s2_dc_copy_event_words

    .align 2
    .global s2_dc_copy_event_aligned
    .type s2_dc_copy_event_aligned,@function
s2_dc_copy_event_aligned:
    add #31,r6
    mov #-5,r0
    add #32,r4
    shld r0,r6
    fschg
.Levent_copy_aligned:
    fmov @r5+,dr0
    fmov @r5+,dr2
    fmov @r5+,dr4
    fmov @r5+,dr6
    dt r6
    fmov dr6,@-r4
    fmov dr4,@-r4
    fmov dr2,@-r4
    fmov dr0,@-r4
    bf/s .Levent_copy_aligned
    add #64,r4
    rts
    fschg
    .size s2_dc_copy_event_aligned,.-s2_dc_copy_event_aligned

    .section .text.s2_dc_clear_aligned,"ax",@progbits
    .align 2
    .global s2_dc_clear_aligned
    .type s2_dc_clear_aligned,@function
s2_dc_clear_aligned:
    add #3,r5
    fldi0 fr0
    fldi0 fr1
    mov #-5,r0
    add #32,r4
    shld r0,r5
    fschg
.Lclear_aligned:
    fmov dr0,@-r4
    fmov dr0,@-r4
    fmov dr0,@-r4
    fmov dr0,@-r4
    dt r5
    bf/s .Lclear_aligned
    add #64,r4
    rts
    fschg
    .size s2_dc_clear_aligned,.-s2_dc_clear_aligned
#endif
