#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2052c0,"ax",@progbits
    .align 5
    .global FUN_8c2052c0
    .type FUN_8c2052c0,@function
FUN_8c2052c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	#0,r10
    mov.w	.LFUN_8c2052c0_68,r1
    mov	r9,r8
    add	r1,r8
    mov.w	.LFUN_8c2052c0_6a,r0
    mov.l	@(r0,r9),r1
    cmp/ge	r1,r10
    bt	.LFUN_8c2052c0_46
    mov.l	.LFUN_8c2052c0_74,r13
    mov.w	.LFUN_8c2052c0_6c,r12
    mov.w	.LFUN_8c2052c0_6e,r1
    mov	r9,r11
    add	r1,r11
.LFUN_8c2052c0_2e:
    mov.l	@(12,r8),r1
    tst	r1,r1
    bt	.LFUN_8c2052c0_3c
    mov	r9,r4
    mov	r8,r5
    jsr	@r13
    nop
.LFUN_8c2052c0_3c:
    add	#1,r10
    add	r12,r8
    mov.l	@(12,r11),r1
    cmp/ge	r1,r10
    bf	.LFUN_8c2052c0_2e
.LFUN_8c2052c0_46:
    mov.w	.LFUN_8c2052c0_70,r6
    mov.l	.LFUN_8c2052c0_78,r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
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
.LFUN_8c2052c0_68:
    .short	0x0210
.LFUN_8c2052c0_6a:
    .short	0x0208
.LFUN_8c2052c0_6c:
    .short	0x0124
.LFUN_8c2052c0_6e:
    .short	0x01fc
.LFUN_8c2052c0_70:
    .short	0x0d7c
    nop
.LFUN_8c2052c0_74:
    .long	FUN_8c205220
.LFUN_8c2052c0_78:
    .long	_memset
    .balign 32
    .size FUN_8c2052c0,.-FUN_8c2052c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205380,"ax",@progbits
    .align 5
    .global FUN_8c205380
    .type FUN_8c205380,@function
FUN_8c205380:
.LFUN_8c205380_0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c205380_3a,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.w	.LFUN_8c205380_3c,r2
    add	r2,r1
    mov	r4,r8
    add	r1,r8
    mov.l	@(12,r8),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c205380_22
    mov	#-1,r0
    bra	.LFUN_8c205380_2e
    nop
.LFUN_8c205380_22:
    mov.l	.LFUN_8c205380_40,r1
    jsr	@r1
    nop
    mov	#2,r1
    mov.l	r1,@(12,r8)
    mov	#0,r0
.LFUN_8c205380_2e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c205380_3a:
    .short	0x0124
.LFUN_8c205380_3c:
    .short	0x0210
    nop
.LFUN_8c205380_40:
    .long	FUN_8c205460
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
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r12
    mov	#0,r9
    mov.w	.LFUN_8c205380_c4,r1
    mov	r10,r8
    add	r1,r8
    mov.w	.LFUN_8c205380_c6,r0
    mov.l	@(r0,r10),r1
    cmp/ge	r1,r9
    bt	.LFUN_8c205380_ae
    mov.w	.LFUN_8c205380_c8,r13
    mov.w	.LFUN_8c205380_ca,r1
    mov	r10,r11
    add	r1,r11
.LFUN_8c205380_8e:
    mov.l	@(12,r8),r1
    tst	r1,r1
    bt	.LFUN_8c205380_a4
    mov.l	@(16,r8),r1
    cmp/gt	r12,r1
    bt	.LFUN_8c205380_a4
    mov	r10,r4
    mov	r9,r5
    mov.l	.LFUN_8c205380_cc,r1
    jsr	@r1
    nop
.LFUN_8c205380_a4:
    add	#1,r9
    add	r13,r8
    mov.l	@(12,r11),r1
    cmp/ge	r1,r9
    bf	.LFUN_8c205380_8e
.LFUN_8c205380_ae:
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
.LFUN_8c205380_c4:
    .short	0x0210
.LFUN_8c205380_c6:
    .short	0x0208
.LFUN_8c205380_c8:
    .short	0x0124
.LFUN_8c205380_ca:
    .short	0x01fc
.LFUN_8c205380_cc:
    .long	.LFUN_8c205380_0
    .balign 32
    .size FUN_8c205380,.-FUN_8c205380
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c205460,"ax",@progbits
    .align 5
    .global FUN_8c205460
    .type FUN_8c205460,@function
FUN_8c205460:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c205460_26,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.w	.LFUN_8c205460_28,r2
    add	r2,r1
    mov	r4,r2
    add	r1,r2
    mov.l	@(12,r2),r1
    tst	r1,r1
    bt	.LFUN_8c205460_1e
    mov.w	.LFUN_8c205460_2a,r0
    mov.l	@(r0,r4),r1
    mov.l	r1,@(20,r2)
.LFUN_8c205460_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205460_26:
    .short	0x0124
.LFUN_8c205460_28:
    .short	0x0210
.LFUN_8c205460_2a:
    .short	0x0204
    .balign 32
    .size FUN_8c205460,.-FUN_8c205460
#endif

    .section .text.FUN_8c205520,"ax",@progbits
    .align 5
    .global FUN_8c205520
    .type FUN_8c205520,@function
FUN_8c205520:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c205520_18,r1
    mov	#1,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205520_18:
    .long	FUN_8c2054a0
    .balign 32
    .size FUN_8c205520,.-FUN_8c205520

    .section .text.FUN_8c206220,"ax",@progbits
    .align 5
    .global FUN_8c206220
    .type FUN_8c206220,@function
FUN_8c206220:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	#28,r8
    mov	#9,r11
    mov.l	.LFUN_8c206220_4c,r10
.LFUN_8c206220_16:
    neg	r8,r1
    mov	r9,r0
    shld	r1,r0
    and	#15,r0
    cmp/hi	r11,r0
    bf	.LFUN_8c206220_28
    add	#55,r0
    bra	.LFUN_8c206220_2e
    nop
.LFUN_8c206220_28:
    mov	r0,r1
    add	#48,r1
    extu.b	r1,r0
.LFUN_8c206220_2e:
    exts.b	r0,r4
    jsr	@r10
    nop
    add	#-4,r8
    cmp/pz	r8
    bt	.LFUN_8c206220_16
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c206220_4c:
    .long	FUN_8c206020
    .balign 32, 0
    .size FUN_8c206220,.-FUN_8c206220

    .section .text.FUN_8c207680,"ax",@progbits
    .align 5
    .global FUN_8c207680
    .type FUN_8c207680,@function
FUN_8c207680:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	#0,r3
    mov.w	.LFUN_8c207680_2a,r7
.LFUN_8c207680_a:
    mov.b	@r4,r2
    extu.b	r2,r2
    mov.b	@r5,r1
    extu.b	r1,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c207680_18
    mov	#-1,r0
.LFUN_8c207680_18:
    add	#1,r3
    add	#1,r4
    add	#1,r5
    cmp/gt	r7,r3
    bf	.LFUN_8c207680_a
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c207680_2a:
    .short	0x01ff
    .balign 32
    .size FUN_8c207680,.-FUN_8c207680

#endif
