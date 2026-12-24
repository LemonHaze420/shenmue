#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_EU)
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_MIP_OFFSETS _DAT_8c23d2ac
#define KM_MIP_VQ _DAT_8c23d3e8
#define KM_MIP_VQ_ALT _DAT_8c23d414
#define KM_MIP_8BPP _DAT_8c23d440
#define KM_MIP_8BPP_ALT _DAT_8c23d46c
#define KM_MIP_4BPP _DAT_8c23d498
#define KM_MIP_4BPP_ALT _DAT_8c23d4c4
#define KM_TEXTURE_WRITE FUN_8c2179a0
#else
#define KM_MIP_OFFSETS _DAT_8c2395ac
#define KM_MIP_VQ _DAT_8c2396e8
#define KM_MIP_VQ_ALT _DAT_8c239714
#define KM_MIP_8BPP _DAT_8c239740
#define KM_MIP_8BPP_ALT _DAT_8c23976c
#define KM_MIP_4BPP _DAT_8c239798
#define KM_MIP_4BPP_ALT _DAT_8c239798+44
#define KM_TEXTURE_WRITE FUN_8c218ba0
#endif

#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define FUN_8c2136e0 FUN_0c209580
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#endif

    .section .text.FUN_8c217b80,"ax",@progbits
    .align 5
    .global FUN_8c217b80
    .type FUN_8c217b80,@function
FUN_8c217b80:
    mov.l	r14,@-r15
    mov	r15,r14
    stc	sr,r0
    and	#240,r0
    mov	r0,r3
    shlr2	r3
    shlr2	r3
    stc	sr,r0
    or	#240,r0
    ldc	r0,sr
    stc	vbr,r0
    mov.w	.LFUN_8c217b80_4c,r1
    mov.l	r4,@(r0,r1)
    mov.l	.LFUN_8c217b80_50,r6
    mov	#0,r1
    mov.l	r1,@r6
    mov.l	.LFUN_8c217b80_54,r7
    mov.l	r1,@r7
    mov.l	.LFUN_8c217b80_58,r1
    mov	#-1,r2
    mov.l	r2,@r1
    add	#8,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c217b80_5c,r1
    mov.l	r1,@r6
    mov	#14,r1
    mov.l	r1,@r7
    stc	sr,r1
    mov.w	.LFUN_8c217b80_4e,r2
    and	r2,r1
    shll2	r3
    shll2	r3
    or	r3,r1
    ldc	r1,sr
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c217b80_4c:
    .short	0x0224
.LFUN_8c217b80_4e:
    .short	0xff0f
.LFUN_8c217b80_50:
    .long	0xa05f6930
.LFUN_8c217b80_54:
    .long	0xa05f6938
.LFUN_8c217b80_58:
    .long	0xa05f6900
.LFUN_8c217b80_5c:
    .long	0x002807ec
    .size FUN_8c217b80,.-FUN_8c217b80

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#endif

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#endif

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#endif

#endif
