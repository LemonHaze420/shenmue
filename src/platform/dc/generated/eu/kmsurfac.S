#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c207720,"ax",@progbits
    .align 5
    .global FUN_8c207720
    .type FUN_8c207720,@function
FUN_8c207720:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207720_5c,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r8
    mov.l	.LFUN_8c207720_60,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c207720_64,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.b	@r9,r1
    tst	r1,r1
    bt	.LFUN_8c207720_48
    mov.l	.LFUN_8c207720_68,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c207720_48
    mov.l	@r10,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c207720_48
    mov	#1,r0
    bra	.LFUN_8c207720_4a
    nop
.LFUN_8c207720_48:
    mov	#0,r0
.LFUN_8c207720_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c207720_5c:
    .long	_DAT_8c2394fc
.LFUN_8c207720_60:
    .long	_kdGetDevice
.LFUN_8c207720_64:
    .long	FUN_8c1f3a60_eu
.LFUN_8c207720_68:
    .long	FUN_8c1f3ec0_eu
    .balign 32
    .size FUN_8c207720,.-FUN_8c207720
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c208440,"ax",@progbits
    .align 5
    .global FUN_8c208440
    .type FUN_8c208440,@function
FUN_8c208440:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    exts.b	r5,r5
    mov.l	.LFUN_8c208440_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c208440_40
    add	#-8,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c208440_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c208440_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208440_40:
    mov.l	.LFUN_8c208440_60,r1
    mov.l	.LFUN_8c208440_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c208440_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c208440_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c208440_5c:
    .long	FUN_8c2084c0
.LFUN_8c208440_60:
    .long	FUN_8c1f5cc0
.LFUN_8c208440_64:
    .long	_DAT_8c2394fc+72
    .balign 32
    .size FUN_8c208440,.-FUN_8c208440
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c209ba0,"ax",@progbits
    .align 5
    .global FUN_8c209ba0
    .type FUN_8c209ba0,@function
FUN_8c209ba0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r10
    mov	r6,r13
    mov.l	r7,@r14
    mov	#0,r0
    mov.l	r0,@(4,r14)
    tst	r8,r8
    bt	.LFUN_8c209ba0_28
    tst	r10,r10
    bf	.LFUN_8c209ba0_30
.LFUN_8c209ba0_28:
    mov	#14,r1
    mov	r1,r0
    bra	.LFUN_8c209ba0_144
    nop
.LFUN_8c209ba0_30:
    mov.l	.LFUN_8c209ba0_164,r1
    mov.l	r8,@(60,r1)
    mov	r1,r2
    add	#64,r2
    mov.l	r10,@(0,r2)
    mov.l	@r14,r3
    mov.l	r3,@(4,r2)
    mov.l	r13,@(24,r1)
    mov.l	.LFUN_8c209ba0_168,r1
    mov.l	r13,@(56,r1)
    mov.l	.LFUN_8c209ba0_16c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c209ba0_170,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c209ba0_120
    mov.l	@(24,r8),r2
    mov.l	@(24,r10),r1
    cmp/eq	r1,r2
    bt	.LFUN_8c209ba0_5e
    mov	#15,r0
    bra	.LFUN_8c209ba0_144
    nop
.LFUN_8c209ba0_5e:
    mov.l	@(20,r8),r2
    mov.l	@(20,r10),r1
    cmp/eq	r1,r2
    bt	.LFUN_8c209ba0_6e
    mov	#16,r1
    mov	r1,r0
    bra	.LFUN_8c209ba0_144
    nop
.LFUN_8c209ba0_6e:
    mov.l	.LFUN_8c209ba0_174,r9
    mov.l	@(28,r8),r1
    mov.l	r1,@(60,r9)
    mov.l	.LFUN_8c209ba0_178,r8
    mov	#0,r12
    mov.l	r12,@(4,r8)
    mov.l	@(28,r10),r1
    mov.l	r1,@(0,r8)
    mov.l	r12,@(8,r8)
    mov.l	.LFUN_8c209ba0_168,r2
    mov.l	r2,@(8,r14)
    mov.l	.LFUN_8c209ba0_17c,r10
    mov.l	@(24,r10),r5
    mov.l	.LFUN_8c209ba0_180,r11
    mov	#80,r4
    jsr	@r11
    nop
    mov.l	@(24,r10),r5
    mov	#84,r4
    jsr	@r11
    nop
    mov.l	@(60,r9),r5
    mov	#96,r4
    jsr	@r11
    nop
    mov.l	@(0,r8),r5
    mov	#100,r4
    jsr	@r11
    nop
    mov.l	@(60,r9),r1
    mov.l	r1,@(24,r10)
    mov.l	@(0,r8),r1
    mov.l	r1,@(28,r10)
    mov	r13,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c209ba0_e0
    mov.w	.LFUN_8c209ba0_15c,r1
    mov.l	@(8,r14),r2
    add	r2,r1
    mov.l	r12,@(32,r1)
    mov.l	r12,@(36,r1)
    mov.l	@(24,r10),r5
    mov	#80,r4
    jsr	@r11
    nop
    mov.l	@(28,r10),r5
    mov	#84,r4
    jsr	@r11
    nop
    bra	.LFUN_8c209ba0_f4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c209ba0_e0:
    mov.l	.LFUN_8c209ba0_17c,r8
    mov.l	@(24,r8),r5
    mov.l	.LFUN_8c209ba0_180,r9
    mov	#80,r4
    jsr	@r9
    nop
    mov.l	@(24,r8),r5
    mov	#84,r4
    jsr	@r9
    nop
.LFUN_8c209ba0_f4:
    mov.l	.LFUN_8c209ba0_184,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	.LFUN_8c209ba0_188,r1
    mov.l	@r14,r3
    mov.l	r3,@(48,r1)
    bra	.LFUN_8c209ba0_142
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
.LFUN_8c209ba0_120:
    mov.l	.LFUN_8c209ba0_18c,r1
    mov.w	.LFUN_8c209ba0_15e,r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c209ba0_160,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c209ba0_142
    mov.l	.LFUN_8c209ba0_190,r1
    mov.l	.LFUN_8c209ba0_170,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c209ba0_194,r1
    mov.l	.LFUN_8c209ba0_198,r2
    mov.l	@(20,r1),r4
    jsr	@r2
    nop
    mov.l	r0,@(4,r14)
.LFUN_8c209ba0_142:
    mov.l	@(4,r14),r0
.LFUN_8c209ba0_144:
    add	#12,r14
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
.LFUN_8c209ba0_15c:
    .short	0x01fc
.LFUN_8c209ba0_15e:
    .short	0x0800
.LFUN_8c209ba0_160:
    .short	0x0b00
    nop
.LFUN_8c209ba0_164:
    .long	_DAT_8c31c040
.LFUN_8c209ba0_168:
    .long	_kmiDeviceExtension
.LFUN_8c209ba0_16c:
    .long	FUN_8c20e780
.LFUN_8c209ba0_170:
    .long	0x80000000
.LFUN_8c209ba0_174:
    .long	_DAT_8c31c3bc
.LFUN_8c209ba0_178:
    .long	_DAT_8c31c3fc
.LFUN_8c209ba0_17c:
    .long	_DAT_8c31c37c
.LFUN_8c209ba0_180:
    .long	FUN_8c218aa0
.LFUN_8c209ba0_184:
    .long	_DAT_8c31c33c
.LFUN_8c209ba0_188:
    .long	_DAT_8c31c27c
.LFUN_8c209ba0_18c:
    .long	FUN_8c20d540
.LFUN_8c209ba0_190:
    .long	FUN_8c20d560
.LFUN_8c209ba0_194:
    .long	_DAT_8c31c080
.LFUN_8c209ba0_198:
    .long	FUN_8c20e560
    .balign 32
    .size FUN_8c209ba0,.-FUN_8c209ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c208b40,"ax",@progbits
    .align 5
    .global FUN_8c208b40
    .type FUN_8c208b40,@function
FUN_8c208b40:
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
    mov.l	r4,@(4,r14)
    mov.l	.LFUN_8c208b40_c0,r1
    mov.l	@(36,r1),r1
    shll2	r1
    mov.l	.LFUN_8c208b40_c4,r2
    mov	r1,r11
    add	r2,r11
    mov.l	.LFUN_8c208b40_c8,r2
    mov	r1,r10
    add	r2,r10
    mov	#0,r12
.LFUN_8c208b40_2a:
    mov.l	@r10,r1
    tst	r1,r1
    bt	.LFUN_8c208b40_9a
    mov.l	@(4,r14),r0
    cmp/eq	r12,r0
    bt	.LFUN_8c208b40_9a
    mov.l	.LFUN_8c208b40_cc,r1
    mov.l	@(60,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c208b40_7c
    mov	r12,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c208b40_48
    cmp/eq	#3,r0
    bf	.LFUN_8c208b40_7c
.LFUN_8c208b40_48:
    mov.l	.LFUN_8c208b40_d0,r1
    mov.l	@(0,r1),r3
    mov.l	@(0,r1),r1
    mov.l	.LFUN_8c208b40_d4,r2
    mov.l	@r1,r1
    and	r2,r1
    mov	r12,r2
    shll16	r2
    shll8	r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c208b40_d0,r8
    mov	r14,r9
    mov.l	.LFUN_8c208b40_d8,r13
.LFUN_8c208b40_64:
    add	#-4,r15
    mov.l	@(0,r8),r5
    mov.l	@(4,r8),r6
    mov.l	r9,@r15
    mov.l	.LFUN_8c208b40_dc,r4
    mov	#16,r7
    jsr	@r13
    nop
    add	#4,r15
    mov.w	.LFUN_8c208b40_be,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c208b40_64
.LFUN_8c208b40_7c:
    mov	r14,r8
    mov.l	.LFUN_8c208b40_d8,r13
    mov.w	.LFUN_8c208b40_be,r9
.LFUN_8c208b40_82:
    add	#-4,r15
    mov.l	@r11,r5
    mov.l	@r10,r6
    add	#32,r6
    mov.l	r8,@r15
    mov.l	.LFUN_8c208b40_dc,r4
    mov	#16,r7
    jsr	@r13
    nop
    add	#4,r15
    cmp/eq	r9,r0
    bt	.LFUN_8c208b40_82
.LFUN_8c208b40_9a:
    add	#16,r10
    add	#16,r11
    add	#1,r12
    mov	#4,r1
    cmp/hi	r1,r12
    bf	.LFUN_8c208b40_2a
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
.LFUN_8c208b40_be:
    .short	0x0100
.LFUN_8c208b40_c0:
    .long	_DAT_8c31c3fc
.LFUN_8c208b40_c4:
    .long	_DAT_8c31c444
.LFUN_8c208b40_c8:
    .long	_DAT_8c31c494
.LFUN_8c208b40_cc:
    .long	_DAT_8c31c4bc
.LFUN_8c208b40_d0:
    .long	_DAT_8c31c4fc
.LFUN_8c208b40_d4:
    .long	0xf0ffffff
.LFUN_8c208b40_d8:
    .long	FUN_8c215d80
.LFUN_8c208b40_dc:
    .long	0x10000000
    .size FUN_8c208b40,.-FUN_8c208b40
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c208f00,"ax",@progbits
    .align 5
    .global FUN_8c208f00
    .type FUN_8c208f00,@function
FUN_8c208f00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c208f00_18,r2
    mov.l	@r2,r1
    mov	r1,r0
    add	#1,r0
    and	#1,r0
    mov.l	r0,@r2
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c208f00_18:
    .long	_DAT_8c26135c
    .balign 32
    .size FUN_8c208f00,.-FUN_8c208f00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c208f20,"ax",@progbits
    .align 5
    .global FUN_8c208f20
    .type FUN_8c208f20,@function
FUN_8c208f20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.l	.LFUN_8c208f20_138,r2
    mov	#1,r1
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c208f20_13c,r2
    mov.l	.LFUN_8c208f20_140,r1
    mov.l	@(44,r1),r0
    mov	#1,r11
    and	r0,r11
    mov.l	@(8,r2),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c208f20_3a
    mov.l	.LFUN_8c208f20_144,r8
    mov	#8,r4
    mov	#2,r5
    jsr	@r8
    nop
    mov	#8,r4
    mov	#0,r5
    jsr	@r8
    nop
.LFUN_8c208f20_3a:
    mov	#32,r9
    mul.l	r9,r11
    sts	macl,r0
    mov.l	.LFUN_8c208f20_148,r1
    mov.l	@(r0,r1),r5
    mov.l	.LFUN_8c208f20_144,r8
    mov	#44,r4
    jsr	@r8
    nop
    mul.l	r9,r11
    sts	macl,r0
    mov.l	.LFUN_8c208f20_14c,r1
    mov.l	@(r0,r1),r5
    mov	r9,r4
    jsr	@r8
    nop
    mov.l	@(8,r10),r5
    mov	#96,r4
    jsr	@r8
    nop
    mov.l	@r10,r5
    mov	#72,r4
    jsr	@r8
    nop
    mov.l	@(4,r10),r5
    mov	#76,r4
    jsr	@r8
    nop
    mov.l	@(12,r10),r5
    mov	#104,r4
    jsr	@r8
    nop
    mov.l	@(16,r10),r5
    mov	#108,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c208f20_140,r2
    mov	#0,r1
    mov.l	r1,@(56,r2)
    mov	#0,r10
    mov.l	.LFUN_8c208f20_138,r9
    mov.l	.LFUN_8c208f20_150,r8
    mov	r2,r11
.LFUN_8c208f20_90:
    mov.l	@(20,r9),r1
    tst	r1,r1
    bt	.LFUN_8c208f20_a8
    mov.l	@(52,r8),r4
    mov.l	@(48,r8),r1
    jsr	@r1
    nop
    mov.l	@(56,r11),r2
    mov.l	@(48,r9),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c208f20_90
    mov	#1,r10
.LFUN_8c208f20_a8:
    tst	r10,r10
    bt	.LFUN_8c208f20_100
    mov.l	.LFUN_8c208f20_154,r9
    mov.l	@(20,r9),r5
    mov.l	.LFUN_8c208f20_144,r8
    mov	#72,r4
    jsr	@r8
    nop
    mov.l	@(12,r9),r5
    mov	#76,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c208f20_158,r1
    mov.l	@(60,r1),r5
    mov	#104,r4
    jsr	@r8
    nop
    mov.l	@(0,r9),r5
    mov	#108,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c208f20_138,r1
    mov	#0,r2
    mov.l	r2,@(20,r1)
    mov.l	.LFUN_8c208f20_15c,r1
    mov.l	r2,@(0,r1)
    mov.l	.LFUN_8c208f20_160,r1
    mov.l	.LFUN_8c208f20_164,r2
    mov.l	@r1,r4
    jsr	@r2
    nop
    bra	.LFUN_8c208f20_120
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
.LFUN_8c208f20_100:
    mov.l	.LFUN_8c208f20_168,r9
    mov.l	@(60,r9),r5
    mov.l	.LFUN_8c208f20_144,r8
    mov.w	.LFUN_8c208f20_132,r4
    jsr	@r8
    nop
    mov.l	@(56,r9),r5
    mov	#-16,r1
    and	r1,r5
    mov.w	.LFUN_8c208f20_134,r4
    jsr	@r8
    nop
    mov	#20,r4
    mov	#-1,r5
    jsr	@r8
    nop
.LFUN_8c208f20_120:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c208f20_132:
    .short	0x008c
.LFUN_8c208f20_134:
    .short	0x0088
    nop
.LFUN_8c208f20_138:
    .long	_DAT_8c31c2bc
.LFUN_8c208f20_13c:
    .long	_kmiDeviceExtension
.LFUN_8c208f20_140:
    .long	_DAT_8c31c3fc
.LFUN_8c208f20_144:
    .long	FUN_8c218aa0
.LFUN_8c208f20_148:
    .long	_DAT_8c31c4fc+56
.LFUN_8c208f20_14c:
    .long	_DAT_8c31c548
.LFUN_8c208f20_150:
    .long	_DAT_8c31c2fc
.LFUN_8c208f20_154:
    .long	_DAT_8c31c37c
.LFUN_8c208f20_158:
    .long	_DAT_8c31c33c
.LFUN_8c208f20_15c:
    .long	_DAT_8c31c43c
.LFUN_8c208f20_160:
    .long	_DAT_8c26135c
.LFUN_8c208f20_164:
    .long	FUN_8c20c080
.LFUN_8c208f20_168:
    .long	_DAT_8c31c23c
    .balign 32
    .size FUN_8c208f20,.-FUN_8c208f20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2090a0,"ax",@progbits
    .align 5
    .global FUN_8c2090a0
    .type FUN_8c2090a0,@function
FUN_8c2090a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(24,r4),r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c2090a0_12
    mov.l	@(4,r4),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c2090a0_18
.LFUN_8c2090a0_12:
    mov	#4,r0
    bra	.LFUN_8c2090a0_b2
    nop
.LFUN_8c2090a0_18:
    mov.l	@(8,r4),r2
    mov.l	.LFUN_8c2090a0_bc,r1
    and	r1,r2
    mov.l	.LFUN_8c2090a0_c0,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c2090a0_80
    cmp/hi	r1,r2
    bt	.LFUN_8c2090a0_40
    tst	r2,r2
    bt	.LFUN_8c2090a0_60
    bra	.LFUN_8c2090a0_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2090a0_40:
    mov.l	.LFUN_8c2090a0_c4,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c2090a0_a0
    bra	.LFUN_8c2090a0_a2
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
.LFUN_8c2090a0_60:
    mov	#3,r7
    bra	.LFUN_8c2090a0_a2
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
.LFUN_8c2090a0_80:
    mov	#1,r7
    bra	.LFUN_8c2090a0_a2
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
.LFUN_8c2090a0_a0:
    mov	#2,r7
.LFUN_8c2090a0_a2:
    mov.l	.LFUN_8c2090a0_c8,r3
    mov.l	.LFUN_8c2090a0_cc,r1
    mov.l	@(20,r1),r1
    mov	#-8,r2
    and	r2,r1
    or	r7,r1
    mov.l	r1,@r3
    mov	#0,r0
.LFUN_8c2090a0_b2:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2090a0_bc:
    .long	0x38000000
.LFUN_8c2090a0_c0:
    .long	0x08000000
.LFUN_8c2090a0_c4:
    .long	0x10000000
.LFUN_8c2090a0_c8:
    .long	_DAT_8c31c01c
.LFUN_8c2090a0_cc:
    .long	_DAT_8c31c37c
    .balign 32
    .size FUN_8c2090a0,.-FUN_8c2090a0
#endif

#endif
