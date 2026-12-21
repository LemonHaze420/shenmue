#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c25a710
.LFUN_8c1fbe40_30:
    .long	FUN_8c1f34c0
.LFUN_8c1fbe40_34:
    .long	FUN_8c1fd5c0
.LFUN_8c1fbe40_38:
    .long	FUN_0c1f44e0
    .balign 32
    .size FUN_8c1fbe40,.-FUN_8c1fbe40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fbee0,"ax",@progbits
    .align 5
    .global FUN_8c1fbee0
    .type FUN_8c1fbee0,@function
FUN_8c1fbee0:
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
    mov.l	.LFUN_8c1fbee0_148,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1fbee0_20
    bra	.LFUN_8c1fbee0_130
    nop
.LFUN_8c1fbee0_20:
    mov.l	.LFUN_8c1fbee0_14c,r1
    mov.l	@r1,r1
    tst	r1,r1
    mov.l	.LFUN_8c1fbee0_150,r1
    mov.l	r1,@r14
    bt	.LFUN_8c1fbee0_30
    mov.l	.LFUN_8c1fbee0_154,r1
    mov.l	r1,@r14
.LFUN_8c1fbee0_30:
    mov.l	.LFUN_8c1fbee0_158,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fbee0_15c,r2
    mov.l	.LFUN_8c1fbee0_160,r8
    mov.l	@r8,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1fbee0_164,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fbee0_168,r1
    mov.l	@r1,r1
    and	r0,r1
    mov.l	r1,@r8
    mov	#0,r13
    mov	#0,r10
    mov	#1,r8
    mov.l	.LFUN_8c1fbee0_16c,r11
    mov	#7,r9
.LFUN_8c1fbee0_56:
    mov	r10,r4
    jsr	@r11
    nop
    tst	r0,r0
    bf	.LFUN_8c1fbee0_62
    or	r8,r13
.LFUN_8c1fbee0_62:
    add	#1,r10
    add	r8,r8
    cmp/gt	r9,r10
    bf	.LFUN_8c1fbee0_56
    mov.l	.LFUN_8c1fbee0_160,r1
    mov.l	.LFUN_8c1fbee0_15c,r2
    mov.l	@r1,r3
    mov.l	@r2,r1
    mov	r3,r12
    xor	r1,r12
    and	r3,r12
    mov	#0,r10
    mov	#1,r8
    mov.l	.LFUN_8c1fbee0_170,r11
.LFUN_8c1fbee0_7e:
    tst	r8,r12
    bt	.LFUN_8c1fbee0_a6
    tst	r8,r13
    bt	.LFUN_8c1fbee0_a0
    mov	r10,r4
    mov.l	@r14,r1
    jsr	@r1
    nop
    not	r8,r1
    mov.l	@r11,r2
    and	r2,r1
    bra	.LFUN_8c1fbee0_a4
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1fbee0_a0:
    mov.l	@r11,r1
    or	r8,r1
.LFUN_8c1fbee0_a4:
    mov.l	r1,@r11
.LFUN_8c1fbee0_a6:
    tst	r8,r13
    bt	.LFUN_8c1fbee0_c2
    mov.l	.LFUN_8c1fbee0_170,r9
    mov.l	@r9,r1
    tst	r1,r8
    bt	.LFUN_8c1fbee0_c2
    mov	r10,r4
    mov.l	@r14,r1
    jsr	@r1
    nop
    not	r8,r1
    mov.l	@r9,r2
    and	r2,r1
    mov.l	r1,@r9
.LFUN_8c1fbee0_c2:
    add	#1,r10
    add	r8,r8
    mov	#7,r1
    cmp/gt	r1,r10
    bf	.LFUN_8c1fbee0_7e
    mov.l	.LFUN_8c1fbee0_160,r1
    mov.l	.LFUN_8c1fbee0_15c,r2
    mov.l	@r1,r3
    mov.l	@r2,r1
    mov	r3,r12
    xor	r1,r12
    and	r1,r12
    mov	#0,r10
    mov	#1,r8
    mov.l	.LFUN_8c1fbee0_174,r11
.LFUN_8c1fbee0_e0:
    tst	r8,r12
    bt	.LFUN_8c1fbee0_106
    tst	r8,r13
    bt	.LFUN_8c1fbee0_100
    mov	r10,r4
    mov	#2,r5
    mov	#0,r6
    mov.l	.LFUN_8c1fbee0_178,r1
    jsr	@r1
    nop
    not	r8,r1
    mov.l	@r11,r2
    and	r2,r1
    bra	.LFUN_8c1fbee0_104
    nop
    nop
.LFUN_8c1fbee0_100:
    mov.l	@r11,r1
    or	r8,r1
.LFUN_8c1fbee0_104:
    mov.l	r1,@r11
.LFUN_8c1fbee0_106:
    tst	r8,r13
    bt	.LFUN_8c1fbee0_126
    mov.l	.LFUN_8c1fbee0_174,r9
    mov.l	@r9,r1
    tst	r1,r8
    bt	.LFUN_8c1fbee0_126
    mov	r10,r4
    mov	#2,r5
    mov	#0,r6
    mov.l	.LFUN_8c1fbee0_178,r1
    jsr	@r1
    nop
    not	r8,r1
    mov.l	@r9,r2
    and	r2,r1
    mov.l	r1,@r9
.LFUN_8c1fbee0_126:
    add	#1,r10
    add	r8,r8
    mov	#7,r1
    cmp/gt	r1,r10
    bf	.LFUN_8c1fbee0_e0
.LFUN_8c1fbee0_130:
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
.LFUN_8c1fbee0_148:
    .long	_DAT_0c25a710
.LFUN_8c1fbee0_14c:
    .long	_DAT_0c2fcc0c
.LFUN_8c1fbee0_150:
    .long	FUN_8c1fc160
.LFUN_8c1fbee0_154:
    .long	FUN_8c1fc100
.LFUN_8c1fbee0_158:
    .long	FUN_0c1f34e0_gamejam
.LFUN_8c1fbee0_15c:
    .long	_DAT_0c2a7004
.LFUN_8c1fbee0_160:
    .long	_DAT_0c2a7008
.LFUN_8c1fbee0_164:
    .long	FUN_8c1fe6e0
.LFUN_8c1fbee0_168:
    .long	_DAT_0c2fcc08
.LFUN_8c1fbee0_16c:
    .long	_buStat
.LFUN_8c1fbee0_170:
    .long	_DAT_0c2a700c
.LFUN_8c1fbee0_174:
    .long	_DAT_0c2a7010
.LFUN_8c1fbee0_178:
    .long	FUN_8c1fdb60
    .balign 32
    .size FUN_8c1fbee0,.-FUN_8c1fbee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fc100,"ax",@progbits
    .align 5
    .global FUN_8c1fc100
    .type FUN_8c1fc100,@function
FUN_8c1fc100:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fc100_50,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fc100_40
    add	#-12,r15
    mov.l	r0,@r15
    mov.l	r0,@(4,r15)
    mov.l	r0,@(8,r15)
    mov.l	.LFUN_8c1fc100_54,r1
    mov	r8,r4
    mov	r8,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fc100_58,r1
    mov	r8,r4
    mov	#1,r5
    jsr	@r1
    nop
    mov	#0,r0
    bra	.LFUN_8c1fc100_42
    nop
    nop
    nop
    nop
.LFUN_8c1fc100_40:
    mov	#-1,r0
.LFUN_8c1fc100_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fc100_50:
    .long	FUN_8c1fdca0
.LFUN_8c1fc100_54:
    .long	FUN_0c1f3b20
.LFUN_8c1fc100_58:
    .long	FUN_8c1fdcc0
    .balign 32
    .size FUN_8c1fc100,.-FUN_8c1fc100
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fc160,"ax",@progbits
    .align 5
    .global FUN_8c1fc160
    .type FUN_8c1fc160,@function
FUN_8c1fc160:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fc160_50,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fc160_40
    add	#-12,r15
    mov.l	r0,@r15
    mov.l	r0,@(4,r15)
    mov.l	r0,@(8,r15)
    mov.l	.LFUN_8c1fc160_54,r1
    mov	r8,r4
    mov	r8,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fc160_58,r1
    mov	r8,r4
    mov	#18,r5
    jsr	@r1
    nop
    mov	#0,r0
    bra	.LFUN_8c1fc160_42
    nop
    nop
    nop
    nop
.LFUN_8c1fc160_40:
    mov	#-1,r0
.LFUN_8c1fc160_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fc160_50:
    .long	FUN_8c1fdca0
.LFUN_8c1fc160_54:
    .long	FUN_0c1f3b20
.LFUN_8c1fc160_58:
    .long	FUN_8c1fdcc0
    .balign 32
    .size FUN_8c1fc160,.-FUN_8c1fc160
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fc1e0,"ax",@progbits
    .align 5
    .global FUN_8c1fc1e0
    .type FUN_8c1fc1e0,@function
FUN_8c1fc1e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1fc1e0_30,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fc1e0_20
    mov.l	.LFUN_8c1fc1e0_34,r1
    mov	r8,r4
    jsr	@r1
    nop
    bra	.LFUN_8c1fc1e0_22
    nop
.LFUN_8c1fc1e0_20:
    mov	#-1,r0
.LFUN_8c1fc1e0_22:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fc1e0_30:
    .long	FUN_8c1fdca0
.LFUN_8c1fc1e0_34:
    .long	FUN_0c1f4940
    .balign 32
    .size FUN_8c1fc1e0,.-FUN_8c1fc1e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd420,"ax",@progbits
    .align 5
    .global FUN_8c1fd420
    .type FUN_8c1fd420,@function
FUN_8c1fd420:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.l	.LFUN_8c1fd420_144,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	r1,@(4,r2)
    mov.l	r1,@(8,r2)
    mov.l	r1,@(12,r2)
    mov.l	r1,@(16,r2)
    mov.l	r1,@(20,r2)
    mov.l	r1,@(24,r2)
    mov.l	r1,@(28,r2)
    mov.w	.LFUN_8c1fd420_142,r8
    mov.l	.LFUN_8c1fd420_148,r9
    mov.l	.LFUN_8c1fd420_14c,r4
    mov	#0,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_150,r4
    mov	#48,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_154,r4
    mov	#49,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_158,r4
    mov	#50,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_15c,r4
    mov	#51,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_160,r4
    mov	#52,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_164,r4
    mov	#53,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_168,r4
    mov	#54,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_16c,r4
    mov	#55,r5
    mov	r8,r6
    jsr	@r9
    nop
    mov.l	.LFUN_8c1fd420_170,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1fd420_90
    mov	#-1,r0
    bra	.LFUN_8c1fd420_132
    nop
.LFUN_8c1fd420_90:
    mov	#1,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c1fd420_a4
    mov.l	.LFUN_8c1fd420_150,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_178,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_a4:
    mov	#2,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c1fd420_b8
    mov.l	.LFUN_8c1fd420_154,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_17c,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_b8:
    mov	#4,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c1fd420_cc
    mov.l	.LFUN_8c1fd420_158,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_180,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_cc:
    mov	#8,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c1fd420_e0
    mov.l	.LFUN_8c1fd420_15c,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_184,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_e0:
    mov	#16,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c1fd420_f4
    mov.l	.LFUN_8c1fd420_160,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_188,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_f4:
    mov	#32,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c1fd420_108
    mov.l	.LFUN_8c1fd420_164,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_18c,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_108:
    mov	#64,r1
    and	r10,r1
    tst	r1,r1
    bt	.LFUN_8c1fd420_11c
    mov.l	.LFUN_8c1fd420_168,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_190,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_11c:
    mov	r10,r0
    and	#128,r0
    tst	r0,r0
    bt	.LFUN_8c1fd420_130
    mov.l	.LFUN_8c1fd420_16c,r5
    mov.w	.LFUN_8c1fd420_142,r6
    mov.l	.LFUN_8c1fd420_174,r1
    mov.l	.LFUN_8c1fd420_194,r4
    jsr	@r1
    nop
.LFUN_8c1fd420_130:
    mov	#0,r0
.LFUN_8c1fd420_132:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1fd420_142:
    .short	0x0400
.LFUN_8c1fd420_144:
    .long	_DAT_0c2fe010
.LFUN_8c1fd420_148:
    .long	_memset
.LFUN_8c1fd420_14c:
    .long	_DAT_0c2fcc10
.LFUN_8c1fd420_150:
    .long	_DAT_0c2fe010+32
.LFUN_8c1fd420_154:
    .long	_DAT_0c2fdc10
.LFUN_8c1fd420_158:
    .long	_DAT_0c2fec30
.LFUN_8c1fd420_15c:
    .long	_DAT_0c2fd810
.LFUN_8c1fd420_160:
    .long	_DAT_0c2fe430
.LFUN_8c1fd420_164:
    .long	_DAT_0c2fd410
.LFUN_8c1fd420_168:
    .long	_DAT_0c2fe830
.LFUN_8c1fd420_16c:
    .long	_DAT_0c2fd010
.LFUN_8c1fd420_170:
    .long	FUN_0c1f3c60
.LFUN_8c1fd420_174:
    .long	FUN_8c1fde60
.LFUN_8c1fd420_178:
    .long	FUN_8c1fd620
.LFUN_8c1fd420_17c:
    .long	FUN_8c1fd640
.LFUN_8c1fd420_180:
    .long	FUN_8c1fd660
.LFUN_8c1fd420_184:
    .long	FUN_8c1fd680
.LFUN_8c1fd420_188:
    .long	FUN_8c1fd6a0
.LFUN_8c1fd420_18c:
    .long	FUN_8c1fd6c0
.LFUN_8c1fd420_190:
    .long	FUN_8c1fd6e0
.LFUN_8c1fd420_194:
    .long	FUN_8c1fd700
.LFUN_8c1fd420_198:
    .long	0x00090009
    .balign 32
    .size FUN_8c1fd420,.-FUN_8c1fd420
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2fcc10
    .balign 32
    .size FUN_8c1fd5c0,.-FUN_8c1fd5c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd620,"ax",@progbits
    .align 5
    .global FUN_8c1fd620
    .type FUN_8c1fd620,@function
FUN_8c1fd620:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd620_18,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd620_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd620,.-FUN_8c1fd620
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd640,"ax",@progbits
    .align 5
    .global FUN_8c1fd640
    .type FUN_8c1fd640,@function
FUN_8c1fd640:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd640_18,r1
    mov	#1,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd640_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd640,.-FUN_8c1fd640
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fb7e0_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c1fb7e0_gamejam
    .type FUN_0c1fb7e0_gamejam,@function
FUN_0c1fb7e0_gamejam:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1fb7e0_gamejam_18,r1
    mov	#1,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1fb7e0_gamejam_18:
    .long	FUN_8c2054a0
    .balign 32
    .size FUN_0c1fb7e0_gamejam,.-FUN_0c1fb7e0_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd660,"ax",@progbits
    .align 5
    .global FUN_8c1fd660
    .type FUN_8c1fd660,@function
FUN_8c1fd660:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd660_18,r1
    mov	#2,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd660_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd660,.-FUN_8c1fd660
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd680,"ax",@progbits
    .align 5
    .global FUN_8c1fd680
    .type FUN_8c1fd680,@function
FUN_8c1fd680:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd680_18,r1
    mov	#3,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd680_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd680,.-FUN_8c1fd680
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd6a0,"ax",@progbits
    .align 5
    .global FUN_8c1fd6a0
    .type FUN_8c1fd6a0,@function
FUN_8c1fd6a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd6a0_18,r1
    mov	#4,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd6a0_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd6a0,.-FUN_8c1fd6a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd6c0,"ax",@progbits
    .align 5
    .global FUN_8c1fd6c0
    .type FUN_8c1fd6c0,@function
FUN_8c1fd6c0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd6c0_18,r1
    mov	#5,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd6c0_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd6c0,.-FUN_8c1fd6c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd6e0,"ax",@progbits
    .align 5
    .global FUN_8c1fd6e0
    .type FUN_8c1fd6e0,@function
FUN_8c1fd6e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd6e0_18,r1
    mov	#6,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd6e0_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd6e0,.-FUN_8c1fd6e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fd700,"ax",@progbits
    .align 5
    .global FUN_8c1fd700
    .type FUN_8c1fd700,@function
FUN_8c1fd700:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fd700_18,r1
    mov	#7,r4
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fd700_18:
    .long	FUN_0c1f3600
    .balign 32
    .size FUN_8c1fd700,.-FUN_8c1fd700
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2fcc50
    .balign 32
    .size FUN_8c1fdb60,.-FUN_8c1fdb60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f39e0,"ax",@progbits
    .align 5
    .global FUN_0c1f39e0
    .type FUN_0c1f39e0,@function
FUN_0c1f39e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f39e0_24,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_0c1f39e0_28,r2
    add	r2,r1
    mov.l	@(56,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f39e0_1a
    jsr	@r1
    nop
.LFUN_0c1f39e0_1a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f39e0_24:
    .short	0x0080
    nop
.LFUN_0c1f39e0_28:
    .long	_DAT_0c2fcc50
    .balign 32
    .size FUN_0c1f39e0,.-FUN_0c1f39e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3a20,"ax",@progbits
    .align 5
    .global FUN_0c1f3a20
    .type FUN_0c1f3a20,@function
FUN_0c1f3a20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r1
    mov	#7,r3
    mov.w	.LFUN_0c1f3a20_20,r7
    mov.l	.LFUN_0c1f3a20_24,r2
.LFUN_0c1f3a20_c:
    mul.l	r7,r1
    sts	macl,r0
    mov.l	r4,@(r0,r2)
    add	#1,r1
    cmp/gt	r3,r1
    bf	.LFUN_0c1f3a20_c
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f3a20_20:
    .short	0x0080
    nop
.LFUN_0c1f3a20_24:
    .long	_DAT_0c2fcc84
    .balign 32
    .size FUN_0c1f3a20,.-FUN_0c1f3a20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3a60,"ax",@progbits
    .align 5
    .global FUN_0c1f3a60
    .type FUN_0c1f3a60,@function
FUN_0c1f3a60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r1
    mov	#7,r3
    mov.w	.LFUN_0c1f3a60_20,r7
    mov.l	.LFUN_0c1f3a60_24,r2
.LFUN_0c1f3a60_c:
    mul.l	r7,r1
    sts	macl,r0
    mov.l	r4,@(r0,r2)
    add	#1,r1
    cmp/gt	r3,r1
    bf	.LFUN_0c1f3a60_c
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f3a60_20:
    .short	0x0080
    nop
.LFUN_0c1f3a60_24:
    .long	_DAT_0c2fcc88
    .balign 32
    .size FUN_0c1f3a60,.-FUN_0c1f3a60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3aa0,"ax",@progbits
    .align 5
    .global FUN_0c1f3aa0
    .type FUN_0c1f3aa0,@function
FUN_0c1f3aa0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r1
    mov	#7,r3
    mov.w	.LFUN_0c1f3aa0_20,r7
    mov.l	.LFUN_0c1f3aa0_24,r2
.LFUN_0c1f3aa0_c:
    mul.l	r7,r1
    sts	macl,r0
    mov.l	r4,@(r0,r2)
    add	#1,r1
    cmp/gt	r3,r1
    bf	.LFUN_0c1f3aa0_c
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f3aa0_20:
    .short	0x0080
    nop
.LFUN_0c1f3aa0_24:
    .long	_DAT_0c2fcc8c
    .balign 32
    .size FUN_0c1f3aa0,.-FUN_0c1f3aa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2fcc10
    .size FUN_8c1fdca0,.-FUN_8c1fdca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2fcc10
    .size FUN_8c1fdcc0,.-FUN_8c1fdcc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3b20,"ax",@progbits
    .align 5
    .global FUN_0c1f3b20
    .type FUN_0c1f3b20,@function
FUN_0c1f3b20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(8,r14),r3
    mov.l	@(12,r14),r0
    mov.l	@(16,r14),r8
    mov.w	.LFUN_0c1f3b20_30,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_0c1f3b20_34,r2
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
.LFUN_0c1f3b20_30:
    .short	0x0080
    nop
.LFUN_0c1f3b20_34:
    .long	_DAT_0c2fcc10
    .balign 32
    .size FUN_0c1f3b20,.-FUN_0c1f3b20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fdd20,"ax",@progbits
    .align 5
    .global FUN_8c1fdd20
    .type FUN_8c1fdd20,@function
FUN_8c1fdd20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c1fdd20_24,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_8c1fdd20_28,r1
    mov	#0,r0
    mov	#31,r3
    add	r1,r2
.LFUN_8c1fdd20_12:
    mov.b	@(r0,r5),r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_8c1fdd20_12
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1fdd20_24:
    .short	0x0080
    nop
.LFUN_8c1fdd20_28:
    .long	_DAT_0c2fcc5c
    .balign 32
    .size FUN_8c1fdd20,.-FUN_8c1fdd20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2fcc10
    .balign 32
    .size FUN_8c1fdd60,.-FUN_8c1fdd60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2fcc7c
.LFUN_8c1fdde0_28:
    .long	_memcpy
    .balign 32, 0
    .size FUN_8c1fdde0,.-FUN_8c1fdde0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3c60,"ax",@progbits
    .align 5
    .global FUN_0c1f3c60
    .type FUN_0c1f3c60,@function
FUN_0c1f3c60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f3c60_24,r1
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f3c60_28,r1
    mov	#8,r4
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f3c60_2c,r1
    mov.l	r0,@r1
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1f3c60_24:
    .long	FUN_8c205000
.LFUN_0c1f3c60_28:
    .long	FUN_8c205040
.LFUN_0c1f3c60_2c:
    .long	_DAT_0c2a7014
    .balign 32
    .size FUN_0c1f3c60,.-FUN_0c1f3c60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2a7014
.LFUN_8c1fde60_28:
    .long	FUN_0c1fb3e0
    .balign 32
    .size FUN_8c1fde60,.-FUN_8c1fde60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3ce0,"ax",@progbits
    .align 5
    .global FUN_0c1f3ce0
    .type FUN_0c1f3ce0,@function
FUN_0c1f3ce0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f3ce0_1c,r1
    mov.l	.LFUN_0c1f3ce0_20,r2
    mov.l	@r1,r4
    jsr	@r2
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1f3ce0_1c:
    .long	_DAT_0c2a7014
.LFUN_0c1f3ce0_20:
    .long	FUN_8c205540
    .balign 32
    .size FUN_0c1f3ce0,.-FUN_0c1f3ce0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3d20,"ax",@progbits
    .align 5
    .global FUN_0c1f3d20
    .type FUN_0c1f3d20,@function
FUN_0c1f3d20:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f3d20_1c,r1
    mov.l	.LFUN_0c1f3d20_20,r2
    mov.l	@r1,r4
    jsr	@r2
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1f3d20_1c:
    .long	_DAT_0c2a7014
.LFUN_0c1f3d20_20:
    .long	FUN_8c2052c0
    .balign 32
    .size FUN_0c1f3d20,.-FUN_0c1f3d20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3d80,"ax",@progbits
    .align 5
    .global FUN_0c1f3d80
    .type FUN_0c1f3d80,@function
FUN_0c1f3d80:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f3d80_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1f3d80_18:
    .long	FUN_8c205340
    .balign 32, 0
    .size FUN_0c1f3d80,.-FUN_0c1f3d80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1fdf60,"ax",@progbits
    .align 5
    .global FUN_8c1fdf60
    .type FUN_8c1fdf60,@function
FUN_8c1fdf60:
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
    mov.l	.LFUN_8c1fdf60_80,r8
    mov.l	r1,@r15
    mov.l	r2,@(4,r15)
    mov.l	r3,@(8,r15)
    mov.l	r1,@(12,r15)
    mov.l	r7,@(16,r15)
    mov.l	.LFUN_8c1fdf60_84,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c1fdf60_88,r1
    add	#20,r15
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1fdf60_70
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c1fdf60_70:
    add	#64,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1fdf60_80:
    .long	_DAT_0c2a7018
.LFUN_8c1fdf60_84:
    .long	_vsprintf
.LFUN_8c1fdf60_88:
    .long	__vmsfs_dbg_out
    .balign 32
    .size FUN_8c1fdf60,.-FUN_8c1fdf60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c303a84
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

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_8c1fe1a0,.-FUN_8c1fe1a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	FUN_0c1f7e80
.LFUN_8c200a80_a8:
    .long	FUN_0c1f86e0
.LFUN_8c200a80_ac:
    .long	FUN_0c1f8800
.LFUN_8c200a80_b0:
    .long	FUN_0c1f8560
.LFUN_8c200a80_b4:
    .long	FUN_0c1f85a0
.LFUN_8c200a80_b8:
    .long	0x0000fffc
.LFUN_8c200a80_bc:
    .long	_memset
.LFUN_8c200a80_c0:
    .long	FUN_0c1f8720
    .balign 32
    .size FUN_8c200a80,.-FUN_8c200a80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3600,"ax",@progbits
    .align 5
    .global FUN_0c1f3600
    .type FUN_0c1f3600,@function
FUN_0c1f3600:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
.LFUN_0c1f3600_e:
    mov.w	.LFUN_0c1f3600_30,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.LFUN_0c1f3600_34,r1
    mov	r2,r8
    add	r1,r8
    mov.l	@(8,r8),r2
    mov	#20,r1
    cmp/hi	r1,r2
    bf	.LFUN_0c1f3600_26
    bra	.LFUN_0c1f3600_2e0
    nop
.LFUN_0c1f3600_26:
    mova	.LFUN_0c1f3600_38,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
.LFUN_0c1f3600_30:
    .short	0x0080
    nop
.LFUN_0c1f3600_34:
    .long	_DAT_0c2fcc10
.LFUN_0c1f3600_38:
    .long	0x007002b0
    .long	0x009002b0
    .long	0x00d000b0
    .long	0x011000f0
    .long	0x01700130
    .long	0x01d00150
    .long	0x021001f0
    .long	0x01900250
    .long	0x027001b0
    .long	0x02b00050
    .long	0x00090290
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x18445485
    .long	0xa00ed1b1
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x18445485
    .short	0xd1aa
.LFUN_0c1f3600_a6:
    jsr	@r1
    nop
    mov	r0,r9
    bra	.LFUN_0c1f3600_300
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    add	#-4,r15
    mov	r8,r5
    add	#76,r5
    mov.l	@(28,r8),r6
    mov	r8,r7
    add	#108,r7
    mov.l	@(36,r8),r1
    mov.l	r1,@r15
    mov.l	.LFUN_0c1f3600_354,r1
    bra	.LFUN_0c1f3600_2d4
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	@(40,r4),r1
    mov.l	r1,@(16,r8)
    mov.l	@(24,r8),r5
    mov.l	.LFUN_0c1f3600_358,r1
    bra	.LFUN_0c1f3600_1e8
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
    mov.l	@(20,r8),r4
    mov.l	@(40,r4),r1
    mov.l	r1,@(16,r8)
    mov.l	@(24,r8),r5
    mov.l	@(28,r8),r6
    mov.l	.LFUN_0c1f3600_35c,r1
    bra	.LFUN_0c1f3600_2aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	@(40,r4),r1
    mov.l	r1,@(16,r8)
    mov.l	@(24,r8),r5
    mov.l	@(28,r8),r6
    mov.l	.LFUN_0c1f3600_360,r1
    bra	.LFUN_0c1f3600_2aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov	r8,r5
    add	#44,r5
    mov.l	.LFUN_0c1f3600_364,r1
    bra	.LFUN_0c1f3600_1e8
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
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov	r8,r5
    add	#44,r5
    mov	r8,r6
    add	#60,r6
    mov.l	.LFUN_0c1f3600_368,r1
    bra	.LFUN_0c1f3600_2aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov	r8,r5
    add	#44,r5
    mov	r8,r1
    add	#28,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    add	#4,r1
    mov.b	@r1,r7
    extu.b	r7,r7
    mov.l	.LFUN_0c1f3600_36c,r1
    bra	.LFUN_0c1f3600_20e
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov.l	@(24,r8),r5
    mov.l	.LFUN_0c1f3600_370,r1
    bra	.LFUN_0c1f3600_1e8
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
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov.l	@(24,r8),r5
    mov.l	.LFUN_0c1f3600_374,r1
    bra	.LFUN_0c1f3600_1e8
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
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov.l	@(24,r8),r5
    mov.l	.LFUN_0c1f3600_378,r1
.LFUN_0c1f3600_1e8:
    jsr	@r1
    nop
    mov	r0,r9
    bra	.LFUN_0c1f3600_300
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov	r8,r5
    add	#44,r5
    mov.l	@(28,r8),r6
    mov.l	@(32,r8),r7
    mov.l	.LFUN_0c1f3600_37c,r1
.LFUN_0c1f3600_20e:
    jsr	@r1
    nop
    mov	r0,r9
    bra	.LFUN_0c1f3600_300
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    add	#-8,r15
    mov	r8,r5
    add	#44,r5
    mov.l	@(28,r8),r6
    mov.l	@(32,r8),r7
    mov	r8,r1
    add	#108,r1
    mov.l	r1,@r15
    mov.l	@(40,r8),r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_0c1f3600_380,r1
    bra	.LFUN_0c1f3600_25a
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    add	#-8,r15
    mov	r8,r5
    add	#44,r5
    mov.l	@(28,r8),r6
    mov.l	@(32,r8),r7
    mov	r8,r1
    add	#108,r1
    mov.l	r1,@r15
    mov.l	@(40,r8),r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_0c1f3600_384,r1
.LFUN_0c1f3600_25a:
    jsr	@r1
    nop
    mov	r0,r9
    add	#8,r15
    bra	.LFUN_0c1f3600_300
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
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    add	#-4,r15
    mov	r8,r5
    add	#44,r5
    mov.l	@(28,r8),r6
    mov.l	@(32,r8),r7
    mov.l	@(36,r8),r1
    mov.l	r1,@r15
    mov.l	.LFUN_0c1f3600_388,r1
    bra	.LFUN_0c1f3600_2d4
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    mov.l	@(24,r8),r5
    mov.l	@(28,r8),r6
    mov.l	.LFUN_0c1f3600_38c,r1
.LFUN_0c1f3600_2aa:
    jsr	@r1
    nop
    mov	r0,r9
    bra	.LFUN_0c1f3600_300
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	@(20,r8),r4
    mov.l	r4,@(16,r8)
    add	#-4,r15
    mov	r8,r5
    add	#44,r5
    mov.l	@(28,r8),r6
    mov.l	@(32,r8),r7
    mov.l	@(36,r8),r1
    mov.l	r1,@r15
    mov.l	.LFUN_0c1f3600_390,r1
.LFUN_0c1f3600_2d4:
    jsr	@r1
    nop
    mov	r0,r9
    add	#4,r15
    bra	.LFUN_0c1f3600_300
    nop
.LFUN_0c1f3600_2e0:
    mov.l	.LFUN_0c1f3600_394,r1
    jsr	@r1
    nop
.LFUN_0c1f3600_2e6:
    bra	.LFUN_0c1f3600_e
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
.LFUN_0c1f3600_300:
    mov.w	.LFUN_0c1f3600_348,r1
    cmp/eq	r1,r9
    bf	.LFUN_0c1f3600_30e
    mov.l	.LFUN_0c1f3600_398,r1
    mov.l	@(16,r8),r4
    jsr	@r1
    nop
.LFUN_0c1f3600_30e:
    mov.l	.LFUN_0c1f3600_39c,r1
    mov	r10,r0
    shll2	r0
    mov.l	r9,@(r0,r1)
    mov.l	@(8,r8),r5
    mov	r8,r2
    add	#64,r2
    mov.l	@(60,r2),r7
    mov	#0,r1
    mov.l	r1,@r8
    mov.l	r1,@(4,r8)
    mov.l	r1,@(8,r8)
    mov.l	r1,@(12,r8)
    mov.l	r1,@(16,r8)
    mov.l	r1,@(20,r8)
    mov.l	r1,@(24,r8)
    mov.l	r1,@(28,r8)
    mov.l	r1,@(32,r8)
    mov.l	r1,@(36,r8)
    mov.l	r1,@(40,r8)
    mov.l	@(52,r2),r1
    tst	r1,r1
    bt	.LFUN_0c1f3600_2e6
    mov	r10,r4
    mov	r9,r6
    jsr	@r1
    nop
    bra	.LFUN_0c1f3600_e
    nop
.LFUN_0c1f3600_348:
    .short	0xff01
    nop
.LFUN_0c1f3600_34c:
    .long	FUN_0c1f4720
.LFUN_0c1f3600_350:
    .long	FUN_0c1f45e0
.LFUN_0c1f3600_354:
    .long	FUN_0c1f4b00
.LFUN_0c1f3600_358:
    .long	FUN_0c1f5a80
.LFUN_0c1f3600_35c:
    .long	FUN_0c1f6000
.LFUN_0c1f3600_360:
    .long	FUN_0c1f5c40
.LFUN_0c1f3600_364:
    .long	FUN_0c1f6960
.LFUN_0c1f3600_368:
    .long	FUN_0c1f6bc0
.LFUN_0c1f3600_36c:
    .long	FUN_0c1f6fa0
.LFUN_0c1f3600_370:
    .long	FUN_0c1f7760
.LFUN_0c1f3600_374:
    .long	FUN_0c1f8c20
.LFUN_0c1f3600_378:
    .long	FUN_0c1f8cc0
.LFUN_0c1f3600_37c:
    .long	FUN_0c1f8d60
.LFUN_0c1f3600_380:
    .long	FUN_0c1f8e20
.LFUN_0c1f3600_384:
    .long	FUN_0c1f90c0
.LFUN_0c1f3600_388:
    .long	FUN_0c1f93e0
.LFUN_0c1f3600_38c:
    .long	FUN_0c1f6a80
.LFUN_0c1f3600_390:
    .long	FUN_0c1f9540
.LFUN_0c1f3600_394:
    .long	FUN_0c1f3d60_gamejam
.LFUN_0c1f3600_398:
    .long	FUN_0c1f4940
.LFUN_0c1f3600_39c:
    .long	_DAT_0c2fe010
    .size FUN_0c1f3600,.-FUN_0c1f3600
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3ea0,"ax",@progbits
    .align 5
    .global FUN_0c1f3ea0
    .type FUN_0c1f3ea0,@function
FUN_0c1f3ea0:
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
    mov.l	.LFUN_0c1f3ea0_f8,r2
    mov.l	.LFUN_0c1f3ea0_fc,r1
    mov.l	r1,@r2
    mov	#0,r2
    mov	#7,r1
    mov.l	.LFUN_0c1f3ea0_100,r7
    mov	#0,r3
.LFUN_0c1f3ea0_22:
    mov	r2,r0
    shll2	r0
    mov.l	r3,@(r0,r7)
    add	#1,r2
    cmp/gt	r1,r2
    bf	.LFUN_0c1f3ea0_22
    mov.l	.LFUN_0c1f3ea0_fc,r1
    mov	#0,r8
    mov.l	r8,@r1
    mov.l	r8,@(4,r1)
    mov.l	r8,@(8,r1)
    mov.l	r8,@(12,r1)
    mov.l	r8,@(16,r1)
    mov.w	.LFUN_0c1f3ea0_f4,r6
    mov.l	.LFUN_0c1f3ea0_104,r1
    mov.l	.LFUN_0c1f3ea0_108,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f3ea0_10c,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f3ea0_110,r1
    mov.l	r8,@r1
    mov	#0,r2
    mov	#1,r3
    mov	r1,r7
    mov	#7,r6
.LFUN_0c1f3ea0_5c:
    tst	r3,r9
    bt	.LFUN_0c1f3ea0_66
    mov.l	@r7,r1
    add	#1,r1
    mov.l	r1,@r7
.LFUN_0c1f3ea0_66:
    add	#1,r2
    add	r3,r3
    cmp/gt	r6,r2
    bf	.LFUN_0c1f3ea0_5c
    tst	r10,r10
    bt	.LFUN_0c1f3ea0_a0
    mov.l	.LFUN_0c1f3ea0_114,r1
    mov	r11,r4
    mov	r9,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f3ea0_f8,r1
    mov.l	@r1,r2
    mov	#0,r1
    bra	.LFUN_0c1f3ea0_b2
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
.LFUN_0c1f3ea0_a0:
    mov.l	.LFUN_0c1f3ea0_118,r1
    mov	r11,r4
    mov	r9,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f3ea0_f8,r1
    mov.l	@r1,r2
    mov	#1,r1
.LFUN_0c1f3ea0_b2:
    mov.l	r1,@(8,r2)
    mov.l	.LFUN_0c1f3ea0_11c,r8
    mov	#8,r1
    mov.l	r1,@r8
    mov.l	.LFUN_0c1f3ea0_120,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	.LFUN_0c1f3ea0_124,r1
    mov	#10,r4
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#72,r1
    mul.l	r1,r2
    sts	macl,r6
    mov.l	.LFUN_0c1f3ea0_104,r1
    mov.l	.LFUN_0c1f3ea0_128,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f3ea0_12c,r1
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
.LFUN_0c1f3ea0_f4:
    .short	0x0a40
    nop
.LFUN_0c1f3ea0_f8:
    .long	_DAT_0c303a84
.LFUN_0c1f3ea0_fc:
    .long	_DAT_0c303030
.LFUN_0c1f3ea0_100:
    .long	_DAT_0c303a88
.LFUN_0c1f3ea0_104:
    .long	_memset
.LFUN_0c1f3ea0_108:
    .long	_DAT_0c303044
.LFUN_0c1f3ea0_10c:
    .long	FUN_8c1fe000
.LFUN_0c1f3ea0_110:
    .long	_DAT_0c2a76c0
.LFUN_0c1f3ea0_114:
    .long	FUN_0c1f40c0
.LFUN_0c1f3ea0_118:
    .long	FUN_8c1fe1a0
.LFUN_0c1f3ea0_11c:
    .long	_DAT_0c2a76b8
.LFUN_0c1f3ea0_120:
    .long	_DAT_0c2a76bc
.LFUN_0c1f3ea0_124:
    .long	FUN_8c206900
.LFUN_0c1f3ea0_128:
    .long	_DAT_0c2a7478
.LFUN_0c1f3ea0_12c:
    .long	FUN_8c206f00
.LFUN_0c1f3ea0_130:
    .long	0x00090009
    .balign 32
    .size FUN_0c1f3ea0,.-FUN_0c1f3ea0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f40c0,"ax",@progbits
    .align 5
    .global FUN_0c1f40c0
    .type FUN_0c1f40c0,@function
FUN_0c1f40c0:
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
    mov.l	.LFUN_0c1f40c0_1e8,r8
    cmp/eq	#33,r0
    bt	.LFUN_0c1f40c0_80
    mov	#33,r1
    cmp/gt	r1,r0
    bt	.LFUN_0c1f40c0_40
    cmp/eq	#15,r0
    bt	.LFUN_0c1f40c0_60
    bra	.LFUN_0c1f40c0_e0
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
.LFUN_0c1f40c0_40:
    cmp/eq	#65,r0
    bt	.LFUN_0c1f40c0_a0
    cmp/eq	#122,r0
    bt	.LFUN_0c1f40c0_c0
    bra	.LFUN_0c1f40c0_e0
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
.LFUN_0c1f40c0_60:
    mov.l	.LFUN_0c1f40c0_1ec,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_0c1f40c0_1f0,r1
    mov.l	@r1,r13
    mov.l	.LFUN_0c1f40c0_1f4,r1
    mov.l	@r1,r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_0c1f40c0_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f40c0_80:
    mov.l	.LFUN_0c1f40c0_1ec,r1
    mov.l	@r1,r2
    mov	#1,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_0c1f40c0_1f0,r1
    mov.l	@(4,r1),r13
    mov.l	.LFUN_0c1f40c0_1f4,r1
    mov.l	@(4,r1),r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_0c1f40c0_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f40c0_a0:
    mov.l	.LFUN_0c1f40c0_1ec,r1
    mov.l	@r1,r2
    mov	#2,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_0c1f40c0_1f0,r1
    mov.l	@(8,r1),r13
    mov.l	.LFUN_0c1f40c0_1f4,r1
    mov.l	@(8,r1),r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_0c1f40c0_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f40c0_c0:
    mov.l	.LFUN_0c1f40c0_1ec,r1
    mov.l	@r1,r2
    mov	#3,r1
    mov.l	r1,@(4,r2)
    mov.l	.LFUN_0c1f40c0_1f0,r1
    mov.l	@(12,r1),r13
    mov.l	.LFUN_0c1f40c0_1f4,r1
    mov.l	@(12,r1),r1
    mov.l	r1,@(8,r14)
    bra	.LFUN_0c1f40c0_e6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f40c0_e0:
    mov.w	.LFUN_0c1f40c0_1e0,r0
    bra	.LFUN_0c1f40c0_1c8
    nop
.LFUN_0c1f40c0_e6:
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
    mov.l	.LFUN_0c1f40c0_1f8,r10
.LFUN_0c1f40c0_108:
    mov.l	@(12,r14),r2
    mov.l	@r14,r3
    tst	r3,r2
    bt	.LFUN_0c1f40c0_1b4
    mov	r8,r2
    add	#2,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov.w	r12,@r8
    mov	#76,r1
    mul.l	r1,r12
    sts	macl,r1
    mov.l	.LFUN_0c1f40c0_1fc,r2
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
    mov.w	.LFUN_0c1f40c0_1e2,r1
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
    mov.w	.LFUN_0c1f40c0_1e4,r6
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
.LFUN_0c1f40c0_1b4:
    add	#1,r12
    mov.l	@(12,r14),r1
    add	r1,r1
    mov.l	r1,@(12,r14)
    mov.w	.LFUN_0c1f40c0_1e6,r1
    add	r1,r8
    mov	#7,r1
    cmp/gt	r1,r12
    bf	.LFUN_0c1f40c0_108
    mov	#0,r0
.LFUN_0c1f40c0_1c8:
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
.LFUN_0c1f40c0_1e0:
    .short	0xff00
.LFUN_0c1f40c0_1e2:
    .short	0x0220
.LFUN_0c1f40c0_1e4:
    .short	0x0100
.LFUN_0c1f40c0_1e6:
    .short	0x0148
.LFUN_0c1f40c0_1e8:
    .long	_DAT_0c303044
.LFUN_0c1f40c0_1ec:
    .long	_DAT_0c303a84
.LFUN_0c1f40c0_1f0:
    .long	_buCapsFats
.LFUN_0c1f40c0_1f4:
    .long	_buCapsDirs
.LFUN_0c1f40c0_1f8:
    .long	_memset
.LFUN_0c1f40c0_1fc:
    .long	_DAT_0c2a7218
    .size FUN_0c1f40c0,.-FUN_0c1f40c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f42c0,"ax",@progbits
    .align 5
    .global FUN_0c1f42c0
    .type FUN_0c1f42c0,@function
FUN_0c1f42c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.w	.LFUN_0c1f42c0_3c,r6
    mul.l	r6,r9
    sts	macl,r8
    mov.l	.LFUN_0c1f42c0_40,r1
    add	r1,r8
    mov.l	.LFUN_0c1f42c0_44,r1
    mov	r8,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	#76,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f42c0_48,r2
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
.LFUN_0c1f42c0_3c:
    .short	0x0148
    nop
.LFUN_0c1f42c0_40:
    .long	_DAT_0c303044
.LFUN_0c1f42c0_44:
    .long	_memset
.LFUN_0c1f42c0_48:
    .long	_DAT_0c2a7218
    .balign 32
    .size FUN_0c1f42c0,.-FUN_0c1f42c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f4320,"ax",@progbits
    .align 5
    .global FUN_0c1f4320
    .type FUN_0c1f4320,@function
FUN_0c1f4320:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f4320_19c,r1
    mov.l	@r1,r1
    mov.l	@(8,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f4320_2e
    tst	r5,r5
    bt	.LFUN_0c1f4320_2e
    mov.w	.LFUN_0c1f4320_192,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f4320_1a0,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(4,r10),r2
    mov	#3,r1
    cmp/hi	r1,r2
    bf	.LFUN_0c1f4320_32
.LFUN_0c1f4320_2e:
    bra	.LFUN_0c1f4320_180
    nop
.LFUN_0c1f4320_32:
    mova	.LFUN_0c1f4320_3c,r0
    mov.b	@(r0,r2),r1
    braf	r1
    nop
    nop
.LFUN_0c1f4320_3c:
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
.LFUN_0c1f4320_a8:
    mov	r3,r1
    add	r7,r1
    add	#1,r1
    shll8	r1
    add	r1,r1
    add	#32,r1
    cmp/gt	r6,r1
    bt	.LFUN_0c1f4320_180
    mov	r10,r2
    add	#2,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov.w	r4,@r10
    mov	#76,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.LFUN_0c1f4320_1ac,r2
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
    mov.w	.LFUN_0c1f4320_194,r1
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
    mov.w	.LFUN_0c1f4320_196,r6
    mov.l	.LFUN_0c1f4320_1b0,r8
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
    bra	.LFUN_0c1f4320_182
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
.LFUN_0c1f4320_180:
    mov.w	.LFUN_0c1f4320_198,r0
.LFUN_0c1f4320_182:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f4320_192:
    .short	0x0148
.LFUN_0c1f4320_194:
    .short	0x0220
.LFUN_0c1f4320_196:
    .short	0x0100
.LFUN_0c1f4320_198:
    .short	0xff00
    nop
.LFUN_0c1f4320_19c:
    .long	_DAT_0c303a84
.LFUN_0c1f4320_1a0:
    .long	_DAT_0c303044
.LFUN_0c1f4320_1a4:
    .long	_buCapsFats
.LFUN_0c1f4320_1a8:
    .long	_buCapsDirs
.LFUN_0c1f4320_1ac:
    .long	_DAT_0c2a7218
.LFUN_0c1f4320_1b0:
    .long	_memset
    .balign 32
    .size FUN_0c1f4320,.-FUN_0c1f4320
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f44e0,"ax",@progbits
    .align 5
    .global FUN_0c1f44e0
    .type FUN_0c1f44e0,@function
FUN_0c1f44e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f44e0_24,r6
    mov.l	.LFUN_0c1f44e0_28,r1
    mov.l	.LFUN_0c1f44e0_2c,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f44e0_30,r1
    jsr	@r1
    nop
    mov	#0,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f44e0_24:
    .short	0x0a40
    nop
.LFUN_0c1f44e0_28:
    .long	_memset
.LFUN_0c1f44e0_2c:
    .long	_DAT_0c303044
.LFUN_0c1f44e0_30:
    .long	FUN_0c1fdb20
    .balign 32
    .size FUN_0c1f44e0,.-FUN_0c1f44e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f4580,"ax",@progbits
    .align 5
    .global FUN_0c1f4580
    .type FUN_0c1f4580,@function
FUN_0c1f4580:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f4580_3c,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f4580_40,r1
    mov	r2,r8
    add	r1,r8
    mov.l	.LFUN_0c1f4580_44,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f4580_2e
    mov	r8,r1
    add	#8,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f4580_2e
    mov	#1,r0
    bra	.LFUN_0c1f4580_30
    nop
.LFUN_0c1f4580_2e:
    mov	#0,r0
.LFUN_0c1f4580_30:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f4580_3c:
    .short	0x0148
    nop
.LFUN_0c1f4580_40:
    .long	_DAT_0c303044
.LFUN_0c1f4580_44:
    .long	FUN_0c1fe320
    .balign 32
    .size FUN_0c1f4580,.-FUN_0c1f4580
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f45e0,"ax",@progbits
    .align 5
    .global FUN_0c1f45e0
    .type FUN_0c1f45e0,@function
FUN_0c1f45e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.w	.LFUN_0c1f45e0_110,r1
    mul.l	r1,r9
    sts	macl,r2
    mov.l	.LFUN_0c1f45e0_118,r1
    mov	r2,r8
    add	r1,r8
    mov.l	.LFUN_0c1f45e0_11c,r1
    mov.l	@r1,r1
    mov.l	@(8,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_0c1f45e0_40
    mov.l	.LFUN_0c1f45e0_120,r1
    jsr	@r1
    nop
    bra	.LFUN_0c1f45e0_102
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
.LFUN_0c1f45e0_40:
    mov.w	.LFUN_0c1f45e0_110,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f45e0_124,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bf	.LFUN_0c1f45e0_54
    mov.w	.LFUN_0c1f45e0_112,r0
    bra	.LFUN_0c1f45e0_102
    nop
.LFUN_0c1f45e0_54:
    mov.w	.LFUN_0c1f45e0_110,r6
    mul.l	r6,r9
    sts	macl,r2
    mov.l	.LFUN_0c1f45e0_118,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f45e0_128,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r9
    sts	macl,r3
    add	r7,r3
    mov.w	.LFUN_0c1f45e0_114,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f45e0_12c,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.LFUN_0c1f45e0_130,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov.l	@(28,r8),r5
    mov.l	.LFUN_0c1f45e0_134,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f45e0_b4
    mov	r8,r1
    add	#9,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov.w	.LFUN_0c1f45e0_112,r0
    bra	.LFUN_0c1f45e0_102
    nop
.LFUN_0c1f45e0_b4:
    mov.l	.LFUN_0c1f45e0_138,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f45e0_100
    mov.l	@(28,r8),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(48,r2)
    mov	r8,r1
    add	#9,r1
    mov	#1,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov	#0,r0
    add	#2,r1
    mov.b	r0,@r1
    add	#1,r1
    mov.b	r0,@r1
    add	#1,r1
    mov.b	r0,@r1
    mov.l	.LFUN_0c1f45e0_13c,r1
    mov	r9,r4
    jsr	@r1
    nop
    bra	.LFUN_0c1f45e0_102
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
.LFUN_0c1f45e0_100:
    mov	#-125,r0
.LFUN_0c1f45e0_102:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f45e0_110:
    .short	0x0148
.LFUN_0c1f45e0_112:
    .short	0xff01
.LFUN_0c1f45e0_114:
    .short	0x0080
    nop
.LFUN_0c1f45e0_118:
    .long	_DAT_0c303044
.LFUN_0c1f45e0_11c:
    .long	_DAT_0c303a84
.LFUN_0c1f45e0_120:
    .long	FUN_0c1f48a0
.LFUN_0c1f45e0_124:
    .long	_DAT_0c303046
.LFUN_0c1f45e0_128:
    .long	_DAT_0c25a73c
.LFUN_0c1f45e0_12c:
    .long	_DAT_0c2fcc10
.LFUN_0c1f45e0_130:
    .long	FUN_0c1f39e0
.LFUN_0c1f45e0_134:
    .long	FUN_0c1fd780
.LFUN_0c1f45e0_138:
    .long	FUN_8c202dc0
.LFUN_0c1f45e0_13c:
    .long	FUN_0c1f85e0
    .size FUN_0c1f45e0,.-FUN_0c1f45e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f4720,"ax",@progbits
    .align 5
    .global FUN_0c1f4720
    .type FUN_0c1f4720,@function
FUN_0c1f4720:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.w	.LFUN_0c1f4720_150,r6
    mul.l	r6,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f4720_158,r7
    mov	r1,r8
    add	r7,r8
    mov	#76,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f4720_15c,r2
    add	r2,r1
    mov.l	r1,@(28,r8)
    mul.l	r6,r9
    sts	macl,r2
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f4720_160,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r9
    sts	macl,r3
    add	r7,r3
    mov.w	.LFUN_0c1f4720_152,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f4720_164,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.LFUN_0c1f4720_168,r1
    jsr	@r1
    nop
    mov.l	@(28,r8),r5
    mov.l	.LFUN_0c1f4720_16c,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f4720_7e
    mov	r8,r1
    add	#9,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov.w	.LFUN_0c1f4720_154,r0
    bra	.LFUN_0c1f4720_142
    nop
.LFUN_0c1f4720_7e:
    mov.l	.LFUN_0c1f4720_170,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f4720_140
    mov.l	@(28,r8),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(48,r2)
    mov.l	.LFUN_0c1f4720_174,r6
    mov.l	.LFUN_0c1f4720_178,r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f4720_a6
    mov.w	.LFUN_0c1f4720_154,r0
    bra	.LFUN_0c1f4720_142
    nop
.LFUN_0c1f4720_a6:
    mov	r8,r2
    add	#9,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov	r8,r1
    add	#10,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    mov.l	@(4,r8),r2
    mov	#3,r1
    cmp/hi	r1,r2
    bt	.LFUN_0c1f4720_140
    mova	.LFUN_0c1f4720_d0,r0
    mov.b	@(r0,r2),r1
    braf	r1
    nop
    nop
.LFUN_0c1f4720_d0:
    .long	0x52321206
    .long	0xa034e00f
    .long	0x00090009
    .long	0x00090009
    .long	0xa02ee021
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0xa01ee041
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0xa00ee07a
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_0c1f4720_140:
    mov	#-125,r0
.LFUN_0c1f4720_142:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f4720_150:
    .short	0x0148
.LFUN_0c1f4720_152:
    .short	0x0080
.LFUN_0c1f4720_154:
    .short	0xff01
    nop
.LFUN_0c1f4720_158:
    .long	_DAT_0c303044
.LFUN_0c1f4720_15c:
    .long	_DAT_0c2a7218
.LFUN_0c1f4720_160:
    .long	_DAT_0c25a780
.LFUN_0c1f4720_164:
    .long	_DAT_0c2fcc10
.LFUN_0c1f4720_168:
    .long	FUN_0c1f39e0
.LFUN_0c1f4720_16c:
    .long	FUN_0c1fd780
.LFUN_0c1f4720_170:
    .long	FUN_8c202dc0
.LFUN_0c1f4720_174:
    .long	_DAT_0c2a86c4
.LFUN_0c1f4720_178:
    .long	FUN_0c1fdda0
    .balign 32
    .size FUN_0c1f4720,.-FUN_0c1f4720
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f48a0,"ax",@progbits
    .align 5
    .global FUN_0c1f48a0
    .type FUN_0c1f48a0,@function
FUN_0c1f48a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.w	.LFUN_0c1f48a0_6e,r7
    mov.l	.LFUN_0c1f48a0_74,r6
    mul.l	r7,r8
    sts	macl,r1
    add	r6,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f48a0_60
    sts	macl,r2
    add	r6,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f48a0_78,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r7,r8
    sts	macl,r3
    add	r6,r3
    mov.w	.LFUN_0c1f48a0_70,r1
    mul.l	r1,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f48a0_7c,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.LFUN_0c1f48a0_80,r1
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f48a0_84,r1
    mov	r8,r4
    jsr	@r1
    nop
    bra	.LFUN_0c1f48a0_62
    nop
.LFUN_0c1f48a0_60:
    mov.w	.LFUN_0c1f48a0_72,r0
.LFUN_0c1f48a0_62:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f48a0_6e:
    .short	0x0148
.LFUN_0c1f48a0_70:
    .short	0x0080
.LFUN_0c1f48a0_72:
    .short	0xff01
.LFUN_0c1f48a0_74:
    .long	_DAT_0c303044
.LFUN_0c1f48a0_78:
    .long	_DAT_0c25a73c
.LFUN_0c1f48a0_7c:
    .long	_DAT_0c2fcc10
.LFUN_0c1f48a0_80:
    .long	FUN_0c1f39e0
.LFUN_0c1f48a0_84:
    .long	FUN_0c1f85e0
    .balign 32
    .size FUN_0c1f48a0,.-FUN_0c1f48a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f4940,"ax",@progbits
    .align 5
    .global FUN_0c1f4940
    .type FUN_0c1f4940,@function
FUN_0c1f4940:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_0c1f4940_46,r3
    mul.l	r3,r4
    sts	macl,r1
    mov.l	.LFUN_0c1f4940_4c,r2
    mov	r1,r7
    add	r2,r7
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f4940_3c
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
    bra	.LFUN_0c1f4940_3e
    nop
.LFUN_0c1f4940_3c:
    mov.w	.LFUN_0c1f4940_48,r0
.LFUN_0c1f4940_3e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1f4940_46:
    .short	0x0148
.LFUN_0c1f4940_48:
    .short	0xff01
    nop
.LFUN_0c1f4940_4c:
    .long	_DAT_0c303044
    .balign 32
    .size FUN_0c1f4940,.-FUN_0c1f4940
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f49a0,"ax",@progbits
    .align 5
    .global FUN_0c1f49a0
    .type FUN_0c1f49a0,@function
FUN_0c1f49a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r10
    mov	r6,r9
    mov.w	.LFUN_0c1f49a0_118,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f49a0_124,r2
    mov	r1,r11
    add	r2,r11
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f49a0_40
    mov.l	.LFUN_0c1f49a0_128,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f49a0_60
    mov.l	.LFUN_0c1f49a0_12c,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f49a0_40:
    mov.w	.LFUN_0c1f49a0_11a,r0
    bra	.LFUN_0c1f49a0_104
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
.LFUN_0c1f49a0_60:
    mov.l	.LFUN_0c1f49a0_130,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f49a0_40
    mov.w	.LFUN_0c1f49a0_118,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f49a0_134,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f49a0_40
    mov.l	.LFUN_0c1f49a0_138,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f49a0_8c
    mov.w	.LFUN_0c1f49a0_11c,r0
    bra	.LFUN_0c1f49a0_104
    nop
.LFUN_0c1f49a0_8c:
    mov.l	.LFUN_0c1f49a0_13c,r1
    mov	r8,r4
    mov	r10,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f49a0_a2
    mov.w	.LFUN_0c1f49a0_11e,r0
    bra	.LFUN_0c1f49a0_104
    nop
.LFUN_0c1f49a0_a2:
    mov.l	@(28,r11),r1
    mov.l	@(44,r1),r1
    add	#1,r1
    mov.l	@(40,r14),r2
    mul.l	r2,r1
    sts	macl,r1
    mov.l	r1,@r9
    mov	r9,r2
    add	#4,r2
    mov	r14,r1
    add	#40,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov	r9,r3
    add	#6,r3
    mov	r14,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@r3
    add	#3,r2
    mov	r14,r1
    add	#10,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r14,r1
    add	#8,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov.l	@(4,r14),r2
    mov.w	.LFUN_0c1f49a0_120,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f49a0_ec
    mov	#1,r1
    mov.b	r1,@r3
    bra	.LFUN_0c1f49a0_f4
    nop
.LFUN_0c1f49a0_ec:
    mov	r9,r2
    add	#6,r2
    mov	#0,r1
    mov.b	r1,@r2
.LFUN_0c1f49a0_f4:
    mov	r14,r5
    add	#32,r5
    mov.l	.LFUN_0c1f49a0_140,r1
    mov	r9,r4
    add	#10,r4
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_0c1f49a0_104:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f49a0_118:
    .short	0x0148
.LFUN_0c1f49a0_11a:
    .short	0xff01
.LFUN_0c1f49a0_11c:
    .short	0xff03
.LFUN_0c1f49a0_11e:
    .short	0xff05
.LFUN_0c1f49a0_120:
    .short	0x00cc
    nop
.LFUN_0c1f49a0_124:
    .long	_DAT_0c303044
.LFUN_0c1f49a0_128:
    .long	FUN_8c2076c0
.LFUN_0c1f49a0_12c:
    .long	FUN_0c1f4940
.LFUN_0c1f49a0_130:
    .long	FUN_0c1fe320
.LFUN_0c1f49a0_134:
    .long	_DAT_0c30304c
.LFUN_0c1f49a0_138:
    .long	_buIsFormat
.LFUN_0c1f49a0_13c:
    .long	FUN_0c1f7e80
.LFUN_0c1f49a0_140:
    .long	FUN_8c202d00
    .balign 32
    .size FUN_0c1f49a0,.-FUN_0c1f49a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f4b00,"ax",@progbits
    .align 5
    .global FUN_0c1f4b00
    .type FUN_0c1f4b00,@function
FUN_0c1f4b00:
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
    mov	r4,r12
    mov	r5,r9
    mov.l	r6,@(8,r14)
    mov	r7,r10
    mov.w	.LFUN_0c1f4b00_104,r3
    mul.l	r3,r12
    sts	macl,r1
    mov.l	.LFUN_0c1f4b00_10c,r2
    mov	r1,r11
    add	r2,r11
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f4b00_ee
    mov.l	@(44,r14),r0
    tst	r0,r0
    bt	.LFUN_0c1f4b00_58
    mov.w	.LFUN_0c1f4b00_104,r1
    mul.l	r1,r12
    sts	macl,r2
    mov.l	.LFUN_0c1f4b00_10c,r1
    add	r1,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f4b00_110,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    bra	.LFUN_0c1f4b00_7e
    nop
.LFUN_0c1f4b00_58:
    mov.w	.LFUN_0c1f4b00_104,r1
    mul.l	r1,r12
    sts	macl,r3
    mov.l	.LFUN_0c1f4b00_10c,r1
    add	r1,r3
    mov	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(4,r3),r2
    mov	#80,r1
    mul.l	r1,r2
    sts	macl,r0
    mov.l	.LFUN_0c1f4b00_110,r1
    mov.l	@(r0,r1),r4
    mov	#10,r5
    mov.l	.LFUN_0c1f4b00_114,r1
    jsr	@r1
    nop
    sts	fpul,r1
    mov.l	r1,@(52,r3)
.LFUN_0c1f4b00_7e:
    mov.l	.LFUN_0c1f4b00_118,r1
    mov	r12,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f4b00_ee
    mov.w	.LFUN_0c1f4b00_104,r1
    mul.l	r1,r12
    sts	macl,r0
    mov.l	.LFUN_0c1f4b00_11c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f4b00_ee
    mov	r12,r2
    shll8	r2
    add	r2,r2
    mov.l	.LFUN_0c1f4b00_120,r1
    mov	r2,r13
    add	r1,r13
    mov.w	.LFUN_0c1f4b00_106,r6
    mov.l	.LFUN_0c1f4b00_124,r1
    mov.l	@(32,r11),r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	@(28,r11),r1
    mov.l	@(8,r1),r5
    mov.l	@(32,r11),r6
    mov.l	.LFUN_0c1f4b00_128,r1
    mov	r12,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f4b00_e0
    mov.w	.LFUN_0c1f4b00_108,r1
    cmp/eq	r1,r0
    bf	.LFUN_0c1f4b00_ee
    mov	#-127,r0
    bra	.LFUN_0c1f4b00_414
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
.LFUN_0c1f4b00_e0:
    mov.l	@(28,r11),r5
    mov.l	.LFUN_0c1f4b00_12c,r1
    mov	r12,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f4b00_f2
.LFUN_0c1f4b00_ee:
    bra	.LFUN_0c1f4b00_2e0
    nop
.LFUN_0c1f4b00_f2:
    mov.l	.LFUN_0c1f4b00_130,r1
    mov	r11,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f4b00_140
    mov	#-125,r0
    bra	.LFUN_0c1f4b00_414
    nop
.LFUN_0c1f4b00_104:
    .short	0x0148
.LFUN_0c1f4b00_106:
    .short	0x0200
.LFUN_0c1f4b00_108:
    .short	0xff40
    nop
.LFUN_0c1f4b00_10c:
    .long	_DAT_0c303044
.LFUN_0c1f4b00_110:
    .long	_DAT_0c25a744
.LFUN_0c1f4b00_114:
    .long	___sdivsi3_i4
.LFUN_0c1f4b00_118:
    .long	FUN_0c1fe320
.LFUN_0c1f4b00_11c:
    .long	_DAT_0c30304c
.LFUN_0c1f4b00_120:
    .long	_DAT_0c2a76c4
.LFUN_0c1f4b00_124:
    .long	_memset
.LFUN_0c1f4b00_128:
    .long	FUN_0c1fd980
.LFUN_0c1f4b00_12c:
    .long	FUN_0c1fd780
.LFUN_0c1f4b00_130:
    .long	FUN_8c202dc0
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f4b00_140:
    mov.l	@(28,r11),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(48,r2)
    mov.w	.LFUN_0c1f4b00_30e,r6
    mov.l	.LFUN_0c1f4b00_314,r8
    mov.l	@(32,r11),r4
    mov	#0,r5
    jsr	@r8
    nop
    mov.l	@(32,r11),r4
    add	#16,r4
    mov	#32,r5
    mov	#32,r6
    jsr	@r8
    nop
    mov	r9,r5
    mov	#0,r8
    mov	#31,r3
.LFUN_0c1f4b00_164:
    mov.l	@(32,r11),r1
    add	r8,r1
    add	#16,r1
    mov.b	@r5+,r2
    mov.b	r2,@r1
    add	#1,r8
    cmp/gt	r3,r8
    bf	.LFUN_0c1f4b00_164
.LFUN_0c1f4b00_174:
    .short	0xd168
    mov	r14,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov	#0,r8
    mov	#7,r3
.LFUN_0c1f4b00_182:
    mov.l	@(32,r11),r1
    add	r8,r1
    add	#48,r1
    mov	r14,r0
    mov.b	@(r0,r8),r2
    mov.b	r2,@r1
    add	#1,r8
    cmp/gt	r3,r8
    bf	.LFUN_0c1f4b00_182
    mov.l	@(28,r11),r1
    mov.l	@(12,r1),r10
    mov.l	@(20,r1),r9
    mov.l	.LFUN_0c1f4b00_31c,r8
    mov.l	@r8,r2
    add	#4,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#66,r5
    jsr	@r1
    nop
    mov.l	@(32,r11),r1
    add	#78,r1
    mov	#8,r0
    mov.b	@(r0,r14),r2
    mov.b	r2,@r1
    mov.l	@(32,r11),r1
    add	#79,r1
    mov	#0,r2
    mov.b	r2,@r1
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#64,r5
    jsr	@r1
    nop
    mov.l	@r8,r1
    extu.w	r9,r9
    mov.l	@(16,r1),r1
    mov.l	@(32,r11),r4
    mov	#74,r5
    mov	r9,r6
    jsr	@r1
    nop
    mov.l	@r8,r1
    extu.w	r10,r10
    mov.l	@(16,r1),r1
    mov.l	@(32,r11),r4
    mov	#70,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#24,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#76,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#16,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#72,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#28,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#80,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#32,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#82,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#52,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#84,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#56,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#86,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#68,r5
    jsr	@r1
    nop
    mov.w	.LFUN_0c1f4b00_30e,r6
    mov.l	.LFUN_0c1f4b00_314,r1
    mov	r13,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f4b00_354
    mov.l	.LFUN_0c1f4b00_320,r10
    mov.l	.LFUN_0c1f4b00_324,r9
.LFUN_0c1f4b00_296:
    mov.l	@(44,r14),r3
    tst	r3,r3
    bt	.LFUN_0c1f4b00_2c0
    mov	r12,r4
    mov	r8,r5
    mov	r13,r6
    jsr	@r10
    nop
    bra	.LFUN_0c1f4b00_2c2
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
.LFUN_0c1f4b00_2c0:
    mov	#0,r0
.LFUN_0c1f4b00_2c2:
    mov.w	.LFUN_0c1f4b00_310,r1
    cmp/eq	r1,r0
    bt	.LFUN_0c1f4b00_2e0
    add	#63,r1
    cmp/eq	r1,r0
    bt	.LFUN_0c1f4b00_300
    bra	.LFUN_0c1f4b00_340
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f4b00_2e0:
    mov.w	.LFUN_0c1f4b00_310,r0
    bra	.LFUN_0c1f4b00_414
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
.LFUN_0c1f4b00_300:
    mov	r12,r4
    mov	r8,r5
    mov.l	.LFUN_0c1f4b00_328,r6
    jsr	@r9
    nop
    bra	.LFUN_0c1f4b00_34a
    nop
.LFUN_0c1f4b00_30e:
    .short	0x0200
.LFUN_0c1f4b00_310:
    .short	0xff01
    nop
.LFUN_0c1f4b00_314:
    .long	_memset
.LFUN_0c1f4b00_318:
    .long	FUN_0c1f8940
.LFUN_0c1f4b00_31c:
    .long	_DAT_0c303a84
.LFUN_0c1f4b00_320:
    .long	FUN_0c1fd980
.LFUN_0c1f4b00_324:
    .long	FUN_0c1f8560
.LFUN_0c1f4b00_328:
    .long	0x0000ffff
.LFUN_0c1f4b00_32c:
    .long	0x00090009
.LFUN_0c1f4b00_330:
    .long	0x00090009
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f4b00_340:
    mov	r12,r4
    mov	r8,r5
    mov.l	.LFUN_0c1f4b00_42c,r6
    jsr	@r9
    nop
.LFUN_0c1f4b00_34a:
    add	#1,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f4b00_296
.LFUN_0c1f4b00_354:
    mov.l	@(28,r11),r1
    mov.l	@(24,r1),r6
    shll8	r6
    add	r6,r6
    mov.l	.LFUN_0c1f4b00_430,r1
    mov.l	@(40,r11),r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f4b00_434,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov.l	@(28,r11),r1
    mov.l	@(8,r1),r5
    mov.l	.LFUN_0c1f4b00_438,r6
    mov.l	.LFUN_0c1f4b00_43c,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov	r1,r2
    mov.l	@(16,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f4b00_3a2
    mov.l	.LFUN_0c1f4b00_43c,r9
.LFUN_0c1f4b00_38a:
    mov.l	@(12,r2),r1
    mov	r8,r5
    add	r1,r5
    mov	r12,r4
    mov.l	.LFUN_0c1f4b00_438,r6
    jsr	@r9
    nop
    add	#1,r8
    mov.l	@(28,r11),r2
.LFUN_0c1f4b00_39c:
    mov.l	@(16,r2),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f4b00_38a
.LFUN_0c1f4b00_3a2:
    mov.l	@(28,r11),r1
    mov.l	@(8,r1),r5
    mov.l	.LFUN_0c1f4b00_438,r6
    mov.l	.LFUN_0c1f4b00_43c,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov	r1,r2
    mov.l	@(16,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f4b00_3d6
    mov.l	.LFUN_0c1f4b00_43c,r9
.LFUN_0c1f4b00_3be:
    mov.l	@(12,r2),r1
    mov	r8,r5
    add	r1,r5
    mov	r12,r4
    mov.l	.LFUN_0c1f4b00_438,r6
    jsr	@r9
    nop
    add	#1,r8
    mov.l	@(28,r11),r2
    mov.l	@(16,r2),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f4b00_3be
.LFUN_0c1f4b00_3d6:
    mov.l	.LFUN_0c1f4b00_440,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f4b00_430,r8
    mov.l	@(32,r11),r4
    mov	#85,r5
    mov	#16,r6
    jsr	@r8
    nop
    mov.l	.LFUN_0c1f4b00_444,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov	#16,r6
    mov.l	@(32,r11),r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	r11,r1
    add	#11,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#-2,r1
    mov.b	r2,@r1
    mov.l	.LFUN_0c1f4b00_448,r1
    mov	r12,r4
    jsr	@r1
    nop
.LFUN_0c1f4b00_414:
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
.LFUN_0c1f4b00_42c:
    .long	0x0000fffc
.LFUN_0c1f4b00_430:
    .long	_memset
.LFUN_0c1f4b00_434:
    .long	FUN_0c1f7a00
.LFUN_0c1f4b00_438:
    .long	0x0000fffa
.LFUN_0c1f4b00_43c:
    .long	FUN_0c1f8560
.LFUN_0c1f4b00_440:
    .long	FUN_0c1f82a0
.LFUN_0c1f4b00_444:
    .long	FUN_0c1f8040
.LFUN_0c1f4b00_448:
    .long	FUN_0c1f85e0
    .balign 32
    .size FUN_0c1f4b00,.-FUN_0c1f4b00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f4f60,"ax",@progbits
    .align 5
    .global FUN_0c1f4f60
    .type FUN_0c1f4f60,@function
FUN_0c1f4f60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    extu.w	r5,r10
    mov.w	.LFUN_0c1f4f60_68,r1
    mul.l	r1,r8
    sts	macl,r2
    mov.l	.LFUN_0c1f4f60_6c,r1
    mov	r2,r9
    add	r1,r9
    mov.l	@(28,r9),r1
    mov.l	@(8,r1),r3
    mov.l	@(16,r1),r2
    mov	r3,r6
    sub	r2,r6
    mov.l	@(24,r1),r1
    sub	r1,r6
    mov	r3,r7
    sub	r2,r7
    add	#-1,r7
    mov.l	.LFUN_0c1f4f60_70,r1
    mov	r10,r5
    jsr	@r1
    nop
    cmp/pl	r0
    bt	.LFUN_0c1f4f60_58
    mov.l	@(28,r9),r1
    mov.l	@(28,r1),r6
    mov.l	@(32,r1),r1
    mov	r6,r7
    add	r1,r7
    add	#-1,r7
    mov.l	.LFUN_0c1f4f60_70,r1
    mov	r8,r4
    mov	r10,r5
    jsr	@r1
    nop
    cmp/pl	r0
    bt	.LFUN_0c1f4f60_58
    mov	#-1,r0
.LFUN_0c1f4f60_58:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f4f60_68:
    .short	0x0148
    nop
.LFUN_0c1f4f60_6c:
    .long	_DAT_0c303044
.LFUN_0c1f4f60_70:
    .long	FUN_0c1f4fe0
    .balign 32
    .size FUN_0c1f4f60,.-FUN_0c1f4f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f4fe0,"ax",@progbits
    .align 5
    .global FUN_0c1f4fe0
    .type FUN_0c1f4fe0,@function
FUN_0c1f4fe0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r9
    extu.w	r5,r11
    mov.w	.LFUN_0c1f4fe0_5c,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f4fe0_60,r1
    mov	r2,r10
    add	r1,r10
    mov	r7,r8
    cmp/ge	r9,r8
    bf	.LFUN_0c1f4fe0_46
    mov.l	.LFUN_0c1f4fe0_64,r12
.LFUN_0c1f4fe0_28:
    mov.l	@r12,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r10),r4
    jsr	@r1
    nop
    cmp/eq	r11,r0
    bf	.LFUN_0c1f4fe0_40
    mov	r8,r0
    bra	.LFUN_0c1f4fe0_48
    nop
.LFUN_0c1f4fe0_40:
    add	#-1,r8
    cmp/ge	r9,r8
    bt	.LFUN_0c1f4fe0_28
.LFUN_0c1f4fe0_46:
    mov	#-1,r0
.LFUN_0c1f4fe0_48:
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
.LFUN_0c1f4fe0_5c:
    .short	0x0148
    nop
.LFUN_0c1f4fe0_60:
    .long	_DAT_0c303044
.LFUN_0c1f4fe0_64:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_0c1f4fe0,.-FUN_0c1f4fe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5060,"ax",@progbits
    .align 5
    .global FUN_0c1f5060
    .type FUN_0c1f5060,@function
FUN_0c1f5060:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    extu.w	r5,r10
    mov.w	.LFUN_0c1f5060_58,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f5060_5c,r1
    mov	r2,r9
    add	r1,r9
    mov	#0,r8
    mov.l	.LFUN_0c1f5060_60,r12
    mov	#127,r11
.LFUN_0c1f5060_24:
    mov.l	@r12,r1
    mov	r8,r5
    add	r8,r5
    mov.l	@(12,r1),r1
    mov.l	@(36,r9),r4
    jsr	@r1
    nop
    cmp/eq	r10,r0
    bf	.LFUN_0c1f5060_3c
    mov	r8,r0
    bra	.LFUN_0c1f5060_44
    nop
.LFUN_0c1f5060_3c:
    add	#1,r8
    cmp/gt	r11,r8
    bf	.LFUN_0c1f5060_24
    mov	#-1,r0
.LFUN_0c1f5060_44:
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
.LFUN_0c1f5060_58:
    .short	0x0148
    nop
.LFUN_0c1f5060_5c:
    .long	_DAT_0c303044
.LFUN_0c1f5060_60:
    .long	_DAT_0c303a84
    .balign 32
    .size FUN_0c1f5060,.-FUN_0c1f5060
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f50e0,"ax",@progbits
    .align 5
    .global FUN_0c1f50e0
    .type FUN_0c1f50e0,@function
FUN_0c1f50e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r9
    mov.w	.LFUN_0c1f50e0_136,r3
    mul.l	r3,r10
    sts	macl,r1
    mov.l	.LFUN_0c1f50e0_13c,r2
    mov	r1,r11
    add	r2,r11
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f50e0_3e
    mov.l	.LFUN_0c1f50e0_140,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f50e0_60
    mov.l	.LFUN_0c1f50e0_144,r1
    mov	r10,r4
    jsr	@r1
    nop
.LFUN_0c1f50e0_3e:
    mov.w	.LFUN_0c1f50e0_138,r0
    bra	.LFUN_0c1f50e0_122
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
.LFUN_0c1f50e0_60:
    mov.l	.LFUN_0c1f50e0_148,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f50e0_3e
    mov.w	.LFUN_0c1f50e0_136,r1
    mul.l	r1,r10
    sts	macl,r0
    mov.l	.LFUN_0c1f50e0_14c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f50e0_3e
    mov.l	.LFUN_0c1f50e0_150,r1
    mov	r10,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f50e0_8c
    mov.w	.LFUN_0c1f50e0_13a,r0
    bra	.LFUN_0c1f50e0_122
    nop
.LFUN_0c1f50e0_8c:
    mov	#0,r0
    mov	#31,r2
.LFUN_0c1f50e0_90:
    mov.l	@(32,r11),r1
    add	r0,r1
    add	#16,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r9)
    add	#1,r0
    cmp/gt	r2,r0
    bf	.LFUN_0c1f50e0_90
    mov	#0,r0
    mov	#7,r3
    mov.l	@(32,r11),r2
.LFUN_0c1f50e0_a6:
    mov	r0,r1
    add	r2,r1
    add	#48,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r14)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_0c1f50e0_a6
    mov.l	.LFUN_0c1f50e0_154,r1
    mov	r9,r4
    add	#48,r4
    mov	r14,r5
    jsr	@r1
    nop
    mov	r9,r2
    add	#32,r2
    mov.l	@(28,r11),r1
    mov.w	@r1,r1
    add	#1,r1
    mov.w	r1,@r2
    add	#2,r2
    mov.l	@(28,r11),r1
    add	#48,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov.l	.LFUN_0c1f50e0_158,r8
    mov	r10,r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	r9,r1
    add	#38,r1
    mov.w	r0,@r1
    add	#-2,r1
    mov.w	r0,@r1
    mov	r9,r2
    add	#40,r2
    mov.l	@(28,r11),r1
    add	#56,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov	r10,r4
    mov	#1,r5
    jsr	@r8
    nop
    mov	r9,r1
    add	#42,r1
    mov.w	r0,@r1
    mov	r9,r2
    add	#44,r2
    mov.l	@(28,r11),r1
    add	#44,r1
    mov.w	@r1,r1
    add	#1,r1
    mov.w	r1,@r2
    add	#2,r2
    mov.l	@(32,r11),r1
    add	#78,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.w	r1,@r2
    mov	#0,r0
.LFUN_0c1f50e0_122:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f50e0_136:
    .short	0x0148
.LFUN_0c1f50e0_138:
    .short	0xff01
.LFUN_0c1f50e0_13a:
    .short	0xff03
.LFUN_0c1f50e0_13c:
    .long	_DAT_0c303044
.LFUN_0c1f50e0_140:
    .long	FUN_8c2076c0
.LFUN_0c1f50e0_144:
    .long	FUN_0c1f4940
.LFUN_0c1f50e0_148:
    .long	FUN_0c1fe320
.LFUN_0c1f50e0_14c:
    .long	_DAT_0c30304c
.LFUN_0c1f50e0_150:
    .long	_buIsFormat
.LFUN_0c1f50e0_154:
    .long	FUN_8c202d00
.LFUN_0c1f50e0_158:
    .long	FUN_0c1f5240
    .balign 32
    .size FUN_0c1f50e0,.-FUN_0c1f50e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5240,"ax",@progbits
    .align 5
    .global FUN_0c1f5240
    .type FUN_0c1f5240,@function
FUN_0c1f5240:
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
    mov	r5,r8
    mov.w	.LFUN_0c1f5240_fe,r3
    mul.l	r3,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f5240_104,r2
    mov	r1,r11
    add	r2,r11
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f5240_40
    mov.l	.LFUN_0c1f5240_108,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5240_60
    mov.l	.LFUN_0c1f5240_10c,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_0c1f5240_40:
    mov.w	.LFUN_0c1f5240_100,r0
    bra	.LFUN_0c1f5240_e8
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
.LFUN_0c1f5240_60:
    mov.l	.LFUN_0c1f5240_110,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f5240_40
    mov.w	.LFUN_0c1f5240_fe,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f5240_114,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5240_40
    mov.l	.LFUN_0c1f5240_118,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f5240_8c
    mov.w	.LFUN_0c1f5240_102,r0
    bra	.LFUN_0c1f5240_e8
    nop
.LFUN_0c1f5240_8c:
    mov	#0,r10
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LFUN_0c1f5240_c0
    mov	#0,r8
    mov.l	.LFUN_0c1f5240_11c,r12
    mov.l	.LFUN_0c1f5240_120,r10
    bra	.LFUN_0c1f5240_a2
    nop
    nop
.LFUN_0c1f5240_a0:
    add	#1,r8
.LFUN_0c1f5240_a2:
    mov.l	@(28,r11),r1
    mov.l	@(56,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f5240_b6
    mov	r9,r4
    mov	r8,r5
    jsr	@r12
    nop
    cmp/eq	r10,r0
    bt	.LFUN_0c1f5240_a0
.LFUN_0c1f5240_b6:
    mov	r8,r10
    bra	.LFUN_0c1f5240_e6
    nop
    nop
    nop
.LFUN_0c1f5240_c0:
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bt	.LFUN_0c1f5240_e6
    mov.l	.LFUN_0c1f5240_11c,r13
    mov.l	.LFUN_0c1f5240_120,r12
.LFUN_0c1f5240_ce:
    mov	r9,r4
    mov	r8,r5
    jsr	@r13
    nop
    cmp/eq	r12,r0
    bf	.LFUN_0c1f5240_dc
    add	#1,r10
.LFUN_0c1f5240_dc:
    add	#1,r8
    mov.l	@(28,r11),r1
    mov.l	@(48,r1),r1
    cmp/ge	r1,r8
    bf	.LFUN_0c1f5240_ce
.LFUN_0c1f5240_e6:
    mov	r10,r0
.LFUN_0c1f5240_e8:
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
.LFUN_0c1f5240_fe:
    .short	0x0148
.LFUN_0c1f5240_100:
    .short	0xff01
.LFUN_0c1f5240_102:
    .short	0xff03
.LFUN_0c1f5240_104:
    .long	_DAT_0c303044
.LFUN_0c1f5240_108:
    .long	FUN_8c2076c0
.LFUN_0c1f5240_10c:
    .long	FUN_0c1f4940
.LFUN_0c1f5240_110:
    .long	FUN_0c1fe320
.LFUN_0c1f5240_114:
    .long	_DAT_0c30304c
.LFUN_0c1f5240_118:
    .long	_buIsFormat
.LFUN_0c1f5240_11c:
    .long	FUN_0c1f85a0
.LFUN_0c1f5240_120:
    .long	0x0000fffc
    .balign 32
    .size FUN_0c1f5240,.-FUN_0c1f5240
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5380,"ax",@progbits
    .align 5
    .global FUN_0c1f5380
    .type FUN_0c1f5380,@function
FUN_0c1f5380:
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
    mov	r4,r9
    mov.w	.LFUN_0c1f5380_e8,r3
    mul.l	r3,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f5380_f0,r2
    add	r2,r1
    mov.l	r1,@r14
    sts	macl,r1
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f5380_42
    mov.l	.LFUN_0c1f5380_f4,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5380_60
    mov.l	.LFUN_0c1f5380_f8,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_0c1f5380_42:
    mov.w	.LFUN_0c1f5380_ea,r0
    bra	.LFUN_0c1f5380_d0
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
.LFUN_0c1f5380_60:
    mov.l	.LFUN_0c1f5380_fc,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f5380_42
    mov.w	.LFUN_0c1f5380_e8,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f5380_100,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5380_42
    mov.l	.LFUN_0c1f5380_104,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f5380_8c
    mov.w	.LFUN_0c1f5380_ec,r0
    bra	.LFUN_0c1f5380_d0
    nop
.LFUN_0c1f5380_8c:
    mov	#0,r10
    mov	#0,r8
    mov	#-31,r13
    mov.l	.LFUN_0c1f5380_108,r12
    mov.l	.LFUN_0c1f5380_10c,r11
    bra	.LFUN_0c1f5380_b0
    nop
    nop
    nop
    nop
.LFUN_0c1f5380_a0:
    mov	r9,r4
    mov	r8,r5
    jsr	@r12
    nop
    cmp/eq	r11,r0
    bf	.LFUN_0c1f5380_ae
    add	#1,r10
.LFUN_0c1f5380_ae:
    add	#1,r8
.LFUN_0c1f5380_b0:
    mov.l	@r14,r1
    mov.l	@(28,r1),r2
    mov.l	@(44,r2),r1
    add	#1,r1
    mov.l	@(16,r2),r2
    mul.l	r2,r1
    sts	macl,r2
    mov	r2,r1
    shll	r1
    subc	r1,r1
    shld	r13,r1
    add	r1,r2
    shar	r2
    cmp/ge	r2,r8
    bf	.LFUN_0c1f5380_a0
    mov	r10,r0
.LFUN_0c1f5380_d0:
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
.LFUN_0c1f5380_e8:
    .short	0x0148
.LFUN_0c1f5380_ea:
    .short	0xff01
.LFUN_0c1f5380_ec:
    .short	0xff03
    nop
.LFUN_0c1f5380_f0:
    .long	_DAT_0c303044
.LFUN_0c1f5380_f4:
    .long	FUN_8c2076c0
.LFUN_0c1f5380_f8:
    .long	FUN_0c1f4940
.LFUN_0c1f5380_fc:
    .long	FUN_0c1fe320
.LFUN_0c1f5380_100:
    .long	_DAT_0c30304c
.LFUN_0c1f5380_104:
    .long	_buIsFormat
.LFUN_0c1f5380_108:
    .long	FUN_0c1f85a0
.LFUN_0c1f5380_10c:
    .long	0x0000fffc
    .balign 32
    .size FUN_0c1f5380,.-FUN_0c1f5380
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f54a0,"ax",@progbits
    .align 5
    .global FUN_0c1f54a0
    .type FUN_0c1f54a0,@function
FUN_0c1f54a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov	r6,r11
    mov	#0,r1
    mov.l	r1,@r11
    mov.w	.LFUN_0c1f54a0_13e,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f54a0_14c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f54a0_3c
    mov.l	.LFUN_0c1f54a0_150,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f54a0_60
    mov.l	.LFUN_0c1f54a0_154,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_0c1f54a0_3c:
    mov.w	.LFUN_0c1f54a0_140,r0
    bra	.LFUN_0c1f54a0_12a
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
.LFUN_0c1f54a0_60:
    mov.l	.LFUN_0c1f54a0_158,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f54a0_3c
    mov.w	.LFUN_0c1f54a0_13e,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f54a0_15c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f54a0_3c
    mov.l	.LFUN_0c1f54a0_160,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f54a0_8c
    mov.w	.LFUN_0c1f54a0_142,r0
    bra	.LFUN_0c1f54a0_12a
    nop
.LFUN_0c1f54a0_8c:
    mov.l	.LFUN_0c1f54a0_164,r1
    mov	r9,r4
    mov	r10,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f54a0_bc
    mov.l	.LFUN_0c1f54a0_168,r1
    mov	r9,r4
    mov	r10,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f54a0_ae
    mov.w	.LFUN_0c1f54a0_144,r0
    bra	.LFUN_0c1f54a0_12a
    nop
.LFUN_0c1f54a0_ae:
    mov.l	.LFUN_0c1f54a0_16c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_0c1f54a0_c2
.LFUN_0c1f54a0_bc:
    mov.w	.LFUN_0c1f54a0_146,r0
    bra	.LFUN_0c1f54a0_12a
    nop
.LFUN_0c1f54a0_c2:
    mov.l	.LFUN_0c1f54a0_170,r1
    mov	r9,r4
    mov	r10,r5
    mov	r14,r6
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f54a0_174,r1
    mov.l	r0,@r1
    cmp/pz	r0
    bf	.LFUN_0c1f54a0_120
    mov	#0,r1
    mov.l	r1,@(4,r8)
    mov.l	@(40,r14),r1
    mov.l	r1,@(52,r8)
    mov.l	@(12,r14),r2
    mov.l	r2,@(56,r8)
    mov	r8,r1
    add	#64,r1
    mov.l	r2,@(0,r1)
    mov.l	r9,@(40,r8)
    mov	r8,r2
    add	#2,r2
    mov	r14,r1
    add	#8,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    add	#-1,r2
    mov	r14,r1
    add	#10,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	r8,@r11
    mov	#0,r0
    bra	.LFUN_0c1f54a0_12a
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
.LFUN_0c1f54a0_120:
    mov.l	.LFUN_0c1f54a0_178,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov.w	.LFUN_0c1f54a0_148,r0
.LFUN_0c1f54a0_12a:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f54a0_13e:
    .short	0x0148
.LFUN_0c1f54a0_140:
    .short	0xff01
.LFUN_0c1f54a0_142:
    .short	0xff03
.LFUN_0c1f54a0_144:
    .short	0xff41
.LFUN_0c1f54a0_146:
    .short	0xff07
.LFUN_0c1f54a0_148:
    .short	0xff05
    nop
.LFUN_0c1f54a0_14c:
    .long	_DAT_0c303046
.LFUN_0c1f54a0_150:
    .long	FUN_8c2076c0
.LFUN_0c1f54a0_154:
    .long	FUN_0c1f4940
.LFUN_0c1f54a0_158:
    .long	FUN_0c1fe320
.LFUN_0c1f54a0_15c:
    .long	_DAT_0c30304c
.LFUN_0c1f54a0_160:
    .long	_buIsFormat
.LFUN_0c1f54a0_164:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f54a0_168:
    .long	FUN_0c1f8800
.LFUN_0c1f54a0_16c:
    .long	FUN_0c1f8760
.LFUN_0c1f54a0_170:
    .long	FUN_0c1f7e80
.LFUN_0c1f54a0_174:
    .long	_DAT_0c2a76bc
.LFUN_0c1f54a0_178:
    .long	FUN_8c202aa0
    .balign 32
    .size FUN_0c1f54a0,.-FUN_0c1f54a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5620,"ax",@progbits
    .align 5
    .global FUN_0c1f5620
    .type FUN_0c1f5620,@function
FUN_0c1f5620:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r11
    mov	r6,r13
    mov	r7,r12
    mov.w	.LFUN_0c1f5620_178,r3
    mul.l	r3,r9
    sts	macl,r1
    mov.l	.LFUN_0c1f5620_188,r2
    mov	r1,r8
    add	r2,r8
    mov	#0,r1
    mov.l	r1,@r12
    sts	macl,r1
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f5620_4c
    mov.l	.LFUN_0c1f5620_18c,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5620_60
    mov.l	.LFUN_0c1f5620_190,r1
    mov	r9,r4
    jsr	@r1
    nop
.LFUN_0c1f5620_4c:
    mov.w	.LFUN_0c1f5620_17a,r0
    bra	.LFUN_0c1f5620_160
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f5620_60:
    mov.l	.LFUN_0c1f5620_194,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f5620_4c
    mov.w	.LFUN_0c1f5620_178,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LFUN_0c1f5620_198,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5620_4c
    mov.l	.LFUN_0c1f5620_19c,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f5620_8c
    mov.w	.LFUN_0c1f5620_17c,r0
    bra	.LFUN_0c1f5620_160
    nop
.LFUN_0c1f5620_8c:
    mov.l	@(28,r8),r1
    mov.l	@(56,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5620_ea
    mov.l	.LFUN_0c1f5620_1a0,r1
    mov	r9,r4
    mov	r11,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5620_ea
    mov.l	.LFUN_0c1f5620_1a4,r1
    mov	r9,r4
    mov	r11,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5620_b8
    mov.w	.LFUN_0c1f5620_17e,r0
    bra	.LFUN_0c1f5620_160
    nop
.LFUN_0c1f5620_b8:
    mov.l	.LFUN_0c1f5620_1a8,r1
    mov	r9,r4
    mov	r14,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5620_cc
    mov.w	.LFUN_0c1f5620_180,r0
    bra	.LFUN_0c1f5620_160
    nop
.LFUN_0c1f5620_cc:
    mov.l	.LFUN_0c1f5620_1ac,r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f5620_1b0,r1
    cmp/eq	r1,r0
    bf	.LFUN_0c1f5620_ea
    mov.l	.LFUN_0c1f5620_1b4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r10
    cmp/pz	r10
    bt	.LFUN_0c1f5620_f0
.LFUN_0c1f5620_ea:
    mov.w	.LFUN_0c1f5620_182,r0
    bra	.LFUN_0c1f5620_160
    nop
.LFUN_0c1f5620_f0:
    mov.l	.LFUN_0c1f5620_1b8,r1
    mov	r9,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f5620_1bc,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_0c1f5620_10e
    mov.w	.LFUN_0c1f5620_184,r0
    bra	.LFUN_0c1f5620_160
    nop
.LFUN_0c1f5620_10e:
    mov	#1,r3
    mov.l	r3,@(8,r8)
    mov	#2,r1
    mov.l	r1,@(4,r8)
    mov.l	r10,@(44,r8)
    mov.l	.LFUN_0c1f5620_1c0,r1
    mov.l	r1,@(56,r8)
    mov	#0,r2
    mov.l	r2,@(48,r8)
    mov.l	r9,@(40,r8)
    mov	r8,r1
    add	#2,r1
    mov.w	r3,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov	r8,r2
    add	#16,r2
    bra	.LFUN_0c1f5620_146
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f5620_140:
    mov.b	@r11+,r1
    mov.b	r1,@r2
    add	#1,r2
.LFUN_0c1f5620_146:
    mov.b	@r11,r1
    tst	r1,r1
    bf	.LFUN_0c1f5620_140
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_0c1f5620_1c4,r1
    mov	r8,r4
    add	#32,r4
    mov	r13,r5
    jsr	@r1
    nop
    mov.l	r8,@r12
    mov	#0,r0
.LFUN_0c1f5620_160:
    add	#44,r14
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
.LFUN_0c1f5620_178:
    .short	0x0148
.LFUN_0c1f5620_17a:
    .short	0xff01
.LFUN_0c1f5620_17c:
    .short	0xff03
.LFUN_0c1f5620_17e:
    .short	0xff06
.LFUN_0c1f5620_180:
    .short	0xff09
.LFUN_0c1f5620_182:
    .short	0xff08
.LFUN_0c1f5620_184:
    .short	0xff07
    nop
.LFUN_0c1f5620_188:
    .long	_DAT_0c303044
.LFUN_0c1f5620_18c:
    .long	FUN_8c2076c0
.LFUN_0c1f5620_190:
    .long	FUN_0c1f4940
.LFUN_0c1f5620_194:
    .long	FUN_0c1fe320
.LFUN_0c1f5620_198:
    .long	_DAT_0c30304c
.LFUN_0c1f5620_19c:
    .long	_buIsFormat
.LFUN_0c1f5620_1a0:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f5620_1a4:
    .long	FUN_0c1f7e80
.LFUN_0c1f5620_1a8:
    .long	FUN_0c1f7f40
.LFUN_0c1f5620_1ac:
    .long	FUN_0c1f85a0
.LFUN_0c1f5620_1b0:
    .long	0x0000fffc
.LFUN_0c1f5620_1b4:
    .long	FUN_0c1f7fc0
.LFUN_0c1f5620_1b8:
    .long	FUN_0c1f86e0
.LFUN_0c1f5620_1bc:
    .long	FUN_0c1f8760
.LFUN_0c1f5620_1c0:
    .long	0x0000ffff
.LFUN_0c1f5620_1c4:
    .long	FUN_0c1f8940
    .balign 32
    .size FUN_0c1f5620,.-FUN_0c1f5620
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5800,"ax",@progbits
    .align 5
    .global FUN_0c1f5800
    .type FUN_0c1f5800,@function
FUN_0c1f5800:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r11
    mov	r6,r13
    mov	r7,r12
    mov	#0,r1
    mov.l	r1,@r12
    mov.w	.LFUN_0c1f5800_158,r1
    mul.l	r1,r10
    sts	macl,r0
    mov.l	.LFUN_0c1f5800_164,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5800_42
    mov.l	.LFUN_0c1f5800_168,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5800_60
    mov.l	.LFUN_0c1f5800_16c,r1
    mov	r10,r4
    jsr	@r1
    nop
.LFUN_0c1f5800_42:
    mov.w	.LFUN_0c1f5800_15a,r0
    bra	.LFUN_0c1f5800_140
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
.LFUN_0c1f5800_60:
    mov.l	.LFUN_0c1f5800_170,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f5800_42
    mov.w	.LFUN_0c1f5800_158,r1
    mul.l	r1,r10
    sts	macl,r0
    mov.l	.LFUN_0c1f5800_174,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5800_42
    mov.l	.LFUN_0c1f5800_178,r1
    mov	r10,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f5800_8c
    mov.w	.LFUN_0c1f5800_15c,r0
    bra	.LFUN_0c1f5800_140
    nop
.LFUN_0c1f5800_8c:
    mov.l	.LFUN_0c1f5800_17c,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5800_c8
    mov.l	.LFUN_0c1f5800_180,r1
    mov	r10,r4
    mov	r11,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5800_ba
    mov.l	.LFUN_0c1f5800_184,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r0,r9
    cmp/pz	r9
    bf	.LFUN_0c1f5800_140
.LFUN_0c1f5800_ba:
    mov.l	.LFUN_0c1f5800_188,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r9
    cmp/pz	r9
    bt	.LFUN_0c1f5800_ce
.LFUN_0c1f5800_c8:
    mov.w	.LFUN_0c1f5800_15e,r0
    bra	.LFUN_0c1f5800_140
    nop
.LFUN_0c1f5800_ce:
    mov.l	.LFUN_0c1f5800_18c,r1
    mov	r10,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f5800_190,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bf	.LFUN_0c1f5800_ec
    mov.w	.LFUN_0c1f5800_160,r0
    bra	.LFUN_0c1f5800_140
    nop
.LFUN_0c1f5800_ec:
    mov	#0,r2
    mov.l	r2,@(8,r8)
    mov	#1,r1
    mov.l	r1,@(4,r8)
    mov.l	r9,@(44,r8)
    mov.l	.LFUN_0c1f5800_194,r1
    mov.l	r1,@(56,r8)
    mov.l	r2,@(48,r8)
    mov.l	r10,@(40,r8)
    mov	r8,r1
    add	#2,r1
    mov	#0,r3
    mov.w	r2,@r1
    add	#-1,r1
    mov.b	r3,@r1
    mov	r8,r2
    add	#16,r2
    bra	.LFUN_0c1f5800_126
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f5800_120:
    mov.b	@r11+,r1
    mov.b	r1,@r2
    add	#1,r2
.LFUN_0c1f5800_126:
    mov.b	@r11,r1
    tst	r1,r1
    bf	.LFUN_0c1f5800_120
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_0c1f5800_198,r1
    mov	r8,r4
    add	#32,r4
    mov	r13,r5
    jsr	@r1
    nop
    mov.l	r8,@r12
    mov	#0,r0
.LFUN_0c1f5800_140:
    add	#44,r14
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
.LFUN_0c1f5800_158:
    .short	0x0148
.LFUN_0c1f5800_15a:
    .short	0xff01
.LFUN_0c1f5800_15c:
    .short	0xff03
.LFUN_0c1f5800_15e:
    .short	0xff08
.LFUN_0c1f5800_160:
    .short	0xff07
    nop
.LFUN_0c1f5800_164:
    .long	_DAT_0c303046
.LFUN_0c1f5800_168:
    .long	FUN_8c2076c0
.LFUN_0c1f5800_16c:
    .long	FUN_0c1f4940
.LFUN_0c1f5800_170:
    .long	FUN_0c1fe320
.LFUN_0c1f5800_174:
    .long	_DAT_0c30304c
.LFUN_0c1f5800_178:
    .long	_buIsFormat
.LFUN_0c1f5800_17c:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f5800_180:
    .long	FUN_0c1f7e80
.LFUN_0c1f5800_184:
    .long	FUN_8c200a80
.LFUN_0c1f5800_188:
    .long	FUN_0c1f7fc0
.LFUN_0c1f5800_18c:
    .long	FUN_0c1f86e0
.LFUN_0c1f5800_190:
    .long	FUN_0c1f8760
.LFUN_0c1f5800_194:
    .long	0x0000ffff
.LFUN_0c1f5800_198:
    .long	FUN_0c1f8940
    .balign 32
    .size FUN_0c1f5800,.-FUN_0c1f5800
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f59a0,"ax",@progbits
    .align 5
    .global FUN_0c1f59a0
    .type FUN_0c1f59a0,@function
FUN_0c1f59a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    extu.w	r5,r9
    extu.b	r6,r10
    tst	r8,r8
    bf	.LFUN_0c1f59a0_1c
    mov.w	.LFUN_0c1f59a0_aa,r0
    bra	.LFUN_0c1f59a0_9a
    nop
.LFUN_0c1f59a0_1c:
    mov.l	@(40,r8),r1
    mov.w	.LFUN_0c1f59a0_ac,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.LFUN_0c1f59a0_b4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f59a0_40
    mov.l	.LFUN_0c1f59a0_b8,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f59a0_60
    mov.l	.LFUN_0c1f59a0_bc,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
.LFUN_0c1f59a0_40:
    mov.w	.LFUN_0c1f59a0_ae,r0
    bra	.LFUN_0c1f59a0_9a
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
.LFUN_0c1f59a0_60:
    mov.l	.LFUN_0c1f59a0_c0,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f59a0_40
    mov.l	@(40,r8),r1
    mov.w	.LFUN_0c1f59a0_ac,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.LFUN_0c1f59a0_c4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f59a0_40
    mov.l	.LFUN_0c1f59a0_c8,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f59a0_98
    mov	r8,r1
    add	#2,r1
    mov.w	r9,@r1
    add	#-1,r1
    mov.b	r10,@r1
    mov	#0,r0
    bra	.LFUN_0c1f59a0_9a
    nop
.LFUN_0c1f59a0_98:
    mov.w	.LFUN_0c1f59a0_b0,r0
.LFUN_0c1f59a0_9a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f59a0_aa:
    .short	0xff00
.LFUN_0c1f59a0_ac:
    .short	0x0148
.LFUN_0c1f59a0_ae:
    .short	0xff01
.LFUN_0c1f59a0_b0:
    .short	0xff03
    nop
.LFUN_0c1f59a0_b4:
    .long	_DAT_0c303046
.LFUN_0c1f59a0_b8:
    .long	FUN_8c2076c0
.LFUN_0c1f59a0_bc:
    .long	FUN_0c1f4940
.LFUN_0c1f59a0_c0:
    .long	FUN_0c1fe320
.LFUN_0c1f59a0_c4:
    .long	_DAT_0c30304c
.LFUN_0c1f59a0_c8:
    .long	_buIsFormat
    .balign 32
    .size FUN_0c1f59a0,.-FUN_0c1f59a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5a80,"ax",@progbits
    .align 5
    .global FUN_0c1f5a80
    .type FUN_0c1f5a80,@function
FUN_0c1f5a80:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r12
    tst	r10,r10
    bf	.LFUN_0c1f5a80_1e
    mov.w	.LFUN_0c1f5a80_186,r0
    bra	.LFUN_0c1f5a80_172
    nop
.LFUN_0c1f5a80_1e:
    mov	#0,r8
    mov.l	.LFUN_0c1f5a80_18c,r11
    mov.l	@(40,r10),r4
    mov.w	.LFUN_0c1f5a80_188,r9
    mul.l	r9,r4
    sts	macl,r1
    add	r11,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f5a80_60
    mov.l	.LFUN_0c1f5a80_190,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f5a80_60
    mov.l	@(40,r10),r4
    mul.l	r9,r4
    sts	macl,r1
    add	r11,r1
    add	#8,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f5a80_60
    mov.l	.LFUN_0c1f5a80_194,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5a80_80
    mov.l	.LFUN_0c1f5a80_198,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
.LFUN_0c1f5a80_60:
    bra	.LFUN_0c1f5a80_168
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
.LFUN_0c1f5a80_80:
    mov.l	.LFUN_0c1f5a80_19c,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5a80_168
    mov.l	@(40,r10),r11
    mov.l	@(4,r10),r1
    tst	r1,r1
    bt	.LFUN_0c1f5a80_166
    tst	r12,r12
    bt	.LFUN_0c1f5a80_b4
    mov.w	.LFUN_0c1f5a80_188,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_0c1f5a80_18c,r1
    add	r1,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f5a80_1a0,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
.LFUN_0c1f5a80_b4:
    mov.l	@(44,r10),r5
    mov.l	.LFUN_0c1f5a80_1a4,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	@(8,r10),r0
    cmp/eq	#1,r0
    mov	#51,r1
    bf	.LFUN_0c1f5a80_ca
    mov.w	.LFUN_0c1f5a80_18a,r1
.LFUN_0c1f5a80_ca:
    mov.b	r1,@r9
    mov	r9,r2
    add	#1,r2
    mov	r10,r1
    add	#1,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	.LFUN_0c1f5a80_1a8,r8
    mov.l	@r8,r2
    mov	r10,r1
    add	#56,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov	r9,r4
    mov	#2,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	r10,r1
    add	#48,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov	r9,r4
    mov	#24,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	r10,r1
    add	#2,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov	r9,r4
    mov	#26,r5
    jsr	@r1
    nop
    mov	#0,r0
    mov	#11,r7
    mov	r10,r3
    add	#16,r3
.LFUN_0c1f5a80_11e:
    mov	r0,r1
    add	r9,r1
    add	#4,r1
    mov.b	@(r0,r3),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r7,r0
    bf	.LFUN_0c1f5a80_11e
    mov	#0,r0
    mov	#7,r7
    mov	r10,r3
    add	#32,r3
.LFUN_0c1f5a80_136:
    mov	r0,r1
    add	r9,r1
    add	#16,r1
    mov.b	@(r0,r3),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r7,r0
    bf	.LFUN_0c1f5a80_136
    mov.l	@(44,r10),r5
    mov.l	.LFUN_0c1f5a80_1ac,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f5a80_1b0,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f5a80_168
    mov.l	.LFUN_0c1f5a80_1b4,r1
    mov	r11,r4
    jsr	@r1
    nop
.LFUN_0c1f5a80_166:
    mov	#0,r8
.LFUN_0c1f5a80_168:
    mov.l	.LFUN_0c1f5a80_1b8,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r8,r0
.LFUN_0c1f5a80_172:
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
.LFUN_0c1f5a80_186:
    .short	0xff00
.LFUN_0c1f5a80_188:
    .short	0x0148
.LFUN_0c1f5a80_18a:
    .short	0x00cc
.LFUN_0c1f5a80_18c:
    .long	_DAT_0c303044
.LFUN_0c1f5a80_190:
    .long	FUN_0c1fe320
.LFUN_0c1f5a80_194:
    .long	FUN_8c2076c0
.LFUN_0c1f5a80_198:
    .long	FUN_0c1f4940
.LFUN_0c1f5a80_19c:
    .long	_buIsFormat
.LFUN_0c1f5a80_1a0:
    .long	_DAT_0c25a748
.LFUN_0c1f5a80_1a4:
    .long	FUN_0c1f86e0
.LFUN_0c1f5a80_1a8:
    .long	_DAT_0c303a84
.LFUN_0c1f5a80_1ac:
    .long	FUN_0c1f8720
.LFUN_0c1f5a80_1b0:
    .long	FUN_0c1f7b80
.LFUN_0c1f5a80_1b4:
    .long	FUN_0c1f82a0
.LFUN_0c1f5a80_1b8:
    .long	FUN_8c202aa0
    .balign 32
    .size FUN_0c1f5a80,.-FUN_0c1f5a80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5c40,"ax",@progbits
    .align 5
    .global FUN_0c1f5c40
    .type FUN_0c1f5c40,@function
FUN_0c1f5c40:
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
    mov	r6,r11
    tst	r10,r10
    bf	.LFUN_0c1f5c40_20
    mov.w	.LFUN_0c1f5c40_ee,r0
    bra	.LFUN_0c1f5c40_d8
    nop
.LFUN_0c1f5c40_20:
    mov.l	@(40,r10),r1
    mov.w	.LFUN_0c1f5c40_f0,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.LFUN_0c1f5c40_f8,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bf	.LFUN_0c1f5c40_36
    mov.w	.LFUN_0c1f5c40_f2,r0
    bra	.LFUN_0c1f5c40_d8
    nop
.LFUN_0c1f5c40_36:
    mov.l	@(4,r10),r0
    cmp/eq	#1,r0
    bt	.LFUN_0c1f5c40_60
    cmp/eq	#2,r0
    bt	.LFUN_0c1f5c40_80
    bra	.LFUN_0c1f5c40_a0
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
.LFUN_0c1f5c40_60:
    mov.l	.LFUN_0c1f5c40_fc,r12
    bra	.LFUN_0c1f5c40_a6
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
.LFUN_0c1f5c40_80:
    mov.l	.LFUN_0c1f5c40_100,r12
    bra	.LFUN_0c1f5c40_a6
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
.LFUN_0c1f5c40_a0:
    mov.w	.LFUN_0c1f5c40_f4,r0
    bra	.LFUN_0c1f5c40_d8
    nop
.LFUN_0c1f5c40_a6:
    mov	r5,r9
    mov.l	@(40,r10),r2
    mov.w	.LFUN_0c1f5c40_f0,r1
    mul.l	r1,r2
    sts	macl,r1
    mov.l	.LFUN_0c1f5c40_104,r2
    add	r2,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	r11,@(52,r1)
    mov	#0,r8
    cmp/ge	r11,r8
    bt	.LFUN_0c1f5c40_d6
    mov.w	.LFUN_0c1f5c40_f6,r13
.LFUN_0c1f5c40_c2:
    mov	r10,r4
    mov	r9,r5
    jsr	@r12
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5c40_d8
    add	r13,r9
    add	#1,r8
    cmp/ge	r11,r8
    bf	.LFUN_0c1f5c40_c2
.LFUN_0c1f5c40_d6:
    mov	#0,r0
.LFUN_0c1f5c40_d8:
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
.LFUN_0c1f5c40_ee:
    .short	0xff00
.LFUN_0c1f5c40_f0:
    .short	0x0148
.LFUN_0c1f5c40_f2:
    .short	0xff01
.LFUN_0c1f5c40_f4:
    .short	0xff0b
.LFUN_0c1f5c40_f6:
    .short	0x0200
.LFUN_0c1f5c40_f8:
    .long	_DAT_0c303046
.LFUN_0c1f5c40_fc:
    .long	FUN_0c1f5d60
.LFUN_0c1f5c40_100:
    .long	FUN_0c1f5ec0
.LFUN_0c1f5c40_104:
    .long	_DAT_0c303044
    .balign 32
    .size FUN_0c1f5c40,.-FUN_0c1f5c40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5d60,"ax",@progbits
    .align 5
    .global FUN_0c1f5d60
    .type FUN_0c1f5d60,@function
FUN_0c1f5d60:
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
    mov	r5,r11
    mov.l	.LFUN_0c1f5d60_118,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5d60_40
    mov.l	.LFUN_0c1f5d60_11c,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
.LFUN_0c1f5d60_2a:
    mov.w	.LFUN_0c1f5d60_110,r0
    bra	.LFUN_0c1f5d60_fa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f5d60_40:
    mov.l	.LFUN_0c1f5d60_120,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f5d60_2a
    mov.l	@(40,r10),r1
    mov.w	.LFUN_0c1f5d60_112,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.LFUN_0c1f5d60_124,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5d60_2a
    mov.l	.LFUN_0c1f5d60_128,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f5d60_6e
    mov.w	.LFUN_0c1f5d60_114,r0
    bra	.LFUN_0c1f5d60_fa
    nop
.LFUN_0c1f5d60_6e:
    mov.l	@(40,r10),r9
    mov.l	.LFUN_0c1f5d60_12c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.LFUN_0c1f5d60_84
.LFUN_0c1f5d60_7e:
    mov.w	.LFUN_0c1f5d60_116,r0
    bra	.LFUN_0c1f5d60_fa
    nop
.LFUN_0c1f5d60_84:
    mov.l	.LFUN_0c1f5d60_130,r1
    mov	r9,r4
    mov	r8,r5
    mov	r11,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f5d60_c6
    mov.w	.LFUN_0c1f5d60_110,r1
    cmp/eq	r1,r0
    bt	.LFUN_0c1f5d60_fa
    mov.l	.LFUN_0c1f5d60_134,r13
    mov.l	.LFUN_0c1f5d60_130,r12
.LFUN_0c1f5d60_9e:
    mov	r9,r4
    mov	r8,r5
    mov.l	.LFUN_0c1f5d60_138,r6
    mov.l	.LFUN_0c1f5d60_13c,r1
    jsr	@r1
    nop
    mov	r9,r4
    mov.l	.LFUN_0c1f5d60_140,r5
    jsr	@r13
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.LFUN_0c1f5d60_7e
    mov	r9,r4
    mov	r8,r5
    mov	r11,r6
    jsr	@r12
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5d60_9e
.LFUN_0c1f5d60_c6:
    mov.l	.LFUN_0c1f5d60_144,r6
    mov.l	.LFUN_0c1f5d60_13c,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov.l	@(56,r10),r2
    mov.l	.LFUN_0c1f5d60_138,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f5d60_e2
    exts.w	r8,r1
    mov.l	r1,@(56,r10)
    bra	.LFUN_0c1f5d60_f0
    nop
.LFUN_0c1f5d60_e2:
    mov.l	@(60,r10),r5
    extu.w	r8,r6
    mov.l	.LFUN_0c1f5d60_13c,r1
    mov	r9,r4
    jsr	@r1
    nop
    exts.w	r8,r1
.LFUN_0c1f5d60_f0:
    mov.l	r1,@(60,r10)
    mov.l	@(48,r10),r1
    add	#1,r1
    mov.l	r1,@(48,r10)
    mov	#0,r0
.LFUN_0c1f5d60_fa:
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
.LFUN_0c1f5d60_110:
    .short	0xff01
.LFUN_0c1f5d60_112:
    .short	0x0148
.LFUN_0c1f5d60_114:
    .short	0xff03
.LFUN_0c1f5d60_116:
    .short	0xff04
.LFUN_0c1f5d60_118:
    .long	FUN_8c2076c0
.LFUN_0c1f5d60_11c:
    .long	FUN_0c1f4940
.LFUN_0c1f5d60_120:
    .long	FUN_0c1fe320
.LFUN_0c1f5d60_124:
    .long	_DAT_0c30304c
.LFUN_0c1f5d60_128:
    .long	_buIsFormat
.LFUN_0c1f5d60_12c:
    .long	FUN_8c202700
.LFUN_0c1f5d60_130:
    .long	FUN_0c1fd980
.LFUN_0c1f5d60_134:
    .long	FUN_0c1f83a0
.LFUN_0c1f5d60_138:
    .long	0x0000ffff
.LFUN_0c1f5d60_13c:
    .long	FUN_0c1f8560
.LFUN_0c1f5d60_140:
    .long	0x0000fffc
.LFUN_0c1f5d60_144:
    .long	0x0000fffa
    .balign 32
    .size FUN_0c1f5d60,.-FUN_0c1f5d60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f5ec0,"ax",@progbits
    .align 5
    .global FUN_0c1f5ec0
    .type FUN_0c1f5ec0,@function
FUN_0c1f5ec0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r12
    mov.l	@(40,r8),r4
    mov.w	.LFUN_0c1f5ec0_ea,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.LFUN_0c1f5ec0_f4,r1
    mov	r2,r11
    add	r1,r11
    mov.l	.LFUN_0c1f5ec0_f8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f5ec0_40
    mov.l	.LFUN_0c1f5ec0_fc,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
.LFUN_0c1f5ec0_34:
    mov.w	.LFUN_0c1f5ec0_ec,r0
    bra	.LFUN_0c1f5ec0_d6
    nop
    nop
    nop
    nop
.LFUN_0c1f5ec0_40:
    mov.l	.LFUN_0c1f5ec0_100,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f5ec0_34
    mov.l	@(40,r8),r1
    mov.w	.LFUN_0c1f5ec0_ea,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.LFUN_0c1f5ec0_104,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f5ec0_34
    mov.l	.LFUN_0c1f5ec0_108,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f5ec0_6e
    mov.w	.LFUN_0c1f5ec0_ee,r0
    bra	.LFUN_0c1f5ec0_d6
    nop
.LFUN_0c1f5ec0_6e:
    mov.l	@(40,r8),r10
    mov.l	@(48,r8),r9
    mov.l	.LFUN_0c1f5ec0_10c,r1
    mov	r10,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c1f5ec0_110,r1
    cmp/eq	r1,r0
    bf	.LFUN_0c1f5ec0_8c
    mov.l	@(28,r11),r1
    mov.l	@(48,r8),r2
    mov.l	@(56,r1),r1
    cmp/ge	r1,r2
    bf	.LFUN_0c1f5ec0_92
.LFUN_0c1f5ec0_8c:
    mov.w	.LFUN_0c1f5ec0_f0,r0
    bra	.LFUN_0c1f5ec0_d6
    nop
.LFUN_0c1f5ec0_92:
    mov.l	.LFUN_0c1f5ec0_114,r1
    mov	r10,r4
    mov	r9,r5
    mov	r12,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f5ec0_d6
    mov.l	.LFUN_0c1f5ec0_118,r6
    mov.l	.LFUN_0c1f5ec0_11c,r1
    mov	r10,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	@(56,r8),r2
    mov.l	.LFUN_0c1f5ec0_120,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f5ec0_be
    exts.w	r9,r1
    mov.l	r1,@(56,r8)
    bra	.LFUN_0c1f5ec0_cc
    nop
.LFUN_0c1f5ec0_be:
    mov.l	@(60,r8),r5
    extu.w	r9,r6
    mov.l	.LFUN_0c1f5ec0_11c,r1
    mov	r10,r4
    jsr	@r1
    nop
    exts.w	r9,r1
.LFUN_0c1f5ec0_cc:
    mov.l	r1,@(60,r8)
    mov.l	@(48,r8),r1
    add	#1,r1
    mov.l	r1,@(48,r8)
    mov	#0,r0
.LFUN_0c1f5ec0_d6:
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
.LFUN_0c1f5ec0_ea:
    .short	0x0148
.LFUN_0c1f5ec0_ec:
    .short	0xff01
.LFUN_0c1f5ec0_ee:
    .short	0xff03
.LFUN_0c1f5ec0_f0:
    .short	0xff04
    nop
.LFUN_0c1f5ec0_f4:
    .long	_DAT_0c303044
.LFUN_0c1f5ec0_f8:
    .long	FUN_8c2076c0
.LFUN_0c1f5ec0_fc:
    .long	FUN_0c1f4940
.LFUN_0c1f5ec0_100:
    .long	FUN_0c1fe320
.LFUN_0c1f5ec0_104:
    .long	_DAT_0c30304c
.LFUN_0c1f5ec0_108:
    .long	_buIsFormat
.LFUN_0c1f5ec0_10c:
    .long	FUN_0c1f85a0
.LFUN_0c1f5ec0_110:
    .long	0x0000fffc
.LFUN_0c1f5ec0_114:
    .long	FUN_0c1fd980
.LFUN_0c1f5ec0_118:
    .long	0x0000fffa
.LFUN_0c1f5ec0_11c:
    .long	FUN_0c1f8560
.LFUN_0c1f5ec0_120:
    .long	0x0000ffff
    .balign 32
    .size FUN_0c1f5ec0,.-FUN_0c1f5ec0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6000,"ax",@progbits
    .align 5
    .global FUN_0c1f6000
    .type FUN_0c1f6000,@function
FUN_0c1f6000:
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
    mov	r6,r11
    tst	r10,r10
    bf	.LFUN_0c1f6000_20
    mov.w	.LFUN_0c1f6000_80,r0
    bra	.LFUN_0c1f6000_6a
    nop
.LFUN_0c1f6000_20:
    mov.l	@(40,r10),r1
    mov.w	.LFUN_0c1f6000_82,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.LFUN_0c1f6000_88,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bf	.LFUN_0c1f6000_36
    mov.w	.LFUN_0c1f6000_84,r0
    bra	.LFUN_0c1f6000_6a
    nop
.LFUN_0c1f6000_36:
    mov	r5,r9
    mov.l	@(40,r10),r2
    mov.w	.LFUN_0c1f6000_82,r1
    mul.l	r1,r2
    sts	macl,r1
    mov.l	.LFUN_0c1f6000_8c,r2
    add	r2,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	r11,@(52,r1)
    mov	#0,r8
    cmp/ge	r11,r8
    bt	.LFUN_0c1f6000_68
    mov.l	.LFUN_0c1f6000_90,r13
    mov.w	.LFUN_0c1f6000_86,r12
.LFUN_0c1f6000_54:
    mov	r10,r4
    mov	r9,r5
    jsr	@r13
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f6000_6a
    add	r12,r9
    add	#1,r8
    cmp/ge	r11,r8
    bf	.LFUN_0c1f6000_54
.LFUN_0c1f6000_68:
    mov	#0,r0
.LFUN_0c1f6000_6a:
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
.LFUN_0c1f6000_80:
    .short	0xff00
.LFUN_0c1f6000_82:
    .short	0x0148
.LFUN_0c1f6000_84:
    .short	0xff01
.LFUN_0c1f6000_86:
    .short	0x0200
.LFUN_0c1f6000_88:
    .long	_DAT_0c303046
.LFUN_0c1f6000_8c:
    .long	_DAT_0c303044
.LFUN_0c1f6000_90:
    .long	FUN_0c1f60a0
    .balign 32
    .size FUN_0c1f6000,.-FUN_0c1f6000
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f60a0,"ax",@progbits
    .align 5
    .global FUN_0c1f60a0
    .type FUN_0c1f60a0,@function
FUN_0c1f60a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r12
    mov.l	.LFUN_0c1f60a0_110,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f60a0_40
    mov.l	.LFUN_0c1f60a0_114,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
.LFUN_0c1f60a0_28:
    mov.w	.LFUN_0c1f60a0_108,r0
    bra	.LFUN_0c1f60a0_f4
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
.LFUN_0c1f60a0_40:
    mov.l	.LFUN_0c1f60a0_118,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f60a0_28
    mov.l	@(40,r8),r1
    mov.w	.LFUN_0c1f60a0_10a,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.LFUN_0c1f60a0_11c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f60a0_28
    mov.l	.LFUN_0c1f60a0_120,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f60a0_6e
    mov.w	.LFUN_0c1f60a0_10c,r0
    bra	.LFUN_0c1f60a0_f4
    nop
.LFUN_0c1f60a0_6e:
    mov.l	@(40,r8),r11
    mov	r8,r1
    add	#64,r1
    mov.l	@(0,r1),r2
    mov.l	.LFUN_0c1f60a0_124,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f60a0_a0
    mov.l	@(52,r8),r1
    tst	r1,r1
    bt	.LFUN_0c1f60a0_a6
    mov.l	.LFUN_0c1f60a0_128,r0
    bra	.LFUN_0c1f60a0_f4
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
.LFUN_0c1f60a0_a0:
    mov.l	@(52,r8),r1
    tst	r1,r1
    bf	.LFUN_0c1f60a0_ac
.LFUN_0c1f60a0_a6:
    mov	#0,r0
    bra	.LFUN_0c1f60a0_f4
    nop
.LFUN_0c1f60a0_ac:
    mov	r8,r1
    add	#64,r1
    mov.l	@(0,r1),r2
    mov.l	.LFUN_0c1f60a0_12c,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c1f60a0_c4
    mov	r8,r1
    add	#64,r1
    mov.l	@(0,r1),r2
    mov.l	.LFUN_0c1f60a0_130,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f60a0_ca
.LFUN_0c1f60a0_c4:
    mov.w	.LFUN_0c1f60a0_10e,r0
    bra	.LFUN_0c1f60a0_f4
    nop
.LFUN_0c1f60a0_ca:
    mov	r8,r10
    add	#64,r10
    mov.l	@(0,r10),r9
    mov.l	.LFUN_0c1f60a0_134,r1
    mov	r11,r4
    mov	r9,r5
    mov	r12,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f60a0_f4
    mov.l	.LFUN_0c1f60a0_138,r1
    mov	r11,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	r0,@(0,r10)
    mov.l	@(52,r8),r1
    mov	r1,r0
    add	#-1,r0
    mov.l	r0,@(52,r8)
.LFUN_0c1f60a0_f4:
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
.LFUN_0c1f60a0_108:
    .short	0xff01
.LFUN_0c1f60a0_10a:
    .short	0x0148
.LFUN_0c1f60a0_10c:
    .short	0xff03
.LFUN_0c1f60a0_10e:
    .short	0xff41
.LFUN_0c1f60a0_110:
    .long	FUN_8c2076c0
.LFUN_0c1f60a0_114:
    .long	FUN_0c1f4940
.LFUN_0c1f60a0_118:
    .long	FUN_0c1fe320
.LFUN_0c1f60a0_11c:
    .long	_DAT_0c30304c
.LFUN_0c1f60a0_120:
    .long	_buIsFormat
.LFUN_0c1f60a0_124:
    .long	0x0000fffa
.LFUN_0c1f60a0_128:
    .long	0xffff0000
.LFUN_0c1f60a0_12c:
    .long	0x0000fffc
.LFUN_0c1f60a0_130:
    .long	0x0000ffff
.LFUN_0c1f60a0_134:
    .long	FUN_0c1fd880
.LFUN_0c1f60a0_138:
    .long	FUN_0c1f85a0
    .balign 32
    .size FUN_0c1f60a0,.-FUN_0c1f60a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f61e0,"ax",@progbits
    .align 5
    .global FUN_0c1f61e0
    .type FUN_0c1f61e0,@function
FUN_0c1f61e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_0c1f61e0_94,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f61e0_9c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f61e0_32
    mov.l	.LFUN_0c1f61e0_a0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f61e0_40
    mov.l	.LFUN_0c1f61e0_a4,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f61e0_32:
    mov.w	.LFUN_0c1f61e0_96,r0
    bra	.LFUN_0c1f61e0_84
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f61e0_40:
    mov.l	.LFUN_0c1f61e0_a8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f61e0_32
    mov.w	.LFUN_0c1f61e0_94,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f61e0_ac,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f61e0_32
    mov.l	.LFUN_0c1f61e0_b0,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f61e0_6c
    mov.w	.LFUN_0c1f61e0_98,r0
    bra	.LFUN_0c1f61e0_84
    nop
.LFUN_0c1f61e0_6c:
    mov.l	.LFUN_0c1f61e0_b4,r1
    mov	r8,r4
    mov	r9,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f61e0_82
    mov.w	.LFUN_0c1f61e0_9a,r0
    bra	.LFUN_0c1f61e0_84
    nop
.LFUN_0c1f61e0_82:
    mov	#0,r0
.LFUN_0c1f61e0_84:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f61e0_94:
    .short	0x0148
.LFUN_0c1f61e0_96:
    .short	0xff01
.LFUN_0c1f61e0_98:
    .short	0xff03
.LFUN_0c1f61e0_9a:
    .short	0xff05
.LFUN_0c1f61e0_9c:
    .long	_DAT_0c303046
.LFUN_0c1f61e0_a0:
    .long	FUN_8c2076c0
.LFUN_0c1f61e0_a4:
    .long	FUN_0c1f4940
.LFUN_0c1f61e0_a8:
    .long	FUN_0c1fe320
.LFUN_0c1f61e0_ac:
    .long	_DAT_0c30304c
.LFUN_0c1f61e0_b0:
    .long	_buIsFormat
.LFUN_0c1f61e0_b4:
    .long	FUN_0c1f7e80
    .balign 32
    .size FUN_0c1f61e0,.-FUN_0c1f61e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f62a0,"ax",@progbits
    .align 5
    .global FUN_0c1f62a0
    .type FUN_0c1f62a0,@function
FUN_0c1f62a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r10
    mov.w	.LFUN_0c1f62a0_fc,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f62a0_108,r2
    mov	r1,r9
    add	r2,r9
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f62a0_3a
    mov.l	.LFUN_0c1f62a0_10c,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f62a0_40
    mov.l	.LFUN_0c1f62a0_110,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f62a0_3a:
    mov.w	.LFUN_0c1f62a0_fe,r0
    bra	.LFUN_0c1f62a0_ec
    nop
.LFUN_0c1f62a0_40:
    mov.l	.LFUN_0c1f62a0_114,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f62a0_3a
    mov.w	.LFUN_0c1f62a0_fc,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f62a0_118,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f62a0_3a
    mov.l	.LFUN_0c1f62a0_11c,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f62a0_6c
    mov.w	.LFUN_0c1f62a0_100,r0
    bra	.LFUN_0c1f62a0_ec
    nop
.LFUN_0c1f62a0_6c:
    mov	#0,r1
    mov.l	r1,@(24,r9)
    mov.l	.LFUN_0c1f62a0_120,r1
    mov	r8,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	#0,r7
    mov	#0,r3
    mov.l	@(28,r9),r6
    mov.w	.LFUN_0c1f62a0_102,r5
    bra	.LFUN_0c1f62a0_aa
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
.LFUN_0c1f62a0_a0:
    mov.l	@(24,r9),r1
    add	#1,r1
    mov.l	r1,@(24,r9)
    add	#1,r3
    add	#32,r2
.LFUN_0c1f62a0_aa:
    mov.l	@(48,r6),r1
    cmp/ge	r1,r3
    bt	.LFUN_0c1f62a0_be
    mov.b	@r2,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_0c1f62a0_bc
    cmp/eq	r5,r0
    bf	.LFUN_0c1f62a0_a0
.LFUN_0c1f62a0_bc:
    mov	#1,r7
.LFUN_0c1f62a0_be:
    tst	r7,r7
    bf	.LFUN_0c1f62a0_c8
    mov.w	.LFUN_0c1f62a0_104,r0
    bra	.LFUN_0c1f62a0_ec
    nop
.LFUN_0c1f62a0_c8:
    mov	#0,r0
    mov	#11,r3
.LFUN_0c1f62a0_cc:
    mov	r0,r1
    add	r2,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r10)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_0c1f62a0_cc
    mov	r10,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	@(24,r9),r1
    add	#1,r1
    mov.l	r1,@(24,r9)
    mov	#0,r0
.LFUN_0c1f62a0_ec:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f62a0_fc:
    .short	0x0148
.LFUN_0c1f62a0_fe:
    .short	0xff01
.LFUN_0c1f62a0_100:
    .short	0xff03
.LFUN_0c1f62a0_102:
    .short	0x00cc
.LFUN_0c1f62a0_104:
    .short	0xff05
    nop
.LFUN_0c1f62a0_108:
    .long	_DAT_0c303044
.LFUN_0c1f62a0_10c:
    .long	FUN_8c2076c0
.LFUN_0c1f62a0_110:
    .long	FUN_0c1f4940
.LFUN_0c1f62a0_114:
    .long	FUN_0c1fe320
.LFUN_0c1f62a0_118:
    .long	_DAT_0c30304c
.LFUN_0c1f62a0_11c:
    .long	_buIsFormat
.LFUN_0c1f62a0_120:
    .long	FUN_0c1f86e0
    .balign 32
    .size FUN_0c1f62a0,.-FUN_0c1f62a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f63e0,"ax",@progbits
    .align 5
    .global FUN_0c1f63e0
    .type FUN_0c1f63e0,@function
FUN_0c1f63e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r10
    mov.w	.LFUN_0c1f63e0_f6,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f63e0_100,r2
    mov	r1,r9
    add	r2,r9
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f63e0_3a
    mov.l	.LFUN_0c1f63e0_104,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f63e0_40
    mov.l	.LFUN_0c1f63e0_108,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f63e0_3a:
    mov.w	.LFUN_0c1f63e0_f8,r0
    bra	.LFUN_0c1f63e0_e6
    nop
.LFUN_0c1f63e0_40:
    mov.l	.LFUN_0c1f63e0_10c,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f63e0_3a
    mov.w	.LFUN_0c1f63e0_f6,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f63e0_110,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f63e0_3a
    mov.l	.LFUN_0c1f63e0_114,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f63e0_6c
    mov.w	.LFUN_0c1f63e0_fa,r0
    bra	.LFUN_0c1f63e0_e6
    nop
.LFUN_0c1f63e0_6c:
    mov.l	@(24,r9),r5
    mov.l	.LFUN_0c1f63e0_118,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r2
    mov	#0,r7
    mov.l	@(24,r9),r3
    mov.l	@(28,r9),r6
    mov.w	.LFUN_0c1f63e0_fc,r5
    bra	.LFUN_0c1f63e0_a4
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
.LFUN_0c1f63e0_a0:
    add	#1,r3
    add	#32,r2
.LFUN_0c1f63e0_a4:
    mov.l	@(48,r6),r1
    cmp/ge	r1,r3
    bt	.LFUN_0c1f63e0_be
    mov.l	@(24,r9),r1
    add	#1,r1
    mov.l	r1,@(24,r9)
    mov.b	@r2,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_0c1f63e0_bc
    cmp/eq	r5,r0
    bf	.LFUN_0c1f63e0_a0
.LFUN_0c1f63e0_bc:
    mov	#1,r7
.LFUN_0c1f63e0_be:
    tst	r7,r7
    bf	.LFUN_0c1f63e0_c8
    mov.w	.LFUN_0c1f63e0_fe,r0
    bra	.LFUN_0c1f63e0_e6
    nop
.LFUN_0c1f63e0_c8:
    mov	#0,r0
    mov	#11,r3
.LFUN_0c1f63e0_cc:
    mov	r0,r1
    add	r2,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r10)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.LFUN_0c1f63e0_cc
    mov	r10,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov	#0,r0
.LFUN_0c1f63e0_e6:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f63e0_f6:
    .short	0x0148
.LFUN_0c1f63e0_f8:
    .short	0xff01
.LFUN_0c1f63e0_fa:
    .short	0xff03
.LFUN_0c1f63e0_fc:
    .short	0x00cc
.LFUN_0c1f63e0_fe:
    .short	0xff05
.LFUN_0c1f63e0_100:
    .long	_DAT_0c303044
.LFUN_0c1f63e0_104:
    .long	FUN_8c2076c0
.LFUN_0c1f63e0_108:
    .long	FUN_0c1f4940
.LFUN_0c1f63e0_10c:
    .long	FUN_0c1fe320
.LFUN_0c1f63e0_110:
    .long	_DAT_0c30304c
.LFUN_0c1f63e0_114:
    .long	_buIsFormat
.LFUN_0c1f63e0_118:
    .long	FUN_0c1f86e0
    .balign 32
    .size FUN_0c1f63e0,.-FUN_0c1f63e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6500,"ax",@progbits
    .align 5
    .global FUN_0c1f6500
    .type FUN_0c1f6500,@function
FUN_0c1f6500:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r11
    mov	r6,r10
    mov.w	.LFUN_0c1f6500_18a,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f6500_194,r2
    mov	r1,r9
    add	r2,r9
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f6500_40
    mov.l	.LFUN_0c1f6500_198,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f6500_60
    mov.l	.LFUN_0c1f6500_19c,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6500_40:
    mov.w	.LFUN_0c1f6500_18c,r0
    bra	.LFUN_0c1f6500_176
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
.LFUN_0c1f6500_60:
    mov.l	.LFUN_0c1f6500_1a0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f6500_40
    mov.w	.LFUN_0c1f6500_18a,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f6500_1a4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6500_40
    mov.l	.LFUN_0c1f6500_1a8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6500_8c
    mov.w	.LFUN_0c1f6500_18e,r0
    bra	.LFUN_0c1f6500_176
    nop
.LFUN_0c1f6500_8c:
    mov	#0,r1
    mov.l	r1,@(24,r9)
    mov.l	.LFUN_0c1f6500_1ac,r1
    mov	r8,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov	r0,r3
    mov	#0,r7
    mov	#0,r2
    mov.l	@(28,r9),r6
    mov.w	.LFUN_0c1f6500_190,r5
    bra	.LFUN_0c1f6500_ca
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
.LFUN_0c1f6500_c0:
    mov.l	@(24,r9),r1
    add	#1,r1
    mov.l	r1,@(24,r9)
    add	#1,r2
    add	#32,r3
.LFUN_0c1f6500_ca:
    mov.l	@(48,r6),r1
    cmp/ge	r1,r2
    bt	.LFUN_0c1f6500_de
    mov.b	@r3,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_0c1f6500_dc
    cmp/eq	r5,r0
    bf	.LFUN_0c1f6500_c0
.LFUN_0c1f6500_dc:
    mov	#1,r7
.LFUN_0c1f6500_de:
    tst	r7,r7
    bf	.LFUN_0c1f6500_e8
    mov.w	.LFUN_0c1f6500_192,r0
    bra	.LFUN_0c1f6500_176
    nop
.LFUN_0c1f6500_e8:
    mov	#0,r0
    mov	#11,r2
.LFUN_0c1f6500_ec:
    mov	r0,r1
    add	r3,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r11)
    add	#1,r0
    cmp/gt	r2,r0
    bf	.LFUN_0c1f6500_ec
    mov	r11,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	@(24,r9),r1
    add	#1,r1
    mov.l	r1,@(24,r9)
    mov.l	.LFUN_0c1f6500_1b0,r1
    mov	r3,r4
    mov	r14,r5
    jsr	@r1
    nop
    mov.l	@(28,r9),r1
    mov.l	@(44,r1),r1
    add	#1,r1
    mov.l	@(40,r14),r2
    mul.l	r2,r1
    sts	macl,r1
    mov.l	r1,@r10
    mov	r10,r2
    add	#4,r2
    mov	r14,r1
    add	#40,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov	r10,r3
    add	#6,r3
    mov	r14,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@r3
    add	#3,r2
    mov	r14,r1
    add	#10,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r14,r1
    add	#8,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov.l	@(4,r14),r2
    mov.w	.LFUN_0c1f6500_190,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f6500_15e
    mov	#1,r1
    mov.b	r1,@r3
    bra	.LFUN_0c1f6500_166
    nop
.LFUN_0c1f6500_15e:
    mov	r10,r2
    add	#6,r2
    mov	#0,r1
    mov.b	r1,@r2
.LFUN_0c1f6500_166:
    mov	r14,r5
    add	#32,r5
    mov.l	.LFUN_0c1f6500_1b4,r1
    mov	r10,r4
    add	#10,r4
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_0c1f6500_176:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f6500_18a:
    .short	0x0148
.LFUN_0c1f6500_18c:
    .short	0xff01
.LFUN_0c1f6500_18e:
    .short	0xff03
.LFUN_0c1f6500_190:
    .short	0x00cc
.LFUN_0c1f6500_192:
    .short	0xff05
.LFUN_0c1f6500_194:
    .long	_DAT_0c303044
.LFUN_0c1f6500_198:
    .long	FUN_8c2076c0
.LFUN_0c1f6500_19c:
    .long	FUN_0c1f4940
.LFUN_0c1f6500_1a0:
    .long	FUN_0c1fe320
.LFUN_0c1f6500_1a4:
    .long	_DAT_0c30304c
.LFUN_0c1f6500_1a8:
    .long	_buIsFormat
.LFUN_0c1f6500_1ac:
    .long	FUN_0c1f86e0
.LFUN_0c1f6500_1b0:
    .long	FUN_8c2020c0
.LFUN_0c1f6500_1b4:
    .long	FUN_8c202d00
    .balign 32
    .size FUN_0c1f6500,.-FUN_0c1f6500
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f66c0,"ax",@progbits
    .align 5
    .global FUN_0c1f66c0
    .type FUN_0c1f66c0,@function
FUN_0c1f66c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r11
    mov	r6,r10
    mov.w	.LFUN_0c1f66c0_184,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.LFUN_0c1f66c0_190,r2
    mov	r1,r9
    add	r2,r9
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f66c0_40
    mov.l	.LFUN_0c1f66c0_194,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f66c0_60
    mov.l	.LFUN_0c1f66c0_198,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f66c0_40:
    mov.w	.LFUN_0c1f66c0_186,r0
    bra	.LFUN_0c1f66c0_170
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
.LFUN_0c1f66c0_60:
    mov.l	.LFUN_0c1f66c0_19c,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f66c0_40
    mov.w	.LFUN_0c1f66c0_184,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f66c0_1a0,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f66c0_40
    mov.l	.LFUN_0c1f66c0_1a4,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f66c0_8c
    mov.w	.LFUN_0c1f66c0_188,r0
    bra	.LFUN_0c1f66c0_170
    nop
.LFUN_0c1f66c0_8c:
    mov.l	@(24,r9),r5
    mov.l	.LFUN_0c1f66c0_1a8,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r3
    mov	#0,r7
    mov.l	@(24,r9),r2
    mov.l	@(28,r9),r6
    mov.w	.LFUN_0c1f66c0_18a,r5
    bra	.LFUN_0c1f66c0_c4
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
.LFUN_0c1f66c0_c0:
    add	#1,r2
    add	#32,r3
.LFUN_0c1f66c0_c4:
    mov.l	@(48,r6),r1
    cmp/ge	r1,r2
    bt	.LFUN_0c1f66c0_de
    mov.l	@(24,r9),r1
    add	#1,r1
    mov.l	r1,@(24,r9)
    mov.b	@r3,r1
    extu.b	r1,r0
    cmp/eq	#51,r0
    bt	.LFUN_0c1f66c0_dc
    cmp/eq	r5,r0
    bf	.LFUN_0c1f66c0_c0
.LFUN_0c1f66c0_dc:
    mov	#1,r7
.LFUN_0c1f66c0_de:
    tst	r7,r7
    bf	.LFUN_0c1f66c0_e8
    mov.w	.LFUN_0c1f66c0_18c,r0
    bra	.LFUN_0c1f66c0_170
    nop
.LFUN_0c1f66c0_e8:
    mov	#0,r0
    mov	#11,r2
.LFUN_0c1f66c0_ec:
    mov	r0,r1
    add	r3,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r11)
    add	#1,r0
    cmp/gt	r2,r0
    bf	.LFUN_0c1f66c0_ec
    mov	r11,r2
    add	#12,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_0c1f66c0_1ac,r1
    mov	r3,r4
    mov	r14,r5
    jsr	@r1
    nop
    mov.l	@(28,r9),r1
    mov.l	@(44,r1),r1
    add	#1,r1
    mov.l	@(40,r14),r2
    mul.l	r2,r1
    sts	macl,r1
    mov.l	r1,@r10
    mov	r10,r2
    add	#4,r2
    mov	r14,r1
    add	#40,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov	r10,r3
    add	#6,r3
    mov	r14,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@r3
    add	#3,r2
    mov	r14,r1
    add	#10,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r14,r1
    add	#8,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov.l	@(4,r14),r2
    mov.w	.LFUN_0c1f66c0_18a,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c1f66c0_158
    mov	#1,r1
    mov.b	r1,@r3
    bra	.LFUN_0c1f66c0_160
    nop
.LFUN_0c1f66c0_158:
    mov	r10,r2
    add	#6,r2
    mov	#0,r1
    mov.b	r1,@r2
.LFUN_0c1f66c0_160:
    mov	r14,r5
    add	#32,r5
    mov.l	.LFUN_0c1f66c0_1b0,r1
    mov	r10,r4
    add	#10,r4
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_0c1f66c0_170:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f66c0_184:
    .short	0x0148
.LFUN_0c1f66c0_186:
    .short	0xff01
.LFUN_0c1f66c0_188:
    .short	0xff03
.LFUN_0c1f66c0_18a:
    .short	0x00cc
.LFUN_0c1f66c0_18c:
    .short	0xff05
    nop
.LFUN_0c1f66c0_190:
    .long	_DAT_0c303044
.LFUN_0c1f66c0_194:
    .long	FUN_8c2076c0
.LFUN_0c1f66c0_198:
    .long	FUN_0c1f4940
.LFUN_0c1f66c0_19c:
    .long	FUN_0c1fe320
.LFUN_0c1f66c0_1a0:
    .long	_DAT_0c30304c
.LFUN_0c1f66c0_1a4:
    .long	_buIsFormat
.LFUN_0c1f66c0_1a8:
    .long	FUN_0c1f86e0
.LFUN_0c1f66c0_1ac:
    .long	FUN_8c2020c0
.LFUN_0c1f66c0_1b0:
    .long	FUN_8c202d00
    .balign 32
    .size FUN_0c1f66c0,.-FUN_0c1f66c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f6960,"ax",@progbits
    .align 5
    .global FUN_0c1f6960
    .type FUN_0c1f6960,@function
FUN_0c1f6960:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.w	.LFUN_0c1f6960_d0,r6
    mul.l	r6,r8
    sts	macl,r2
    mov.l	.LFUN_0c1f6960_d8,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#80,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.LFUN_0c1f6960_dc,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r8
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LFUN_0c1f6960_4c
    mov.l	.LFUN_0c1f6960_e0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1f6960_60
    mov.l	.LFUN_0c1f6960_e4,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6960_4c:
    mov.w	.LFUN_0c1f6960_d2,r0
    bra	.LFUN_0c1f6960_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1f6960_60:
    mov.l	.LFUN_0c1f6960_e8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_0c1f6960_4c
    mov.w	.LFUN_0c1f6960_d0,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.LFUN_0c1f6960_ec,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1f6960_4c
    mov.l	.LFUN_0c1f6960_f0,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6960_8c
    mov.w	.LFUN_0c1f6960_d4,r0
    bra	.LFUN_0c1f6960_c2
    nop
.LFUN_0c1f6960_8c:
    mov.l	.LFUN_0c1f6960_f4,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1f6960_a0
    mov.w	.LFUN_0c1f6960_d6,r0
    bra	.LFUN_0c1f6960_c2
    nop
.LFUN_0c1f6960_a0:
    mov.l	.LFUN_0c1f6960_f8,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f6960_c2
    mov.l	.LFUN_0c1f6960_fc,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_0c1f6960_c2
    mov.l	.LFUN_0c1f6960_100,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_0c1f6960_c2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1f6960_d0:
    .short	0x0148
.LFUN_0c1f6960_d2:
    .short	0xff01
.LFUN_0c1f6960_d4:
    .short	0xff03
.LFUN_0c1f6960_d6:
    .short	0xff0b
.LFUN_0c1f6960_d8:
    .long	_DAT_0c303044
.LFUN_0c1f6960_dc:
    .long	_DAT_0c25a754
.LFUN_0c1f6960_e0:
    .long	FUN_8c2076c0
.LFUN_0c1f6960_e4:
    .long	FUN_0c1f4940
.LFUN_0c1f6960_e8:
    .long	FUN_0c1fe320
.LFUN_0c1f6960_ec:
    .long	_DAT_0c30304c
.LFUN_0c1f6960_f0:
    .long	_buIsFormat
.LFUN_0c1f6960_f4:
    .long	FUN_0c1f87e0_gamejam
.LFUN_0c1f6960_f8:
    .long	FUN_8c200a80
.LFUN_0c1f6960_fc:
    .long	FUN_0c1f7b80
.LFUN_0c1f6960_100:
    .long	FUN_0c1f82a0
    .balign 32
    .size FUN_0c1f6960,.-FUN_0c1f6960
#endif

#endif
