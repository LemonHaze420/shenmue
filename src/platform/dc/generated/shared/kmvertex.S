#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c20a4a0,"ax",@progbits
    .align 5
    .global FUN_8c20a4a0
    .type FUN_8c20a4a0,@function
FUN_8c20a4a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    cmp/eq	#8,r0
    bf	.LFUN_8c20a4a0_10
    mov	#0,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_10:
    cmp/eq	#16,r0
    bf	.LFUN_8c20a4a0_1a
    mov	#1,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_1a:
    cmp/eq	#32,r0
    bf	.LFUN_8c20a4a0_24
    mov	#2,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_24:
    cmp/eq	#64,r0
    bf	.LFUN_8c20a4a0_2e
    mov	#3,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_2e:
    mov.w	.LFUN_8c20a4a0_64,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_3a
    mov	#4,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_3a:
    mov.w	.LFUN_8c20a4a0_66,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_46
    mov	#5,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_46:
    mov.w	.LFUN_8c20a4a0_68,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_52
    mov	#6,r2
    bra	.LFUN_8c20a4a0_5a
    nop
.LFUN_8c20a4a0_52:
    mov.w	.LFUN_8c20a4a0_6a,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c20a4a0_5a
    mov	#7,r2
.LFUN_8c20a4a0_5a:
    mov	r2,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c20a4a0_64:
    .short	0x0080
.LFUN_8c20a4a0_66:
    .short	0x0100
.LFUN_8c20a4a0_68:
    .short	0x0200
.LFUN_8c20a4a0_6a:
    .short	0x0400
    .balign 32
    .size FUN_8c20a4a0,.-FUN_8c20a4a0

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_CURRENT_CONTEXT _DAT_8c2c1790
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_CURRENT_CONTEXT _DAT_0c2aa460
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_CURRENT_CONTEXT _DAT_8c2c0350
#else
#define KM_CURRENT_CONTEXT _DAT_8c2c5970
#endif

    /* Kamui accepts twelve modes. Paired alpha changes update both TSP fields. */
    .macro contextBlendMode name,side
    .section .text.\name,"ax",@progbits
    .align 5
    .global _\name
    .type _\name,@function
_\name:
    mov.l   r14,@-r15
    mov     r15,r14
    mov     #11,r1
    cmp/hi  r1,r4
    bf      .Ldispatch\@
    bra     .Lpublish\@
    nop
.Ldispatch\@:
    mova    .Lmodes\@,r0
    add     r4,r4
    mov.w   @(r0,r4),r1
    braf    r1
    nop
.Lmodes\@:
    .short .LbothInvSrc\@-.Lmodes\@
    .short .LbothSrc\@-.Lmodes\@
    .short .LdstAlpha\@-.Lmodes\@
    .ifc \side,SRC
    .short .LdstColor\@-.Lmodes\@
    .short .LinvDstAlpha\@-.Lmodes\@
    .short .LinvDstColor\@-.Lmodes\@
    .short .LinvSrcAlpha\@-.Lmodes\@
    .short .Lpublish\@-.Lmodes\@
    .short .LsrcAlpha\@-.Lmodes\@
    .short .Lpublish\@-.Lmodes\@
    .else
    .short .Lpublish\@-.Lmodes\@
    .short .LinvDstAlpha\@-.Lmodes\@
    .short .Lpublish\@-.Lmodes\@
    .short .LinvSrcAlpha\@-.Lmodes\@
    .short .LinvSrcColor\@-.Lmodes\@
    .short .LsrcAlpha\@-.Lmodes\@
    .short .LsrcColor\@-.Lmodes\@
    .endif
    .short .Lone\@-.Lmodes\@
    .short .Lzero\@-.Lmodes\@
    .balign 32
.LbothInvSrc\@:
    mov.l   .Lcontext\@,r3
    mov.l   @(20,r3),r1
    mov.l   .LsrcMask\@,r2
    and     r2,r1
    mov.l   .LsrcInvSrc\@,r2
    or      r2,r1
    mov.l   .LdstMask\@,r2
    and     r2,r1
    mov.l   .LdstSrc\@,r2
    bra     .Lapply\@
    nop
    .balign 32
.LbothSrc\@:
    mov.l   .Lcontext\@,r3
    mov.l   @(20,r3),r1
    mov.l   .LsrcMask\@,r2
    and     r2,r1
    mov.l   .LsrcSrc\@,r2
    or      r2,r1
    mov.l   .LdstMask\@,r2
    and     r2,r1
    mov.l   .LdstInvSrc\@,r2
    bra     .Lapply\@
    nop

    .ifc \side,SRC
    contextFactor .LdstAlpha\@,.LsrcMask\@,.LsrcDst\@,.Lcontext\@,.Lapply\@
    contextFactor .LdstColor\@,.LsrcMask\@,.LsrcColorBits\@,.Lcontext\@,.Lapply\@
    contextFactor .LinvDstAlpha\@,.LsrcMask\@,.LsrcInvDst\@,.Lcontext\@,.Lapply\@
    contextFactor .LinvDstColor\@,.LsrcMask\@,.LsrcInvColor\@,.Lcontext\@,.Lapply\@
    contextFactor .LinvSrcAlpha\@,.LsrcMask\@,.LsrcInvSrc\@,.Lcontext\@,.Lapply\@
    contextFactor .LsrcAlpha\@,.LsrcMask\@,.LsrcSrc\@,.Lcontext\@,.Lapply\@
    .else
    contextFactor .LdstAlpha\@,.LdstMask\@,.LdstDst\@,.Lcontext\@,.Lapply\@
    contextFactor .LinvDstAlpha\@,.LdstMask\@,.LdstInvDst\@,.Lcontext\@,.Lapply\@
    contextFactor .LinvSrcAlpha\@,.LdstMask\@,.LdstInvSrc\@,.Lcontext\@,.Lapply\@
    contextFactor .LinvSrcColor\@,.LdstMask\@,.LdstInvColor\@,.Lcontext\@,.Lapply\@
    contextFactor .LsrcAlpha\@,.LdstMask\@,.LdstSrc\@,.Lcontext\@,.Lapply\@
    contextFactor .LsrcColor\@,.LdstMask\@,.LdstColorBits\@,.Lcontext\@,.Lapply\@
    .endif
    .balign 32
.Lone\@:
    mov.l   .Lcontext\@,r3
    mov.l   @(20,r3),r1
    .ifc \side,SRC
    mov.l   .LsrcMask\@,r2
    and     r2,r1
    add     #1,r2
    .else
    mov.l   .LdstMask\@,r2
    and     r2,r1
    mov.l   .LdstOne\@,r2
    .endif
.Lapply\@:
    or      r2,r1
    mov.l   r1,@(20,r3)
    bra     .Lpublish\@
    nop
    .balign 32
.Lzero\@:
    mov.l   .Lcontext\@,r1
    mov.l   @(20,r1),r2
    .ifc \side,SRC
    mov.l   .LsrcMask\@,r3
    .else
    mov.l   .LdstMask\@,r3
    .endif
    and     r3,r2
    mov.l   r2,@(20,r1)
.Lpublish\@:
    mov.l   .Lwork\@,r1
    mov.l   .Lcontext\@,r2
    mov.l   @(20,r2),r2
    mov.l   r2,@(8,r1)
    mov     #0,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
.Lcontext\@:      .long KM_CURRENT_CONTEXT
.LsrcMask\@:      .long 0x1fffffff
.LsrcInvSrc\@:    .long 5 << 29
.LdstMask\@:      .long 0xe3ffffff
.LdstSrc\@:       .long 4 << 26
.LsrcSrc\@:       .long 4 << 29
.LdstInvSrc\@:    .long 5 << 26
    .ifc \side,SRC
.LsrcDst\@:       .long 6 << 29
.LsrcColorBits\@: .long 2 << 29
.LsrcInvDst\@:    .long 7 << 29
.LsrcInvColor\@:  .long 3 << 29
    .else
.LdstDst\@:       .long 6 << 26
.LdstInvDst\@:    .long 7 << 26
.LdstInvColor\@:  .long 3 << 26
.LdstColorBits\@: .long 2 << 26
.LdstOne\@:       .long 1 << 26
    .endif
.Lwork\@:         .long _kmiGlobalWork
    .balign 32
    .size _\name,.-_\name
    .endm

    .macro contextFactor name,mask,factor,context,apply
    .balign 32
\name:
    mov.l   \context,r3
    mov.l   @(20,r3),r1
    mov.l   \mask,r2
    and     r2,r1
    mov.l   \factor,r2
    bra     \apply
    nop
    .endm

    contextBlendMode kmChangeContextSRCBlendMode,SRC
    contextBlendMode kmChangeContextDSTBlendMode,DST

    .section .text.kmChangeContextFogMode,"ax",@progbits
    .align 5
    .global _kmChangeContextFogMode
    .type _kmChangeContextFogMode,@function
_kmChangeContextFogMode:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextFogMode_24,r3
    mov.l	@(20,r3),r2
    mov.l	.LkmChangeContextFogMode_28,r1
    and	r1,r2
    mov	#22,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(20,r3)
    mov.l	.LkmChangeContextFogMode_2c,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LkmChangeContextFogMode_24:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextFogMode_28:
    .long	0xff3fffff
.LkmChangeContextFogMode_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextFogMode,.-_kmChangeContextFogMode

    .section .text.kmChangeContextFlipUV,"ax",@progbits
    .align 5
    .global _kmChangeContextFlipUV
    .type _kmChangeContextFlipUV,@function
_kmChangeContextFlipUV:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextFlipUV_24,r3
    mov.l	@(20,r3),r1
    mov.l	.LkmChangeContextFlipUV_28,r2
    and	r2,r1
    shll16	r4
    add	r4,r4
    or	r4,r1
    mov.l	r1,@(20,r3)
    mov.l	.LkmChangeContextFlipUV_2c,r2
    mov.l	r1,@(8,r2)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LkmChangeContextFlipUV_24:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextFlipUV_28:
    .long	0xfff9ffff
.LkmChangeContextFlipUV_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextFlipUV,.-_kmChangeContextFlipUV

    .section .text.kmChangeContextClampUV,"ax",@progbits
    .align 5
    .global _kmChangeContextClampUV
    .type _kmChangeContextClampUV,@function
_kmChangeContextClampUV:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextClampUV_24,r3
    mov.l	@(20,r3),r2
    mov.l	.LkmChangeContextClampUV_28,r1
    and	r1,r2
    mov	#15,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(20,r3)
    mov.l	.LkmChangeContextClampUV_2c,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LkmChangeContextClampUV_24:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextClampUV_28:
    .long	0xfffe7fff
.LkmChangeContextClampUV_2c:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextClampUV,.-_kmChangeContextClampUV

    .section .text.kmChangeContextFilterMode,"ax",@progbits
    .align 5
    .global _kmChangeContextFilterMode
    .type _kmChangeContextFilterMode,@function
_kmChangeContextFilterMode:
    mov.l	r14,@-r15
    add	#-16,r15
    mov	r15,r14
    mov	#0,r1
    mov.l	r1,@r14
    mov	#2,r1
    mov.l	r1,@(4,r14)
    mov	#1,r1
    mov.l	r1,@(8,r14)
    mov	#3,r1
    mov.l	r1,@(12,r14)
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r14),r4
    mov.l	.LkmChangeContextFilterMode_40,r3
    mov.l	@(20,r3),r2
    mov.w	.LkmChangeContextFilterMode_3e,r1
    and	r1,r2
    mov	#13,r1
    shld	r1,r4
    mov	r4,r1
    or	r1,r2
    mov.l	r2,@(20,r3)
    mov.l	.LkmChangeContextFilterMode_44,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    add	#16,r14
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LkmChangeContextFilterMode_3e:
    .short	0x9fff
.LkmChangeContextFilterMode_40:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextFilterMode_44:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextFilterMode,.-_kmChangeContextFilterMode

    .section .text.kmChangeContextSuperSample,"ax",@progbits
    .align 5
    .global _kmChangeContextSuperSample
    .type _kmChangeContextSuperSample,@function
_kmChangeContextSuperSample:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LkmChangeContextSuperSample_14
    mov.l	.LkmChangeContextSuperSample_34,r1
    mov.l	@(20,r1),r2
    mov.w	.LkmChangeContextSuperSample_30,r3
    or	r3,r2
    bra	.LkmChangeContextSuperSample_1c
    nop
.LkmChangeContextSuperSample_14:
    mov.l	.LkmChangeContextSuperSample_34,r1
    mov.l	@(20,r1),r2
    mov.w	.LkmChangeContextSuperSample_32,r3
    and	r3,r2
.LkmChangeContextSuperSample_1c:
    mov.l	r2,@(20,r1)
    mov.l	.LkmChangeContextSuperSample_38,r1
    mov.l	.LkmChangeContextSuperSample_34,r2
    mov.l	@(20,r2),r2
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LkmChangeContextSuperSample_30:
    .short	0x1000
.LkmChangeContextSuperSample_32:
    .short	0xefff
.LkmChangeContextSuperSample_34:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextSuperSample_38:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextSuperSample,.-_kmChangeContextSuperSample

    .section .text.kmChangeContextTextureShadingMode,"ax",@progbits
    .align 5
    .global _kmChangeContextTextureShadingMode
    .type _kmChangeContextTextureShadingMode,@function
_kmChangeContextTextureShadingMode:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextTextureShadingMode_24,r3
    mov.l	@(20,r3),r2
    mov.w	.LkmChangeContextTextureShadingMode_22,r1
    and	r1,r2
    mov	#6,r1
    shld	r1,r4
    or	r4,r2
    mov.l	r2,@(20,r3)
    mov.l	.LkmChangeContextTextureShadingMode_28,r1
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LkmChangeContextTextureShadingMode_22:
    .short	0xff3f
.LkmChangeContextTextureShadingMode_24:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextTextureShadingMode_28:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextTextureShadingMode,.-_kmChangeContextTextureShadingMode

    .section .text.kmChangeContextColorClamp,"ax",@progbits
    .align 5
    .global _kmChangeContextColorClamp
    .type _kmChangeContextColorClamp,@function
_kmChangeContextColorClamp:
    mov.l	r14,@-r15
    mov	r15,r14
    tst	r4,r4
    bt	.LkmChangeContextColorClamp_14
    mov.l	.LkmChangeContextColorClamp_30,r1
    mov.l	@(20,r1),r2
    mov.l	.LkmChangeContextColorClamp_34,r3
    or	r3,r2
    bra	.LkmChangeContextColorClamp_1c
    nop
.LkmChangeContextColorClamp_14:
    mov.l	.LkmChangeContextColorClamp_30,r1
    mov.l	@(20,r1),r2
    mov.l	.LkmChangeContextColorClamp_38,r3
    and	r3,r2
.LkmChangeContextColorClamp_1c:
    mov.l	r2,@(20,r1)
    mov.l	.LkmChangeContextColorClamp_3c,r1
    mov.l	.LkmChangeContextColorClamp_30,r2
    mov.l	@(20,r2),r2
    mov.l	r2,@(8,r1)
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LkmChangeContextColorClamp_30:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextColorClamp_34:
    .long	0x00200000
.LkmChangeContextColorClamp_38:
    .long	0xffdfffff
.LkmChangeContextColorClamp_3c:
    .long	_kmiGlobalWork
    .size _kmChangeContextColorClamp,.-_kmChangeContextColorClamp

    .section .text.kmChangeContextPaletteBank,"ax",@progbits
    .align 5
    .global _kmChangeContextPaletteBank
    .type _kmChangeContextPaletteBank,@function
_kmChangeContextPaletteBank:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextPaletteBank_40,r1
    mov.l	@(24,r1),r2
    mov.l	.LkmChangeContextPaletteBank_44,r1
    and	r1,r2
    mov.l	.LkmChangeContextPaletteBank_48,r1
    cmp/eq	r1,r2
    bt	.LkmChangeContextPaletteBank_18
    mov.l	.LkmChangeContextPaletteBank_4c,r1
    cmp/eq	r1,r2
    bf	.LkmChangeContextPaletteBank_34
.LkmChangeContextPaletteBank_18:
    mov.l	.LkmChangeContextPaletteBank_40,r3
    mov.l	@(24,r3),r1
    mov.l	.LkmChangeContextPaletteBank_50,r2
    and	r2,r1
    mov	r4,r2
    shll2	r2
    extu.b	r2,r2
    shll16	r2
    add	r2,r2
    shll2	r2
    or	r2,r1
    mov.l	r1,@(24,r3)
    mov.l	.LkmChangeContextPaletteBank_54,r2
    mov.l	r1,@(12,r2)
.LkmChangeContextPaletteBank_34:
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LkmChangeContextPaletteBank_40:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextPaletteBank_44:
    .long	0x38000000
.LkmChangeContextPaletteBank_48:
    .long	0x28000000
.LkmChangeContextPaletteBank_4c:
    .long	0x30000000
.LkmChangeContextPaletteBank_50:
    .long	0xf81fffff
.LkmChangeContextPaletteBank_54:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextPaletteBank,.-_kmChangeContextPaletteBank

    .section .text.kmChangeContextStripLength,"ax",@progbits
    .align 5
    .global _kmChangeContextStripLength
    .type _kmChangeContextStripLength,@function
_kmChangeContextStripLength:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextStripLength_28,r3
    mov.l	@r3,r1
    mov.l	.LkmChangeContextStripLength_2c,r2
    and	r2,r1
    shll16	r4
    shll2	r4
    or	r4,r1
    mov.l	.LkmChangeContextStripLength_30,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LkmChangeContextStripLength_34,r2
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LkmChangeContextStripLength_28:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextStripLength_2c:
    .long	0xfff3ffff
.LkmChangeContextStripLength_30:
    .long	0x00800000
.LkmChangeContextStripLength_34:
    .long	_kmiGlobalWork
    .balign 32
    .size _kmChangeContextStripLength,.-_kmChangeContextStripLength

    .section .text.kmChangeContextUserClipMode,"ax",@progbits
    .align 5
    .global _kmChangeContextUserClipMode
    .type _kmChangeContextUserClipMode,@function
_kmChangeContextUserClipMode:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LkmChangeContextUserClipMode_24,r3
    mov.l	@r3,r1
    mov.l	.LkmChangeContextUserClipMode_28,r2
    and	r2,r1
    shll16	r4
    or	r4,r1
    mov.l	.LkmChangeContextUserClipMode_2c,r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LkmChangeContextUserClipMode_30,r2
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LkmChangeContextUserClipMode_24:
    .long	KM_CURRENT_CONTEXT
.LkmChangeContextUserClipMode_28:
    .long	0xfffcffff
.LkmChangeContextUserClipMode_2c:
    .long	0x00800000
.LkmChangeContextUserClipMode_30:
    .long	_kmiGlobalWork
    .balign 32, 0
    .size _kmChangeContextUserClipMode,.-_kmChangeContextUserClipMode

#endif
