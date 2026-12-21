#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6fe0,"ax",@progbits
    .align 5
    .global FUN_8c1f6fe0
    .type FUN_8c1f6fe0,@function
FUN_8c1f6fe0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    shlr8	r0
    shlr2	r0
    mov.l	.LFUN_8c1f6fe0_28,r1
    and	r1,r0
    mov.l	.LFUN_8c1f6fe0_2c,r1
    tst	r1,r4
    bt	.LFUN_8c1f6fe0_16
    or	#240,r0
.LFUN_8c1f6fe0_16:
    mov.l	.LFUN_8c1f6fe0_30,r1
    tst	r1,r4
    bt	.LFUN_8c1f6fe0_1e
    or	#15,r0
.LFUN_8c1f6fe0_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6fe0_28:
    .long	0x003fff00
.LFUN_8c1f6fe0_2c:
    .long	0x00020000
.LFUN_8c1f6fe0_30:
    .long	0x00010000
    .balign 32
    .size FUN_8c1f6fe0,.-FUN_8c1f6fe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f7620,"ax",@progbits
    .align 5
    .global FUN_8c1f7620
    .type FUN_8c1f7620,@function
FUN_8c1f7620:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    shlr8	r0
    shlr2	r0
    mov.l	.LFUN_8c1f7620_28,r1
    and	r1,r0
    mov.l	.LFUN_8c1f7620_2c,r1
    tst	r1,r4
    bt	.LFUN_8c1f7620_16
    or	#240,r0
.LFUN_8c1f7620_16:
    mov.l	.LFUN_8c1f7620_30,r1
    tst	r1,r4
    bt	.LFUN_8c1f7620_1e
    or	#15,r0
.LFUN_8c1f7620_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f7620_28:
    .long	0x003fff00
.LFUN_8c1f7620_2c:
    .long	0x00020000
.LFUN_8c1f7620_30:
    .long	0x00010000
    .balign 32
    .size FUN_8c1f7620,.-FUN_8c1f7620
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f7020,"ax",@progbits
    .align 5
    .global FUN_8c1f7020
    .type FUN_8c1f7020,@function
FUN_8c1f7020:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r8
    mov.l	@r5,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f7020_28
    mov	r14,r4
    mov.l	.LFUN_8c1f7020_78,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c1f7020_28
    mov	#0,r1
    mov.l	r1,@(4,r8)
    bra	.LFUN_8c1f7020_66
    nop
.LFUN_8c1f7020_28:
    mov.l	.LFUN_8c1f7020_7c,r1
    mov	#5,r4
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c1f7020_60
    mov.l	.LFUN_8c1f7020_80,r1
    mov.l	@r14,r4
    jsr	@r1
    nop
    mov.l	r0,@(4,r8)
    bra	.LFUN_8c1f7020_64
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
    nop
    nop
.LFUN_8c1f7020_60:
    mov.l	@r14,r1
    mov.l	r1,@(4,r8)
.LFUN_8c1f7020_64:
    mov.l	@(4,r8),r1
.LFUN_8c1f7020_66:
    mov.l	r1,@r8
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7020_78:
    .long	FUN_8c1f2d40
.LFUN_8c1f7020_7c:
    .long	FUN_8c1f3260
.LFUN_8c1f7020_80:
    .long	FUN_8c1f6fe0
    .balign 32
    .size FUN_8c1f7020,.-FUN_8c1f7020
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f70c0,"ax",@progbits
    .align 5
    .global FUN_8c1f70c0
    .type FUN_8c1f70c0,@function
FUN_8c1f70c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r8
    mov	r6,r0
    mov	r7,r10
    tst	r8,r8
    bf	.LFUN_8c1f70c0_40
    mov.l	.LFUN_8c1f70c0_fc,r1
    jsr	@r1
    nop
    bra	.LFUN_8c1f70c0_e8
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
    nop
.LFUN_8c1f70c0_40:
    tst	r0,r0
    bf	.LFUN_8c1f70c0_4c
    mov.l	.LFUN_8c1f70c0_100,r1
    mov	r11,r4
    jsr	@r1
    nop
.LFUN_8c1f70c0_4c:
    mov	r0,r9
    tst	r10,r10
    bf	.LFUN_8c1f70c0_5c
    mov.l	.LFUN_8c1f70c0_104,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r10
.LFUN_8c1f70c0_5c:
    mov.l	r10,@(48,r8)
    mov.l	@(8,r8),r1
    mov.l	r1,@(44,r8)
    mov.l	@r10,r0
    tst	#33,r0
    bt	.LFUN_8c1f70c0_a0
    mov	r9,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f70c0_a0
    mov	r9,r1
    add	#4,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c1f70c0_a0
    mov.l	.LFUN_8c1f70c0_108,r1
    mov	r8,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	@(8,r9),r5
    mov.l	.LFUN_8c1f70c0_10c,r1
    mov	r8,r4
    mov	r11,r6
    jsr	@r1
    nop
    bra	.LFUN_8c1f70c0_a8
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f70c0_a0:
    mov.l	.LFUN_8c1f70c0_110,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c1f70c0_a8:
    mov.l	@(8,r8),r7
    not	r7,r2
    mov.l	r2,@(12,r8)
    mov.l	.LFUN_8c1f70c0_114,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f70c0_ca
    mov.l	@(44,r8),r1
    mov	r7,r3
    xor	r1,r3
    mov	r3,r1
    and	r7,r1
    mov.l	r1,@(16,r8)
    mov	r3,r1
    and	r2,r1
    bra	.LFUN_8c1f70c0_de
    nop
.LFUN_8c1f70c0_ca:
    mov.l	@(8,r8),r2
    mov.l	@(44,r8),r1
    mov	r2,r3
    xor	r1,r3
    not	r3,r3
    mov	r3,r1
    or	r2,r1
    mov.l	r1,@(16,r8)
    mov.l	@(12,r8),r1
    or	r3,r1
.LFUN_8c1f70c0_de:
    mov.l	r1,@(20,r8)
    mov	r10,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
    mov	r8,r0
.LFUN_8c1f70c0_e8:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f70c0_fc:
    .long	_pdGetPeripheral
.LFUN_8c1f70c0_100:
    .long	_kdGetDevice
.LFUN_8c1f70c0_104:
    .long	FUN_8c1f2860_jp
.LFUN_8c1f70c0_108:
    .long	FUN_8c1f7020
.LFUN_8c1f70c0_10c:
    .long	FUN_8c1f6e20
.LFUN_8c1f70c0_110:
    .long	FUN_8c1f6da0
.LFUN_8c1f70c0_114:
    .long	_DAT_8c30fa10
    .balign 32, 0
    .size FUN_8c1f70c0,.-FUN_8c1f70c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f71e0,"ax",@progbits
    .align 5
    .global FUN_8c1f71e0
    .type FUN_8c1f71e0,@function
FUN_8c1f71e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r8
    mov	r6,r9
    mov.l	.LFUN_8c1f71e0_b0,r1
    mov.l	r4,@r1
    mov.l	.LFUN_8c1f71e0_b4,r11
    mov	#0,r2
    mov.l	r2,@r11
    mov.l	.LFUN_8c1f71e0_b8,r1
    mov	#1,r10
    mov.l	r10,@r1
    mov.l	.LFUN_8c1f71e0_bc,r1
    mov.l	r2,@r1
    mov.w	.LFUN_8c1f71e0_ae,r6
    mov.l	.LFUN_8c1f71e0_c0,r1
    mov.l	.LFUN_8c1f71e0_c4,r4
    mov	#0,r5
    jsr	@r1
    nop
    tst	r9,r9
    bt	.LFUN_8c1f71e0_4a
    tst	r8,r8
    bt	.LFUN_8c1f71e0_4a
    mov.l	r10,@r11
    mov.l	.LFUN_8c1f71e0_c8,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
.LFUN_8c1f71e0_4a:
    mov	#0,r8
    mov.l	.LFUN_8c1f71e0_c4,r11
    mov	#52,r10
    mov.l	.LFUN_8c1f71e0_cc,r13
    mov.l	.LFUN_8c1f71e0_d0,r12
    mov	#0,r9
.LFUN_8c1f71e0_56:
    mov	r8,r4
    mov.l	.LFUN_8c1f71e0_d4,r1
    jsr	@r1
    nop
    mov	r0,r2
    mul.l	r10,r8
    sts	macl,r0
    mov	r11,r1
    add	#48,r1
    mov.l	r2,@(r0,r1)
    sts	macl,r4
    add	r11,r4
    jsr	@r13
    nop
    mov	r8,r0
    shll2	r0
    mov.l	r9,@(r0,r12)
    mov.l	.LFUN_8c1f71e0_d8,r1
    mov	r1,r0
    mov.b	r9,@(r0,r8)
    mov.l	.LFUN_8c1f71e0_dc,r1
    mov	r1,r0
    mov.b	r9,@(r0,r8)
    add	#1,r8
    mov	#23,r1
    cmp/gt	r1,r8
    bf	.LFUN_8c1f71e0_56
    mov.l	.LFUN_8c1f71e0_e0,r2
    mov	#-64,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c1f71e0_e4,r2
    mov	#-96,r1
    mov.b	r1,@r2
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
.LFUN_8c1f71e0_ae:
    .short	0x04e0
.LFUN_8c1f71e0_b0:
    .long	_DAT_8c30fa10
.LFUN_8c1f71e0_b4:
    .long	_DAT_8c30f4c4
.LFUN_8c1f71e0_b8:
    .long	_DAT_8c30fa0c
.LFUN_8c1f71e0_bc:
    .long	_DAT_8c30fa10+4
.LFUN_8c1f71e0_c0:
    .long	_memset
.LFUN_8c1f71e0_c4:
    .long	_DAT_8c30f528
.LFUN_8c1f71e0_c8:
    .long	FUN_8c1f2120
.LFUN_8c1f71e0_cc:
    .long	FUN_8c1f73e0
.LFUN_8c1f71e0_d0:
    .long	_DAT_8c30f4c8
.LFUN_8c1f71e0_d4:
    .long	FUN_8c1f2860_jp
.LFUN_8c1f71e0_d8:
    .long	_DAT_8c2be2f4
.LFUN_8c1f71e0_dc:
    .long	_DAT_8c2be30c
.LFUN_8c1f71e0_e0:
    .long	_DAT_8c30fa09
.LFUN_8c1f71e0_e4:
    .long	_DAT_8c30fa08
    .balign 32
    .size FUN_8c1f71e0,.-FUN_8c1f71e0
#endif

#endif
