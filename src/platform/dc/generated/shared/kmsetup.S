#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_HARDWARE_PROFILE _DAT_8c23d5d8
#define KM_INTERRUPT_STATE _DAT_8c2e0a94
#define KM_OBJECT_SIZES _DAT_8c266078
#define KM_PVR_INTERRUPT _kmiPVRInterrupt
#define KM_DMA_COMPLETION FUN_8c216660
#define KM_LIST_COMPLETION FUN_8c2167e0
#define KM_PUNCH_THROUGH_COMPLETION FUN_8c2168a0
#define KM_INTERRUPT_1 FUN_8c217520
#define KM_INTERRUPT_2 FUN_8c217580
#define KM_COPY_TO_PVR FUN_8c217920
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_HARDWARE_PROFILE _DAT_8c23c218
#define KM_INTERRUPT_STATE _DAT_8c2df654
#define KM_OBJECT_SIZES _DAT_8c264cd0
#define KM_PVR_INTERRUPT _kmiPVRInterrupt
#define KM_DMA_COMPLETION FUN_8c2162e0
#define KM_LIST_COMPLETION FUN_8c216460
#define KM_PUNCH_THROUGH_COMPLETION FUN_8c216520
#define KM_INTERRUPT_1 FUN_8c2171a0
#define KM_INTERRUPT_2 FUN_8c217200
#define KM_COPY_TO_PVR FUN_8c2175a0
#elif defined(SHENMUE_TARGET_S2_DC_EU)
#define KM_HARDWARE_PROFILE _DAT_8c2398d8
#define KM_INTERRUPT_STATE _DAT_8c2e4c74
#define KM_OBJECT_SIZES _DAT_8c2618b0
#define KM_PVR_INTERRUPT _kmiPVRInterrupt
#define KM_DMA_COMPLETION FUN_8c217860
#define KM_LIST_COMPLETION FUN_8c2179e0
#define KM_PUNCH_THROUGH_COMPLETION FUN_8c217aa0
#define KM_INTERRUPT_1 FUN_8c218720
#define KM_INTERRUPT_2 FUN_8c218780
#define KM_COPY_TO_PVR FUN_8c2175a0
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_HARDWARE_PROFILE _DAT_0c230c60
#define KM_INTERRUPT_STATE _DAT_0c2c9764
#define KM_OBJECT_SIZES _DAT_0c25ae30
#define KM_PVR_INTERRUPT FUN_0c20d480+0x40
#define KM_COPY_TO_PVR FUN_8c217920
#endif

    .section .text.FUN_8c2115e0,"ax",@progbits
    .align 5
    .global FUN_8c2115e0
    .type FUN_8c2115e0,@function
FUN_8c2115e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2115e0_1b8,r1
    mov.l	@r1,r0
    cmp/eq	#1,r0
    bf	.LFUN_8c2115e0_e0
    mov.l	.LFUN_8c2115e0_1bc,r5
    mov.l	.LFUN_8c2115e0_1c0,r1
    mov.l	.LFUN_8c2115e0_1c4,r4
    mov	#0,r6
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c2115e0_60
    mov.l	.LFUN_8c2115e0_1c8,r1
    mov.l	.LFUN_8c2115e0_1cc,r2
    mov.l	r2,@(24,r1)
    mov.l	.LFUN_8c2115e0_1d0,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1d4,r1
    mov	#0,r3
    mov.l	r3,@r1
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1dc,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1e0,r1
    mov.l	r3,@r1
    mov.l	.LFUN_8c2115e0_1e4,r1
    mov.w	.LFUN_8c2115e0_1b6,r4
    mov	#0,r5
    jsr	@r1
    nop
    bra	.LFUN_8c2115e0_86
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2115e0_60:
    mov.l	.LFUN_8c2115e0_1c8,r1
    mov.l	.LFUN_8c2115e0_1e8,r2
    mov.l	r2,@(24,r1)
    mov.l	.LFUN_8c2115e0_1d0,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1d4,r1
    mov	#0,r3
    mov.l	r3,@r1
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1dc,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1e0,r1
    mov.l	r3,@r1
    mov.l	.LFUN_8c2115e0_1e4,r1
    mov.w	.LFUN_8c2115e0_1b6,r4
    mov	#0,r5
    jsr	@r1
.LFUN_8c2115e0_84:
    nop
.LFUN_8c2115e0_86:
    mov.l	.LFUN_8c2115e0_1ec,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c2115e0_1f0,r2
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	@r1,r1
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c2115e0_1e0,r1
    mov.l	@r1,r1
    mov.l	r1,@(36,r2)
    mov.l	.LFUN_8c2115e0_1f4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c2115e0_a8
    bra	.LFUN_8c2115e0_1a8
    nop
.LFUN_8c2115e0_a8:
    mov.l	.LFUN_8c2115e0_1d4,r1
    mov.l	@r1,r1
    mov.l	r1,@(12,r0)
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	@r1,r1
    mov.l	r1,@(16,r0)
    mov.l	.LFUN_8c2115e0_1f0,r2
    mov.l	@(8,r2),r1
    mov.l	r1,@(8,r0)
    mov.l	r0,@(8,r2)
    mov.l	@(12,r2),r1
    mov.l	r1,@(4,r0)
    mov.l	r0,@(12,r2)
    mov	#0,r0
    bra	.LFUN_8c2115e0_1aa
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2115e0_e0:
    mov.l	.LFUN_8c2115e0_1bc,r5
    mov.l	.LFUN_8c2115e0_1c0,r1
    mov.l	.LFUN_8c2115e0_1c4,r4
    mov	#0,r6
    jsr	@r1
    nop
    cmp/eq	#1,r0
    bf	.LFUN_8c2115e0_120
    mov.l	.LFUN_8c2115e0_1c8,r2
    mov.l	.LFUN_8c2115e0_1cc,r1
    mov.l	r1,@(24,r2)
    mov.l	.LFUN_8c2115e0_1d0,r1
    mov.l	.LFUN_8c2115e0_1e8,r2
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1d4,r3
    mov	#0,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1dc,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1e0,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1e4,r1
    mov.w	.LFUN_8c2115e0_1b6,r4
    mov	#0,r5
    jsr	@r1
    nop
    bra	.LFUN_8c2115e0_148
    nop
    nop
    nop
.LFUN_8c2115e0_120:
    mov.l	.LFUN_8c2115e0_1c8,r2
    mov.l	.LFUN_8c2115e0_1e8,r1
    mov.l	r1,@(24,r2)
    mov.l	.LFUN_8c2115e0_1d0,r1
    mov.l	.LFUN_8c2115e0_1f8,r2
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1d4,r3
    mov	#0,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1dc,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1e0,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2115e0_1e4,r1
    mov.w	.LFUN_8c2115e0_1b6,r4
    mov	#0,r5
    jsr	@r1
    nop
.LFUN_8c2115e0_148:
    mov.l	.LFUN_8c2115e0_1ec,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c2115e0_1f0,r2
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	@r1,r1
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c2115e0_1e0,r1
    mov.l	@r1,r1
    mov.l	r1,@(36,r2)
    mov.l	.LFUN_8c2115e0_1f4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2115e0_1a8
    mov.l	.LFUN_8c2115e0_1d4,r1
    mov.l	@r1,r1
    mov.l	r1,@(12,r0)
    mov.l	.LFUN_8c2115e0_1d8,r1
    mov.l	@r1,r1
    mov.l	r1,@(16,r0)
    mov.l	.LFUN_8c2115e0_1f0,r8
    mov.l	@(8,r8),r1
    mov.l	r1,@(8,r0)
    mov.l	r0,@(8,r8)
    mov.l	@(12,r8),r1
    mov.l	r1,@(4,r0)
    mov.l	r0,@(12,r8)
    mov.l	.LFUN_8c2115e0_1f4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2115e0_1a8
    mov.l	.LFUN_8c2115e0_1dc,r1
    mov.l	@r1,r1
    mov.l	r1,@(12,r0)
    mov.l	.LFUN_8c2115e0_1e0,r1
    mov.l	@r1,r1
    mov.l	r1,@(16,r0)
    mov.l	@(28,r8),r1
    mov.l	r1,@(8,r0)
    mov.l	r0,@(28,r8)
    mov.l	@(32,r8),r1
    mov.l	r1,@(4,r0)
    mov.l	r0,@(32,r8)
    mov	#0,r0
    bra	.LFUN_8c2115e0_1aa
    nop
.LFUN_8c2115e0_1a8:
    mov	#3,r0
.LFUN_8c2115e0_1aa:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2115e0_1b6:
    .short	0x00e4
.LFUN_8c2115e0_1b8:
    .long	_kmiHardwareResource+0x4
.LFUN_8c2115e0_1bc:
    .long	KM_HARDWARE_PROFILE+0xc
.LFUN_8c2115e0_1c0:
    .long	FUN_8c2150c0
.LFUN_8c2115e0_1c4:
    .long	KM_HARDWARE_PROFILE+0x0
.LFUN_8c2115e0_1c8:
    .long	_kmiDeviceExtension
.LFUN_8c2115e0_1cc:
    .long	0x01000000
.LFUN_8c2115e0_1d0:
    .long	_kmiHardwareResource+0x8
.LFUN_8c2115e0_1d4:
    .long	_kmiHardwareResource+0xc
.LFUN_8c2115e0_1d8:
    .long	_kmiHardwareResource+0x10
.LFUN_8c2115e0_1dc:
    .long	_kmiHardwareResource+0x14
.LFUN_8c2115e0_1e0:
    .long	_kmiHardwareResource+0x14+4
.LFUN_8c2115e0_1e4:
    .long	_kmiWriteRegister
.LFUN_8c2115e0_1e8:
    .long	0x00800000
.LFUN_8c2115e0_1ec:
    .long	FUN_8c211500
.LFUN_8c2115e0_1f0:
    .long	_kmiHardwareResource+0x1c
.LFUN_8c2115e0_1f4:
    .long	FUN_8c2136a0
.LFUN_8c2115e0_1f8:
    .long	0x00400000
    .balign 32
    .size FUN_8c2115e0,.-FUN_8c2115e0

    .section .text.FUN_8c2150c0,"ax",@progbits
    .align 5
    .global FUN_8c2150c0
    .type FUN_8c2150c0,@function
FUN_8c2150c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r9
    mov	r6,r8
    mov.l	.LFUN_8c2150c0_58,r5
    mov.l	.LFUN_8c2150c0_5c,r10
    jsr	@r10
    nop
    tst	r0,r0
    bf	.LFUN_8c2150c0_40
    mov.l	.LFUN_8c2150c0_60,r5
    mov	r9,r4
    jsr	@r10
    nop
    tst	r0,r0
    bf	.LFUN_8c2150c0_42
    mov	#0,r11
    bra	.LFUN_8c2150c0_42
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2150c0_40:
    mov	r8,r11
.LFUN_8c2150c0_42:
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
    nop
.LFUN_8c2150c0_58:
    .long	KM_HARDWARE_PROFILE+0x20
.LFUN_8c2150c0_5c:
    .long	_strcmp
.LFUN_8c2150c0_60:
    .long	KM_HARDWARE_PROFILE+0x2c
    .balign 32, 0
    .size FUN_8c2150c0,.-FUN_8c2150c0

    .section .text.FUN_8c2165e0,"ax",@progbits
    .align 5
    .global FUN_8c2165e0
    .type FUN_8c2165e0,@function
FUN_8c2165e0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2165e0_58,r1
    mov.l	.LFUN_8c2165e0_5c,r4
    jsr	@r1
    nop
    mov.l	.LFUN_8c2165e0_60,r1
    mov	#0,r2
    mov.l	r2,@(52,r1)
    mov.l	.LFUN_8c2165e0_64,r1
    mov.l	r2,@(56,r1)
    mov.l	.LFUN_8c2165e0_68,r1
    mov.l	r2,@(0,r1)
    mov.l	r2,@(4,r1)
    mov.l	.LFUN_8c2165e0_6c,r1
    mov.l	r2,@r1
    mov.l	r2,@(4,r1)
    mov.l	r2,@(8,r1)
    mov.l	r2,@(12,r1)
    mov.l	r2,@(16,r1)
    mov.l	r2,@(20,r1)
    mov.l	r2,@(24,r1)
    mov.l	r2,@(28,r1)
    mov.l	r2,@(32,r1)
    mov.l	.LFUN_8c2165e0_70,r1
    mov.l	r2,@r1
    mov.l	.LFUN_8c2165e0_74,r1
    mov.l	r2,@r1
    mov	#0,r1
    mov	#4,r2
    mov.l	.LFUN_8c2165e0_78,r7
    mov	#0,r3
.LFUN_8c2165e0_42:
    mov	r1,r0
    shll2	r0
    mov.l	r3,@(r0,r7)
    add	#1,r1
    cmp/hi	r2,r1
    bf	.LFUN_8c2165e0_42
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c2165e0_58:
    .long	FUN_8c217b80
.LFUN_8c2165e0_5c:
    .long	KM_PVR_INTERRUPT
.LFUN_8c2165e0_60:
    .long	_kmiDeviceExtension+0x1bc
.LFUN_8c2165e0_64:
    .long	_kmiDeviceExtension+0x27c
.LFUN_8c2165e0_68:
    .long	_kmiDeviceExtension+0x37c
.LFUN_8c2165e0_6c:
    .long	_kmiDeviceExtension+0x508
.LFUN_8c2165e0_70:
    .long	KM_INTERRUPT_STATE+0x4
.LFUN_8c2165e0_74:
    .long	KM_INTERRUPT_STATE+0x0
.LFUN_8c2165e0_78:
    .long	_kmiDeviceExtension+0x52c+8
    .balign 32
    .size FUN_8c2165e0,.-FUN_8c2165e0

    .section .text.FUN_8c2169e0,"ax",@progbits
    .align 5
    .global FUN_8c2169e0
    .type FUN_8c2169e0,@function
FUN_8c2169e0:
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
    mov	#0,r0
    mov.l	r0,@r14
    mov.l	.LFUN_8c2169e0_1fc,r1
    mov.l	@(4,r1),r1
    tst	r1,r1
    bt	.LFUN_8c2169e0_26
    mov	#1,r0
    bra	.LFUN_8c2169e0_1dc
    nop
.LFUN_8c2169e0_26:
    mov.l	.LFUN_8c2169e0_200,r7
    mov.l	.LFUN_8c2169e0_1fc,r1
    mov.l	@(0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c2169e0_80
    mov.l	.LFUN_8c2169e0_204,r6
    mov.l	@(24,r6),r1
    add	#1,r1
    mov.l	r1,@(24,r6)
    mov	#16,r2
    cmp/hi	r2,r1
    bf	.LFUN_8c2169e0_6a
    mov.l	.LFUN_8c2169e0_208,r2
    mov.w	.LFUN_8c2169e0_1f4,r1
    mov	r7,r3
    add	r1,r3
    mov.l	@(20,r3),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@(12,r3),r1
    mov.l	r1,@r2
    add	#28,r2
    mov.w	.LFUN_8c2169e0_1f6,r0
    mov.l	@(r0,r7),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	@(0,r3),r1
    mov.l	r1,@r2
    mov.w	.LFUN_8c2169e0_1f8,r1
    mov	r7,r2
    add	r1,r2
    mov	#0,r1
    mov.l	r1,@(16,r2)
    mov.l	r1,@(24,r6)
.LFUN_8c2169e0_6a:
    mov	#1,r1
    mov	#1,r0
    bra	.LFUN_8c2169e0_1dc
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2169e0_80:
    mov	#0,r12
    mov.l	.LFUN_8c2169e0_20c,r10
    mov.l	.LFUN_8c2169e0_210,r13
    mov	#0,r11
.LFUN_8c2169e0_88:
    mov	r12,r2
    shll2	r2
    mov	r10,r0
    mov.l	@(r0,r2),r1
    cmp/pz	r1
    bf	.LFUN_8c2169e0_d2
    mov.l	@(r0,r2),r1
    mov	r1,r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c2169e0_d2
    mov.l	.LFUN_8c2169e0_200,r3
    mov.w	.LFUN_8c2169e0_1f8,r1
    add	r1,r3
    mov.l	@(44,r3),r1
    tst	r1,r1
    bf	.LFUN_8c2169e0_100
    mov	r10,r0
    mov.l	@(r0,r2),r1
    mov	r1,r0
    cmp/eq	#4,r0
    bf	.LFUN_8c2169e0_e0
    mov	#5,r1
    mov	r10,r0
    mov.l	r1,@(r0,r2)
    mov.l	@(16,r3),r1
    tst	r1,r1
    bt	.LFUN_8c2169e0_c8
    mov.l	.LFUN_8c2169e0_204,r2
    mov.l	@(8,r2),r1
    add	#1,r1
    mov.l	r1,@(8,r2)
.LFUN_8c2169e0_c8:
    mov.l	r11,@(16,r13)
    mov.l	.LFUN_8c2169e0_214,r2
    mov	#2,r1
    mov.l	r1,@r2
    mov.l	r11,@r2
.LFUN_8c2169e0_d2:
    bra	.LFUN_8c2169e0_1c6
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2169e0_e0:
    mov.l	.LFUN_8c2169e0_218,r1
    mov	#1,r0
    mov.l	r0,@r1
    mov.l	r0,@r14
    bra	.LFUN_8c2169e0_194
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2169e0_100:
    mov.l	.LFUN_8c2169e0_218,r1
    mov	#1,r2
    mov.l	r2,@r1
    mov.l	r2,@r14
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r10),r0
    cmp/eq	#4,r0
    bf	.LFUN_8c2169e0_194
    mov.l	.LFUN_8c2169e0_204,r3
    mov.l	@r3,r2
    add	#1,r2
    mov.l	r2,@r3
    mov.l	@(44,r13),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c2169e0_194
    mov.l	@(8,r3),r1
    add	#1,r1
    mov.l	r1,@(8,r3)
    mov.l	.LFUN_8c2169e0_21c,r7
    mov.w	.LFUN_8c2169e0_1f4,r1
    mov.l	.LFUN_8c2169e0_200,r3
    add	r1,r3
    mov.l	@(16,r3),r1
    mov	#-2,r2
    and	r2,r1
    mov.l	r1,@r7
    mov.l	.LFUN_8c2169e0_214,r2
    mov	#6,r1
    mov.l	r1,@r2
    mov.l	r11,@r2
    mov.l	@(16,r3),r1
    mov.l	r1,@r7
    add	#-8,r15
    mov.l	.LFUN_8c2169e0_220,r0
    mov.l	@(36,r0),r4
    mov.l	@(40,r0),r5
    mov.l	r11,@r15
    mov.l	.LFUN_8c2169e0_200,r8
    add	#64,r8
    mov.l	@(44,r8),r1
    not	r1,r0
    and	#1,r0
    mov.l	r0,@(4,r15)
    mov.l	.LFUN_8c2169e0_224,r9
    mov	#0,r6
    mov	#1,r7
    jsr	@r9
    nop
    mov.l	.LFUN_8c2169e0_220,r1
    mov.l	@(36,r1),r4
    mov.l	@(40,r1),r5
    mov	#1,r2
    mov.l	r2,@r15
    mov.l	@(44,r8),r1
    not	r1,r0
    and	#1,r0
    mov.l	r0,@(4,r15)
    mov	#0,r6
    mov	#1,r7
    jsr	@r9
    nop
    mov	r12,r0
    shll2	r0
    mov	#5,r1
    mov.l	r1,@(r0,r10)
    mov.l	r11,@(16,r13)
    mov.l	.LFUN_8c2169e0_228,r2
    mov.l	@r2,r1
    add	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2169e0_204,r0
    mov.l	r11,@r0
    add	#8,r15
.LFUN_8c2169e0_194:
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r10),r0
    cmp/eq	#2,r0
    bf	.LFUN_8c2169e0_1c6
    mov.l	.LFUN_8c2169e0_204,r3
    mov.l	@(4,r3),r2
    add	#1,r2
    mov.l	r2,@(4,r3)
    mov.l	@(48,r13),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c2169e0_1c6
    mov.l	@(12,r3),r1
    add	#1,r1
    mov.l	r1,@(12,r3)
    mov.l	.LFUN_8c2169e0_22c,r1
    jsr	@r1
    nop
    mov	r12,r0
    shll2	r0
    mov	#-1,r1
    mov.l	r1,@(r0,r10)
    mov.l	r11,@(20,r13)
    mov.l	.LFUN_8c2169e0_204,r1
    mov.l	r11,@(4,r1)
.LFUN_8c2169e0_1c6:
    add	#1,r12
    mov	#3,r1
    cmp/gt	r1,r12
    bt	.LFUN_8c2169e0_1d2
    bra	.LFUN_8c2169e0_88
    nop
.LFUN_8c2169e0_1d2:
    mov.l	.LFUN_8c2169e0_210,r1
    mov.l	@(16,r1),r1
    mov.l	@r14,r2
    or	r1,r2
    mov	r2,r0
.LFUN_8c2169e0_1dc:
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
.LFUN_8c2169e0_1f4:
    .short	0x02bc
.LFUN_8c2169e0_1f6:
    .short	0x02b8
.LFUN_8c2169e0_1f8:
    .short	0x01fc
    nop
.LFUN_8c2169e0_1fc:
    .long	_kmiDeviceExtension+0x37c
.LFUN_8c2169e0_200:
    .long	_kmiDeviceExtension
.LFUN_8c2169e0_204:
    .long	_kmiDeviceExtension+0x508
.LFUN_8c2169e0_208:
    .long	0xa05f8048
.LFUN_8c2169e0_20c:
    .long	_kmiDeviceExtension+0x350
.LFUN_8c2169e0_210:
    .long	_kmiDeviceExtension+0x1fc
.LFUN_8c2169e0_214:
    .long	0xa05f8008
.LFUN_8c2169e0_218:
    .long	KM_INTERRUPT_STATE+0x0
.LFUN_8c2169e0_21c:
    .long	0xa05f8044
.LFUN_8c2169e0_220:
    .long	_kmiDeviceExtension+0x43c
.LFUN_8c2169e0_224:
    .long	FUN_8c219940
.LFUN_8c2169e0_228:
    .long	KM_INTERRUPT_STATE+0x4
.LFUN_8c2169e0_22c:
    .long	FUN_8c214ae0
    .balign 32
    .size FUN_8c2169e0,.-FUN_8c2169e0

    .section .text.FUN_8c217020,"ax",@progbits
    .align 5
    .global FUN_8c217020
    .type FUN_8c217020,@function
FUN_8c217020:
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
    mov	#0,r12
    mov.l	.LFUN_8c217020_188,r11
    add	#20,r11
    mov.l	.LFUN_8c217020_18c,r2
    mov.l	.LFUN_8c217020_190,r3
    mov	r2,r0
    add	#56,r0
    mov.l	r0,@r14
    mov.l	.LFUN_8c217020_194,r13
    add	#60,r13
.LFUN_8c217020_28:
    mov	r12,r0
    shll2	r0
    mov.l	@(r0,r11),r0
    cmp/eq	#3,r0
    bf	.LFUN_8c217020_3a
    mov.l	.LFUN_8c217020_198,r7
    mov.l	@(16,r7),r1
    tst	r1,r1
    bt	.LFUN_8c217020_3e
.LFUN_8c217020_3a:
    bra	.LFUN_8c217020_160
    nop
.LFUN_8c217020_3e:
    mov	#1,r9
    and	r12,r9
    mov.w	.LFUN_8c217020_184,r1
    mov.l	.LFUN_8c217020_19c,r10
    add	r1,r10
    mov	r9,r8
    add	#1,r8
    mov.l	@(8,r10),r1
    tst	r1,r8
    bt	.LFUN_8c217020_78
    add	#-8,r15
    mov.l	@(36,r2),r4
    mov.l	@(40,r2),r5
    mov.l	r9,@r15
    mov.l	@(44,r3),r1
    not	r1,r0
    and	#1,r0
    mov.l	r0,@(4,r15)
    mov.l	.LFUN_8c217020_1a0,r1
    mov	#0,r6
    mov	#1,r7
    jsr	@r1
    nop
    not	r8,r2
    mov.l	@(8,r10),r1
    mov	r2,r0
    and	r1,r0
    and	#3,r0
    mov.l	r0,@(8,r10)
.LFUN_8c217020_78:
    mov	#1,r1
    mov.l	.LFUN_8c217020_198,r0
    mov.l	r1,@(16,r0)
    mov	r12,r0
    shll2	r0
    mov	#4,r1
    mov.l	r1,@(r0,r11)
    mov.l	.LFUN_8c217020_19c,r1
    mov.l	@(8,r1),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c217020_9a
    mov.l	.LFUN_8c217020_1a4,r1
    mov	#2,r2
    mov.l	r2,@r1
    mov	#0,r2
    mov.l	r2,@r1
.LFUN_8c217020_9a:
    mov.l	.LFUN_8c217020_1a8,r3
    mov	#32,r2
    mul.l	r2,r9
    sts	macl,r1
    mov.l	@r14,r0
    mov.l	@(r0,r1),r1
    mov.l	r1,@r3
    add	#-12,r3
    sts	macl,r0
    mov.l	.LFUN_8c217020_19c,r2
    mov.l	.LFUN_8c217020_1ac,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@r3
    mov.l	@(56,r2),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c217020_e0
    mov.l	@(36,r2),r0
    and	#1,r0
    tst	r0,r0
    bf	.LFUN_8c217020_d6
    mov.l	@(36,r2),r0
    and	#44,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c217020_d6
    mov.l	.LFUN_8c217020_1b0,r2
    mov.l	.LFUN_8c217020_1b4,r1
    mov.l	@r1,r1
    mov	r1,r0
    bra	.LFUN_8c217020_da
    nop
.LFUN_8c217020_d6:
    mov.l	.LFUN_8c217020_1b0,r2
    mov	r9,r0
.LFUN_8c217020_da:
    shll2	r0
    mov.l	@(r0,r13),r1
    mov.l	r1,@r2
.LFUN_8c217020_e0:
    mov.l	.LFUN_8c217020_1b8,r3
    mov.l	.LFUN_8c217020_1bc,r2
    mov.l	@(60,r2),r1
    mov.l	r1,@r3
    add	#-4,r3
    mov.l	@(56,r2),r1
    mov	#-16,r2
    and	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c217020_1c0,r2
    mov.l	.LFUN_8c217020_1c4,r1
    mov.l	@(60,r1),r1
    mov.l	r1,@r2
    add	#4,r2
    mov.l	.LFUN_8c217020_19c,r7
    mov.l	.LFUN_8c217020_1c8,r3
    mov.l	@(0,r3),r1
    mov.l	r1,@r2
    add	#-32,r2
    mov.l	@(12,r3),r1
    mov.l	r1,@r2
    add	#-4,r2
    mov.l	@(20,r3),r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c217020_1cc,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	@(36,r7),r2
    mov	#-19,r1
    mov	r2,r0
    and	r1,r0
    cmp/eq	#32,r0
    bf	.LFUN_8c217020_142
    mov.l	.LFUN_8c217020_1b4,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c217020_136
    mov.l	.LFUN_8c217020_1d0,r1
    mov.l	.LFUN_8c217020_194,r3
    mov.l	@(8,r3),r2
    mov.l	.LFUN_8c217020_1d4,r3
    bra	.LFUN_8c217020_13e
    nop
.LFUN_8c217020_136:
    mov.l	.LFUN_8c217020_1d0,r1
    mov.l	.LFUN_8c217020_194,r7
    mov.l	@(8,r7),r2
    mov.l	.LFUN_8c217020_1d8,r3
.LFUN_8c217020_13e:
    or	r3,r2
    mov.l	r2,@r1
.LFUN_8c217020_142:
    mov.l	.LFUN_8c217020_1dc,r1
    mov.l	@r1,r1
    mov.l	.LFUN_8c217020_1e0,r0
    mov.l	r1,@(0,r0)
    mov.l	.LFUN_8c217020_188,r1
    mov.l	r12,@(40,r1)
    mov.l	.LFUN_8c217020_1e4,r2
    mov	#1,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c217020_1e8,r2
    mov	#-1,r1
    mov.l	r1,@r2
    bra	.LFUN_8c217020_16c
    nop
    nop
.LFUN_8c217020_160:
    add	#1,r12
    mov	#3,r1
    cmp/gt	r1,r12
    bt	.LFUN_8c217020_16c
    bra	.LFUN_8c217020_28
    nop
.LFUN_8c217020_16c:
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
.LFUN_8c217020_184:
    .short	0x01bc
    nop
.LFUN_8c217020_188:
    .long	_kmiDeviceExtension+0x33c
.LFUN_8c217020_18c:
    .long	_kmiDeviceExtension+0x43c
.LFUN_8c217020_190:
    .long	_kmiDeviceExtension+0x40
.LFUN_8c217020_194:
    .long	_kmiDeviceExtension+0x2fc
.LFUN_8c217020_198:
    .long	_kmiDeviceExtension+0x1fc
.LFUN_8c217020_19c:
    .long	_kmiDeviceExtension
.LFUN_8c217020_1a0:
    .long	FUN_8c219940
.LFUN_8c217020_1a4:
    .long	0xa05f8008
.LFUN_8c217020_1a8:
    .long	0xa05f802c
.LFUN_8c217020_1ac:
    .long	_kmiDeviceExtension+0x488
.LFUN_8c217020_1b0:
    .long	0xa05f8060
.LFUN_8c217020_1b4:
    .long	KM_INTERRUPT_STATE+0xc
.LFUN_8c217020_1b8:
    .long	0xa05f808c
.LFUN_8c217020_1bc:
    .long	_kmiDeviceExtension+0x17c
.LFUN_8c217020_1c0:
    .long	0xa05f8068
.LFUN_8c217020_1c4:
    .long	_kmiDeviceExtension+0x27c
.LFUN_8c217020_1c8:
    .long	_kmiDeviceExtension+0x2bc
.LFUN_8c217020_1cc:
    .long	_kmiDeviceExtension+0x508
.LFUN_8c217020_1d0:
    .long	0xa05f80f4
.LFUN_8c217020_1d4:
    .long	0x00020000
.LFUN_8c217020_1d8:
    .long	0x00060000
.LFUN_8c217020_1dc:
    .long	0xffd8000c
.LFUN_8c217020_1e0:
    .long	_kmiDeviceExtension+0x52c+28
.LFUN_8c217020_1e4:
    .long	KM_INTERRUPT_STATE+0x8
.LFUN_8c217020_1e8:
    .long	0xa05f8014
    .balign 32
    .size FUN_8c217020,.-FUN_8c217020

    .section .text.FUN_8c217220,"ax",@progbits
    .align 5
    .global FUN_8c217220
    .type FUN_8c217220,@function
FUN_8c217220:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c217220_60,r2
    mov	#8,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c217220_64,r1
    mov.l	@(56,r1),r0
    or	#2,r0
    mov.l	r0,@(56,r1)
    mov.l	.LFUN_8c217220_68,r2
    mov.l	@(56,r2),r1
    add	#1,r1
    mov.l	r1,@(56,r2)
    mov.l	.LFUN_8c217220_6c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c217220_52
    mov.l	.LFUN_8c217220_70,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c217220_52
    mov.l	.LFUN_8c217220_74,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c217220_78,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c217220_46
    mov	#1,r0
    bra	.LFUN_8c217220_54
    nop
.LFUN_8c217220_46:
    mov.l	.LFUN_8c217220_7c,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c217220_68,r2
    mov	#0,r1
    mov.l	r1,@(60,r2)
.LFUN_8c217220_52:
    mov	#0,r0
.LFUN_8c217220_54:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c217220_60:
    .long	0xa05f6900
.LFUN_8c217220_64:
    .long	_kmiDeviceExtension+0x27c
.LFUN_8c217220_68:
    .long	_kmiDeviceExtension+0x33c
.LFUN_8c217220_6c:
    .long	FUN_8c216920
.LFUN_8c217220_70:
    .long	FUN_8c2169e0
.LFUN_8c217220_74:
    .long	FUN_8c216c20
.LFUN_8c217220_78:
    .long	FUN_8c216d40
.LFUN_8c217220_7c:
    .long	FUN_8c217020
    .size FUN_8c217220,.-FUN_8c217220

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2175e0,"ax",@progbits
    .align 5
    .global FUN_8c2175e0
    .type FUN_8c2175e0,@function
FUN_8c2175e0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2175e0_2c,r2
    mov	#2,r1
    mov.l	r1,@r2
    mov.l	.LFUN_8c2175e0_30,r1
    mov.l	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2175e0_1a
    mov.l	.LFUN_8c2175e0_34,r1
    mov.l	@(56,r1),r0
    or	#16,r0
    mov.l	r0,@(56,r1)
.LFUN_8c2175e0_1a:
    mov.l	.LFUN_8c2175e0_30,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2175e0_2c:
    .long	0xa05f6908
.LFUN_8c2175e0_30:
    .long	KM_INTERRUPT_STATE+0x8
.LFUN_8c2175e0_34:
    .long	_kmiDeviceExtension+0x27c
    .balign 32
    .size FUN_8c2175e0,.-FUN_8c2175e0
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text._kmiPVRInterrupt,"ax",@progbits
    .align 5
    .global _kmiPVRInterrupt
    .type _kmiPVRInterrupt,@function
_kmiPVRInterrupt:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.L_kmiPVRInterrupt_1b8,r1
    mov.l	@r1,r8
    mov	#8,r1
    and	r8,r1
    tst	r1,r1
    bt	.L_kmiPVRInterrupt_2e
    mov.l	.L_kmiPVRInterrupt_1bc,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_2e
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_2e:
    mov	#32,r1
    and	r8,r1
    tst	r1,r1
    bt	.L_kmiPVRInterrupt_48
    mov.l	.L_kmiPVRInterrupt_1c4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_48
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_48:
    mov	#4,r1
    and	r8,r1
    tst	r1,r1
    bt	.L_kmiPVRInterrupt_62
    mov.l	.L_kmiPVRInterrupt_1c8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_62
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_62:
    mov.l	.L_kmiPVRInterrupt_1cc,r1
    tst	r1,r8
    bt	.L_kmiPVRInterrupt_7a
    mov.l	.L_kmiPVRInterrupt_1d0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_7a
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_7a:
    mov	#64,r1
    and	r8,r1
    tst	r1,r1
    bt	.L_kmiPVRInterrupt_94
    mov.l	.L_kmiPVRInterrupt_1d4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_94
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_94:
    mov.w	.L_kmiPVRInterrupt_1b0,r1
    and	r8,r1
    tst	r1,r1
    bt	.L_kmiPVRInterrupt_ae
    mov.l	.L_kmiPVRInterrupt_1d8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_ae
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_ae:
    mov.w	.L_kmiPVRInterrupt_1b2,r1
    tst	r1,r8
    bt	.L_kmiPVRInterrupt_c6
    mov.l	.L_kmiPVRInterrupt_1dc,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_c6
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_c6:
    mov.w	.L_kmiPVRInterrupt_1b4,r1
    tst	r1,r8
    bt	.L_kmiPVRInterrupt_de
    mov.l	.L_kmiPVRInterrupt_1e0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_de
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_de:
    mov.w	.L_kmiPVRInterrupt_1b6,r1
    tst	r1,r8
    bt	.L_kmiPVRInterrupt_f6
    mov.l	.L_kmiPVRInterrupt_1e4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_f6
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_f6:
    mov.l	.L_kmiPVRInterrupt_1e8,r1
    tst	r1,r8
    bt	.L_kmiPVRInterrupt_10e
    mov.l	.L_kmiPVRInterrupt_1ec,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_10e
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_10e:
    mov.l	.L_kmiPVRInterrupt_1f0,r1
    mov.l	@r1,r8
    mov	#4,r1
    and	r8,r1
    tst	r1,r1
    bt	.L_kmiPVRInterrupt_12c
    mov.l	.L_kmiPVRInterrupt_1f4,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_12c
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_12c:
    mov	#8,r1
    and	r8,r1
    tst	r1,r1
    bt	.L_kmiPVRInterrupt_146
    mov.l	.L_kmiPVRInterrupt_1f8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_146
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_146:
    mov	r8,r0
    and	#2,r0
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_160
    mov.l	.L_kmiPVRInterrupt_1fc,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_kmiPVRInterrupt_160
    mov.l	.L_kmiPVRInterrupt_1c0,r1
    mov	r0,r4
    jsr	@r1
    nop
.L_kmiPVRInterrupt_160:
    mov	#0,r8
    mov.l	.L_kmiPVRInterrupt_200,r9
    mov.l	.L_kmiPVRInterrupt_204,r10
    mov	r10,r11
    add	#60,r11
    mov.l	.L_kmiPVRInterrupt_208,r12
.L_kmiPVRInterrupt_16c:
    mov	#1,r1
    mov	r1,r2
    shld	r8,r2
    mov.l	@(56,r9),r1
    tst	r1,r2
    bt	.L_kmiPVRInterrupt_192
    not	r2,r1
    mov.l	@(56,r9),r2
    and	r2,r1
    mov.l	r1,@(56,r9)
    mov	r8,r0
    shll2	r0
    add	r0,r0
    mov	r10,r1
    add	#56,r1
    mov.l	@(r0,r1),r4
    mov.l	@(r0,r11),r5
    jsr	@r12
    nop
.L_kmiPVRInterrupt_192:
    add	#1,r8
    mov	#9,r1
    cmp/gt	r1,r8
    bf	.L_kmiPVRInterrupt_16c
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
.L_kmiPVRInterrupt_1b0:
    .short	0x0080
.L_kmiPVRInterrupt_1b2:
    .short	0x0100
.L_kmiPVRInterrupt_1b4:
    .short	0x0200
.L_kmiPVRInterrupt_1b6:
    .short	0x0400
.L_kmiPVRInterrupt_1b8:
    .long	0xa05f6900
.L_kmiPVRInterrupt_1bc:
    .long	FUN_8c217220
.L_kmiPVRInterrupt_1c0:
    .long	FUN_8c2114e0
.L_kmiPVRInterrupt_1c4:
    .long	FUN_8c216760
.L_kmiPVRInterrupt_1c8:
    .long	FUN_8c2166a0
.L_kmiPVRInterrupt_1cc:
    .long	0x00080000
.L_kmiPVRInterrupt_1d0:
    .long	KM_DMA_COMPLETION
.L_kmiPVRInterrupt_1d4:
    .long	FUN_8c2168e0
.L_kmiPVRInterrupt_1d8:
    .long	FUN_8c2167a0
.L_kmiPVRInterrupt_1dc:
    .long	KM_LIST_COMPLETION
.L_kmiPVRInterrupt_1e0:
    .long	FUN_8c216820
.L_kmiPVRInterrupt_1e4:
    .long	FUN_8c216860
.L_kmiPVRInterrupt_1e8:
    .long	0x00200000
.L_kmiPVRInterrupt_1ec:
    .long	KM_PUNCH_THROUGH_COMPLETION
.L_kmiPVRInterrupt_1f0:
    .long	0xa05f6908
.L_kmiPVRInterrupt_1f4:
    .long	KM_INTERRUPT_1
.L_kmiPVRInterrupt_1f8:
    .long	KM_INTERRUPT_2
.L_kmiPVRInterrupt_1fc:
    .long	FUN_8c2175e0
.L_kmiPVRInterrupt_200:
    .long	_kmiDeviceExtension+0x27c
.L_kmiPVRInterrupt_204:
    .long	_kmiDeviceExtension+0x1fc
.L_kmiPVRInterrupt_208:
    .long	_kmiExCallBackFunc
    .balign 32
    .size _kmiPVRInterrupt,.-_kmiPVRInterrupt
#endif

    .section .text.FUN_8c219940,"ax",@progbits
    .align 5
    .global FUN_8c219940
    .type FUN_8c219940,@function
FUN_8c219940:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-108,r15
    add	#-104,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    mov	r6,r10
    mov.w	.LFUN_8c219940_1e8,r0
    add	r14,r0
    mov.l	@(56,r0),r11
    mov	#0,r1
    mov.l	r1,@(16,r0)
    mov.l	.LFUN_8c219940_1f4,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    movt	r3
    mov.w	.LFUN_8c219940_1ea,r0
    mov.l	r3,@(r0,r14)
    mov.l	.LFUN_8c219940_1f8,r1
    mov.l	@(20,r1),r1
    tst	r1,r1
    bf	.LFUN_8c219940_42
    mov.l	.LFUN_8c219940_1fc,r1
    mov	r11,r6
    jsr	@r1
    nop
.LFUN_8c219940_42:
    mul.l	r8,r9
    sts	macl,r5
    mov.w	.LFUN_8c219940_1ec,r0
    mov.l	r5,@(r0,r14)
    mov	#24,r1
    mul.l	r1,r5
    sts	macl,r4
    mov	#32,r6
    mul.l	r6,r11
    sts	macl,r0
    mov.l	.LFUN_8c219940_200,r8
    mov.l	.LFUN_8c219940_204,r3
    mov	r3,r7
    add	#56,r7
    mul.l	r4,r10
    sts	macl,r2
    mov.l	@(r0,r7),r1
    add	r1,r2
    mov.w	.LFUN_8c219940_1ee,r0
    mov.l	r2,@(r0,r14)
    mov.l	@(8,r8),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c219940_b0
    mov.l	@(44,r3),r1
    tst	r1,r1
    bt	.LFUN_8c219940_b0
    mul.l	r6,r11
    sts	macl,r0
    shll2	r4
    mov.l	@(r0,r7),r2
    mov	r3,r1
    add	#52,r1
    mov.l	@(r0,r1),r5
    mov.l	.LFUN_8c219940_208,r1
    add	r2,r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c219940_1e8,r1
    add	r14,r1
    mov.l	r0,@(12,r1)
    mov	#0,r2
    mov.l	r2,@(16,r1)
    mov.w	.LFUN_8c219940_1f0,r0
    mov.l	@(r0,r8),r1
    tst	r1,r1
    bf	.LFUN_8c219940_b0
    add	#8,r0
    mov.l	@(r0,r8),r1
    tst	r1,r1
    bt	.LFUN_8c219940_b0
    mov.w	.LFUN_8c219940_1e8,r3
    add	r14,r3
    mov.l	@(4,r3),r4
    mov.l	r4,@(16,r3)
.LFUN_8c219940_b0:
    mov.l	.LFUN_8c219940_200,r1
    mov.l	@(8,r1),r0
    and	#128,r0
    tst	r0,r0
    bt	.LFUN_8c219940_cc
    mov.l	.LFUN_8c219940_20c,r1
    mov.w	.LFUN_8c219940_1ee,r0
    mov.l	@(r0,r14),r4
    jsr	@r1
    nop
    mov.w	.LFUN_8c219940_1ee,r0
    mov.l	@(r0,r14),r7
    add	#24,r7
    mov.l	r7,@(r0,r14)
.LFUN_8c219940_cc:
    mov.l	.LFUN_8c219940_210,r6
    mov.l	@(56,r6),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    mov.l	.LFUN_8c219940_214,r2
    and	r2,r1
    mov	#124,r0
    add	r14,r0
    mov.l	r1,@(28,r0)
    mov.l	@(60,r6),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(32,r0)
    mov.l	.LFUN_8c219940_218,r7
    mov.l	@(0,r7),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(36,r0)
    mov.l	@(4,r7),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(40,r0)
    mov.l	@(8,r7),r1
    tst	r1,r1
    movt	r1
    neg	r1,r1
    and	r2,r1
    mov.l	r1,@(52,r0)
    mov.l	.LFUN_8c219940_21c,r2
    mov.l	@(56,r6),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov	#64,r3
    add	r14,r3
    mov.l	r1,@(56,r3)
    mov.l	@(60,r6),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov.l	r1,@(60,r3)
    mov.l	@(0,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov	#124,r4
    add	r14,r4
    mov.l	r1,@(4,r4)
    mov.l	@(4,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov.l	r1,@(8,r4)
    mov.l	@(8,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    shll2	r1
    mov.l	r1,@(44,r4)
    mov	#32,r1
    mul.l	r1,r11
    sts	macl,r0
    mov	r6,r1
    add	#0,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(12,r4)
    mov.l	@(56,r6),r1
    mov	r1,r0
    shll2	r0
    mov.w	.LFUN_8c219940_1e8,r5
    add	r14,r5
    mov.l	@(8,r5),r3
    shll2	r3
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    mov.l	@(12,r4),r0
    add	r1,r0
    mov.l	r0,@(16,r4)
    mov.l	@(60,r6),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    mov.l	@(16,r4),r5
    add	r1,r5
    mov.l	r5,@(20,r4)
    mov.l	@(0,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    add	r1,r5
    mov.l	r5,@(24,r4)
    mov.l	@(4,r7),r1
    mov	r1,r0
    shll2	r0
    mov.l	@(r0,r2),r1
    mul.l	r1,r3
    sts	macl,r1
    add	r1,r5
    mov.l	r5,@(48,r4)
    mov	#0,r12
    mov.w	.LFUN_8c219940_1ec,r0
    mov.l	@(r0,r14),r6
    cmp/hs	r6,r12
    bf	.LFUN_8c219940_1c0
    bra	.LFUN_8c219940_542
    nop
.LFUN_8c219940_1c0:
    mov.l	.LFUN_8c219940_214,r10
    mov	r14,r11
    add	#72,r11
    mov	r14,r0
    add	#24,r0
    mov.w	.LFUN_8c219940_1e8,r7
    add	r14,r7
    mov.l	r0,@(20,r7)
    mov	r14,r13
    add	#48,r13
.LFUN_8c219940_1d4:
    mov	#0,r8
    mov.w	.LFUN_8c219940_1f2,r0
    mov.l	@(r0,r14),r1
    tst	r1,r1
    bt	.LFUN_8c219940_220
    mov	r1,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c219940_260
    bra	.LFUN_8c219940_28e
    nop
.LFUN_8c219940_1e8:
    .short	0x00bc
.LFUN_8c219940_1ea:
    .short	0x00c0
.LFUN_8c219940_1ec:
    .short	0x00c4
.LFUN_8c219940_1ee:
    .short	0x00b4
.LFUN_8c219940_1f0:
    .short	0x04b4
.LFUN_8c219940_1f2:
    .short	0x00f8
.LFUN_8c219940_1f4:
    .long	_kmiDeviceExtension+0x1bc
.LFUN_8c219940_1f8:
    .long	_kmiDeviceExtension+0x1fc
.LFUN_8c219940_1fc:
    .long	FUN_8c219720
.LFUN_8c219940_200:
    .long	_kmiDeviceExtension
.LFUN_8c219940_204:
    .long	_kmiDeviceExtension+0x43c
.LFUN_8c219940_208:
    .long	FUN_8c219840
.LFUN_8c219940_20c:
    .long	FUN_8c219900
.LFUN_8c219940_210:
    .long	_kmiDeviceExtension+0x47c
.LFUN_8c219940_214:
    .long	0x80000000
.LFUN_8c219940_218:
    .long	_kmiDeviceExtension+0x4bc
.LFUN_8c219940_21c:
    .long	KM_OBJECT_SIZES+0x0
.LFUN_8c219940_220:
    mov.l	.LFUN_8c219940_39c,r1
    mov.l	@(40,r1),r5
    mov	r12,r4
    mov.l	.LFUN_8c219940_3a0,r2
    jsr	@r2
    nop
    mov	#124,r2
    add	r14,r2
    sts	fpul,r3
    mov.l	r3,@(60,r2)
    mov.l	.LFUN_8c219940_39c,r3
    mov.l	@(40,r3),r2
    mov	r12,r4
    mov	r2,r5
    mov.l	.LFUN_8c219940_3a0,r6
    jsr	@r6
    nop
    sts	fpul,r3
    mul.l	r2,r3
    sts	macl,r1
    mov	r12,r0
    sub	r1,r0
    mov.w	.LFUN_8c219940_394,r7
    add	r14,r7
    mov.l	r0,@(0,r7)
    bra	.LFUN_8c219940_28e
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_260:
    mov.l	.LFUN_8c219940_39c,r1
    mov.l	@(36,r1),r2
    mov	r12,r4
    mov	r2,r5
    mov.l	.LFUN_8c219940_3a0,r6
    jsr	@r6
    nop
    sts	fpul,r3
    mul.l	r2,r3
    sts	macl,r1
    mov	r12,r0
    sub	r1,r0
    mov	#124,r7
    add	r14,r7
    mov.l	r0,@(60,r7)
    mov.l	.LFUN_8c219940_39c,r1
    mov.l	@(36,r1),r5
    mov	r12,r4
    jsr	@r6
    nop
    mov.w	.LFUN_8c219940_394,r0
    sts	fpul,r3
    mov.l	r3,@(r0,r14)
.LFUN_8c219940_28e:
    mov.w	.LFUN_8c219940_396,r1
    mov.l	.LFUN_8c219940_3a4,r2
    add	r1,r2
    mov.l	@(16,r2),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c219940_2b0
    mov.l	@(20,r2),r1
    mov.w	.LFUN_8c219940_398,r0
    mov.l	@(r0,r14),r4
    cmp/hs	r4,r1
    bf	.LFUN_8c219940_2ae
    mov.l	@(24,r2),r1
    add	#4,r0
    mov.l	@(r0,r14),r5
    cmp/hs	r5,r1
    bt	.LFUN_8c219940_2b0
.LFUN_8c219940_2ae:
    mov.l	.LFUN_8c219940_3a8,r8
.LFUN_8c219940_2b0:
    mov.l	.LFUN_8c219940_39c,r6
    mov.l	@(36,r6),r1
    mov.w	.LFUN_8c219940_394,r0
    mov.l	@(r0,r14),r7
    mul.l	r1,r7
    sts	macl,r7
    add	#-4,r0
    mov.l	@(r0,r14),r0
    add	r0,r7
    mov	#0,r3
    mov	#29,r1
    mov.w	.LFUN_8c219940_39a,r0
    mov.l	@(r0,r14),r5
    shld	r1,r5
    mov	#0,r2
    mov.w	.LFUN_8c219940_394,r4
    add	r14,r4
    mov.l	@(0,r4),r0
    and	#63,r0
    shll8	r0
    mov	#124,r1
    add	r14,r1
    mov.l	@(60,r1),r6
    shll2	r6
    extu.b	r6,r6
    mov.l	@(8,r4),r1
    add	#-1,r1
    cmp/eq	r1,r12
    bf	.LFUN_8c219940_2f4
    mov	r5,r1
    or	r10,r1
    or	r3,r1
    bra	.LFUN_8c219940_2f8
    nop
.LFUN_8c219940_2f4:
    mov	r3,r1
    or	r5,r1
.LFUN_8c219940_2f8:
    or	r2,r1
    or	r0,r1
    or	r6,r1
    mov.l	r1,@r14
    mov	#124,r3
    add	r14,r3
    mov.l	@(28,r3),r2
    or	r8,r2
    mov	#120,r0
    mov.l	@(r0,r14),r4
    mul.l	r4,r7
    sts	macl,r1
    mov.l	@(12,r3),r5
    add	r5,r1
    or	r1,r2
    mov.l	r2,@(4,r14)
    mov.l	@(32,r3),r2
    or	r8,r2
    mov	#124,r0
    mov.l	@(r0,r14),r6
    mul.l	r6,r7
    sts	macl,r1
    mov.l	@(16,r3),r0
    add	r0,r1
    or	r1,r2
    mov.l	r2,@(8,r14)
    mov.l	@(36,r3),r2
    or	r8,r2
    mov.l	@(4,r3),r1
    mul.l	r1,r7
    sts	macl,r1
    mov.l	@(20,r3),r3
    add	r3,r1
    mov	r2,r3
    or	r1,r3
    mov.l	r3,@(12,r14)
    mov	#124,r4
    add	r14,r4
    mov.l	@(40,r4),r2
    or	r8,r2
    mov.l	@(8,r4),r5
    mul.l	r5,r7
    sts	macl,r1
    mov.l	@(24,r4),r6
    add	r6,r1
    or	r1,r2
    mov.l	r2,@(16,r14)
    mov.l	.LFUN_8c219940_3ac,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.LFUN_8c219940_364
    mov.l	r3,@(20,r14)
    bra	.LFUN_8c219940_37a
    nop
.LFUN_8c219940_364:
    mov	#124,r0
    add	r14,r0
    mov.l	@(52,r0),r2
    or	r8,r2
    mov.l	@(44,r0),r1
    mul.l	r1,r7
    sts	macl,r1
    mov.l	@(48,r0),r3
    add	r3,r1
    or	r1,r2
    mov.l	r2,@(20,r14)
.LFUN_8c219940_37a:
    mov.w	.LFUN_8c219940_396,r1
    mov.l	.LFUN_8c219940_3a4,r2
    add	r1,r2
    mov.l	@(28,r2),r1
    tst	r1,r1
    bt	.LFUN_8c219940_3c4
    mov.l	@(32,r2),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c219940_3c0
    mov.l	@(8,r14),r1
    mov.l	r1,@(16,r14)
    bra	.LFUN_8c219940_3c4
    nop
.LFUN_8c219940_394:
    .short	0x00bc
.LFUN_8c219940_396:
    .short	0x01bc
.LFUN_8c219940_398:
    .short	0x00b8
.LFUN_8c219940_39a:
    .short	0x00c0
.LFUN_8c219940_39c:
    .long	_kmiDeviceExtension+0x43c
.LFUN_8c219940_3a0:
    .long	___udivsi3_i4
.LFUN_8c219940_3a4:
    .long	_kmiDeviceExtension
.LFUN_8c219940_3a8:
    .long	0x80000000
.LFUN_8c219940_3ac:
    .long	KM_OBJECT_SIZES+0x10
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_3c0:
    mov.l	@(16,r14),r1
    mov.l	r1,@(8,r14)
.LFUN_8c219940_3c4:
    mov.l	.LFUN_8c219940_564,r1
    mov.l	@(8,r1),r0
    and	#32,r0
    tst	r0,r0
    bf	.LFUN_8c219940_3d2
    bra	.LFUN_8c219940_520
    nop
.LFUN_8c219940_3d2:
    mov.l	.LFUN_8c219940_568,r4
    mov.l	@(44,r4),r1
    tst	r1,r1
    bt	.LFUN_8c219940_4c0
    mov.l	@r14,r1
    mov.l	r1,@(24,r14)
    mov.l	r1,@(48,r14)
    mov.l	r1,@r11
    mov.l	@r14,r2
    mov.l	.LFUN_8c219940_56c,r1
    and	r1,r2
    mov.l	@(24,r14),r3
    and	r1,r3
    mov.l	@(48,r14),r7
    and	r1,r7
    mov.l	.LFUN_8c219940_570,r1
    and	r1,r2
    mov.l	r2,@r14
    mov.l	.LFUN_8c219940_574,r2
    or	r2,r3
    mov.l	r3,@(24,r14)
    or	r2,r7
    mov.l	r7,@(48,r14)
    mov.l	@r11,r1
    or	r2,r1
    mov.l	r1,@r11
    mov.l	@r14,r1
    mov.l	.LFUN_8c219940_578,r2
    or	r2,r1
    mov.l	r1,@r14
    mov.l	@(24,r14),r1
    or	r2,r1
    mov.l	r1,@(24,r14)
    mov.l	@(48,r14),r1
    or	r2,r1
    mov.l	r1,@(48,r14)
    mov.l	@r11,r1
    mov.l	.LFUN_8c219940_57c,r2
    and	r2,r1
    mov.l	r1,@r11
    mov.l	@(24,r14),r1
    mov.l	.LFUN_8c219940_580,r2
    and	r2,r1
    mov.l	r1,@(24,r14)
    mov.w	.LFUN_8c219940_55c,r0
    mov.l	@(r0,r14),r5
    tst	r5,r5
    bt	.LFUN_8c219940_438
    add	#-4,r0
    mov.l	@(r0,r14),r6
    mov.l	r6,@(4,r14)
.LFUN_8c219940_438:
    mov.w	.LFUN_8c219940_55e,r0
    mov.l	@(r0,r14),r7
    mov.l	r10,@(4,r7)
    mov.l	r10,@(8,r7)
    add	#-8,r0
    mov.l	@(r0,r14),r2
    mov.l	r2,@(12,r7)
    mov.l	r10,@(16,r7)
    mov.l	r10,@(20,r7)
    mov.l	r10,@(4,r13)
    mov.l	r10,@(8,r13)
    mov.l	@(12,r14),r1
    mov.l	r1,@(12,r13)
    mov.l	@(16,r14),r1
    mov.l	r1,@(16,r13)
    mov.l	r10,@(20,r13)
    mov.l	r10,@(12,r14)
    mov.l	r10,@(16,r14)
    mov.l	r10,@(4,r11)
    mov.l	r10,@(8,r11)
    mov.l	r10,@(12,r11)
    mov.l	r10,@(16,r11)
    mov.l	r10,@(20,r11)
    mov	#96,r1
    mul.l	r1,r12
    sts	macl,r1
    add	#-20,r0
    mov.l	@(r0,r14),r9
    add	r1,r9
    mov	r9,r4
    mov	r14,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r7
    jsr	@r7
    nop
    mov	r9,r4
    add	#24,r4
    mov.w	.LFUN_8c219940_55e,r0
    mov.l	@(r0,r14),r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r1
    jsr	@r1
    nop
    mov	r9,r4
    add	#48,r4
    mov	r13,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r2
    jsr	@r2
    nop
    mov	r9,r4
    add	#72,r4
    mov	r11,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r3
    jsr	@r3
    nop
    bra	.LFUN_8c219940_534
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_4c0:
    mov	r14,r8
    add	#96,r8
    mov.l	@r14,r1
    mov.l	r1,@r8
    mov.l	@r14,r1
    mov.l	.LFUN_8c219940_56c,r2
    and	r2,r1
    mov.l	.LFUN_8c219940_570,r2
    and	r2,r1
    mov.l	.LFUN_8c219940_578,r2
    or	r2,r1
    mov.l	r1,@r14
    mov.l	@r8,r2
    mov.l	.LFUN_8c219940_574,r1
    or	r1,r2
    mov.l	.LFUN_8c219940_57c,r1
    and	r1,r2
    mov.l	r2,@r8
    mov.l	r10,@(4,r8)
    mov.l	r10,@(8,r8)
    mov.l	r10,@(12,r8)
    mov.l	r10,@(16,r8)
    mov.l	r10,@(20,r8)
    mov	#48,r1
    mul.l	r1,r12
    sts	macl,r1
    mov.w	.LFUN_8c219940_560,r0
    mov.l	@(r0,r14),r9
    add	r1,r9
    mov	r9,r4
    mov	r14,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r7
    jsr	@r7
    nop
    mov	r9,r4
    add	#24,r4
    mov	r8,r5
    mov	#24,r6
    mov.l	.LFUN_8c219940_584,r1
    jsr	@r1
    nop
    bra	.LFUN_8c219940_534
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219940_520:
    mov	#24,r6
    mul.l	r6,r12
    sts	macl,r1
    mov.w	.LFUN_8c219940_560,r0
    mov.l	@(r0,r14),r4
    add	r1,r4
    mov	r14,r5
    mov.l	.LFUN_8c219940_584,r3
    jsr	@r3
    nop
.LFUN_8c219940_534:
    add	#1,r12
    mov.w	.LFUN_8c219940_562,r0
    mov.l	@(r0,r14),r4
    cmp/hs	r4,r12
    bt	.LFUN_8c219940_542
    bra	.LFUN_8c219940_1d4
    nop
.LFUN_8c219940_542:
    add	#104,r14
    add	#108,r14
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
.LFUN_8c219940_55c:
    .short	0x00cc
.LFUN_8c219940_55e:
    .short	0x00d0
.LFUN_8c219940_560:
    .short	0x00b4
.LFUN_8c219940_562:
    .short	0x00c4
.LFUN_8c219940_564:
    .long	_kmiDeviceExtension
.LFUN_8c219940_568:
    .long	_kmiDeviceExtension+0x43c
.LFUN_8c219940_56c:
    .long	0x7fffffff
.LFUN_8c219940_570:
    .long	0xbfffffff
.LFUN_8c219940_574:
    .long	0x40000000
.LFUN_8c219940_578:
    .long	0x10000000
.LFUN_8c219940_57c:
    .long	0xefffffff
.LFUN_8c219940_580:
    .long	0xdfffffff
.LFUN_8c219940_584:
    .long	KM_COPY_TO_PVR
    .balign 32
    .size FUN_8c219940,.-FUN_8c219940

    .section .text.FUN_8c219f40,"ax",@progbits
    .align 5
    .global FUN_8c219f40
    .type FUN_8c219f40,@function
FUN_8c219f40:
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
    mov.l	@(52,r14),r3
    mov.l	.LFUN_8c219f40_1a8,r6
    mov	r6,r1
    add	#64,r1
    mov.l	r3,@(44,r1)
    mov	#1,r1
    and	r3,r1
    tst	r1,r1
    movt	r0
    mov.l	r0,@r14
    mov.w	.LFUN_8c219f40_1a0,r1
    mov	r6,r7
    add	r1,r7
    mov	r3,r0
    shlr16	r0
    and	#1,r0
    mov.l	r0,@(52,r7)
    mov	r3,r0
    shlr16	r0
    shlr	r0
    and	#3,r0
    mov.l	r0,@(56,r7)
    mov.l	.LFUN_8c219f40_1ac,r1
    and	r3,r1
    mov	#-19,r2
    shld	r2,r1
    mov.l	r1,@(60,r7)
    mov.w	.LFUN_8c219f40_1a2,r1
    mov	r6,r7
    add	r1,r7
    mov.l	.LFUN_8c219f40_1b0,r1
    and	r3,r1
    mov	#-21,r2
    shld	r2,r1
    mov.l	r1,@(0,r7)
    mov.l	.LFUN_8c219f40_1b4,r1
    and	r3,r1
    mov	#-23,r2
    shld	r2,r1
    mov.l	r1,@(4,r7)
    mov.l	.LFUN_8c219f40_1b8,r1
    and	r1,r3
    mov	#-25,r1
    shld	r1,r3
    mov.l	r3,@(8,r7)
    mov.w	.LFUN_8c219f40_1a4,r1
    add	r1,r6
    mov.l	@(32,r6),r2
    shlr2	r2
    mov	r2,r1
    add	r1,r1
    add	r2,r1
    mov.l	r1,@(20,r6)
    mov.l	.LFUN_8c219f40_1bc,r1
    mov.l	@(36,r1),r2
    mov.l	@(40,r1),r1
    mul.l	r1,r2
    sts	macl,r4
    mov.l	.LFUN_8c219f40_1c0,r1
    jsr	@r1
    nop
    mov	r0,r12
    mov	#0,r6
    mov	#32,r4
    mov.l	.LFUN_8c219f40_1bc,r10
    mov	r10,r8
    add	#56,r8
    mov	r10,r11
    add	#52,r11
    mov.l	.LFUN_8c219f40_1c4,r1
    mov	r1,r13
    add	#0,r13
    mov	r1,r2
    add	#4,r2
    mov.l	r2,@(4,r14)
    mov	r1,r0
    add	#8,r0
    mov.l	r0,@(8,r14)
    add	#8,r2
    mov.l	r2,@(12,r14)
    add	#16,r1
    mov.l	r1,@(16,r14)
.LFUN_8c219f40_b8:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r11),r1
    mov.l	@(32,r10),r2
    add	r2,r1
    mov	r8,r0
    mov.l	r1,@(r0,r3)
    mov.l	.LFUN_8c219f40_1a8,r1
    mov.l	@(8,r1),r0
    and	#32,r0
    tst	r0,r0
    bt	.LFUN_8c219f40_120
    mov.l	@(44,r10),r1
    tst	r1,r1
    bt	.LFUN_8c219f40_f4
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r8),r1
    add	#-68,r1
    mov	r8,r0
    mov.l	r1,@(r0,r2)
    sts	macl,r0
    mov.l	@(36,r10),r2
    mov.l	@(40,r10),r1
    mul.l	r1,r2
    sts	macl,r2
    mov	#96,r1
    bra	.LFUN_8c219f40_130
    nop
.LFUN_8c219f40_f4:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(36,r10),r2
    mov.l	@(40,r10),r1
    mul.l	r1,r2
    sts	macl,r2
    mov	#48,r1
    bra	.LFUN_8c219f40_130
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219f40_120:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(36,r10),r2
    mov.l	@(40,r10),r1
    mul.l	r1,r2
    sts	macl,r2
    mov	#24,r1
.LFUN_8c219f40_130:
    mul.l	r1,r2
    sts	macl,r2
    mov.l	@(r0,r8),r1
    sub	r2,r1
    mov	r8,r0
    mov.l	r1,@(r0,r3)
    mov.l	.LFUN_8c219f40_1a8,r1
    mov.l	@(8,r1),r0
    and	#128,r0
    tst	r0,r0
    bt	.LFUN_8c219f40_154
    mul.l	r4,r6
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r8),r1
    add	#-24,r1
    mov	r8,r0
    mov.l	r1,@(r0,r2)
.LFUN_8c219f40_154:
    mov.l	.LFUN_8c219f40_1a8,r1
    mov.w	.LFUN_8c219f40_1a0,r9
    add	r1,r9
    mov.l	@(52,r9),r1
    tst	r1,r1
    bf	.LFUN_8c219f40_1e0
    mul.l	r4,r6
    sts	macl,r3
    mov	r9,r7
    add	#0,r7
    sts	macl,r0
    mov.l	@(r0,r11),r2
    mov.l	@(20,r10),r1
    add	r1,r2
    mov	#-32,r1
    and	r1,r2
    mov	r7,r0
    mov.l	r2,@(r0,r3)
    sts	macl,r5
    mov	r9,r3
    add	#4,r3
    sts	macl,r0
    mov.l	@(r0,r8),r1
    sub	r12,r1
    mov	#-128,r2
    and	r2,r1
    mov	r3,r0
    mov.l	r1,@(r0,r5)
    sts	macl,r3
    mov	r9,r2
    add	#8,r2
    sts	macl,r0
    mov.l	@(r0,r7),r1
    add	r12,r1
    mov	r2,r0
    mov.l	r1,@(r0,r3)
    bra	.LFUN_8c219f40_20c
    nop
.LFUN_8c219f40_1a0:
    .short	0x047c
.LFUN_8c219f40_1a2:
    .short	0x04bc
.LFUN_8c219f40_1a4:
    .short	0x043c
    nop
.LFUN_8c219f40_1a8:
    .long	_kmiDeviceExtension
.LFUN_8c219f40_1ac:
    .long	0x00180000
.LFUN_8c219f40_1b0:
    .long	0x00600000
.LFUN_8c219f40_1b4:
    .long	0x01800000
.LFUN_8c219f40_1b8:
    .long	0x06000000
.LFUN_8c219f40_1bc:
    .long	_kmiDeviceExtension+0x43c
.LFUN_8c219f40_1c0:
    .long	FUN_8c2196c0
.LFUN_8c219f40_1c4:
    .long	_kmiDeviceExtension+0x47c
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c219f40_1e0:
    mul.l	r4,r6
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r8),r1
    sub	r12,r1
    mov	#-128,r2
    and	r2,r1
    mov	r13,r0
    mov.l	r1,@(r0,r3)
    sts	macl,r0
    mov.l	@(r0,r11),r2
    mov.l	@(20,r10),r1
    add	r1,r2
    mov	#-32,r1
    and	r1,r2
    mov.l	@(4,r14),r0
    mov.l	r2,@(r0,r3)
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r13),r1
    mov.l	@(8,r14),r0
    mov.l	r1,@(r0,r2)
.LFUN_8c219f40_20c:
    mul.l	r4,r6
    sts	macl,r2
    sts	macl,r0
    mov.l	@(r0,r11),r1
    mov.l	@(12,r14),r0
    mov.l	r1,@(r0,r2)
    sts	macl,r3
    sts	macl,r0
    mov.l	@(r0,r11),r2
    mov.l	@(20,r10),r1
    add	r1,r2
    mov.w	.LFUN_8c219f40_27a,r1
    add	r1,r2
    mov.l	@(16,r14),r0
    mov.l	r2,@(r0,r3)
    add	#1,r6
    mov	#1,r1
    cmp/gt	r1,r6
    bt	.LFUN_8c219f40_236
    bra	.LFUN_8c219f40_b8
    nop
.LFUN_8c219f40_236:
    add	#-8,r15
    mov.l	.LFUN_8c219f40_27c,r8
    mov.l	@(36,r8),r4
    mov.l	@(40,r8),r5
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	@r14,r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c219f40_280,r9
    mov	#0,r6
    mov	#1,r7
    jsr	@r9
    nop
    mov.l	@(36,r8),r4
    mov.l	@(40,r8),r5
    mov	#1,r7
    mov.l	r7,@r15
    mov.l	@r14,r2
    mov.l	r2,@(4,r15)
    mov	#0,r6
    jsr	@r9
    nop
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
.LFUN_8c219f40_27a:
    .short	0xff00
.LFUN_8c219f40_27c:
    .long	_kmiDeviceExtension+0x43c
.LFUN_8c219f40_280:
    .long	FUN_8c219940
    .balign 32
    .size FUN_8c219f40,.-FUN_8c219f40

#endif
