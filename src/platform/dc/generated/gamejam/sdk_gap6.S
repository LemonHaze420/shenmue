#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1e24c0,"ax",@progbits
    .align 5
    .global FUN_8c1e24c0
    .type FUN_8c1e24c0,@function
FUN_8c1e24c0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_8c1e24c0_30,r1
    mov.l	@r1,r0
    cmp/eq	#1,r0
    bf.s	.LFUN_8c1e24c0_20
    mov	r15,r14
    mov.l	.LFUN_8c1e24c0_34,r1
    jsr	@r1
    nop
    bra	.LFUN_8c1e24c0_26
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1e24c0_20:
    mov.l	.LFUN_8c1e24c0_38,r1
    jsr	@r1
    nop
.LFUN_8c1e24c0_26:
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    nop
.LFUN_8c1e24c0_30:
    .long	_DAT_0c2f4498
.LFUN_8c1e24c0_34:
    .long	_njGetSystemInfo+54
.LFUN_8c1e24c0_38:
    .long	_njInitVertexBuffer
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1e24c0_54,r1
    mov.l	@(4,r1),r2
    mov.l	.LFUN_8c1e24c0_58,r3
    and	r3,r2
    mov.l	r2,@(4,r1)
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e24c0_54:
    .long	__nj_SystemConfigStruct_
.LFUN_8c1e24c0_58:
    .long	0xffefffff
    nop
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1e24c0_74,r1
    mov.l	@(4,r1),r2
    mov.l	.LFUN_8c1e24c0_78,r3
    or	r3,r2
    mov.l	r2,@(4,r1)
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e24c0_74:
    .long	__nj_SystemConfigStruct_
.LFUN_8c1e24c0_78:
    .long	0x00100000
.LFUN_8c1e24c0_7c:
    .short	0x0009
    nop
    mov.l	r14,@-r15
    mov	r15,r14
    stc	sr,r0
    mov.w	.LFUN_8c1e24c0_c2,r1
    and	r1,r0
    or	#224,r0
    ldc	r0,sr
    mov.l	.LFUN_8c1e24c0_c4,r3
    mov.b	@r3,r0
    mov.l	.LFUN_8c1e24c0_c8,r2
    mov	#1,r1
    mov.b	r1,@r2
    add	#16,r2
    mov	#2,r1
    mov.w	r1,@r2
    mov.l	.LFUN_8c1e24c0_cc,r1
    mov	#-1,r2
    mov.l	r2,@r1
    add	#4,r1
    mov.l	r2,@r1
    or	#1,r0
    mov.b	r0,@r3
    mov.l	.LFUN_8c1e24c0_d0,r1
    mova	.LFUN_8c1e24c0_d4,r0
    fmov	@r0,fr1
    fmov	fr1,@r1
    stc	sr,r1
    mov.w	.LFUN_8c1e24c0_c2,r2
    and	r2,r1
    ldc	r1,sr
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e24c0_c2:
    .short	0xff0f
.LFUN_8c1e24c0_c4:
    .long	0xffd80004
.LFUN_8c1e24c0_c8:
    .long	0xffd80000
.LFUN_8c1e24c0_cc:
    .long	0xffd80008
.LFUN_8c1e24c0_d0:
    .long	_DAT_0c2f445c
.LFUN_8c1e24c0_d4:
    .long	0x3fa3d70a
    .long	0x00090009
    .long	0x00090009
    .long	0x6ef32fe6
    .long	0x91210002
    .long	0xcbe02019
    .long	0xe104400e
    .long	0x8b003416
    .short	0xe402
.LFUN_8c1e24c0_f6:
    mov.l	.LFUN_8c1e24c0_130,r3
    mov.b	@r3,r0
    mov.l	.LFUN_8c1e24c0_134,r2
    mov	#1,r1
    mov.b	r1,@r2
.LFUN_8c1e24c0_100:
    .long	0x2141d10d
    add	#-8,r1
    mov	#-1,r2
    mov.l	r2,@r1
    add	#4,r1
    mov.l	r2,@r1
    or	#1,r0
    mov.b	r0,@r3
    mov.l	.LFUN_8c1e24c0_13c,r2
    mov.l	.LFUN_8c1e24c0_140,r1
    mov	r4,r0
    shll2	r0
    fmov	@(r0,r1),fr1
    fmov	fr1,@r2
    stc	sr,r1
    mov.w	.LFUN_8c1e24c0_12c,r2
    and	r2,r1
    ldc	r1,sr
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e24c0_12c:
    .short	0xff0f
    nop
.LFUN_8c1e24c0_130:
    .long	0xffd80004
.LFUN_8c1e24c0_134:
    .long	0xffd80000
.LFUN_8c1e24c0_138:
    .long	0xffd80010
.LFUN_8c1e24c0_13c:
    .long	_DAT_0c2f445c
.LFUN_8c1e24c0_140:
    .long	_DAT_0c25a554+12
    .balign 32
    .size FUN_8c1e24c0,.-FUN_8c1e24c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1e2860,"ax",@progbits
    .align 5
    .global FUN_8c1e2860
    .type FUN_8c1e2860,@function
FUN_8c1e2860:
    mov.l	r14,@-r15
    mov	r15,r14
    lds	r4,fpul
    float	fpul,fr1
    mov.l	.LFUN_8c1e2860_18,r1
    fmov	@r1,fr2
    fmul	fr2,fr1
    ftrc	fr1,fpul
    sts	fpul,r0
    mov	r14,r15
    rts
    mov.l	@r15+,r14
.LFUN_8c1e2860_18:
    .long	_DAT_0c2f445c
    .balign 32
    .size FUN_8c1e2860,.-FUN_8c1e2860
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1e28a0,"ax",@progbits
    .align 5
    .global FUN_8c1e28a0
    .type FUN_8c1e28a0,@function
FUN_8c1e28a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_8c1e28a0_1c,r8
    mov.l	.LFUN_8c1e28a0_20,r1
    jsr	@r1
    mov	r15,r14
    mov.l	r0,@r8
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    mov.l	@r15+,r8
    nop
.LFUN_8c1e28a0_1c:
    .long	_DAT_0c2f4478
.LFUN_8c1e28a0_20:
    .long	_ReadTimerCounter__Q37shenmue2dc3sdkv
    nop
    nop
    nop
    nop
    nop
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
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_8c1e28a0_68,r1
    mov.l	@r1,r8
    mov.l	.LFUN_8c1e28a0_6c,r1
    jsr	@r1
    mov	r15,r14
    mov.l	.LFUN_8c1e28a0_70,r1
    mov	r8,r4
    jsr	@r1
    mov	r0,r5
    mov.l	.LFUN_8c1e28a0_74,r1
    jsr	@r1
    mov	r0,r4
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    mov.l	@r15+,r8
.LFUN_8c1e28a0_68:
    .long	_DAT_0c2f4478
.LFUN_8c1e28a0_6c:
    .long	_ReadTimerCounter__Q37shenmue2dc3sdkv
.LFUN_8c1e28a0_70:
    .long	_GetTimerCounterDifference__Q37shenmue2dc3sdkUlUl
.LFUN_8c1e28a0_74:
    .long	FUN_8c1e2860
    nop
    nop
    nop
    nop
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_8c1e28a0_a8,r1
    mov.l	@r1,r8
    mov.l	.LFUN_8c1e28a0_ac,r1
    jsr	@r1
    mov	r15,r14
    mov.l	.LFUN_8c1e28a0_b0,r1
    mov	r8,r4
    jsr	@r1
    mov	r0,r5
    mov.l	.LFUN_8c1e28a0_b4,r1
    jsr	@r1
    mov	r0,r4
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    mov.l	@r15+,r8
.LFUN_8c1e28a0_a8:
    .long	_DAT_0c2f4478
.LFUN_8c1e28a0_ac:
    .long	_ReadTimerCounter__Q37shenmue2dc3sdkv
.LFUN_8c1e28a0_b0:
    .long	_GetTimerCounterDifference__Q37shenmue2dc3sdkUlUl
.LFUN_8c1e28a0_b4:
    .long	FUN_8c1e2860
    nop
    nop
    nop
    nop
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.LFUN_8c1e28a0_d4,r1
    jsr	@r1
    mov	r15,r14
    mov	r14,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    nop
.LFUN_8c1e28a0_d4:
    .long	_kmSetColorClampValue
    .balign 32
    .size FUN_8c1e28a0,.-FUN_8c1e28a0
#endif

#endif
