#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3460,"ax",@progbits
    .align 5
    .global FUN_8c1f3460
    .type FUN_8c1f3460,@function
FUN_8c1f3460:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3460_10,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f3460_10:
    .long	_DAT_8c30dcd0
    .balign 32
    .size FUN_8c1f3460,.-FUN_8c1f3460
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20d580,"ax",@progbits
    .align 5
    .global FUN_8c20d580
    .type FUN_8c20d580,@function
FUN_8c20d580:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20d580_10,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20d580_10:
    .long	_DAT_8c265d58
    .balign 32
    .size FUN_8c20d580,.-FUN_8c20d580
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3480,"ax",@progbits
    .align 5
    .global FUN_8c1f3480
    .type FUN_8c1f3480,@function
FUN_8c1f3480:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3480_14,r1
    add	#1,r4
    mov.l	r4,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f3480_14:
    .long	_DAT_8c30dd60
    .balign 32
    .size FUN_8c1f3480,.-FUN_8c1f3480
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f34a0,"ax",@progbits
    .align 5
    .global FUN_8c1f34a0
    .type FUN_8c1f34a0,@function
FUN_8c1f34a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f34a0_10,r1
    mov.l	r4,@r1
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f34a0_10:
    .long	_DAT_8c30dd7c
    .balign 32
    .size FUN_8c1f34a0,.-FUN_8c1f34a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f34c0,"ax",@progbits
    .align 5
    .global FUN_8c1f34c0
    .type FUN_8c1f34c0,@function
FUN_8c1f34c0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#31,r1
    cmp/hi	r1,r4
    bt	.LFUN_8c1f34c0_12
    mov.l	.LFUN_8c1f34c0_1c,r1
    mov	r4,r0
    shll2	r0
    mov.l	r5,@(r0,r1)
.LFUN_8c1f34c0_12:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f34c0_1c:
    .long	_DAT_8c30dcd8
    .size FUN_8c1f34c0,.-FUN_8c1f34c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f34e0,"ax",@progbits
    .align 5
    .global FUN_8c1f34e0
    .type FUN_8c1f34e0,@function
FUN_8c1f34e0:
.LFUN_8c1f34e0_0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r2
    add	r4,r2
    mov.l	.LFUN_8c1f34e0_30,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_2e,r0
    mov.l	@(r0,r1),r1
    add	r1,r2
    mov	#12,r1
    mul.l	r1,r2
    sts	macl,r0
    mov.l	.LFUN_8c1f34e0_34,r2
    mov	r0,r1
    add	r2,r1
    mov.l	r5,@(8,r1)
    mov.l	r6,@(4,r1)
    mov.l	r4,@(r0,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f34e0_2e:
    .short	0x0fc0
.LFUN_8c1f34e0_30:
    .long	_DAT_8c30e3c4
.LFUN_8c1f34e0_34:
    .long	_DAT_8c30d7f0
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f34e0_c8,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f34e0_80
    mov.l	.LFUN_8c1f34e0_cc,r1
    mov.l	.LFUN_8c1f34e0_d0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f34e0_b6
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
.LFUN_8c1f34e0_80:
    mov.l	.LFUN_8c1f34e0_d4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f34e0_9a
    mov.l	.LFUN_8c1f34e0_d8,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f34e0_9a:
    mov.l	.LFUN_8c1f34e0_c8,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f34e0_dc,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_c6,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f34e0_b4
    mov.l	.LFUN_8c1f34e0_e0,r1
    jsr	@r1
    nop
.LFUN_8c1f34e0_b4:
    mov	r8,r0
.LFUN_8c1f34e0_b6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f34e0_c6:
    .short	0x10e8
.LFUN_8c1f34e0_c8:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f34e0_cc:
    .long	FUN_8c1f4ac0
.LFUN_8c1f34e0_d0:
    .long	_DAT_8c23c560+8
.LFUN_8c1f34e0_d4:
    .long	FUN_8c1f62e0
.LFUN_8c1f34e0_d8:
    .long	.LFUN_8c1f34e0_0
.LFUN_8c1f34e0_dc:
    .long	_DAT_8c30e3c4
.LFUN_8c1f34e0_e0:
    .long	FUN_8c1f25a0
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f34e0_188,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f34e0_140
    mov.l	.LFUN_8c1f34e0_18c,r1
    mov.l	.LFUN_8c1f34e0_190,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f34e0_176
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
.LFUN_8c1f34e0_140:
    mov.l	.LFUN_8c1f34e0_194,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f34e0_15a
    mov.l	.LFUN_8c1f34e0_198,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f34e0_15a:
    mov.l	.LFUN_8c1f34e0_188,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f34e0_19c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_186,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f34e0_174
    mov.l	.LFUN_8c1f34e0_1a0,r1
    jsr	@r1
    nop
.LFUN_8c1f34e0_174:
    mov	r8,r0
.LFUN_8c1f34e0_176:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f34e0_186:
    .short	0x10e8
.LFUN_8c1f34e0_188:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f34e0_18c:
    .long	FUN_8c1f4ac0
.LFUN_8c1f34e0_190:
    .long	_DAT_8c23c560+8
.LFUN_8c1f34e0_194:
    .long	FUN_8c1f6520
.LFUN_8c1f34e0_198:
    .long	.LFUN_8c1f34e0_0
.LFUN_8c1f34e0_19c:
    .long	_DAT_8c30e3c4
.LFUN_8c1f34e0_1a0:
    .long	FUN_8c1f25a0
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f34e0_248,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f34e0_200
    mov.l	.LFUN_8c1f34e0_24c,r1
    mov.l	.LFUN_8c1f34e0_250,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f34e0_236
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
.LFUN_8c1f34e0_200:
    mov.l	.LFUN_8c1f34e0_254,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f34e0_21a
    mov.l	.LFUN_8c1f34e0_258,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f34e0_21a:
    mov.l	.LFUN_8c1f34e0_248,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f34e0_25c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_246,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f34e0_234
    mov.l	.LFUN_8c1f34e0_260,r1
    jsr	@r1
    nop
.LFUN_8c1f34e0_234:
    mov	r8,r0
.LFUN_8c1f34e0_236:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f34e0_246:
    .short	0x10e8
.LFUN_8c1f34e0_248:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f34e0_24c:
    .long	FUN_8c1f4ac0
.LFUN_8c1f34e0_250:
    .long	_DAT_8c23c560+8
.LFUN_8c1f34e0_254:
    .long	FUN_8c1f6460
.LFUN_8c1f34e0_258:
    .long	.LFUN_8c1f34e0_0
.LFUN_8c1f34e0_25c:
    .long	_DAT_8c30e3c4
.LFUN_8c1f34e0_260:
    .long	FUN_8c1f25a0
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov.l	.LFUN_8c1f34e0_308,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f34e0_2c0
    mov.l	.LFUN_8c1f34e0_30c,r1
    mov.l	.LFUN_8c1f34e0_310,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f34e0_2f6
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
.LFUN_8c1f34e0_2c0:
    mov.l	.LFUN_8c1f34e0_314,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f34e0_2da
    mov.l	.LFUN_8c1f34e0_318,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f34e0_2da:
    mov.l	.LFUN_8c1f34e0_308,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f34e0_31c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_306,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f34e0_2f4
    mov.l	.LFUN_8c1f34e0_320,r1
    jsr	@r1
    nop
.LFUN_8c1f34e0_2f4:
    mov	r8,r0
.LFUN_8c1f34e0_2f6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f34e0_306:
    .short	0x10e8
.LFUN_8c1f34e0_308:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f34e0_30c:
    .long	FUN_8c1f4ac0
.LFUN_8c1f34e0_310:
    .long	_DAT_8c23c560+8
.LFUN_8c1f34e0_314:
    .long	FUN_8c1f63a0
.LFUN_8c1f34e0_318:
    .long	.LFUN_8c1f34e0_0
.LFUN_8c1f34e0_31c:
    .long	_DAT_8c30e3c4
.LFUN_8c1f34e0_320:
    .long	FUN_8c1f25a0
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f34e0_3c8,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f34e0_380
    mov.l	.LFUN_8c1f34e0_3cc,r1
    mov.l	.LFUN_8c1f34e0_3d0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f34e0_3b6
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
.LFUN_8c1f34e0_380:
    mov.l	.LFUN_8c1f34e0_3d4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f34e0_39a
    mov.l	.LFUN_8c1f34e0_3d8,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f34e0_39a:
    mov.l	.LFUN_8c1f34e0_3c8,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f34e0_3dc,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_3c6,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f34e0_3b4
    mov.l	.LFUN_8c1f34e0_3e0,r1
    jsr	@r1
    nop
.LFUN_8c1f34e0_3b4:
    mov	r8,r0
.LFUN_8c1f34e0_3b6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f34e0_3c6:
    .short	0x10e8
.LFUN_8c1f34e0_3c8:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f34e0_3cc:
    .long	FUN_8c1f4ac0
.LFUN_8c1f34e0_3d0:
    .long	_DAT_8c23c560+8
.LFUN_8c1f34e0_3d4:
    .long	FUN_8c1f6220
.LFUN_8c1f34e0_3d8:
    .long	.LFUN_8c1f34e0_0
.LFUN_8c1f34e0_3dc:
    .long	_DAT_8c30e3c4
.LFUN_8c1f34e0_3e0:
    .long	FUN_8c1f25a0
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
.LFUN_8c1f34e0_3f8:
    .long	0x00090009
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r7,r10
    mov.l	.LFUN_8c1f34e0_488,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f34e0_440
    mov.l	.LFUN_8c1f34e0_48c,r1
    mov.l	.LFUN_8c1f34e0_490,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f34e0_476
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
.LFUN_8c1f34e0_440:
    mov.l	.LFUN_8c1f34e0_494,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f34e0_45a
    mov.l	.LFUN_8c1f34e0_498,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f34e0_45a:
    mov.l	.LFUN_8c1f34e0_488,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f34e0_49c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f34e0_486,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f34e0_474
    mov.l	.LFUN_8c1f34e0_4a0,r1
    jsr	@r1
    nop
.LFUN_8c1f34e0_474:
    mov	r8,r0
.LFUN_8c1f34e0_476:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f34e0_486:
    .short	0x10e8
.LFUN_8c1f34e0_488:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f34e0_48c:
    .long	FUN_8c1f4ac0
.LFUN_8c1f34e0_490:
    .long	_DAT_8c23c560+8
.LFUN_8c1f34e0_494:
    .long	FUN_8c1f65e0
.LFUN_8c1f34e0_498:
    .long	.LFUN_8c1f34e0_0
.LFUN_8c1f34e0_49c:
    .long	_DAT_8c30e3c4
.LFUN_8c1f34e0_4a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f34e0,.-FUN_8c1f34e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f39a0,"ax",@progbits
    .align 5
    .global FUN_8c1f39a0
    .type FUN_8c1f39a0,@function
FUN_8c1f39a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f39a0_90,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f39a0_40
    mov.l	.LFUN_8c1f39a0_94,r1
    mov.l	.LFUN_8c1f39a0_98,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f39a0_7e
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
.LFUN_8c1f39a0_40:
    add	#-4,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f39a0_9c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c1f39a0_62
    mov.l	.LFUN_8c1f39a0_a0,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f39a0_62:
    mov.l	.LFUN_8c1f39a0_90,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f39a0_a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f39a0_8c,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f39a0_7c
    mov.l	.LFUN_8c1f39a0_a8,r1
    jsr	@r1
    nop
.LFUN_8c1f39a0_7c:
    mov	r8,r0
.LFUN_8c1f39a0_7e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f39a0_8c:
    .short	0x10e8
    nop
.LFUN_8c1f39a0_90:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f39a0_94:
    .long	FUN_8c1f4ac0
.LFUN_8c1f39a0_98:
    .long	_DAT_8c23c560+8
.LFUN_8c1f39a0_9c:
    .long	FUN_8c1f66a0
.LFUN_8c1f39a0_a0:
    .long	FUN_8c1f34e0
.LFUN_8c1f39a0_a4:
    .long	_DAT_8c30e3c4
.LFUN_8c1f39a0_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f39a0,.-FUN_8c1f39a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3a60,"ax",@progbits
    .align 5
    .global FUN_8c1f3a60
    .type FUN_8c1f3a60,@function
FUN_8c1f3a60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f3a60_98,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3a60_40
    mov.l	.LFUN_8c1f3a60_9c,r1
    mov.l	.LFUN_8c1f3a60_a0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3a60_86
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
.LFUN_8c1f3a60_40:
    add	#-12,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	@(20,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(24,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_8c1f3a60_a4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#12,r15
    cmp/pl	r8
    bf	.LFUN_8c1f3a60_6a
    mov.l	.LFUN_8c1f3a60_a8,r1
    mov	r9,r4
    mov.l	@(28,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3a60_6a:
    mov.l	.LFUN_8c1f3a60_98,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3a60_ac,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3a60_94,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3a60_84
    mov.l	.LFUN_8c1f3a60_b0,r1
    jsr	@r1
    nop
.LFUN_8c1f3a60_84:
    mov	r8,r0
.LFUN_8c1f3a60_86:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3a60_94:
    .short	0x10e8
    nop
.LFUN_8c1f3a60_98:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f3a60_9c:
    .long	FUN_8c1f4ac0
.LFUN_8c1f3a60_a0:
    .long	_DAT_8c23c560+8
.LFUN_8c1f3a60_a4:
    .long	FUN_8c1f6760
.LFUN_8c1f3a60_a8:
    .long	FUN_8c1f34e0
.LFUN_8c1f3a60_ac:
    .long	_DAT_8c30e3c4
.LFUN_8c1f3a60_b0:
    .long	FUN_8c1f25a0
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f3a60_150,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3a60_100
    mov.l	.LFUN_8c1f3a60_154,r1
    mov.l	.LFUN_8c1f3a60_158,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3a60_13e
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
.LFUN_8c1f3a60_100:
    add	#-4,r15
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f3a60_15c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c1f3a60_122
    mov.l	.LFUN_8c1f3a60_160,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3a60_122:
    mov.l	.LFUN_8c1f3a60_150,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3a60_164,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3a60_14c,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3a60_13c
    mov.l	.LFUN_8c1f3a60_168,r1
    jsr	@r1
    nop
.LFUN_8c1f3a60_13c:
    mov	r8,r0
.LFUN_8c1f3a60_13e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3a60_14c:
    .short	0x10e8
    nop
.LFUN_8c1f3a60_150:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f3a60_154:
    .long	FUN_8c1f4ac0
.LFUN_8c1f3a60_158:
    .long	_DAT_8c23c560+8
.LFUN_8c1f3a60_15c:
    .long	FUN_8c1f6820
.LFUN_8c1f3a60_160:
    .long	FUN_8c1f34e0
.LFUN_8c1f3a60_164:
    .long	_DAT_8c30e3c4
.LFUN_8c1f3a60_168:
    .long	FUN_8c1f25a0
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f3a60_208,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3a60_1c0
    mov.l	.LFUN_8c1f3a60_20c,r1
    mov.l	.LFUN_8c1f3a60_210,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3a60_1f6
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
.LFUN_8c1f3a60_1c0:
    mov.l	.LFUN_8c1f3a60_214,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3a60_1da
    mov.l	.LFUN_8c1f3a60_218,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3a60_1da:
    mov.l	.LFUN_8c1f3a60_208,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3a60_21c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3a60_206,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3a60_1f4
    mov.l	.LFUN_8c1f3a60_220,r1
    jsr	@r1
    nop
.LFUN_8c1f3a60_1f4:
    mov	r8,r0
.LFUN_8c1f3a60_1f6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3a60_206:
    .short	0x10e8
.LFUN_8c1f3a60_208:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f3a60_20c:
    .long	FUN_8c1f4ac0
.LFUN_8c1f3a60_210:
    .long	_DAT_8c23c560+8
.LFUN_8c1f3a60_214:
    .long	FUN_8c1f69a0
.LFUN_8c1f3a60_218:
    .long	FUN_8c1f34e0
.LFUN_8c1f3a60_21c:
    .long	_DAT_8c30e3c4
.LFUN_8c1f3a60_220:
    .long	FUN_8c1f25a0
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c1f3a60_2c8,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3a60_280
    mov.l	.LFUN_8c1f3a60_2cc,r1
    mov.l	.LFUN_8c1f3a60_2d0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3a60_2b6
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
.LFUN_8c1f3a60_280:
    mov.l	.LFUN_8c1f3a60_2d4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3a60_29a
    mov.l	.LFUN_8c1f3a60_2d8,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3a60_29a:
    mov.l	.LFUN_8c1f3a60_2c8,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3a60_2dc,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3a60_2c6,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3a60_2b4
    mov.l	.LFUN_8c1f3a60_2e0,r1
    jsr	@r1
    nop
.LFUN_8c1f3a60_2b4:
    mov	r8,r0
.LFUN_8c1f3a60_2b6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3a60_2c6:
    .short	0x10e8
.LFUN_8c1f3a60_2c8:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f3a60_2cc:
    .long	FUN_8c1f4ac0
.LFUN_8c1f3a60_2d0:
    .long	_DAT_8c23c560+8
.LFUN_8c1f3a60_2d4:
    .long	FUN_8c1f6a60
.LFUN_8c1f3a60_2d8:
    .long	FUN_8c1f34e0
.LFUN_8c1f3a60_2dc:
    .long	_DAT_8c30e3c4
.LFUN_8c1f3a60_2e0:
    .long	FUN_8c1f25a0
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
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c1f3a60_388,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f3a60_340
    mov.l	.LFUN_8c1f3a60_38c,r1
    mov.l	.LFUN_8c1f3a60_390,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f3a60_376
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
.LFUN_8c1f3a60_340:
    mov.l	.LFUN_8c1f3a60_394,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c1f3a60_35a
    mov.l	.LFUN_8c1f3a60_398,r1
    mov	r9,r4
    mov.l	@(16,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c1f3a60_35a:
    mov.l	.LFUN_8c1f3a60_388,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f3a60_39c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f3a60_384,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f3a60_374
    mov.l	.LFUN_8c1f3a60_3a0,r1
    jsr	@r1
    nop
.LFUN_8c1f3a60_374:
    mov	r8,r0
.LFUN_8c1f3a60_376:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3a60_384:
    .short	0x10e8
    nop
.LFUN_8c1f3a60_388:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f3a60_38c:
    .long	FUN_8c1f4ac0
.LFUN_8c1f3a60_390:
    .long	_DAT_8c23c560+8
.LFUN_8c1f3a60_394:
    .long	FUN_8c1f6b20
.LFUN_8c1f3a60_398:
    .long	FUN_8c1f34e0
.LFUN_8c1f3a60_39c:
    .long	_DAT_8c30e3c4
.LFUN_8c1f3a60_3a0:
    .long	FUN_8c1f25a0
    .balign 32, 0
    .size FUN_8c1f3a60,.-FUN_8c1f3a60
#endif

#endif
