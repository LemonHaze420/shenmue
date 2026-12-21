#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef7c0,"ax",@progbits
    .align 5
    .global FUN_0c1ef7c0
    .type FUN_0c1ef7c0,@function
FUN_0c1ef7c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	#0,r9
    mov	#0,r12
    mov	r14,r8
    mov.l	.LFUN_0c1ef7c0_a8,r11
    mov	#49,r10
.LFUN_0c1ef7c0_1e:
    mov	r8,r4
    jsr	@r11
    nop
    tst	r0,r0
    bf	.LFUN_0c1ef7c0_2a
    mov	#1,r9
.LFUN_0c1ef7c0_2a:
    tst	r9,r9
    bf	.LFUN_0c1ef7c0_32
    cmp/gt	r10,r12
    bf	.LFUN_0c1ef7c0_1e
.LFUN_0c1ef7c0_32:
    tst	r9,r9
    bf	.LFUN_0c1ef7c0_3c
    mov	#-1,r0
    bra	.LFUN_0c1ef7c0_90
    nop
.LFUN_0c1ef7c0_3c:
    mov	#0,r9
    mov	#0,r12
    mov	#2,r11
    mov.l	.LFUN_0c1ef7c0_a8,r10
    mov	#49,r13
.LFUN_0c1ef7c0_46:
    mov	#0,r8
    bra	.LFUN_0c1ef7c0_66
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ef7c0_60:
    mov.l	@(4,r14),r1
    mov.l	r1,@r14
    add	#1,r8
.LFUN_0c1ef7c0_66:
    cmp/gt	r11,r8
    bt	.LFUN_0c1ef7c0_7e
    mov	r14,r4
    add	#4,r4
    jsr	@r10
    nop
    tst	r0,r0
    bf	.LFUN_0c1ef7c0_7e
    mov.l	@r14,r2
    mov.l	@(4,r14),r1
    cmp/eq	r1,r2
    bt	.LFUN_0c1ef7c0_60
.LFUN_0c1ef7c0_7e:
    mov	r8,r0
    cmp/eq	#3,r0
    bf	.LFUN_0c1ef7c0_86
    mov	#1,r9
.LFUN_0c1ef7c0_86:
    tst	r9,r9
    bf	.LFUN_0c1ef7c0_8e
    cmp/gt	r13,r12
    bf	.LFUN_0c1ef7c0_46
.LFUN_0c1ef7c0_8e:
    mov.l	@(4,r14),r0
.LFUN_0c1ef7c0_90:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1ef7c0_a8:
    .long	FUN_0c1ef880
    .balign 32
    .size FUN_0c1ef7c0,.-FUN_0c1ef7c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef880,"ax",@progbits
    .align 5
    .global FUN_0c1ef880
    .type FUN_0c1ef880,@function
FUN_0c1ef880:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	r4,r8
    add	#-8,r15
    mov	r14,r9
    mov	#1,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_0c1ef880_74,r1
    mov.l	.LFUN_0c1ef880_78,r4
    mov	r9,r5
    mov	#4,r6
    mov	#2,r7
    jsr	@r1
    nop
    add	#8,r15
    tst	r0,r0
    bf	.LFUN_0c1ef880_60
    mov.l	@r14,r1
    shll16	r1
    mov.l	@(4,r9),r2
    extu.w	r2,r2
    or	r2,r1
    mov.l	r1,@r8
    mov.l	.LFUN_0c1ef880_7c,r8
    mov.l	@r14,r4
    jsr	@r8
    nop
    mov.l	@(4,r9),r4
    jsr	@r8
    nop
    mov	#0,r0
    bra	.LFUN_0c1ef880_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ef880_60:
    mov	#-1,r0
.LFUN_0c1ef880_62:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ef880_74:
    .long	_syG2Read
.LFUN_0c1ef880_78:
    .long	0xa0710000
.LFUN_0c1ef880_7c:
    .long	FUN_0c1efb00
    .size FUN_0c1ef880,.-FUN_0c1ef880
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef900,"ax",@progbits
    .align 5
    .global FUN_0c1ef900
    .type FUN_0c1ef900,@function
FUN_0c1ef900:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	#1,r7
    mov.w	r7,@r14
    add	#-8,r15
    mov.l	.LFUN_0c1ef900_30,r5
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_0c1ef900_34,r1
    mov	r14,r4
    mov	#4,r6
    jsr	@r1
    nop
    mov	#0,r0
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1ef900_30:
    .long	0xa0710008
.LFUN_0c1ef900_34:
    .long	_syG2Write
    .balign 32
    .size FUN_0c1ef900,.-FUN_0c1ef900
#endif

#endif
