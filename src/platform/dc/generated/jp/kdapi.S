#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f1d00,"ax",@progbits
    .align 5
    .global FUN_8c1f1d00
    .type FUN_8c1f1d00,@function
FUN_8c1f1d00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f1d00_54,r2
    mov.l	@(8,r2),r1
    add	#1,r1
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_8c1f1d00_58,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f1d00_5c,r9
    mov.l	@r9,r2
    mov	#60,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c1f1d00_42
    mov.l	.LFUN_8c1f1d00_60,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f1d00_50,r0
    mov	#0,r8
    mov.l	r8,@(r0,r1)
    mov.l	.LFUN_8c1f1d00_64,r1
    mov.l	@r1,r1
    mov.b	r8,@r1
    mov.l	.LFUN_8c1f1d00_68,r1
    jsr	@r1
    nop
    mov.l	r8,@r9
    mov.l	.LFUN_8c1f1d00_6c,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
.LFUN_8c1f1d00_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f1d00_50:
    .short	0x0fc0
    nop
.LFUN_8c1f1d00_54:
    .long	_DAT_8c30dc94
.LFUN_8c1f1d00_58:
    .long	FUN_8c1f2260
.LFUN_8c1f1d00_5c:
    .long	_DAT_8c30dc8c
.LFUN_8c1f1d00_60:
    .long	_DAT_8c30e3c4
.LFUN_8c1f1d00_64:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f1d00_68:
    .long	FUN_8c1f25a0
.LFUN_8c1f1d00_6c:
    .long	_DAT_8c30dd78
    .balign 32
    .size FUN_8c1f1d00,.-FUN_8c1f1d00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f1d80,"ax",@progbits
    .align 5
    .global FUN_8c1f1d80
    .type FUN_8c1f1d80,@function
FUN_8c1f1d80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f1d80_80,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f1d80_60
    mov.l	.LFUN_8c1f1d80_84,r2
    mov.l	@(12,r2),r1
    add	#1,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c1f1d80_88,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f1d80_8c,r1
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	.LFUN_8c1f1d80_90,r10
    mov	#31,r9
.LFUN_8c1f1d80_34:
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r10),r1
    tst	r1,r1
    bt	.LFUN_8c1f1d80_42
    jsr	@r1
    nop
.LFUN_8c1f1d80_42:
    add	#1,r8
    cmp/gt	r9,r8
    bf	.LFUN_8c1f1d80_34
    bra	.LFUN_8c1f1d80_6e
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
.LFUN_8c1f1d80_60:
    mov.l	.LFUN_8c1f1d80_80,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f1d80_94,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
.LFUN_8c1f1d80_6e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f1d80_80:
    .long	_DAT_8c30dc88
.LFUN_8c1f1d80_84:
    .long	_DAT_8c30dc94
.LFUN_8c1f1d80_88:
    .long	FUN_8c1f25a0
.LFUN_8c1f1d80_8c:
    .long	FUN_8c1f1e60
.LFUN_8c1f1d80_90:
    .long	_DAT_8c30dcd8
.LFUN_8c1f1d80_94:
    .long	_DAT_8c30da30
    .balign 32
    .size FUN_8c1f1d80,.-FUN_8c1f1d80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f1e20,"ax",@progbits
    .align 5
    .global FUN_8c1f1e20
    .type FUN_8c1f1e20,@function
FUN_8c1f1e20:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f1e20_20,r1
    mov	#1,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f1e20_24,r1
    mov	#1,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f1e20_20:
    .long	FUN_8c1f1d80
.LFUN_8c1f1e20_24:
    .long	FUN_8c1f1d00
    .balign 32
    .size FUN_8c1f1e20,.-FUN_8c1f1e20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f1e60,"ax",@progbits
    .align 5
    .global FUN_8c1f1e60
    .type FUN_8c1f1e60,@function
FUN_8c1f1e60:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	.LFUN_8c1f1e60_74,r8
    mov.l	@r8,r6
    tst	r6,r6
    bt	.LFUN_8c1f1e60_62
    add	#-1,r6
    mov.l	.LFUN_8c1f1e60_78,r3
    mov.l	.LFUN_8c1f1e60_7c,r1
    and	r1,r3
    add	#32,r3
    mov.l	.LFUN_8c1f1e60_80,r1
    mov	r3,r7
    or	r1,r7
    mov	r6,r1
    shll16	r1
    mov.l	.LFUN_8c1f1e60_84,r2
    or	r2,r1
    mov.l	r1,@r7
    mov.l	.LFUN_8c1f1e60_88,r1
    mov	#1,r7
    mov.l	r7,@r1
    mov.l	.LFUN_8c1f1e60_8c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f1e60_70,r2
    add	r2,r1
    mov.l	@(56,r1),r2
    mov.l	r3,@(4,r2)
    mov.l	@(56,r1),r1
    mov.l	r7,@(24,r1)
    mov.l	r7,@r14
    add	#-8,r15
    mov	#6,r1
    mul.l	r1,r6
    sts	macl,r4
    mov	r14,r6
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c1f1e60_90,r1
    mov	#9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f1e60_94,r2
    mov.l	@r8,r1
    mov.l	r1,@r2
.LFUN_8c1f1e60_62:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f1e60_70:
    .short	0x10bc
    nop
.LFUN_8c1f1e60_74:
    .long	_DAT_8c30dd60
.LFUN_8c1f1e60_78:
    .long	_DAT_8c30dd80+4
.LFUN_8c1f1e60_7c:
    .long	0x1fffffe0
.LFUN_8c1f1e60_80:
    .long	0xa0000000
.LFUN_8c1f1e60_84:
    .short	0x0200
.LFUN_8c1f1e60_86:
    .short	0x8000
.LFUN_8c1f1e60_88:
    .long	_DAT_8c30dc88
.LFUN_8c1f1e60_8c:
    .long	_DAT_8c30e3c4
.LFUN_8c1f1e60_90:
    .long	FUN_8c1f55c0
.LFUN_8c1f1e60_94:
    .long	_DAT_8c30dcd4
    .balign 32
    .size FUN_8c1f1e60,.-FUN_8c1f1e60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f1f20,"ax",@progbits
    .align 5
    .global FUN_8c1f1f20
    .type FUN_8c1f1f20,@function
FUN_8c1f1f20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f1f20_2c,r2
    mov.l	@(24,r2),r1
    add	#1,r1
    mov.l	r1,@(24,r2)
    mov.l	.LFUN_8c1f1f20_30,r1
    mov.l	@r1,r1
    mov	r1,r0
    add	r1,r0
    add	#52,r2
    mov.w	@(r0,r2),r1
    add	#1,r1
    mov.w	r1,@(r0,r2)
    mov.l	.LFUN_8c1f1f20_34,r2
    mov.w	.LFUN_8c1f1f20_2a,r1
    mov.l	r1,@r2
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f1f20_2a:
    .short	0x2000
.LFUN_8c1f1f20_2c:
    .long	_DAT_8c30dc94
.LFUN_8c1f1f20_30:
    .long	_DAT_8c30dccc
.LFUN_8c1f1f20_34:
    .long	0xa05f6900
    .balign 32
    .size FUN_8c1f1f20,.-FUN_8c1f1f20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f1f60,"ax",@progbits
    .align 5
    .global FUN_8c1f1f60
    .type FUN_8c1f1f60,@function
FUN_8c1f1f60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f1f60_78,r6
    mov.l	.LFUN_8c1f1f60_7c,r1
    mov.l	@r1,r1
    mov	r1,r7
    add	#40,r7
    mov	#0,r5
    mov	#23,r4
.LFUN_8c1f1f60_12:
    mov	r7,r3
    mov.b	@r3+,r1
    mov.b	r1,@r6
    mov	r6,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r7,r1
    add	#3,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	@(16,r7),r1
    mov.l	r1,@(8,r6)
    add	#1,r2
    mov	r7,r1
    add	#8,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r7,r1
    add	#9,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r7,r1
    add	#10,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r7,r1
    add	#11,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	@(20,r7),r1
    mov.l	r1,@(12,r6)
    add	#1,r5
    add	#24,r6
    add	#44,r7
    cmp/gt	r4,r5
    bf	.LFUN_8c1f1f60_12
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f1f60_78:
    .long	_DAT_8c30da48
.LFUN_8c1f1f60_7c:
    .long	_DAT_8c30e3c4
    .size FUN_8c1f1f60,.-FUN_8c1f1f60
#endif

#endif
