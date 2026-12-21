#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5360,"ax",@progbits
    .align 5
    .global FUN_8c1f5360
    .type FUN_8c1f5360,@function
FUN_8c1f5360:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5360_f0,r3
    mov.l	.LFUN_8c1f5360_f4,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c1f5360_e6,r2
    add	r2,r1
    mov.l	r4,@(8,r1)
    mov.l	@r3,r1
    mov	r1,r3
    add	r2,r3
    mov.l	r6,@(12,r3)
    mov.l	@(8,r3),r2
    mov	#31,r1
    and	r2,r1
    tst	r1,r1
    bt	.LFUN_8c1f5360_3a
    mov	r2,r1
    add	#32,r1
    mov	#-32,r2
    and	r2,r1
    mov.l	r1,@(8,r3)
.LFUN_8c1f5360_3a:
    mov.l	.LFUN_8c1f5360_f0,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f5360_e6,r1
    mov	r2,r3
    add	r1,r3
    mov.l	@(12,r3),r2
    mov	#31,r1
    and	r2,r1
    tst	r1,r1
    bt	.LFUN_8c1f5360_58
    mov	r2,r1
    add	#32,r1
    mov	#-32,r2
    and	r2,r1
    mov.l	r1,@(12,r3)
.LFUN_8c1f5360_58:
    mov.l	.LFUN_8c1f5360_f0,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f5360_e6,r1
    add	r1,r2
    mov.l	@(8,r2),r1
    mov.l	.LFUN_8c1f5360_f8,r3
    or	r3,r1
    mov.l	r1,@(8,r2)
    mov.l	@(12,r2),r1
    or	r3,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c1f5360_fc,r1
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	.LFUN_8c1f5360_f0,r13
    mov.l	.LFUN_8c1f5360_100,r12
    mov.w	.LFUN_8c1f5360_e8,r11
    mov.l	.LFUN_8c1f5360_104,r10
    mov	#3,r9
.LFUN_8c1f5360_80:
    mov.l	@r13,r1
    mov	r8,r0
    shll2	r0
    add	r11,r1
    mov.l	@(r0,r12),r0
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f5360_96
    mov	r0,r4
    jsr	@r10
    nop
.LFUN_8c1f5360_96:
    add	#1,r8
    cmp/gt	r9,r8
    bf	.LFUN_8c1f5360_80
    mov.l	.LFUN_8c1f5360_108,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f5360_f0,r1
    mov.l	@r1,r7
    mov.w	.LFUN_8c1f5360_ea,r0
    mov	#1,r6
    mov.l	r6,@(r0,r7)
    mov.w	.LFUN_8c1f5360_ec,r1
    add	r1,r7
    mov.l	@(56,r7),r1
    add	#124,r1
    mov.l	.LFUN_8c1f5360_10c,r2
    mov.l	r2,@(16,r1)
    mov.l	@(56,r7),r2
    mov	#0,r1
    mov.l	r1,@(16,r2)
    mov.l	@(56,r7),r3
    add	#124,r3
    mov.l	@(4,r7),r1
    mov.l	@(20,r7),r2
    or	r2,r1
    mov.l	r1,@(4,r3)
    mov.l	@(56,r7),r1
    mov.l	r6,@(20,r1)
    mov	#0,r0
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
.LFUN_8c1f5360_e6:
    .short	0x0fbc
.LFUN_8c1f5360_e8:
    .short	0x0f90
.LFUN_8c1f5360_ea:
    .short	0x0fc0
.LFUN_8c1f5360_ec:
    .short	0x10bc
    nop
.LFUN_8c1f5360_f0:
    .long	_DAT_8c3125b4
.LFUN_8c1f5360_f4:
    .long	_DAT_8c3125b8
.LFUN_8c1f5360_f8:
    .long	0xa0000000
.LFUN_8c1f5360_fc:
    .short	0x61a0
.LFUN_8c1f5360_fe:
    .short	0x8c1f
.LFUN_8c1f5360_100:
    .long	__mp_RootDeviceNo
.LFUN_8c1f5360_104:
    .long	FUN_8c1f74e0
.LFUN_8c1f5360_108:
    .long	FUN_8c1f7e20
.LFUN_8c1f5360_10c:
    .long	0x615540ff
    .balign 32
    .size FUN_8c1f5360,.-FUN_8c1f5360
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4280,"ax",@progbits
    .align 5
    .global FUN_8c1f4280
    .type FUN_8c1f4280,@function
FUN_8c1f4280:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r10
    mov	r7,r8
    mov.l	.LFUN_8c1f4280_14c,r3
    mov.l	.LFUN_8c1f4280_150,r1
    mov.l	r1,@r3
    mov.w	.LFUN_8c1f4280_140,r2
    add	r2,r1
    mov.l	r6,@(8,r1)
    mov.l	@r3,r1
    mov	r1,r3
    add	r2,r3
    mov.l	r10,@(12,r3)
    mov.l	@(8,r3),r2
    mov	#31,r1
    and	r2,r1
    tst	r1,r1
    bt	.LFUN_8c1f4280_42
    mov	r2,r1
    add	#32,r1
    mov	#-32,r2
    and	r2,r1
    mov.l	r1,@(8,r3)
.LFUN_8c1f4280_42:
    mov.l	.LFUN_8c1f4280_14c,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f4280_140,r1
    mov	r2,r3
    add	r1,r3
    mov.l	@(12,r3),r2
    mov	#31,r1
    and	r2,r1
    tst	r1,r1
    bt	.LFUN_8c1f4280_60
    mov	r2,r1
    add	#32,r1
    mov	#-32,r2
    and	r2,r1
    mov.l	r1,@(12,r3)
.LFUN_8c1f4280_60:
    mov.l	.LFUN_8c1f4280_14c,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f4280_140,r1
    add	r1,r2
    mov.l	@(8,r2),r1
    mov.l	.LFUN_8c1f4280_154,r3
    or	r3,r1
    mov.l	r1,@(8,r2)
    mov.l	@(12,r2),r1
    or	r3,r1
    mov.l	r1,@(12,r2)
    mov.l	.LFUN_8c1f4280_158,r1
    jsr	@r1
    nop
    mov	#0,r7
    mov	#23,r6
    mov.l	.LFUN_8c1f4280_14c,r9
    mov.w	.LFUN_8c1f4280_140,r4
    mov	#0,r3
    mov.w	.LFUN_8c1f4280_142,r5
.LFUN_8c1f4280_88:
    mov.l	@r9,r2
    mov	r7,r0
    shll2	r0
    mov	r2,r1
    add	r4,r1
    add	#44,r1
    mov.l	r3,@(r0,r1)
    add	r5,r2
    add	#12,r2
    mov.l	r3,@(r0,r2)
    add	#1,r7
    cmp/gt	r6,r7
    bf	.LFUN_8c1f4280_88
    mov	#0,r7
    cmp/ge	r8,r7
    bt	.LFUN_8c1f4280_ea
    mov	#-32,r13
    mov.l	.LFUN_8c1f4280_154,r12
    mov.l	.LFUN_8c1f4280_14c,r9
    mov.w	.LFUN_8c1f4280_140,r4
    mov.w	.LFUN_8c1f4280_142,r5
    mov.w	.LFUN_8c1f4280_144,r6
.LFUN_8c1f4280_b4:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r10),r3
    mov	#31,r1
    and	r3,r1
    tst	r1,r1
    bt	.LFUN_8c1f4280_c6
    add	#32,r3
    and	r13,r3
.LFUN_8c1f4280_c6:
    or	r12,r3
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r11),r0
    mov.l	@r9,r1
    shll2	r0
    mov	r1,r2
    add	r4,r2
    add	#44,r2
    mov.l	r3,@(r0,r2)
    add	r5,r1
    add	#12,r1
    mov	r3,r2
    add	r6,r2
    mov.l	r2,@(r0,r1)
    add	#1,r7
    cmp/ge	r8,r7
    bf	.LFUN_8c1f4280_b4
.LFUN_8c1f4280_ea:
    mov.l	.LFUN_8c1f4280_14c,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f4280_146,r1
    mov	r3,r6
    add	r1,r6
    mov.w	.LFUN_8c1f4280_140,r1
    add	r1,r3
    mov.l	@(8,r3),r7
    mov.l	r7,@(44,r6)
    mov	r8,r1
    shll8	r1
    shll2	r1
    mov.l	@(8,r3),r2
    add	r2,r1
    mov.l	r1,@(48,r6)
    mov.l	r7,@(16,r3)
    mov	#0,r7
    mov	#23,r2
    mov.l	.LFUN_8c1f4280_14c,r5
    mov.w	.LFUN_8c1f4280_148,r6
    mov	#0,r3
.LFUN_8c1f4280_114:
    mov.l	@r5,r1
    add	r6,r1
    mov	r1,r0
    mov.b	r3,@(r0,r7)
    add	#1,r7
    cmp/gt	r2,r7
    bf	.LFUN_8c1f4280_114
    mov	#0,r7
    cmp/ge	r8,r7
    bt	.LFUN_8c1f4280_1b4
.LFUN_8c1f4280_128:
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r11),r0
    mov.l	r0,@r14
    mov	#18,r1
    cmp/hi	r1,r0
    bt	.LFUN_8c1f4280_1a0
    mov	r0,r1
    mova	.LFUN_8c1f4280_15c,r0
    mov.b	@(r0,r1),r1
    braf	r1
    nop
.LFUN_8c1f4280_140:
    .short	0x0fbc
.LFUN_8c1f4280_142:
    .short	0x103c
.LFUN_8c1f4280_144:
    .short	0x0400
.LFUN_8c1f4280_146:
    .short	0x107c
.LFUN_8c1f4280_148:
    .short	0x0f90
    nop
.LFUN_8c1f4280_14c:
    .long	_DAT_8c3125b4
.LFUN_8c1f4280_150:
    .long	_DAT_8c3125b8
.LFUN_8c1f4280_154:
    .long	0xa0000000
.LFUN_8c1f4280_158:
    .short	0x61a0
.LFUN_8c1f4280_15a:
    .short	0x8c1f
.LFUN_8c1f4280_15c:
    .long	0x60606040
    .long	0x60406060
    .long	0x60606060
    .long	0x60606040
    .long	0x00406060
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x6212d12b
    .long	0x321c9150
    .long	0xa00ee172
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c1f4280_1a0:
    mov.l	.LFUN_8c1f4280_230,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f4280_228,r1
    add	r1,r2
    mov	#101,r1
.LFUN_8c1f4280_1aa:
    mov.l	@r14,r0
    mov.b	r1,@(r0,r2)
    add	#1,r7
    cmp/ge	r8,r7
    bf	.LFUN_8c1f4280_128
.LFUN_8c1f4280_1b4:
    mov	#0,r8
    mov.l	.LFUN_8c1f4280_230,r13
    mov.l	.LFUN_8c1f4280_234,r12
    mov.w	.LFUN_8c1f4280_228,r11
    mov.l	.LFUN_8c1f4280_238,r10
    mov	#3,r9
.LFUN_8c1f4280_1c0:
    mov.l	@r13,r1
    mov	r8,r0
    shll2	r0
    add	r11,r1
    mov.l	@(r0,r12),r0
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4280_1d6
    mov	r0,r4
    jsr	@r10
    nop
.LFUN_8c1f4280_1d6:
    add	#1,r8
    cmp/gt	r9,r8
    bf	.LFUN_8c1f4280_1c0
    mov.l	.LFUN_8c1f4280_23c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f4280_230,r1
    mov.l	@r1,r7
    mov.w	.LFUN_8c1f4280_22a,r0
    mov	#1,r6
    mov.l	r6,@(r0,r7)
    mov.w	.LFUN_8c1f4280_22c,r1
    add	r1,r7
    mov.l	@(56,r7),r1
    add	#124,r1
    mov.l	.LFUN_8c1f4280_240,r2
    mov.l	r2,@(16,r1)
    mov.l	@(56,r7),r2
    mov	#0,r1
    mov.l	r1,@(16,r2)
    mov.l	@(56,r7),r3
    add	#124,r3
    mov.l	@(4,r7),r1
    mov.l	@(20,r7),r2
    or	r2,r1
    mov.l	r1,@(4,r3)
    mov.l	@(56,r7),r1
    mov.l	r6,@(20,r1)
    mov	#0,r0
    add	#4,r14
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
.LFUN_8c1f4280_228:
    .short	0x0f90
.LFUN_8c1f4280_22a:
    .short	0x0fc0
.LFUN_8c1f4280_22c:
    .short	0x10bc
    nop
.LFUN_8c1f4280_230:
    .long	_DAT_8c3125b4
.LFUN_8c1f4280_234:
    .long	__mp_RootDeviceNo
.LFUN_8c1f4280_238:
    .long	FUN_8c1f74e0
.LFUN_8c1f4280_23c:
    .long	FUN_8c1f7e20
.LFUN_8c1f4280_240:
    .long	0x615540ff
    .balign 32
    .size FUN_8c1f4280,.-FUN_8c1f4280
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f56e0,"ax",@progbits
    .align 5
    .global FUN_8c1f56e0
    .type FUN_8c1f56e0,@function
FUN_8c1f56e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f56e0_164,r1
    mov.l	@r1,r0
    mov	r0,r9
    add	#40,r9
    mov.w	.LFUN_8c1f56e0_15c,r1
    mov	r0,r10
    add	r1,r10
    mov.w	.LFUN_8c1f56e0_15e,r1
    mov.l	@(r0,r1),r4
    cmp/pl	r4
    bf	.LFUN_8c1f56e0_2a
    mov.l	.LFUN_8c1f56e0_168,r1
    jsr	@r1
    nop
.LFUN_8c1f56e0_2a:
    mov	#0,r8
    mov.l	.LFUN_8c1f56e0_16c,r11
.LFUN_8c1f56e0_2e:
    mov.l	.LFUN_8c1f56e0_164,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f56e0_160,r2
    add	r2,r1
    mov	r1,r0
    mov.b	@(r0,r8),r1
    tst	r1,r1
    bt	.LFUN_8c1f56e0_6c
    mov	r9,r1
    add	#6,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f56e0_132
    mov	r9,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    cmp/eq	#4,r0
    bt	.LFUN_8c1f56e0_100
    mov	#4,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c1f56e0_80
    cmp/eq	#1,r0
    bt	.LFUN_8c1f56e0_a0
    mov	#1,r1
    cmp/gt	r1,r0
    bf	.LFUN_8c1f56e0_132
    cmp/eq	#2,r0
    bt	.LFUN_8c1f56e0_c0
    cmp/eq	#3,r0
    bt	.LFUN_8c1f56e0_e0
.LFUN_8c1f56e0_6c:
    bra	.LFUN_8c1f56e0_132
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f56e0_80:
    mov	#13,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c1f56e0_132
    mov	#10,r1
    cmp/ge	r1,r0
    bt	.LFUN_8c1f56e0_132
    cmp/eq	#9,r0
    bt	.LFUN_8c1f56e0_120
    bra	.LFUN_8c1f56e0_132
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f56e0_a0:
    mov.l	.LFUN_8c1f56e0_170,r1
    bra	.LFUN_8c1f56e0_102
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
.LFUN_8c1f56e0_c0:
    mov.l	.LFUN_8c1f56e0_174,r1
    bra	.LFUN_8c1f56e0_102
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
.LFUN_8c1f56e0_e0:
    mov.l	.LFUN_8c1f56e0_178,r1
    bra	.LFUN_8c1f56e0_102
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
.LFUN_8c1f56e0_100:
    mov.l	.LFUN_8c1f56e0_17c,r1
.LFUN_8c1f56e0_102:
    mov	r8,r4
    jsr	@r1
    nop
    bra	.LFUN_8c1f56e0_132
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
.LFUN_8c1f56e0_120:
    mov.l	@r10,r5
    mov	#1,r1
    and	r5,r1
    tst	r1,r1
    bt	.LFUN_8c1f56e0_12c
    mov	#1,r5
.LFUN_8c1f56e0_12c:
    mov	r8,r4
    jsr	@r11
    nop
.LFUN_8c1f56e0_132:
    add	#1,r8
    add	#44,r9
    add	#120,r10
    mov	#23,r1
    cmp/gt	r1,r8
    bt	.LFUN_8c1f56e0_142
    bra	.LFUN_8c1f56e0_2e
    nop
.LFUN_8c1f56e0_142:
    mov.l	.LFUN_8c1f56e0_180,r1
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
.LFUN_8c1f56e0_15c:
    .short	0x044c
.LFUN_8c1f56e0_15e:
    .short	0x10e4
.LFUN_8c1f56e0_160:
    .short	0x0f90
    nop
.LFUN_8c1f56e0_164:
    .long	_DAT_8c3125b4
.LFUN_8c1f56e0_168:
    .long	FUN_8c1f52e0
.LFUN_8c1f56e0_16c:
    .long	FUN_8c1f7420
.LFUN_8c1f56e0_170:
    .long	FUN_8c1f74e0
.LFUN_8c1f56e0_174:
    .long	FUN_8c1f6520
.LFUN_8c1f56e0_178:
    .long	FUN_8c1f7660
.LFUN_8c1f56e0_17c:
    .long	FUN_8c1f75a0
.LFUN_8c1f56e0_180:
    .long	FUN_8c1f7e20
    .balign 32
    .size FUN_8c1f56e0,.-FUN_8c1f56e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4680,"ax",@progbits
    .align 5
    .global FUN_8c1f4680
    .type FUN_8c1f4680,@function
FUN_8c1f4680:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4680_194,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c1f4680_1c
    mov	#-3,r0
    bra	.LFUN_8c1f4680_186
    nop
.LFUN_8c1f4680_1c:
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4680_196,r0
    mov.l	@(r0,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f4680_32
    mov	#-1,r0
    bra	.LFUN_8c1f4680_186
    nop
.LFUN_8c1f4680_32:
    mov.l	.LFUN_8c1f4680_1a8,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4680_60
    mov.l	.LFUN_8c1f4680_1ac,r1
    mov.l	.LFUN_8c1f4680_1b0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4680_186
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
.LFUN_8c1f4680_60:
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r7
    mov.w	.LFUN_8c1f4680_198,r1
    mov	r7,r3
    add	r1,r3
    mov.l	@(52,r3),r1
    mov.l	@(48,r3),r2
    cmp/eq	r2,r1
    bt	.LFUN_8c1f4680_e4
    mov.l	r2,@(52,r3)
    tst	r2,r2
    bt	.LFUN_8c1f4680_c0
    mov.w	.LFUN_8c1f4680_19a,r1
    add	r1,r7
    mov.l	.LFUN_8c1f4680_1b4,r1
    mov.l	@r1,r2
    mov	#50,r1
    mul.l	r1,r2
    sts	macl,r1
    shll16	r1
    mov.l	r1,@(4,r7)
    mov.l	@(56,r7),r2
    mov	#0,r1
    mov.l	r1,@(20,r2)
    mov.l	@(56,r7),r3
    add	#124,r3
    mov.l	@(4,r7),r1
    mov.l	@(20,r7),r2
    or	r2,r1
    mov.l	r1,@(4,r3)
    mov.l	@(56,r7),r2
    bra	.LFUN_8c1f4680_e0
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
.LFUN_8c1f4680_c0:
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f4680_19a,r1
    add	r1,r3
    mov.l	.LFUN_8c1f4680_1b8,r1
    mov.l	r1,@(4,r3)
    mov.l	@(56,r3),r2
    mov	#0,r1
    mov.l	r1,@(20,r2)
    mov.l	@(56,r3),r7
    add	#124,r7
    mov.l	@(4,r3),r1
    mov.l	@(20,r3),r2
    or	r2,r1
    mov.l	r1,@(4,r7)
    mov.l	@(56,r3),r2
.LFUN_8c1f4680_e0:
    mov	#1,r1
    mov.l	r1,@(20,r2)
.LFUN_8c1f4680_e4:
    mov.l	.LFUN_8c1f4680_1bc,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f4680_1a4,r8
    mov.l	@r8,r2
    mov.w	.LFUN_8c1f4680_19c,r9
    add	r9,r2
    mov.l	@(60,r2),r1
    mov	r1,r0
    shll2	r0
    mov	r2,r3
    add	#44,r3
    mov.l	@(r0,r3),r1
    mov.l	r1,@(52,r2)
    mov.l	.LFUN_8c1f4680_1c0,r1
    mov.l	@(r0,r3),r4
    jsr	@r1
    nop
    mov.l	@r8,r7
    mov.w	.LFUN_8c1f4680_19a,r1
    mov	r7,r2
    add	r1,r2
    mov.l	@(56,r2),r1
    mov.l	r0,@(4,r1)
    mov.l	@(56,r2),r2
    mov	#1,r1
    mov.l	r1,@(24,r2)
    mov.w	.LFUN_8c1f4680_19e,r1
    mov	r7,r3
    add	r1,r3
    mov	#0,r6
    mov.l	r6,@(28,r3)
    mov	r7,r2
    add	r9,r2
    mov.l	@(60,r2),r0
    xor	#1,r0
    mov.l	r0,@(60,r2)
    shll2	r0
    mov	r2,r1
    add	#44,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(16,r3)
    mov.l	@(56,r2),r0
    xor	#1,r0
    mov.l	r0,@(56,r2)
    mov.l	r6,@(32,r3)
    add	#40,r7
    mov	#0,r0
    mov	r8,r9
    mov.w	.LFUN_8c1f4680_1a0,r8
    mov	#0,r4
    mov	#0,r5
    mov	#23,r6
.LFUN_8c1f4680_14e:
    mov.l	@r9,r1
    add	r8,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4680_16c
    mov	r7,r3
    add	#7,r3
    mov	r7,r2
    add	#6,r2
    mov.b	@r2,r1
    mov.b	r1,@r3
    mov.b	r4,@r2
    mov.l	@(24,r7),r1
    mov.l	r1,@(28,r7)
    mov.l	r5,@(24,r7)
.LFUN_8c1f4680_16c:
    add	#1,r0
    add	#44,r7
    cmp/gt	r6,r0
    bf	.LFUN_8c1f4680_14e
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4680_194,r0
    mov	#0,r2
    mov.l	r2,@(r0,r1)
    mov.l	.LFUN_8c1f4680_1a8,r1
    mov.l	@r1,r1
    mov.b	r2,@r1
    mov	#0,r0
.LFUN_8c1f4680_186:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4680_194:
    .short	0x0fc0
.LFUN_8c1f4680_196:
    .short	0x10f4
.LFUN_8c1f4680_198:
    .short	0x0f7c
.LFUN_8c1f4680_19a:
    .short	0x10bc
.LFUN_8c1f4680_19c:
    .short	0x107c
.LFUN_8c1f4680_19e:
    .short	0x0fbc
.LFUN_8c1f4680_1a0:
    .short	0x0f90
    nop
.LFUN_8c1f4680_1a4:
    .long	_DAT_8c3125b4
.LFUN_8c1f4680_1a8:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f4680_1ac:
    .long	FUN_8c1f5cc0
.LFUN_8c1f4680_1b0:
    .long	_DAT_8c2388fc
.LFUN_8c1f4680_1b4:
    .long	_DAT_8c238860
.LFUN_8c1f4680_1b8:
    .long	0xc3500000
.LFUN_8c1f4680_1bc:
    .long	FUN_8c1f56e0
.LFUN_8c1f4680_1c0:
    .long	FUN_8c1f6c80
    .balign 32
    .size FUN_8c1f4680,.-FUN_8c1f4680
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5a60,"ax",@progbits
    .align 5
    .global FUN_8c1f5a60
    .type FUN_8c1f5a60,@function
FUN_8c1f5a60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5a60_58,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5a60_54,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f5a60_18
    mov	#-3,r0
    bra	.LFUN_8c1f5a60_4a
    nop
.LFUN_8c1f5a60_18:
    mov.l	.LFUN_8c1f5a60_58,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5a60_56,r0
    mov.l	@(r0,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f5a60_2e
    mov	#-1,r0
    bra	.LFUN_8c1f5a60_4a
    nop
.LFUN_8c1f5a60_2e:
    mov.l	.LFUN_8c1f5a60_5c,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5a60_40
    mov	#0,r0
    bra	.LFUN_8c1f5a60_4a
    nop
.LFUN_8c1f5a60_40:
    mov.l	.LFUN_8c1f5a60_60,r1
    mov.l	.LFUN_8c1f5a60_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5a60_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5a60_54:
    .short	0x0fc0
.LFUN_8c1f5a60_56:
    .short	0x10f4
.LFUN_8c1f5a60_58:
    .long	_DAT_8c3125b4
.LFUN_8c1f5a60_5c:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f5a60_60:
    .long	FUN_8c1f5cc0
.LFUN_8c1f5a60_64:
    .long	_DAT_8c2388fc
    .balign 32
    .size FUN_8c1f5a60,.-FUN_8c1f5a60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5ae0,"ax",@progbits
    .align 5
    .global FUN_8c1f5ae0
    .type FUN_8c1f5ae0,@function
FUN_8c1f5ae0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5ae0_24,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f5ae0_20,r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    mov.l	.LFUN_8c1f5ae0_28,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5ae0_20:
    .short	0x0fc0
    nop
.LFUN_8c1f5ae0_24:
    .long	_DAT_8c3125b4
.LFUN_8c1f5ae0_28:
    .long	_DAT_8c1f7ee0
    .balign 32
    .size FUN_8c1f5ae0,.-FUN_8c1f5ae0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5b20,"ax",@progbits
    .align 5
    .global FUN_8c1f5b20
    .type FUN_8c1f5b20,@function
FUN_8c1f5b20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#0,r10
.LFUN_8c1f5b20_14:
    mov.l	.LFUN_8c1f5b20_84,r1
    mov.l	@r1,r2
    mov	r10,r3
    shll2	r3
    mov.w	.LFUN_8c1f5b20_82,r1
    add	r1,r2
    mov.l	.LFUN_8c1f5b20_88,r0
    mov.l	@(r0,r3),r1
    mov	r2,r0
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f5b20_62
    mov	r10,r4
    mov.l	.LFUN_8c1f5b20_8c,r1
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	.LFUN_8c1f5b20_84,r13
    mov	#6,r1
    mul.l	r1,r10
    sts	macl,r9
    mov.w	.LFUN_8c1f5b20_82,r12
    mov.l	.LFUN_8c1f5b20_90,r11
.LFUN_8c1f5b20_42:
    mov.l	@r13,r1
    mov	r9,r0
    add	r8,r0
    add	r12,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f5b20_5a
    mov	r9,r4
    add	r8,r4
    mov	r10,r5
    jsr	@r11
    nop
.LFUN_8c1f5b20_5a:
    add	#1,r8
    mov	#5,r1
    cmp/gt	r1,r8
    bf	.LFUN_8c1f5b20_42
.LFUN_8c1f5b20_62:
    add	#1,r10
    mov	#3,r1
    cmp/gt	r1,r10
    bf	.LFUN_8c1f5b20_14
    mov	#0,r0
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
.LFUN_8c1f5b20_82:
    .short	0x0f90
.LFUN_8c1f5b20_84:
    .long	_DAT_8c3125b4
.LFUN_8c1f5b20_88:
    .long	__mp_RootDeviceNo
.LFUN_8c1f5b20_8c:
    .long	FUN_8c1f5920
.LFUN_8c1f5b20_90:
    .long	FUN_8c1f5a20
    .balign 32
    .size FUN_8c1f5b20,.-FUN_8c1f5b20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5bc0,"ax",@progbits
    .align 5
    .global FUN_8c1f5bc0
    .type FUN_8c1f5bc0,@function
FUN_8c1f5bc0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5bc0_d8,r1
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	.LFUN_8c1f5bc0_dc,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5bc0_d0,r0
    mov.l	@(r0,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f5bc0_52
    mov.l	.LFUN_8c1f5bc0_d8,r13
    mov.l	.LFUN_8c1f5bc0_e0,r12
    mov.l	.LFUN_8c1f5bc0_e4,r11
    mov.l	.LFUN_8c1f5bc0_dc,r9
    mov.w	.LFUN_8c1f5bc0_d2,r8
.LFUN_8c1f5bc0_34:
    jsr	@r13
    nop
    mov	r10,r4
    mov	r0,r5
    jsr	@r12
    nop
    cmp/gt	r11,r0
    bt	.LFUN_8c1f5bc0_52
    mov.l	@r9,r1
    add	r8,r1
    mov.l	@(56,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c1f5bc0_34
.LFUN_8c1f5bc0_52:
    mov.l	.LFUN_8c1f5bc0_dc,r9
    mov.l	@r9,r3
    mov.w	.LFUN_8c1f5bc0_d2,r8
    add	r8,r3
    mov.l	@(56,r3),r1
    mov	#0,r2
    mov.l	r2,@(24,r1)
    mov.l	@(56,r3),r1
    mov.l	r2,@(20,r1)
    mov.l	@(56,r3),r1
    mov.l	r2,@(16,r1)
    mov.l	@(56,r3),r1
    add	#124,r1
    mov.l	.LFUN_8c1f5bc0_e8,r2
    mov.l	r2,@(16,r1)
    mov.l	@(56,r3),r1
    add	#124,r1
    mov.l	.LFUN_8c1f5bc0_ec,r2
    mov.l	r2,@(4,r1)
    mov.l	@(56,r3),r2
    mov.l	.LFUN_8c1f5bc0_f0,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_8c1f5bc0_d8,r1
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	@r9,r1
    add	r8,r1
    mov.l	@(56,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f5bc0_b8
    mov.l	.LFUN_8c1f5bc0_d8,r13
    mov.l	.LFUN_8c1f5bc0_e0,r12
    mov.w	.LFUN_8c1f5bc0_d4,r11
.LFUN_8c1f5bc0_9a:
    jsr	@r13
    nop
    mov	r10,r4
    mov	r0,r5
    jsr	@r12
    nop
    cmp/gt	r11,r0
    bt	.LFUN_8c1f5bc0_b8
    mov.l	@r9,r1
    add	r8,r1
    mov.l	@(56,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c1f5bc0_9a
.LFUN_8c1f5bc0_b8:
    mov	#0,r0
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
.LFUN_8c1f5bc0_d0:
    .short	0x10f4
.LFUN_8c1f5bc0_d2:
    .short	0x10bc
.LFUN_8c1f5bc0_d4:
    .short	0x4268
    nop
.LFUN_8c1f5bc0_d8:
    .long	_syTmrGetCount
.LFUN_8c1f5bc0_dc:
    .long	_DAT_8c3125b4
.LFUN_8c1f5bc0_e0:
    .long	_syTmrDiffCount
.LFUN_8c1f5bc0_e4:
    .long	0x000186a0
.LFUN_8c1f5bc0_e8:
    .long	0x615540ff
.LFUN_8c1f5bc0_ec:
    .long	0xc3500000
.LFUN_8c1f5bc0_f0:
    .long	0x0cff0000
    .balign 32
    .size FUN_8c1f5bc0,.-FUN_8c1f5bc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5cc0,"ax",@progbits
    .align 5
    .global FUN_8c1f5cc0
    .type FUN_8c1f5cc0,@function
FUN_8c1f5cc0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-64,r15
    mov	r15,r14
    mov.l	r5,@(52,r14)
    mov.l	r6,@(56,r14)
    mov.l	r7,@(60,r14)
    mov	r14,r3
    add	#48,r3
    fmov	fr11,@r3
    add	#-4,r3
    fmov	fr10,@r3
    add	#-4,r3
    fmov	fr9,@r3
    add	#-4,r3
    fmov	fr8,@r3
    add	#-4,r3
    fmov	fr7,@r3
    add	#-4,r3
    fmov	fr6,@r3
    add	#-4,r3
    fmov	fr5,@r3
    add	#-4,r3
    fmov	fr4,@r3
    mov	r4,r5
    mov.l	.LFUN_8c1f5cc0_8c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5cc0_8a,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f5cc0_7c
    mov.l	r3,@(8,r14)
    mov	r14,r1
    add	#52,r1
    mov.l	r1,@(12,r14)
    mov.l	r1,@r14
    mov	r14,r2
    add	#64,r2
    mov.l	r2,@(4,r14)
    mov	#76,r7
    add	r14,r7
    mov.l	r7,@(16,r14)
    add	#-20,r15
    mov.l	.LFUN_8c1f5cc0_90,r8
    mov.l	r1,@r15
    mov.l	r2,@(4,r15)
    mov.l	r3,@(8,r15)
    mov.l	r1,@(12,r15)
    mov.l	r7,@(16,r15)
    mov.l	.LFUN_8c1f5cc0_94,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f5cc0_98,r1
    add	#20,r15
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5cc0_7c
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c1f5cc0_7c:
    add	#64,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f5cc0_8a:
    .short	0x10c8
.LFUN_8c1f5cc0_8c:
    .long	_DAT_8c3125b4
.LFUN_8c1f5cc0_90:
    .long	_DAT_8c2c23a4
.LFUN_8c1f5cc0_94:
    .long	_vsprintf
.LFUN_8c1f5cc0_98:
    .long	_DAT_8c261120
    .balign 32
    .size FUN_8c1f5cc0,.-FUN_8c1f5cc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5d60,"ax",@progbits
    .align 5
    .global FUN_8c1f5d60
    .type FUN_8c1f5d60,@function
FUN_8c1f5d60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5d60_1c,r2
    mov	#44,r1
    mul.l	r1,r4
    sts	macl,r1
    add	#40,r1
    mov.l	@r2,r2
    mov	r1,r0
    add	r2,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f5d60_1c:
    .long	_DAT_8c3125b4
    .size FUN_8c1f5d60,.-FUN_8c1f5d60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5de0,"ax",@progbits
    .align 5
    .global FUN_8c1f5de0
    .type FUN_8c1f5de0,@function
FUN_8c1f5de0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r8
    mov.l	.LFUN_8c1f5de0_2c,r1
    jsr	@r1
    nop
    mov.l	@(32,r0),r1
    cmp/eq	r8,r1
    bt	.LFUN_8c1f5de0_1c
    mov	#0,r0
    bra	.LFUN_8c1f5de0_1e
    nop
.LFUN_8c1f5de0_1c:
    mov	#1,r0
.LFUN_8c1f5de0_1e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5de0_2c:
    .long	FUN_8c1f5d60
    .balign 32
    .size FUN_8c1f5de0,.-FUN_8c1f5de0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5e20,"ax",@progbits
    .align 5
    .global FUN_8c1f5e20
    .type FUN_8c1f5e20,@function
FUN_8c1f5e20:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5e20_20,r1
    jsr	@r1
    nop
    mov	r0,r1
    add	#12,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f5e20_20:
    .long	FUN_8c1f5d60
    .balign 32
    .size FUN_8c1f5e20,.-FUN_8c1f5e20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4c60,"ax",@progbits
    .align 5
    .global FUN_8c1f4c60
    .type FUN_8c1f4c60,@function
FUN_8c1f4c60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4c60_20,r1
    jsr	@r1
    nop
    mov	r0,r2
    add	#13,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f4c60_20:
    .long	FUN_8c1f5d60
    .balign 32
    .size FUN_8c1f4c60,.-FUN_8c1f4c60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4ca0,"ax",@progbits
    .align 5
    .global FUN_8c1f4ca0
    .type FUN_8c1f4ca0,@function
FUN_8c1f4ca0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4ca0_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4ca0_16,r0
    shll16	r4
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4ca0_16:
    .short	0x10c0
.LFUN_8c1f4ca0_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4ca0,.-FUN_8c1f4ca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4cc0,"ax",@progbits
    .align 5
    .global FUN_8c1f4cc0
    .type FUN_8c1f4cc0,@function
FUN_8c1f4cc0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4cc0_1c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4cc0_18,r0
    mov.l	@(r0,r1),r1
    mov	r1,r0
    shlr16	r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4cc0_18:
    .short	0x10c0
    nop
.LFUN_8c1f4cc0_1c:
    .long	_DAT_8c3125b4
    .size FUN_8c1f4cc0,.-FUN_8c1f4cc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4ce0,"ax",@progbits
    .align 5
    .global FUN_8c1f4ce0
    .type FUN_8c1f4ce0,@function
FUN_8c1f4ce0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov.l	.LFUN_8c1f4ce0_20,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4ce0_1c,r2
    mov	#1,r3
    and	r0,r3
    mov	r1,r0
    mov.l	r3,@(r0,r2)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4ce0_1c:
    .short	0x10c4
    nop
.LFUN_8c1f4ce0_20:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4ce0,.-FUN_8c1f4ce0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4d20,"ax",@progbits
    .align 5
    .global FUN_8c1f4d20
    .type FUN_8c1f4d20,@function
FUN_8c1f4d20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4d20_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4d20_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4d20_14:
    .short	0x10c4
    nop
.LFUN_8c1f4d20_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4d20,.-FUN_8c1f4d20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4d40,"ax",@progbits
    .align 5
    .global FUN_8c1f4d40
    .type FUN_8c1f4d40,@function
FUN_8c1f4d40:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4d40_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4d40_14,r0
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4d40_14:
    .short	0x10cc
    nop
.LFUN_8c1f4d40_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4d40,.-FUN_8c1f4d40
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4d60,"ax",@progbits
    .align 5
    .global FUN_8c1f4d60
    .type FUN_8c1f4d60,@function
FUN_8c1f4d60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4d60_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4d60_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4d60_14:
    .short	0x10cc
    nop
.LFUN_8c1f4d60_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4d60,.-FUN_8c1f4d60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4d80,"ax",@progbits
    .align 5
    .global FUN_8c1f4d80
    .type FUN_8c1f4d80,@function
FUN_8c1f4d80:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4d80_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4d80_14,r0
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4d80_14:
    .short	0x10d0
    nop
.LFUN_8c1f4d80_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4d80,.-FUN_8c1f4d80
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4e00,"ax",@progbits
    .align 5
    .global FUN_8c1f4e00
    .type FUN_8c1f4e00,@function
FUN_8c1f4e00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4e00_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4e00_14,r0
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4e00_14:
    .short	0x10c8
    nop
.LFUN_8c1f4e00_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4e00,.-FUN_8c1f4e00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4e20,"ax",@progbits
    .align 5
    .global FUN_8c1f4e20
    .type FUN_8c1f4e20,@function
FUN_8c1f4e20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4e20_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4e20_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4e20_14:
    .short	0x10c8
    nop
.LFUN_8c1f4e20_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4e20,.-FUN_8c1f4e20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4e40,"ax",@progbits
    .align 5
    .global FUN_8c1f4e40
    .type FUN_8c1f4e40,@function
FUN_8c1f4e40:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4e40_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4e40_14,r0
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4e40_14:
    .short	0x10d8
    nop
.LFUN_8c1f4e40_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4e40,.-FUN_8c1f4e40
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4e60,"ax",@progbits
    .align 5
    .global FUN_8c1f4e60
    .type FUN_8c1f4e60,@function
FUN_8c1f4e60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4e60_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4e60_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4e60_14:
    .short	0x10d8
    nop
.LFUN_8c1f4e60_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4e60,.-FUN_8c1f4e60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4e80,"ax",@progbits
    .align 5
    .global FUN_8c1f4e80
    .type FUN_8c1f4e80,@function
FUN_8c1f4e80:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4e80_1c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4e80_18,r2
    add	r2,r1
    mov.l	r4,@(36,r1)
    mov.l	r4,@(40,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4e80_18:
    .short	0x10bc
    nop
.LFUN_8c1f4e80_1c:
    .long	_DAT_8c3125b4
    .size FUN_8c1f4e80,.-FUN_8c1f4e80
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4ea0,"ax",@progbits
    .align 5
    .global FUN_8c1f4ea0
    .type FUN_8c1f4ea0,@function
FUN_8c1f4ea0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4ea0_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4ea0_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4ea0_14:
    .short	0x10e4
    nop
.LFUN_8c1f4ea0_18:
    .long	_DAT_8c3125b4
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4ea0_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4ea0_34,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4ea0_34:
    .short	0x10b0
    nop
.LFUN_8c1f4ea0_38:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4ea0,.-FUN_8c1f4ea0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4ee0,"ax",@progbits
    .align 5
    .global FUN_8c1f4ee0
    .type FUN_8c1f4ee0,@function
FUN_8c1f4ee0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4ee0_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4ee0_14,r0
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4ee0_14:
    .short	0x10dc
    nop
.LFUN_8c1f4ee0_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4ee0,.-FUN_8c1f4ee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4f00,"ax",@progbits
    .align 5
    .global FUN_8c1f4f00
    .type FUN_8c1f4f00,@function
FUN_8c1f4f00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4f00_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4f00_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4f00_14:
    .short	0x10dc
    nop
.LFUN_8c1f4f00_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4f00,.-FUN_8c1f4f00
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4f20,"ax",@progbits
    .align 5
    .global FUN_8c1f4f20
    .type FUN_8c1f4f20,@function
FUN_8c1f4f20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4f20_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4f20_14,r0
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4f20_14:
    .short	0x0fac
    nop
.LFUN_8c1f4f20_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4f20,.-FUN_8c1f4f20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4f40,"ax",@progbits
    .align 5
    .global FUN_8c1f4f40
    .type FUN_8c1f4f40,@function
FUN_8c1f4f40:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4f40_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4f40_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4f40_14:
    .short	0x0fb0
    nop
.LFUN_8c1f4f40_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f4f40,.-FUN_8c1f4f40
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f6160,"ax",@progbits
    .align 5
    .global FUN_8c1f6160
    .type FUN_8c1f6160,@function
FUN_8c1f6160:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6160_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f6160_14,r0
    mov.l	r4,@(r0,r1)
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f6160_14:
    .short	0x0fbc
    nop
.LFUN_8c1f6160_18:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f6160,.-FUN_8c1f6160
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4f80,"ax",@progbits
    .align 5
    .global FUN_8c1f4f80
    .type FUN_8c1f4f80,@function
FUN_8c1f4f80:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4f80_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4f80_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4f80_14:
    .short	0x0fbc
    nop
.LFUN_8c1f4f80_18:
    .long	_DAT_8c3125b4
    .balign 32, 0
    .size FUN_8c1f4f80,.-FUN_8c1f4f80
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4fa0,"ax",@progbits
    .align 5
    .global FUN_8c1f4fa0
    .type FUN_8c1f4fa0,@function
FUN_8c1f4fa0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4fa0_218,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4fa0_1fe,r2
    add	r2,r1
    mov	#0,r2
    mov.l	r2,@(56,r1)
    mov.l	r2,@(60,r1)
    mov	#0,r8
    mov	#23,r5
    mov.l	.LFUN_8c1f4fa0_218,r10
    mov.w	.LFUN_8c1f4fa0_200,r9
    mov.w	.LFUN_8c1f4fa0_202,r4
.LFUN_8c1f4fa0_2c:
    mov.l	@r10,r3
    mov	r8,r0
    shll2	r0
    mov	r3,r7
    add	r9,r7
    mov	r7,r6
    add	#44,r6
    mov	r8,r1
    shll8	r1
    shll2	r1
    mov.l	@(12,r7),r2
    add	r2,r1
    mov.l	r1,@(r0,r6)
    add	r4,r3
    add	#12,r3
    mov	r8,r1
    add	#24,r1
    shll8	r1
    shll2	r1
    mov.l	@(12,r7),r2
    add	r2,r1
    mov.l	r1,@(r0,r3)
    add	#1,r8
    cmp/gt	r5,r8
    bf	.LFUN_8c1f4fa0_2c
    mov.l	.LFUN_8c1f4fa0_218,r9
    mov.l	@r9,r4
    mov.w	.LFUN_8c1f4fa0_1fe,r1
    mov	r4,r6
    add	r1,r6
    mov.w	.LFUN_8c1f4fa0_200,r1
    mov	r4,r3
    add	r1,r3
    mov.l	@(8,r3),r7
    mov.l	r7,@(44,r6)
    mov.l	@(8,r3),r1
    mov.w	.LFUN_8c1f4fa0_204,r2
    add	r2,r1
    mov.l	r1,@(48,r6)
    mov.l	r7,@(16,r3)
    mov.l	.LFUN_8c1f4fa0_21c,r8
    add	#4,r4
    mov	#0,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	@r9,r4
    mov.w	.LFUN_8c1f4fa0_206,r6
    add	#40,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	#0,r8
    mov	r9,r13
    mov	#120,r12
    mov.w	.LFUN_8c1f4fa0_208,r11
    mov.l	.LFUN_8c1f4fa0_220,r10
    mov	#23,r9
.LFUN_8c1f4fa0_a0:
    mul.l	r12,r8
    sts	macl,r4
    add	r11,r4
    mov.l	@r13,r1
    add	r1,r4
    jsr	@r10
    nop
    add	#1,r8
    cmp/gt	r9,r8
    bf	.LFUN_8c1f4fa0_a0
    mov	#0,r8
    mov	#23,r2
    mov.l	.LFUN_8c1f4fa0_218,r6
    mov.w	.LFUN_8c1f4fa0_20a,r7
    mov	#0,r3
.LFUN_8c1f4fa0_be:
    mov.l	@r6,r1
    add	r7,r1
    mov	r1,r0
    mov.b	r3,@(r0,r8)
    add	#1,r8
    cmp/gt	r2,r8
    bf	.LFUN_8c1f4fa0_be
    mov.l	.LFUN_8c1f4fa0_224,r5
    mov	#4,r6
    mov.l	.LFUN_8c1f4fa0_228,r1
    mov	r14,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f4fa0_22c,r1
    mov.l	@r1,r1
    extu.b	r1,r1
    mov	#1,r2
    cmp/gt	r2,r1
    mov	#15,r10
    bt	.LFUN_8c1f4fa0_e8
    mov	#7,r10
.LFUN_8c1f4fa0_e8:
    mov	#0,r8
    mov	#82,r13
    mov	#4,r12
    mov	#3,r11
.LFUN_8c1f4fa0_f0:
    mov	r14,r0
    mov.b	@(r0,r8),r1
    tst	r10,r1
    bt	.LFUN_8c1f4fa0_12c
    mov.l	.LFUN_8c1f4fa0_218,r2
    mov.l	@r2,r1
    mov	#6,r0
    mul.l	r0,r8
    sts	macl,r0
    mov.w	.LFUN_8c1f4fa0_20a,r2
    add	r2,r1
    mov.b	r13,@(r0,r1)
    mov	#0,r3
    mov	r12,r6
    mov.l	.LFUN_8c1f4fa0_218,r9
    mov	#6,r1
    mul.l	r1,r8
    sts	macl,r7
    mov	r2,r4
    mov	#69,r5
.LFUN_8c1f4fa0_118:
    mov.l	@r9,r2
    mov	r7,r1
    add	r3,r1
    mov	r1,r0
    add	#1,r0
    add	r4,r2
    mov.b	r5,@(r0,r2)
    add	#1,r3
    cmp/gt	r6,r3
    bf	.LFUN_8c1f4fa0_118
.LFUN_8c1f4fa0_12c:
    add	#1,r8
    cmp/gt	r11,r8
    bf	.LFUN_8c1f4fa0_f0
    mov.l	.LFUN_8c1f4fa0_218,r7
    mov.l	@r7,r4
    mov.w	.LFUN_8c1f4fa0_20c,r12
    mov	r4,r3
    add	r12,r3
    mov.l	.LFUN_8c1f4fa0_230,r1
    mov.l	r1,@(4,r3)
    mov.w	.LFUN_8c1f4fa0_200,r1
    mov	r4,r5
    add	r1,r5
    mov	#0,r2
    mov.l	r2,@(32,r5)
    mov.l	r2,@(28,r5)
    mov	#1,r1
    mov.l	r1,@(36,r5)
    mov.l	r2,@(12,r3)
    mov.l	r2,@(48,r3)
    mov.l	r2,@(44,r3)
    mov	#5,r6
    mov.l	r6,@(16,r3)
    mov.l	r2,@(20,r3)
    mov	#10,r1
    mov.l	r1,@(28,r3)
    mov.l	r6,@(32,r3)
    mov.l	r2,@(36,r3)
    mov.l	r2,@(40,r3)
    mov.w	.LFUN_8c1f4fa0_20e,r1
    add	r4,r1
    mov.l	r2,@(48,r1)
    mov.l	r2,@(52,r1)
    mov.l	r2,@(0,r5)
    add	#3,r4
    mov	#80,r1
    mov.b	r1,@r4
    mov.l	@r7,r1
    add	#2,r1
    mov	#79,r6
    mov.b	r6,@r1
    mov.l	@r7,r1
    add	#1,r1
    mov	#82,r4
    mov.b	r4,@r1
    mov.l	@r7,r1
    mov	#84,r3
    mov.b	r3,@r1
    mov.l	@r7,r1
    add	#39,r1
    mov	#68,r13
    mov.b	r13,@r1
    mov.l	@r7,r1
    add	#38,r1
    mov	#69,r8
    mov.b	r8,@r1
    mov.l	@r7,r1
    add	#37,r1
    mov	#86,r2
    mov.b	r2,@r1
    mov.l	@r7,r1
    add	#36,r1
    mov	#32,r10
    mov.b	r10,@r1
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f4fa0_210,r5
    mov	#73,r1
    mov	r2,r0
    mov.b	r1,@(r0,r5)
    mov.l	@r7,r1
    mov.w	.LFUN_8c1f4fa0_212,r2
    mov	#78,r5
    mov	r1,r0
    mov.b	r5,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	#70,r9
    mov	r1,r0
    mov.b	r9,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	r1,r0
    mov.b	r6,@(r0,r2)
    mov.l	@r7,r1
    mov.w	.LFUN_8c1f4fa0_214,r2
    mov	r1,r0
    mov.b	r8,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	r1,r0
    mov.b	r5,@(r0,r2)
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f4fa0_216,r11
    mov	#66,r1
    mov	r2,r0
    mov.b	r1,@(r0,r11)
    mov.l	@r7,r2
    add	#-1,r11
    mov	#76,r1
    mov	r2,r0
    mov.b	r1,@(r0,r11)
    mov.l	@r7,r2
    add	#31,r11
    bra	.LFUN_8c1f4fa0_240
    nop
.LFUN_8c1f4fa0_1fe:
    .short	0x107c
.LFUN_8c1f4fa0_200:
    .short	0x0fbc
.LFUN_8c1f4fa0_202:
    .short	0x103c
.LFUN_8c1f4fa0_204:
    .short	0x3000
.LFUN_8c1f4fa0_206:
    .short	0x0108
.LFUN_8c1f4fa0_208:
    .short	0x044c
.LFUN_8c1f4fa0_20a:
    .short	0x0f90
.LFUN_8c1f4fa0_20c:
    .short	0x10bc
.LFUN_8c1f4fa0_20e:
    .short	0x0f7c
.LFUN_8c1f4fa0_210:
    .short	0x044b
.LFUN_8c1f4fa0_212:
    .short	0x044a
.LFUN_8c1f4fa0_214:
    .short	0x0f8f
.LFUN_8c1f4fa0_216:
    .short	0x0f8d
.LFUN_8c1f4fa0_218:
    .long	_DAT_8c3125b4
.LFUN_8c1f4fa0_21c:
    .long	FUN_8c1f7e60
.LFUN_8c1f4fa0_220:
    .long	FUN_8c1f5da0
.LFUN_8c1f4fa0_224:
    .long	_DAT_8c238924
.LFUN_8c1f4fa0_228:
    .long	_memcpy
.LFUN_8c1f4fa0_22c:
    .long	0xa05f689c
.LFUN_8c1f4fa0_230:
    .long	0xc3500000
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f4fa0_240:
    mov	#83,r1
    mov	r2,r0
    mov.b	r1,@(r0,r11)
    mov.l	@r7,r1
    mov.w	.LFUN_8c1f4fa0_328,r2
    mov	r1,r0
    mov.b	r3,@(r0,r2)
    mov.l	@r7,r1
    add	#-2,r11
    mov	#65,r2
    mov	r1,r0
    mov.b	r2,@(r0,r11)
    mov.l	@r7,r1
    add	#-1,r11
    mov	r1,r0
    mov.b	r3,@(r0,r11)
    mov.l	@r7,r1
    add	#63,r11
    mov	r1,r0
    mov.b	r4,@(r0,r11)
    mov.l	@r7,r1
    add	#-1,r11
    mov	r1,r0
    mov.b	r2,@(r0,r11)
.LFUN_8c1f4fa0_270:
    mov.l	@r7,r1
    mov.w	.LFUN_8c1f4fa0_32a,r2
    mov	r1,r0
    mov.b	r13,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	r1,r0
    mov.b	r4,@(r0,r2)
    mov.l	@r7,r1
    mov.w	.LFUN_8c1f4fa0_32c,r2
    mov	r1,r0
    mov.b	r3,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	r1,r0
    mov.b	r6,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	#85,r6
    mov	r1,r0
    mov.b	r6,@(r0,r2)
    mov.l	@r7,r1
    mov	r1,r0
    mov.b	r3,@(r0,r12)
    mov.l	@r7,r1
    add	#26,r2
    mov	r1,r0
    mov.b	r13,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	r1,r0
    mov.b	r4,@(r0,r2)
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f4fa0_32e,r3
    mov	#81,r1
    mov	r2,r0
    mov.b	r1,@(r0,r3)
    mov.l	@r7,r1
    add	#-1,r3
    mov	#67,r2
    mov	r1,r0
    mov.b	r2,@(r0,r3)
    mov.l	@r7,r1
    add	#31,r3
    mov	r1,r0
    mov.b	r9,@(r0,r3)
    mov.l	@r7,r1
    add	#-1,r3
    mov	r1,r0
    mov.b	r6,@(r0,r3)
    mov.l	@r7,r1
    add	#-1,r3
    mov	r1,r0
    mov.b	r5,@(r0,r3)
    mov.l	@r7,r1
    add	#-1,r3
    mov	r1,r0
    mov.b	r2,@(r0,r3)
    mov.l	@r7,r1
    mov.w	.LFUN_8c1f4fa0_330,r2
    mov	r1,r0
    mov.b	r8,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
.LFUN_8c1f4fa0_2f0:
    mov	r1,r0
    mov.b	r5,@(r0,r2)
    mov.l	@r7,r1
    add	#-1,r2
    mov	r1,r0
    mov.b	r13,@(r0,r2)
    mov.l	@r7,r1
    mov.w	.LFUN_8c1f4fa0_332,r0
    mov.b	r10,@(r0,r1)
    mov.l	.LFUN_8c1f4fa0_334,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f4fa0_338,r1
    jsr	@r1
    nop
    add	#4,r14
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
.LFUN_8c1f4fa0_328:
    .short	0x0faa
.LFUN_8c1f4fa0_32a:
    .short	0x0fe5
.LFUN_8c1f4fa0_32c:
    .short	0x10bf
.LFUN_8c1f4fa0_32e:
    .short	0x10d5
.LFUN_8c1f4fa0_330:
    .short	0x10fb
.LFUN_8c1f4fa0_332:
    .short	0x10f8
.LFUN_8c1f4fa0_334:
    .long	FUN_8c1f4ce0
.LFUN_8c1f4fa0_338:
    .long	FUN_8c1f6cc0
    .balign 32
    .size FUN_8c1f4fa0,.-FUN_8c1f4fa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f52e0,"ax",@progbits
    .align 5
    .global FUN_8c1f52e0
    .type FUN_8c1f52e0,@function
FUN_8c1f52e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f52e0_4c,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f52e0_46,r1
    add	r1,r3
    mov.l	@(28,r3),r1
    shll2	r1
    mov.l	@(16,r3),r2
    add	r2,r1
    mov.l	r1,@(16,r3)
    mov	#0,r2
    cmp/ge	r4,r2
    bt	.LFUN_8c1f52e0_28
    mov.w	.LFUN_8c1f52e0_48,r3
.LFUN_8c1f52e0_1e:
    mov.l	r3,@r1
    add	#4,r1
    add	#1,r2
    cmp/ge	r4,r2
    bf	.LFUN_8c1f52e0_1e
.LFUN_8c1f52e0_28:
    mov.l	.LFUN_8c1f52e0_4c,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f52e0_46,r1
    add	r1,r3
    mov.l	r4,@(28,r3)
    mov	r4,r1
    shll2	r1
    mov.l	@(32,r3),r2
    add	r2,r1
    mov.l	r1,@(32,r3)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f52e0_46:
    .short	0x0fbc
.LFUN_8c1f52e0_48:
    .short	0x0700
    nop
.LFUN_8c1f52e0_4c:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f52e0,.-FUN_8c1f52e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f5340,"ax",@progbits
    .align 5
    .global FUN_8c1f5340
    .type FUN_8c1f5340,@function
FUN_8c1f5340:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r15,r14
    mov.l	r4,@r14
    mov.l	r6,@(8,r14)
    mov	r7,r10
    extu.b	r5,r5
    mov.l	r5,@(4,r14)
    mov.l	.LFUN_8c1f5340_1d4,r1
    mov.l	@r1,r1
    mov	#44,r2
    mul.l	r2,r4
    sts	macl,r2
    add	r2,r1
    add	#46,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f5340_38
    mov	#-1,r0
    bra	.LFUN_8c1f5340_25c
    nop
.LFUN_8c1f5340_38:
    mov.l	.LFUN_8c1f5340_1d4,r3
    mov.l	@r3,r1
    mov	#44,r2
    mov.l	@r14,r0
    mul.l	r2,r0
    sts	macl,r2
    add	r2,r1
    add	#46,r1
    mov	#4,r2
    add	r14,r2
    mov.b	@r2,r2
    mov.b	r2,@r1
    mov.l	@(52,r14),r11
    add	r10,r11
    mov	r11,r7
    add	#3,r7
    mov.l	r7,@(12,r14)
    mov.l	.LFUN_8c1f5340_1d8,r1
    mov.b	@(r0,r1),r1
    extu.b	r1,r13
    mov.w	.LFUN_8c1f5340_1ca,r12
    and	r13,r12
    mov	#-6,r1
    mov	r12,r0
    shld	r1,r0
    mov	#3,r9
    and	r0,r9
    mov.l	@r3,r3
    mov.w	.LFUN_8c1f5340_1cc,r0
    mov.l	@(r0,r3),r4
    cmp/pl	r4
    bf	.LFUN_8c1f5340_96
    mov.w	.LFUN_8c1f5340_1ce,r1
    add	r1,r3
    mov.l	@(28,r3),r1
    cmp/pl	r1
    bf	.LFUN_8c1f5340_96
    mov.l	@(16,r3),r1
    mov.l	@r1,r1
    swap.w	r1,r0
    exts.w	r0,r0
    and	#3,r0
    cmp/eq	r0,r9
    bf	.LFUN_8c1f5340_96
    mov.l	.LFUN_8c1f5340_1dc,r1
    jsr	@r1
    nop
.LFUN_8c1f5340_96:
    mov.l	.LFUN_8c1f5340_1d4,r0
    mov.l	@r0,r2
    mov.w	.LFUN_8c1f5340_1ce,r6
    add	r6,r2
    mov.l	@(28,r2),r1
    mov	r1,r7
    shll2	r7
    mov.l	@(16,r2),r0
    mov	r7,r3
    add	r0,r3
    mov.l	r3,@(16,r2)
    mov	r9,r1
    shll16	r1
    extu.b	r11,r8
    or	r8,r1
    mov.l	r1,@(r0,r7)
    mov	r3,r9
    add	#4,r9
    mov.l	.LFUN_8c1f5340_1d4,r1
    mov.l	@r1,r2
    mov.l	@r14,r7
    shll2	r7
    mov.w	.LFUN_8c1f5340_1d0,r0
    mov.l	@(r0,r2),r3
    mov	#96,r1
    mul.l	r1,r3
    sts	macl,r1
    mov	r7,r0
    add	r1,r0
    add	r6,r2
    add	#44,r2
    mov.l	.LFUN_8c1f5340_1e0,r1
    mov.l	@(r0,r2),r4
    jsr	@r1
    nop
    mov.l	r0,@r9
    add	#4,r9
    mov.l	@(8,r14),r6
    mov.l	.LFUN_8c1f5340_1d4,r2
    mov.l	@r2,r1
    mov.w	.LFUN_8c1f5340_1d2,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5340_120
    mov.l	@(4,r14),r1
    shll16	r1
    shll8	r1
    mov	r13,r2
    shll16	r2
    or	r2,r1
    mov	r12,r2
    shll8	r2
    or	r2,r1
    or	r8,r1
    mov.l	r1,@r9
    add	#4,r9
    mov	#0,r7
    cmp/ge	r10,r7
    bt	.LFUN_8c1f5340_174
.LFUN_8c1f5340_10c:
    mov.l	@r6+,r1
    mov.l	r1,@r9
    add	#4,r9
    add	#1,r7
    cmp/ge	r10,r7
    bf	.LFUN_8c1f5340_10c
    bra	.LFUN_8c1f5340_174
    nop
    nop
    nop
.LFUN_8c1f5340_120:
    mov	r11,r1
    shll16	r1
    shll8	r1
    mov	r12,r2
    shll16	r2
    or	r2,r1
    mov	r13,r2
    shll8	r2
    or	r2,r1
    mov.l	@(4,r14),r3
    or	r3,r1
    mov.l	r1,@r9
    add	#4,r9
    mov	#0,r7
    cmp/ge	r10,r7
    bt	.LFUN_8c1f5340_174
    mov.l	.LFUN_8c1f5340_1e4,r11
    mov.l	.LFUN_8c1f5340_1e8,r8
    mov	#-8,r0
    mov.l	.LFUN_8c1f5340_1ec,r4
    mov	#-24,r5
.LFUN_8c1f5340_14a:
    mov.l	@r6+,r3
    mov	r3,r2
    shll16	r2
    shll8	r2
    and	r11,r2
    mov	r3,r1
    shll8	r1
    and	r8,r1
    or	r1,r2
    mov	r3,r1
    shad	r0,r1
    and	r4,r1
    or	r1,r2
    shad	r5,r3
    extu.b	r3,r3
    or	r3,r2
    mov.l	r2,@r9
    add	#1,r7
    add	#4,r9
    cmp/ge	r10,r7
    bf	.LFUN_8c1f5340_14a
.LFUN_8c1f5340_174:
    mov.l	.LFUN_8c1f5340_1d4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f5340_1d2,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f5340_200
    mov.l	@(48,r14),r3
    mov	#0,r7
    mov.l	@(52,r14),r0
    cmp/ge	r0,r7
    bt	.LFUN_8c1f5340_218
    mov.l	.LFUN_8c1f5340_1e4,r4
    mov.l	.LFUN_8c1f5340_1e8,r5
    mov.l	.LFUN_8c1f5340_1ec,r6
.LFUN_8c1f5340_190:
    mov	r3,r1
    mov.b	@r1+,r2
    shll16	r2
    shll8	r2
    and	r4,r2
    mov.b	@r1,r1
    shll16	r1
    and	r5,r1
    or	r1,r2
    mov	r3,r1
    add	#2,r1
    mov.b	@r1,r1
    shll8	r1
    and	r6,r1
    or	r1,r2
    mov	r3,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    or	r1,r2
    mov.l	r2,@r9
    add	#4,r9
    add	#4,r3
    add	#1,r7
    mov.l	@(52,r14),r1
    cmp/ge	r1,r7
    bf	.LFUN_8c1f5340_190
    bra	.LFUN_8c1f5340_218
    nop
.LFUN_8c1f5340_1ca:
    .short	0x00c0
.LFUN_8c1f5340_1cc:
    .short	0x10cc
.LFUN_8c1f5340_1ce:
    .short	0x0fbc
.LFUN_8c1f5340_1d0:
    .short	0x10b4
.LFUN_8c1f5340_1d2:
    .short	0x10c4
.LFUN_8c1f5340_1d4:
    .long	_DAT_8c3125b4
.LFUN_8c1f5340_1d8:
    .long	__mp_Per2APTable
.LFUN_8c1f5340_1dc:
    .long	FUN_8c1f52e0
.LFUN_8c1f5340_1e0:
    .long	FUN_8c1f6c80
.LFUN_8c1f5340_1e4:
    .long	0xff000000
.LFUN_8c1f5340_1e8:
    .long	0x00ff0000
.LFUN_8c1f5340_1ec:
    .long	0x0000ff00
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f5340_200:
    mov.l	@(48,r14),r2
    mov	#0,r7
    mov.l	@(52,r14),r3
    cmp/ge	r3,r7
    bt	.LFUN_8c1f5340_218
.LFUN_8c1f5340_20a:
    mov.l	@r2+,r1
    mov.l	r1,@r9
    add	#4,r9
    add	#1,r7
    mov.l	@(52,r14),r0
    cmp/ge	r0,r7
    bf	.LFUN_8c1f5340_20a
.LFUN_8c1f5340_218:
    mov.l	.LFUN_8c1f5340_278,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f5340_274,r1
    mov	r3,r7
    add	r1,r7
    mov.l	@(12,r14),r1
    mov.l	r1,@(28,r7)
    shll2	r1
    mov.l	@(32,r7),r2
    add	r2,r1
    mov.l	r1,@(32,r7)
    mov	#44,r1
    mov.l	@r14,r2
    mul.l	r1,r2
    sts	macl,r0
    add	#64,r3
    mov.l	@(36,r7),r1
    mov.l	r1,@(r0,r3)
    add	#1,r1
    mov.l	.LFUN_8c1f5340_27c,r2
    and	r2,r1
    mov.l	r1,@(36,r7)
    tst	r1,r1
    bf	.LFUN_8c1f5340_24c
    mov	#1,r1
    mov.l	r1,@(36,r7)
.LFUN_8c1f5340_24c:
    mov.l	.LFUN_8c1f5340_278,r1
    mov.l	@r1,r2
    mov	#44,r1
    mov.l	@r14,r3
    mul.l	r1,r3
    sts	macl,r0
    add	#64,r2
    mov.l	@(r0,r2),r0
.LFUN_8c1f5340_25c:
    add	#16,r14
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
.LFUN_8c1f5340_274:
    .short	0x0fbc
    nop
.LFUN_8c1f5340_278:
    .long	_DAT_8c3125b4
.LFUN_8c1f5340_27c:
    .long	0x7fffffff
    .size FUN_8c1f5340,.-FUN_8c1f5340
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f55c0,"ax",@progbits
    .align 5
    .global FUN_8c1f55c0
    .type FUN_8c1f55c0,@function
FUN_8c1f55c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r15,r14
    mov.l	r4,@r14
    mov.l	r6,@(8,r14)
    mov	r7,r10
    extu.b	r5,r5
    mov.l	r5,@(4,r14)
    mov.l	@(52,r14),r11
    add	r10,r11
    mov	r11,r0
    add	#3,r0
    mov.l	r0,@(12,r14)
    mov.l	.LFUN_8c1f55c0_1b4,r1
    mov	r4,r0
    mov.b	@(r0,r1),r1
    extu.b	r1,r13
    mov.w	.LFUN_8c1f55c0_1aa,r12
    and	r13,r12
    mov	#-6,r1
    mov	r12,r0
    shld	r1,r0
    mov	#3,r9
    and	r0,r9
    mov.l	.LFUN_8c1f55c0_1b8,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f55c0_1ac,r0
    mov.l	@(r0,r2),r4
    cmp/pl	r4
    bf	.LFUN_8c1f55c0_68
    mov.w	.LFUN_8c1f55c0_1ae,r1
    add	r1,r2
    mov.l	@(28,r2),r1
    cmp/pl	r1
    bf	.LFUN_8c1f55c0_68
    mov.l	@(16,r2),r1
    mov.l	@r1,r1
    swap.w	r1,r0
    exts.w	r0,r0
    and	#3,r0
    cmp/eq	r0,r9
    bf	.LFUN_8c1f55c0_68
    mov.l	.LFUN_8c1f55c0_1bc,r1
    jsr	@r1
    nop
.LFUN_8c1f55c0_68:
    mov.l	.LFUN_8c1f55c0_1b8,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f55c0_1ae,r6
    add	r6,r2
    mov.l	@(28,r2),r1
    mov	r1,r7
    shll2	r7
    mov.l	@(16,r2),r0
    mov	r7,r3
    add	r0,r3
    mov.l	r3,@(16,r2)
    mov	r9,r1
    shll16	r1
    extu.b	r11,r8
    or	r8,r1
    mov.l	r1,@(r0,r7)
    mov	r3,r9
    add	#4,r9
    mov.l	.LFUN_8c1f55c0_1b8,r0
    mov.l	@r0,r2
    mov.l	@r14,r7
    shll2	r7
    mov.w	.LFUN_8c1f55c0_1b0,r0
    mov.l	@(r0,r2),r3
    mov	#96,r1
    mul.l	r1,r3
    sts	macl,r1
    mov	r7,r0
    add	r1,r0
    add	r6,r2
    add	#44,r2
    mov.l	.LFUN_8c1f55c0_1c0,r1
    mov.l	@(r0,r2),r4
    jsr	@r1
    nop
    mov.l	r0,@r9
    add	#4,r9
    mov.l	@(8,r14),r6
    mov.l	.LFUN_8c1f55c0_1b8,r2
    mov.l	@r2,r1
    mov.w	.LFUN_8c1f55c0_1b2,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f55c0_100
    mov.l	@(4,r14),r1
    shll16	r1
    shll8	r1
    mov	r13,r2
    shll16	r2
    or	r2,r1
    mov	r12,r2
    shll8	r2
    or	r2,r1
    or	r8,r1
    mov.l	r1,@r9
    add	#4,r9
    mov	#0,r7
    cmp/ge	r10,r7
    bt	.LFUN_8c1f55c0_154
.LFUN_8c1f55c0_de:
    mov.l	@r6+,r1
    mov.l	r1,@r9
    add	#4,r9
    add	#1,r7
    cmp/ge	r10,r7
    bf	.LFUN_8c1f55c0_de
    bra	.LFUN_8c1f55c0_154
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
.LFUN_8c1f55c0_100:
    mov	r11,r1
    shll16	r1
    shll8	r1
    mov	r12,r2
    shll16	r2
    or	r2,r1
    mov	r13,r2
    shll8	r2
    or	r2,r1
    mov.l	@(4,r14),r0
    or	r0,r1
    mov.l	r1,@r9
    add	#4,r9
    mov	#0,r7
    cmp/ge	r10,r7
    bt	.LFUN_8c1f55c0_154
    mov.l	.LFUN_8c1f55c0_1c4,r11
    mov.l	.LFUN_8c1f55c0_1c8,r8
    mov	#-8,r0
    mov.l	.LFUN_8c1f55c0_1cc,r4
    mov	#-24,r5
.LFUN_8c1f55c0_12a:
    mov.l	@r6+,r3
    mov	r3,r2
    shll16	r2
    shll8	r2
    and	r11,r2
    mov	r3,r1
    shll8	r1
    and	r8,r1
    or	r1,r2
    mov	r3,r1
    shad	r0,r1
    and	r4,r1
    or	r1,r2
    shad	r5,r3
    extu.b	r3,r3
    or	r3,r2
    mov.l	r2,@r9
    add	#1,r7
    add	#4,r9
    cmp/ge	r10,r7
    bf	.LFUN_8c1f55c0_12a
.LFUN_8c1f55c0_154:
    mov.l	.LFUN_8c1f55c0_1b8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f55c0_1b2,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f55c0_1e0
    mov.l	@(48,r14),r3
    mov	#0,r7
    mov.l	@(52,r14),r1
    cmp/ge	r1,r7
    bt	.LFUN_8c1f55c0_1f8
    mov.l	.LFUN_8c1f55c0_1c4,r4
    mov.l	.LFUN_8c1f55c0_1c8,r5
    mov.l	.LFUN_8c1f55c0_1cc,r6
.LFUN_8c1f55c0_170:
    mov	r3,r1
    mov.b	@r1+,r2
    shll16	r2
    shll8	r2
    and	r4,r2
    mov.b	@r1,r1
    shll16	r1
    and	r5,r1
    or	r1,r2
    mov	r3,r1
    add	#2,r1
    mov.b	@r1,r1
    shll8	r1
    and	r6,r1
    or	r1,r2
    mov	r3,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    or	r1,r2
    mov.l	r2,@r9
    add	#4,r9
    add	#4,r3
    add	#1,r7
    mov.l	@(52,r14),r2
    cmp/ge	r2,r7
    bf	.LFUN_8c1f55c0_170
    bra	.LFUN_8c1f55c0_1f8
    nop
.LFUN_8c1f55c0_1aa:
    .short	0x00c0
.LFUN_8c1f55c0_1ac:
    .short	0x10cc
.LFUN_8c1f55c0_1ae:
    .short	0x0fbc
.LFUN_8c1f55c0_1b0:
    .short	0x10b4
.LFUN_8c1f55c0_1b2:
    .short	0x10c4
.LFUN_8c1f55c0_1b4:
    .long	__mp_Per2APTable
.LFUN_8c1f55c0_1b8:
    .long	_DAT_8c3125b4
.LFUN_8c1f55c0_1bc:
    .long	FUN_8c1f52e0
.LFUN_8c1f55c0_1c0:
    .long	FUN_8c1f6c80
.LFUN_8c1f55c0_1c4:
    .long	0xff000000
.LFUN_8c1f55c0_1c8:
    .long	0x00ff0000
.LFUN_8c1f55c0_1cc:
    .long	0x0000ff00
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f55c0_1e0:
    mov.l	@(48,r14),r2
    mov	#0,r7
    mov.l	@(52,r14),r0
    cmp/ge	r0,r7
    bt	.LFUN_8c1f55c0_1f8
.LFUN_8c1f55c0_1ea:
    mov.l	@r2+,r1
    mov.l	r1,@r9
    add	#4,r9
    add	#1,r7
    mov.l	@(52,r14),r1
    cmp/ge	r1,r7
    bf	.LFUN_8c1f55c0_1ea
.LFUN_8c1f55c0_1f8:
    mov.l	.LFUN_8c1f55c0_22c,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f55c0_228,r1
    add	r1,r3
    mov.l	@(12,r14),r2
    mov.l	r2,@(28,r3)
    mov	r2,r1
    shll2	r1
    mov.l	@(32,r3),r2
    add	r2,r1
    mov.l	r1,@(32,r3)
    mov	#0,r0
    add	#16,r14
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
.LFUN_8c1f55c0_228:
    .short	0x0fbc
    nop
.LFUN_8c1f55c0_22c:
    .long	_DAT_8c3125b4
    .balign 32
    .size FUN_8c1f55c0,.-FUN_8c1f55c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4800,"ax",@progbits
    .align 5
    .global FUN_8c1f4800
    .type FUN_8c1f4800,@function
FUN_8c1f4800:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4800_20,r3
    mov	#120,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.w	.LFUN_8c1f4800_1e,r2
    add	r2,r1
    mov.l	@r3,r2
    mov	r1,r0
    add	r2,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4800_1e:
    .short	0x044c
.LFUN_8c1f4800_20:
    .long	_DAT_8c3125b4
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
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4800_5c,r1
    shll2	r4
    add	r4,r4
    add	#4,r4
    mov.l	@r1,r1
    mov	r4,r0
    add	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f4800_5c:
    .long	_DAT_8c3125b4
    .size FUN_8c1f4800,.-FUN_8c1f4800
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f4a20,"ax",@progbits
    .align 5
    .global FUN_8c1f4a20
    .type FUN_8c1f4a20,@function
FUN_8c1f4a20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4a20_18,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4a20_14,r0
    mov.l	@(r0,r1),r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4a20_14:
    .short	0x10d0
    nop
.LFUN_8c1f4a20_18:
    .long	_DAT_8c3125b4
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LFUN_8c1f4a20_2e
    mov.l	.LFUN_8c1f4a20_40,r1
    mov.l	@r1,r1
    mov.l	r1,@r4
.LFUN_8c1f4a20_2e:
    tst	r5,r5
    bt	.LFUN_8c1f4a20_38
    mov.l	.LFUN_8c1f4a20_44,r1
    mov.l	@r1,r1
    mov.l	r1,@r5
.LFUN_8c1f4a20_38:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f4a20_40:
    .long	__mp_MajorVersion
.LFUN_8c1f4a20_44:
    .long	__mp_MinorVersion
    .balign 32
    .size FUN_8c1f4a20,.-FUN_8c1f4a20
#endif

#endif
