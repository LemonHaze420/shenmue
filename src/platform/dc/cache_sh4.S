    .section .text.cpu_cache,"ax",@progbits
    .align 2
    .macro wait_ccr
    .rept 8
    nop
    .endr
    .endm

    .global _shenmue_dc_configure_cpu_cache
    .type _shenmue_dc_configure_cpu_cache,@function
_shenmue_dc_configure_cpu_cache:
    mov.l r14,@-r15
    mov.l r13,@-r15
    mov.l r12,@-r15
    mov.l r11,@-r15
    sts.l pr,@-r15
    stc sr,r14
    add #-4,r15
    mov.l r4,@r15
    mov.w .Lint_mask,r3
    or r14,r3
    ldc r3,sr
    mov.l .Lccr,r12
    mov.l @r12,r13
    mov.w .Lice,r2
    mov.l .Lp2,r11
    tst r13,r2
    bt .Loperand_cache
    mov.l .Lflush,r1
    or r11,r1
    jsr @r1
    mov #48,r4
.Loperand_cache:
    mov.w .Loc_mask,r0
    and r13,r0
    cmp/eq #1,r0
    bt .Lall_banks
    cmp/eq #33,r0
    bt .Lhalf_banks
    mov.w .Loc_index,r1
    cmp/eq r1,r0
    bt .Lall_banks
    mov.w .Loc_mask,r1
    cmp/eq r1,r0
    bt .Lhalf_banks
    bra .Lset_ccr
    nop
.Lall_banks:
    mov.l .Lflush,r3
    or r3,r11
    bra .Lcall_flush
    mov #15,r4
.Lhalf_banks:
    mov.l .Lflush,r3
    mov #5,r4
    or r3,r11
.Lcall_flush:
    jsr @r11
    nop
.Lset_ccr:
    mov.w .Linvalidate,r3
    mov.l r3,@r12
    wait_ccr
    mov.l @r15,r1
    mov.l r1,@r12
    wait_ccr
    ldc r14,sr
    add #4,r15
    lds.l @r15+,pr
    mov.l @r15+,r11
    mov.l @r15+,r12
    mov.l @r15+,r13
    rts
    mov.l @r15+,r14
    .size _shenmue_dc_configure_cpu_cache,.-_shenmue_dc_configure_cpu_cache

.Lint_mask:   .word 0xf0
.Lice:        .word 0x100
.Loc_mask:    .word 0xa1
.Loc_index:   .word 0x81
.Linvalidate: .word 0x808
    .balign 4,0
.Lccr:   .long 0xff00001c
.Lp2:    .long 0xa0000000
.Lflush: .long .Lflush_tags

    .macro flush_bank ptr,end
.Lbank\@:
    mov.l @\ptr,r2
    and r5,r2
    mov.l r2,@\ptr
    add #32,\ptr
    cmp/hs \end,\ptr
    bf .Lbank\@
    .endm

.Lflush_tags:
    stc sr,r1
    mov.w .Lblock_int,r3
    or r1,r3
    ldc r3,sr
    mov #1,r2
    mov.l .Loc1,r7
    tst r4,r2
    bt/s .Lcheck_oc1
    mov #-4,r5
    mov.l .Loc0,r6
    flush_bank r6,r7
.Lcheck_oc1:
    mov #2,r2
    mov.l .Loc2,r0
    tst r4,r2
    bt .Lcheck_oc2
    mov r7,r6
    flush_bank r6,r0
.Lcheck_oc2:
    mov #4,r2
    mov.l .Loc3,r7
    tst r4,r2
    bt .Lcheck_oc3
    mov r0,r6
    flush_bank r6,r7
.Lcheck_oc3:
    mov #8,r2
    tst r4,r2
    bt .Lcheck_ic0
    mov r7,r6
    mov.l .Loc_end,r7
    flush_bank r6,r7
.Lcheck_ic0:
    mov #16,r2
    mov.l .Lic1,r7
    tst r4,r2
    bt/s .Lcheck_ic1
    mov #-2,r5
    mov.l .Lic0,r6
    flush_bank r6,r7
.Lcheck_ic1:
    mov #32,r2
    tst r2,r4
    bt .Lrestore
    mov.l .Lic_end,r6
    mov r7,r4
    flush_bank r4,r6
.Lrestore:
    ldc r1,sr
    rts
    nop

    .macro cache_blocks name,op
    .global \name
    .type \name,@function
\name:
    mov.l r14,@-r15
    mov #0,r14
    mov.l r13,@-r15
    mov r14,r3
    mov.l r12,@-r15
    mov r5,r12
    cmp/hs r12,r3
    bt/s .Lexit\@
    mov r4,r13
.Lnext\@:
    mov r13,r4
    \op @r4
    .ifnc \op,ocbi
    nop
    .endif
    add #1,r14
    cmp/hs r12,r14
    bf/s .Lnext\@
    add #32,r13
.Lexit\@:
    mov.l @r15+,r12
    mov.l @r15+,r13
    rts
    mov.l @r15+,r14
    .size \name,.-\name
    .endm

    cache_blocks s2_dc_invalidate_cache,ocbi
    cache_blocks _PurgeDataCache__Q37shenmue2dc3sdkPvUl,ocbp
.Lblock_int: .word 0xf0
    .balign 4,0
.Loc1:    .long 0xf4001000
.Loc0:    .long 0xf4000000
.Loc2:    .long 0xf4002000
.Loc3:    .long 0xf4003000
.Loc_end: .long 0xf4004000
.Lic1:    .long 0xf0001000
.Lic0:    .long 0xf0000000
.Lic_end: .long 0xf0002000
    cache_blocks s2_dc_writeback_cache,ocbwb

    .global s2_dc_interrupt_priority
    .type s2_dc_interrupt_priority,@function
s2_dc_interrupt_priority:
    mov.l r14,@-r15
    stc sr,r14
    mov.w .Ldisable,r3
    add #-4,r15
    or r14,r3
    ldc r3,sr
    mov.l .Lipra,r3
    mov #12,r7
    and r4,r7
    add r3,r7
    mov.w @r7,r6
    mov #3,r2
    and r2,r4
    mov.l r4,@r15
    shll2 r4
    mov.l @r15,r3
    neg r4,r4
    mov.l .Lpriority_mask,r1
    sub r3,r2
    shll2 r2
    shad r4,r1
    shld r2,r5
    and r1,r6
    or r5,r6
    mov.w r6,@r7
    .rept 9
    nop
    .endr
    ldc r14,sr
    add #4,r15
    rts
    mov.l @r15+,r14
    .size s2_dc_interrupt_priority,.-s2_dc_interrupt_priority

    .global s2_dc_set_interrupt
    .type s2_dc_set_interrupt,@function
s2_dc_set_interrupt:
    stc sr,r6
    mov.w .Ldisable,r3
    or r6,r3
    ldc r3,sr
    mov.w .Lvector_offset,r3
    stc vbr,r2
    add r3,r4
    shlr2 r4
    shlr r4
    add r4,r2
    mov.w .Lvector_base,r4
    add r2,r4
    mov.l @r4,r0
    mov.l r5,@r4
    ldc r6,sr
    rts
    nop
    .size s2_dc_set_interrupt,.-s2_dc_set_interrupt

    .global s2_dc_set_handler
    .type s2_dc_set_handler,@function
s2_dc_set_handler:
    shll8 r4
    mov.l .Lhandlers,r0
    shll2 r5
    shll r4
    add r5,r4
    rts
    mov.l r6,@(r0,r4)
    .size s2_dc_set_handler,.-s2_dc_set_handler

    .global s2_dc_get_handler
    .type s2_dc_get_handler,@function
s2_dc_get_handler:
    mov r4,r0
    shll8 r0
    mov.l .Lhandlers,r1
    shll2 r5
    shll r0
    add r5,r0
    rts
    mov.l @(r0,r1),r0
    .size s2_dc_get_handler,.-s2_dc_get_handler

.Ldisable:       .word 0xf0
.Lvector_offset: .word -512
.Lvector_base:   .word 0x200
    .balign 4,0
.Lipra:          .long 0xffd00004
.Lpriority_mask: .long 0x0fff0fff
.Lhandlers:      .long __s2_handler_table
