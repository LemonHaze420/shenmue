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
    .section .text.pdGetPeripheralDirect,"ax",@progbits
    .align 5
    .global _pdGetPeripheralDirect
    .type _pdGetPeripheralDirect,@function
_pdGetPeripheralDirect:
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
    bf	.L_pdGetPeripheralDirect_40
    mov.l	.L_pdGetPeripheralDirect_fc,r1
    jsr	@r1
    nop
    bra	.L_pdGetPeripheralDirect_e8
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
.L_pdGetPeripheralDirect_40:
    tst	r0,r0
    bf	.L_pdGetPeripheralDirect_4c
    mov.l	.L_pdGetPeripheralDirect_100,r1
    mov	r11,r4
    jsr	@r1
    nop
.L_pdGetPeripheralDirect_4c:
    mov	r0,r9
    tst	r10,r10
    bf	.L_pdGetPeripheralDirect_5c
    mov.l	.L_pdGetPeripheralDirect_104,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r10
.L_pdGetPeripheralDirect_5c:
    mov.l	r10,@(48,r8)
    mov.l	@(8,r8),r1
    mov.l	r1,@(44,r8)
    mov.l	@r10,r0
    tst	#33,r0
    bt	.L_pdGetPeripheralDirect_a0
    mov	r9,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.L_pdGetPeripheralDirect_a0
    mov	r9,r1
    add	#4,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.L_pdGetPeripheralDirect_a0
    mov.l	.L_pdGetPeripheralDirect_108,r1
    mov	r8,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	@(8,r9),r5
    mov.l	.L_pdGetPeripheralDirect_10c,r1
    mov	r8,r4
    mov	r11,r6
    jsr	@r1
    nop
    bra	.L_pdGetPeripheralDirect_a8
    nop
    nop
    nop
    nop
    nop
.L_pdGetPeripheralDirect_a0:
    mov.l	.L_pdGetPeripheralDirect_110,r1
    mov	r8,r4
    jsr	@r1
    nop
.L_pdGetPeripheralDirect_a8:
    mov.l	@(8,r8),r7
    not	r7,r2
    mov.l	r2,@(12,r8)
    mov.l	.L_pdGetPeripheralDirect_114,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.L_pdGetPeripheralDirect_ca
    mov.l	@(44,r8),r1
    mov	r7,r3
    xor	r1,r3
    mov	r3,r1
    and	r7,r1
    mov.l	r1,@(16,r8)
    mov	r3,r1
    and	r2,r1
    bra	.L_pdGetPeripheralDirect_de
    nop
.L_pdGetPeripheralDirect_ca:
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
.L_pdGetPeripheralDirect_de:
    mov.l	r1,@(20,r8)
    mov	r10,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
    mov	r8,r0
.L_pdGetPeripheralDirect_e8:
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
.L_pdGetPeripheralDirect_fc:
    .long	_pdGetPeripheral
.L_pdGetPeripheralDirect_100:
    .long	_kdGetDevice
.L_pdGetPeripheralDirect_104:
    .long	FUN_8c1f2860_jp
.L_pdGetPeripheralDirect_108:
    .long	FUN_8c1f7020
.L_pdGetPeripheralDirect_10c:
    .long	FUN_8c1f6e20
.L_pdGetPeripheralDirect_110:
    .long	FUN_8c1f6da0
.L_pdGetPeripheralDirect_114:
    .long	_DAT_8c30fa10
    .balign 32, 0
    .size _pdGetPeripheralDirect,.-_pdGetPeripheralDirect
#endif

#endif
