#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2






#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c205540,"ax",@progbits
    .align 5
    .global FUN_8c205540
    .type FUN_8c205540,@function
FUN_8c205540:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c205540_ec,r3
    mov.l	.LFUN_8c205540_f0,r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	r9,@r2
    mov.w	.LFUN_8c205540_de,r1
    mov	r9,r8
    add	r1,r8
    mov	#0,r10
    sts	fpscr,r11
    mov.l	.LFUN_8c205540_f4,r1
    lds	r1,fpscr
    mov.l	.LFUN_8c205540_f8,r1
    mov	r9,r4
    add	#4,r4
    jsr	@r1
    nop
    bra	.LFUN_8c205540_ae
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c205540_40:
    mov.w	.LFUN_8c205540_e0,r0
    mov.l	r8,@(r0,r9)
    mov.l	@(12,r8),r2
    mov	#3,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c205540_a8
    mova	.LFUN_8c205540_54,r0
    mov.b	@(r0,r2),r1
    braf	r1
    nop
.LFUN_8c205540_54:
    .long	0x044c2c54
    .long	0x6493d128
    .long	0x410b6583
    .long	0xa0210009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5285902f
    .long	0x3216019e
    .long	0xd11d890e
    .long	0x74186483
    .long	0x410be501
    .long	0xa0070009
    .long	0x00090009
    .long	0x00090009
    .long	0x1813e103
    .long	0x1818d117
.LFUN_8c205540_a8:
    add	#1,r10
    mov.w	.LFUN_8c205540_e4,r1
    add	r1,r8
.LFUN_8c205540_ae:
    mov.w	.LFUN_8c205540_e6,r0
    mov.l	@(r0,r9),r1
    cmp/ge	r1,r10
    bf	.LFUN_8c205540_40
    mov.w	.LFUN_8c205540_e8,r1
    mov	r9,r2
    add	r1,r2
    mov.l	@(8,r2),r1
    add	#1,r1
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_8c205540_f0,r2
    mov.l	.LFUN_8c205540_ec,r1
    mov.l	@r1,r1
    mov.l	r1,@r2
    lds	r11,fpscr
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c205540_de:
    .short	0x0210
.LFUN_8c205540_e0:
    .short	0x0d78
.LFUN_8c205540_e2:
    .short	0x0204
.LFUN_8c205540_e4:
    .short	0x0124
.LFUN_8c205540_e6:
    .short	0x0208
.LFUN_8c205540_e8:
    .short	0x01fc
    nop
.LFUN_8c205540_ec:
    .long	_rfPreviousServer
.LFUN_8c205540_f0:
    .long	_rfCurrentServer
.LFUN_8c205540_f4:
    .long	0x00040000
.LFUN_8c205540_f8:
    .long	_setjmp
.LFUN_8c205540_fc:
    .long	_rfEndFiber
.LFUN_8c205540_100:
    .long	_longjmp
.LFUN_8c205540_104:
    .long	_rfExitFiber
    .balign 32, 0
    .size FUN_8c205540,.-FUN_8c205540
#endif



















#endif
