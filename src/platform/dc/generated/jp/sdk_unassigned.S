#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1e2960,"ax",@progbits
    .align 5
    .global FUN_8c1e2960
    .type FUN_8c1e2960,@function
FUN_8c1e2960:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_8c1e2960_14,r1
    jsr	@r1
    mov	r15,r14
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    nop
.LFUN_8c1e2960_14:
    .long	_kmSetColorClampValue
    .balign 32
    .size FUN_8c1e2960,.-FUN_8c1e2960
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1e1f60,"ax",@progbits
    .align 5
    .global FUN_8c1e1f60
    .type FUN_8c1e1f60,@function
FUN_8c1e1f60:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1e1f60_6c,r1
    mov	#96,r2
    mov.l	r2,@r1
    mov	#0,r7
    mov.l	r7,@(4,r1)
    mov.l	.LFUN_8c1e1f60_70,r3
    mov.l	.LFUN_8c1e1f60_74,r2
    mov.l	r2,@r3
    mov.l	.LFUN_8c1e1f60_78,r2
    mov.l	r2,@(4,r3)
    mov.l	r3,@(8,r1)
    mov	#2,r2
    mov.l	r2,@(12,r1)
    mov.w	.LFUN_8c1e1f60_68,r2
    mov.l	r2,@(16,r1)
    mov.l	r7,@(20,r1)
    mov.l	r7,@(24,r1)
    mov.l	r4,@(28,r1)
    mov.l	.LFUN_8c1e1f60_7c,r2
    mov.l	r2,@(32,r1)
    mov.l	.LFUN_8c1e1f60_80,r2
    mov.l	r2,@(36,r1)
    mov.l	.LFUN_8c1e1f60_84,r2
    mov.l	r2,@(40,r1)
    mov	r1,r2
    add	#44,r2
    mova	.LFUN_8c1e1f60_88,r0
    fmov	@r0+,fr1
    fmov	fr1,@r2
    add	#4,r2
    fmov	@r0+,fr1
    fmov	fr1,@r2
    add	#4,r2
    fmov	@r0,fr1
    fmov	fr1,@r2
    add	#4,r2
    fldi0	fr1
    fmov	fr1,@r2
    add	#4,r2
    fmov	fr1,@r2
    add	#64,r1
    mov.l	r7,@(28,r1)
    mov.l	.LFUN_8c1e1f60_94,r2
    mov	#3,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1e1f60_98,r1
    mov.l	r7,@r1
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e1f60_68:
    .short	0x0280
    nop
.LFUN_8c1e1f60_6c:
    .long	__nj_SystemConfigStruct_
.LFUN_8c1e1f60_70:
    .long	_DAT_8c30864c
.LFUN_8c1e1f60_74:
    .long	_DAT_8c2bdc3c
.LFUN_8c1e1f60_78:
    .long	_DAT_8c2bdc64
.LFUN_8c1e1f60_7c:
    .long	__nj_vertex_buffer_
.LFUN_8c1e1f60_80:
    .long	0xacc00000
.LFUN_8c1e1f60_84:
    .long	0x00100000
.LFUN_8c1e1f60_88:
    .long	0x428c0000
    .long	0x40a00000
    .long	0x41c80000
.LFUN_8c1e1f60_94:
    .long	_DAT_8c308644
.LFUN_8c1e1f60_98:
    .long	_DAT_8c3086d8
    .balign 32
    .size FUN_8c1e1f60,.-FUN_8c1e1f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1ee9a0,"ax",@progbits
    .align 5
    .global FUN_8c1ee9a0
    .type FUN_8c1ee9a0,@function
FUN_8c1ee9a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    add	#76,r4
    mov.w	@r4,r3
    tst	r3,r3
    bf	.LFUN_8c1ee9a0_60
    mov.l	r5,@(4,r0)
    mov.l	r6,@(8,r0)
    mov.l	r7,@(12,r0)
    mov.w	.LFUN_8c1ee9a0_6a,r1
    add	r7,r1
    mov	#-11,r2
    shad	r2,r1
    mov.l	r1,@(16,r0)
    mov.l	r3,@(20,r0)
    mov.l	r3,@(24,r0)
    mov.l	r3,@(28,r0)
    mov.l	r3,@(32,r0)
    mov.l	r3,@(36,r0)
    mov.l	r3,@(44,r0)
    mov.l	r3,@(52,r0)
    mov.l	r3,@(60,r0)
    mov	r0,r1
    add	#64,r1
    mov.l	r3,@(0,r1)
    mov.l	r3,@(4,r1)
    add	#8,r1
    mov.w	r3,@r1
    add	#2,r1
    mov.w	r3,@r1
    mov	#1,r1
    mov.w	r1,@r4
    mov	r0,r2
    add	#78,r2
    mov.l	.LFUN_8c1ee9a0_6c,r1
    mov.w	@r1,r1
    mov.w	r1,@r2
    mov	r0,r1
    add	#80,r1
    mov.w	r3,@r1
    add	#2,r1
    mov.w	r3,@r1
    bra	.LFUN_8c1ee9a0_62
    nop
    nop
    nop
    nop
.LFUN_8c1ee9a0_60:
    mov	#0,r0
.LFUN_8c1ee9a0_62:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1ee9a0_6a:
    .short	0x07ff
.LFUN_8c1ee9a0_6c:
    .long	_DAT_8c23c2c4
    .balign 32
    .size FUN_8c1ee9a0,.-FUN_8c1ee9a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1eea20,"ax",@progbits
    .align 5
    .global FUN_8c1eea20
    .type FUN_8c1eea20,@function
FUN_8c1eea20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    tst	r9,r9
    bf	.LFUN_8c1eea20_16
    mov.l	.LFUN_8c1eea20_c0,r1
    mov.l	@r1,r1
    mov.l	@(16,r1),r9
.LFUN_8c1eea20_16:
    mov.l	.LFUN_8c1eea20_c4,r1
    mov	r9,r5
    mov	#0,r6
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c1eea20_80
    mov.l	.LFUN_8c1eea20_c8,r1
    mov	#-8,r4
    bra	.LFUN_8c1eea20_aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eea20_40:
    mov	#44,r1
    mul.l	r1,r0
    sts	macl,r1
    add	r9,r1
    add	#-28,r1
    mov.w	.LFUN_8c1eea20_be,r2
    mov.l	@r1,r6
    add	r2,r6
    mov.l	@(4,r1),r7
    mov.l	.LFUN_8c1eea20_cc,r1
    mov	r8,r4
    mov	r0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1eea20_c8,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r8,r0
    bra	.LFUN_8c1eea20_b0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eea20_80:
    mov	#0,r2
    mov.l	.LFUN_8c1eea20_c0,r1
    mov.l	@r1,r1
    mov.l	@(24,r1),r8
    mov.l	@r1,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c1eea20_a6
    mov.l	.LFUN_8c1eea20_c0,r1
    mov.l	@r1,r1
    mov.l	@r1,r3
.LFUN_8c1eea20_94:
    mov	r8,r1
    add	#76,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eea20_40
    add	#1,r2
    add	#96,r8
    cmp/ge	r3,r2
    bf	.LFUN_8c1eea20_94
.LFUN_8c1eea20_a6:
    mov.l	.LFUN_8c1eea20_c8,r1
    mov	#-9,r4
.LFUN_8c1eea20_aa:
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_8c1eea20_b0:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eea20_be:
    .short	0x0096
.LFUN_8c1eea20_c0:
    .long	_DAT_8c2658d4
.LFUN_8c1eea20_c4:
    .long	FUN_8c1ef920
.LFUN_8c1eea20_c8:
    .long	FUN_8c1edb20
.LFUN_8c1eea20_cc:
    .long	FUN_8c1ee9a0
    .balign 32
    .size FUN_8c1eea20,.-FUN_8c1eea20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2860_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2860_jp
    .type FUN_8c1f2860_jp,@function
FUN_8c1f2860_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2860_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2860_jp_18:
    .long	FUN_8c1f4b80
    .balign 32
    .size FUN_8c1f2860_jp,.-FUN_8c1f2860_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2880_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2880_jp
    .type FUN_8c1f2880_jp,@function
FUN_8c1f2880_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2880_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2880_jp_18:
    .long	FUN_8c1f4bc0
    .balign 32
    .size FUN_8c1f2880_jp,.-FUN_8c1f2880_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f28a0_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f28a0_jp
    .type FUN_8c1f28a0_jp,@function
FUN_8c1f28a0_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f28a0_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f28a0_jp_18:
    .long	FUN_8c1f4be0
    .balign 32
    .size FUN_8c1f28a0_jp,.-FUN_8c1f28a0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2cc0_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2cc0_jp
    .type FUN_8c1f2cc0_jp,@function
FUN_8c1f2cc0_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2cc0_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2cc0_jp_18:
    .long	FUN_8c1f4c20
    .balign 32
    .size FUN_8c1f2cc0_jp,.-FUN_8c1f2cc0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2ce0_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2ce0_jp
    .type FUN_8c1f2ce0_jp,@function
FUN_8c1f2ce0_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2ce0_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f2ce0_jp_18:
    .long	FUN_8c1f4c60
    .balign 32
    .size FUN_8c1f2ce0_jp,.-FUN_8c1f2ce0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6b60_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f6b60_jp
    .type FUN_8c1f6b60_jp,@function
FUN_8c1f6b60_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6b60_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6b60_jp_18:
    .long	FUN_8c1f6b80_jp
    .balign 32
    .size FUN_8c1f6b60_jp,.-FUN_8c1f6b60_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6b80_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f6b80_jp
    .type FUN_8c1f6b80_jp,@function
FUN_8c1f6b80_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6b80_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f6b80_jp_18:
    .long	FUN_8c1f5800
    .balign 32
    .size FUN_8c1f6b80_jp,.-FUN_8c1f6b80_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1fc1c0_jp,"ax",@progbits
    .align 5
    .global FUN_8c1fc1c0_jp
    .type FUN_8c1fc1c0_jp,@function
FUN_8c1fc1c0_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fc1c0_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1fc1c0_jp_18:
    .long	FUN_8c1fc100
    .balign 32
    .size FUN_8c1fc1c0_jp,.-FUN_8c1fc1c0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1fdf20_jp,"ax",@progbits
    .align 5
    .global FUN_8c1fdf20_jp
    .type FUN_8c1fdf20_jp,@function
FUN_8c1fdf20_jp:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1fdf20_jp_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1fdf20_jp_18:
    .long	FUN_8c205520_jp
    .balign 32
    .size FUN_8c1fdf20_jp,.-FUN_8c1fdf20_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1eeb20,"ax",@progbits
    .align 5
    .global FUN_8c1eeb20
    .type FUN_8c1eeb20,@function
FUN_8c1eeb20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r6
    mov.l	.LFUN_8c1eeb20_80,r1
    cmp/gt	r1,r6
    bt	.LFUN_8c1eeb20_40
    mov.l	.LFUN_8c1eeb20_84,r1
    mov	#-32,r4
    bra	.LFUN_8c1eeb20_6a
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1eeb20_20:
    mov.w	.LFUN_8c1eeb20_7c,r1
    mul.l	r1,r5
    sts	macl,r7
    mov.l	.LFUN_8c1eeb20_88,r1
    mov	r8,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c1eeb20_84,r1
    mov	#0,r4
    jsr	@r1
    nop
    mov	r8,r0
    bra	.LFUN_8c1eeb20_70
    nop
    nop
.LFUN_8c1eeb20_40:
    mov	#0,r2
    mov.l	.LFUN_8c1eeb20_8c,r1
    mov.l	@r1,r1
    mov.l	@(24,r1),r8
    mov.l	@r1,r1
    cmp/ge	r1,r2
    bt	.LFUN_8c1eeb20_66
    mov.l	.LFUN_8c1eeb20_8c,r1
    mov.l	@r1,r1
    mov.l	@r1,r3
.LFUN_8c1eeb20_54:
    mov	r8,r1
    add	#76,r1
    mov.w	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1eeb20_20
    add	#1,r2
    add	#96,r8
    cmp/ge	r3,r2
    bf	.LFUN_8c1eeb20_54
.LFUN_8c1eeb20_66:
    mov.l	.LFUN_8c1eeb20_84,r1
    mov	#-9,r4
.LFUN_8c1eeb20_6a:
    jsr	@r1
    nop
    mov	#0,r0
.LFUN_8c1eeb20_70:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1eeb20_7c:
    .short	0x0800
    nop
.LFUN_8c1eeb20_80:
    .long	0x0000b05d
.LFUN_8c1eeb20_84:
    .long	FUN_8c1edb20
.LFUN_8c1eeb20_88:
    .long	FUN_8c1ee9a0
.LFUN_8c1eeb20_8c:
    .long	_DAT_8c2658d4
    .balign 32
    .size FUN_8c1eeb20,.-FUN_8c1eeb20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1eed00,"ax",@progbits
    .align 5
    .global FUN_8c1eed00
    .type FUN_8c1eed00,@function
FUN_8c1eed00:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	.LFUN_8c1eed00_30,r1
    mov.l	@r1,r1
    mov.l	@(12,r1),r1
    mov	r14,r4
    mov.l	@(32,r1),r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1eed00_20
    mov.l	@r14,r0
    bra	.LFUN_8c1eed00_22
    nop
.LFUN_8c1eed00_20:
    mov	#-1,r0
.LFUN_8c1eed00_22:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1eed00_30:
    .long	_DAT_8c2658d4
    .balign 32
    .size FUN_8c1eed00,.-FUN_8c1eed00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2120,"ax",@progbits
    .align 5
    .global FUN_8c1f2120
    .type FUN_8c1f2120,@function
FUN_8c1f2120:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r9
    stc	sr,r0
    and	#240,r0
    mov	r0,r8
    shlr2	r8
    shlr2	r8
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f2120_70,r3
    mov.l	@r3,r1
    mov.l	.LFUN_8c1f2120_74,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c1f2120_78,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2120_7c,r7
    mov.l	.LFUN_8c1f2120_80,r1
    mov	r9,r4
    mov	r7,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c1f2120_84,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2120_88,r2
    mov	#1,r1
    mov.l	r1,@r2
    stc	sr,r1
    mov.w	.LFUN_8c1f2120_6c,r2
    and	r2,r1
    shll2	r8
    shll2	r8
    or	r8,r1
    ldc	r1,sr
    mov	r9,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2120_6c:
    .short	0xff0f
    nop
.LFUN_8c1f2120_70:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f2120_74:
    .long	0xa0000000
.LFUN_8c1f2120_78:
    .short	0x1fe0
.LFUN_8c1f2120_7a:
    .short	0x8c1f
.LFUN_8c1f2120_7c:
    .long	0x0000c000
.LFUN_8c1f2120_80:
    .long	FUN_8c1f4160
.LFUN_8c1f2120_84:
    .long	FUN_8c1f1f60
.LFUN_8c1f2120_88:
    .long	_DAT_8c30dd80
    .balign 32
    .size FUN_8c1f2120,.-FUN_8c1f2120
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f21c0,"ax",@progbits
    .align 5
    .global FUN_8c1f21c0
    .type FUN_8c1f21c0,@function
FUN_8c1f21c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r10
    mov	r6,r11
    mov	r7,r12
    stc	sr,r0
    and	#240,r0
    mov	r0,r8
    shlr2	r8
    shlr2	r8
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f21c0_7c,r3
    mov.l	@r3,r1
    mov.l	.LFUN_8c1f21c0_80,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c1f21c0_84,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f21c0_88,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c1f21c0_8c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f21c0_90,r2
    mov	#1,r1
    mov.l	r1,@r2
    stc	sr,r1
    mov.w	.LFUN_8c1f21c0_78,r2
    and	r2,r1
    shll2	r8
    shll2	r8
    or	r8,r1
    ldc	r1,sr
    mov	r9,r0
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
.LFUN_8c1f21c0_78:
    .short	0xff0f
    nop
.LFUN_8c1f21c0_7c:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f21c0_80:
    .long	0xa0000000
.LFUN_8c1f21c0_84:
    .short	0x1fe0
.LFUN_8c1f21c0_86:
    .short	0x8c1f
.LFUN_8c1f21c0_88:
    .long	FUN_8c1f4280
.LFUN_8c1f21c0_8c:
    .long	FUN_8c1f1f60
.LFUN_8c1f21c0_90:
    .long	_DAT_8c30dd80
    .balign 32
    .size FUN_8c1f21c0,.-FUN_8c1f21c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2260,"ax",@progbits
    .align 5
    .global FUN_8c1f2260
    .type FUN_8c1f2260,@function
FUN_8c1f2260:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2260_1b0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f2260_1a
    mov	#0,r0
    bra	.LFUN_8c1f2260_22c
    nop
.LFUN_8c1f2260_1a:
    mov.l	.LFUN_8c1f2260_1b4,r3
    mov.l	.LFUN_8c1f2260_1b8,r2
    mov.l	@r2,r1
    add	#-1,r1
    mov.l	r1,@r3
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_1bc,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_46
    mov.l	.LFUN_8c1f2260_1c0,r7
    mov.l	.LFUN_8c1f2260_1c4,r2
    mov.l	@r2,r1
    mov.w	.LFUN_8c1f2260_1a4,r3
    and	r3,r1
    mov.l	r1,@r7
    mov.l	@r2,r1
    swap.w	r1,r1
    exts.w	r1,r1
    and	r3,r1
    mov.l	r1,@(4,r7)
.LFUN_8c1f2260_46:
    mov.l	.LFUN_8c1f2260_1bc,r1
    mov	#0,r6
    mov.l	r6,@r1
    mov.l	.LFUN_8c1f2260_1c8,r7
    mov.l	@r7,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_68
    mov.l	.LFUN_8c1f2260_1cc,r2
    mov.l	.LFUN_8c1f2260_1d0,r1
    mov.l	@r1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_1d4,r3
    mov.l	@r3,r1
    mov	#-9,r2
    and	r2,r1
    mov.l	r1,@r3
    mov.l	r6,@r7
.LFUN_8c1f2260_68:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1a6,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_160
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1a8,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_96
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(28,r2),r1
    add	#1,r1
    mov.l	r1,@(28,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_96
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-2,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_96:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1aa,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_bc
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(32,r2),r1
    add	#1,r1
    mov.l	r1,@(32,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_bc
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-3,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_bc:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1ac,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_e2
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(36,r2),r1
    add	#1,r1
    mov.l	r1,@(36,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_e2
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-4,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_e2:
    mov.l	.LFUN_8c1f2260_1d8,r7
    mov.l	@r7,r2
    mov.w	.LFUN_8c1f2260_1ae,r1
    tst	r1,r2
    bt	.LFUN_8c1f2260_108
    mov.l	.LFUN_8c1f2260_1dc,r2
    mov.l	@(40,r2),r1
    add	#1,r1
    mov.l	r1,@(40,r2)
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_108
    mov.l	@(8,r2),r6
    mov.l	@r7,r7
    mov	#1,r4
    mov	#-5,r5
    jsr	@r1
    nop
.LFUN_8c1f2260_108:
    mov.l	.LFUN_8c1f2260_1d8,r2
    mov.w	.LFUN_8c1f2260_1a6,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_1e4,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2260_1e8,r1
    jsr	@r1
    nop
    mov	r0,r10
    cmp/pz	r10
    bf	.LFUN_8c1f2260_140
    mov.l	.LFUN_8c1f2260_1ec,r1
    jsr	@r1
    nop
.LFUN_8c1f2260_126:
    bra	.LFUN_8c1f2260_22a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f2260_140:
    mov.l	.LFUN_8c1f2260_1e0,r1
    mov.l	@r1,r2
    tst	r2,r2
    bt	.LFUN_8c1f2260_126
    mov.l	.LFUN_8c1f2260_1dc,r1
    mov.l	@(8,r1),r6
    mov	#1,r4
    mov	#-6,r5
    mov	r10,r7
    jsr	@r2
    nop
    bra	.LFUN_8c1f2260_22a
    nop
    nop
    nop
    nop
.LFUN_8c1f2260_160:
    mov.l	.LFUN_8c1f2260_1e8,r1
    jsr	@r1
    nop
    mov	r0,r10
    cmp/pz	r10
    bf	.LFUN_8c1f2260_200
    mov.l	.LFUN_8c1f2260_1f0,r1
    mov	#0,r9
    mov.l	r9,@r1
    mov.l	.LFUN_8c1f2260_1dc,r8
    mov.l	.LFUN_8c1f2260_1f4,r1
    mov.l	@r1,r1
    mov	r1,r0
    add	r1,r0
    mov	r8,r1
    add	#52,r1
    mov.w	r9,@(r0,r1)
    mov	r8,r3
    add	#44,r3
    mov.l	.LFUN_8c1f2260_1f8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2260_1a4,r2
    and	r2,r1
    mov.w	r1,@(r0,r3)
    mov.l	.LFUN_8c1f2260_1ec,r1
    jsr	@r1
    nop
    mov.l	@r8,r1
    add	#1,r1
    mov.l	r1,@r8
    mov.l	.LFUN_8c1f2260_1fc,r1
    mov.l	r9,@r1
    bra	.LFUN_8c1f2260_22a
    nop
.LFUN_8c1f2260_1a4:
    .short	0x03ff
.LFUN_8c1f2260_1a6:
    .short	0x0f00
.LFUN_8c1f2260_1a8:
    .short	0x0800
.LFUN_8c1f2260_1aa:
    .short	0x0400
.LFUN_8c1f2260_1ac:
    .short	0x0200
.LFUN_8c1f2260_1ae:
    .short	0x0100
.LFUN_8c1f2260_1b0:
    .long	_DAT_8c30dd80
.LFUN_8c1f2260_1b4:
    .long	_DAT_8c30dcd0
.LFUN_8c1f2260_1b8:
    .long	_DAT_8c30dcd4
.LFUN_8c1f2260_1bc:
    .long	_DAT_8c30dd60
.LFUN_8c1f2260_1c0:
    .long	_DAT_8c30dd58
.LFUN_8c1f2260_1c4:
    .long	0xa05f80c4
.LFUN_8c1f2260_1c8:
    .long	_DAT_8c30dd60+8
.LFUN_8c1f2260_1cc:
    .long	0xa05f8040
.LFUN_8c1f2260_1d0:
    .long	_DAT_8c30dd60+20
.LFUN_8c1f2260_1d4:
    .long	0xa05f80e8
.LFUN_8c1f2260_1d8:
    .long	0xa05f6908
.LFUN_8c1f2260_1dc:
    .long	_DAT_8c30dc94
.LFUN_8c1f2260_1e0:
    .long	_DAT_8c30dd60+4
.LFUN_8c1f2260_1e4:
    .long	FUN_8c1f25a0
.LFUN_8c1f2260_1e8:
    .long	FUN_8c1f4680
.LFUN_8c1f2260_1ec:
    .long	FUN_8c1f1f60
.LFUN_8c1f2260_1f0:
    .long	_DAT_8c30dc88
.LFUN_8c1f2260_1f4:
    .long	_DAT_8c30dccc
.LFUN_8c1f2260_1f8:
    .long	0xa05f810c
.LFUN_8c1f2260_1fc:
    .long	_DAT_8c30dc8c
.LFUN_8c1f2260_200:
    mov.l	.LFUN_8c1f2260_23c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f2260_240,r3
    mov.l	@(16,r3),r1
    add	#1,r1
    mov.l	r1,@(16,r3)
    mov.l	.LFUN_8c1f2260_244,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f2260_248,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f2260_22a
    mov.l	@(8,r3),r6
    mov	#1,r4
    mov	#-7,r5
    mov	r10,r7
    jsr	@r1
    nop
.LFUN_8c1f2260_22a:
    mov	r10,r0
.LFUN_8c1f2260_22c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2260_23c:
    .long	FUN_8c1f25a0
.LFUN_8c1f2260_240:
    .long	_DAT_8c30dc94
.LFUN_8c1f2260_244:
    .long	_DAT_8c30dc8c
.LFUN_8c1f2260_248:
    .long	_DAT_8c30dd60+4
    .balign 32
    .size FUN_8c1f2260,.-FUN_8c1f2260
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f24c0,"ax",@progbits
    .align 5
    .global FUN_8c1f24c0
    .type FUN_8c1f24c0,@function
FUN_8c1f24c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f24c0_b8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f24c0_b4,r0
    mov.b	@(r0,r1),r1
    extu.b	r1,r11
    mov	#0,r10
    mov.l	.LFUN_8c1f24c0_bc,r13
    mov.l	.LFUN_8c1f24c0_c0,r12
.LFUN_8c1f24c0_22:
    neg	r10,r1
    mov	r11,r0
    shad	r1,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f24c0_94
    mov.l	.LFUN_8c1f24c0_c4,r1
    mov	r1,r0
    mov.b	@(r0,r10),r8
    extu.b	r8,r8
    mov	r8,r4
    mov.l	.LFUN_8c1f24c0_c8,r1
    jsr	@r1
    nop
    mov	r0,r9
    mov	r8,r4
    jsr	@r13
    nop
    mov	r0,r1
    mov.l	.LFUN_8c1f24c0_cc,r3
    mov	r3,r0
    mov.b	@(r0,r10),r2
    mov	r12,r0
    mov.b	r2,@(r0,r10)
    mov.l	@r1,r0
    and	#128,r0
    tst	r0,r0
    bt	.LFUN_8c1f24c0_94
    mov	r9,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f24c0_94
    mov	r9,r1
    add	#4,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c1f24c0_94
    mov.l	@(8,r9),r1
    add	#8,r1
    mov.b	@r1,r0
    mov	#4,r7
    and	r0,r7
    mov	r3,r0
    mov.b	r7,@(r0,r10)
    mov	r7,r1
    xor	r2,r1
    extu.b	r1,r1
    tst	r7,r7
    bf	.LFUN_8c1f24c0_94
    tst	r1,r1
    bt	.LFUN_8c1f24c0_94
    mov	r10,r0
    add	#1,r0
    bra	.LFUN_8c1f24c0_9e
    nop
.LFUN_8c1f24c0_94:
    add	#1,r10
    mov	#3,r1
    cmp/gt	r1,r10
    bf	.LFUN_8c1f24c0_22
    mov	#0,r0
.LFUN_8c1f24c0_9e:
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
.LFUN_8c1f24c0_b4:
    .short	0x0fb0
    nop
.LFUN_8c1f24c0_b8:
    .long	_DAT_8c30e3c4
.LFUN_8c1f24c0_bc:
    .long	FUN_8c1f2860_jp
.LFUN_8c1f24c0_c0:
    .long	_DAT_8c30da44
.LFUN_8c1f24c0_c4:
    .long	_DAT_8c23c560+4
.LFUN_8c1f24c0_c8:
    .long	_kdGetDevice
.LFUN_8c1f24c0_cc:
    .long	_DAT_8c30dc90
    .balign 32
    .size FUN_8c1f24c0,.-FUN_8c1f24c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f25a0,"ax",@progbits
    .align 5
    .global FUN_8c1f25a0
    .type FUN_8c1f25a0,@function
FUN_8c1f25a0:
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
    stc	sr,r0
    and	#240,r0
    shlr2	r0
    shlr2	r0
    mov.l	r0,@(4,r14)
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1f25a0_1a8,r1
    jsr	@r1
    nop
    mov.l	r0,@r14
    cmp/eq	#-2,r0
    bf	.LFUN_8c1f25a0_4e
    mov.l	.LFUN_8c1f25a0_1ac,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f25a0_1a0,r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    stc	sr,r1
    mov.w	.LFUN_8c1f25a0_1a2,r2
    and	r2,r1
    mov.l	@(4,r14),r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
    bra	.LFUN_8c1f25a0_186
    nop
.LFUN_8c1f25a0_4e:
    mov.l	@r14,r0
    cmp/pz	r0
    bt	.LFUN_8c1f25a0_58
    bra	.LFUN_8c1f25a0_160
    nop
.LFUN_8c1f25a0_58:
    mov.l	.LFUN_8c1f25a0_1b0,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f25a0_1b4,r2
    mov.l	.LFUN_8c1f25a0_1b8,r1
    mov.l	@r1,r1
    mov	r1,r0
    add	r1,r0
    mov	r2,r6
    add	#48,r6
    mov.l	.LFUN_8c1f25a0_1bc,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f25a0_1a4,r7
    and	r7,r3
    add	#52,r2
    mov.w	@(r0,r2),r2
    extu.w	r2,r2
    add	#-48,r1
    mov.l	@r1,r1
    and	r7,r1
    mul.l	r1,r2
    sts	macl,r1
    add	r1,r3
    mov.w	r3,@(r0,r6)
    mov.l	.LFUN_8c1f25a0_1c0,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f25a0_1c4,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f25a0_1c8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f25a0_ec
    mov.l	.LFUN_8c1f25a0_1cc,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f25a0_ae
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f25a0_b8
.LFUN_8c1f25a0_ae:
    mov.l	.LFUN_8c1f25a0_1d0,r8
    mov.l	.LFUN_8c1f25a0_1d4,r1
    jsr	@r1
    nop
    mov.l	r0,@r8
.LFUN_8c1f25a0_b8:
    mov.l	.LFUN_8c1f25a0_1ac,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f25a0_1a6,r0
    mov.l	@(r0,r1),r7
    tst	r7,r7
    bt	.LFUN_8c1f25a0_ec
    mov.l	.LFUN_8c1f25a0_1d0,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c1f25a0_ec
    mov.l	.LFUN_8c1f25a0_1d8,r3
    mov.l	.LFUN_8c1f25a0_1dc,r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	r7,@r2
    mov.l	.LFUN_8c1f25a0_1e0,r1
    mov.l	@r1,r0
    or	#8,r0
    mov.l	r0,@r1
    mov.l	.LFUN_8c1f25a0_1e4,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c1f25a0_1e8,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
.LFUN_8c1f25a0_ec:
    mov.l	.LFUN_8c1f25a0_1ec,r11
    mov	#0,r13
.LFUN_8c1f25a0_f0:
    mov.l	@(8,r11),r1
    tst	r1,r1
    bt	.LFUN_8c1f25a0_12c
    mov.l	@(4,r11),r5
    mov.l	@r11,r4
    mov.l	.LFUN_8c1f25a0_1f0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f25a0_12c
    mov.l	@(8,r11),r10
    mov	#0,r1
    mov.l	r1,@(8,r11)
    mov.l	@r11,r8
    mov.l	@(4,r11),r9
    mov	r8,r4
    mov.l	.LFUN_8c1f25a0_1f4,r1
    jsr	@r1
    nop
    mov	r0,r12
    mov.l	@r11,r4
    mov.l	.LFUN_8c1f25a0_1f8,r1
    jsr	@r1
    nop
    mov	r8,r4
    mov	r9,r5
    mov	r12,r6
    mov	r0,r7
    jsr	@r10
    nop
.LFUN_8c1f25a0_12c:
    add	#1,r13
    add	#12,r11
    mov	#47,r1
    cmp/gt	r1,r13
    bf	.LFUN_8c1f25a0_f0
    mov.l	.LFUN_8c1f25a0_1ac,r1
    mov.l	@r1,r2
    mov.w	.LFUN_8c1f25a0_1a0,r0
    mov	#0,r1
    mov.l	r1,@(r0,r2)
    mov.l	.LFUN_8c1f25a0_1b8,r1
    mov.l	@r1,r0
    xor	#1,r0
    mov.l	r0,@r1
    mov.l	.LFUN_8c1f25a0_1b4,r2
    mov.l	@(4,r2),r1
    add	#1,r1
    mov.l	r1,@(4,r2)
    bra	.LFUN_8c1f25a0_176
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f25a0_160:
    mov.l	.LFUN_8c1f25a0_1fc,r1
    mov.l	@r1,r2
    tst	r2,r2
    bt	.LFUN_8c1f25a0_176
    mov.l	.LFUN_8c1f25a0_1b4,r1
    mov.l	@(8,r1),r6
    mov	#2,r4
    mov	#-8,r5
    mov.l	@r14,r7
    jsr	@r2
    nop
.LFUN_8c1f25a0_176:
    stc	sr,r1
    mov.w	.LFUN_8c1f25a0_1a2,r2
    and	r2,r1
    mov.l	@(4,r14),r2
    shll2	r2
    shll2	r2
    or	r2,r1
    ldc	r1,sr
.LFUN_8c1f25a0_186:
    mov.l	@r14,r0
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
.LFUN_8c1f25a0_1a0:
    .short	0x10e8
.LFUN_8c1f25a0_1a2:
    .short	0xff0f
.LFUN_8c1f25a0_1a4:
    .short	0x03ff
.LFUN_8c1f25a0_1a6:
    .short	0x0fbc
.LFUN_8c1f25a0_1a8:
    .long	FUN_8c1f4860
.LFUN_8c1f25a0_1ac:
    .long	_DAT_8c30e3c4
.LFUN_8c1f25a0_1b0:
    .long	FUN_8c1f4920
.LFUN_8c1f25a0_1b4:
    .long	_DAT_8c30dc94
.LFUN_8c1f25a0_1b8:
    .long	_DAT_8c30dccc
.LFUN_8c1f25a0_1bc:
    .long	0xa05f810c
.LFUN_8c1f25a0_1c0:
    .long	FUN_8c1f1f60
.LFUN_8c1f25a0_1c4:
    .long	FUN_8c1f48e0
.LFUN_8c1f25a0_1c8:
    .long	FUN_8c1f4f40
.LFUN_8c1f25a0_1cc:
    .long	_DAT_8c30dd7c
.LFUN_8c1f25a0_1d0:
    .long	_DAT_8c30dd60
.LFUN_8c1f25a0_1d4:
    .long	FUN_8c1f24c0
.LFUN_8c1f25a0_1d8:
    .long	_DAT_8c30dd60+20
.LFUN_8c1f25a0_1dc:
    .long	0xa05f8040
.LFUN_8c1f25a0_1e0:
    .long	0xa05f80e8
.LFUN_8c1f25a0_1e4:
    .long	_DAT_8c30dd60+8
.LFUN_8c1f25a0_1e8:
    .long	_DAT_8c30d7ec
.LFUN_8c1f25a0_1ec:
    .long	_DAT_8c30d7f0
.LFUN_8c1f25a0_1f0:
    .long	FUN_8c1f28a0_jp
.LFUN_8c1f25a0_1f4:
    .long	_kdGetDevice
.LFUN_8c1f25a0_1f8:
    .long	FUN_8c1f2860_jp
.LFUN_8c1f25a0_1fc:
    .long	_DAT_8c30dd60+4
    .size FUN_8c1f25a0,.-FUN_8c1f25a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f28c0,"ax",@progbits
    .align 5
    .global FUN_8c1f28c0
    .type FUN_8c1f28c0,@function
FUN_8c1f28c0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f28c0_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f28c0_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f28c0_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f28c0_22
    mov.l	.LFUN_8c1f28c0_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f28c0_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f28c0_30:
    .short	0x10e8
    nop
.LFUN_8c1f28c0_34:
    .long	FUN_8c1f6260
.LFUN_8c1f28c0_38:
    .long	_DAT_8c30e3c4
.LFUN_8c1f28c0_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f28c0,.-FUN_8c1f28c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2900_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2900_jp
    .type FUN_8c1f2900_jp,@function
FUN_8c1f2900_jp:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2900_jp_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2900_jp_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2900_jp_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2900_jp_22
    mov.l	.LFUN_8c1f2900_jp_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2900_jp_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2900_jp_30:
    .short	0x10e8
    nop
.LFUN_8c1f2900_jp_34:
    .long	FUN_8c1f64a0
.LFUN_8c1f2900_jp_38:
    .long	_DAT_8c30e3c4
.LFUN_8c1f2900_jp_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2900_jp,.-FUN_8c1f2900_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2940_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2940_jp
    .type FUN_8c1f2940_jp,@function
FUN_8c1f2940_jp:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2940_jp_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2940_jp_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2940_jp_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2940_jp_22
    mov.l	.LFUN_8c1f2940_jp_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2940_jp_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2940_jp_30:
    .short	0x10e8
    nop
.LFUN_8c1f2940_jp_34:
    .long	FUN_8c1f63e0
.LFUN_8c1f2940_jp_38:
    .long	_DAT_8c30e3c4
.LFUN_8c1f2940_jp_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2940_jp,.-FUN_8c1f2940_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2980_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2980_jp
    .type FUN_8c1f2980_jp,@function
FUN_8c1f2980_jp:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2980_jp_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2980_jp_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2980_jp_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2980_jp_22
    mov.l	.LFUN_8c1f2980_jp_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2980_jp_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2980_jp_30:
    .short	0x10e8
    nop
.LFUN_8c1f2980_jp_34:
    .long	FUN_8c1f6320
.LFUN_8c1f2980_jp_38:
    .long	_DAT_8c30e3c4
.LFUN_8c1f2980_jp_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2980_jp,.-FUN_8c1f2980_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f29c0_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f29c0_jp
    .type FUN_8c1f29c0_jp,@function
FUN_8c1f29c0_jp:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f29c0_jp_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f29c0_jp_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f29c0_jp_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f29c0_jp_22
    mov.l	.LFUN_8c1f29c0_jp_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f29c0_jp_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f29c0_jp_30:
    .short	0x10e8
    nop
.LFUN_8c1f29c0_jp_34:
    .long	FUN_8c1f61a0
.LFUN_8c1f29c0_jp_38:
    .long	_DAT_8c30e3c4
.LFUN_8c1f29c0_jp_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f29c0_jp,.-FUN_8c1f29c0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2a00_jp,"ax",@progbits
    .align 5
    .global FUN_8c1f2a00_jp
    .type FUN_8c1f2a00_jp,@function
FUN_8c1f2a00_jp:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f2a00_jp_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2a00_jp_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2a00_jp_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2a00_jp_22
    mov.l	.LFUN_8c1f2a00_jp_3c,r1
    jsr	@r1
    nop
.LFUN_8c1f2a00_jp_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2a00_jp_30:
    .short	0x10e8
    nop
.LFUN_8c1f2a00_jp_34:
    .long	FUN_8c1f6560
.LFUN_8c1f2a00_jp_38:
    .long	_DAT_8c30e3c4
.LFUN_8c1f2a00_jp_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c1f2a00_jp,.-FUN_8c1f2a00_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c207dc0_jp,"ax",@progbits
    .align 5
    .global FUN_8c207dc0_jp
    .type FUN_8c207dc0_jp,@function
FUN_8c207dc0_jp:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207dc0_jp_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207dc0_jp_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207dc0_jp_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207dc0_jp_22
    mov.l	.LFUN_8c207dc0_jp_3c,r1
    jsr	@r1
    nop
.LFUN_8c207dc0_jp_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207dc0_jp_30:
    .short	0x10e8
    nop
.LFUN_8c207dc0_jp_34:
    .long	FUN_8c208200
.LFUN_8c207dc0_jp_38:
    .long	_DAT_8c30e3c4
.LFUN_8c207dc0_jp_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c207dc0_jp,.-FUN_8c207dc0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c207ec0_jp,"ax",@progbits
    .align 5
    .global FUN_8c207ec0_jp
    .type FUN_8c207ec0_jp,@function
FUN_8c207ec0_jp:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207ec0_jp_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207ec0_jp_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207ec0_jp_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207ec0_jp_22
    mov.l	.LFUN_8c207ec0_jp_3c,r1
    jsr	@r1
    nop
.LFUN_8c207ec0_jp_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207ec0_jp_30:
    .short	0x10e8
    nop
.LFUN_8c207ec0_jp_34:
    .long	FUN_8c2082c0
.LFUN_8c207ec0_jp_38:
    .long	_DAT_8c30e3c4
.LFUN_8c207ec0_jp_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c207ec0_jp,.-FUN_8c207ec0_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2a40,"ax",@progbits
    .align 5
    .global FUN_8c1f2a40
    .type FUN_8c1f2a40,@function
FUN_8c1f2a40:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    add	#-4,r15
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f2a40_3c,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2a40_40,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2a40_38,r0
    add	#4,r15
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2a40_2a
    mov.l	.LFUN_8c1f2a40_44,r1
    jsr	@r1
    nop
.LFUN_8c1f2a40_2a:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2a40_38:
    .short	0x10e8
    nop
.LFUN_8c1f2a40_3c:
    .long	FUN_8c1f6620
.LFUN_8c1f2a40_40:
    .long	_DAT_8c30e3c4
.LFUN_8c1f2a40_44:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f2a40,.-FUN_8c1f2a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2aa0,"ax",@progbits
    .align 5
    .global FUN_8c1f2aa0
    .type FUN_8c1f2aa0,@function
FUN_8c1f2aa0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    mov.l	@(16,r14),r2
    mov.l	@(20,r14),r3
    add	#-12,r15
    mov.l	r1,@r15
    mov.l	r2,@(4,r15)
    mov.l	r3,@(8,r15)
    mov.l	.LFUN_8c1f2aa0_44,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f2aa0_48,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f2aa0_40,r0
    add	#12,r15
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f2aa0_32
    mov.l	.LFUN_8c1f2aa0_4c,r1
    jsr	@r1
    nop
.LFUN_8c1f2aa0_32:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f2aa0_40:
    .short	0x10e8
    nop
.LFUN_8c1f2aa0_44:
    .long	FUN_8c1f66e0
.LFUN_8c1f2aa0_48:
    .long	_DAT_8c30e3c4
.LFUN_8c1f2aa0_4c:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c1f2aa0,.-FUN_8c1f2aa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2ee0,"ax",@progbits
    .align 5
    .global FUN_8c1f2ee0
    .type FUN_8c1f2ee0,@function
FUN_8c1f2ee0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f2ee0_90,r1
    mov	r5,r4
    mov	#4,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2ee0_80
    mov	r0,r2
    mov.b	@r2+,r1
    extu.b	r1,r1
    add	#1,r1
    mov.w	r1,@r8
    mov	r8,r3
    add	#2,r3
    mov.b	@r2,r1
    extu.b	r1,r1
    add	#1,r1
    mov	#32,r2
    mul.l	r2,r1
    sts	macl,r1
    mov.w	r1,@r3
    mov	r8,r2
    add	#4,r2
    mov	r0,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shlr2	r1
    shlr2	r1
    mov.w	r1,@r2
    mov	r8,r7
    add	#6,r7
    mov	r0,r3
    add	#3,r3
    mov.b	@r3,r1
    extu.b	r1,r1
    mov	#-6,r2
    mov	r1,r0
    shld	r2,r0
    and	#3,r0
    mov.b	r0,@r7
    add	#1,r7
    mov.b	@r3,r1
    extu.b	r1,r1
    mov	#-5,r2
    mov	r1,r0
    shld	r2,r0
    and	#1,r0
    mov.b	r0,@r7
    mov	#0,r0
    bra	.LFUN_8c1f2ee0_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f2ee0_80:
    mov	#-1,r0
.LFUN_8c1f2ee0_82:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f2ee0_90:
    .long	FUN_8c1f2d00
    .balign 32
    .size FUN_8c1f2ee0,.-FUN_8c1f2ee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2f80,"ax",@progbits
    .align 5
    .global FUN_8c1f2f80
    .type FUN_8c1f2f80,@function
FUN_8c1f2f80:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f2f80_50,r1
    mov	r5,r4
    mov	#8,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2f80_40
    mov	r0,r3
    mov.b	@r3+,r1
    mov.b	r1,@r8
    mov	r8,r2
    add	#1,r2
    mov.b	@r3,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r0,r1
    add	#2,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    add	#1,r2
    mov	r0,r1
    add	#3,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov	#0,r0
    bra	.LFUN_8c1f2f80_42
    nop
.LFUN_8c1f2f80_40:
    mov	#-1,r0
.LFUN_8c1f2f80_42:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f2f80_50:
    .long	FUN_8c1f2d00
    .balign 32
    .size FUN_8c1f2f80,.-FUN_8c1f2f80
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f2fe0,"ax",@progbits
    .align 5
    .global FUN_8c1f2fe0
    .type FUN_8c1f2fe0,@function
FUN_8c1f2fe0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	.LFUN_8c1f2fe0_70,r1
    mov	r5,r4
    mov	#32,r5
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f2fe0_60
    mov	r0,r1
    mov.b	@r1+,r2
    shll16	r2
    shll8	r2
    mov.b	@r1,r1
    extu.b	r1,r1
    shll16	r1
    or	r1,r2
    mov	r0,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    shll8	r1
    or	r1,r2
    mov	r0,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    or	r1,r2
    mov.l	r2,@r8
    mov	#0,r0
    bra	.LFUN_8c1f2fe0_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f2fe0_60:
    mov	#-1,r0
.LFUN_8c1f2fe0_62:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f2fe0_70:
    .long	FUN_8c1f2d00
    .balign 32
    .size FUN_8c1f2fe0,.-FUN_8c1f2fe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3060,"ax",@progbits
    .align 5
    .global FUN_8c1f3060
    .type FUN_8c1f3060,@function
FUN_8c1f3060:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r4
    mov.w	.LFUN_8c1f3060_38,r5
    mov.l	.LFUN_8c1f3060_3c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c1f3060_2a
    mov.b	@r0+,r1
    extu.b	r1,r1
    mov.l	r1,@r8
    mov.b	@r0,r1
    extu.b	r1,r1
    mov.l	r1,@(4,r8)
    mov	#0,r0
    bra	.LFUN_8c1f3060_2c
    nop
.LFUN_8c1f3060_2a:
    mov	#-1,r0
.LFUN_8c1f3060_2c:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f3060_38:
    .short	0x0100
    nop
.LFUN_8c1f3060_3c:
    .long	FUN_8c1f2d00
    .size FUN_8c1f3060,.-FUN_8c1f3060
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f30a0,"ax",@progbits
    .align 5
    .global FUN_8c1f30a0
    .type FUN_8c1f30a0,@function
FUN_8c1f30a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r2
    mov	r5,r4
    mov	#9,r1
    cmp/hi	r1,r2
    bf	.LFUN_8c1f30a0_14
    bra	.LFUN_8c1f30a0_180
    nop
.LFUN_8c1f30a0_14:
    mova	.LFUN_8c1f30a0_20,r0
    add	r2,r2
    mov.w	@(r0,r2),r1
    braf	r1
    nop
    nop
.LFUN_8c1f30a0_20:
    .long	0x002200e2
    .long	0x00820042
    .long	0x00c20062
    .long	0x010200a2
    .long	0x01420122
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd154
    .long	0xa09e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd14d
    .long	0xa08e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd146
    .long	0xa07e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd13f
    .long	0xa06e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd138
    .long	0xa05e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd131
    .long	0xa04e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd12a
    .long	0xa03e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd123
    .long	0xa02e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd11c
    .long	0xa01e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd115
    .long	0xa00e0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c1f30a0_180:
    mov	#-1,r0
    bra	.LFUN_8c1f30a0_188
    nop
.LFUN_8c1f30a0_186:
    mov	#0,r0
.LFUN_8c1f30a0_188:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f30a0_194:
    .long	FUN_8c1f4d40
.LFUN_8c1f30a0_198:
    .long	FUN_8c1f4ca0
.LFUN_8c1f30a0_19c:
    .long	FUN_8c1f4e40
.LFUN_8c1f30a0_1a0:
    .long	FUN_8c1f4d80
.LFUN_8c1f30a0_1a4:
    .long	FUN_8c1f4e00
.LFUN_8c1f30a0_1a8:
    .long	FUN_8c1f4ce0
.LFUN_8c1f30a0_1ac:
    .long	FUN_8c1f4e80
.LFUN_8c1f30a0_1b0:
    .long	FUN_8c1f4ee0
.LFUN_8c1f30a0_1b4:
    .long	FUN_8c1f4f20
.LFUN_8c1f30a0_1b8:
    .long	FUN_8c1f4f60
    .balign 32
    .size FUN_8c1f30a0,.-FUN_8c1f30a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3260,"ax",@progbits
    .align 5
    .global FUN_8c1f3260
    .type FUN_8c1f3260,@function
FUN_8c1f3260:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#9,r1
    cmp/hi	r1,r4
    bf	.LFUN_8c1f3260_10
    bra	.LFUN_8c1f3260_180
    nop
.LFUN_8c1f3260_10:
    mova	.LFUN_8c1f3260_1c,r0
    add	r4,r4
    mov.w	@(r0,r4),r1
    braf	r1
    nop
    nop
.LFUN_8c1f3260_1c:
    .long	0x002600e6
    .long	0x00860046
    .long	0x00c60066
    .long	0x010600a6
    .long	0x01460126
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd152
    .long	0xa09c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd14b
    .long	0xa08c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd144
    .long	0xa07c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd13d
    .long	0xa06c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd136
    .long	0xa05c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd12f
    .long	0xa04c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd128
    .long	0xa03c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd121
    .long	0xa02c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd11a
    .long	0xa01c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x410bd113
    .long	0xa00c0009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c1f3260_180:
    mov	#-1,r0
.LFUN_8c1f3260_182:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f3260_18c:
    .long	FUN_8c1f4d60
.LFUN_8c1f3260_190:
    .long	FUN_8c1f4cc0
.LFUN_8c1f3260_194:
    .long	FUN_8c1f4e60
.LFUN_8c1f3260_198:
    .long	FUN_8c1f4da0
.LFUN_8c1f3260_19c:
    .long	FUN_8c1f4e20
.LFUN_8c1f3260_1a0:
    .long	FUN_8c1f4d20
.LFUN_8c1f3260_1a4:
    .long	FUN_8c1f4ea0
.LFUN_8c1f3260_1a8:
    .long	FUN_8c1f4f00
.LFUN_8c1f3260_1ac:
    .long	FUN_8c1f4f40
.LFUN_8c1f3260_1b0:
    .long	FUN_8c1f4f80
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3260_1d0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f3260_1d0:
    .long	_DAT_8c30dc94
    .balign 32
    .size FUN_8c1f3260,.-FUN_8c1f3260
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f3440,"ax",@progbits
    .align 5
    .global FUN_8c1f3440
    .type FUN_8c1f3440,@function
FUN_8c1f3440:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f3440_18,r2
    mov.l	@r2,r1
    mov.l	r1,@r4
    mov.l	@(4,r2),r1
    mov.l	r1,@r5
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1f3440_18:
    .long	_DAT_8c30dd58
    .balign 32
    .size FUN_8c1f3440,.-FUN_8c1f3440
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f4020,"ax",@progbits
    .align 5
    .global FUN_8c1f4020
    .type FUN_8c1f4020,@function
FUN_8c1f4020:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4020_74,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c1f4020_78,r1
    mov	r14,r4
    mov	r8,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.LFUN_8c1f4020_60
    mov.l	@r8,r0
    cmp/eq	#14,r0
    bf	.LFUN_8c1f4020_60
    mov.w	@r14,r1
    mov	r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#2,r1
    mov.w	@r1,r2
    mov.w	.LFUN_8c1f4020_70,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#4,r1
    mov.w	@r1,r1
    mov	r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#6,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f4020_60
    mov	r14,r1
    add	#7,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f4020_60
    mov	#1,r0
    bra	.LFUN_8c1f4020_62
    nop
.LFUN_8c1f4020_60:
    mov	#0,r0
.LFUN_8c1f4020_62:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4020_70:
    .short	0x00c0
    nop
.LFUN_8c1f4020_74:
    .long	FUN_8c1f2860_jp
.LFUN_8c1f4020_78:
    .long	FUN_8c1f2ee0
    .balign 32
    .size FUN_8c1f4020,.-FUN_8c1f4020
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f7460,"ax",@progbits
    .align 5
    .global FUN_8c1f7460
    .type FUN_8c1f7460,@function
FUN_8c1f7460:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r6,r0
    mov.l	@(8,r5),r6
    add	#8,r6
    mov	r6,r2
    mov.b	@r2+,r1
    extu.b	r1,r7
    mov.b	@r2,r1
    extu.b	r1,r1
    shll8	r1
    mov.l	.LFUN_8c1f7460_174,r2
    or	r2,r1
    or	r1,r7
    mov	r6,r1
    add	#3,r1
    mov.l	.LFUN_8c1f7460_178,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_8c1f7460_3c
    mov.l	.LFUN_8c1f7460_17c,r1
    and	r1,r7
    mov.l	.LFUN_8c1f7460_180,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f7460_66
    nop
.LFUN_8c1f7460_3c:
    mov	r6,r1
    add	#3,r1
    mov.l	.LFUN_8c1f7460_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c1f7460_5a
    mov.l	.LFUN_8c1f7460_188,r1
    or	r1,r7
    mov.l	.LFUN_8c1f7460_180,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f7460_66
    nop
.LFUN_8c1f7460_5a:
    mov.l	.LFUN_8c1f7460_180,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f7460_66
    mov.l	.LFUN_8c1f7460_17c,r1
    and	r1,r7
.LFUN_8c1f7460_66:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_8c1f7460_178,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_8c1f7460_86
    mov.l	.LFUN_8c1f7460_18c,r1
    and	r1,r7
    mov.l	.LFUN_8c1f7460_190,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f7460_b0
    nop
.LFUN_8c1f7460_86:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_8c1f7460_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c1f7460_a4
    mov.l	.LFUN_8c1f7460_194,r1
    or	r1,r7
    mov.l	.LFUN_8c1f7460_190,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_8c1f7460_b0
    nop
.LFUN_8c1f7460_a4:
    mov.l	.LFUN_8c1f7460_190,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f7460_b0
    mov.l	.LFUN_8c1f7460_18c,r1
    and	r1,r7
.LFUN_8c1f7460_b0:
    mov.l	.LFUN_8c1f7460_198,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f7460_ba
    not	r7,r7
.LFUN_8c1f7460_ba:
    mov.l	r7,@(8,r4)
    mov	r4,r3
    add	#24,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f7460_194,r1
    tst	r1,r2
    bt	.LFUN_8c1f7460_d4
    mov	r6,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_8c1f7460_d6
    nop
.LFUN_8c1f7460_d4:
    mov	#0,r1
.LFUN_8c1f7460_d6:
    mov.w	r1,@r3
    mov	r4,r3
    add	#26,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f7460_188,r1
    tst	r1,r2
    bt	.LFUN_8c1f7460_f0
    mov	r6,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_8c1f7460_f2
    nop
.LFUN_8c1f7460_f0:
    mov	#0,r1
.LFUN_8c1f7460_f2:
    mov.w	r1,@r3
    mov	r4,r3
    add	#28,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f7460_19c,r1
    tst	r1,r2
    bt	.LFUN_8c1f7460_10e
    mov	r6,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f7460_110
    nop
.LFUN_8c1f7460_10e:
    mov	#0,r1
.LFUN_8c1f7460_110:
    mov.w	r1,@r3
    mov	r4,r3
    add	#30,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f7460_1a0,r1
    tst	r1,r2
    bt	.LFUN_8c1f7460_12c
    mov	r6,r1
    add	#5,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f7460_12e
    nop
.LFUN_8c1f7460_12c:
    mov	#0,r1
.LFUN_8c1f7460_12e:
    mov.w	r1,@r3
    mov	r4,r3
    add	#32,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f7460_1a4,r1
    tst	r1,r2
    bt	.LFUN_8c1f7460_14a
    mov	r6,r1
    add	#6,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f7460_14c
    nop
.LFUN_8c1f7460_14a:
    mov	#0,r1
.LFUN_8c1f7460_14c:
    mov.w	r1,@r3
    mov	r4,r3
    add	#34,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_8c1f7460_1a8,r1
    tst	r1,r2
    bt	.LFUN_8c1f7460_168
    mov	r6,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_8c1f7460_16a
    nop
.LFUN_8c1f7460_168:
    mov	#0,r1
.LFUN_8c1f7460_16a:
    mov.w	r1,@r3
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c1f7460_174:
    .long	0xffff0000
.LFUN_8c1f7460_178:
    .long	_DAT_8c30fa09
.LFUN_8c1f7460_17c:
    .long	0xfffdffff
.LFUN_8c1f7460_180:
    .long	_DAT_8c2be2f4
.LFUN_8c1f7460_184:
    .long	_DAT_8c30fa08
.LFUN_8c1f7460_188:
    .long	0x00020000
.LFUN_8c1f7460_18c:
    .long	0xfffeffff
.LFUN_8c1f7460_190:
    .long	_DAT_8c2be30c
.LFUN_8c1f7460_194:
    .long	0x00010000
.LFUN_8c1f7460_198:
    .long	_DAT_8c30fa10
.LFUN_8c1f7460_19c:
    .long	0x00040000
.LFUN_8c1f7460_1a0:
    .long	0x00080000
.LFUN_8c1f7460_1a4:
    .long	0x00100000
.LFUN_8c1f7460_1a8:
    .long	0x00200000
    .balign 32
    .size FUN_8c1f7460,.-FUN_8c1f7460
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f7660,"ax",@progbits
    .align 5
    .global FUN_8c1f7660
    .type FUN_8c1f7660,@function
FUN_8c1f7660:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov.l	@r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f7660_2e
    mov	r14,r4
    mov.l	.LFUN_8c1f7660_80,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_8c1f7660_2e
    mov	#0,r1
    mov.l	r1,@(4,r8)
    mov.l	r1,@r8
    bra	.LFUN_8c1f7660_6e
    nop
.LFUN_8c1f7660_2e:
    mov.l	.LFUN_8c1f7660_84,r1
    mov	#5,r4
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c1f7660_60
    mov.l	.LFUN_8c1f7660_88,r1
    mov.l	@r14,r4
    jsr	@r1
    nop
    mov.l	r0,@(4,r8)
    bra	.LFUN_8c1f7660_64
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f7660_60:
    mov.l	@r14,r1
    mov.l	r1,@(4,r8)
.LFUN_8c1f7660_64:
    mov.l	@(4,r8),r1
    mov.l	r1,@r8
    mov	r9,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f7660_6e:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7660_80:
    .long	FUN_8c1f2d40
.LFUN_8c1f7660_84:
    .long	FUN_8c1f3260
.LFUN_8c1f7660_88:
    .long	FUN_8c1f7620
    .balign 32
    .size FUN_8c1f7660,.-FUN_8c1f7660
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f77e0,"ax",@progbits
    .align 5
    .global FUN_8c1f77e0
    .type FUN_8c1f77e0,@function
FUN_8c1f77e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#0,r11
    mov.l	.LFUN_8c1f77e0_128,r13
    mov.l	.LFUN_8c1f77e0_12c,r12
.LFUN_8c1f77e0_18:
    mov.l	.LFUN_8c1f77e0_130,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	.LFUN_8c1f77e0_134,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov	#52,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.LFUN_8c1f77e0_138,r1
    mov	r2,r8
    add	r1,r8
    mov.l	r9,@(48,r8)
    mov.l	@(8,r8),r1
    mov.l	r1,@(44,r8)
    mov	r8,r4
    mov	r9,r5
    mov	r10,r6
    jsr	@r13
    nop
    mov	r0,r2
    mov.l	.LFUN_8c1f77e0_13c,r1
    mov	r11,r0
    shll2	r0
    mov.l	r2,@(r0,r1)
    mov	r11,r4
    mov	#6,r5
    mov.l	.LFUN_8c1f77e0_140,r1
    jsr	@r1
    nop
    sts	fpul,r3
    mov	#6,r1
    mul.l	r1,r3
    sts	macl,r1
    cmp/eq	r1,r11
    bf	.LFUN_8c1f77e0_100
    mov.l	@r9,r0
    tst	#33,r0
    bt	.LFUN_8c1f77e0_a0
    mov	r10,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f77e0_a0
    mov	r10,r1
    add	#4,r1
    mov.b	@r1,r1
    mov	r1,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c1f77e0_a0
    mov.l	.LFUN_8c1f77e0_144,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r8,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r12
    nop
    bra	.LFUN_8c1f77e0_a8
    nop
    nop
    nop
.LFUN_8c1f77e0_a0:
    mov.l	.LFUN_8c1f77e0_148,r1
    mov	r8,r4
    jsr	@r1
    nop
.LFUN_8c1f77e0_a8:
    mov.l	@(8,r8),r7
    not	r7,r2
    mov.l	r2,@(12,r8)
    mov.l	.LFUN_8c1f77e0_14c,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c1f77e0_cc
    mov.l	@(44,r8),r1
    mov	r7,r3
    xor	r1,r3
    mov	r3,r1
    and	r7,r1
    mov.l	r1,@(16,r8)
    mov	r3,r1
    and	r2,r1
    mov.l	r1,@(20,r8)
    bra	.LFUN_8c1f77e0_106
    nop
.LFUN_8c1f77e0_cc:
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
    mov.l	r1,@(20,r8)
    bra	.LFUN_8c1f77e0_106
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f77e0_100:
    mov	r9,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
.LFUN_8c1f77e0_106:
    add	#1,r11
    mov	#23,r1
    cmp/gt	r1,r11
    bt	.LFUN_8c1f77e0_112
    bra	.LFUN_8c1f77e0_18
    nop
.LFUN_8c1f77e0_112:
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
.LFUN_8c1f77e0_128:
    .long	FUN_8c1f7700
.LFUN_8c1f77e0_12c:
    .long	FUN_8c1f7460
.LFUN_8c1f77e0_130:
    .long	_kdGetDevice
.LFUN_8c1f77e0_134:
    .long	FUN_8c1f2860_jp
.LFUN_8c1f77e0_138:
    .long	_DAT_8c30f528
.LFUN_8c1f77e0_13c:
    .long	_DAT_8c30f4c8
.LFUN_8c1f77e0_140:
    .long	___sdivsi3_i4
.LFUN_8c1f77e0_144:
    .long	FUN_8c1f7660
.LFUN_8c1f77e0_148:
    .long	FUN_8c1f73e0
.LFUN_8c1f77e0_14c:
    .long	_DAT_8c30fa10
    .balign 32
    .size FUN_8c1f77e0,.-FUN_8c1f77e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1fac20,"ax",@progbits
    .align 5
    .global FUN_8c1fac20
    .type FUN_8c1fac20,@function
FUN_8c1fac20:
    nop
    nop
    nop
    nop
    nop
    mov.l	r1,@-r15
    mov	r0,r1
    mova	.LFUN_8c1fac20_2c,r0
    mov.l	r1,@r0
    mov	#-1,r1
    shll16	r1
    shll8	r1
    add	#36,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1fac20_28,r0
    mov.l	r1,@r0
    mov.l	.LFUN_8c1fac20_34,r1
    mov.l	.LFUN_8c1fac20_2c,r0
    jmp	@r1
    nop
.LFUN_8c1fac20_28:
    .long	.LFUN_8c1fac20_3b8
.LFUN_8c1fac20_2c:
    .long	0x00000000
    .long	0xac004000
.LFUN_8c1fac20_34:
    .long	.LFUN_8c1fac20_b8
    nop
    nop
    nop
    nop
    bra	.LFUN_8c1fac20_5e
    nop
    sts.l	pr,@-r15
    mov.l	r0,@-r15
    mov.l	r4,@-r15
    mov.l	r5,@-r15
    mov.w	.LFUN_8c1fac20_7c,r4
    mov.l	.LFUN_8c1fac20_88,r0
    mov	#2,r5
    jsr	@r0
    nop
    mov.l	@r15+,r5
    mov.l	@r15+,r4
    mov.l	@r15+,r0
    lds.l	@r15+,pr
.LFUN_8c1fac20_5e:
    mov.l	r1,@-r15
    mov	r0,r1
    mova	.LFUN_8c1fac20_84,r0
    mov.l	r1,@r0
    mov	#-1,r1
    shll16	r1
    shll8	r1
    add	#40,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c1fac20_80,r0
    mov.l	r1,@r0
    mov.l	.LFUN_8c1fac20_8c,r1
    mov.l	.LFUN_8c1fac20_84,r0
    jmp	@r1
    nop
.LFUN_8c1fac20_7c:
    .short	0x0200
    nop
.LFUN_8c1fac20_80:
    .long	.LFUN_8c1fac20_3b8
.LFUN_8c1fac20_84:
    .long	0x00000000
.LFUN_8c1fac20_88:
    .long	0xac004000
.LFUN_8c1fac20_8c:
    .long	.LFUN_8c1fac20_b8
    rte
    nop
    sts.l	pr,@-r15
    mov.l	r0,@-r15
    mov.l	r4,@-r15
    mov.l	r5,@-r15
    mov.w	.LFUN_8c1fac20_b2,r4
    mov.l	.LFUN_8c1fac20_b4,r0
    mov	#3,r5
    jsr	@r0
    nop
    mov.l	@r15+,r5
    mov.l	@r15+,r4
    mov.l	@r15+,r0
    lds.l	@r15+,pr
    rte
    nop
.LFUN_8c1fac20_b2:
    .short	0x0200
.LFUN_8c1fac20_b4:
    .long	0xac004000
.LFUN_8c1fac20_b8:
    mov.l	@r15+,r1
    stc.l	ssr,@-r15
    stc.l	spc,@-r15
    sts.l	pr,@-r15
    stc.l	gbr,@-r15
    stc.l	vbr,@-r15
    sts.l	mach,@-r15
    sts.l	macl,@-r15
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.l	r7,@-r15
    mov.l	r6,@-r15
    mov.l	r5,@-r15
    mov.l	r4,@-r15
    mov.l	r3,@-r15
    mov.l	r2,@-r15
    mov.l	r1,@-r15
    mov.l	r0,@-r15
    stc.l	sr,@-r15
    sts.l	fpul,@-r15
    sts.l	fpscr,@-r15
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    stc	sr,r0
    mov.l	.LFUN_8c1fac20_210,r1
    and	r1,r0
    or	#240,r0
    ldc	r0,sr
    mov	#-2,r3
    shll8	r3
    stc	vbr,r14
    mov.l	.LFUN_8c1fac20_218,r4
    mov.l	@r4,r4
    mov	r4,r2
    add	r3,r2
    mov	#2,r0
    shll8	r0
    shar	r2
    shar	r2
    shar	r2
    add	r2,r14
    mov.l	@(r0,r14),r14
    tst	r14,r14
    bt	.LFUN_8c1fac20_170
    jsr	@r14
    nop
    mov.l	.LFUN_8c1fac20_214,r0
    stc	sr,r1
    or	r0,r1
    ldc	r1,sr
.LFUN_8c1fac20_170:
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    lds.l	@r15+,fpscr
    lds.l	@r15+,fpul
    ldc.l	@r15+,sr
    mov.l	@r15+,r0
    mov.l	@r15+,r1
    mov.l	@r15+,r2
    mov.l	@r15+,r3
.LFUN_8c1fac20_1cc:
    mov.l	@r15+,r4
    mov.l	@r15+,r5
    mov.l	@r15+,r6
    mov.l	@r15+,r7
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    mov.l	@r15+,r14
    lds.l	@r15+,macl
    lds.l	@r15+,mach
    ldc.l	@r15+,vbr
    ldc.l	@r15+,gbr
    lds.l	@r15+,pr
    ldc.l	@r15+,spc
    ldc.l	@r15+,ssr
    mov.l	r0,@-r15
    mov.l	r1,@-r15
    mov.l	.LFUN_8c1fac20_218,r1
    mov	#2,r0
    mov.l	@r1,r1
    shll8	r0
    cmp/ge	r0,r1
    bf.s	.LFUN_8c1fac20_208
    mov.l	@r15+,r1
    stc	vbr,r0
    jmp	@r0
    mov.l	@r15+,r0
.LFUN_8c1fac20_208:
    mov.l	@r15+,r0
    rte
    nop
    nop
.LFUN_8c1fac20_210:
    .long	0xefffffff
.LFUN_8c1fac20_214:
    .long	0x10000000
.LFUN_8c1fac20_218:
    .long	.LFUN_8c1fac20_3b8
    mov	r0,r1
    mova	.LFUN_8c1fac20_3c4,r0
    mov.l	r1,@-r0
    add	#-4,r0
    mov.l	@r0,r1
    add	#1,r1
    mov.l	r1,@r0
    add	#4,r0
    dt	r1
    mov.l	@r0,r0
    bf.s	.LFUN_8c1fac20_242
    mov.l	@r15+,r1
    mov.l	r0,@-r15
    mova	.LFUN_8c1fac20_3b0,r0
    add	#4,r15
    mov.l	r15,@r0
    add	#-4,r15
    mov.l	@r15+,r0
    mov.l	.LFUN_8c1fac20_3b4,r15
.LFUN_8c1fac20_242:
    stc.l	ssr,@-r15
    stc.l	spc,@-r15
    sts.l	pr,@-r15
    stc.l	gbr,@-r15
    stc.l	vbr,@-r15
    sts.l	mach,@-r15
    sts.l	macl,@-r15
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    mov.l	r7,@-r15
    mov.l	r6,@-r15
    mov.l	r5,@-r15
    mov.l	r4,@-r15
    mov.l	r3,@-r15
    mov.l	r2,@-r15
    mov.l	r1,@-r15
    mov.l	r0,@-r15
    stc.l	sr,@-r15
    sts.l	fpul,@-r15
    sts.l	fpscr,@-r15
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    fmov	fr15,@-r15
    fmov	fr14,@-r15
    fmov	fr13,@-r15
    fmov	fr12,@-r15
    fmov	fr11,@-r15
    fmov	fr10,@-r15
    fmov	fr9,@-r15
    fmov	fr8,@-r15
    fmov	fr7,@-r15
    fmov	fr6,@-r15
    fmov	fr5,@-r15
    fmov	fr4,@-r15
    fmov	fr3,@-r15
    fmov	fr2,@-r15
    fmov	fr1,@-r15
    fmov	fr0,@-r15
    frchg
    stc	sr,r0
    mov.l	.LFUN_8c1fac20_3a4,r1
    and	r1,r0
    or	#240,r0
    ldc	r0,sr
    mov	#-2,r3
    shll8	r3
    stc	vbr,r14
    mova	.LFUN_8c1fac20_3b8,r0
    mov.l	@r0,r4
    mov	r4,r2
    add	r3,r2
    mov	#2,r0
    shll8	r0
    shar	r2
    shar	r2
    shar	r2
    add	r2,r14
    mov.l	@(r0,r14),r14
    tst	r14,r14
    bt	.LFUN_8c1fac20_2f0
    jsr	@r14
    nop
.LFUN_8c1fac20_2f0:
    mov.l	.LFUN_8c1fac20_3a8,r0
    stc	sr,r1
    or	r0,r1
    ldc	r1,sr
    mova	.LFUN_8c1fac20_3bc,r0
    mov.l	@r0,r1
    add	#-1,r1
    mov.l	r1,@r0
    tst	r1,r1
    mov	#4,r0
    shll16	r0
    lds	r0,fpscr
    xor	r0,r0
    lds	r0,fpul
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    frchg
    fmov	@r15+,fr0
    fmov	@r15+,fr1
    fmov	@r15+,fr2
    fmov	@r15+,fr3
    fmov	@r15+,fr4
    fmov	@r15+,fr5
    fmov	@r15+,fr6
    fmov	@r15+,fr7
    fmov	@r15+,fr8
    fmov	@r15+,fr9
    fmov	@r15+,fr10
    fmov	@r15+,fr11
    fmov	@r15+,fr12
    fmov	@r15+,fr13
    fmov	@r15+,fr14
    fmov	@r15+,fr15
    lds.l	@r15+,fpscr
    lds.l	@r15+,fpul
    mov.l	@r15+,r4
    mov.l	@r15+,r0
    mov.l	@r15+,r1
    mov.l	@r15+,r2
    mov.l	@r15+,r3
    mov.l	@r15+,r4
.LFUN_8c1fac20_360:
    mov.l	@r15+,r5
    mov.l	@r15+,r6
    mov.l	@r15+,r7
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    mov.l	@r15+,r14
    lds.l	@r15+,macl
    lds.l	@r15+,mach
    ldc.l	@r15+,vbr
    ldc.l	@r15+,gbr
    lds.l	@r15+,pr
    ldc.l	@r15+,spc
    ldc.l	@r15+,ssr
    bf	.LFUN_8c1fac20_386
    mov.l	.LFUN_8c1fac20_3b0,r15
.LFUN_8c1fac20_386:
    mov.l	r0,@-r15
    mov.l	r1,@-r15
    mov.l	.LFUN_8c1fac20_3ac,r1
    mov	#2,r0
    mov.l	@r1,r1
    shll8	r0
    cmp/ge	r0,r1
    bf.s	.LFUN_8c1fac20_39e
    mov.l	@r15+,r1
    stc	vbr,r0
    jmp	@r0
    mov.l	@r15+,r0
.LFUN_8c1fac20_39e:
    mov.l	@r15+,r0
    rte
    nop
.LFUN_8c1fac20_3a4:
    .long	0xefffffff
.LFUN_8c1fac20_3a8:
    .long	0x30000000
.LFUN_8c1fac20_3ac:
    .long	.LFUN_8c1fac20_3b8
.LFUN_8c1fac20_3b0:
    .long	0x00000000
.LFUN_8c1fac20_3b4:
    .long	0x00000000
.LFUN_8c1fac20_3b8:
    .long	0x00000000
.LFUN_8c1fac20_3bc:
    .long	0x00000000
    .long	0x00000000
.LFUN_8c1fac20_3c4:
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .long	0x00000000
    .size FUN_8c1fac20,.-FUN_8c1fac20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20df60,"ax",@progbits
    .align 5
    .global FUN_8c20df60
    .type FUN_8c20df60,@function
FUN_8c20df60:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20df60_7c,r1
    mov.l	@(60,r1),r5
    mov.l	.LFUN_8c20df60_80,r8
    mov	#104,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c20df60_84,r9
    mov.l	@(0,r9),r5
    mov	#108,r4
    jsr	@r8
    nop
    mov.l	@(8,r9),r5
    mov	#92,r4
    jsr	@r8
    nop
    mov.l	@(12,r9),r5
    mov	#76,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c20df60_88,r10
    mov.l	@(4,r10),r5
    mov.w	.LFUN_8c20df60_74,r4
    jsr	@r8
    nop
    mov.l	@(8,r10),r5
    mov.w	.LFUN_8c20df60_76,r4
    jsr	@r8
    nop
    mov.l	@(20,r9),r5
    mov	#72,r4
    jsr	@r8
    nop
    mov.l	@(16,r9),r5
    mov	#-2,r1
    and	r1,r5
    mov	#68,r4
    jsr	@r8
    nop
    mov.l	@(12,r10),r0
    or	#8,r0
    mov.w	.LFUN_8c20df60_78,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20df60_74:
    .short	0x0118
.LFUN_8c20df60_76:
    .short	0x00f4
.LFUN_8c20df60_78:
    .short	0x00e8
    nop
.LFUN_8c20df60_7c:
    .long	_DAT_8c31814c
.LFUN_8c20df60_80:
    .long	FUN_8c2178a0
.LFUN_8c20df60_84:
    .long	_DAT_8c31818c
.LFUN_8c20df60_88:
    .long	_DAT_8c3181cc
    .balign 32
    .size FUN_8c20df60,.-FUN_8c20df60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20e000,"ax",@progbits
    .align 5
    .global FUN_8c20e000
    .type FUN_8c20e000,@function
FUN_8c20e000:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20e000_18,r1
    mov.l	@(56,r1),r2
    mov	r1,r3
.LFUN_8c20e000_a:
    mov.l	@(56,r3),r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20e000_a
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20e000_18:
    .long	_DAT_8c31820c
    .balign 32
    .size FUN_8c20e000,.-FUN_8c20e000
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20e500,"ax",@progbits
    .align 5
    .global FUN_8c20e500
    .type FUN_8c20e500,@function
FUN_8c20e500:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20e500_78,r12
    mov.l	@(16,r12),r5
    mov	#-2,r10
    and	r10,r5
    mov.l	.LFUN_8c20e500_7c,r8
    mov	#68,r4
    jsr	@r8
    nop
    mov.w	.LFUN_8c20e500_74,r11
    mov.l	.LFUN_8c20e500_80,r9
    mov.l	@(12,r9),r0
    or	#8,r0
    mov	r11,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c20e500_84,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c20e500_88,r1
    jsr	@r1
    nop
    mov.l	@(16,r12),r5
    and	r10,r5
    mov	#68,r4
    jsr	@r8
    nop
    mov.l	@(12,r9),r0
    or	#8,r0
    mov	r11,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov.l	.LFUN_8c20e500_8c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c20e500_90,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov	#0,r0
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
.LFUN_8c20e500_74:
    .short	0x00e8
    nop
.LFUN_8c20e500_78:
    .long	_DAT_8c31818c
.LFUN_8c20e500_7c:
    .long	FUN_8c2178a0
.LFUN_8c20e500_80:
    .long	_DAT_8c3181cc
.LFUN_8c20e500_84:
    .long	_kmiDiscardRenderPipeline
.LFUN_8c20e500_88:
    .long	FUN_8c215140
.LFUN_8c20e500_8c:
    .long	FUN_8c20e000
.LFUN_8c20e500_90:
    .long	_DAT_8c31814c
    .balign 32
    .size FUN_8c20e500,.-FUN_8c20e500
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20e5a0,"ax",@progbits
    .align 5
    .global FUN_8c20e5a0
    .type FUN_8c20e5a0,@function
FUN_8c20e5a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    mov	#0,r11
    mov.l	.LFUN_8c20e5a0_1a8,r3
    mov	r3,r7
    add	#64,r7
    mov.l	@(28,r7),r1
    mov	r4,r2
    add	r1,r2
    mov	#10,r1
    cmp/gt	r1,r2
    bf	.LFUN_8c20e5a0_60
    mov.l	@(20,r7),r1
    cmp/eq	r4,r1
    bt	.LFUN_8c20e5a0_62
    mov.l	r4,@(20,r7)
    mov.w	.LFUN_8c20e5a0_196,r1
    add	r1,r3
    mov.l	@(28,r7),r1
    mov.l	@(20,r7),r2
    add	r2,r1
    mov.l	r1,@(16,r3)
    mov.l	@(16,r3),r5
    mov.l	.LFUN_8c20e5a0_1ac,r1
    mov.w	.LFUN_8c20e5a0_198,r4
    jsr	@r1
    nop
    bra	.LFUN_8c20e5a0_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20e5a0_60:
    mov	#18,r11
.LFUN_8c20e5a0_62:
    mov.l	.LFUN_8c20e5a0_1b0,r2
    mov.l	@(32,r2),r1
    add	r9,r1
    cmp/pl	r1
    bt	.LFUN_8c20e5a0_78
    mov.l	@(36,r2),r1
    add	r9,r1
    cmp/pl	r1
    bt	.LFUN_8c20e5a0_78
    bra	.LFUN_8c20e5a0_180
    nop
.LFUN_8c20e5a0_78:
    mov.l	.LFUN_8c20e5a0_1a8,r10
    mov	r10,r8
    add	#64,r8
    mov.l	@(24,r8),r1
    cmp/eq	r9,r1
    bt	.LFUN_8c20e5a0_170
    mov.w	.LFUN_8c20e5a0_196,r1
    mov	r10,r3
    add	r1,r3
    mov.l	@(32,r8),r1
    mov	r9,r2
    add	r1,r2
    mov.l	@(36,r8),r1
    add	r9,r1
    shll16	r1
    or	r1,r2
    mov.l	r2,@(20,r3)
    mov.l	@(20,r3),r5
    mov.l	.LFUN_8c20e5a0_1ac,r1
    mov.w	.LFUN_8c20e5a0_19a,r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c20e5a0_19c,r0
    mov.l	@(r0,r10),r2
    mov.l	.LFUN_8c20e5a0_1b4,r1
    mov	r2,r3
    and	r1,r3
    cmp/pl	r9
    bf	.LFUN_8c20e5a0_100
    mov.l	@(8,r8),r7
    mov.l	@(0,r8),r1
    cmp/ge	r9,r1
    bt	.LFUN_8c20e5a0_c0
    sub	r9,r7
    bra	.LFUN_8c20e5a0_c6
    nop
.LFUN_8c20e5a0_c0:
    mov.l	.LFUN_8c20e5a0_1b0,r1
    mov.l	@(0,r1),r1
    sub	r1,r7
.LFUN_8c20e5a0_c6:
    mov	r7,r2
    add	r9,r2
    mov.l	.LFUN_8c20e5a0_1b0,r6
    mov.l	@(8,r6),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c20e5a0_da
    mov.l	@(8,r6),r2
    mov.l	@(0,r6),r1
    mov	r2,r7
    sub	r1,r7
.LFUN_8c20e5a0_da:
    mov.l	.LFUN_8c20e5a0_1b0,r2
    mov.l	@(8,r2),r1
    cmp/hs	r7,r1
    bt	.LFUN_8c20e5a0_13a
    mov.l	r7,@(8,r2)
    bra	.LFUN_8c20e5a0_13a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20e5a0_100:
    mov.l	.LFUN_8c20e5a0_1a8,r1
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c20e5a0_110
    mov.w	.LFUN_8c20e5a0_19e,r7
    bra	.LFUN_8c20e5a0_13a
    nop
.LFUN_8c20e5a0_110:
    mov.l	.LFUN_8c20e5a0_1a8,r2
    mov.l	@(36,r2),r0
    and	#66,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c20e5a0_138
    mov.l	@(52,r2),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LFUN_8c20e5a0_1a0,r1
    add	r2,r1
    mov.l	@(r0,r1),r1
    mov	r1,r2
    shll	r2
    subc	r2,r2
    sub	r2,r1
    mov	r1,r7
    shar	r7
    add	#-2,r7
    bra	.LFUN_8c20e5a0_13a
    nop
.LFUN_8c20e5a0_138:
    mov.w	.LFUN_8c20e5a0_1a2,r7
.LFUN_8c20e5a0_13a:
    mov.l	.LFUN_8c20e5a0_1a8,r8
    mov	r8,r1
    add	#64,r1
    mov.l	r9,@(24,r1)
    mov.w	.LFUN_8c20e5a0_1a4,r1
    add	r1,r8
    mov.w	.LFUN_8c20e5a0_1a6,r1
    and	r7,r1
    shll8	r1
    shll2	r1
    or	r3,r1
    mov.l	r1,@(8,r8)
    mov.l	@(16,r8),r5
    mov	#-2,r1
    and	r1,r5
    mov.l	.LFUN_8c20e5a0_1ac,r9
    mov	#68,r4
    jsr	@r9
    nop
    mov.l	@(8,r8),r5
    mov	#92,r4
    jsr	@r9
    nop
    mov.l	@(16,r8),r5
    mov	#68,r4
    jsr	@r9
    nop
.LFUN_8c20e5a0_170:
    bra	.LFUN_8c20e5a0_182
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20e5a0_180:
    mov	#18,r11
.LFUN_8c20e5a0_182:
    mov	r11,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20e5a0_196:
    .short	0x02fc
.LFUN_8c20e5a0_198:
    .short	0x00ec
.LFUN_8c20e5a0_19a:
    .short	0x00f0
.LFUN_8c20e5a0_19c:
    .short	0x02c4
.LFUN_8c20e5a0_19e:
    .short	0x01de
.LFUN_8c20e5a0_1a0:
    .short	0x04dc
.LFUN_8c20e5a0_1a2:
    .short	0x00ee
.LFUN_8c20e5a0_1a4:
    .short	0x02bc
.LFUN_8c20e5a0_1a6:
    .short	0x03ff
.LFUN_8c20e5a0_1a8:
    .long	_kmiDeviceExtension
.LFUN_8c20e5a0_1ac:
    .long	FUN_8c2178a0
.LFUN_8c20e5a0_1b0:
    .long	_DAT_8c317f10
.LFUN_8c20e5a0_1b4:
    .long	0xfff003ff
    .balign 32, 0
    .size FUN_8c20e5a0,.-FUN_8c20e5a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20f960,"ax",@progbits
    .align 5
    .global FUN_8c20f960
    .type FUN_8c20f960,@function
FUN_8c20f960:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c20f960_1c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c20f960_20,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20f960_1c:
    .long	FUN_8c212480
.LFUN_8c20f960_20:
    .long	FUN_8c2124e0
    .balign 32
    .size FUN_8c20f960,.-FUN_8c20f960
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c20f9a0,"ax",@progbits
    .align 5
    .global FUN_8c20f9a0
    .type FUN_8c20f9a0,@function
FUN_8c20f9a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r3
    mov	#0,r8
    mov.l	.LFUN_8c20f9a0_190,r1
    mov	r7,r2
    and	r1,r2
    extu.b	r7,r7
    mov.w	.LFUN_8c20f9a0_182,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_20
    mov.w	.LFUN_8c20f9a0_184,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_26
.LFUN_8c20f9a0_20:
    mov	#3,r1
    bra	.LFUN_8c20f9a0_28
    nop
.LFUN_8c20f9a0_26:
    mov	#2,r1
.LFUN_8c20f9a0_28:
    mov.l	r1,@r4
    mov.w	.LFUN_8c20f9a0_186,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_36
    mov.w	.LFUN_8c20f9a0_188,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_60
.LFUN_8c20f9a0_36:
    mov.l	.LFUN_8c20f9a0_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c20f9a0_48
    mov.l	r0,@(4,r4)
    bra	.LFUN_8c20f9a0_4c
    nop
.LFUN_8c20f9a0_48:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_8c20f9a0_4c:
    mov.l	.LFUN_8c20f9a0_198,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_8c20f9a0_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f9a0_60:
    mov.w	.LFUN_8c20f9a0_18a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_6c
    mov.w	.LFUN_8c20f9a0_18c,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_a0
.LFUN_8c20f9a0_6c:
    mov.l	.LFUN_8c20f9a0_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c20f9a0_7e
    mov.l	r0,@(4,r4)
    bra	.LFUN_8c20f9a0_82
    nop
.LFUN_8c20f9a0_7e:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_8c20f9a0_82:
    mov.l	.LFUN_8c20f9a0_19c,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_8c20f9a0_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f9a0_a0:
    mov	#1,r1
    mov.l	r1,@(4,r4)
    mov	#4,r1
    cmp/hi	r1,r7
    bt	.LFUN_8c20f9a0_160
    mova	.LFUN_8c20f9a0_b4,r0
    mov.b	@(r0,r7),r1
    extu.b	r1,r1
    braf	r1
    nop
.LFUN_8c20f9a0_b4:
    .long	0x6c4c2c06
    .long	0xe100008c
    .long	0xa0501412
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d12f
    .long	0x0009a03d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d128
    .long	0x0009a02d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d121
    .long	0x0009a01d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x1412d11a
    .long	0x0009a00d
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c20f9a0_160:
    mov	#4,r8
.LFUN_8c20f9a0_162:
    mov.l	r5,@(12,r4)
    mov.l	r3,@(16,r4)
    mov	r5,r0
    cmp/eq	#64,r0
    bt	.LFUN_8c20f9a0_1fe
    mov	#64,r1
    cmp/gt	r1,r5
    bt	.LFUN_8c20f9a0_1e0
    cmp/eq	#16,r0
    bt	.LFUN_8c20f9a0_1fe
    mov	#16,r1
    cmp/gt	r1,r5
    bt	.LFUN_8c20f9a0_1c0
    cmp/eq	#8,r0
    bra	.LFUN_8c20f9a0_1fa
    nop
.LFUN_8c20f9a0_182:
    .short	0x1000
.LFUN_8c20f9a0_184:
    .short	0x1100
.LFUN_8c20f9a0_186:
    .short	0x0500
.LFUN_8c20f9a0_188:
    .short	0x0600
.LFUN_8c20f9a0_18a:
    .short	0x0700
.LFUN_8c20f9a0_18c:
    .short	0x0800
    nop
.LFUN_8c20f9a0_190:
    .long	0x0000ff00
.LFUN_8c20f9a0_194:
    .long	_kmiHardwareResource
.LFUN_8c20f9a0_198:
    .long	0x28000000
.LFUN_8c20f9a0_19c:
    .long	0x30000000
.LFUN_8c20f9a0_1a0:
    .long	0x08000000
.LFUN_8c20f9a0_1a4:
    .long	0x10000000
.LFUN_8c20f9a0_1a8:
    .long	0x18000000
.LFUN_8c20f9a0_1ac:
    .long	0x20000000
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f9a0_1c0:
    mov	r5,r0
    cmp/eq	#32,r0
    bra	.LFUN_8c20f9a0_1fa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f9a0_1e0:
    mov.w	.LFUN_8c20f9a0_250,r1
    cmp/eq	r1,r5
    bt	.LFUN_8c20f9a0_1fe
    cmp/gt	r1,r5
    bt	.LFUN_8c20f9a0_1f0
    add	#-128,r1
    bra	.LFUN_8c20f9a0_1f8
    nop
.LFUN_8c20f9a0_1f0:
    mov.w	.LFUN_8c20f9a0_252,r1
    cmp/eq	r1,r5
    bt	.LFUN_8c20f9a0_1fe
    mov.w	.LFUN_8c20f9a0_254,r1
.LFUN_8c20f9a0_1f8:
    cmp/eq	r1,r5
.LFUN_8c20f9a0_1fa:
    bt	.LFUN_8c20f9a0_1fe
    mov	#4,r8
.LFUN_8c20f9a0_1fe:
    mov	r3,r0
    cmp/eq	#64,r0
    bt	.LFUN_8c20f9a0_26e
    mov	#64,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c20f9a0_240
    cmp/eq	#16,r0
    bt	.LFUN_8c20f9a0_26e
    mov	#16,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c20f9a0_21a
    cmp/eq	#8,r0
    bra	.LFUN_8c20f9a0_26a
    nop
.LFUN_8c20f9a0_21a:
    mov	r3,r0
    cmp/eq	#32,r0
    bra	.LFUN_8c20f9a0_26a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f9a0_240:
    mov.w	.LFUN_8c20f9a0_250,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c20f9a0_26e
    cmp/gt	r1,r3
    bt	.LFUN_8c20f9a0_260
    add	#-128,r1
    bra	.LFUN_8c20f9a0_268
    nop
.LFUN_8c20f9a0_250:
    .short	0x0100
.LFUN_8c20f9a0_252:
    .short	0x0200
.LFUN_8c20f9a0_254:
    .short	0x0400
    nop
    nop
    nop
    nop
    nop
.LFUN_8c20f9a0_260:
    mov.w	.LFUN_8c20f9a0_340,r1
    cmp/eq	r1,r3
    bt	.LFUN_8c20f9a0_26e
    mov.w	.LFUN_8c20f9a0_342,r1
.LFUN_8c20f9a0_268:
    cmp/eq	r1,r3
.LFUN_8c20f9a0_26a:
    bt	.LFUN_8c20f9a0_26e
    mov	#4,r8
.LFUN_8c20f9a0_26e:
    mov.w	.LFUN_8c20f9a0_344,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_292
    mov.w	.LFUN_8c20f9a0_346,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_292
    mov.w	.LFUN_8c20f9a0_348,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_292
    mov.w	.LFUN_8c20f9a0_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_292
    mov.w	.LFUN_8c20f9a0_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_292
    cmp/eq	r3,r5
    bt	.LFUN_8c20f9a0_292
    mov	#4,r8
.LFUN_8c20f9a0_292:
    mov	#0,r1
    mov.l	r1,@(24,r4)
    mov.w	.LFUN_8c20f9a0_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2ba
    mov.w	.LFUN_8c20f9a0_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2ba
    mov.w	.LFUN_8c20f9a0_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2ba
    mov.w	.LFUN_8c20f9a0_350,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2ba
    mov.w	.LFUN_8c20f9a0_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2ba
    mov.w	.LFUN_8c20f9a0_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_2c0
.LFUN_8c20f9a0_2ba:
    mov.l	@(24,r4),r0
    or	#1,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f9a0_2c0:
    mov.w	.LFUN_8c20f9a0_356,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2de
    mov.w	.LFUN_8c20f9a0_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2de
    mov.w	.LFUN_8c20f9a0_358,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2de
    mov.w	.LFUN_8c20f9a0_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2de
    mov.w	.LFUN_8c20f9a0_348,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_2e4
.LFUN_8c20f9a0_2de:
    mov.l	@(24,r4),r0
    or	#4,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f9a0_2e4:
    mov.w	.LFUN_8c20f9a0_35a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2fc
    mov.w	.LFUN_8c20f9a0_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2fc
    mov.w	.LFUN_8c20f9a0_35c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_2fc
    mov.w	.LFUN_8c20f9a0_350,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_302
.LFUN_8c20f9a0_2fc:
    mov.l	@(24,r4),r0
    or	#12,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f9a0_302:
    mov.w	.LFUN_8c20f9a0_346,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_30e
    mov.l	@(24,r4),r0
    or	#16,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f9a0_30e:
    mov.w	.LFUN_8c20f9a0_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_326
    mov.w	.LFUN_8c20f9a0_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_326
    mov.w	.LFUN_8c20f9a0_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c20f9a0_326
    mov.w	.LFUN_8c20f9a0_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_8c20f9a0_32c
.LFUN_8c20f9a0_326:
    mov.l	@(24,r4),r0
    or	#36,r0
    mov.l	r0,@(24,r4)
.LFUN_8c20f9a0_32c:
    mov.l	.LFUN_8c20f9a0_360,r1
    jsr	@r1
    nop
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c20f9a0_340:
    .short	0x0200
.LFUN_8c20f9a0_342:
    .short	0x0400
.LFUN_8c20f9a0_344:
    .short	0x0900
.LFUN_8c20f9a0_346:
    .short	0x0b00
.LFUN_8c20f9a0_348:
    .short	0x0d00
.LFUN_8c20f9a0_34a:
    .short	0x0500
.LFUN_8c20f9a0_34c:
    .short	0x0700
.LFUN_8c20f9a0_34e:
    .short	0x0f00
.LFUN_8c20f9a0_350:
    .short	0x1100
.LFUN_8c20f9a0_352:
    .short	0x0600
.LFUN_8c20f9a0_354:
    .short	0x0800
.LFUN_8c20f9a0_356:
    .short	0x0e00
.LFUN_8c20f9a0_358:
    .short	0x0100
.LFUN_8c20f9a0_35a:
    .short	0x0300
.LFUN_8c20f9a0_35c:
    .short	0x1000
    nop
.LFUN_8c20f9a0_360:
    .long	FUN_8c20ff20
    .balign 32
    .size FUN_8c20f9a0,.-FUN_8c20f9a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c210160,"ax",@progbits
    .align 5
    .global FUN_8c210160
    .type FUN_8c210160,@function
FUN_8c210160:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	@(12,r8),r11
    mov	r11,r7
    shlr	r7
    mov.l	@(16,r8),r10
    mov	r10,r2
    shlr	r2
    mul.l	r2,r7
    sts	macl,r9
    mov.l	.LFUN_8c210160_a0,r1
    mov	r11,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov	r0,r5
    mov.l	@(24,r8),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c210160_80
    mov	r11,r7
    shlr2	r7
    mov	r10,r2
    shlr2	r2
    mov	r2,r3
    cmp/hi	r7,r2
    bf	.LFUN_8c210160_44
    mov	r7,r3
.LFUN_8c210160_44:
    mov	#1,r1
    mov	r1,r6
    cmp/hi	r1,r3
    bf	.LFUN_8c210160_5c
.LFUN_8c210160_4c:
    mul.l	r2,r7
    sts	macl,r1
    add	r1,r9
    shlr	r7
    shlr	r2
    shlr	r3
    cmp/hi	r6,r3
    bt	.LFUN_8c210160_4c
.LFUN_8c210160_5c:
    cmp/eq	r2,r7
    bf	.LFUN_8c210160_66
    add	#2,r9
    bra	.LFUN_8c210160_6c
    nop
.LFUN_8c210160_66:
    mul.l	r2,r7
    sts	macl,r1
    add	r1,r9
.LFUN_8c210160_6c:
    add	#10,r9
    mov.l	.LFUN_8c210160_a4,r1
    bra	.LFUN_8c210160_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c210160_80:
    mov.l	.LFUN_8c210160_a8,r1
.LFUN_8c210160_82:
    mov	r5,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    add	r1,r9
    mov	r9,r0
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
.LFUN_8c210160_a0:
    .long	FUN_8c20fd20
.LFUN_8c210160_a4:
    .long	_DAT_8c23d2ac+112
.LFUN_8c210160_a8:
    .long	_DAT_8c23d2ac+84
.LFUN_8c210160_ac:
    .long	0x00090009
    .balign 32
    .size FUN_8c210160,.-FUN_8c210160
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c210220,"ax",@progbits
    .align 5
    .global FUN_8c210220
    .type FUN_8c210220,@function
FUN_8c210220:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    add	#4,r8
    mov.l	.LFUN_8c210220_3c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c210220_40,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    add	#4,r6
    mov.l	.LFUN_8c210220_44,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c210220_3c:
    .long	FUN_8c20fd20
.LFUN_8c210220_40:
    .long	_DAT_8c23d2ac+228
.LFUN_8c210220_44:
    .long	FUN_8c2179a0
    .balign 32
    .size FUN_8c210220,.-FUN_8c210220
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c210280,"ax",@progbits
    .align 5
    .global FUN_8c210280
    .type FUN_8c210280,@function
FUN_8c210280:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    add	#4,r8
    mov.l	.LFUN_8c210280_38,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov.l	.LFUN_8c210280_3c,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov.l	.LFUN_8c210280_40,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210280_38:
    .long	FUN_8c20fd20
.LFUN_8c210280_3c:
    .long	_DAT_8c23d2ac+228
.LFUN_8c210280_40:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c210280,.-FUN_8c210280
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2102e0,"ax",@progbits
    .align 5
    .global FUN_8c2102e0
    .type FUN_8c2102e0,@function
FUN_8c2102e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_8c2102e0_74,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2102e0_3c
    mov.l	.LFUN_8c2102e0_78,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c2102e0_6e,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_8c2102e0_52
    nop
.LFUN_8c2102e0_3c:
    mov.l	.LFUN_8c2102e0_7c,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c2102e0_70,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c2102e0_52
    add	#16,r6
.LFUN_8c2102e0_52:
    mov.l	.LFUN_8c2102e0_80,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2102e0_6e:
    .short	0x080a
.LFUN_8c2102e0_70:
    .short	0x0800
    nop
.LFUN_8c2102e0_74:
    .long	FUN_8c20fd20
.LFUN_8c2102e0_78:
    .long	_DAT_8c23d414
.LFUN_8c2102e0_7c:
    .long	_DAT_8c23d3e8
.LFUN_8c2102e0_80:
    .long	FUN_8c2179a0
    .balign 32
    .size FUN_8c2102e0,.-FUN_8c2102e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c210380_jp,"ax",@progbits
    .align 5
    .global FUN_8c210380_jp
    .type FUN_8c210380_jp,@function
FUN_8c210380_jp:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_8c210380_jp_74,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c210380_jp_3c
    mov.l	.LFUN_8c210380_jp_78,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c210380_jp_6e,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_8c210380_jp_52
    nop
.LFUN_8c210380_jp_3c:
    mov.l	.LFUN_8c210380_jp_7c,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_8c210380_jp_70,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c210380_jp_52
    add	#16,r6
.LFUN_8c210380_jp_52:
    mov.l	.LFUN_8c210380_jp_80,r1
    mov	r10,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210380_jp_6e:
    .short	0x080a
.LFUN_8c210380_jp_70:
    .short	0x0800
    nop
.LFUN_8c210380_jp_74:
    .long	FUN_8c20fd20
.LFUN_8c210380_jp_78:
    .long	_DAT_8c23d414
.LFUN_8c210380_jp_7c:
    .long	_DAT_8c23d3e8
.LFUN_8c210380_jp_80:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c210380_jp,.-FUN_8c210380_jp
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c210420,"ax",@progbits
    .align 5
    .global FUN_8c210420
    .type FUN_8c210420,@function
FUN_8c210420:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r7,r8
    mov	r5,r10
    mov	r4,r12
    mov.l	.LFUN_8c210420_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c210420_3e
    mov.l	.LFUN_8c210420_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c210420_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c210420_4a
    nop
.LFUN_8c210420_3e:
    mov.l	.LFUN_8c210420_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c210420_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c210420_4a:
    mov.l	.LFUN_8c210420_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    add	r9,r10
    mov.w	.LFUN_8c210420_7a,r1
    mov	r12,r4
    add	r1,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r8
    nop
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
.LFUN_8c210420_7a:
    .short	0x0800
.LFUN_8c210420_7c:
    .long	FUN_8c20fd20
.LFUN_8c210420_80:
    .long	_DAT_8c23d2ac+112
.LFUN_8c210420_84:
    .long	_DAT_8c23d414
.LFUN_8c210420_88:
    .long	_DAT_8c23d2ac+84
.LFUN_8c210420_8c:
    .long	_DAT_8c23d3e8
.LFUN_8c210420_90:
    .long	FUN_8c2179a0
    .balign 32
    .size FUN_8c210420,.-FUN_8c210420
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2104c0,"ax",@progbits
    .align 5
    .global FUN_8c2104c0
    .type FUN_8c2104c0,@function
FUN_8c2104c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r7,r8
    mov	r5,r10
    mov	r4,r12
    mov.l	.LFUN_8c2104c0_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c2104c0_3e
    mov.l	.LFUN_8c2104c0_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2104c0_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c2104c0_4a
    nop
.LFUN_8c2104c0_3e:
    mov.l	.LFUN_8c2104c0_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c2104c0_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c2104c0_4a:
    mov.l	.LFUN_8c2104c0_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    mov.w	.LFUN_8c2104c0_7a,r1
    add	r1,r10
    mov	r12,r4
    add	r9,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r8
    nop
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
.LFUN_8c2104c0_7a:
    .short	0x0800
.LFUN_8c2104c0_7c:
    .long	FUN_8c20fd20
.LFUN_8c2104c0_80:
    .long	_DAT_8c23d2ac+112
.LFUN_8c2104c0_84:
    .long	_DAT_8c23d414
.LFUN_8c2104c0_88:
    .long	_DAT_8c23d2ac+84
.LFUN_8c2104c0_8c:
    .long	_DAT_8c23d3e8
.LFUN_8c2104c0_90:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_8c2104c0,.-FUN_8c2104c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c214700,"ax",@progbits
    .align 5
    .global FUN_8c214700
    .type FUN_8c214700,@function
FUN_8c214700:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c214700_2c,r2
    mov.l	.LFUN_8c214700_30,r1
    mov.l	r4,@(48,r1)
    mov.l	r5,@(44,r1)
    tst	r5,r5
    bf	.LFUN_8c214700_1a
    mov.l	@(8,r2),r0
    or	#16,r0
    mov.l	r0,@(8,r2)
    bra	.LFUN_8c214700_8a
    nop
.LFUN_8c214700_1a:
    mov.l	.LFUN_8c214700_34,r1
    mov.l	@r1,r2
    mov	#9,r1
    cmp/hi	r1,r2
    bt	.LFUN_8c214700_80
    mova	.LFUN_8c214700_38,r0
    mov.b	@(r0,r2),r1
    braf	r1
    nop
.LFUN_8c214700_2c:
    .long	_kmiDeviceExtension
.LFUN_8c214700_30:
    .long	_DAT_8c3180cc
.LFUN_8c214700_34:
    .long	0xa05f689c
.LFUN_8c214700_38:
    .long	0x54545454
    .long	0x54343434
    .long	0x00095434
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x5012d10c
    .long	0x1102cb10
    .long	0x0009a00f
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
    .long	0x00090009
.LFUN_8c214700_80:
    mov.l	.LFUN_8c214700_94,r1
    mov.l	@(8,r1),r2
    mov	#-17,r3
    and	r3,r2
    mov.l	r2,@(8,r1)
.LFUN_8c214700_8a:
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c214700_94:
    .long	_kmiDeviceExtension
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r0
    mov.l	@(16,r14),r3
    cmp/eq	#3,r0
    movt	r1
    neg	r1,r1
    mov.l	.LFUN_8c214700_108,r2
    mov	r1,r5
    and	r2,r5
    tst	r6,r6
    bf	.LFUN_8c214700_ce
    mov	r3,r0
    add	#-1,r0
    and	#63,r0
    shll8	r0
    or	r0,r5
    bra	.LFUN_8c214700_dc
    nop
.LFUN_8c214700_ce:
    mov	r3,r0
    add	#-1,r0
    and	#63,r0
    shll8	r0
    mov.l	.LFUN_8c214700_10c,r1
    or	r0,r1
    or	r1,r5
.LFUN_8c214700_dc:
    mov	r7,r0
    add	#-1,r0
    and	#63,r0
    or	r0,r5
    mov.l	.LFUN_8c214700_110,r8
    mov.w	.LFUN_8c214700_104,r4
    jsr	@r8
    nop
    mov.l	@(28,r9),r5
    mov.w	.LFUN_8c214700_106,r4
    jsr	@r8
    nop
    mov	#0,r0
    mov	r14,r15
.LFUN_8c214700_f8:
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c214700_104:
    .short	0x014c
.LFUN_8c214700_106:
    .short	0x0148
.LFUN_8c214700_108:
    .long	0x01000000
.LFUN_8c214700_10c:
    .long	0x00010000
.LFUN_8c214700_110:
    .long	FUN_8c2178a0
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r5,r5
    bf	.LFUN_8c214700_130
    mov.l	.LFUN_8c214700_164,r1
    mov.l	r5,@(60,r1)
    bra	.LFUN_8c214700_158
    nop
.LFUN_8c214700_130:
    mov.l	.LFUN_8c214700_164,r1
    mov	#1,r2
    mov.l	r2,@(60,r1)
    mov	#31,r1
    and	r4,r1
    tst	r1,r1
    bf	.LFUN_8c214700_146
    mov	#31,r1
    and	r5,r1
    tst	r1,r1
    bt	.LFUN_8c214700_152
.LFUN_8c214700_146:
    mov.l	.LFUN_8c214700_164,r2
    mov	#0,r1
    mov.l	r1,@(60,r2)
    mov	#7,r0
    bra	.LFUN_8c214700_15a
    nop
.LFUN_8c214700_152:
    mov.l	.LFUN_8c214700_168,r1
    mov.l	r4,@(0,r1)
    mov.l	r5,@(4,r1)
.LFUN_8c214700_158:
    mov	#0,r0
.LFUN_8c214700_15a:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c214700_164:
    .long	_DAT_8c3182cc
.LFUN_8c214700_168:
    .long	_DAT_8c31830c
    nop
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
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r0
    mov.l	.LFUN_8c214700_2e8,r2
    mov	r2,r1
    add	#64,r1
    mov.l	@(32,r1),r10
    mov.l	@(36,r1),r6
    mov.l	@(8,r1),r7
    mov.w	.LFUN_8c214700_2d2,r1
    add	r2,r1
    mov.l	@(8,r1),r3
    mov.l	.LFUN_8c214700_2ec,r1
    mov	r3,r12
    and	r1,r12
    mov.w	.LFUN_8c214700_2d4,r1
    add	r1,r2
    mov.l	@(8,r2),r11
    extu.w	r11,r4
    cmp/eq	#1,r0
    bt	.LFUN_8c214700_256
    mov	#1,r1
    cmp/hs	r1,r0
    bf	.LFUN_8c214700_1e0
    cmp/eq	#2,r0
    bt	.LFUN_8c214700_200
    bra	.LFUN_8c214700_256
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214700_1e0:
    mov.l	.LFUN_8c214700_2f0,r1
    and	r1,r4
    bra	.LFUN_8c214700_256
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c214700_200:
    mov.l	.LFUN_8c214700_2e8,r1
    mov.l	@(36,r1),r0
    and	#3,r0
    tst	r0,r0
    bf	.LFUN_8c214700_256
    mov.l	@(36,r1),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c214700_256
    mov.w	.LFUN_8c214700_2d6,r3
    mov.l	@(36,r1),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c214700_224
    mov.l	@(36,r1),r0
    and	#44,r0
    cmp/eq	#32,r0
    bt	.LFUN_8c214700_256
.LFUN_8c214700_224:
    mov.l	.LFUN_8c214700_2f4,r4
    mov	r3,r5
    mov.l	.LFUN_8c214700_2f8,r1
    jsr	@r1
    nop
    sts	fpul,r4
    mov.w	.LFUN_8c214700_2d8,r1
    sub	r3,r1
    cmp/pz	r1
    bt	.LFUN_8c214700_23a
    add	#3,r1
.LFUN_8c214700_23a:
    shar	r1
    shar	r1
    add	r1,r10
    mov.w	.LFUN_8c214700_2d8,r1
    sub	r3,r1
    cmp/pz	r1
    bt	.LFUN_8c214700_24a
    add	#3,r1
.LFUN_8c214700_24a:
    shar	r1
    shar	r1
    add	r1,r6
    mov	r3,r7
    shlr	r7
    add	#-2,r7
.LFUN_8c214700_256:
    mov.l	.LFUN_8c214700_2fc,r1
    and	r1,r11
    or	r4,r11
    mov.l	.LFUN_8c214700_2e8,r9
    mov	r9,r2
    add	#64,r2
    mov.l	@(24,r2),r1
    add	r1,r10
    mov.l	@(24,r2),r1
    add	r6,r1
    shll16	r1
    or	r1,r10
    mov.w	.LFUN_8c214700_2da,r1
    and	r7,r1
    shll8	r1
    shll2	r1
    or	r1,r12
    mov.l	.LFUN_8c214700_300,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c214700_2dc,r0
    mov.l	@(r0,r9),r5
    mov	#-2,r1
    and	r1,r5
    mov.l	.LFUN_8c214700_304,r8
    mov	#68,r4
    jsr	@r8
    nop
    mov.w	.LFUN_8c214700_2de,r0
    mov.l	@(r0,r9),r0
    or	#8,r0
    mov.w	.LFUN_8c214700_2e0,r4
    mov	r0,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c214700_2e2,r4
    mov	r10,r5
    jsr	@r8
    nop
    mov	#92,r4
    mov	r12,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c214700_2e4,r4
    mov	r11,r5
    jsr	@r8
    nop
    mov.w	.LFUN_8c214700_2e6,r1
    add	r1,r9
    mov	#1,r1
    mov.l	r1,@(48,r9)
    mov	#0,r0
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
.LFUN_8c214700_2d2:
    .short	0x02bc
.LFUN_8c214700_2d4:
    .short	0x02fc
.LFUN_8c214700_2d6:
    .short	0x01b0
.LFUN_8c214700_2d8:
    .short	0x01e0
.LFUN_8c214700_2da:
    .short	0x03ff
.LFUN_8c214700_2dc:
    .short	0x02cc
.LFUN_8c214700_2de:
    .short	0x0308
.LFUN_8c214700_2e0:
    .short	0x00e8
.LFUN_8c214700_2e2:
    .short	0x00f0
.LFUN_8c214700_2e4:
    .short	0x00f4
.LFUN_8c214700_2e6:
    .short	0x027c
.LFUN_8c214700_2e8:
    .long	_kmiDeviceExtension
.LFUN_8c214700_2ec:
    .long	0xfff003ff
.LFUN_8c214700_2f0:
    .long	0x0000ff00
.LFUN_8c214700_2f4:
    .long	0x00078000
.LFUN_8c214700_2f8:
    .long	___sdivsi3_i4
.LFUN_8c214700_2fc:
    .long	0xffff0000
.LFUN_8c214700_300:
    .long	FUN_8c20e000
.LFUN_8c214700_304:
    .long	FUN_8c2178a0
    nop
    nop
    nop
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
    mov.l	.LFUN_8c214700_334,r1
    mov.l	r4,@(52,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c214700_334:
    .long	_DAT_8c31838c
    .balign 32, 0
    .size FUN_8c214700,.-FUN_8c214700
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c220a40,"ax",@progbits
    .align 5
    .global FUN_8c220a40
    .type FUN_8c220a40,@function
FUN_8c220a40:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r6,r7
    mov.l	.LFUN_8c220a40_14c,r1
    mov	#0,r10
    mov.l	.LFUN_8c220a40_150,r11
    mov	r4,r12
    mov	r5,r13
    mov	r12,r6
    mov	r15,r14
.LFUN_8c220a40_20:
    mov.b	@r6+,r2
    mov	r2,r0
    mov.b	@(r0,r1),r3
    mov	r3,r0
    and	#8,r0
    tst	r0,r0
    bf.s	.LFUN_8c220a40_20
    mov	r2,r0
    cmp/eq	#45,r0
    bf	.LFUN_8c220a40_3a
    mov.b	@r6+,r2
    bra	.LFUN_8c220a40_42
    mov	#1,r10
.LFUN_8c220a40_3a:
    mov	r2,r0
    cmp/eq	#43,r0
    bf	.LFUN_8c220a40_42
    mov.b	@r6+,r2
.LFUN_8c220a40_42:
    tst	r7,r7
    bt.s	.LFUN_8c220a40_50
    mov	r2,r0
    mov	r7,r0
    cmp/eq	#16,r0
    bf.s	.LFUN_8c220a40_66
    mov	r2,r0
.LFUN_8c220a40_50:
    cmp/eq	#48,r0
    bf	.LFUN_8c220a40_66
    mov.b	@r6,r0
    cmp/eq	#120,r0
    bt.s	.LFUN_8c220a40_60
    cmp/eq	#88,r0
    bf.s	.LFUN_8c220a40_68
    tst	r7,r7
.LFUN_8c220a40_60:
    add	#1,r6
    mov	#16,r7
    mov.b	@r6+,r2
.LFUN_8c220a40_66:
    tst	r7,r7
.LFUN_8c220a40_68:
    bf.s	.LFUN_8c220a40_74
    mov	r2,r0
    cmp/eq	#48,r0
    bf.s	.LFUN_8c220a40_74
    mov	#10,r7
    mov	#8,r7
.LFUN_8c220a40_74:
    mov.l	.LFUN_8c220a40_154,r8
    tst	r10,r10
    bt	.LFUN_8c220a40_7c
    add	#1,r8
.LFUN_8c220a40_7c:
    mov	r8,r4
    jsr	@r11
    mov	r7,r5
    sts	fpul,r3
    mul.l	r7,r3
    mov	r8,r9
    mov	r8,r4
    sts	macl,r1
    mov	r7,r5
    jsr	@r11
    sub	r1,r9
    sts	fpul,r8
    mov.l	.LFUN_8c220a40_14c,r4
    mov	#0,r3
    bra	.LFUN_8c220a40_ca
    mov	#0,r5
    nop
    nop
.LFUN_8c220a40_a0:
    cmp/ge	r7,r2
    bt.s	.LFUN_8c220a40_100
    cmp/pz	r5
    bf.s	.LFUN_8c220a40_b6
    cmp/hi	r8,r3
    bt.s	.LFUN_8c220a40_b6
    cmp/eq	r8,r3
    bf.s	.LFUN_8c220a40_c0
    cmp/gt	r9,r2
    bf.s	.LFUN_8c220a40_c2
    mul.l	r7,r3
.LFUN_8c220a40_b6:
    bra	.LFUN_8c220a40_c8
    mov	#-1,r5
    nop
    nop
    nop
.LFUN_8c220a40_c0:
    mul.l	r7,r3
.LFUN_8c220a40_c2:
    sts	macl,r3
    mov	#1,r5
    add	r2,r3
.LFUN_8c220a40_c8:
    mov.b	@r6+,r2
.LFUN_8c220a40_ca:
    mov	r2,r0
    mov.b	@(r0,r4),r11
    mov	#4,r1
    and	r11,r1
    tst	r1,r1
    bt.s	.LFUN_8c220a40_dc
    mov	#3,r1
    bra	.LFUN_8c220a40_a0
    add	#-48,r2
.LFUN_8c220a40_dc:
    and	r11,r1
    tst	r1,r1
    bt.s	.LFUN_8c220a40_100
    mov	r11,r0
    and	#1,r0
    tst	r0,r0
    mov	r2,r0
    bt.s	.LFUN_8c220a40_f0
    add	#-87,r0
    add	#32,r0
.LFUN_8c220a40_f0:
    bra	.LFUN_8c220a40_a0
    mov	r0,r2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c220a40_100:
    cmp/pz	r5
    bt.s	.LFUN_8c220a40_120
    tst	r10,r10
    mov.l	.LFUN_8c220a40_154,r3
    bt	.LFUN_8c220a40_10c
    add	#1,r3
.LFUN_8c220a40_10c:
    mov.l	.LFUN_8c220a40_158,r2
    mov	#34,r1
    bra	.LFUN_8c220a40_124
    mov.l	r1,@r2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c220a40_120:
    bt	.LFUN_8c220a40_124
    neg	r3,r3
.LFUN_8c220a40_124:
    tst	r13,r13
    bt.s	.LFUN_8c220a40_138
    mov	r3,r0
    tst	r5,r5
    bt.s	.LFUN_8c220a40_134
    mov	r12,r4
    mov	r6,r4
    add	#-1,r4
.LFUN_8c220a40_134:
    mov.l	r4,@r13
    mov	r3,r0
.LFUN_8c220a40_138:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r13
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
.LFUN_8c220a40_14c:
    .long	__ctype_+1
.LFUN_8c220a40_150:
    .long	___udivsi3_i4
.LFUN_8c220a40_154:
    .long	0x7fffffff
.LFUN_8c220a40_158:
    .long	_DAT_8c318434
    .balign 32, 0
    .size FUN_8c220a40,.-FUN_8c220a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2221a0,"ax",@progbits
    .align 5
    .global FUN_8c2221a0
    .type FUN_8c2221a0,@function
FUN_8c2221a0:
    mov.l	r8,@-r15
    mov.l	.LFUN_8c2221a0_b8,r1
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr5,fr12
    fmov	fr14,@-r15
    fmov	fr4,fr13
    sts.l	pr,@-r15
    fmov	fr12,fr5
    add	#-24,r15
    fmov	fr13,fr4
    jsr	@r1
    mov	r15,r14
    mov.l	.LFUN_8c2221a0_bc,r1
    mov.l	@r1,r0
    fmov	fr0,fr14
    cmp/eq	#-1,r0
    bt.s	.LFUN_8c2221a0_a0
    mov	r1,r9
    mov.l	.LFUN_8c2221a0_c0,r8
    jsr	@r8
    fmov	fr12,fr4
    tst	r0,r0
    bf.s	.LFUN_8c2221a0_a2
    fmov	fr14,fr0
    jsr	@r8
    fmov	fr13,fr4
    tst	r0,r0
    bf.s	.LFUN_8c2221a0_a0
    fldi0	fr1
    fcmp/eq	fr1,fr12
    bf.s	.LFUN_8c2221a0_a0
    mov	#1,r1
    mov.l	r1,@r14
    mov.l	.LFUN_8c2221a0_c4,r1
    mov.l	r1,@(4,r14)
    mov.l	@r9,r1
    tst	r1,r1
    bf.s	.LFUN_8c2221a0_5c
    mov	r14,r1
    add	#16,r1
    fmov	fr13,@r1
    bra	.LFUN_8c2221a0_66
    mov	r1,r8
.LFUN_8c2221a0_5c:
    mova	.LFUN_8c2221a0_c8,r0
    fmov	@r0,fr1
    add	#16,r1
    mov	r1,r8
    fmov	fr1,@r1
.LFUN_8c2221a0_66:
    mov.l	@r9,r0
    cmp/eq	#2,r0
    bt	.LFUN_8c2221a0_78
    mov.l	.LFUN_8c2221a0_cc,r1
    jsr	@r1
    mov	r14,r4
    tst	r0,r0
    bf.s	.LFUN_8c2221a0_80
    mov.l	@(20,r14),r2
.LFUN_8c2221a0_78:
    mov.l	.LFUN_8c2221a0_d0,r2
    mov	#33,r1
    mov.l	r1,@r2
    mov.l	@(20,r14),r2
.LFUN_8c2221a0_80:
    tst	r2,r2
    bt	.LFUN_8c2221a0_88
    mov.l	.LFUN_8c2221a0_d0,r1
    mov.l	r2,@r1
.LFUN_8c2221a0_88:
    bra	.LFUN_8c2221a0_a2
    fmov	@r8,fr0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2221a0_a0:
    fmov	fr14,fr0
.LFUN_8c2221a0_a2:
    add	#24,r14
    mov	r14,r15
    lds.l	@r15+,pr
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    rts
    mov.l	@r15+,r8
    nop
.LFUN_8c2221a0_b8:
    .long	FUN_8c222680
.LFUN_8c2221a0_bc:
    .long	_DAT_8c26612c
.LFUN_8c2221a0_c0:
    .long	_isnanf
.LFUN_8c2221a0_c4:
    .long	_DAT_8c23d814
.LFUN_8c2221a0_c8:
    .long	0x7fffffff
.LFUN_8c2221a0_cc:
    .long	FUN_8c222500
.LFUN_8c2221a0_d0:
    .long	_DAT_8c318434
    .balign 32
    .size FUN_8c2221a0,.-FUN_8c2221a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c222680,"ax",@progbits
    .align 5
    .global FUN_8c222680
    .type FUN_8c222680,@function
FUN_8c222680:
    mov.l	r14,@-r15
    fmov	fr4,fr3
    fmov	fr5,fr1
    mov	r15,r14
    flds	fr3,fpul
    sts	fpul,r1
    mov	r1,r3
    flds	fr1,fpul
    sts	fpul,r1
    mov.l	.LFUN_8c222680_174,r0
    mov.l	.LFUN_8c222680_178,r6
    and	r3,r0
    and	r1,r6
    tst	r6,r6
    bt.s	.LFUN_8c222680_2e
    xor	r0,r3
    mov.l	.LFUN_8c222680_17c,r1
    cmp/gt	r1,r3
    bt.s	.LFUN_8c222680_2e
    add	#1,r1
    cmp/gt	r1,r6
    bf.s	.LFUN_8c222680_36
    cmp/ge	r6,r3
.LFUN_8c222680_2e:
    fmul	fr1,fr3
    fdiv	fr3,fr3
.LFUN_8c222680_32:
    bra	.LFUN_8c222680_16e
    fmov	fr3,fr0
.LFUN_8c222680_36:
    bf.s	.LFUN_8c222680_32
    cmp/eq	r6,r3
    bf.s	.LFUN_8c222680_42
    mov	#-31,r1
    bra	.LFUN_8c222680_142
    nop
.LFUN_8c222680_42:
    mov.l	.LFUN_8c222680_180,r1
    cmp/gt	r1,r3
    bt.s	.LFUN_8c222680_60
    mov	#-23,r1
    mov	r3,r1
    shll8	r1
    cmp/pl	r1
    bf.s	.LFUN_8c222680_66
    mov	#-126,r5
.LFUN_8c222680_54:
    add	r1,r1
    cmp/pl	r1
    bt.s	.LFUN_8c222680_54
    add	#-1,r5
    bra	.LFUN_8c222680_66
    nop
.LFUN_8c222680_60:
    mov	r3,r5
    shad	r1,r5
    add	#-127,r5
.LFUN_8c222680_66:
    mov.l	.LFUN_8c222680_180,r1
    cmp/gt	r1,r6
    bt.s	.LFUN_8c222680_a0
    mov	#-23,r1
    mov	r6,r1
    shll8	r1
    cmp/pz	r1
    bf.s	.LFUN_8c222680_a6
    mov	#-126,r7
.LFUN_8c222680_78:
    add	r1,r1
    cmp/pz	r1
    bt.s	.LFUN_8c222680_78
    add	#-1,r7
    bra	.LFUN_8c222680_a8
    mov	#-126,r1
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c222680_a0:
    mov	r6,r7
    shad	r1,r7
    add	#-127,r7
.LFUN_8c222680_a6:
    mov	#-126,r1
.LFUN_8c222680_a8:
    cmp/ge	r1,r5
    bf.s	.LFUN_8c222680_b8
    neg	r5,r2
    mov.l	.LFUN_8c222680_180,r1
    and	r1,r3
    add	#1,r1
    bra	.LFUN_8c222680_bc
    or	r1,r3
.LFUN_8c222680_b8:
    add	#-126,r2
    shld	r2,r3
.LFUN_8c222680_bc:
    mov	#-126,r1
    cmp/ge	r1,r7
    bf	.LFUN_8c222680_cc
    mov.l	.LFUN_8c222680_180,r1
    and	r1,r6
    add	#1,r1
    bra	.LFUN_8c222680_d2
    or	r1,r6
.LFUN_8c222680_cc:
    neg	r7,r2
    add	#-126,r2
    shld	r2,r6
.LFUN_8c222680_d2:
    mov	r5,r2
    bra	.LFUN_8c222680_f4
    sub	r7,r2
    nop
    nop
    nop
    nop
.LFUN_8c222680_e0:
    mov	r3,r1
    sub	r6,r1
    cmp/pz	r1
    bt.s	.LFUN_8c222680_ee
    tst	r1,r1
    bra	.LFUN_8c222680_f4
    add	r3,r3
.LFUN_8c222680_ee:
    bt.s	.LFUN_8c222680_140
    mov	r1,r3
    add	r1,r3
.LFUN_8c222680_f4:
    mov	r2,r1
    tst	r1,r1
    bf.s	.LFUN_8c222680_e0
    add	#-1,r2
    mov	r3,r1
    sub	r6,r1
    cmp/pz	r1
    bf	.LFUN_8c222680_106
    mov	r1,r3
.LFUN_8c222680_106:
    tst	r3,r3
    bt.s	.LFUN_8c222680_142
    mov	#-31,r1
    mov.l	.LFUN_8c222680_180,r1
    cmp/gt	r1,r3
    bt	.LFUN_8c222680_11a
.LFUN_8c222680_112:
    add	r3,r3
    cmp/gt	r1,r3
    bf.s	.LFUN_8c222680_112
    add	#-1,r7
.LFUN_8c222680_11a:
    mov	#-126,r1
    cmp/ge	r1,r7
    bf	.LFUN_8c222680_160
    add	#127,r7
    mov.l	.LFUN_8c222680_184,r1
    add	r1,r3
    mov	#23,r1
    shld	r1,r7
    bra	.LFUN_8c222680_164
    or	r7,r3
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c222680_140:
    mov	#-31,r1
.LFUN_8c222680_142:
    mov.l	.LFUN_8c222680_188,r2
    shld	r1,r0
    shll2	r0
    bra	.LFUN_8c222680_16e
    fmov	@(r0,r2),fr0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c222680_160:
    add	#126,r7
    shad	r7,r3
.LFUN_8c222680_164:
    or	r3,r0
    lds	r0,fpul
    fsts	fpul,fr1
    fmov	fr1,fr3
    fmov	fr3,fr0
.LFUN_8c222680_16e:
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c222680_174:
    .long	0x80000000
.LFUN_8c222680_178:
    .long	0x7fffffff
.LFUN_8c222680_17c:
    .long	0x7f7fffff
.LFUN_8c222680_180:
    .long	0x007fffff
.LFUN_8c222680_184:
    .long	0xff800000
.LFUN_8c222680_188:
    .long	_DAT_8c23d860
    .balign 32, 0
    .size FUN_8c222680,.-FUN_8c222680
#endif

#endif
