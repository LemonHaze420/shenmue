#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.syCacheOCBI_s,"ax",@progbits
    .align 4
    .global _syCacheOCBI_s
    .type _syCacheOCBI_s,@function
// @verified - d
_syCacheOCBI_s:
    add	#31,r5
    shlr2	r5
    shlr2	r5
    shlr	r5
.L8c1fa018:
    ocbi	@r4
    dt	r5
    bf.s	.L8c1fa018
    add	#32,r4
    rts
    nop
    .align 4
    .size _syCacheOCBI_s,.-_syCacheOCBI_s

    .section .text.syCacheOCBP_s,"ax",@progbits
    .align 4
    .global _syCacheOCBP_s
    .type _syCacheOCBP_s,@function
// @verified - d
_syCacheOCBP_s:
    add	#31,r5
    shlr2	r5
    shlr2	r5
    shlr	r5
.L8c1fa038:
    ocbp	@r4
    dt	r5
    bf.s	.L8c1fa038
    add	#32,r4
    rts
    nop
    .align 4
    .size _syCacheOCBP_s,.-_syCacheOCBP_s

    .section .text.syCacheOCWB_s,"ax",@progbits
    .align 4
    .global _syCacheOCWB_s
    .type _syCacheOCWB_s,@function
// @verified - d
_syCacheOCWB_s:
    add	#31,r5
    shlr2	r5
    shlr2	r5
    shlr	r5
.L8c1fa058:
    ocbwb	@r4
    dt	r5
    bf.s	.L8c1fa058
    add	#32,r4
    rts
    nop
    .align 4
    .size _syCacheOCWB_s,.-_syCacheOCWB_s

    .section .text.syCachePREF_s,"ax",@progbits
    .align 4
    .global _syCachePREF_s
    .type _syCachePREF_s,@function
// @verified - d
_syCachePREF_s:
    add	#31,r5
    shlr2	r5
    shlr2	r5
    shlr	r5
.L8c1fa078:
    pref	@r4
    dt	r5
    bf.s	.L8c1fa078
    add	#32,r4
    rts
    nop
    .align 4
    .size _syCachePREF_s,.-_syCachePREF_s

    .section .text.syCacheOCBI_OC0_s,"ax",@progbits
    .align 4
    .global _syCacheOCBI_OC0_s
    .type _syCacheOCBI_OC0_s,@function
// @verified - d
_syCacheOCBI_OC0_s:
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov	#0,r0
    mov.l	.L8c1fa0b8,r8
    mov.l	.L8c1fa0bc,r9
    mov.w	.L8c1fa0b0,r10
    mov.w	.L8c1fa0b2,r2
    mov.w	.L8c1fa0b4,r3
    mov.l	.L8c1fa0c0,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa0e4
    nop
.L8c1fa0b0:
    .word	0x1fff
.L8c1fa0b2:
    .word	0x2000
.L8c1fa0b4:
    .word	0x0fe0
    .align 2
.L8c1fa0b8:
    .long	0xf4000000
.L8c1fa0bc:
    .long	0x1ffffc00
.L8c1fa0c0:
    .long	0x80000000
.L8c1fa0c4:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    or	r0,r1
    cmp/hi	r1,r4
    bt	.L8c1fa0da
    cmp/hi	r5,r1
    bt	.L8c1fa0da
    or	r7,r1
    ocbi	@r1
.L8c1fa0da:
    tst	r6,r6
    bt	.L8c1fa0e2
    cmp/eq	r0,r3
    bt	.L8c1fa0e8
.L8c1fa0e2:
    add	#32,r0
.L8c1fa0e4:
    cmp/hi	r0,r2
    bt	.L8c1fa0c4
.L8c1fa0e8:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r10
    .align 4
    .size _syCacheOCBI_OC0_s,.-_syCacheOCBI_OC0_s

    .section .text.syCacheOCBI_OCRAM_s,"ax",@progbits
    .align 4
    .global _syCacheOCBI_OCRAM_s
    .type _syCacheOCBI_OCRAM_s,@function
// @verified - d
_syCacheOCBI_OCRAM_s:
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.w	.L8c1fa112,r0
    mov.l	.L8c1fa11c,r8
    mov.l	.L8c1fa120,r9
    mov.w	.L8c1fa114,r10
    mov.w	.L8c1fa116,r2
    mov.w	.L8c1fa118,r3
    mov.l	.L8c1fa124,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa14c
    nop
.L8c1fa112:
    .word	0x2000
.L8c1fa114:
    .word	0x1fff
.L8c1fa116:
    .word	0x4000
.L8c1fa118:
    .word	0x2fe0
    .align 2
.L8c1fa11c:
    .long	0xf4000000
.L8c1fa120:
    .long	0x1ffffc00
.L8c1fa124:
    .long	0x80000000
.L8c1fa128:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    mov	r0,r11
    and	r10,r11
    or	r11,r1
    cmp/hi	r1,r4
    bt	.L8c1fa142
    cmp/hi	r5,r1
    bt	.L8c1fa142
    or	r7,r1
    ocbi	@r1
.L8c1fa142:
    tst	r6,r6
    bt	.L8c1fa14a
    cmp/eq	r0,r3
    bt	.L8c1fa150
.L8c1fa14a:
    add	#32,r0
.L8c1fa14c:
    cmp/hi	r0,r2
    bt	.L8c1fa128
.L8c1fa150:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    rts
    mov.l	@r15+,r11
    .align 4
    .size _syCacheOCBI_OCRAM_s,.-_syCacheOCBI_OCRAM_s

    .section .text.syCacheOCBI_OC1_s,"ax",@progbits
    .align 4
    .global _syCacheOCBI_OC1_s
    .type _syCacheOCBI_OC1_s,@function
// @verified - d
_syCacheOCBI_OC1_s:
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.w	.L8c1fa182,r0
    mov.l	.L8c1fa18c,r8
    mov.l	.L8c1fa190,r9
    mov.w	.L8c1fa184,r10
    mov.w	.L8c1fa186,r2
    mov.w	.L8c1fa188,r3
    mov.l	.L8c1fa194,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa1b8
    nop
.L8c1fa182:
    .word	0x2000
.L8c1fa184:
    .word	0x1fff
.L8c1fa186:
    .word	0x4000
.L8c1fa188:
    .word	0x2fe0
    .align 2
.L8c1fa18c:
    .long	0xf4000000
.L8c1fa190:
    .long	0x1ffffc00
.L8c1fa194:
    .long	0x80000000
.L8c1fa198:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    or	r0,r1
    cmp/hi	r1,r4
    bt	.L8c1fa1ae
    cmp/hi	r5,r1
    bt	.L8c1fa1ae
    or	r7,r1
    ocbi	@r1
.L8c1fa1ae:
    tst	r6,r6
    bt	.L8c1fa1b6
    cmp/eq	r0,r3
    bt	.L8c1fa1bc
.L8c1fa1b6:
    add	#32,r0
.L8c1fa1b8:
    cmp/hi	r0,r2
    bt	.L8c1fa198
.L8c1fa1bc:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    rts
    mov.l	@r15+,r11
    .align 4
    .size _syCacheOCBI_OC1_s,.-_syCacheOCBI_OC1_s

    .section .text.syCacheOCBP_OC0_s,"ax",@progbits
    .align 4
    .global _syCacheOCBP_OC0_s
    .type _syCacheOCBP_OC0_s,@function
// @verified - d
_syCacheOCBP_OC0_s:
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov	#0,r0
    mov.l	.L8c1fa1f8,r8
    mov.l	.L8c1fa1fc,r9
    mov.w	.L8c1fa1f0,r10
    mov.w	.L8c1fa1f2,r2
    mov.w	.L8c1fa1f4,r3
    mov.l	.L8c1fa200,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa224
    nop
.L8c1fa1f0:
    .word	0x1fff
.L8c1fa1f2:
    .word	0x2000
.L8c1fa1f4:
    .word	0x0fe0
    .align 2
.L8c1fa1f8:
    .long	0xf4000000
.L8c1fa1fc:
    .long	0x1ffffc00
.L8c1fa200:
    .long	0x80000000
.L8c1fa204:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    or	r0,r1
    cmp/hi	r1,r4
    bt	.L8c1fa21a
    cmp/hi	r5,r1
    bt	.L8c1fa21a
    or	r7,r1
    ocbp	@r1
.L8c1fa21a:
    tst	r6,r6
    bt	.L8c1fa222
    cmp/eq	r0,r3
    bt	.L8c1fa228
.L8c1fa222:
    add	#32,r0
.L8c1fa224:
    cmp/hi	r0,r2
    bt	.L8c1fa204
.L8c1fa228:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r10
    .align 4
    .size _syCacheOCBP_OC0_s,.-_syCacheOCBP_OC0_s

    .section .text.syCacheOCBP_OCRAM_s,"ax",@progbits
    .align 4
    .global _syCacheOCBP_OCRAM_s
    .type _syCacheOCBP_OCRAM_s,@function
// @verified - d
_syCacheOCBP_OCRAM_s:
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.w	.L8c1fa252,r0
    mov.l	.L8c1fa25c,r8
    mov.l	.L8c1fa260,r9
    mov.w	.L8c1fa254,r10
    mov.w	.L8c1fa256,r2
    mov.w	.L8c1fa258,r3
    mov.l	.L8c1fa264,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa28c
    nop
.L8c1fa252:
    .word	0x2000
.L8c1fa254:
    .word	0x1fff
.L8c1fa256:
    .word	0x4000
.L8c1fa258:
    .word	0x2fe0
    .align 2
.L8c1fa25c:
    .long	0xf4000000
.L8c1fa260:
    .long	0x1ffffc00
.L8c1fa264:
    .long	0x80000000
.L8c1fa268:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    mov	r0,r11
    and	r10,r11
    or	r11,r1
    cmp/hi	r1,r4
    bt	.L8c1fa282
    cmp/hi	r5,r1
    bt	.L8c1fa282
    or	r7,r1
    ocbp	@r1
.L8c1fa282:
    tst	r6,r6
    bt	.L8c1fa28a
    cmp/eq	r0,r3
    bt	.L8c1fa290
.L8c1fa28a:
    add	#32,r0
.L8c1fa28c:
    cmp/hi	r0,r2
    bt	.L8c1fa268
.L8c1fa290:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    rts
    mov.l	@r15+,r11
    .align 4
    .size _syCacheOCBP_OCRAM_s,.-_syCacheOCBP_OCRAM_s

    .section .text.syCacheOCBP_OC1_s,"ax",@progbits
    .align 4
    .global _syCacheOCBP_OC1_s
    .type _syCacheOCBP_OC1_s,@function
// @verified - d
_syCacheOCBP_OC1_s:
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.w	.L8c1fa2c2,r0
    mov.l	.L8c1fa2cc,r8
    mov.l	.L8c1fa2d0,r9
    mov.w	.L8c1fa2c4,r10
    mov.w	.L8c1fa2c6,r2
    mov.w	.L8c1fa2c8,r3
    mov.l	.L8c1fa2d4,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa2f8
    nop
.L8c1fa2c2:
    .word	0x2000
.L8c1fa2c4:
    .word	0x1fff
.L8c1fa2c6:
    .word	0x4000
.L8c1fa2c8:
    .word	0x2fe0
    .align 2
.L8c1fa2cc:
    .long	0xf4000000
.L8c1fa2d0:
    .long	0x1ffffc00
.L8c1fa2d4:
    .long	0x80000000
.L8c1fa2d8:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    or	r0,r1
    cmp/hi	r1,r4
    bt	.L8c1fa2ee
    cmp/hi	r5,r1
    bt	.L8c1fa2ee
    or	r7,r1
    ocbp	@r1
.L8c1fa2ee:
    tst	r6,r6
    bt	.L8c1fa2f6
    cmp/eq	r0,r3
    bt	.L8c1fa2fc
.L8c1fa2f6:
    add	#32,r0
.L8c1fa2f8:
    cmp/hi	r0,r2
    bt	.L8c1fa2d8
.L8c1fa2fc:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    rts
    mov.l	@r15+,r11
    .align 4
    .size _syCacheOCBP_OC1_s,.-_syCacheOCBP_OC1_s

    .section .text.syCacheOCWB_OC0_s,"ax",@progbits
    .align 4
    .global _syCacheOCWB_OC0_s
    .type _syCacheOCWB_OC0_s,@function
// @verified - d
_syCacheOCWB_OC0_s:
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov	#0,r0
    mov.l	.L8c1fa338,r8
    mov.l	.L8c1fa33c,r9
    mov.w	.L8c1fa330,r10
    mov.w	.L8c1fa332,r2
    mov.w	.L8c1fa334,r3
    mov.l	.L8c1fa340,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa364
    nop
.L8c1fa330:
    .word	0x1fff
.L8c1fa332:
    .word	0x2000
.L8c1fa334:
    .word	0x0fe0
    .align 2
.L8c1fa338:
    .long	0xf4000000
.L8c1fa33c:
    .long	0x1ffffc00
.L8c1fa340:
    .long	0x80000000
.L8c1fa344:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    or	r0,r1
    cmp/hi	r1,r4
    bt	.L8c1fa35a
    cmp/hi	r5,r1
    bt	.L8c1fa35a
    or	r7,r1
    ocbwb	@r1
.L8c1fa35a:
    tst	r6,r6
    bt	.L8c1fa362
    cmp/eq	r0,r3
    bt	.L8c1fa368
.L8c1fa362:
    add	#32,r0
.L8c1fa364:
    cmp/hi	r0,r2
    bt	.L8c1fa344
.L8c1fa368:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r10
    .align 4
    .size _syCacheOCWB_OC0_s,.-_syCacheOCWB_OC0_s

    .section .text.syCacheOCWB_OCRAM_s,"ax",@progbits
    .align 4
    .global _syCacheOCWB_OCRAM_s
    .type _syCacheOCWB_OCRAM_s,@function
// @verified - d
_syCacheOCWB_OCRAM_s:
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.w	.L8c1fa392,r0
    mov.l	.L8c1fa39c,r8
    mov.l	.L8c1fa3a0,r9
    mov.w	.L8c1fa394,r10
    mov.w	.L8c1fa396,r2
    mov.w	.L8c1fa398,r3
    mov.l	.L8c1fa3a4,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa3cc
    nop
.L8c1fa392:
    .word	0x2000
.L8c1fa394:
    .word	0x1fff
.L8c1fa396:
    .word	0x4000
.L8c1fa398:
    .word	0x2fe0
    .align 2
.L8c1fa39c:
    .long	0xf4000000
.L8c1fa3a0:
    .long	0x1ffffc00
.L8c1fa3a4:
    .long	0x80000000
.L8c1fa3a8:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    mov	r0,r11
    and	r10,r11
    or	r11,r1
    cmp/hi	r1,r4
    bt	.L8c1fa3c2
    cmp/hi	r5,r1
    bt	.L8c1fa3c2
    or	r7,r1
    ocbwb	@r1
.L8c1fa3c2:
    tst	r6,r6
    bt	.L8c1fa3ca
    cmp/eq	r0,r3
    bt	.L8c1fa3d0
.L8c1fa3ca:
    add	#32,r0
.L8c1fa3cc:
    cmp/hi	r0,r2
    bt	.L8c1fa3a8
.L8c1fa3d0:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    rts
    mov.l	@r15+,r11
    .align 4
    .size _syCacheOCWB_OCRAM_s,.-_syCacheOCWB_OCRAM_s

    .section .text.syCacheOCWB_OC1_s,"ax",@progbits
    .align 4
    .global _syCacheOCWB_OC1_s
    .type _syCacheOCWB_OC1_s,@function
// @verified - d
_syCacheOCWB_OC1_s:
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.w	.L8c1fa402,r0
    mov.l	.L8c1fa40c,r8
    mov.l	.L8c1fa410,r9
    mov.w	.L8c1fa404,r10
    mov.w	.L8c1fa406,r2
    mov.w	.L8c1fa408,r3
    mov.l	.L8c1fa414,r7
    and	r4,r7
    not	r7,r7
    and	r7,r4
    not	r7,r7
    bra	.L8c1fa438
    nop
.L8c1fa402:
    .word	0x2000
.L8c1fa404:
    .word	0x1fff
.L8c1fa406:
    .word	0x4000
.L8c1fa408:
    .word	0x2fe0
    .align 2
.L8c1fa40c:
    .long	0xf4000000
.L8c1fa410:
    .long	0x1ffffc00
.L8c1fa414:
    .long	0x80000000
.L8c1fa418:
    mov	r0,r1
    or	r8,r1
    mov.l	@r1,r1
    and	r9,r1
    or	r0,r1
    cmp/hi	r1,r4
    bt	.L8c1fa42e
    cmp/hi	r5,r1
    bt	.L8c1fa42e
    or	r7,r1
    ocbwb	@r1
.L8c1fa42e:
    tst	r6,r6
    bt	.L8c1fa436
    cmp/eq	r0,r3
    bt	.L8c1fa43c
.L8c1fa436:
    add	#32,r0
.L8c1fa438:
    cmp/hi	r0,r2
    bt	.L8c1fa418
.L8c1fa43c:
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    rts
    mov.l	@r15+,r11
    .align 4
    .size _syCacheOCWB_OC1_s,.-_syCacheOCWB_OC1_s

    .section .text.syCacheMOVCAL,"ax",@progbits
    .align 4
    .global _syCacheMOVCAL
    .type _syCacheMOVCAL,@function
// @verified - d
_syCacheMOVCAL:
    mov	r5,r0
    movca.l	r0,@r4
    rts
    nop
    .size _syCacheMOVCAL,.-_syCacheMOVCAL

#endif
