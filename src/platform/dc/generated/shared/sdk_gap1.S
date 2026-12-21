#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.floorf,"ax",@progbits
    .align 5
    .global _floorf
    .type _floorf,@function
_floorf:
    mov.l	r14,@-r15
    fmov	fr4,fr0
    fmov	fr0,fr2
    fabs	fr2
    mova	.Lfloorf_34,r0
    fmov	@r0,fr1
    fcmp/gt	fr2,fr1
    bf.s	.Lfloorf_2c
    mov	r15,r14
    ftrc	fr2,fpul
    fldi0	fr3
    fcmp/gt	fr0,fr3
    bf.s	.Lfloorf_28
    sts	fpul,r1
    float	fpul,fr1
    fsub	fr1,fr2
    fmov	fr2,fr1
    fcmp/eq	fr3,fr1
    bt.s	.Lfloorf_2c
    not	r1,r1
.Lfloorf_28:
    lds	r1,fpul
    float	fpul,fr0
.Lfloorf_2c:
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    nop
.Lfloorf_34:
    .long	0x4b000000
    .long	0x00090009
    .long	0x00090009
    .long	0xf04c2fe6
    .long	0xc708f05d
    .long	0xf105f108
    .long	0x6ef38d02
    .long	0xf08da007
.Lfloorf_54:
    ftrc	fr0,fpul
    float	fpul,fr1
    fsub	fr1,fr0
    fldi0	fr1
    fcmp/gt	fr4,fr1
    bf	.Lfloorf_62
    fneg	fr0
.Lfloorf_62:
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.Lfloorf_68:
    .long	0x4b000000
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x4f222fe6
    .long	0xf414f18d
    .long	0x6ef38d0a
    .long	0x410bd107
    .long	0xf19d0009
    .long	0xa005f103
    .long	0x0009f01c
    .long	0x00090009
.Lfloorf_a0:
    mova	.Lfloorf_b0,r0
    fmov	@r0,fr0
.Lfloorf_a4:
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lfloorf_ac:
    .long	_SignedSquareRoot__Q37shenmue2dc3sdkf
.Lfloorf_b0:
    .long	0x7f7fffff
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .size _floorf,.-_floorf

#endif
