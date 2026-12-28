#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
    .section .text.SetTaskDataMotionFlag__Q37shenmue2s24HLibPv,"ax",@progbits
    .align 2

    .equ Name, 0
    .equ Size, 4
    .equ Prev, 8
    .equ Next, 12
    .equ Status, 16
    .equ Flags, 20
    .equ Pointer, 24
    .equ Header, 32

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    .equ HeapStart, 0x0c360000
#else
    .equ HeapStart, 0x8c360000
#endif
    .equ HeapSize, 0xb60000

    .macro entry symbol
    .global \symbol
    .type \symbol,@function
\symbol:
    .endm

    .macro end_entry symbol
    .size \symbol,.-\symbol
    .endm

    .macro task_flag operation, mask, link=0
    tst r4,r4
    bt .Lno_task\@
    add #-Header,r4
    mov.l @(Flags,r4),r0
    mov #\mask,r1
    .if \link
    mov.l r5,@(Pointer,r4)
    .endif
    \operation r1,r0
    rts
    mov.l r0,@(Flags,r4)
.Lno_task\@:
    rts
    nop
    .endm

    entry _SetTaskDataMotionFlag__Q37shenmue2s24HLibPv
    task_flag or,1
.Lclear_motion_flag:
    task_flag and,-2
.Lset_task_pointer:
    task_flag or,2,1
.Lclear_task_pointer_flag:
    task_flag and,-3
    end_entry _SetTaskDataMotionFlag__Q37shenmue2s24HLibPv

    entry _AssignDynamicAlignmentForTaskData__Q37shenmue2s24HLibPv
    task_flag or,16
    end_entry _AssignDynamicAlignmentForTaskData__Q37shenmue2s24HLibPv

    entry _ClearTaskDataMark__Q37shenmue2s24HLibPv
    task_flag and,-17
.Lget_task_flags:
    tst r4,r4
    bt .Lno_flags
    add #-Header,r4
    rts
    mov.l @(Flags,r4),r0
.Lno_flags:
    rts
    xor r0,r0
.Lreset_task_flags:
    tst r4,r4
    bt .Lreset_done
    add #-Header,r4
    xor r0,r0
    mov.l r0,@(Flags,r4)
    rts
    mov.l r0,@(Pointer,r4)
.Lreset_done:
    rts
    nop
    end_entry _ClearTaskDataMark__Q37shenmue2s24HLibPv

    entry _InitializeAllocator__Q37shenmue2s24HLibv
    mov.l r8,@-r15
    mov.l .Lfirst_slot,r0
    mov.l .Ltail_slot,r1
    mov.l .Lheap_base,r4
    mov.l .Lfirst_block,r5
    mov.l .Ltail_block,r6
    mov.l r5,@r0
    mov.l r6,@r1
    mov.l .Linit_free,r0
    mov.l .Linitial_size,r1
    mov.l .Linit_used,r2
    xor r3,r3
    mov.l .Lheap_name,r7
    mov #-128,r8
    mov.l r2,@(Status,r4)
    mov.l r3,@(Size,r4)
    mov.l r8,@(Flags,r4)
    mov.l r3,@(Prev,r4)
    mov.l r5,@(Next,r4)
    mov.l r7,@(Name,r4)
    mov.l r0,@(Status,r5)
    mov.l r1,@(Size,r5)
    mov.l r3,@(Flags,r5)
    mov.l r4,@(Prev,r5)
    mov.l r6,@(Next,r5)
    mov.l r0,@(Name,r5)
    mov.l r2,@(Status,r6)
    mov.l r3,@(Size,r6)
    mov.l r8,@(Flags,r6)
    mov.l r5,@(Prev,r6)
    mov.l r3,@(Next,r6)
    mov.l r7,@(Name,r6)
    rts
    mov.l @r15+,r8

    .align 2
.Lfirst_slot:
    .long __Q37shenmue2s24HLib.dynamicFirstFree
.Ltail_slot:
    .long __Q37shenmue2s24HLib.dynamicListHead
    .global __Q37shenmue2s24HLib.DynamicHeapBase
    .type __Q37shenmue2s24HLib.DynamicHeapBase,@object
__Q37shenmue2s24HLib.DynamicHeapBase:
.Lheap_base:
    .long HeapStart
    .size __Q37shenmue2s24HLib.DynamicHeapBase,4
.Lfirst_block:
    .long HeapStart + Header
.Ltail_block:
    .long HeapStart + HeapSize - Header
.Linit_free:
    .ascii "fREe"
.Linitial_size:
    .long HeapSize - 2 * Header
.Linit_used:
    .ascii "USE "
.Lheap_name:
    .ascii "HLib"
    end_entry _InitializeAllocator__Q37shenmue2s24HLibv

    entry _FreeUnusedHeapMem__Q37shenmue2s24HLibv
    mov.l r8,@-r15
    mov.l r9,@-r15
    mov.l r10,@-r15
    mov.l r11,@-r15
    sts.l pr,@-r15
    mov.l .Lheap_bounds,r11
    mov.l .Lused_tag,r10
    mov.l @(4,r11),r9
.Lrestart_sweep:
    mov.l @(0,r11),r8
.Lsweep:
    mov.l @(Status,r8),r0
    cmp/eq r10,r0
    bf .Ladvance
    mov.l @(Flags,r8),r0
    tst #1,r0
    bf .Ladvance
    mov r8,r4
    bsr .Lforce_free
    add #Header,r4
    bra .Lrestart_sweep
    nop
.Ladvance:
    mov.l @(Next,r8),r8
    cmp/eq r8,r9
    bf .Lsweep
    lds.l @r15+,pr
    mov.l @r15+,r11
    mov.l @r15+,r10
    mov.l @r15+,r9
    rts
    mov.l @r15+,r8

    .align 2
.Lheap_bounds:
    .long __Q37shenmue2s24HLib.dynamicFirstFree
.Lused_tag:
    .ascii "USE "
.Lheap_noop:
    rts
    nop
    end_entry _FreeUnusedHeapMem__Q37shenmue2s24HLibv

    .macro allocate start, step
    mov #31,r2
    mov.l \start,r1
    add r2,r4
    not r2,r3
    mov.l .Lfree_tag\@,r2
    add #Header,r4
    and r3,r4
.Lsearch\@:
    mov.l @(Status,r1),r3
    mov.l @(\step,r1),r6
    cmp/eq r3,r2
    bf .Lnext_block\@
    mov.l @(Size,r1),r0
    mov r1,r7
    cmp/hs r4,r0
    bf .Lnext_block\@
    cmp/eq r4,r0
    bt .Lclaim\@
    add #Header,r4
    cmp/hi r4,r0
    bf.s .Lwhole_block\@
    add #-Header,r4
    .if \step == Next
    add r4,r7
    sub r4,r0
    mov.l r1,@(Prev,r7)
    mov.l r6,@(Next,r7)
    mov.l r2,@(Status,r7)
    mov.l r2,@(Name,r7)
    mov.l r0,@(Size,r7)
    mov.l r7,@(Next,r1)
    mov.l r7,@(Prev,r6)
    .else
    mov.l @(Next,r1),r6
    mov r1,r7
    sub r4,r0
    add r0,r1
    mov.l r7,@(Prev,r1)
    mov.l r6,@(Next,r1)
    mov.l r1,@(Next,r7)
    mov.l r1,@(Prev,r6)
    mov.l r0,@(Size,r7)
    .endif
.Lclaim\@:
    mov.l .Lclaim_tag\@,r0
    mov.l r5,@(Name,r1)
    mov.l r0,@(Status,r1)
    mov.l r4,@(Size,r1)
    .if \step == Next
    xor r0,r0
    .else
    mov #4,r0
    .endif
    mov.l r0,@(Flags,r1)
    add #Header,r1
    rts
    mov r1,r0
.Lwhole_block\@:
    bra .Lclaim\@
    mov r0,r4
.Lnext_block\@:
    tst r6,r6
    bf.s .Lsearch\@
    mov r6,r1
    mov.l .Lfailure\@,r0
    sts.l pr,@-r15
    jsr @r0
    mov r1,r6
    lds.l @r15+,pr
    rts
    xor r0,r0

    .align 2
.Lfree_tag\@:
    .ascii "fREe"
.Lclaim_tag\@:
    .ascii "USE "
.Lfailure\@:
    .long _ReportAllocationFailure__Q37shenmue2s24HLibUiUlPQ47shenmue2s24HLib8TaskData
    .endm

    entry _AllocateTaskData__Q37shenmue2s24HLibUiUl
    allocate .Lfirst_free,Next
    end_entry _AllocateTaskData__Q37shenmue2s24HLibUiUl

    entry _AllocateStaticOrDynamicBlock__Q37shenmue2s24HLibUiUl
    allocate .Llist_head,Prev
    end_entry _AllocateStaticOrDynamicBlock__Q37shenmue2s24HLibUiUl

.Lforce_free:
    bra .Lrelease
    mov #-1,r5
    entry _FreeTaskData__Q37shenmue2s24HLibPv
    xor r5,r5
    end_entry _FreeTaskData__Q37shenmue2s24HLibPv

    entry _FreeHeapSpace__Q37shenmue2s24HLibPvl
.Lrelease:
    tst r4,r4
    bt .Lfree_failed
    mov.l .Lreleased_tag,r3
    mov.l .Lallocated_tag,r7
    add #-Header,r4
    mov.l @(Status,r4),r0
    mov.l @(Name,r4),r1
    cmp/eq r0,r7
    mov.l @(Flags,r4),r0
    bf .Lfree_failed
    tst #16,r0
    bt .Lcoalesce
    and r1,r5
    cmp/eq r1,r5
    bf .Lfree_failed
.Lcoalesce:
    mov.l @(Prev,r4),r1
    mov.l @(Next,r4),r2
    mov.l r3,@(Status,r4)
    mov.l r3,@(Name,r4)
    mov.l @(Size,r4),r5
    mov.l @(Status,r1),r0
    mov.l @(Size,r1),r6
    cmp/eq r0,r3
    bf .Lcheck_next
    mov r1,r4
    add r6,r5
    mov.l r2,@(Next,r4)
.Lcheck_next:
    mov.l @(Status,r2),r0
    mov.l r4,@(Prev,r2)
    cmp/eq r0,r3
    bf .Lfree_done
    mov.l @(Next,r2),r0
    mov.l @(Size,r2),r2
    mov.l r0,@(Next,r4)
    add r2,r5
    mov.l r4,@(Prev,r0)
.Lfree_done:
    mov.l r5,@(Size,r4)
    rts
    mov #1,r0

    .align 2
.Lreleased_tag:
    .ascii "fREe"
.Lallocated_tag:
    .ascii "USE "
.Lfree_failed:
    rts
    mov #0,r0
    end_entry _FreeHeapSpace__Q37shenmue2s24HLibPvl

    entry _ShrinkTaskData__Q37shenmue2s24HLibPvUi
    mov #31,r2
    add r2,r5
    not r2,r3
    mov.l .Lshrink_used,r0
    mov.l .Lshrink_free,r2
    add #Header,r5
    add #-Header,r4
    and r3,r5
    mov.l @(Status,r4),r3
    mov.l @(Size,r4),r1
    cmp/eq r3,r0
    bf .Lshrink_failed
    cmp/hi r1,r5
    bt .Lshrink_failed
    add #Header,r5
    cmp/hi r5,r1
    bf .Lshrink_done
    add #-Header,r5
    mov.l @(Next,r4),r7
    mov r4,r6
    add r5,r6
    sub r5,r1
    mov.l r2,@(Name,r6)
    mov.l r2,@(Status,r6)
    mov.l r4,@(Prev,r6)
    mov.l r6,@(Next,r4)
    mov.l r5,@(Size,r4)
    mov.l r7,@(Next,r6)
    mov.l @(Status,r7),r3
    cmp/eq r3,r0
    bt .Lshrink_link
    mov.l @(Size,r7),r3
    mov.l @(Next,r7),r7
    add r3,r1
    mov.l r7,@(Next,r6)
.Lshrink_link:
    mov.l r6,@(Prev,r7)
    mov.l r1,@(Size,r6)
.Lshrink_done:
    rts
    mov #1,r0
.Lshrink_failed:
    rts
    mov #0,r0

    .align 2
.Lshrink_used:
    .ascii "USE "
.Lshrink_free:
    .ascii "fREe"
    end_entry _ShrinkTaskData__Q37shenmue2s24HLibPvUi

.Lheap_null:
    rts
    xor r0,r0

    .macro heap_slot symbol
    .global \symbol
    .type \symbol,@object
\symbol:
    .long 0
    .size \symbol,4
    .endm

.Lfirst_free:
    heap_slot __Q37shenmue2s24HLib.dynamicFirstFree
.Llist_head:
    heap_slot __Q37shenmue2s24HLib.dynamicListHead
    heap_slot __Q37shenmue2s24HLib.permanentFirstBlock
    heap_slot __Q37shenmue2s24HLib.permanentListTail
#endif
