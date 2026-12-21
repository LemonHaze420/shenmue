#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c1f5b60,"ax",@progbits
    .align 5
    .global FUN_8c1f5b60
    .type FUN_8c1f5b60,@function
FUN_8c1f5b60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r2
    mov	r2,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5b60_40
    mov	r4,r1
    add	#8,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#5,r0
    bf	.LFUN_8c1f5b60_24
    mov.b	r2,@r4
    bra	.LFUN_8c1f5b60_5c
    nop
.LFUN_8c1f5b60_24:
    mov	#0,r1
    bra	.LFUN_8c1f5b60_5a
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
.LFUN_8c1f5b60_40:
    mov	r4,r1
    add	#8,r1
    mov.b	@r1,r1
    extu.b	r1,r2
    tst	r2,r2
    bt	.LFUN_8c1f5b60_52
    mov.w	.LFUN_8c1f5b60_66,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c1f5b60_58
.LFUN_8c1f5b60_52:
    mov	#0,r1
    bra	.LFUN_8c1f5b60_5a
    nop
.LFUN_8c1f5b60_58:
    mov	#1,r1
.LFUN_8c1f5b60_5a:
    mov.b	r1,@r4
.LFUN_8c1f5b60_5c:
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5b60_66:
    .short	0x00ff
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
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r1
    add	#11,r1
    mov	#-1,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov	#-1,r1
    mov.l	r1,@(20,r4)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    .balign 32
    .size FUN_8c1f5b60,.-FUN_8c1f5b60

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f6220,"ax",@progbits
    .align 5
    .global FUN_8c1f6220
    .type FUN_8c1f6220,@function
FUN_8c1f6220:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r5,@r14
    add	#-8,r15
    mov	r14,r6
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f6220_2c,r1
    mov	#9,r5
    mov	#1,r7
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6220_2c:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f6220,.-FUN_8c1f6220
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f62e0,"ax",@progbits
    .align 5
    .global FUN_8c1f62e0
    .type FUN_8c1f62e0,@function
FUN_8c1f62e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f62e0_24,r1
    mov	#1,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f62e0_24:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f62e0,.-FUN_8c1f62e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f63a0,"ax",@progbits
    .align 5
    .global FUN_8c1f63a0
    .type FUN_8c1f63a0,@function
FUN_8c1f63a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f63a0_24,r1
    mov	#4,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f63a0_24:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f63a0,.-FUN_8c1f63a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f6460,"ax",@progbits
    .align 5
    .global FUN_8c1f6460
    .type FUN_8c1f6460,@function
FUN_8c1f6460:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f6460_24,r1
    mov	#3,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6460_24:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f6460,.-FUN_8c1f6460
#endif

    .section .text.FUN_8c1f6520,"ax",@progbits
    .align 5
    .global FUN_8c1f6520
    .type FUN_8c1f6520,@function
FUN_8c1f6520:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f6520_24,r1
    mov	#2,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6520_24:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f6520,.-FUN_8c1f6520

    .section .text.FUN_8c1f65e0,"ax",@progbits
    .align 5
    .global FUN_8c1f65e0
    .type FUN_8c1f65e0,@function
FUN_8c1f65e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	r5,@r14
    shll16	r6
    shll8	r6
    mov	r14,r2
    mov.l	r6,@(4,r2)
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f65e0_34,r1
    mov	#10,r5
    mov	r2,r6
    mov	#2,r7
    jsr	@r1
    nop
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f65e0_34:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f65e0,.-FUN_8c1f65e0

    .section .text.FUN_8c1f66a0,"ax",@progbits
    .align 5
    .global FUN_8c1f66a0
    .type FUN_8c1f66a0,@function
FUN_8c1f66a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	@(16,r14),r1
    mov.l	r5,@r14
    shll16	r6
    shll8	r6
    shll16	r7
    or	r7,r6
    or	r1,r6
    mov	r14,r2
    mov.l	r6,@(4,r2)
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f66a0_3c,r1
    mov	#11,r5
    mov	r2,r6
    mov	#2,r7
    jsr	@r1
    nop
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f66a0_3c:
    .long	FUN_8c1f5340
    .size FUN_8c1f66a0,.-FUN_8c1f66a0

    .section .text.FUN_8c1f6760,"ax",@progbits
    .align 5
    .global FUN_8c1f6760
    .type FUN_8c1f6760,@function
FUN_8c1f6760:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	@(16,r14),r1
    mov.l	@(20,r14),r3
    mov.l	@(24,r14),r0
    mov.l	r5,@r14
    shll16	r6
    shll8	r6
    shll16	r7
    or	r7,r6
    or	r1,r6
    mov	r14,r2
    mov.l	r6,@(4,r2)
    add	#-8,r15
    mov.l	r3,@r15
    mov.l	r0,@(4,r15)
    mov.l	.LFUN_8c1f6760_3c,r1
    mov	#12,r5
    mov	r2,r6
    mov	#2,r7
    jsr	@r1
    nop
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6760_3c:
    .long	FUN_8c1f5340
    .size FUN_8c1f6760,.-FUN_8c1f6760

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f6820,"ax",@progbits
    .align 5
    .global FUN_8c1f6820
    .type FUN_8c1f6820,@function
FUN_8c1f6820:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	@(16,r14),r1
    mov.l	r5,@r14
    shll16	r6
    shll8	r6
    shll16	r7
    or	r7,r6
    or	r1,r6
    mov	r14,r2
    mov.l	r6,@(4,r2)
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f6820_3c,r1
    mov	#13,r5
    mov	r2,r6
    mov	#2,r7
    jsr	@r1
    nop
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6820_3c:
    .long	FUN_8c1f5340
    .size FUN_8c1f6820,.-FUN_8c1f6820
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f68e0,"ax",@progbits
    .align 5
    .global FUN_8c1f68e0
    .type FUN_8c1f68e0,@function
FUN_8c1f68e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    add	#-8,r15
    mov.w	.LFUN_8c1f68e0_24,r5
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f68e0_28,r1
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f68e0_24:
    .short	0x00fc
    nop
.LFUN_8c1f68e0_28:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f68e0,.-FUN_8c1f68e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f69a0,"ax",@progbits
    .align 5
    .global FUN_8c1f69a0
    .type FUN_8c1f69a0,@function
FUN_8c1f69a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	#32,r1
    mov.l	r1,@r14
    add	#-8,r15
    mov	r14,r6
    mov.l	r5,@r15
    mov	#1,r7
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c1f69a0_2c,r1
    mov	#16,r5
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f69a0_2c:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f69a0,.-FUN_8c1f69a0
#endif

    .section .text.FUN_8c1f6a60,"ax",@progbits
    .align 5
    .global FUN_8c1f6a60
    .type FUN_8c1f6a60,@function
FUN_8c1f6a60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	#16,r1
    mov.l	r1,@r14
    add	#-8,r15
    mov	r14,r6
    mov.l	r5,@r15
    mov	#1,r7
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c1f6a60_2c,r1
    mov	#15,r5
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6a60_2c:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f6a60,.-FUN_8c1f6a60

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f6b20,"ax",@progbits
    .align 5
    .global FUN_8c1f6b20
    .type FUN_8c1f6b20,@function
FUN_8c1f6b20:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r5,@r14
    add	#-8,r15
    mov	r14,r2
    mov.l	r6,@r15
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c1f6b20_2c,r1
    mov	#14,r5
    mov	r2,r6
    mov	#1,r7
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6b20_2c:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c1f6b20,.-FUN_8c1f6b20
#endif

    .section .text.FUN_8c1f6c80,"ax",@progbits
    .align 5
    .global FUN_8c1f6c80
    .type FUN_8c1f6c80,@function
FUN_8c1f6c80:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6c80_14,r1
    mov	r4,r0
    and	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6c80_14:
    .long	0x0fffffff
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    .balign 32
    .size FUN_8c1f6c80,.-FUN_8c1f6c80

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f67a0,"ax",@progbits
    .align 5
    .global FUN_8c1f67a0
    .type FUN_8c1f67a0,@function
FUN_8c1f67a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r5,@r14
    add	#-8,r15
    mov	r14,r2
    mov.l	r6,@r15
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c1f67a0_2c,r1
    mov	#14,r5
    mov	r2,r6
    mov	#1,r7
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f67a0_2c:
    .long	FUN_8c1f5340
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f67a0_58,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f67a0_58:
    .long	FUN_8c1f6b80
    .balign 32
    .size FUN_8c1f67a0,.-FUN_8c1f67a0
#endif

#endif
