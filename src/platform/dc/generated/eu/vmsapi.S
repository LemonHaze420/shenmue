#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fbe40,"ax",@progbits
    .align 5
    .global FUN_8c1fbe40
    .type FUN_8c1fbe40,@function
FUN_8c1fbe40:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fbe40_2c,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1fbe40_30,r1
    mov	#20,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fbe40_34,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fbe40_38,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fbe40_2c:
    .long	_DAT_8c261154
.LFUN_8c1fbe40_30:
    .long	FUN_8c1f34c0
.LFUN_8c1fbe40_34:
    .long	FUN_8c1fd5c0
.LFUN_8c1fbe40_38:
    .long	FUN_8c1fe6a0
    .balign 32
    .size FUN_8c1fbe40,.-FUN_8c1fbe40
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fd5c0,"ax",@progbits
    .align 5
    .global FUN_8c1fd5c0
    .type FUN_8c1fd5c0,@function
FUN_8c1fd5c0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fd5c0_1e,r6
    mov.l	.LFUN_8c1fd5c0_20,r1
    mov.l	.LFUN_8c1fd5c0_24,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd5c0_1e:
    .short	0x0400
.LFUN_8c1fd5c0_20:
    .long	_memset
.LFUN_8c1fd5c0_24:
    .long	_DAT_8c3150bc
    .balign 32
    .size FUN_8c1fd5c0,.-FUN_8c1fd5c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fdb60,"ax",@progbits
    .align 5
    .global FUN_8c1fdb60
    .type FUN_8c1fdb60,@function
FUN_8c1fdb60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fdb60_26,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c1fdb60_28,r1
    add	r1,r2
    mov.l	@(52,r2),r1
    tst	r1,r1
    bt	.LFUN_8c1fdb60_1c
    mov.l	@(60,r2),r7
    jsr	@r1
    nop
.LFUN_8c1fdb60_1c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fdb60_26:
    .short	0x0080
.LFUN_8c1fdb60_28:
    .long	_DAT_8c3150fc
    .balign 32
    .size FUN_8c1fdb60,.-FUN_8c1fdb60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1feda0,"ax",@progbits
    .align 5
    .global FUN_8c1feda0
    .type FUN_8c1feda0,@function
FUN_8c1feda0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1feda0_24,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_8c1feda0_28,r2
    add	r2,r1
    mov.l	@(56,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1feda0_1a
    jsr	@r1
    nop
.LFUN_8c1feda0_1a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1feda0_24:
    .short	0x0080
    nop
.LFUN_8c1feda0_28:
    .long	_DAT_8c3150fc
    .balign 32
    .size FUN_8c1feda0,.-FUN_8c1feda0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fdca0,"ax",@progbits
    .align 5
    .global FUN_8c1fdca0
    .type FUN_8c1fdca0,@function
FUN_8c1fdca0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fdca0_18,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_8c1fdca0_1c,r2
    add	r2,r1
    mov.l	@(4,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fdca0_18:
    .short	0x0080
    nop
.LFUN_8c1fdca0_1c:
    .long	_DAT_8c3150bc
    .size FUN_8c1fdca0,.-FUN_8c1fdca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fdcc0,"ax",@progbits
    .align 5
    .global FUN_8c1fdcc0
    .type FUN_8c1fdcc0,@function
FUN_8c1fdcc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fdcc0_18,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_8c1fdcc0_1c,r2
    add	r2,r1
    mov.l	r5,@(8,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fdcc0_18:
    .short	0x0080
    nop
.LFUN_8c1fdcc0_1c:
    .long	_DAT_8c3150bc
    .size FUN_8c1fdcc0,.-FUN_8c1fdcc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fdd60,"ax",@progbits
    .align 5
    .global FUN_8c1fdd60
    .type FUN_8c1fdd60,@function
FUN_8c1fdd60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fdd60_74,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c1fdd60_78,r1
    add	r1,r2
    mov	#0,r0
    mov	#12,r3
    mov	r2,r1
    add	#44,r1
    mov	#0,r7
.LFUN_8c1fdd60_18:
    mov.b	r7,@(r0,r1)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1fdd60_18
    mov	#0,r0
    mov	#12,r3
    mov	r2,r1
    add	#60,r1
    mov	#0,r7
.LFUN_8c1fdd60_2a:
    mov.b	r7,@(r0,r1)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1fdd60_2a
    mov	#0,r0
    mov	#11,r7
    mov.b	@(r0,r5),r1
    tst	r1,r1
    bt	.LFUN_8c1fdd60_50
    mov	r2,r3
    add	#44,r3
.LFUN_8c1fdd60_40:
    mov.b	@(r0,r5),r1
    mov.b	r1,@(r0,r3)
    add	#1,r0
    cmp/gt	r7,r0
    bt	.LFUN_8c1fdd60_50
    mov.b	@(r0,r5),r1
    tst	r1,r1
    bf	.LFUN_8c1fdd60_40
.LFUN_8c1fdd60_50:
    mov	#0,r0
    mov	#11,r3
    mov.b	@(r0,r6),r1
    tst	r1,r1
    bt	.LFUN_8c1fdd60_6c
    add	#60,r2
.LFUN_8c1fdd60_5c:
    mov.b	@(r0,r6),r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bt	.LFUN_8c1fdd60_6c
    mov.b	@(r0,r6),r1
    tst	r1,r1
    bf	.LFUN_8c1fdd60_5c
.LFUN_8c1fdd60_6c:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fdd60_74:
    .short	0x0080
    nop
.LFUN_8c1fdd60_78:
    .long	_DAT_8c3150bc
    .balign 32
    .size FUN_8c1fdd60,.-FUN_8c1fdd60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fdde0,"ax",@progbits
    .align 5
    .global FUN_8c1fdde0
    .type FUN_8c1fdde0,@function
FUN_8c1fdde0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fdde0_22,r1
    mul.l	r1,r4
    sts	macl,r4
    mov.l	.LFUN_8c1fdde0_24,r1
    mov	#8,r6
    mov.l	.LFUN_8c1fdde0_28,r2
    add	r1,r4
    jsr	@r2
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fdde0_22:
    .short	0x0080
.LFUN_8c1fdde0_24:
    .long	_DAT_8c315128
.LFUN_8c1fdde0_28:
    .long	_memcpy
    .balign 32, 0
    .size FUN_8c1fdde0,.-FUN_8c1fdde0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1ff020,"ax",@progbits
    .align 5
    .global FUN_8c1ff020
    .type FUN_8c1ff020,@function
FUN_8c1ff020:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1ff020_24,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1ff020_28,r1
    mov	#8,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c1ff020_2c,r1
    mov.l	r0,@r1
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1ff020_24:
    .long	FUN_8c205000
.LFUN_8c1ff020_28:
    .long	FUN_8c205040
.LFUN_8c1ff020_2c:
    .long	_DAT_8c2c2538
    .balign 32
    .size FUN_8c1ff020,.-FUN_8c1ff020
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fde60,"ax",@progbits
    .align 5
    .global FUN_8c1fde60
    .type FUN_8c1fde60,@function
FUN_8c1fde60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r3
    mov	r5,r0
    mov	r6,r7
    mov.l	.LFUN_8c1fde60_24,r1
    mov.l	.LFUN_8c1fde60_28,r2
    mov.l	@r1,r4
    mov	r3,r5
    mov	r0,r6
    jsr	@r2
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fde60_24:
    .long	_DAT_8c2c2538
.LFUN_8c1fde60_28:
    .long	FUN_8c206320
    .balign 32
    .size FUN_8c1fde60,.-FUN_8c1fde60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fe000,"ax",@progbits
    .align 5
    .global FUN_8c1fe000
    .type FUN_8c1fe000,@function
FUN_8c1fe000:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    and	#1,r0
    mov.l	.LFUN_8c1fe000_30,r1
    mov.l	@r1,r2
    mov.l	r0,@r2
    cmp/eq	#1,r0
    bf	.LFUN_8c1fe000_1c
    mov.l	.LFUN_8c1fe000_34,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c1fe000_38,r1
    bra	.LFUN_8c1fe000_26
    nop
.LFUN_8c1fe000_1c:
    mov.l	.LFUN_8c1fe000_30,r1
    mov.l	@r1,r2
    mov.l	.LFUN_8c1fe000_3c,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c1fe000_40,r1
.LFUN_8c1fe000_26:
    mov.l	r1,@(16,r2)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fe000_30:
    .long	_DAT_8c31bf90
.LFUN_8c1fe000_34:
    .long	_vmsfs_getword_big
.LFUN_8c1fe000_38:
    .long	_vmsfs_setword_big
.LFUN_8c1fe000_3c:
    .long	_vmsfs_getword_little
.LFUN_8c1fe000_40:
    .long	_vmsfs_setword_little
    .balign 32
    .size FUN_8c1fe000,.-FUN_8c1fe000
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fe060,"ax",@progbits
    .align 5
    .global FUN_8c1fe060
    .type FUN_8c1fe060,@function
FUN_8c1fe060:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r9
    mov	r6,r10
    mov.l	.LFUN_8c1fe060_f8,r2
    mov.l	.LFUN_8c1fe060_fc,r1
    mov.l	r1,@r2
    mov	#0,r2
.LFUN_8c1fe060_1c:
    mov	#7,r1
    mov.l	.LFUN_8c1fe060_100,r7
    mov	#0,r3
.LFUN_8c1fe060_22:
    mov	r2,r0
    shll2	r0
    mov.l	r3,@(r0,r7)
    add	#1,r2
    cmp/gt	r1,r2
.LFUN_8c1fe060_2c:
    bf	.LFUN_8c1fe060_22
    mov.l	.LFUN_8c1fe060_fc,r1
    mov	#0,r8
    mov.l	r8,@r1
    mov.l	r8,@(4,r1)
    mov.l	r8,@(8,r1)
    mov.l	r8,@(12,r1)
    mov.l	r8,@(16,r1)
    mov.w	.LFUN_8c1fe060_f4,r6
    mov.l	.LFUN_8c1fe060_104,r1
    mov.l	.LFUN_8c1fe060_108,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fe060_10c,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fe060_110,r1
    mov.l	r8,@r1
    mov	#0,r2
    mov	#1,r3
    mov	r1,r7
    mov	#7,r6
.LFUN_8c1fe060_5c:
    tst	r3,r9
    bt	.LFUN_8c1fe060_66
    mov.l	@r7,r1
    add	#1,r1
    mov.l	r1,@r7
.LFUN_8c1fe060_66:
    add	#1,r2
    add	r3,r3
    cmp/gt	r6,r2
    bf	.LFUN_8c1fe060_5c
    tst	r10,r10
    bt	.LFUN_8c1fe060_a0
    mov.l	.LFUN_8c1fe060_114,r1
    mov	r11,r4
    mov	r9,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fe060_f8,r1
    mov.l	@r1,r2
    mov	#0,r1
    bra	.LFUN_8c1fe060_b2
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
.LFUN_8c1fe060_a0:
    mov.l	.LFUN_8c1fe060_118,r1
    mov	r11,r4
    mov	r9,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fe060_f8,r1
    mov.l	@r1,r2
    mov	#1,r1
.LFUN_8c1fe060_b2:
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_8c1fe060_11c,r8
    mov	#8,r1
    mov.l	r1,@r8
    mov.l	.LFUN_8c1fe060_120,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1fe060_124,r1
    mov	#10,r4
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#72,r1
    mul.l	r1,r2
    sts	macl,r6
    mov.l	.LFUN_8c1fe060_104,r1
    mov.l	.LFUN_8c1fe060_128,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fe060_12c,r1
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1fe060_f4:
    .short	0x0aa0
    nop
.LFUN_8c1fe060_f8:
    .long	_DAT_8c31bf90
.LFUN_8c1fe060_fc:
    .long	_DAT_8c31b4dc
.LFUN_8c1fe060_100:
    .long	_DAT_8c31bf94
.LFUN_8c1fe060_104:
    .long	_memset
.LFUN_8c1fe060_108:
    .long	_DAT_8c31b4f0
.LFUN_8c1fe060_10c:
    .long	FUN_8c1fe000
.LFUN_8c1fe060_110:
    .long	_DAT_8c2c2be4
.LFUN_8c1fe060_114:
    .long	FUN_8c1fdf00
.LFUN_8c1fe060_118:
    .long	FUN_8c1fe1a0
.LFUN_8c1fe060_11c:
    .long	_DAT_8c2c2bdc
.LFUN_8c1fe060_120:
    .long	_DAT_8c2c2be0
.LFUN_8c1fe060_124:
    .long	FUN_8c206900
.LFUN_8c1fe060_128:
    .long	_DAT_8c2c299c
.LFUN_8c1fe060_12c:
    .long	FUN_8c206f00
    .balign 32
    .size FUN_8c1fe060,.-FUN_8c1fe060
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fe1a0,"ax",@progbits
    .align 5
    .global FUN_8c1fe1a0
    .type FUN_8c1fe1a0,@function
FUN_8c1fe1a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    cmp/eq	#33,r0
    bt	.LFUN_8c1fe1a0_60
    mov	#33,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c1fe1a0_20
    cmp/eq	#15,r0
    bt	.LFUN_8c1fe1a0_40
    bra	.LFUN_8c1fe1a0_c0
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1fe1a0_20:
    cmp/eq	#65,r0
    bt	.LFUN_8c1fe1a0_80
    cmp/eq	#122,r0
    bt	.LFUN_8c1fe1a0_a0
    bra	.LFUN_8c1fe1a0_c0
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
.LFUN_8c1fe1a0_40:
    mov.l	.LFUN_8c1fe1a0_d4,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.l	r1,@(4,r2)
    bra	.LFUN_8c1fe1a0_c6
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
.LFUN_8c1fe1a0_60:
    mov.l	.LFUN_8c1fe1a0_d4,r1
    mov.l	@r1,r2
    mov	#1,r1
    mov.l	r1,@(4,r2)
    bra	.LFUN_8c1fe1a0_c6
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
.LFUN_8c1fe1a0_80:
    mov.l	.LFUN_8c1fe1a0_d4,r1
    mov.l	@r1,r2
    mov	#2,r1
    mov.l	r1,@(4,r2)
    bra	.LFUN_8c1fe1a0_c6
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
.LFUN_8c1fe1a0_a0:
    mov.l	.LFUN_8c1fe1a0_d4,r1
    mov.l	@r1,r2
    mov	#3,r1
    mov.l	r1,@(4,r2)
    bra	.LFUN_8c1fe1a0_c6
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
.LFUN_8c1fe1a0_c0:
    mov.w	.LFUN_8c1fe1a0_d0,r0
    bra	.LFUN_8c1fe1a0_c8
    nop
.LFUN_8c1fe1a0_c6:
    mov	#0,r0
.LFUN_8c1fe1a0_c8:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fe1a0_d0:
    .short	0xff00
    nop
.LFUN_8c1fe1a0_d4:
    .long	_DAT_8c31bf90
    .balign 32
    .size FUN_8c1fe1a0,.-FUN_8c1fe1a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fe6a0,"ax",@progbits
    .align 5
    .global FUN_8c1fe6a0
    .type FUN_8c1fe6a0,@function
FUN_8c1fe6a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fe6a0_24,r6
    mov.l	.LFUN_8c1fe6a0_28,r1
    mov.l	.LFUN_8c1fe6a0_2c,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fe6a0_30,r1
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fe6a0_24:
    .short	0x0aa0
    nop
.LFUN_8c1fe6a0_28:
    .long	_memset
.LFUN_8c1fe6a0_2c:
    .long	_DAT_8c31b4f0
.LFUN_8c1fe6a0_30:
    .long	FUN_8c208120
    .balign 32
    .size FUN_8c1fe6a0,.-FUN_8c1fe6a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1feb00,"ax",@progbits
    .align 5
    .global FUN_8c1feb00
    .type FUN_8c1feb00,@function
FUN_8c1feb00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1feb00_46,r3
    mul.l	r3,r4
    sts	macl,r1
    mov.l	.LFUN_8c1feb00_4c,r2
    mov	r1,r7
    add	r2,r7
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1feb00_3c
    mov	r7,r1
    add	#9,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    add	#2,r1
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    mov	#0,r1
    mov.l	r1,@(4,r7)
    mov	#0,r0
    bra	.LFUN_8c1feb00_3e
    nop
.LFUN_8c1feb00_3c:
    mov.w	.LFUN_8c1feb00_48,r0
.LFUN_8c1feb00_3e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1feb00_46:
    .short	0x0154
.LFUN_8c1feb00_48:
    .short	0xff01
    nop
.LFUN_8c1feb00_4c:
    .long	_DAT_8c31b4f0
    .balign 32
    .size FUN_8c1feb00,.-FUN_8c1feb00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c200a80,"ax",@progbits
    .align 5
    .global FUN_8c200a80
    .type FUN_8c200a80,@function
FUN_8c200a80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-48,r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r8
    mov.l	.LFUN_8c200a80_a4,r1
    mov	r14,r6
    jsr	@r1
    nop
    mov	r0,r12
    cmp/pz	r12
    bt	.LFUN_8c200a80_2c
    mov.w	.LFUN_8c200a80_a2,r0
    bra	.LFUN_8c200a80_8a
    nop
.LFUN_8c200a80_2c:
    mov.l	.LFUN_8c200a80_a8,r1
    mov	r11,r4
    mov	r12,r5
    jsr	@r1
    nop
    mov.l	r0,@(44,r14)
    mov.l	.LFUN_8c200a80_ac,r1
    mov	r11,r4
    mov	r8,r5
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c200a80_72
    mov.l	@(12,r14),r9
    mov	#0,r10
    mov.l	@(40,r14),r1
    cmp/ge	r1,r10
    bt	.LFUN_8c200a80_72
    mov.l	.LFUN_8c200a80_b0,r13
.LFUN_8c200a80_52:
    mov	r11,r4
    mov	r9,r5
    mov.l	.LFUN_8c200a80_b4,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov	r11,r4
    mov	r9,r5
    mov.l	.LFUN_8c200a80_b8,r6
    jsr	@r13
    nop
    mov	r8,r9
    add	#1,r10
    mov.l	@(40,r14),r1
    cmp/ge	r1,r10
    bf	.LFUN_8c200a80_52
.LFUN_8c200a80_72:
    mov	#32,r6
    mov.l	.LFUN_8c200a80_bc,r1
    mov.l	@(44,r14),r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c200a80_c0,r1
    mov	r11,r4
    mov	r12,r5
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_8c200a80_8a:
    add	#48,r14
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
.LFUN_8c200a80_a2:
    .short	0xff05
.LFUN_8c200a80_a4:
    .long	FUN_8c202160
.LFUN_8c200a80_a8:
    .long	FUN_8c203bc0
.LFUN_8c200a80_ac:
    .long	FUN_8c202ae0
.LFUN_8c200a80_b0:
    .long	FUN_8c203a40
.LFUN_8c200a80_b4:
    .long	FUN_8c203a80
.LFUN_8c200a80_b8:
    .long	0x0000fffc
.LFUN_8c200a80_bc:
    .long	_memset
.LFUN_8c200a80_c0:
    .long	FUN_8c202a00
    .balign 32
    .size FUN_8c200a80,.-FUN_8c200a80
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fd860,"ax",@progbits
    .align 5
    .global FUN_8c1fd860
    .type FUN_8c1fd860,@function
FUN_8c1fd860:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r1
    mov	#7,r3
    mov.w	.LFUN_8c1fd860_20,r7
    mov.l	.LFUN_8c1fd860_24,r2
.LFUN_8c1fd860_c:
    mul.l	r7,r1
    sts	macl,r0
    mov.l	r4,@(r0,r2)
    add	#1,r1
    cmp/gt	r3,r1
    bf	.LFUN_8c1fd860_c
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd860_20:
    .short	0x0080
    nop
.LFUN_8c1fd860_24:
    .long	_DAT_8c315130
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
    mov	#0,r1
    mov	#7,r3
    mov.w	.LFUN_8c1fd860_60,r7
    mov.l	.LFUN_8c1fd860_64,r2
.LFUN_8c1fd860_4c:
    mul.l	r7,r1
    sts	macl,r0
    mov.l	r4,@(r0,r2)
    add	#1,r1
    cmp/gt	r3,r1
    bf	.LFUN_8c1fd860_4c
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd860_60:
    .short	0x0080
    nop
.LFUN_8c1fd860_64:
    .long	_DAT_8c315134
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
    mov	#0,r1
    mov	#7,r3
    mov.w	.LFUN_8c1fd860_a0,r7
    mov.l	.LFUN_8c1fd860_a4,r2
.LFUN_8c1fd860_8c:
    mul.l	r7,r1
    sts	macl,r0
    mov.l	r4,@(r0,r2)
    add	#1,r1
    cmp/gt	r3,r1
    bf	.LFUN_8c1fd860_8c
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd860_a0:
    .short	0x0080
    nop
.LFUN_8c1fd860_a4:
    .long	_DAT_8c315138
    .balign 32
    .size FUN_8c1fd860,.-FUN_8c1fd860
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fd960,"ax",@progbits
    .align 5
    .global FUN_8c1fd960
    .type FUN_8c1fd960,@function
FUN_8c1fd960:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(8,r14),r3
    mov.l	@(12,r14),r0
    mov.l	@(16,r14),r8
    mov.w	.LFUN_8c1fd960_30,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_8c1fd960_34,r2
    add	r2,r1
    mov.l	r5,@(20,r1)
    mov.l	r6,@(24,r1)
    mov.l	r7,@(28,r1)
    mov.l	r3,@(32,r1)
    mov.l	r0,@(36,r1)
    mov.l	r8,@(40,r1)
    mov	#1,r2
    mov.l	r2,@(4,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1fd960_30:
    .short	0x0080
    nop
.LFUN_8c1fd960_34:
    .long	_DAT_8c3150bc
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fd960_64,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c1fd960_68,r1
    mov	#0,r0
    mov	#31,r3
    add	r1,r2
.LFUN_8c1fd960_52:
    mov.b	@(r0,r5),r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1fd960_52
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd960_64:
    .short	0x0080
    nop
.LFUN_8c1fd960_68:
    .long	_DAT_8c315108
    .balign 32
    .size FUN_8c1fd960,.-FUN_8c1fd960
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fdf00,"ax",@progbits
    .align 5
    .global FUN_8c1fdf00
    .type FUN_8c1fdf00,@function
FUN_8c1fdf00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-20,r15
    mov	r15,r14
    mov	r4,r0
    mov.l	r5,@r14
    mov.l	.LFUN_8c1fdf00_1e8,r8
    cmp/eq	#33,r0
    bt	.LFUN_8c1fdf00_80
    mov	#33,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c1fdf00_40
    cmp/eq	#15,r0
    bt	.LFUN_8c1fdf00_60
    bra	.LFUN_8c1fdf00_e0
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
.LFUN_8c1fdf00_40:
    cmp/eq	#65,r0
    bt	.LFUN_8c1fdf00_a0
    cmp/eq	#122,r0
    bt	.LFUN_8c1fdf00_c0
    bra	.LFUN_8c1fdf00_e0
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
.LFUN_8c1fdf00_60:
    mov.l	.LFUN_8c1fdf00_1ec,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c1fdf00_1f0,r1
    mov.l	@r1,r13
    mov.l	.LFUN_8c1fdf00_1f4,r1
    mov.l	@r1,r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c1fdf00_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1fdf00_80:
    mov.l	.LFUN_8c1fdf00_1ec,r1
    mov.l	@r1,r2
    mov	#1,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c1fdf00_1f0,r1
    mov.l	@(4,r1),r13
    mov.l	.LFUN_8c1fdf00_1f4,r1
    mov.l	@(4,r1),r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c1fdf00_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1fdf00_a0:
    mov.l	.LFUN_8c1fdf00_1ec,r1
    mov.l	@r1,r2
    mov	#2,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c1fdf00_1f0,r1
    mov.l	@(8,r1),r13
    mov.l	.LFUN_8c1fdf00_1f4,r1
    mov.l	@(8,r1),r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c1fdf00_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1fdf00_c0:
    mov.l	.LFUN_8c1fdf00_1ec,r1
    mov.l	@r1,r2
    mov	#3,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c1fdf00_1f0,r1
    mov.l	@(12,r1),r13
    mov.l	.LFUN_8c1fdf00_1f4,r1
    mov.l	@(12,r1),r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_8c1fdf00_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1fdf00_e0:
    mov.w	.LFUN_8c1fdf00_1e0,r0
    bra	.LFUN_8c1fdf00_1c8
    nop
.LFUN_8c1fdf00_e6:
    mov	r6,r9
    mov	r0,r1
    shll8	r1
    add	r1,r1
    add	#32,r1
    mov.l	r1,@(4,r14)
    mov	#0,r12
    mov	#1,r1
    mov.l	r1,@(12,r14)
    mov	#0,r11
    mov	r13,r1
    add	#1,r1
    shll8	r1
    add	r1,r1
    add	#32,r1
    mov.l	r1,@(16,r14)
    mov.l	.LFUN_8c1fdf00_1f8,r10
.LFUN_8c1fdf00_108:
    mov.l	@(12,r14),r2
    mov.l	@r14,r3
    tst	r3,r2
    bt	.LFUN_8c1fdf00_1b4
.LFUN_8c1fdf00_110:
    mov	r8,r2
    add	#2,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov.w	r12,@r8
    mov	#76,r1
    mul.l	r1,r12
    sts	macl,r1
    mov.l	.LFUN_8c1fdf00_1fc,r2
    add	r2,r1
    mov.l	r1,@(28,r8)
    mov	r8,r1
    add	#10,r1
    mov.b	r11,@r1
    add	#1,r1
    mov.b	r11,@r1
    add	#1,r1
    mov.b	r11,@r1
    mov.l	r9,@(44,r8)
    mov	r9,r1
    add	#32,r1
    mov.l	r1,@(32,r8)
    mov.w	.LFUN_8c1fdf00_1e2,r1
    add	r9,r1
    mov.l	r1,@(36,r8)
    mov.l	@(16,r14),r1
    add	r9,r1
    mov.l	r1,@(40,r8)
    mov	r8,r1
    add	#8,r1
    mov.b	r11,@r1
    add	#1,r1
    mov.b	r11,@r1
    mov	r8,r2
    add	#14,r2
    mov	#1,r1
    mov.w	r1,@r2
    mov	r8,r1
    add	#16,r1
    mov.w	r13,@r1
    add	#2,r1
    mov	#8,r0
    mov.w	@(r0,r14),r2
    mov.w	r2,@r1
    mov	r8,r2
    add	#20,r2
    mov	#32,r1
    mov.w	r1,@r2
    add	#36,r2
    mov	#0,r1
    mov.l	r1,@(56,r8)
    mov.l	r1,@(4,r2)
    mov.l	r1,@(8,r2)
    mov.l	r1,@(12,r2)
    mov	r8,r4
    add	#72,r4
    mov	#0,r5
    mov.w	.LFUN_8c1fdf00_1e4,r6
    jsr	@r10
    nop
    mov.l	@(44,r8),r4
    mov	#71,r5
    mov	#32,r6
    jsr	@r10
    nop
    mov.l	@(32,r8),r4
    mov	#83,r5
    mov	#32,r6
    jsr	@r10
    nop
    mov.l	@(36,r8),r4
    mov	#70,r5
    mov	#32,r6
    jsr	@r10
    nop
    mov.l	@(40,r8),r4
    mov	#68,r5
    mov	#32,r6
    jsr	@r10
    nop
    mov.l	@(4,r14),r3
    add	r3,r9
.LFUN_8c1fdf00_1b4:
    add	#1,r12
    mov.l	@(12,r14),r1
    add	r1,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_8c1fdf00_1e6,r1
    add	r1,r8
    mov	#7,r1
    cmp/gt	r1,r12
    bf	.LFUN_8c1fdf00_108
    mov	#0,r0
.LFUN_8c1fdf00_1c8:
    add	#20,r14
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
.LFUN_8c1fdf00_1e0:
    .short	0xff00
.LFUN_8c1fdf00_1e2:
    .short	0x0220
.LFUN_8c1fdf00_1e4:
    .short	0x0100
.LFUN_8c1fdf00_1e6:
    .short	0x0154
.LFUN_8c1fdf00_1e8:
    .long	_DAT_8c31b4f0
.LFUN_8c1fdf00_1ec:
    .long	_DAT_8c31bf90
.LFUN_8c1fdf00_1f0:
    .long	_DAT_8c26115c
.LFUN_8c1fdf00_1f4:
    .long	_DAT_8c26116c
.LFUN_8c1fdf00_1f8:
    .long	_memset
.LFUN_8c1fdf00_1fc:
    .long	_DAT_8c2c273c
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.w	.LFUN_8c1fdf00_23c,r6
    mul.l	r6,r9
    sts	macl,r8
    mov.l	.LFUN_8c1fdf00_240,r1
    add	r1,r8
    mov.l	.LFUN_8c1fdf00_244,r1
    mov	r8,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	#76,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.LFUN_8c1fdf00_248,r2
    add	r2,r1
    mov.l	r1,@(28,r8)
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1fdf00_23c:
    .short	0x0154
    nop
.LFUN_8c1fdf00_240:
    .long	_DAT_8c31b4f0
.LFUN_8c1fdf00_244:
    .long	_memset
.LFUN_8c1fdf00_248:
    .long	_DAT_8c2c273c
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
    mov.l	.LFUN_8c1fdf00_3fc,r1
    mov.l	@r1,r1
    mov.l	@(8,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1fdf00_28e
    tst	r5,r5
    bt	.LFUN_8c1fdf00_28e
    mov.w	.LFUN_8c1fdf00_3f2,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c1fdf00_400,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(4,r10),r2
    mov	#3,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c1fdf00_292
.LFUN_8c1fdf00_28e:
    bra	.LFUN_8c1fdf00_3e0
    nop
.LFUN_8c1fdf00_292:
    mova	.LFUN_8c1fdf00_29c,r0
    mov.b	@(r0,r2),r1
    braf	r1
    nop
    nop
.LFUN_8c1fdf00_29c:
    .long	0x66462606
    .long	0x6312d158
    .long	0x6712d158
    .long	0x0009a02e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5311d150
    .long	0x5711d150
    .long	0x0009a01e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5312d148
    .long	0x5712d148
    .long	0x0009a00e
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5313d140
    .long	0x5713d140
.LFUN_8c1fdf00_308:
    mov	r3,r1
    add	r7,r1
    add	#1,r1
    shll8	r1
    add	r1,r1
    add	#32,r1
    cmp/gt	r6,r1
    bt	.LFUN_8c1fdf00_3e0
    mov	r10,r2
    add	#2,r2
    mov	#1,r1
    mov.b	r1,@r2
.LFUN_8c1fdf00_320:
    mov.w	r4,@r10
    mov	#76,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_8c1fdf00_40c,r2
    add	r2,r1
    mov.l	r1,@(28,r10)
    mov	r10,r1
    add	#10,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    mov.l	r5,@(44,r10)
    mov	r5,r1
    add	#32,r1
    mov.l	r1,@(32,r10)
    mov.w	.LFUN_8c1fdf00_3f4,r1
    add	r5,r1
    mov.l	r1,@(36,r10)
    mov	r3,r1
    add	#1,r1
    shll8	r1
    add	r1,r1
    add	#32,r1
    add	r5,r1
    mov.l	r1,@(40,r10)
    mov	r10,r1
    add	#14,r1
    mov	#1,r9
    mov.w	r9,@r1
    add	#2,r1
    mov.w	r3,@r1
    add	#2,r1
    mov.w	r7,@r1
    mov	r10,r2
    add	#20,r2
    mov	#32,r1
    mov.w	r1,@r2
    add	#36,r2
    mov	#0,r1
    mov.l	r1,@(56,r10)
    mov.l	r1,@(4,r2)
    mov.l	r1,@(8,r2)
    mov.l	r1,@(12,r2)
    mov.w	.LFUN_8c1fdf00_3f6,r6
    mov.l	.LFUN_8c1fdf00_410,r8
    mov	r10,r4
    add	#72,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov.l	@(44,r10),r4
    mov	#71,r5
    mov	#32,r6
    jsr	@r8
    nop
    mov.l	@(32,r10),r4
    mov	#83,r5
    mov	#32,r6
    jsr	@r8
    nop
    mov.l	@(36,r10),r4
    mov	#70,r5
    mov	#32,r6
    jsr	@r8
    nop
    mov.l	@(40,r10),r4
    mov	#68,r5
    mov	#32,r6
    jsr	@r8
    nop
    mov.l	@(28,r10),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(48,r2)
    mov	r10,r1
    add	#8,r1
    mov.b	r9,@r1
    add	#1,r1
    mov.b	r9,@r1
    mov	#0,r0
    bra	.LFUN_8c1fdf00_3e2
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
.LFUN_8c1fdf00_3e0:
    mov.w	.LFUN_8c1fdf00_3f8,r0
.LFUN_8c1fdf00_3e2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1fdf00_3f2:
    .short	0x0154
.LFUN_8c1fdf00_3f4:
    .short	0x0220
.LFUN_8c1fdf00_3f6:
    .short	0x0100
.LFUN_8c1fdf00_3f8:
    .short	0xff00
    nop
.LFUN_8c1fdf00_3fc:
    .long	_DAT_8c31bf90
.LFUN_8c1fdf00_400:
    .long	_DAT_8c31b4f0
.LFUN_8c1fdf00_404:
    .long	_DAT_8c26115c
.LFUN_8c1fdf00_408:
    .long	_DAT_8c26116c
.LFUN_8c1fdf00_40c:
    .long	_DAT_8c2c273c
.LFUN_8c1fdf00_410:
    .long	_memset
    .balign 32
    .size FUN_8c1fdf00,.-FUN_8c1fdf00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1fd300,"ax",@progbits
    .align 5
    .global FUN_8c1fd300
    .type FUN_8c1fd300,@function
FUN_8c1fd300:
.LFUN_8c1fd300_0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fd300_50,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fd300_40
    add	#-12,r15
    mov.l	r0,@r15
    mov.l	r0,@(4,r15)
    mov.l	r0,@(8,r15)
    mov.l	.LFUN_8c1fd300_54,r1
    mov	r8,r4
    mov	r8,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fd300_58,r1
    mov	r8,r4
    mov	#1,r5
    jsr	@r1
    nop
    mov	#0,r0
    bra	.LFUN_8c1fd300_42
    nop
    nop
    nop
    nop
.LFUN_8c1fd300_40:
    mov	#-1,r0
.LFUN_8c1fd300_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fd300_50:
    .long	FUN_8c1fdca0
.LFUN_8c1fd300_54:
    .long	FUN_8c1fd960
.LFUN_8c1fd300_58:
    .long	FUN_8c1fdcc0
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fd300_b0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fd300_a0
    add	#-12,r15
    mov.l	r0,@r15
    mov.l	r0,@(4,r15)
    mov.l	r0,@(8,r15)
    mov.l	.LFUN_8c1fd300_b4,r1
    mov	r8,r4
    mov	r8,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fd300_b8,r1
    mov	r8,r4
    mov	#18,r5
    jsr	@r1
    nop
    mov	#0,r0
    bra	.LFUN_8c1fd300_a2
    nop
    nop
    nop
    nop
.LFUN_8c1fd300_a0:
    mov	#-1,r0
.LFUN_8c1fd300_a2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fd300_b0:
    .long	FUN_8c1fdca0
.LFUN_8c1fd300_b4:
    .long	FUN_8c1fd960
.LFUN_8c1fd300_b8:
    .long	FUN_8c1fdcc0
    nop
    nop
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd300_d8,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1fd300_d8:
    .long	.LFUN_8c1fd300_0
.LFUN_8c1fd300_dc:
    .long	0x00090009
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fd300_110,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fd300_100
    mov.l	.LFUN_8c1fd300_114,r1
    mov	r8,r4
    jsr	@r1
    nop
    bra	.LFUN_8c1fd300_102
    nop
.LFUN_8c1fd300_100:
    mov	#-1,r0
.LFUN_8c1fd300_102:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fd300_110:
    .long	FUN_8c1fdca0
.LFUN_8c1fd300_114:
    .long	FUN_8c1feb00
    .balign 32
    .size FUN_8c1fd300,.-FUN_8c1fd300
#endif

#endif
