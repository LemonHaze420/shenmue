#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1e2540,"ax",@progbits
    .align 5
    .global FUN_8c1e2540
    .type FUN_8c1e2540,@function
FUN_8c1e2540:
    mov.l	r14,@-r15
    mov	r15,r14
    stc	sr,r0
    mov.w	.LFUN_8c1e2540_c2,r1
    and	r1,r0
    or	#224,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1e2540_c4,r3
    mov.b	@r3,r0
    mov.l	.LFUN_8c1e2540_c8,r2
    mov	#1,r1
    mov.b	r1,@r2
    add	#16,r2
    mov	#2,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1e2540_cc,r1
    mov	#-1,r2
    mov.l	r2,@r1
    add	#4,r1
    mov.l	r2,@r1
    or	#1,r0
    mov.b	r0,@r3
    mov.l	.LFUN_8c1e2540_d0,r1
    mova	.LFUN_8c1e2540_d4,r0
    fmov	@r0,fr1
    fmov	fr1,@r1
    stc	sr,r1
    mov.w	.LFUN_8c1e2540_c2,r2
    and	r2,r1
    ldc	r1,sr
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e2540_c2:
    .short	0xff0f
.LFUN_8c1e2540_c4:
    .long	0xffd80004
.LFUN_8c1e2540_c8:
    .long	0xffd80000
.LFUN_8c1e2540_cc:
    .long	0xffd80008
.LFUN_8c1e2540_d0:
    .long	__Q37shenmue2dc3sdk.g_timerMicrosecondsPerTick
.LFUN_8c1e2540_d4:
    .long	0x3fa3d70a
    .long	0x00090009
    .long	0x00090009
    .long	0x6ef32fe6
    .long	0x91210002
    .long	0xcbe02019
    .long	0xe104400e
    .long	0x8b003416
    .short	0xe402
.LFUN_8c1e2540_f6:
    mov.l	.LFUN_8c1e2540_130,r3
    mov.b	@r3,r0
    mov.l	.LFUN_8c1e2540_134,r2
    mov	#1,r1
    mov.b	r1,@r2
.LFUN_8c1e2540_100:
    .long	0x2141d10d
    add	#-8,r1
    mov	#-1,r2
    mov.l	r2,@r1
    add	#4,r1
    mov.l	r2,@r1
    or	#1,r0
    mov.b	r0,@r3
    mov.l	.LFUN_8c1e2540_13c,r2
    mov.l	.LFUN_8c1e2540_140,r1
    mov	r4,r0
    shll2	r0
    fmov	@(r0,r1),fr1
    fmov	fr1,@r2
    stc	sr,r1
    mov.w	.LFUN_8c1e2540_12c,r2
    and	r2,r1
    ldc	r1,sr
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e2540_12c:
    .short	0xff0f
    nop
.LFUN_8c1e2540_130:
    .long	0xffd80004
.LFUN_8c1e2540_134:
    .long	0xffd80000
.LFUN_8c1e2540_138:
    .long	0xffd80010
.LFUN_8c1e2540_13c:
    .long	__Q37shenmue2dc3sdk.g_timerMicrosecondsPerTick
.LFUN_8c1e2540_140:
    .long	__Q37shenmue2dc3sdk.g_timerPrescalerMicroseconds
    .balign 32
    .size FUN_8c1e2540,.-FUN_8c1e2540
#endif

#endif
