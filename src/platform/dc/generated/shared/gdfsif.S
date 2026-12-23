#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f1980,"ax",@progbits
    .align 5
    .global FUN_8c1f1980
    .type FUN_8c1f1980,@function
FUN_8c1f1980:
    mov.l	r14,@-r15
    mov	r15,r14
    extu.w	r4,r0
    mov	r6,r1
    add	#-1,r6
    cmp/pl	r1
    bf	.LFUN_8c1f1980_34
    mov.w	.LFUN_8c1f1980_3c,r4
    mov.l	.LFUN_8c1f1980_40,r7
.LFUN_8c1f1980_12:
    mov	r0,r3
    shll8	r3
    and	r4,r3
    mov	r0,r2
    shlr8	r2
    mov.b	@r5+,r1
    extu.b	r1,r1
    xor	r1,r2
    mov	r2,r0
    add	r2,r0
    mov.w	@(r0,r7),r1
    xor	r1,r3
    extu.w	r3,r0
    mov	r6,r1
    add	#-1,r6
    cmp/pl	r1
    bt	.LFUN_8c1f1980_12
.LFUN_8c1f1980_34:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f1980_3c:
    .short	0xff00
    nop
.LFUN_8c1f1980_40:
    .long	_gdDecCrcTable
    .balign 32
    .size FUN_8c1f1980,.-FUN_8c1f1980

    .section .text.FUN_8c1f19e0,"ax",@progbits
    .align 5
    .global FUN_8c1f19e0
    .type FUN_8c1f19e0,@function
FUN_8c1f19e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r1
    extu.w	r5,r8
    mov.l	.LFUN_8c1f19e0_34,r2
    mov	#0,r4
    mov	r1,r5
    mov	#10,r6
    jsr	@r2
    nop
    not	r0,r1
    extu.w	r1,r1
    cmp/eq	r1,r8
    bf	.LFUN_8c1f19e0_26
    mov	#0,r0
    bra	.LFUN_8c1f19e0_28
    nop
.LFUN_8c1f19e0_26:
    mov	#-1,r0
.LFUN_8c1f19e0_28:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f19e0_34:
    .long	FUN_8c1f1980
    .balign 32
    .size FUN_8c1f19e0,.-FUN_8c1f19e0
#endif

    .section .text.FUN_8c1f1a20,"ax",@progbits
    .align 5
    .global FUN_8c1f1a20
    .type FUN_8c1f1a20,@function
FUN_8c1f1a20:
    mov.l	r14,@-r15
    mov	r15,r14
    exts.b	r4,r2
    mov	r2,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov	#10,r1
    mul.l	r1,r0
    sts	macl,r0
    mov	#15,r1
    and	r2,r1
    add	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c1f1a20,.-FUN_8c1f1a20

    .section .text.FUN_8c1f1a60,"ax",@progbits
    .align 5
    .global FUN_8c1f1a60
    .type FUN_8c1f1a60,@function
FUN_8c1f1a60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f1a60_4c,r9
    mov.b	@r8+,r4
    jsr	@r9
    nop
    mov	r0,r11
    mov.b	@r8+,r4
    jsr	@r9
    nop
    mov	r0,r10
    mov.b	@r8,r4
    jsr	@r9
    nop
    mov	r0,r2
    mov	#60,r1
    mul.l	r1,r11
    sts	macl,r0
    add	r10,r0
    mov	#75,r1
    mul.l	r1,r0
    sts	macl,r0
    add	r2,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f1a60_4c:
    .long	FUN_8c1f1a20
    .balign 32
    .size FUN_8c1f1a60,.-FUN_8c1f1a60

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f1ac0,"ax",@progbits
    .align 5
    .global FUN_8c1f1ac0
    .type FUN_8c1f1ac0,@function
FUN_8c1f1ac0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r15,r14
    mov	r5,r9
    mov.b	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c1f1ac0_1c
    mov	#-1,r0
    bra	.LFUN_8c1f1ac0_142
    nop
.LFUN_8c1f1ac0_1c:
    mov	r4,r1
    add	#2,r1
    mov.b	@r1,r1
    shll8	r1
    mov	r4,r2
    add	#3,r2
    mov.b	@r2,r2
    mov	r1,r0
    add	r2,r0
    cmp/eq	#100,r0
    bt	.LFUN_8c1f1ac0_38
    mov	#-2,r0
    bra	.LFUN_8c1f1ac0_142
    nop
.LFUN_8c1f1ac0_38:
    add	#4,r4
    mov	#0,r6
    mov	#0,r5
    mov	r14,r3
    add	#12,r3
    mov	#11,r8
.LFUN_8c1f1ac0_44:
    mov	r14,r0
    mov.b	r5,@(r0,r6)
    mov	r3,r0
    mov.b	r5,@(r0,r6)
    mov	#7,r7
.LFUN_8c1f1ac0_4e:
    mov	r7,r0
    cmp/eq	#7,r0
    bf	.LFUN_8c1f1ac0_68
    mov.b	@r4+,r2
    mov	r3,r0
    mov.b	@(r0,r6),r1
    mov	r2,r0
    and	#64,r0
    add	r0,r0
    or	r0,r1
    mov	r3,r0
    bra	.LFUN_8c1f1ac0_7a
    nop
.LFUN_8c1f1ac0_68:
    mov.b	@r4+,r0
    and	#64,r0
    mov	r7,r1
    add	#-6,r1
    mov	r0,r2
    shad	r1,r2
    mov	r3,r0
    mov.b	@(r0,r6),r1
    or	r2,r1
.LFUN_8c1f1ac0_7a:
    mov.b	r1,@(r0,r6)
    add	#-1,r7
    cmp/pz	r7
    bt	.LFUN_8c1f1ac0_4e
    mov.b	@r3,r0
    and	#15,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f1ac0_120
    add	#1,r6
    cmp/gt	r8,r6
    bf	.LFUN_8c1f1ac0_44
    mov	r14,r10
    add	#12,r10
    mov	r14,r1
    add	#22,r1
    mov.b	@r1,r5
    shll8	r5
    add	#1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    or	r1,r5
    extu.w	r5,r5
    mov.l	.LFUN_8c1f1ac0_154,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1f1ac0_140
    mov	r14,r1
    add	#13,r1
    mov.l	.LFUN_8c1f1ac0_158,r8
    mov.b	@r1,r4
    jsr	@r8
    nop
    mov.l	r0,@r9
    mov	r14,r1
    add	#15,r1
    mov.b	@r1,r4
    jsr	@r8
    nop
    mov.l	r0,@(4,r9)
    mov	r14,r1
    add	#16,r1
    mov.b	@r1,r4
    jsr	@r8
    nop
    mov.l	r0,@(8,r9)
    mov	r14,r1
    add	#17,r1
    mov.b	@r1,r4
    jsr	@r8
    nop
    mov.l	r0,@(12,r9)
    mov.l	.LFUN_8c1f1ac0_15c,r1
    mov	r14,r4
    add	#19,r4
    jsr	@r1
    nop
    mov.b	@r10,r1
    shll16	r1
    shll8	r1
    or	r0,r1
    mov.l	r1,@(16,r9)
    mov	r14,r1
    add	#14,r1
    mov.b	@r1,r4
    jsr	@r8
    nop
    mov.l	r0,@(20,r9)
    mov	#0,r0
    bra	.LFUN_8c1f1ac0_142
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
    nop
.LFUN_8c1f1ac0_120:
    mov	#-5,r0
    bra	.LFUN_8c1f1ac0_142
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
    nop
    nop
    nop
.LFUN_8c1f1ac0_140:
    mov	#-3,r0
.LFUN_8c1f1ac0_142:
    add	#24,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f1ac0_154:
    .long	FUN_8c1f19e0
.LFUN_8c1f1ac0_158:
    .long	FUN_8c1f1a20
.LFUN_8c1f1ac0_15c:
    .long	FUN_8c1f1a60
    .size FUN_8c1f1ac0,.-FUN_8c1f1ac0
#endif

#endif
