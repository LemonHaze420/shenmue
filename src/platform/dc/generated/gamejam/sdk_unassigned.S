#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1da080,"ax",@progbits
    .align 5
    .global FUN_0c1da080
    .type FUN_0c1da080,@function
FUN_0c1da080:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1da080_14,r1
    jsr	@r1
    mov	#0,r5
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_0c1da080_14:
    .long	_kmSetEndOfVertexCallback
    .balign 32
    .size FUN_0c1da080,.-FUN_0c1da080
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1da0a0,"ax",@progbits
    .align 5
    .global FUN_0c1da0a0
    .type FUN_0c1da0a0,@function
FUN_0c1da0a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1da0a0_14,r1
    jsr	@r1
    mov	#0,r5
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_0c1da0a0_14:
    .long	_kmSetVSyncCallback
    .balign 32
    .size FUN_0c1da0a0,.-FUN_0c1da0a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1da0c0,"ax",@progbits
    .align 5
    .global FUN_0c1da0c0
    .type FUN_0c1da0c0,@function
FUN_0c1da0c0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1da0c0_14,r1
    jsr	@r1
    mov	#0,r5
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_0c1da0c0_14:
    .long	_kmSetHSyncCallback
    .balign 32
    .size FUN_0c1da0c0,.-FUN_0c1da0c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1da100,"ax",@progbits
    .align 5
    .global FUN_0c1da100
    .type FUN_0c1da100,@function
FUN_0c1da100:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1da100_14,r1
    jsr	@r1
    mov	#0,r5
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_0c1da100_14:
    .long	_kmGetCurrentScanline+256
    .balign 32
    .size FUN_0c1da100,.-FUN_0c1da100
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1da120,"ax",@progbits
    .align 5
    .global FUN_0c1da120
    .type FUN_0c1da120,@function
FUN_0c1da120:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1da120_14,r1
    jsr	@r1
    mov	#0,r5
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_0c1da120_14:
    .long	_kmSetStripOverRunCallback+12
    .balign 32
    .size FUN_0c1da120,.-FUN_0c1da120
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1da0e0,"ax",@progbits
    .align 5
    .global FUN_0c1da0e0
    .type FUN_0c1da0e0,@function
FUN_0c1da0e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_0c1da0e0_14,r1
    jsr	@r1
    mov	r15,r14
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    nop
.LFUN_0c1da0e0_14:
    .long	_kmSetHSyncLine
    .balign 32
    .size FUN_0c1da0e0,.-FUN_0c1da0e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1dab40,"ax",@progbits
    .align 5
    .global FUN_0c1dab40
    .type FUN_0c1dab40,@function
FUN_0c1dab40:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_0c1dab40_14,r1
    jsr	@r1
    mov	r15,r14
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    nop
.LFUN_0c1dab40_14:
    .long	_kmSetColorClampValue
    .balign 32
    .size FUN_0c1dab40,.-FUN_0c1dab40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1dad40,"ax",@progbits
    .align 5
    .global FUN_0c1dad40
    .type FUN_0c1dad40,@function
FUN_0c1dad40:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_0c1dad40_14,r1
    jsr	@r1
    mov	r15,r14
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    nop
.LFUN_0c1dad40_14:
    .long	_kmfSetTimeOutCount+100
    .balign 32
    .size FUN_0c1dad40,.-FUN_0c1dad40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2f447c
.LFUN_8c1e1f60_74:
    .long	_DAT_0c2a685c
.LFUN_8c1e1f60_78:
    .long	_DAT_0c2a6884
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
    .long	_DAT_0c2f4474
.LFUN_8c1e1f60_98:
    .long	_DAT_0c2f4508
    .balign 32
    .size FUN_8c1e1f60,.-FUN_8c1e1f60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1eeb00,"ax",@progbits
    .align 5
    .global FUN_8c1eeb00
    .type FUN_8c1eeb00,@function
FUN_8c1eeb00:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1eeb00_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c1eeb00_18:
    .long	FUN_0c1ec0a0
    .balign 32
    .size FUN_8c1eeb00,.-FUN_8c1eeb00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edfa0_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c1edfa0_gamejam
    .type FUN_0c1edfa0_gamejam,@function
FUN_0c1edfa0_gamejam:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edfa0_gamejam_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1edfa0_gamejam_18:
    .long	FUN_0c1edfc0_gamejam
    .balign 32
    .size FUN_0c1edfa0_gamejam,.-FUN_0c1edfa0_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edfc0_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c1edfc0_gamejam
    .type FUN_0c1edfc0_gamejam,@function
FUN_0c1edfc0_gamejam:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edfc0_gamejam_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1edfc0_gamejam_18:
    .long	FUN_8c1f5800
    .balign 32
    .size FUN_0c1edfc0_gamejam,.-FUN_0c1edfc0_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f2360_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c1f2360_gamejam
    .type FUN_0c1f2360_gamejam,@function
FUN_0c1f2360_gamejam:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f2360_gamejam_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1f2360_gamejam_18:
    .long	FUN_8c1fc100
    .balign 32
    .size FUN_0c1f2360_gamejam,.-FUN_0c1f2360_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f34e0_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c1f34e0_gamejam
    .type FUN_0c1f34e0_gamejam,@function
FUN_0c1f34e0_gamejam:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f34e0_gamejam_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1f34e0_gamejam_18:
    .long	FUN_0c1f3ce0
    .balign 32
    .size FUN_0c1f34e0_gamejam,.-FUN_0c1f34e0_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1f3d60_gamejam,"ax",@progbits
    .align 5
    .global FUN_0c1f3d60_gamejam
    .type FUN_0c1f3d60_gamejam,@function
FUN_0c1f3d60_gamejam:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1f3d60_gamejam_18,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_0c1f3d60_gamejam_18:
    .long	FUN_0c1fb7e0_gamejam
    .balign 32
    .size FUN_0c1f3d60_gamejam,.-FUN_0c1f3d60_gamejam
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c25a6cc
    .balign 32
    .size FUN_8c1eed00,.-FUN_8c1eed00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c1ee120
.LFUN_8c1f2120_74:
    .long	0xa0000000
.LFUN_8c1f2120_78:
    .short	0x9440
.LFUN_8c1f2120_7a:
    .short	0x0c1e
.LFUN_8c1f2120_7c:
    .long	0x0000c000
.LFUN_8c1f2120_80:
    .long	FUN_0c1eb5a0
.LFUN_8c1f2120_84:
    .long	FUN_8c1f1f60
.LFUN_8c1f2120_88:
    .long	_DAT_0c2f9ac0
    .balign 32
    .size FUN_8c1f2120,.-FUN_8c1f2120
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c1ee120
.LFUN_8c1f21c0_80:
    .long	0xa0000000
.LFUN_8c1f21c0_84:
    .short	0x9440
.LFUN_8c1f21c0_86:
    .short	0x0c1e
.LFUN_8c1f21c0_88:
    .long	FUN_0c1eb6c0
.LFUN_8c1f21c0_8c:
    .long	FUN_8c1f1f60
.LFUN_8c1f21c0_90:
    .long	_DAT_0c2f9ac0
    .balign 32
    .size FUN_8c1f21c0,.-FUN_8c1f21c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2fa104
.LFUN_8c1f24c0_bc:
    .long	_kdGetPortStatus
.LFUN_8c1f24c0_c0:
    .long	_DAT_0c2f978c
.LFUN_8c1f24c0_c4:
    .long	_DAT_0c22fa30+4
.LFUN_8c1f24c0_c8:
    .long	_kdGetDevice
.LFUN_8c1f24c0_cc:
    .long	_DAT_0c2f99d4
    .balign 32
    .size FUN_8c1f24c0,.-FUN_8c1f24c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2f9a9c
    .balign 32
    .size FUN_8c1f3440,.-FUN_8c1f3440
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ee440,"ax",@progbits
    .align 5
    .global FUN_0c1ee440
    .type FUN_0c1ee440,@function
FUN_0c1ee440:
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
    mov.l	.LFUN_0c1ee440_174,r2
    or	r2,r1
    or	r1,r7
    mov	r6,r1
    add	#3,r1
    mov.l	.LFUN_0c1ee440_178,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_0c1ee440_3c
    mov.l	.LFUN_0c1ee440_17c,r1
    and	r1,r7
    mov.l	.LFUN_0c1ee440_180,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_0c1ee440_66
    nop
.LFUN_0c1ee440_3c:
    mov	r6,r1
    add	#3,r1
    mov.l	.LFUN_0c1ee440_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_0c1ee440_5a
    mov.l	.LFUN_0c1ee440_188,r1
    or	r1,r7
    mov.l	.LFUN_0c1ee440_180,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_0c1ee440_66
    nop
.LFUN_0c1ee440_5a:
    mov.l	.LFUN_0c1ee440_180,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1ee440_66
    mov.l	.LFUN_0c1ee440_17c,r1
    and	r1,r7
.LFUN_0c1ee440_66:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_0c1ee440_178,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hs	r1,r2
    bf	.LFUN_0c1ee440_86
    mov.l	.LFUN_0c1ee440_18c,r1
    and	r1,r7
    mov.l	.LFUN_0c1ee440_190,r2
    mov	#1,r1
    mov.b	r1,@(r0,r2)
    bra	.LFUN_0c1ee440_b0
    nop
.LFUN_0c1ee440_86:
    mov	r6,r1
    add	#2,r1
    mov.l	.LFUN_0c1ee440_184,r3
    mov.b	@r1,r2
    extu.b	r2,r2
    mov.b	@r3,r1
    extu.b	r1,r1
    cmp/hi	r1,r2
    bt	.LFUN_0c1ee440_a4
    mov.l	.LFUN_0c1ee440_194,r1
    or	r1,r7
    mov.l	.LFUN_0c1ee440_190,r2
    mov.b	r1,@(r0,r2)
    bra	.LFUN_0c1ee440_b0
    nop
.LFUN_0c1ee440_a4:
    mov.l	.LFUN_0c1ee440_190,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1ee440_b0
    mov.l	.LFUN_0c1ee440_18c,r1
    and	r1,r7
.LFUN_0c1ee440_b0:
    mov.l	.LFUN_0c1ee440_198,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_0c1ee440_ba
    not	r7,r7
.LFUN_0c1ee440_ba:
    mov.l	r7,@(8,r4)
    mov	r4,r3
    add	#24,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_0c1ee440_194,r1
    tst	r1,r2
    bt	.LFUN_0c1ee440_d4
    mov	r6,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_0c1ee440_d6
    nop
.LFUN_0c1ee440_d4:
    mov	#0,r1
.LFUN_0c1ee440_d6:
    mov.w	r1,@r3
    mov	r4,r3
    add	#26,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_0c1ee440_188,r1
    tst	r1,r2
    bt	.LFUN_0c1ee440_f0
    mov	r6,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    bra	.LFUN_0c1ee440_f2
    nop
.LFUN_0c1ee440_f0:
    mov	#0,r1
.LFUN_0c1ee440_f2:
    mov.w	r1,@r3
    mov	r4,r3
    add	#28,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_0c1ee440_19c,r1
    tst	r1,r2
    bt	.LFUN_0c1ee440_10e
    mov	r6,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_0c1ee440_110
    nop
.LFUN_0c1ee440_10e:
    mov	#0,r1
.LFUN_0c1ee440_110:
    mov.w	r1,@r3
    mov	r4,r3
    add	#30,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_0c1ee440_1a0,r1
    tst	r1,r2
    bt	.LFUN_0c1ee440_12c
    mov	r6,r1
    add	#5,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_0c1ee440_12e
    nop
.LFUN_0c1ee440_12c:
    mov	#0,r1
.LFUN_0c1ee440_12e:
    mov.w	r1,@r3
    mov	r4,r3
    add	#32,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_0c1ee440_1a4,r1
    tst	r1,r2
    bt	.LFUN_0c1ee440_14a
    mov	r6,r1
    add	#6,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_0c1ee440_14c
    nop
.LFUN_0c1ee440_14a:
    mov	#0,r1
.LFUN_0c1ee440_14c:
    mov.w	r1,@r3
    mov	r4,r3
    add	#34,r3
    mov.l	@(4,r4),r2
    mov.l	.LFUN_0c1ee440_1a8,r1
    tst	r1,r2
    bt	.LFUN_0c1ee440_168
    mov	r6,r1
    add	#7,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-128,r1
    bra	.LFUN_0c1ee440_16a
    nop
.LFUN_0c1ee440_168:
    mov	#0,r1
.LFUN_0c1ee440_16a:
    mov.w	r1,@r3
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1ee440_174:
    .long	0xffff0000
.LFUN_0c1ee440_178:
    .long	_DAT_0c2fb749
.LFUN_0c1ee440_17c:
    .long	0xfffdffff
.LFUN_0c1ee440_180:
    .long	_DAT_0c2a6fc4
.LFUN_0c1ee440_184:
    .long	_DAT_0c2fb748
.LFUN_0c1ee440_188:
    .long	0x00020000
.LFUN_0c1ee440_18c:
    .long	0xfffeffff
.LFUN_0c1ee440_190:
    .long	_DAT_0c2a6fdc
.LFUN_0c1ee440_194:
    .long	0x00010000
.LFUN_0c1ee440_198:
    .long	_DAT_0c2fb750
.LFUN_0c1ee440_19c:
    .long	0x00040000
.LFUN_0c1ee440_1a0:
    .long	0x00080000
.LFUN_0c1ee440_1a4:
    .long	0x00100000
.LFUN_0c1ee440_1a8:
    .long	0x00200000
    .balign 32
    .size FUN_0c1ee440,.-FUN_0c1ee440
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ee640,"ax",@progbits
    .align 5
    .global FUN_0c1ee640
    .type FUN_0c1ee640,@function
FUN_0c1ee640:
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
    bt	.LFUN_0c1ee640_2e
    mov	r14,r4
    mov.l	.LFUN_0c1ee640_80,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LFUN_0c1ee640_2e
    mov	#0,r1
    mov.l	r1,@(4,r8)
    mov.l	r1,@r8
    bra	.LFUN_0c1ee640_6e
    nop
.LFUN_0c1ee640_2e:
    mov.l	.LFUN_0c1ee640_84,r1
    mov	#5,r4
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_0c1ee640_60
    mov.l	.LFUN_0c1ee640_88,r1
    mov.l	@r14,r4
    jsr	@r1
    nop
    mov.l	r0,@(4,r8)
    bra	.LFUN_0c1ee640_64
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ee640_60:
    mov.l	@r14,r1
    mov.l	r1,@(4,r8)
.LFUN_0c1ee640_64:
    mov.l	@(4,r8),r1
    mov.l	r1,@r8
    mov	r9,r1
    add	#20,r1
    mov.l	r1,@(36,r8)
.LFUN_0c1ee640_6e:
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ee640_80:
    .long	_kdDevGetGunInfo+44
.LFUN_0c1ee640_84:
    .long	_kdSetBlockWriteEx+40
.LFUN_0c1ee640_88:
    .long	FUN_0c1ee600
    .balign 32
    .size FUN_0c1ee640,.-FUN_0c1ee640
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c303e30
.LFUN_8c20df60_80:
    .long	FUN_0c20d740
.LFUN_8c20df60_84:
    .long	_DAT_0c303e70
.LFUN_8c20df60_88:
    .long	_DAT_0c303eb0
    .balign 32
    .size FUN_8c20df60,.-FUN_8c20df60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c205840,"ax",@progbits
    .align 5
    .global FUN_0c205840
    .type FUN_0c205840,@function
FUN_0c205840:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r3
    mov	#0,r8
    mov.l	.LFUN_0c205840_190,r1
    mov	r7,r2
    and	r1,r2
    extu.b	r7,r7
    mov.w	.LFUN_0c205840_182,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_20
    mov.w	.LFUN_0c205840_184,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_26
.LFUN_0c205840_20:
    mov	#3,r1
    bra	.LFUN_0c205840_28
    nop
.LFUN_0c205840_26:
    mov	#2,r1
.LFUN_0c205840_28:
    mov.l	r1,@r4
    mov.w	.LFUN_0c205840_186,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_36
    mov.w	.LFUN_0c205840_188,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_60
.LFUN_0c205840_36:
    mov.l	.LFUN_0c205840_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_0c205840_48
    mov.l	r0,@(4,r4)
    bra	.LFUN_0c205840_4c
    nop
.LFUN_0c205840_48:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_0c205840_4c:
    mov.l	.LFUN_0c205840_198,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_0c205840_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c205840_60:
    mov.w	.LFUN_0c205840_18a,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_6c
    mov.w	.LFUN_0c205840_18c,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_a0
.LFUN_0c205840_6c:
    mov.l	.LFUN_0c205840_194,r1
    mov.l	@r1,r1
    add	#124,r1
    mov.l	@(36,r1),r0
    cmp/eq	#3,r0
    bf	.LFUN_0c205840_7e
    mov.l	r0,@(4,r4)
    bra	.LFUN_0c205840_82
    nop
.LFUN_0c205840_7e:
    mov	#1,r1
    mov.l	r1,@(4,r4)
.LFUN_0c205840_82:
    mov.l	.LFUN_0c205840_19c,r1
    mov.l	r1,@(8,r4)
    bra	.LFUN_0c205840_162
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c205840_a0:
    mov	#1,r1
    mov.l	r1,@(4,r4)
    mov	#4,r1
    cmp/hi	r1,r7
    bt	.LFUN_0c205840_160
    mova	.LFUN_0c205840_b4,r0
    mov.b	@(r0,r7),r1
    extu.b	r1,r1
    braf	r1
    nop
.LFUN_0c205840_b4:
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
.LFUN_0c205840_160:
    mov	#4,r8
.LFUN_0c205840_162:
    mov.l	r5,@(12,r4)
    mov.l	r3,@(16,r4)
    mov	r5,r0
    cmp/eq	#64,r0
    bt	.LFUN_0c205840_1fe
    mov	#64,r1
    cmp/gt	r1,r5
    bt	.LFUN_0c205840_1e0
    cmp/eq	#16,r0
    bt	.LFUN_0c205840_1fe
    mov	#16,r1
    cmp/gt	r1,r5
    bt	.LFUN_0c205840_1c0
    cmp/eq	#8,r0
    bra	.LFUN_0c205840_1fa
    nop
.LFUN_0c205840_182:
    .short	0x1000
.LFUN_0c205840_184:
    .short	0x1100
.LFUN_0c205840_186:
    .short	0x0500
.LFUN_0c205840_188:
    .short	0x0600
.LFUN_0c205840_18a:
    .short	0x0700
.LFUN_0c205840_18c:
    .short	0x0800
    nop
.LFUN_0c205840_190:
    .long	0x0000ff00
.LFUN_0c205840_194:
    .long	_kmiHardwareResource
.LFUN_0c205840_198:
    .long	0x28000000
.LFUN_0c205840_19c:
    .long	0x30000000
.LFUN_0c205840_1a0:
    .long	0x08000000
.LFUN_0c205840_1a4:
    .long	0x10000000
.LFUN_0c205840_1a8:
    .long	0x18000000
.LFUN_0c205840_1ac:
    .long	0x20000000
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c205840_1c0:
    mov	r5,r0
    cmp/eq	#32,r0
    bra	.LFUN_0c205840_1fa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c205840_1e0:
    mov.w	.LFUN_0c205840_250,r1
    cmp/eq	r1,r5
    bt	.LFUN_0c205840_1fe
    cmp/gt	r1,r5
    bt	.LFUN_0c205840_1f0
    add	#-128,r1
    bra	.LFUN_0c205840_1f8
    nop
.LFUN_0c205840_1f0:
    mov.w	.LFUN_0c205840_252,r1
    cmp/eq	r1,r5
    bt	.LFUN_0c205840_1fe
    mov.w	.LFUN_0c205840_254,r1
.LFUN_0c205840_1f8:
    cmp/eq	r1,r5
.LFUN_0c205840_1fa:
    bt	.LFUN_0c205840_1fe
    mov	#4,r8
.LFUN_0c205840_1fe:
    mov	r3,r0
    cmp/eq	#64,r0
    bt	.LFUN_0c205840_26e
    mov	#64,r1
    cmp/gt	r1,r3
    bt	.LFUN_0c205840_240
    cmp/eq	#16,r0
    bt	.LFUN_0c205840_26e
    mov	#16,r1
    cmp/gt	r1,r3
    bt	.LFUN_0c205840_21a
    cmp/eq	#8,r0
    bra	.LFUN_0c205840_26a
    nop
.LFUN_0c205840_21a:
    mov	r3,r0
    cmp/eq	#32,r0
    bra	.LFUN_0c205840_26a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c205840_240:
    mov.w	.LFUN_0c205840_250,r1
    cmp/eq	r1,r3
    bt	.LFUN_0c205840_26e
    cmp/gt	r1,r3
    bt	.LFUN_0c205840_260
    add	#-128,r1
    bra	.LFUN_0c205840_268
    nop
.LFUN_0c205840_250:
    .short	0x0100
.LFUN_0c205840_252:
    .short	0x0200
.LFUN_0c205840_254:
    .short	0x0400
    nop
    nop
    nop
    nop
    nop
.LFUN_0c205840_260:
    mov.w	.LFUN_0c205840_340,r1
    cmp/eq	r1,r3
    bt	.LFUN_0c205840_26e
    mov.w	.LFUN_0c205840_342,r1
.LFUN_0c205840_268:
    cmp/eq	r1,r3
.LFUN_0c205840_26a:
    bt	.LFUN_0c205840_26e
    mov	#4,r8
.LFUN_0c205840_26e:
    mov.w	.LFUN_0c205840_344,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_292
    mov.w	.LFUN_0c205840_346,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_292
    mov.w	.LFUN_0c205840_348,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_292
    mov.w	.LFUN_0c205840_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_292
    mov.w	.LFUN_0c205840_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_292
    cmp/eq	r3,r5
    bt	.LFUN_0c205840_292
    mov	#4,r8
.LFUN_0c205840_292:
    mov	#0,r1
    mov.l	r1,@(24,r4)
    mov.w	.LFUN_0c205840_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2ba
    mov.w	.LFUN_0c205840_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2ba
    mov.w	.LFUN_0c205840_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2ba
    mov.w	.LFUN_0c205840_350,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2ba
    mov.w	.LFUN_0c205840_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2ba
    mov.w	.LFUN_0c205840_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_2c0
.LFUN_0c205840_2ba:
    mov.l	@(24,r4),r0
    or	#1,r0
    mov.l	r0,@(24,r4)
.LFUN_0c205840_2c0:
    mov.w	.LFUN_0c205840_356,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2de
    mov.w	.LFUN_0c205840_34e,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2de
    mov.w	.LFUN_0c205840_358,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2de
    mov.w	.LFUN_0c205840_340,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2de
    mov.w	.LFUN_0c205840_348,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_2e4
.LFUN_0c205840_2de:
    mov.l	@(24,r4),r0
    or	#4,r0
    mov.l	r0,@(24,r4)
.LFUN_0c205840_2e4:
    mov.w	.LFUN_0c205840_35a,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2fc
    mov.w	.LFUN_0c205840_342,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2fc
    mov.w	.LFUN_0c205840_35c,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_2fc
    mov.w	.LFUN_0c205840_350,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_302
.LFUN_0c205840_2fc:
    mov.l	@(24,r4),r0
    or	#12,r0
    mov.l	r0,@(24,r4)
.LFUN_0c205840_302:
    mov.w	.LFUN_0c205840_346,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_30e
    mov.l	@(24,r4),r0
    or	#16,r0
    mov.l	r0,@(24,r4)
.LFUN_0c205840_30e:
    mov.w	.LFUN_0c205840_34a,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_326
    mov.w	.LFUN_0c205840_352,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_326
    mov.w	.LFUN_0c205840_34c,r1
    cmp/eq	r1,r2
    bt	.LFUN_0c205840_326
    mov.w	.LFUN_0c205840_354,r1
    cmp/eq	r1,r2
    bf	.LFUN_0c205840_32c
.LFUN_0c205840_326:
    mov.l	@(24,r4),r0
    or	#36,r0
    mov.l	r0,@(24,r4)
.LFUN_0c205840_32c:
    mov.l	.LFUN_0c205840_360,r1
    jsr	@r1
    nop
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c205840_340:
    .short	0x0200
.LFUN_0c205840_342:
    .short	0x0400
.LFUN_0c205840_344:
    .short	0x0900
.LFUN_0c205840_346:
    .short	0x0b00
.LFUN_0c205840_348:
    .short	0x0d00
.LFUN_0c205840_34a:
    .short	0x0500
.LFUN_0c205840_34c:
    .short	0x0700
.LFUN_0c205840_34e:
    .short	0x0f00
.LFUN_0c205840_350:
    .short	0x1100
.LFUN_0c205840_352:
    .short	0x0600
.LFUN_0c205840_354:
    .short	0x0800
.LFUN_0c205840_356:
    .short	0x0e00
.LFUN_0c205840_358:
    .short	0x0100
.LFUN_0c205840_35a:
    .short	0x0300
.LFUN_0c205840_35c:
    .short	0x1000
    nop
.LFUN_0c205840_360:
    .long	FUN_8c20ff20
    .balign 32
    .size FUN_0c205840,.-FUN_0c205840
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c230940+100
.LFUN_8c210160_a8:
    .long	_DAT_0c230940+72
    .balign 32
    .size FUN_8c210160,.-FUN_8c210160
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c2309ec+44
.LFUN_8c210220_44:
    .long	FUN_0c20d840
    .balign 32
    .size FUN_8c210220,.-FUN_8c210220
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c230940+100
.LFUN_8c210420_84:
    .long	_DAT_0c230a9c
.LFUN_8c210420_88:
    .long	_DAT_0c230940+72
.LFUN_8c210420_8c:
    .long	_DAT_0c230a70
.LFUN_8c210420_90:
    .long	FUN_0c20d840
    .balign 32
    .size FUN_8c210420,.-FUN_8c210420
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c304118
    .balign 32, 0
    .size FUN_8c220a40,.-FUN_8c220a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c25aee4
.LFUN_8c2221a0_c0:
    .long	_isnanf
.LFUN_8c2221a0_c4:
    .long	_DAT_0c230e9c
.LFUN_8c2221a0_c8:
    .long	0x7fffffff
.LFUN_8c2221a0_cc:
    .long	FUN_8c222500
.LFUN_8c2221a0_d0:
    .long	_DAT_0c304118
    .balign 32
    .size FUN_8c2221a0,.-FUN_8c2221a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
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
    .long	_DAT_0c230ee8
    .balign 32, 0
    .size FUN_8c222680,.-FUN_8c222680
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1e1a40,"ax",@progbits
    .align 5
    .global FUN_8c1e1a40
    .type FUN_8c1e1a40,@function
FUN_8c1e1a40:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_8c1e1a40_64,r2
    mov	#0,r1
    mov.w	r1,@r2
    mov.w	.LFUN_8c1e1a40_60,r1
    and	r4,r1
    tst	r1,r1
    bt.s	.LFUN_8c1e1a40_18
    mov	r15,r14
    mov	#1,r1
    mov.w	r1,@r2
.LFUN_8c1e1a40_18:
    mov.l	.LFUN_8c1e1a40_68,r2
    mov	#0,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1e1a40_6c,r1
    tst	r1,r4
    bt.s	.LFUN_8c1e1a40_28
    mov	#1,r1
    mov.w	r1,@r2
.LFUN_8c1e1a40_28:
    mov.l	.LFUN_8c1e1a40_70,r1
    mov	r1,r2
    add	#8,r2
    add	#10,r1
    mov.w	@r1,r5
    mov.l	.LFUN_8c1e1a40_74,r1
    jsr	@r1
    mov.w	@r2,r4
    mov.l	.LFUN_8c1e1a40_78,r1
    mov.l	@(4,r1),r5
    mov.l	@(8,r1),r6
    mov.l	.LFUN_8c1e1a40_7c,r2
    jsr	@r2
    mov.l	@r1,r4
    mov.l	.LFUN_8c1e1a40_80,r2
    mov.l	.LFUN_8c1e1a40_84,r1
    fmov	@r1,fr5
    mov.l	.LFUN_8c1e1a40_88,r1
    fmov	@r1,fr6
    mov.l	.LFUN_8c1e1a40_8c,r1
    fmov	@r1,fr7
    mov.l	.LFUN_8c1e1a40_90,r1
    jsr	@r1
    fmov	@r2,fr4
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_8c1e1a40_60:
    .short	0x0080
    nop
.LFUN_8c1e1a40_64:
    .long	_DAT_0c2f8580
.LFUN_8c1e1a40_68:
    .long	_DAT_0c2f8582
.LFUN_8c1e1a40_6c:
    .long	0x00008000
.LFUN_8c1e1a40_70:
    .long	_DAT_0c2f8578
.LFUN_8c1e1a40_74:
    .long	_kmChangeDisplayFilterMode
.LFUN_8c1e1a40_78:
    .long	_DAT_0c25a554
.LFUN_8c1e1a40_7c:
    .long	_localeconv
.LFUN_8c1e1a40_80:
    .short	0x93d8
    mac.l	@r2+,@r12+
.LFUN_8c1e1a40_84:
    .long	_DAT_0c2f9460+4
.LFUN_8c1e1a40_88:
    .long	_DAT_0c2f9390
.LFUN_8c1e1a40_8c:
    .long	_DAT_0c2f9460
.LFUN_8c1e1a40_90:
    .long	_SetMT7Viewport__Q37shenmue2dc3sdkffff
    .balign 32
    .size FUN_8c1e1a40,.-FUN_8c1e1a40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1e1ae0,"ax",@progbits
    .align 5
    .global FUN_8c1e1ae0
    .type FUN_8c1e1ae0,@function
FUN_8c1e1ae0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov.l	.LFUN_8c1e1ae0_18,r1
    jsr	@r1
    mov	r14,r4
    mov.l	@r14+,r0
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_8c1e1ae0_18:
    .long	_kmGetCurrentScanline
    .balign 32
    .size FUN_8c1e1ae0,.-FUN_8c1e1ae0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1d9660,"ax",@progbits
    .align 5
    .global FUN_0c1d9660
    .type FUN_0c1d9660,@function
FUN_0c1d9660:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1d9660_10,r1
    mov.l	@r1,r1
    mov.l	r1,@(4,r4)
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_0c1d9660_10:
    .long	_DAT_0c25a54c
    .balign 32
    .size FUN_0c1d9660,.-FUN_0c1d9660
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1dace0,"ax",@progbits
    .align 5
    .global FUN_0c1dace0
    .type FUN_0c1dace0,@function
FUN_0c1dace0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1dace0_14,r1
    mov.l	@(40,r1),r1
    mov	r1,r0
    shll2	r0
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    nop
.LFUN_0c1dace0_14:
    .long	__nj_SystemConfigStruct_
    .balign 32
    .size FUN_0c1dace0,.-FUN_0c1dace0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1dad00,"ax",@progbits
    .align 5
    .global FUN_0c1dad00
    .type FUN_0c1dad00,@function
FUN_0c1dad00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1dad00_10,r1
    mov.l	@(8,r1),r0
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    nop
.LFUN_0c1dad00_10:
    .long	__Q37shenmue2dc3sdk.g_systemMetrics+64
    .balign 32
    .size FUN_0c1dad00,.-FUN_0c1dad00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1dad20,"ax",@progbits
    .align 5
    .global FUN_0c1dad20
    .type FUN_0c1dad20,@function
FUN_0c1dad20:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1dad20_10,r1
    mov.l	@(12,r1),r0
    mov	r14,r15
    rts
    mov.l	@r15+,r14
    nop
.LFUN_0c1dad20_10:
    .long	__Q37shenmue2dc3sdk.g_systemMetrics+64
    .balign 32
    .size FUN_0c1dad20,.-FUN_0c1dad20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1dad60,"ax",@progbits
    .align 5
    .global FUN_0c1dad60
    .type FUN_0c1dad60,@function
FUN_0c1dad60:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_0c1dad60_14,r1
    mov.l	.LFUN_0c1dad60_18,r4
    jsr	@r1
    mov	r15,r14
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.LFUN_0c1dad60_14:
    .long	FUN_8c20c3e0
.LFUN_0c1dad60_18:
    .long	__nj_vertex_buffer_
    .balign 32
    .size FUN_0c1dad60,.-FUN_0c1dad60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef240,"ax",@progbits
    .align 5
    .global FUN_0c1ef240
    .type FUN_0c1ef240,@function
FUN_0c1ef240:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ef240_40,r1
    mov.l	@r1,r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_0c1ef240_1e
    mov.l	.LFUN_0c1ef240_44,r8
    mov.l	@r8,r4
    mov.l	.LFUN_0c1ef240_48,r1
    jsr	@r1
    nop
    mov.l	r0,@r8
.LFUN_0c1ef240_1e:
    mov.l	.LFUN_0c1ef240_40,r1
    mov.l	@r1,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_0c1ef240_32
    mov.l	.LFUN_0c1ef240_4c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_0c1ef240_44,r1
    mov.l	r0,@r1
.LFUN_0c1ef240_32:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ef240_40:
    .long	_DAT_0c2fb7c0
.LFUN_0c1ef240_44:
    .long	_DAT_0c2fb7b8
.LFUN_0c1ef240_48:
    .long	FUN_0c1ef700
.LFUN_0c1ef240_4c:
    .long	FUN_0c1ef7c0
    .balign 32
    .size FUN_0c1ef240,.-FUN_0c1ef240
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef480,"ax",@progbits
    .align 5
    .global FUN_0c1ef480
    .type FUN_0c1ef480,@function
FUN_0c1ef480:
    mov.l	r14,@-r15
    add	#-48,r15
    mov	r15,r14
    mov	#0,r1
    mov.l	r1,@r14
    mov	#31,r1
    mov.l	r1,@(4,r14)
    mov	#59,r1
    mov.l	r1,@(8,r14)
    mov	#90,r1
    mov.l	r1,@(12,r14)
    mov	#120,r1
    mov.l	r1,@(16,r14)
    add	#31,r1
    mov.l	r1,@(20,r14)
    add	#30,r1
    mov.l	r1,@(24,r14)
    add	#31,r1
    mov.l	r1,@(28,r14)
    add	#31,r1
    mov.l	r1,@(32,r14)
    add	#30,r1
    mov.l	r1,@(36,r14)
    add	#31,r1
    mov.l	r1,@(40,r14)
    add	#30,r1
    mov.l	r1,@(44,r14)
    mov.w	@r4,r1
    extu.w	r1,r1
    mov.w	.LFUN_0c1ef480_ba,r2
    add	r2,r1
    mov.w	.LFUN_0c1ef480_bc,r2
    mul.l	r2,r1
    sts	macl,r3
    mov	r1,r0
    add	#2,r0
    mov	r0,r1
    shlr2	r1
    add	r1,r3
    and	#3,r0
    tst	r0,r0
    bf	.LFUN_0c1ef480_62
    mov	r4,r1
    add	#2,r1
    mov.b	@r1,r2
    mov	#2,r1
    cmp/hi	r1,r2
    bt	.LFUN_0c1ef480_62
    add	#-1,r3
.LFUN_0c1ef480_62:
    mov	r4,r1
    add	#2,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    add	r1,r3
    add	#-1,r3
    mov	r4,r1
    add	#3,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	r1,r3
    mov	#24,r1
    mul.l	r1,r3
    sts	macl,r2
    mov	r4,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	r1,r2
    mov	#60,r3
    mul.l	r3,r2
    sts	macl,r2
    mov	r4,r1
    add	#5,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	r1,r2
    mul.l	r3,r2
    sts	macl,r2
    mov	r4,r1
    add	#6,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    add	r1,r2
    mov.l	r2,@r5
    add	#48,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1ef480_ba:
    .short	0xf862
.LFUN_0c1ef480_bc:
    .short	0x016d
    .balign 32
    .size FUN_0c1ef480,.-FUN_0c1ef480
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef540,"ax",@progbits
    .align 5
    .global FUN_0c1ef540
    .type FUN_0c1ef540,@function
FUN_0c1ef540:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-48,r15
    mov	r15,r14
    mov	r4,r6
    mov	r5,r9
    mov	#0,r1
    mov.l	r1,@r14
    mov	#31,r1
    mov.l	r1,@(4,r14)
    mov	#59,r1
    mov.l	r1,@(8,r14)
    mov	#90,r1
    mov.l	r1,@(12,r14)
    mov	#120,r1
    mov.l	r1,@(16,r14)
    add	#31,r1
    mov.l	r1,@(20,r14)
    add	#30,r1
    mov.l	r1,@(24,r14)
    add	#31,r1
    mov.l	r1,@(28,r14)
    add	#31,r1
    mov.l	r1,@(32,r14)
    add	#30,r1
    mov.l	r1,@(36,r14)
    add	#31,r1
    mov.l	r1,@(40,r14)
    add	#30,r1
    mov.l	r1,@(44,r14)
    mov	r9,r8
    add	#6,r8
    mov	#60,r5
    mov.l	.LFUN_0c1ef540_1ac,r2
    jsr	@r2
    nop
    sts	fpul,r3
    mov	#60,r7
    mul.l	r7,r3
    sts	macl,r1
    sub	r1,r6
    mov.b	r6,@r8
    mov	r9,r6
    add	#5,r6
    mov	r3,r4
    mov	r7,r5
    jsr	@r2
    nop
    sts	fpul,r2
    mul.l	r7,r2
    sts	macl,r1
    sub	r1,r3
    mov.b	r3,@r6
    mov	r9,r7
    add	#4,r7
    mov.l	.LFUN_0c1ef540_1b0,r1
    mov.l	@r1,r1
    dmulu.l	r1,r2
    sts	mach,r3
    shlr2	r3
    shlr2	r3
    mov	#24,r1
    mul.l	r1,r3
    sts	macl,r1
    sub	r1,r2
    mov.b	r2,@r7
    mov.l	.LFUN_0c1ef540_1b4,r1
    dmulu.l	r1,r3
    sts	mach,r2
    mov	r3,r1
    sub	r2,r1
    shlr	r1
    add	r1,r2
    shlr8	r2
    mov.w	.LFUN_0c1ef540_1a4,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r3
    mov	r2,r1
    add	#1,r1
    shlr2	r1
    cmp/hi	r3,r1
    bt	.LFUN_0c1ef540_b6
    sub	r1,r3
    mov.w	.LFUN_0c1ef540_1a6,r1
    add	r2,r1
    mov.w	r1,@r9
    bra	.LFUN_0c1ef540_d2
    nop
.LFUN_0c1ef540_b6:
    mov.w	.LFUN_0c1ef540_1a4,r1
    add	r1,r3
    mov	r2,r1
    add	#1,r1
    shlr2	r1
    sub	r1,r3
    mov.w	.LFUN_0c1ef540_1a8,r1
    mov	r2,r0
    add	r1,r0
    mov.w	r0,@r9
    and	#3,r0
    tst	r0,r0
    bf	.LFUN_0c1ef540_d2
    add	#1,r3
.LFUN_0c1ef540_d2:
    mov	#1,r7
    mov.w	@r9,r0
    and	#3,r0
    tst	r0,r0
    bf	.LFUN_0c1ef540_120
    mov	#31,r1
    cmp/hs	r1,r3
    bf	.LFUN_0c1ef540_13a
    mov	#2,r7
    mov.l	@(8,r14),r1
    add	#1,r1
    cmp/hs	r1,r3
    bf	.LFUN_0c1ef540_13a
    mov	#11,r2
.LFUN_0c1ef540_ee:
    add	#1,r7
    cmp/hi	r2,r7
    bt	.LFUN_0c1ef540_13a
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    add	#1,r1
    cmp/hs	r1,r3
    bt	.LFUN_0c1ef540_ee
    bra	.LFUN_0c1ef540_13a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ef540_120:
    mov	#1,r7
    mov.l	@(4,r14),r1
    cmp/hs	r1,r3
    bf	.LFUN_0c1ef540_13a
    mov	#11,r2
.LFUN_0c1ef540_12a:
    add	#1,r7
    cmp/hi	r2,r7
    bt	.LFUN_0c1ef540_13a
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    cmp/hs	r1,r3
    bt	.LFUN_0c1ef540_12a
.LFUN_0c1ef540_13a:
    mov	r9,r2
    add	#2,r2
    mov.b	r7,@r2
    mov	r9,r6
    add	#3,r6
    mov	r7,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.b	@(r0,r14),r1
    sub	r1,r3
    mov	r3,r1
    add	#1,r1
    mov.b	r1,@r6
    mov.w	@r9,r0
    and	#3,r0
    tst	r0,r0
    bf	.LFUN_0c1ef540_168
    mov.b	@r2,r2
    mov	#2,r1
    cmp/hi	r1,r2
    bf	.LFUN_0c1ef540_168
    mov.b	r3,@r6
.LFUN_0c1ef540_168:
    mov	r9,r1
    mov.w	@r1+,r4
    mov.b	@r1,r5
    extu.b	r5,r5
    mov	r9,r1
    add	#3,r1
    mov.b	@r1,r6
    extu.b	r6,r6
    mov.l	.LFUN_0c1ef540_1b8,r1
    extu.w	r4,r4
    jsr	@r1
    nop
    mov	r9,r1
    add	#7,r1
    mov.b	r0,@r1
    mov.l	.LFUN_0c1ef540_1bc,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r9,r1
    add	#8,r1
    mov.b	r0,@r1
    add	#48,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_0c1ef540_1a4:
    .short	0x016d
.LFUN_0c1ef540_1a6:
    .short	0x079e
.LFUN_0c1ef540_1a8:
    .short	0x079d
    nop
.LFUN_0c1ef540_1ac:
    .long	___udivsi3_i4
.LFUN_0c1ef540_1b0:
    .long	_DAT_0c22fc54
.LFUN_0c1ef540_1b4:
    .long	0x6719f361
.LFUN_0c1ef540_1b8:
    .long	FUN_0c1ef9c0
.LFUN_0c1ef540_1bc:
    .long	FUN_0c1efa20
    .size FUN_0c1ef540,.-FUN_0c1ef540
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ef700,"ax",@progbits
    .align 5
    .global FUN_0c1ef700
    .type FUN_0c1ef700,@function
FUN_0c1ef700:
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
    mov	r4,r11
    mov.l	r11,@(8,r14)
    mov	#0,r9
    mov	r14,r10
    mov.l	.LFUN_0c1ef700_a4,r13
    mov	#1,r12
.LFUN_0c1ef700_20:
    mov	r9,r8
    shll2	r8
    mov	r8,r4
    add	r10,r4
    jsr	@r13
    nop
    tst	r0,r0
    bt	.LFUN_0c1ef700_34
    mov	r8,r0
    mov.l	r11,@(r0,r10)
.LFUN_0c1ef700_34:
    add	#1,r9
    cmp/gt	r12,r9
    bf	.LFUN_0c1ef700_20
    mov	#0,r7
    mov	#0,r9
    mov	r14,r1
    mov.l	@r14,r2
    mov.l	@(4,r1),r1
    bra	.LFUN_0c1ef700_7a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ef700_60:
    add	#1,r9
    cmp/pl	r9
    bt	.LFUN_0c1ef700_80
    mov	r9,r2
    shll2	r2
    mov	r14,r3
    mov	r9,r1
    add	#1,r1
    shll2	r1
    mov	r2,r0
    mov.l	@(r0,r3),r2
    mov	r1,r0
    mov.l	@(r0,r3),r1
.LFUN_0c1ef700_7a:
    cmp/eq	r1,r2
    bt	.LFUN_0c1ef700_60
    mov	#1,r7
.LFUN_0c1ef700_80:
    tst	r7,r7
    bf	.LFUN_0c1ef700_88
    mov.l	@r14,r1
    mov.l	r1,@(8,r14)
.LFUN_0c1ef700_88:
    mov.l	@(8,r14),r0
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
    nop
.LFUN_0c1ef700_a4:
    .long	FUN_0c1ef880
    .balign 32
    .size FUN_0c1ef700,.-FUN_0c1ef700
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1fe320,"ax",@progbits
    .align 5
    .global FUN_0c1fe320
    .type FUN_0c1fe320,@function
FUN_0c1fe320:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1fe320_5c,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r8
    mov.l	.LFUN_0c1fe320_60,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_0c1fe320_64,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.b	@r9,r1
    tst	r1,r1
    bt	.LFUN_0c1fe320_48
    mov.l	.LFUN_0c1fe320_68,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_0c1fe320_48
    mov.l	@r10,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_0c1fe320_48
    mov	#1,r0
    bra	.LFUN_0c1fe320_4a
    nop
.LFUN_0c1fe320_48:
    mov	#0,r0
.LFUN_0c1fe320_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1fe320_5c:
    .long	_DAT_0c2308d4
.LFUN_0c1fe320_60:
    .long	_kdGetDevice
.LFUN_0c1fe320_64:
    .long	_kdGetPortStatus
.LFUN_0c1fe320_68:
    .long	_kdDevGetLCDInfo+82
    .balign 32, 0
    .size FUN_0c1fe320,.-FUN_0c1fe320
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c206120,"ax",@progbits
    .align 5
    .global FUN_0c206120
    .type FUN_0c206120,@function
FUN_0c206120:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    add	#4,r8
    mov.l	.LFUN_0c206120_38,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov.l	.LFUN_0c206120_3c,r1
    shll2	r0
    mov.l	@(r0,r1),r6
    mov.l	.LFUN_0c206120_40,r1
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
.LFUN_0c206120_38:
    .long	FUN_8c20fd20
.LFUN_0c206120_3c:
    .long	_DAT_0c2309ec+44
.LFUN_0c206120_40:
    .long	FUN_8c217ac0
    nop
    nop
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_0c206120_d4,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_0c206120_9c
    mov.l	.LFUN_0c206120_d8,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_0c206120_ce,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_0c206120_b2
    nop
.LFUN_0c206120_9c:
    mov.l	.LFUN_0c206120_dc,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_0c206120_d0,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_0c206120_b2
    add	#16,r6
.LFUN_0c206120_b2:
    mov.l	.LFUN_0c206120_e0,r1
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
.LFUN_0c206120_ce:
    .short	0x080a
.LFUN_0c206120_d0:
    .short	0x0800
    nop
.LFUN_0c206120_d4:
    .long	FUN_8c20fd20
.LFUN_0c206120_d8:
    .long	_DAT_0c230a9c
.LFUN_0c206120_dc:
    .long	_DAT_0c230a70
.LFUN_0c206120_e0:
    .long	FUN_0c20d840
    nop
    nop
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r6,r8
    mov	r7,r9
    mov	r5,r11
    mov	r4,r10
    mov.l	.LFUN_0c206120_174,r1
    mov	r8,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r9,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_0c206120_13c
    mov.l	.LFUN_0c206120_178,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_0c206120_16e,r1
    mov	r2,r6
    add	r1,r6
    bra	.LFUN_0c206120_152
    nop
.LFUN_0c206120_13c:
    mov.l	.LFUN_0c206120_17c,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r2
    mov.w	.LFUN_0c206120_170,r1
    mov	r2,r6
    add	r1,r6
    mov	r8,r0
    cmp/eq	#8,r0
    bf	.LFUN_0c206120_152
    add	#16,r6
.LFUN_0c206120_152:
    mov.l	.LFUN_0c206120_180,r1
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
.LFUN_0c206120_16e:
    .short	0x080a
.LFUN_0c206120_170:
    .short	0x0800
    nop
.LFUN_0c206120_174:
    .long	FUN_8c20fd20
.LFUN_0c206120_178:
    .long	_DAT_0c230a9c
.LFUN_0c206120_17c:
    .long	_DAT_0c230a70
.LFUN_0c206120_180:
    .long	FUN_8c217ac0
    .balign 32
    .size FUN_0c206120,.-FUN_0c206120
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c206360,"ax",@progbits
    .align 5
    .global FUN_0c206360
    .type FUN_0c206360,@function
FUN_0c206360:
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
    mov.l	.LFUN_0c206360_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_0c206360_3e
    mov.l	.LFUN_0c206360_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_0c206360_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_0c206360_4a
    nop
.LFUN_0c206360_3e:
    mov.l	.LFUN_0c206360_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_0c206360_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_0c206360_4a:
    mov.l	.LFUN_0c206360_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    mov.w	.LFUN_0c206360_7a,r1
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
.LFUN_0c206360_7a:
    .short	0x0800
.LFUN_0c206360_7c:
    .long	FUN_8c20fd20
.LFUN_0c206360_80:
    .long	_DAT_0c230940+100
.LFUN_0c206360_84:
    .long	_DAT_0c230a9c
.LFUN_0c206360_88:
    .long	_DAT_0c230940+72
.LFUN_0c206360_8c:
    .long	_DAT_0c230a70
.LFUN_0c206360_90:
    .long	FUN_8c217ac0
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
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
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    .balign 32
    .size FUN_0c206360,.-FUN_0c206360
#endif

#endif
