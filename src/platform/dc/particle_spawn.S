#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.ParticleChannelCallbackNullsub__Q37shenmue2dc3sdkv,"ax",@progbits
    .align 2
    .global _ParticleChannelCallbackNullsub__Q37shenmue2dc3sdkv
    .type _ParticleChannelCallbackNullsub__Q37shenmue2dc3sdkv,@function
// @verified - d
_ParticleChannelCallbackNullsub__Q37shenmue2dc3sdkv:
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
    nop
    nop
    nop
    nop
    .size _ParticleChannelCallbackNullsub__Q37shenmue2dc3sdkv,.-_ParticleChannelCallbackNullsub__Q37shenmue2dc3sdkv

    .global _MoveParticleLinear
    .type _MoveParticleLinear,@function
// @verified - d
_MoveParticleLinear:
    add	#4,r4
    fmov	@r4+,fr0
    fldi0	fr3
    fmov	@r4+,fr1
    fcmp/gt	fr1,fr3
    bt	.L9044
    fmov	@r4+,fr2
    fmov	@r4+,fr4
    fadd	fr4,fr0
    fmov	@r4+,fr5
    fadd	fr5,fr1
    fmov	@r4+,fr6
    fadd	fr6,fr2
    add	#-12,r4
    fmov	fr2,@-r4
    fmov	fr1,@-r4
    rts
    fmov	fr0,@-r4
.L9044:
    mova	_SpawnInactiveParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel,r0
    add	#16,r4
    mov.l	r0,@r4
    add	#-28,r4
    mov	#0,r1
    rts
    mov.l	r1,@r4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    .size _MoveParticleLinear,.-_MoveParticleLinear

    .global _SpawnInterpolatedParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel
    .type _SpawnInterpolatedParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel,@function
// @verified - d
_SpawnInterpolatedParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel:
    mova	__Q37shenmue2dc3sdk.g_particleInterpolatedSpawnSeed,r0
    mov.l	@r0+,r2
    mov.l	@r0+,r3
    mul.l	r2,r3
    sts	macl,r2
    mov.l	@r0+,r7
    mov	r2,r1
    shlr16	r1
    fmov	@r0+,fr3
    and	r7,r1
    add	#32,r5
    mov.l	@r5,r8
    cmp/gt	r1,r8
    bt	.L907e
    bra	.L925a
.L907e:
    nop
    add	#-4,r5
    mov.l	@r5,r8
    fmov	@r0+,fr7
    add	#28,r4
    mov.l	r8,@r4
    add	#-24,r4
    add	#8,r5
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fsub	fr2,fr0
    fmul	fr0,fr1
    fadd	fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fsub	fr2,fr0
    fmul	fr0,fr1
    fadd	fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fsub	fr2,fr0
    fmul	fr0,fr1
    fadd	fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-80,r5
    mov.l	@r5,r8
    shll	r8
    shll	r8
    shll	r8
    bt	.L925a
    add	#92,r5
    mov.l	@r5,r8
    add	#32,r4
    mov.l	r8,@r4
.L925a:
    mova	__Q37shenmue2dc3sdk.g_particleInterpolatedSpawnSeed,r0
    rts
    mov.l	r2,@r0
    .global __Q37shenmue2dc3sdk.g_particleInterpolatedSpawnSeed
__Q37shenmue2dc3sdk.g_particleInterpolatedSpawnSeed:
    .short	0x1
    .short	0x0
    .short	0x4e6d
    .short	0x41c6
    .short	0x7fff
    .short	0x0
    .short	0xfffc
    .short	0x37ff
    .short	0x0
    .short	0x4040
    .short	0x8000
    .short	0x1
    .short	0xfffb
    .short	0x393f
    nop
    nop
    .size _SpawnInterpolatedParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel,.-_SpawnInterpolatedParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel

    .global _MoveParticleWithGravity
    .type _MoveParticleWithGravity,@function
// @verified - d
_MoveParticleWithGravity:
    mova	.L92d8,r0
    add	#4,r4
    fmov	@r4+,fr0
    fldi0	fr3
    fmov	@r4+,fr1
    fcmp/gt	fr1,fr3
    fmov	@r4+,fr2
    bt.s	.L92ca
    fmov	@r4+,fr4
    fadd	fr4,fr0
    fmov	@r4,fr5
    fadd	fr5,fr1
    fmov	@r0,fr4
    fadd	fr4,fr5
    fmov	fr5,@r4
    add	#4,r4
    fmov	@r4+,fr6
    fadd	fr6,fr2
    add	#-12,r4
    fmov	fr2,@-r4
    fmov	fr1,@-r4
    fmov	fr0,@-r4
    add	#28,r4
    mov.l	@r4+,r0
    mov.l	@r4+,r1
    mov.l	@r4+,r2
    mov.l	@r4+,r3
    add	r3,r0
    mov.l	@r4+,r5
    add	r5,r1
    mov.l	@r4+,r3
    add	r3,r2
    add	#-12,r4
    mov.l	r2,@-r4
    mov.l	r1,@-r4
    rts
    mov.l	r0,@-r4
.L92ca:
    add	#-20,r4
    mov	#0,r1
    mov.l	r1,@r4
    add	#28,r4
    mova	_SpawnInactiveParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel,r0
    rts
    mov.l	r0,@r4
.L92d8:
    .short	0xc1c5
    .short	0xb7d4
    nop
    nop
    .size _MoveParticleWithGravity,.-_MoveParticleWithGravity

    .global _SpawnInactiveParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel
    .type _SpawnInactiveParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel,@function
// @verified - d
_SpawnInactiveParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel:
    mova	__Q37shenmue2dc3sdk.g_particleSpawnSeed,r0
    mov.l	@r0+,r2
    mov.l	@r0+,r3
    mul.l	r2,r3
    sts	macl,r2
    mov.l	@r0+,r7
    mov	r2,r1
    shlr16	r1
    fmov	@r0+,fr3
    and	r7,r1
    add	#32,r5
    mov.l	@r5,r8
    cmp/gt	r1,r8
    bt	.L92fe
    bra	.L94ce
.L92fe:
    nop
    add	#-4,r5
    mov.l	@r5,r8
    fmov	@r0+,fr7
    add	#28,r4
    mov.l	r8,@r4
    add	#-24,r4
    add	#8,r5
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-20,r5
    add	#4,r4
    mul.l	r2,r3
    sts	macl,r2
    mov	r2,r8
    shlr16	r8
    and	r7,r8
    mov	r2,r1
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    mov	r1,r0
    and	r7,r0
    add	r0,r8
    shlr	r1
    and	r7,r1
    add	r1,r8
    lds	r8,fpul
    float	fpul,fr1
    fmul	fr3,fr1
    fsub	fr7,fr1
    fmov	@r5,fr2
    add	#24,r5
    fmov	@r5,fr0
    fmac	fr0,fr1,fr2
    fmov	fr2,@r4
    add	#-80,r5
    mov.l	@r5,r8
    shll	r8
    shll	r8
    shll	r8
    bt	.L94ce
    add	#92,r5
    mov.l	@r5,r8
    add	#32,r4
    mov.l	r8,@r4
.L94ce:
    mova	__Q37shenmue2dc3sdk.g_particleSpawnSeed,r0
    rts
    mov.l	r2,@r0
    nop
    nop
    nop
    nop
    nop
    nop
    .global __Q37shenmue2dc3sdk.g_particleSpawnSeed
__Q37shenmue2dc3sdk.g_particleSpawnSeed:
    .short	0x1
    .short	0x0
    .short	0x4e6d
    .short	0x41c6
    .short	0x7fff
    .short	0x0
    .short	0xfffc
    .short	0x37ff
    .short	0x0
    .short	0x4040
    .short	0x8000
    .short	0x1
    .short	0xfffb
    .short	0x393f
    nop
    nop
    .size _SpawnInactiveParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel,.-_SpawnInactiveParticle__Q37shenmue2dc3sdkPQ47shenmue2dc3sdk8ParticlePQ47shenmue2dc3sdk15ParticleChannel

#endif
