#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .text
    .align 2
    .global _memset
    .type _memset,@function
_memset:
#if defined(SHENMUE_TARGET_S2_DC_EU)
    mov	#12,r0
    cmp/gt	r6,r0
    mov	r4,r0
    bt.s	.Lstore_byte_loop_check0
    add	r4,r6
    tst	#3,r0
    bt.s	.Ldup_bytes
    extu.b	r5,r5
    .balignw 4,0x0009
.Lalign_loop:
    mov.b	r5,@r0
    add	#1,r0
    tst	#3,r0
    bf	.Lalign_loop
.Ldup_bytes:
    swap.b	r5,r2
    or	r2,r5
    swap.w	r5,r2
    or	r2,r5
    add	#-16,r6
    .balignw 4,0x0009
.Lstore_long_loop:
    mov.l	r5,@r0
    cmp/hs	r6,r0
    mov.l	r5,@(4,r0)
    bf.s	.Lstore_long_loop
    add	#8,r0
    add	#16,r6
.Lstore_byte_loop_check0:
    cmp/eq	r6,r0
    bt	.Lexit
    .balignw 4,0x0009
.Lstore_byte_loop:
    mov.b	r5,@r0
    add	#1,r0
    cmp/eq	r6,r0
    bf	.Lstore_byte_loop
.Lexit:
    rts
    mov	r4,r0
#else
    mov	r4,r3
    mov	r6,r0
    cmp/eq	#0,r0
    bt	.Lexit
    mov	#12,r0
    cmp/gt	r6,r0
    bt	.Lstore_byte_loop
    neg	r4,r0
    add	#4,r0
    and	#3,r0
    tst	r0,r0
    bt	.Ldup_bytes
    .balignw 4,0x0009
.Lalign_loop:
    mov.b	r5,@r4
    add	#-1,r6
    add	#1,r4
    dt	r0
    bf	.Lalign_loop
.Ldup_bytes:
    extu.b	r5,r5
    swap.b	r5,r0
    or	r0,r5
    swap.w	r5,r0
    or	r0,r5
    mov	r6,r2
    shlr2	r2
    shlr	r2
    .balignw 4,0x0009
.Lstore_long_loop:
    mov.l	r5,@r4
    dt	r2
    mov.l	r5,@(4,r4)
    add	#8,r4
    bf	.Lstore_long_loop
    mov	#7,r0
    and	r0,r6
    tst	r6,r6
    bt	.Lexit
    .balignw 4,0x0009
.Lstore_byte_loop:
    mov.b	r5,@r4
    add	#1,r4
    dt	r6
    bf	.Lstore_byte_loop
.Lexit:
    rts
    mov	r3,r0
#endif
    .size _memset,.-_memset

#endif
