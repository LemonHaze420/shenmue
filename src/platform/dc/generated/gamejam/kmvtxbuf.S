#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20c3e0,"ax",@progbits
    .align 5
    .global FUN_8c20c3e0
    .type FUN_8c20c3e0,@function
FUN_8c20c3e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20c3e0_38,r1
    mov.l	@(4,r1),r5
    mov.l	.LFUN_8c20c3e0_3c,r2
    mov.l	@r1,r4
    jsr	@r2
    nop
    tst	r0,r0
    bf	.LFUN_8c20c3e0_2c
    mov	#0,r1
    mov	#4,r2
    mov.l	.LFUN_8c20c3e0_40,r7
    mov	#0,r3
.LFUN_8c20c3e0_1e:
    mov	r1,r0
    shll2	r0
    mov.l	r3,@(r0,r7)
    add	#1,r1
    cmp/gt	r2,r1
    bf	.LFUN_8c20c3e0_1e
    mov	#0,r0
.LFUN_8c20c3e0_2c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20c3e0_38:
    .long	_DAT_0c2aa52c
.LFUN_8c20c3e0_3c:
    .long	FUN_8c211f60
.LFUN_8c20c3e0_40:
    .long	_DAT_0c2aa534
    .balign 32
    .size FUN_8c20c3e0,.-FUN_8c20c3e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c202360,"ax",@progbits
    .align 5
    .global FUN_0c202360
    .type FUN_0c202360,@function
FUN_0c202360:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c202360_24,r1
    mov.l	@r1,r1
    mov	r4,r0
    shll2	r0
    mov.l	.LFUN_0c202360_28,r2
    mov.l	@(r0,r1),r1
    mov.l	@(r0,r2),r2
    sub	r2,r1
    mov	r1,r0
    shar	r0
    shar	r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c202360_24:
    .long	_kmiCurrentVertexBuff
.LFUN_0c202360_28:
    .long	_DAT_0c2aa518
    .balign 32
    .size FUN_0c202360,.-FUN_0c202360
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c2023a0,"ax",@progbits
    .align 5
    .global FUN_0c2023a0
    .type FUN_0c2023a0,@function
FUN_0c2023a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c2023a0_20,r1
    mov.l	@r1,r2
    mov	r4,r0
    shll2	r0
    mov.l	.LFUN_0c2023a0_24,r1
    shll2	r5
    mov.l	@(r0,r1),r1
    add	r1,r5
    mov.l	r5,@(r0,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c2023a0_20:
    .long	_kmiCurrentVertexBuff
.LFUN_0c2023a0_24:
    .long	_DAT_0c2aa518
    .balign 32
    .size FUN_0c2023a0,.-FUN_0c2023a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c2023e0,"ax",@progbits
    .align 5
    .global FUN_0c2023e0
    .type FUN_0c2023e0,@function
FUN_0c2023e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	r5,@r14
    mov	r6,r8
    mov.l	.LFUN_0c2023e0_48,r9
    mov.l	.LFUN_0c2023e0_4c,r1
    mov	r4,r2
    shll2	r2
    mov.l	@r1,r0
    mov	r2,r1
    add	r0,r1
    mov.l	r1,@r9
    mov	r14,r5
    mov.l	.LFUN_0c2023e0_50,r1
    mov.l	@(r0,r2),r4
    mov	#4,r6
    jsr	@r1
    nop
    mov.l	@r9,r2
    shll2	r8
    mov.l	@r2,r1
    add	r1,r8
    mov.l	r8,@r2
    mov	#0,r0
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c2023e0_48:
    .long	_kmiDstVertexBuffer
.LFUN_0c2023e0_4c:
    .long	_kmiCurrentVertexBuff
.LFUN_0c2023e0_50:
    .long	_kmyMemCopy
    .balign 32
    .size FUN_0c2023e0,.-FUN_0c2023e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20cc20,"ax",@progbits
    .align 5
    .global FUN_8c20cc20
    .type FUN_8c20cc20,@function
FUN_8c20cc20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    add	#-20,r15
    mov	r15,r14
    mov	r7,r8
    mov.l	@(32,r14),r9
    mov	#0,r7
    mov	#0,r1
    mov	#4,r2
    mov	#0,r3
.LFUN_8c20cc20_16:
    mov	r1,r0
    shll2	r0
    mov.l	r3,@(r0,r14)
    add	#1,r1
    cmp/hi	r2,r1
    bf	.LFUN_8c20cc20_16
    mov.l	.LFUN_8c20cc20_d8,r3
    mov.l	.LFUN_8c20cc20_dc,r1
    mov.l	@(12,r1),r2
    mov	r2,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20cc20_68
    mov.w	.LFUN_8c20cc20_d6,r0
    mov.l	@(r0,r3),r0
    cmp/eq	#32,r0
    bf	.LFUN_8c20cc20_38
    mov.l	r2,@r14
.LFUN_8c20cc20_38:
    mov.l	.LFUN_8c20cc20_e0,r1
    mov.l	@(40,r1),r0
    cmp/eq	#33,r0
    bf	.LFUN_8c20cc20_44
    mov	#1,r1
    mov.l	r1,@(4,r14)
.LFUN_8c20cc20_44:
    mov.l	.LFUN_8c20cc20_e0,r1
    mov.l	@(40,r1),r0
    cmp/eq	#34,r0
    bf	.LFUN_8c20cc20_50
    mov	#1,r1
    mov.l	r1,@(8,r14)
.LFUN_8c20cc20_50:
    mov.l	.LFUN_8c20cc20_e0,r1
    mov.l	@(40,r1),r0
    cmp/eq	#35,r0
    bf	.LFUN_8c20cc20_5c
    mov	#1,r1
    mov.l	r1,@(12,r14)
.LFUN_8c20cc20_5c:
    mov.l	.LFUN_8c20cc20_e0,r1
    mov.l	@(40,r1),r0
    cmp/eq	#36,r0
    bf	.LFUN_8c20cc20_68
    mov	#1,r1
    mov.l	r1,@(16,r14)
.LFUN_8c20cc20_68:
    mov.l	@r14,r1
    add	r1,r4
    mov.l	@(4,r14),r1
    add	r1,r5
    mov.l	@(8,r14),r1
    add	r1,r6
    mov.l	@(12,r14),r1
    add	r1,r8
    mov.l	@(16,r14),r1
    add	r1,r9
    mov.l	.LFUN_8c20cc20_e4,r2
    mov	#0,r1
    mov.l	r1,@(48,r2)
    tst	r4,r4
    bt	.LFUN_8c20cc20_8e
    mov.l	@(48,r2),r0
    or	#1,r0
    mov.l	r0,@(48,r2)
    add	#1,r7
.LFUN_8c20cc20_8e:
    tst	r5,r5
    bt	.LFUN_8c20cc20_9c
    mov.l	.LFUN_8c20cc20_e4,r1
    mov.l	@(48,r1),r0
    or	#2,r0
    mov.l	r0,@(48,r1)
    add	#1,r7
.LFUN_8c20cc20_9c:
    tst	r6,r6
    bt	.LFUN_8c20cc20_aa
    mov.l	.LFUN_8c20cc20_e4,r1
    mov.l	@(48,r1),r0
    or	#4,r0
    mov.l	r0,@(48,r1)
    add	#1,r7
.LFUN_8c20cc20_aa:
    tst	r8,r8
    bt	.LFUN_8c20cc20_b8
    mov.l	.LFUN_8c20cc20_e4,r1
    mov.l	@(48,r1),r0
    or	#8,r0
    mov.l	r0,@(48,r1)
    add	#1,r7
.LFUN_8c20cc20_b8:
    tst	r9,r9
    bt	.LFUN_8c20cc20_c6
    mov.l	.LFUN_8c20cc20_e4,r1
    mov.l	@(48,r1),r0
    or	#16,r0
    mov.l	r0,@(48,r1)
    add	#1,r7
.LFUN_8c20cc20_c6:
    mov	r7,r0
    add	#20,r14
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20cc20_d6:
    .short	0x0424
.LFUN_8c20cc20_d8:
    .long	_kmiDeviceExtension
.LFUN_8c20cc20_dc:
    .long	_DAT_0c303ef0
.LFUN_8c20cc20_e0:
    .long	_DAT_0c303fb0
.LFUN_8c20cc20_e4:
    .long	_DAT_0c303ff0
    .balign 32
    .size FUN_8c20cc20,.-FUN_8c20cc20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20cd20,"ax",@progbits
    .align 5
    .global FUN_8c20cd20
    .type FUN_8c20cd20,@function
FUN_8c20cd20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    add	#-16,r15
    mov	r15,r14
    mov.l	@(36,r14),r2
    mov.l	@(40,r14),r0
    mov	#0,r1
    mov.l	r1,@r14
    mov	#8,r1
    mov.l	r1,@(4,r14)
    mov	#16,r1
    mov.l	r1,@(8,r14)
    mov	#32,r1
    mov.l	r1,@(12,r14)
    mov.l	.LFUN_8c20cd20_134,r1
    mov.l	@(44,r1),r1
    extu.b	r1,r10
    mov	#0,r9
    mov	#0,r8
    tst	r5,r5
    mov	#-1,r3
    negc	r3,r5
    tst	r7,r7
    negc	r3,r11
    tst	r2,r2
    negc	r3,r1
    neg	r1,r1
    mov	#2,r7
    and	r1,r7
    cmp/eq	#1,r0
    bf	.LFUN_8c20cd20_5c
    tst	r4,r4
    negc	r3,r0
    neg	r0,r0
    mov	#2,r8
    and	r0,r8
    tst	r6,r6
    negc	r3,r0
    neg	r0,r0
    mov	#2,r9
    and	r0,r9
    bra	.LFUN_8c20cd20_7c
    nop
.LFUN_8c20cd20_5c:
    tst	r4,r4
    bt	.LFUN_8c20cd20_62
    mov	#3,r8
.LFUN_8c20cd20_62:
    tst	r6,r6
    bt	.LFUN_8c20cd20_68
    mov	#3,r9
.LFUN_8c20cd20_68:
    tst	r4,r4
    bt	.LFUN_8c20cd20_7c
    tst	r6,r6
    bt	.LFUN_8c20cd20_7c
    cmp/hs	r6,r4
    bt	.LFUN_8c20cd20_7a
    mov	#2,r8
    bra	.LFUN_8c20cd20_7c
    nop
.LFUN_8c20cd20_7a:
    mov	#2,r9
.LFUN_8c20cd20_7c:
    mov.l	.LFUN_8c20cd20_138,r2
    mov.l	.LFUN_8c20cd20_13c,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20cd20_b8
    mov.w	.LFUN_8c20cd20_12e,r0
    mov.l	@(r0,r2),r0
    cmp/eq	#32,r0
    bf	.LFUN_8c20cd20_90
    mov	#3,r8
.LFUN_8c20cd20_90:
    mov.l	.LFUN_8c20cd20_140,r1
    mov.l	@(40,r1),r0
    cmp/eq	#33,r0
    bf	.LFUN_8c20cd20_9a
    mov	#2,r5
.LFUN_8c20cd20_9a:
    mov.l	.LFUN_8c20cd20_140,r1
    mov.l	@(40,r1),r0
    cmp/eq	#34,r0
    bf	.LFUN_8c20cd20_a4
    mov	#3,r9
.LFUN_8c20cd20_a4:
    mov.l	.LFUN_8c20cd20_140,r1
    mov.l	@(40,r1),r0
    cmp/eq	#35,r0
    bf	.LFUN_8c20cd20_ae
    mov	#2,r11
.LFUN_8c20cd20_ae:
    mov.l	.LFUN_8c20cd20_140,r1
    mov.l	@(40,r1),r0
    cmp/eq	#36,r0
    bf	.LFUN_8c20cd20_b8
    mov	#3,r7
.LFUN_8c20cd20_b8:
    mov	r8,r3
    shll16	r3
    add	r3,r3
    mov	#19,r1
    mov	r5,r2
    shld	r1,r2
    mov	r2,r1
    mov.l	.LFUN_8c20cd20_144,r2
    and	r2,r1
    mov.l	.LFUN_8c20cd20_148,r2
    or	r2,r1
    or	r1,r3
    mov	#21,r1
    mov	r9,r2
    shld	r1,r2
    mov	r2,r1
    mov.l	.LFUN_8c20cd20_14c,r2
    and	r2,r1
    or	r1,r3
    mov	#23,r1
    shld	r1,r11
    mov	r11,r1
    mov.l	.LFUN_8c20cd20_150,r2
    and	r2,r1
    or	r1,r3
    mov	#25,r1
    mov	r7,r2
    shld	r1,r2
    mov	r2,r1
    mov.l	.LFUN_8c20cd20_154,r2
    and	r2,r1
    or	r1,r3
    or	r3,r10
    mov.l	.LFUN_8c20cd20_138,r2
    mov.l	@(8,r2),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c20cd20_11a
    mov.w	.LFUN_8c20cd20_130,r1
    add	r1,r2
    mov	#0,r1
    tst	r5,r5
    bt	.LFUN_8c20cd20_118
    tst	r9,r9
    bt	.LFUN_8c20cd20_118
    tst	r7,r7
    mov	#-1,r1
    negc	r1,r1
.LFUN_8c20cd20_118:
    mov.l	r1,@(44,r2)
.LFUN_8c20cd20_11a:
    mov	r10,r0
    add	#16,r14
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20cd20_12e:
    .short	0x0424
.LFUN_8c20cd20_130:
    .short	0x043c
    nop
.LFUN_8c20cd20_134:
    .long	_DAT_0c303bf4
.LFUN_8c20cd20_138:
    .long	_kmiDeviceExtension
.LFUN_8c20cd20_13c:
    .long	_DAT_0c303ef0
.LFUN_8c20cd20_140:
    .long	_DAT_0c303fb0
.LFUN_8c20cd20_144:
    .long	0x00180000
.LFUN_8c20cd20_148:
    .long	0x00010000
.LFUN_8c20cd20_14c:
    .long	0x00600000
.LFUN_8c20cd20_150:
    .long	0x01800000
.LFUN_8c20cd20_154:
    .long	0x06000000
    .balign 32
    .size FUN_8c20cd20,.-FUN_8c20cd20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20ce80,"ax",@progbits
    .align 5
    .global FUN_8c20ce80
    .type FUN_8c20ce80,@function
FUN_8c20ce80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-32,r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c20ce80_1a0,r1
    mov.l	r1,@r14
    mov	#0,r2
    mov.l	r2,@(4,r14)
    mov.l	.LFUN_8c20ce80_1a4,r1
    mov.l	r1,@(8,r14)
    mov.l	r2,@(12,r14)
    mov	#-1,r1
    mov.l	r1,@(16,r14)
    mov.l	r1,@(20,r14)
    mov.l	r1,@(24,r14)
    mov.l	r1,@(28,r14)
    mov.l	.LFUN_8c20ce80_1a8,r2
    mov.l	.LFUN_8c20ce80_1ac,r1
    mov.l	@(48,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c20ce80_6e
    mov.w	.LFUN_8c20ce80_19c,r0
    mov.l	@(r0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c20ce80_48
    mov.w	.LFUN_8c20ce80_19e,r0
    mov.l	@(r0,r2),r0
    cmp/eq	#32,r0
    bt	.LFUN_8c20ce80_6e
.LFUN_8c20ce80_48:
    mov	#0,r8
    cmp/hs	r9,r8
    bt	.LFUN_8c20ce80_68
    mov.l	.LFUN_8c20ce80_1b0,r12
    mov	#20,r11
    mov.l	.LFUN_8c20ce80_1b4,r10
.LFUN_8c20ce80_54:
    mul.l	r11,r8
    sts	macl,r0
    mov.l	@(r0,r12),r4
    mov	r14,r5
    mov	#32,r6
    jsr	@r10
    nop
    add	#1,r8
    cmp/hs	r9,r8
    bf	.LFUN_8c20ce80_54
.LFUN_8c20ce80_68:
    mov.l	.LFUN_8c20ce80_1b8,r2
    mov	#8,r1
    mov.l	r1,@r2
.LFUN_8c20ce80_6e:
    mov.l	.LFUN_8c20ce80_1a8,r2
    mov.l	.LFUN_8c20ce80_1ac,r1
    mov.l	@(48,r1),r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c20ce80_b4
    mov.l	.LFUN_8c20ce80_1bc,r1
    mov.l	r1,@r14
    mov.w	.LFUN_8c20ce80_19c,r0
    mov.l	@(r0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c20ce80_8e
    mov.w	.LFUN_8c20ce80_19e,r0
    mov.l	@(r0,r2),r0
    cmp/eq	#33,r0
    bt	.LFUN_8c20ce80_b4
.LFUN_8c20ce80_8e:
    mov	#0,r8
    cmp/hs	r9,r8
    bt	.LFUN_8c20ce80_ae
    mov	#20,r12
    mov.l	.LFUN_8c20ce80_1c0,r11
    mov.l	.LFUN_8c20ce80_1b4,r10
.LFUN_8c20ce80_9a:
    mul.l	r12,r8
    sts	macl,r0
    mov.l	@(r0,r11),r4
    mov	r14,r5
    mov	#32,r6
    jsr	@r10
    nop
    add	#1,r8
    cmp/hs	r9,r8
    bf	.LFUN_8c20ce80_9a
.LFUN_8c20ce80_ae:
    mov.l	.LFUN_8c20ce80_1b8,r2
    mov	#8,r1
    mov.l	r1,@(4,r2)
.LFUN_8c20ce80_b4:
    mov.l	.LFUN_8c20ce80_1a8,r2
    mov.l	.LFUN_8c20ce80_1ac,r1
    mov.l	@(48,r1),r0
    and	#4,r0
    tst	r0,r0
    bt	.LFUN_8c20ce80_fa
    mov.l	.LFUN_8c20ce80_1c4,r1
    mov.l	r1,@r14
    mov.w	.LFUN_8c20ce80_19c,r0
    mov.l	@(r0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c20ce80_d4
    mov.w	.LFUN_8c20ce80_19e,r0
    mov.l	@(r0,r2),r0
    cmp/eq	#34,r0
    bt	.LFUN_8c20ce80_fa
.LFUN_8c20ce80_d4:
    mov	#0,r8
    cmp/hs	r9,r8
    bt	.LFUN_8c20ce80_f4
    mov	#20,r12
    mov.l	.LFUN_8c20ce80_1c8,r11
    mov.l	.LFUN_8c20ce80_1b4,r10
.LFUN_8c20ce80_e0:
    mul.l	r12,r8
    sts	macl,r0
    mov.l	@(r0,r11),r4
    mov	r14,r5
    mov	#32,r6
    jsr	@r10
    nop
    add	#1,r8
    cmp/hs	r9,r8
    bf	.LFUN_8c20ce80_e0
.LFUN_8c20ce80_f4:
    mov.l	.LFUN_8c20ce80_1b8,r2
    mov	#8,r1
    mov.l	r1,@(8,r2)
.LFUN_8c20ce80_fa:
    mov.l	.LFUN_8c20ce80_1a8,r2
    mov.l	.LFUN_8c20ce80_1ac,r1
    mov.l	@(48,r1),r0
    and	#8,r0
    tst	r0,r0
    bt	.LFUN_8c20ce80_140
    mov.l	.LFUN_8c20ce80_1cc,r1
    mov.l	r1,@r14
    mov.w	.LFUN_8c20ce80_19c,r0
    mov.l	@(r0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c20ce80_11a
    mov.w	.LFUN_8c20ce80_19e,r0
    mov.l	@(r0,r2),r0
    cmp/eq	#35,r0
    bt	.LFUN_8c20ce80_140
.LFUN_8c20ce80_11a:
    mov	#0,r8
    cmp/hs	r9,r8
    bt	.LFUN_8c20ce80_13a
    mov	#20,r12
    mov.l	.LFUN_8c20ce80_1d0,r11
    mov.l	.LFUN_8c20ce80_1b4,r10
.LFUN_8c20ce80_126:
    mul.l	r12,r8
    sts	macl,r0
    mov.l	@(r0,r11),r4
    mov	r14,r5
    mov	#32,r6
    jsr	@r10
    nop
    add	#1,r8
    cmp/hs	r9,r8
    bf	.LFUN_8c20ce80_126
.LFUN_8c20ce80_13a:
    mov.l	.LFUN_8c20ce80_1b8,r2
    mov	#8,r1
    mov.l	r1,@(12,r2)
.LFUN_8c20ce80_140:
    mov.l	.LFUN_8c20ce80_1a8,r2
    mov.l	.LFUN_8c20ce80_1ac,r1
    mov.l	@(48,r1),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c20ce80_186
    mov.l	.LFUN_8c20ce80_1d4,r1
    mov.l	r1,@r14
    mov.w	.LFUN_8c20ce80_19c,r0
    mov.l	@(r0,r2),r1
    tst	r1,r1
    bt	.LFUN_8c20ce80_160
    mov.w	.LFUN_8c20ce80_19e,r0
    mov.l	@(r0,r2),r0
    cmp/eq	#36,r0
    bt	.LFUN_8c20ce80_186
.LFUN_8c20ce80_160:
    mov	#0,r8
    cmp/hs	r9,r8
    bt	.LFUN_8c20ce80_180
    mov	#20,r12
    mov.l	.LFUN_8c20ce80_1d8,r11
    mov.l	.LFUN_8c20ce80_1b4,r10
.LFUN_8c20ce80_16c:
    mul.l	r12,r8
    sts	macl,r0
    mov.l	@(r0,r11),r4
    mov	r14,r5
    mov	#32,r6
    jsr	@r10
    nop
    add	#1,r8
    cmp/hs	r9,r8
    bf	.LFUN_8c20ce80_16c
.LFUN_8c20ce80_180:
    mov.l	.LFUN_8c20ce80_1b8,r2
    mov	#8,r1
    mov.l	r1,@(16,r2)
.LFUN_8c20ce80_186:
    add	#32,r14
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
.LFUN_8c20ce80_19c:
    .short	0x0348
.LFUN_8c20ce80_19e:
    .short	0x0424
.LFUN_8c20ce80_1a0:
    .long	0x80000000
.LFUN_8c20ce80_1a4:
    .long	0x00800400
.LFUN_8c20ce80_1a8:
    .long	_kmiDeviceExtension
.LFUN_8c20ce80_1ac:
    .long	_DAT_0c303ff0
.LFUN_8c20ce80_1b0:
    .long	_DAT_0c2aa4dc
.LFUN_8c20ce80_1b4:
    .long	_kmiMemCopy4
.LFUN_8c20ce80_1b8:
    .long	_DAT_0c2aa534
.LFUN_8c20ce80_1bc:
    .long	0x81000000
.LFUN_8c20ce80_1c0:
    .long	_DAT_0c2aa4e0
.LFUN_8c20ce80_1c4:
    .long	0x82000000
.LFUN_8c20ce80_1c8:
    .long	_DAT_0c2aa4e4
.LFUN_8c20ce80_1cc:
    .long	0x83000000
.LFUN_8c20ce80_1d0:
    .long	_DAT_0c2aa4e8
.LFUN_8c20ce80_1d4:
    .long	0x84000000
.LFUN_8c20ce80_1d8:
    .long	_DAT_0c2aa4ec
    .balign 32
    .size FUN_8c20ce80,.-FUN_8c20ce80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20d060,"ax",@progbits
    .align 5
    .global FUN_8c20d060
    .type FUN_8c20d060,@function
FUN_8c20d060:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    add	#-16,r15
    mov	r15,r14
    mov	#0,r1
    mov.l	r1,@r14
    mov	#8,r1
    mov.l	r1,@(4,r14)
    mov	#16,r1
    mov.l	r1,@(8,r14)
    mov	#32,r1
    mov.l	r1,@(12,r14)
    mov	r4,r10
    shlr16	r10
    shlr	r10
    mov	#3,r0
    and	r0,r10
    mov	#-19,r1
    mov	r4,r5
    shld	r1,r5
    and	r0,r5
    mov	#-21,r1
    mov	r4,r8
    shld	r1,r8
    and	r0,r8
    mov	#-23,r1
    mov	r4,r9
    shld	r1,r9
    and	r0,r9
    mov	#-25,r1
    shld	r1,r4
    and	r0,r4
    mov.l	.LFUN_8c20d060_ac,r3
    mov.l	.LFUN_8c20d060_b0,r6
    mov.l	@(36,r6),r2
    mov.l	@(40,r6),r1
    mul.l	r1,r2
    sts	macl,r7
    mov.l	@(8,r3),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c20d060_66
    mov.l	@(44,r6),r1
    tst	r1,r1
    bt	.LFUN_8c20d060_64
    shll2	r7
    bra	.LFUN_8c20d060_66
    nop
.LFUN_8c20d060_64:
    add	r7,r7
.LFUN_8c20d060_66:
    mov.l	.LFUN_8c20d060_b4,r3
    mov	r10,r0
    shll2	r0
    mov	r5,r2
    shll2	r2
    mov.l	@(r0,r14),r1
    mov	r14,r0
    mov.l	@(r0,r2),r2
    add	r2,r1
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r14),r2
    add	r2,r1
    mov	r9,r0
    shll2	r0
    mov.l	@(r0,r14),r2
    add	r2,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r14),r2
    add	r2,r1
    shll2	r1
    add	#24,r1
    mul.l	r7,r1
    sts	macl,r1
    mov.l	r1,@(36,r3)
    add	#16,r14
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c20d060_ac:
    .long	_kmiDeviceExtension
.LFUN_8c20d060_b0:
    .long	_DAT_0c303ff0
.LFUN_8c20d060_b4:
    .long	_DAT_0c303b74
    .balign 32
    .size FUN_8c20d060,.-FUN_8c20d060
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20d120,"ax",@progbits
    .align 5
    .global FUN_8c20d120
    .type FUN_8c20d120,@function
FUN_8c20d120:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    add	#-20,r15
    mov	r15,r14
    mov.l	r4,@(8,r14)
    mov.l	r5,@(12,r14)
    mov.l	r6,@(16,r14)
    mov	r7,r13
    mov	#0,r7
    mov.l	.LFUN_8c20d120_200,r2
    mov	r4,r1
    shll2	r1
    mov.l	r1,@(12,r2)
    mov.l	@(12,r14),r1
    shll2	r1
    mov.l	r1,@(16,r2)
    mov.l	@(16,r14),r1
    shll2	r1
    mov.l	r1,@(20,r2)
    mov	r13,r1
    shll2	r1
    mov.l	r1,@(24,r2)
    mov.l	@(48,r14),r1
    shll2	r1
    mov.l	r1,@(28,r2)
    mov.l	.LFUN_8c20d120_204,r1
    mov.l	@(8,r1),r1
    mov.l	r1,@r14
    mov	#0,r6
    mov.l	@(56,r14),r0
    cmp/hs	r0,r6
    bf	.LFUN_8c20d120_4e
    bra	.LFUN_8c20d120_1e8
    nop
.LFUN_8c20d120_4e:
    mov	r14,r5
    mov.l	.LFUN_8c20d120_208,r12
    mov.l	.LFUN_8c20d120_20c,r11
    mov	#20,r4
    mov.l	.LFUN_8c20d120_210,r10
    mov	#-8,r9
    mov	#0,r8
.LFUN_8c20d120_5c:
    mov	r6,r0
    shll2	r0
    mov.l	@(r0,r5),r0
    and	#31,r0
    tst	r0,r0
    bt	.LFUN_8c20d120_76
    mov	r6,r0
    shll2	r0
    mov.l	@(r0,r5),r1
    add	#31,r1
    mov	#-32,r2
    and	r2,r1
    mov.l	r1,@(r0,r5)
.LFUN_8c20d120_76:
    mov.l	@(12,r12),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20d120_8e
    mov.l	@(40,r11),r0
    cmp/eq	#32,r0
    bf	.LFUN_8c20d120_8e
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_214,r0
    mov.l	r10,@(r0,r1)
    bra	.LFUN_8c20d120_bc
    nop
.LFUN_8c20d120_8e:
    mov.l	@(8,r14),r1
    tst	r1,r1
    bt	.LFUN_8c20d120_b4
    mul.l	r4,r6
    sts	macl,r3
    mov	r6,r0
    shll2	r0
    mov	r7,r1
    shll2	r1
    mov.l	@(r0,r5),r2
    add	r2,r1
    mov.l	.LFUN_8c20d120_214,r0
    mov.l	r1,@(r0,r3)
    mov.l	@(8,r14),r1
    add	r1,r7
    add	#23,r7
    and	r9,r7
    bra	.LFUN_8c20d120_bc
    nop
.LFUN_8c20d120_b4:
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_214,r0
    mov.l	r8,@(r0,r1)
.LFUN_8c20d120_bc:
    mov.l	@(12,r12),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20d120_d4
    mov.l	@(40,r11),r0
    cmp/eq	#33,r0
    bf	.LFUN_8c20d120_d4
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_218,r0
    mov.l	r10,@(r0,r1)
    bra	.LFUN_8c20d120_102
    nop
.LFUN_8c20d120_d4:
    mov.l	@(12,r14),r1
    tst	r1,r1
    bt	.LFUN_8c20d120_fa
    mul.l	r4,r6
    sts	macl,r3
    mov	r6,r0
    shll2	r0
    mov	r7,r1
    shll2	r1
    mov.l	@(r0,r5),r2
    add	r2,r1
    mov.l	.LFUN_8c20d120_218,r0
    mov.l	r1,@(r0,r3)
    mov.l	@(12,r14),r1
    add	r1,r7
    add	#23,r7
    and	r9,r7
    bra	.LFUN_8c20d120_102
    nop
.LFUN_8c20d120_fa:
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_218,r0
    mov.l	r8,@(r0,r1)
.LFUN_8c20d120_102:
    mov.l	@(12,r12),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20d120_11a
    mov.l	@(40,r11),r0
    cmp/eq	#34,r0
    bf	.LFUN_8c20d120_11a
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_21c,r0
    mov.l	r10,@(r0,r1)
    bra	.LFUN_8c20d120_148
    nop
.LFUN_8c20d120_11a:
    mov.l	@(16,r14),r1
    tst	r1,r1
    bt	.LFUN_8c20d120_140
    mul.l	r4,r6
    sts	macl,r3
    mov	r6,r0
    shll2	r0
    mov	r7,r1
    shll2	r1
    mov.l	@(r0,r5),r2
    add	r2,r1
    mov.l	.LFUN_8c20d120_21c,r0
    mov.l	r1,@(r0,r3)
    mov.l	@(16,r14),r1
    add	r1,r7
    add	#23,r7
    and	r9,r7
    bra	.LFUN_8c20d120_148
    nop
.LFUN_8c20d120_140:
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_21c,r0
    mov.l	r8,@(r0,r1)
.LFUN_8c20d120_148:
    mov.l	@(12,r12),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20d120_160
    mov.l	@(40,r11),r0
    cmp/eq	#35,r0
    bf	.LFUN_8c20d120_160
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_220,r0
    mov.l	r10,@(r0,r1)
    bra	.LFUN_8c20d120_18a
    nop
.LFUN_8c20d120_160:
    tst	r13,r13
    bt	.LFUN_8c20d120_182
    mul.l	r4,r6
    sts	macl,r3
    mov	r6,r0
    shll2	r0
    mov	r7,r1
    shll2	r1
    mov.l	@(r0,r5),r2
    add	r2,r1
    mov.l	.LFUN_8c20d120_220,r0
    mov.l	r1,@(r0,r3)
    add	r13,r7
    add	#23,r7
    and	r9,r7
    bra	.LFUN_8c20d120_18a
    nop
.LFUN_8c20d120_182:
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_220,r0
    mov.l	r8,@(r0,r1)
.LFUN_8c20d120_18a:
    mov.l	@(12,r12),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c20d120_1a2
    mov.l	@(40,r11),r0
    cmp/eq	#36,r0
    bf	.LFUN_8c20d120_1a2
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_224,r0
    mov.l	r10,@(r0,r1)
    bra	.LFUN_8c20d120_1d0
    nop
.LFUN_8c20d120_1a2:
    mov.l	@(48,r14),r1
    tst	r1,r1
    bt	.LFUN_8c20d120_1c8
    mul.l	r4,r6
    sts	macl,r3
    mov	r6,r0
    shll2	r0
    mov	r7,r1
    shll2	r1
    mov.l	@(r0,r5),r2
    add	r2,r1
    mov.l	.LFUN_8c20d120_224,r0
    mov.l	r1,@(r0,r3)
    mov.l	@(48,r14),r1
    add	r1,r7
    add	#23,r7
    and	r9,r7
    bra	.LFUN_8c20d120_1d0
    nop
.LFUN_8c20d120_1c8:
    mul.l	r4,r6
    sts	macl,r1
    mov.l	.LFUN_8c20d120_224,r0
    mov.l	r8,@(r0,r1)
.LFUN_8c20d120_1d0:
    mov	r7,r1
    shll2	r1
    mov.l	@r14,r2
    add	r2,r1
    mov.l	r1,@(4,r5)
    mov	#0,r7
    add	#1,r6
    mov.l	@(56,r14),r1
    cmp/hs	r1,r6
    bt	.LFUN_8c20d120_1e8
    bra	.LFUN_8c20d120_5c
    nop
.LFUN_8c20d120_1e8:
    mov	#0,r0
    add	#20,r14
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20d120_200:
    .long	_DAT_0c304070
.LFUN_8c20d120_204:
    .long	_DAT_0c303ff0
.LFUN_8c20d120_208:
    .long	_DAT_0c303ef0
.LFUN_8c20d120_20c:
    .long	_DAT_0c303fb0
.LFUN_8c20d120_210:
    .long	0x10000000
.LFUN_8c20d120_214:
    .long	_DAT_0c2aa4dc
.LFUN_8c20d120_218:
    .long	_DAT_0c2aa4e0
.LFUN_8c20d120_21c:
    .long	_DAT_0c2aa4e4
.LFUN_8c20d120_220:
    .long	_DAT_0c2aa4e8
.LFUN_8c20d120_224:
    .long	_DAT_0c2aa4ec
    .balign 32
    .size FUN_8c20d120,.-FUN_8c20d120
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20d540,"ax",@progbits
    .align 5
    .global FUN_8c20d540
    .type FUN_8c20d540,@function
FUN_8c20d540:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20d540_18,r2
    mov.l	@r2,r1
    or	r1,r4
    mov.l	r4,@r2
    mov	r2,r1
    mov.l	@r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20d540_18:
    .long	_DAT_0c25ab10
    .balign 32
    .size FUN_8c20d540,.-FUN_8c20d540
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c20d560,"ax",@progbits
    .align 5
    .global FUN_8c20d560
    .type FUN_8c20d560,@function
FUN_8c20d560:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20d560_14,r1
    mov.l	r4,@r1
    mov	r4,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c20d560_14:
    .long	_DAT_0c25ab10
    .balign 32
    .size FUN_8c20d560,.-FUN_8c20d560
#endif

#endif
