#include "shenmue.h"

#if !SHENMUE_IS_DC || !(SHENMUE_IS_S1 || SHENMUE_IS_S2)
#error Select a recovered Dreamcast target
#endif

    .section .text.dc_start,"ax"
    .global _start
    .type _start,@function
// @verified - d
_start:
#if SHENMUE_IS_S1
    mova .Lbss_size,r0
#else
    mova .Lbss,r0
#endif
    xor r3,r3
    mov.l @r0+,r1
    mov.l @r0,r2
#if SHENMUE_IS_S1
    tst r1,r1
    bt .Lregisters
#else
    cmp/eq r1,r2
    bt .Lloader
    sub r2,r1
    neg r1,r1
    shlr2 r1
#endif
.Lclear_bss:
    dt r1
    bf/s .Lclear_bss
#if SHENMUE_IS_S1
    mov.b r3,@-r2
#else
    mov.l r3,@-r2
.Lloader:
#endif
    mov.l .Lloader_word,r1
    mov.l .Lloader_flag,r2
    mov #-1,r3
    mov.w @r1,r1
    xor r0,r0
    cmp/eq r1,r3
    movt r0
#if SHENMUE_IS_S2
    mov #1,r0
#endif
    mov.l r0,@r2
.Lregisters:
    xor r1,r1
    xor r2,r2
    xor r3,r3
    xor r4,r4
    xor r5,r5
    xor r6,r6
    xor r7,r7
    xor r8,r8
    xor r9,r9
    xor r10,r10
    xor r11,r11
    xor r12,r12
    xor r13,r13
    xor r14,r14
    ldc r1,r0_bank
    ldc r1,r1_bank
    ldc r1,r2_bank
    ldc r1,r3_bank
    ldc r1,r4_bank
    ldc r1,r5_bank
    ldc r1,r6_bank
    ldc r1,r7_bank
    clrmac
    lds r1,fpul
    sts fpscr,r0
    or #3,r0
    xor #3,r0
    lds r0,fpscr
    mov #2,r0
.Lclear_float_bank:
    frchg
    fldi0 fr0
    fldi0 fr1
    fldi0 fr2
    fldi0 fr3
    fldi0 fr4
    fldi0 fr5
    fldi0 fr6
    fldi0 fr7
    fldi0 fr8
    fldi0 fr9
    fldi0 fr10
    fldi0 fr11
    fldi0 fr12
    fldi0 fr13
    fldi0 fr14
    dt r0
    bf/s .Lclear_float_bank
    fldi0 fr15
    mov.l .Lentry,r0
    mov.l .Lstack,r15
    jsr @r0
    nop
.Lreturned:
    bra .Lreturned
    nop
#if SHENMUE_IS_S1
    .align 2, 0
#else
    .align 2
#endif
.Lloader_word: .long 0x8c000070
.Lloader_flag: .long _shenmue_dc_loader_sentinel
#if SHENMUE_IS_S1
.Lentry: .long _main
.Lbss_size: .long __dc_bss_size
#else
.Lentry: .long _shenmue_dc_entry
.Lbss: .long __dc_bss_begin
#endif
    .long __dc_bss_end
.Lstack: .long __dc_stack_top
    .size _start,.-_start

#if SHENMUE_IS_S2
    .section .text.dc_event_call,"ax"
    .global _dc_call_event
    .type _dc_call_event,@function
_dc_call_event:
    mov.l .Lfunctions,r0
    shll2 r4
    mov.l .Larguments,r5
    mov.l @(r0,r4),r0
    mov.l .Lreceiver,r4
    jmp @r0
    mov.l @r4,r4
    .size _dc_call_event,.-_dc_call_event

    .align 2
    .global _dc_call_event_result
    .type _dc_call_event_result,@function
_dc_call_event_result:
    mov.l .Lfunctions,r0
    shll2 r4
    mov.l .Larguments,r5
    mov.l @(r0,r4),r0
    mov.l .Lreceiver,r4
    sts.l pr,@-r15
    jsr @r0
    mov.l @r4,r4
    mov.l .Lresult,r1
    lds.l @r15+,pr
    mov.l @r1,r0
    rts
    fmov.s @r1,fr0
    .align 4
.Lfunctions: .long __dc_event_functions
.Larguments: .long __dc_event_arguments
.Lreceiver: .long __dc_event_receiver
.Lresult: .long __dc_event_result
    .size _dc_call_event_result,.-_dc_call_event_result
#endif

    .section .rodata.dc_take,"a"
    .asciz SHENMUE_TAKE
#if SHENMUE_IS_S1
    .ascii "TAKE"
#endif
    .section .data.dc_loader_flag,"aw"
    .global _shenmue_dc_loader_sentinel
_shenmue_dc_loader_sentinel:
    .long 0
