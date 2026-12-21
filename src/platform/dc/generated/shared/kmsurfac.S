#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c208280,"ax",@progbits
    .align 5
    .global FUN_8c208280
    .type FUN_8c208280,@function
FUN_8c208280:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r5,@r14
    add	#-8,r15
    mov	r14,r2
    mov.l	r6,@r15
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c208280_2c,r1
    mov	#9,r5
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
.LFUN_8c208280_2c:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c208280,.-FUN_8c208280
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c208340,"ax",@progbits
    .align 5
    .global FUN_8c208340
    .type FUN_8c208340,@function
FUN_8c208340:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.w	.LFUN_8c208340_2a,r1
    mov.l	r1,@r14
    add	#-8,r15
    mov	r14,r6
    mov.l	r5,@r15
    mov	#1,r7
    mov.l	r7,@(4,r15)
    mov.l	.LFUN_8c208340_2c,r1
    mov	#17,r5
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c208340_2a:
    .short	0x0800
.LFUN_8c208340_2c:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c208340,.-FUN_8c208340
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c208400,"ax",@progbits
    .align 5
    .global FUN_8c208400
    .type FUN_8c208400,@function
FUN_8c208400:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    mov.l	r5,@r14
    add	#-8,r15
    extu.b	r6,r6
    mov	r14,r2
    mov.l	r7,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c208400_30,r1
    mov	r6,r5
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
.LFUN_8c208400_30:
    .long	FUN_8c1f5340
    .balign 32
    .size FUN_8c208400,.-FUN_8c208400
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_EU) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c208900,"ax",@progbits
    .align 5
    .global FUN_8c208900
    .type FUN_8c208900,@function
FUN_8c208900:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c208900_6c,r1
    mov.l	@r1,r1
    mov.l	@r1,r8
    mov.l	.LFUN_8c208900_70,r10
    mov.l	.LFUN_8c208900_74,r1
    mov	r8,r2
    shlr16	r2
    shlr8	r2
    mov.l	r2,@r1
    add	#4,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c208900_78,r1
    and	r1,r8
    mov.l	.LFUN_8c208900_7c,r1
    or	r1,r8
    mov	#0,r9
    mov.l	.LFUN_8c208900_80,r12
    mov	#3,r11
.LFUN_8c208900_34:
    mov	r8,r4
    mov	r10,r5
    mov	#32,r6
    jsr	@r12
    nop
    pref	@r8
    add	#32,r8
    add	#32,r10
    add	#1,r9
    cmp/hi	r11,r9
    bf	.LFUN_8c208900_34
    mov.l	.LFUN_8c208900_6c,r1
    mov.l	@r1,r3
    mov.l	@r3,r1
    mov.w	.LFUN_8c208900_6a,r2
    add	r2,r1
    mov.l	r1,@r3
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c208900_6a:
    .short	0x0080
.LFUN_8c208900_6c:
    .long	_kmiCurrentVertexBuff
.LFUN_8c208900_70:
    .long	_kmiDummyOpaque
.LFUN_8c208900_74:
    .long	0xff000038
.LFUN_8c208900_78:
    .long	0x03ffffff
.LFUN_8c208900_7c:
    .long	0xe0000000
.LFUN_8c208900_80:
    .long	_kmyMemCopy
    .balign 32
    .size FUN_8c208900,.-FUN_8c208900
#endif

#endif
