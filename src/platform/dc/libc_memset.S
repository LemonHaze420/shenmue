#include "shenmue.h"

#if defined(SHENMUE_TARGET_S2_DC_EU)

    .text
    .align 2
    .global _memset
    .type _memset,@function
_memset:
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
    .size _memset,.-_memset

#endif
