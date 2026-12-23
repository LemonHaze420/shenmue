#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_LIST_DATA _DAT_8c2c1804
#define KM_GET_CONFIG_FLAGS FUN_8c20d580
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_LIST_DATA _DAT_0c2aa4d4
#define KM_GET_CONFIG_FLAGS FUN_0c203420
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_LIST_DATA _DAT_8c2c03c4
#define KM_GET_CONFIG_FLAGS FUN_8c20d200
#else
#define KM_LIST_DATA _DAT_8c2c59e4
#define KM_GET_CONFIG_FLAGS FUN_8c20e780
#endif

    .section .text.kmiGetDstVertexBuffer,"ax",@progbits
    .align 5
    .global kmiGetDstVertexBuffer
    .type kmiGetDstVertexBuffer,@function
kmiGetDstVertexBuffer:
    mov.l   r14,@-r15
    mov     r15,r14
    mov.l   .Lcurrent,r2
    mov.l   .Lindex,r1
    mov.l   @r1,r1
    shll2   r1
    mov.l   @r2,r2
    mov     r1,r0
    add     r2,r0
    mov     r14,r15
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.Lcurrent:          .long _kmiCurrentVertexBuff
.Lindex:            .long _kmiCurrentVertexBuff+8
    .balign 32
    .size kmiGetDstVertexBuffer,.-kmiGetDstVertexBuffer

    .section .text.kmActivateFrameBuffer,"ax",@progbits
    .align 5
    .global kmActivateFrameBuffer
    .type kmActivateFrameBuffer,@function
kmActivateFrameBuffer:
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
    mov	r4,r8
    mov	r5,r10
    mov	r6,r13
    mov.l	r7,@r14
    mov	#0,r0
    mov.l	r0,@(4,r14)
    tst	r8,r8
    bt	.LkmActivateFrameBuffer_28
    tst	r10,r10
    bf	.LkmActivateFrameBuffer_30
.LkmActivateFrameBuffer_28:
    mov	#14,r1
    mov	r1,r0
    bra	.LkmActivateFrameBuffer_144
    nop
.LkmActivateFrameBuffer_30:
    mov.l	.LkmActivateFrameBuffer_164,r1
    mov.l	r8,@(60,r1)
    mov	r1,r2
    add	#64,r2
    mov.l	r10,@(0,r2)
    mov.l	@r14,r3
    mov.l	r3,@(4,r2)
    mov.l	r13,@(24,r1)
    mov.l	.LkmActivateFrameBuffer_168,r1
    mov.l	r13,@(56,r1)
    mov.l	.LkmActivateFrameBuffer_16c,r1
    jsr	@r1
    nop
    mov.l	.LkmActivateFrameBuffer_170,r1
    cmp/eq	r1,r0
    bf	.LkmActivateFrameBuffer_120
    mov.l	@(24,r8),r2
    mov.l	@(24,r10),r1
    cmp/eq	r1,r2
    bt	.LkmActivateFrameBuffer_5e
    mov	#15,r0
    bra	.LkmActivateFrameBuffer_144
    nop
.LkmActivateFrameBuffer_5e:
    mov.l	@(20,r8),r2
    mov.l	@(20,r10),r1
    cmp/eq	r1,r2
    bt	.LkmActivateFrameBuffer_6e
    mov	#16,r1
    mov	r1,r0
    bra	.LkmActivateFrameBuffer_144
    nop
.LkmActivateFrameBuffer_6e:
    mov.l	.LkmActivateFrameBuffer_174,r9
    mov.l	@(28,r8),r1
    mov.l	r1,@(60,r9)
    mov.l	.LkmActivateFrameBuffer_178,r8
    mov	#0,r12
    mov.l	r12,@(4,r8)
    mov.l	@(28,r10),r1
    mov.l	r1,@(0,r8)
    mov.l	r12,@(8,r8)
    mov.l	.LkmActivateFrameBuffer_168,r2
    mov.l	r2,@(8,r14)
    mov.l	.LkmActivateFrameBuffer_17c,r10
    mov.l	@(24,r10),r5
    mov.l	.LkmActivateFrameBuffer_180,r11
    mov	#80,r4
    jsr	@r11
    nop
    mov.l	@(24,r10),r5
    mov	#84,r4
    jsr	@r11
    nop
    mov.l	@(60,r9),r5
    mov	#96,r4
    jsr	@r11
    nop
    mov.l	@(0,r8),r5
    mov	#100,r4
    jsr	@r11
    nop
    mov.l	@(60,r9),r1
    mov.l	r1,@(24,r10)
    mov.l	@(0,r8),r1
    mov.l	r1,@(28,r10)
    mov	r13,r0
    cmp/eq	#1,r0
    bf	.LkmActivateFrameBuffer_e0
    mov.w	.LkmActivateFrameBuffer_15c,r1
    mov.l	@(8,r14),r2
    add	r2,r1
    mov.l	r12,@(32,r1)
    mov.l	r12,@(36,r1)
    mov.l	@(24,r10),r5
    mov	#80,r4
    jsr	@r11
    nop
    mov.l	@(28,r10),r5
    mov	#84,r4
    jsr	@r11
    nop
    bra	.LkmActivateFrameBuffer_f4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmActivateFrameBuffer_e0:
    mov.l	.LkmActivateFrameBuffer_17c,r8
    mov.l	@(24,r8),r5
    mov.l	.LkmActivateFrameBuffer_180,r9
    mov	#80,r4
    jsr	@r9
    nop
    mov.l	@(24,r8),r5
    mov	#84,r4
    jsr	@r9
    nop
.LkmActivateFrameBuffer_f4:
    mov.l	.LkmActivateFrameBuffer_184,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	.LkmActivateFrameBuffer_188,r1
    mov.l	@r14,r3
    mov.l	r3,@(48,r1)
    bra	.LkmActivateFrameBuffer_142
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmActivateFrameBuffer_120:
    mov.l	.LkmActivateFrameBuffer_18c,r1
    mov.w	.LkmActivateFrameBuffer_15e,r4
    jsr	@r1
    nop
    mov.w	.LkmActivateFrameBuffer_160,r1
    cmp/eq	r1,r0
    bf	.LkmActivateFrameBuffer_142
    mov.l	.LkmActivateFrameBuffer_190,r1
    mov.l	.LkmActivateFrameBuffer_170,r4
    jsr	@r1
    nop
    mov.l	.LkmActivateFrameBuffer_194,r1
    mov.l	.LkmActivateFrameBuffer_198,r2
    mov.l	@(20,r1),r4
    jsr	@r2
    nop
    mov.l	r0,@(4,r14)
.LkmActivateFrameBuffer_142:
    mov.l	@(4,r14),r0
.LkmActivateFrameBuffer_144:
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
.LkmActivateFrameBuffer_15c:
    .short	0x01fc
.LkmActivateFrameBuffer_15e:
    .short	0x0800
.LkmActivateFrameBuffer_160:
    .short	0x0b00
    nop
.LkmActivateFrameBuffer_164:
    .long	_kmiDeviceExtension-0x80
.LkmActivateFrameBuffer_168:
    .long	_kmiDeviceExtension
.LkmActivateFrameBuffer_16c:
    .long	KM_GET_CONFIG_FLAGS
.LkmActivateFrameBuffer_170:
    .long	0x80000000
.LkmActivateFrameBuffer_174:
    .long	_kmiDeviceExtension+0x2fc
.LkmActivateFrameBuffer_178:
    .long	_kmiDeviceExtension+0x33c
.LkmActivateFrameBuffer_17c:
    .long	_kmiDeviceExtension+0x2bc
.LkmActivateFrameBuffer_180:
    .long	_kmiWriteRegister
.LkmActivateFrameBuffer_184:
    .long	_kmiDeviceExtension+0x27c
.LkmActivateFrameBuffer_188:
    .long	_kmiDeviceExtension+0x1bc
.LkmActivateFrameBuffer_18c:
    .long	FUN_8c20d540
.LkmActivateFrameBuffer_190:
    .long	FUN_8c20d560
.LkmActivateFrameBuffer_194:
    .long	_kmiDeviceExtension-0x40
.LkmActivateFrameBuffer_198:
    .long	kmiAllocSysConfig
    .balign 32
    .size kmActivateFrameBuffer,.-kmActivateFrameBuffer

    .section .text.kmCreateVertexBuffer,"ax",@progbits
    .align 5
    .global kmCreateVertexBuffer
    .type kmCreateVertexBuffer,@function
kmCreateVertexBuffer:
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
    mov.l	r4,@(32,r14)
    mov	r5,r9
    mov	r6,r10
    mov	r7,r11
    mov	#76,r0
    mov.l	@(r0,r14),r12
    mov	#0,r13
    mov	#2,r2
    mov.l	r2,@(36,r14)
    mov	r14,r2
    add	#16,r2
    mov.l	r13,@(16,r14)
    mov	#8,r1
    mov.l	r1,@(4,r2)
    mov	#16,r1
    mov.l	r1,@(8,r2)
    mov	#32,r1
    mov.l	r1,@(12,r2)
    mov.l	.LkmCreateVertexBuffer_26c,r2
    mov	#1,r1
    mov.l	r1,@(20,r2)
    mov.l	.LkmCreateVertexBuffer_270,r1
    mov.l	@(8,r1),r0
    and	#64,r0
    tst	r0,r0
    bt	.LkmCreateVertexBuffer_4a
    add	#32,r9
.LkmCreateVertexBuffer_4a:
    mov.l	.LkmCreateVertexBuffer_274,r1
    mov.l	@(32,r14),r3
    mov.l	r3,@r1
    mov.l	r9,@(4,r1)
    mov.l	r10,@(8,r1)
    mov.l	r11,@(12,r1)
    mov.l	r12,@(16,r1)
    mov.l	.LkmCreateVertexBuffer_278,r1
    jsr	@r1
    nop
    mov.l	.LkmCreateVertexBuffer_27c,r1
    cmp/eq	r1,r0
    bt	.LkmCreateVertexBuffer_68
    bra	.LkmCreateVertexBuffer_300
    nop
.LkmCreateVertexBuffer_68:
    add	#-4,r15
    mov	#0,r8
    mov.l	r8,@r15
    mov.l	.LkmCreateVertexBuffer_280,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov	r0,r13
    mov.l	.LkmCreateVertexBuffer_284,r1
    mov.l	@(48,r1),r1
    mov.l	@(32,r14),r2
    mov.l	r1,@(16,r2)
    mov.l	.LkmCreateVertexBuffer_288,r1
    mov.l	r8,@r1
    mov	#0,r3
    add	#4,r15
    mov	#3,r1
    mov.l	.LkmCreateVertexBuffer_28c,r7
    mov	#0,r2
.LkmCreateVertexBuffer_94:
    mov	r3,r0
    shll2	r0
    mov.l	r2,@(r0,r7)
    add	#1,r3
    cmp/hi	r1,r3
    bf	.LkmCreateVertexBuffer_94
    add	#-8,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.LkmCreateVertexBuffer_290,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov.l	r0,@(40,r14)
    mov.l	.LkmCreateVertexBuffer_294,r1
    mov	r0,r4
    jsr	@r1
    nop
    mov	r9,r8
    add	r10,r8
    add	r11,r8
    add	r12,r8
    mov	r13,r1
    shll2	r1
    add	r1,r1
    mov.w	.LkmCreateVertexBuffer_266,r2
    add	r2,r1
    mov	r8,r5
    add	r1,r5
    mov.l	r9,@r14
    mov.l	r10,@(4,r14)
    mov.l	r11,@(8,r14)
    mov.l	r12,@(12,r14)
    add	#8,r15
    tst	r9,r9
    bt	.LkmCreateVertexBuffer_ea
    mov	r9,r1
    add	#-16,r1
    mov.l	r1,@r14
.LkmCreateVertexBuffer_ea:
    mov	#1,r3
    mov	#3,r2
.LkmCreateVertexBuffer_ee:
    mov	r3,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    tst	r1,r1
    bt	.LkmCreateVertexBuffer_fc
    add	#-16,r1
    mov.l	r1,@(r0,r14)
.LkmCreateVertexBuffer_fc:
    add	#1,r3
    cmp/hi	r2,r3
    bf	.LkmCreateVertexBuffer_ee
    mov.l	.LkmCreateVertexBuffer_274,r1
    mov.l	@r14,r6
    mov.l	r6,@(4,r1)
    mov.l	@(4,r14),r7
    mov.l	r7,@(8,r1)
    mov.l	@(8,r14),r3
    mov.l	r3,@(12,r1)
    mov.l	@(12,r14),r2
    mov.l	r2,@(16,r1)
    mov	r6,r9
    mov	r7,r10
    mov	r3,r11
    mov	r2,r12
    mov.l	.LkmCreateVertexBuffer_298,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    bf	.LkmCreateVertexBuffer_126
    mov.l	r0,@(36,r14)
.LkmCreateVertexBuffer_126:
    add	#-12,r15
    mov	#0,r1
    mov.l	r1,@r15
    mov.l	r5,@(4,r15)
    mov.l	@(36,r14),r3
    mov.l	r3,@(8,r15)
    mov.l	.LkmCreateVertexBuffer_29c,r1
    mov	r9,r4
    mov	r10,r5
    mov	r11,r6
    mov	r12,r7
    jsr	@r1
    nop
    mov	r0,r13
    add	#12,r15
    tst	r13,r13
    bf	.LkmCreateVertexBuffer_18c
    mov.l	.LkmCreateVertexBuffer_274,r1
    mov.l	@(24,r1),r5
    mov.l	@(36,r1),r6
    mov.l	.LkmCreateVertexBuffer_2a0,r1
    mov.w	.LkmCreateVertexBuffer_268,r4
    jsr	@r1
    nop
    mov.l	.LkmCreateVertexBuffer_2a4,r1
    cmp/hi	r1,r8
    bt	.LkmCreateVertexBuffer_15e
    mov.l	.LkmCreateVertexBuffer_2a8,r8
.LkmCreateVertexBuffer_15e:
    mov.l	.LkmCreateVertexBuffer_26c,r7
    mov	r8,r2
    shll2	r2
    mov.l	@(36,r7),r1
    add	r1,r2
    mov.l	r2,@(24,r7)
    mov.l	.LkmCreateVertexBuffer_2ac,r3
    mov.l	@(32,r7),r1
    sub	r1,r3
    cmp/hi	r3,r2
    bf	.LkmCreateVertexBuffer_176
    mov.l	r3,@(24,r7)
.LkmCreateVertexBuffer_176:
    mov.l	.LkmCreateVertexBuffer_26c,r1
    mov.l	.LkmCreateVertexBuffer_2b0,r5
    mov	r5,r6
    add	#4,r6
    mov.l	.LkmCreateVertexBuffer_2b4,r2
    mov.l	@(24,r1),r4
    jsr	@r2
    nop
    mov	r0,r13
    tst	r13,r13
    bt	.LkmCreateVertexBuffer_190
.LkmCreateVertexBuffer_18c:
    bra	.LkmCreateVertexBuffer_324
    nop
.LkmCreateVertexBuffer_190:
    mov.l	.LkmCreateVertexBuffer_284,r2
    mov.l	.LkmCreateVertexBuffer_26c,r1
    mov.l	@(24,r1),r1
    mov.l	r1,@(32,r2)
    add	#-8,r15
    mov.l	.LkmCreateVertexBuffer_2b8,r1
    mov.l	@(48,r1),r4
    mov	#-7,r2
    mov.l	@(52,r1),r5
    shld	r2,r5
    mov.l	@(56,r1),r6
    shld	r2,r6
    mov.l	@(60,r1),r7
    shld	r2,r7
    mov.l	.LkmCreateVertexBuffer_274,r1
    mov.l	@(24,r1),r1
    not	r1,r1
    mov.l	@(40,r14),r3
    and	r3,r1
    mov.l	r1,@r15
    mov	#0,r1
    mov.l	r1,@(4,r15)
    mov.l	.LkmCreateVertexBuffer_2bc,r1
    shld	r2,r4
    jsr	@r1
    nop
    mov.l	.LkmCreateVertexBuffer_2c0,r3
    mov.l	.LkmCreateVertexBuffer_2c4,r2
    mov.l	@r2,r1
    mov.l	r1,@r3
    mov.l	@(4,r2),r1
    mov.l	r1,@(4,r3)
    mov.l	@(8,r2),r1
    mov.l	r1,@(8,r3)
    mov.l	@(12,r2),r1
    mov.l	r1,@(12,r3)
    mov	#0,r3
    add	#8,r15
    mov	#3,r2
    mov.l	.LkmCreateVertexBuffer_2c8,r6
    mov.l	.LkmCreateVertexBuffer_2c0,r7
.LkmCreateVertexBuffer_1e2:
    mov	r3,r0
    shll2	r0
    mov.l	@(r0,r7),r1
    mov.l	r1,@(r0,r6)
    add	#1,r3
    cmp/hi	r2,r3
    bf	.LkmCreateVertexBuffer_1e2
    mov.l	.LkmCreateVertexBuffer_2cc,r2
    mov	#0,r1
    mov.l	r1,@r2
    mov.l	r1,@(4,r2)
    mov.l	r1,@(8,r2)
    mov.l	r1,@(12,r2)
    mov.l	.LkmCreateVertexBuffer_2d0,r2
    mov.l	.LkmCreateVertexBuffer_2c4,r1
    mov.l	r1,@r2
    mov.l	.LkmCreateVertexBuffer_2d4,r2
    mov.l	.LkmCreateVertexBuffer_2c0,r1
    mov.l	r1,@r2
    mov	#0,r3
    mov.l	@(36,r14),r1
    cmp/hs	r1,r3
    bt	.LkmCreateVertexBuffer_22a
    mov.l	.LkmCreateVertexBuffer_2d8,r6
    mov	#20,r7
    mov.l	.LkmCreateVertexBuffer_2c4,r2
.LkmCreateVertexBuffer_216:
    mov	r3,r0
    shll2	r0
    mul.l	r7,r3
    sts	macl,r1
    add	r2,r1
    mov.l	r1,@(r0,r6)
    add	#1,r3
    mov.l	@(36,r14),r1
    cmp/hs	r1,r3
    bf	.LkmCreateVertexBuffer_216
.LkmCreateVertexBuffer_22a:
    mov.l	.LkmCreateVertexBuffer_2dc,r1
    mov.l	@(36,r14),r4
    jsr	@r1
    nop
    mov	#0,r3
    mov	#3,r6
    mov.l	.LkmCreateVertexBuffer_2d4,r4
    mov.l	.LkmCreateVertexBuffer_28c,r5
.LkmCreateVertexBuffer_23a:
    mov.l	@r4,r7
    mov	r3,r0
    shll2	r0
    mov.l	@(r0,r5),r1
    shll2	r1
    mov.l	@(r0,r7),r2
    add	r2,r1
    mov.l	r1,@(r0,r7)
    add	#1,r3
    cmp/hi	r6,r3
    bf	.LkmCreateVertexBuffer_23a
    mov.l	.LkmCreateVertexBuffer_2c0,r1
    mov.l	@(32,r14),r2
    mov.l	r1,@r2
    mov.l	.LkmCreateVertexBuffer_2e0,r1
    mov.l	r1,@(4,r2)
    mov.l	.LkmCreateVertexBuffer_2cc,r1
    mov.l	r1,@(8,r2)
    mov.l	.LkmCreateVertexBuffer_2d8,r1
    mov.l	r1,@(12,r2)
    bra	.LkmCreateVertexBuffer_322
    nop
.LkmCreateVertexBuffer_266:
    .short	0x00a0
.LkmCreateVertexBuffer_268:
    .short	0x00ff
    nop
.LkmCreateVertexBuffer_26c:
    .long	_kmiDeviceExtension-0x40
.LkmCreateVertexBuffer_270:
    .long	_kmiDeviceExtension
.LkmCreateVertexBuffer_274:
    .long	_kmiDeviceExtension-0x80
.LkmCreateVertexBuffer_278:
    .long	KM_GET_CONFIG_FLAGS
.LkmCreateVertexBuffer_27c:
    .long	0x80000000
.LkmCreateVertexBuffer_280:
    .long	FUN_8c20cc20
.LkmCreateVertexBuffer_284:
    .long	_kmiDeviceExtension+0x43c
.LkmCreateVertexBuffer_288:
    .long	_kmiHardwareResource-0x278
.LkmCreateVertexBuffer_28c:
    .long	KM_LIST_DATA+0x60
.LkmCreateVertexBuffer_290:
    .long	FUN_8c20cd20
.LkmCreateVertexBuffer_294:
    .long	FUN_8c20d060
.LkmCreateVertexBuffer_298:
    .long	_kmiDeviceExtension+0x33c
.LkmCreateVertexBuffer_29c:
    .long	FUN_8c20d120
.LkmCreateVertexBuffer_2a0:
    .long	FUN_8c20a340
.LkmCreateVertexBuffer_2a4:
    .long	0x0000ffff
.LkmCreateVertexBuffer_2a8:
    .long	0x00010000
.LkmCreateVertexBuffer_2ac:
    .long	0x00200000
.LkmCreateVertexBuffer_2b0:
    .long	KM_LIST_DATA+0x58
.LkmCreateVertexBuffer_2b4:
    .long	FUN_8c2119a0
.LkmCreateVertexBuffer_2b8:
    .long	_kmiDeviceExtension+0x40
.LkmCreateVertexBuffer_2bc:
    .long	FUN_8c219f40
.LkmCreateVertexBuffer_2c0:
    .long	KM_LIST_DATA+0x30
.LkmCreateVertexBuffer_2c4:
    .long	KM_LIST_DATA+0x8
.LkmCreateVertexBuffer_2c8:
    .long	KM_LIST_DATA+0x44
.LkmCreateVertexBuffer_2cc:
    .long	_kmiDeviceExtension-0x14
.LkmCreateVertexBuffer_2d0:
    .long	_kmiDeviceExtension-0x18
.LkmCreateVertexBuffer_2d4:
    .long	_kmiCurrentVertexBuff
.LkmCreateVertexBuffer_2d8:
    .long	KM_LIST_DATA
.LkmCreateVertexBuffer_2dc:
    .long	FUN_8c20ce80
.LkmCreateVertexBuffer_2e0:
    .long	_kmiGlobalWork
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmCreateVertexBuffer_300:
    mov.l	.LkmCreateVertexBuffer_340,r1
    mov.w	.LkmCreateVertexBuffer_33c,r4
    jsr	@r1
    nop
    mov.w	.LkmCreateVertexBuffer_33e,r1
    cmp/eq	r1,r0
    bf	.LkmCreateVertexBuffer_322
    mov.l	.LkmCreateVertexBuffer_344,r1
    mov.l	.LkmCreateVertexBuffer_348,r4
    jsr	@r1
    nop
    mov.l	.LkmCreateVertexBuffer_34c,r1
    mov.l	.LkmCreateVertexBuffer_350,r2
    mov.l	@(20,r1),r4
    jsr	@r2
    nop
    mov	r0,r13
.LkmCreateVertexBuffer_322:
    mov	r13,r0
.LkmCreateVertexBuffer_324:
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
.LkmCreateVertexBuffer_33c:
    .short	0x0100
.LkmCreateVertexBuffer_33e:
    .short	0x0b00
.LkmCreateVertexBuffer_340:
    .long	FUN_8c20d540
.LkmCreateVertexBuffer_344:
    .long	FUN_8c20d560
.LkmCreateVertexBuffer_348:
    .long	0x80000000
.LkmCreateVertexBuffer_34c:
    .long	_kmiDeviceExtension-0x40
.LkmCreateVertexBuffer_350:
    .long	kmiAllocSysConfig
    .balign 32
    .size kmCreateVertexBuffer,.-kmCreateVertexBuffer

    .section .text.kmCreateTABuffer,"ax",@progbits
    .align 5
    .global kmCreateTABuffer
    .type kmCreateTABuffer,@function
kmCreateTABuffer:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-16,r15
    mov	r15,r14
    mov	r4,r11
    mov.l	.LkmCreateTABuffer_164,r12
    mov	r12,r10
    add	#64,r10
    mov	#2,r8
    mov.l	r8,@(20,r10)
    mov.l	r11,@r12
    mov.l	r5,@(24,r10)
    mov.l	.LkmCreateTABuffer_168,r1
    jsr	@r1
    nop
    mov.l	.LkmCreateTABuffer_16c,r1
    cmp/eq	r1,r0
    bf	.LkmCreateTABuffer_120
    mov.l	.LkmCreateTABuffer_170,r1
    mov	#1,r9
    mov.l	r9,@r1
    mov.l	.LkmCreateTABuffer_174,r2
    mov.l	@(36,r2),r1
    mov.l	r1,@(44,r2)
    mov.l	@(36,r2),r1
    mov	r1,r0
    shll2	r0
    mov	r2,r1
    add	#20,r1
    mov.l	r8,@(r0,r1)
    mov.l	.LkmCreateTABuffer_178,r1
    mov	#0,r8
    mov.l	r8,@(20,r1)
    mov.l	r9,@(60,r2)
    mov.l	@(16,r11),r0
    mov	#1,r4
    and	r0,r4
    mov.l	r4,@r14
    mov	#2,r5
    and	r0,r5
    mov.l	r5,@(4,r14)
    mov	#4,r6
    and	r0,r6
    mov.l	r6,@(8,r14)
    and	#8,r0
    mov.l	r0,@(12,r14)
    add	#-4,r15
    mov.l	r8,@r15
    mov.l	.LkmCreateTABuffer_17c,r1
    mov	r0,r7
    jsr	@r1
    nop
    add	#-4,r15
    mov.l	@(4,r14),r5
    mov.l	@(8,r14),r6
    mov.l	@(12,r14),r7
    mov.l	r8,@r15
    mov.l	r9,@(4,r15)
    mov.l	.LkmCreateTABuffer_180,r1
    mov.l	@r14,r4
    jsr	@r1
    nop
    mov	r0,r11
    mov.l	.LkmCreateTABuffer_184,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.l	@(24,r10),r1
    shlr	r1
    mov.l	r1,@(24,r10)
    mov.l	@(24,r12),r5
    mov.l	@(36,r12),r6
    mov.l	.LkmCreateTABuffer_188,r1
    mov.w	.LkmCreateTABuffer_15a,r4
    jsr	@r1
    nop
    mov.l	.LkmCreateTABuffer_18c,r2
    mov.l	@(32,r10),r1
    sub	r1,r2
    add	#8,r15
    mov.l	@(24,r10),r1
    cmp/hi	r2,r1
    bf	.LkmCreateTABuffer_b2
    mov.l	r2,@(24,r10)
.LkmCreateTABuffer_b2:
    mov.l	.LkmCreateTABuffer_190,r1
    mov.l	.LkmCreateTABuffer_194,r5
    mov	r5,r6
    add	#4,r6
    mov.l	.LkmCreateTABuffer_198,r2
    mov.l	@(24,r1),r4
    jsr	@r2
    nop
    mov	r0,r9
    tst	r9,r9
    bf	.LkmCreateTABuffer_144
    mov.l	.LkmCreateTABuffer_19c,r2
    mov.l	.LkmCreateTABuffer_190,r1
    mov.l	@(24,r1),r1
    mov.l	r1,@(32,r2)
    add	#-8,r15
    mov.l	.LkmCreateTABuffer_1a0,r8
    mov	r8,r1
    add	#64,r1
    mov.l	@(48,r1),r4
    mov	#-7,r2
    mov.l	@(52,r1),r5
    shld	r2,r5
    mov.l	@(56,r1),r6
    shld	r2,r6
    mov.l	@(60,r1),r7
    shld	r2,r7
    mov.l	.LkmCreateTABuffer_164,r1
    mov.l	@(24,r1),r1
    not	r1,r1
    and	r11,r1
    mov.l	r1,@r15
    mov	#0,r1
    mov.l	r1,@(4,r15)
    mov.l	.LkmCreateTABuffer_1a4,r1
    shld	r2,r4
    jsr	@r1
    nop
    mov.w	.LkmCreateTABuffer_15c,r1
    add	r1,r8
    mov	#1,r1
    mov.l	r1,@(20,r8)
    bra	.LkmCreateTABuffer_142
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LkmCreateTABuffer_120:
    mov.l	.LkmCreateTABuffer_1a8,r1
    mov.w	.LkmCreateTABuffer_15e,r4
    jsr	@r1
    nop
    mov.w	.LkmCreateTABuffer_160,r1
    cmp/eq	r1,r0
    bf	.LkmCreateTABuffer_142
    mov.l	.LkmCreateTABuffer_1ac,r1
    mov.l	.LkmCreateTABuffer_16c,r4
    jsr	@r1
    nop
    mov.l	.LkmCreateTABuffer_190,r1
    mov.l	.LkmCreateTABuffer_1b0,r2
    mov.l	@(20,r1),r4
    jsr	@r2
    nop
    mov	r0,r9
.LkmCreateTABuffer_142:
    mov	r9,r0
.LkmCreateTABuffer_144:
    add	#16,r14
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
.LkmCreateTABuffer_15a:
    .short	0x00ff
.LkmCreateTABuffer_15c:
    .short	0x01fc
.LkmCreateTABuffer_15e:
    .short	0x0100
.LkmCreateTABuffer_160:
    .short	0x0b00
    nop
.LkmCreateTABuffer_164:
    .long	_kmiDeviceExtension-0x80
.LkmCreateTABuffer_168:
    .long	KM_GET_CONFIG_FLAGS
.LkmCreateTABuffer_16c:
    .long	0x80000000
.LkmCreateTABuffer_170:
    .long	_kmiHardwareResource-0x278
.LkmCreateTABuffer_174:
    .long	_kmiDeviceExtension+0x33c
.LkmCreateTABuffer_178:
    .long	_kmiDeviceExtension+0x1fc
.LkmCreateTABuffer_17c:
    .long	FUN_8c20cc20
.LkmCreateTABuffer_180:
    .long	FUN_8c20cd20
.LkmCreateTABuffer_184:
    .long	FUN_8c20d060
.LkmCreateTABuffer_188:
    .long	FUN_8c20a340
.LkmCreateTABuffer_18c:
    .long	0x00200000
.LkmCreateTABuffer_190:
    .long	_kmiDeviceExtension-0x40
.LkmCreateTABuffer_194:
    .long	KM_LIST_DATA+0x58
.LkmCreateTABuffer_198:
    .long	FUN_8c2119a0
.LkmCreateTABuffer_19c:
    .long	_kmiDeviceExtension+0x43c
.LkmCreateTABuffer_1a0:
    .long	_kmiDeviceExtension
.LkmCreateTABuffer_1a4:
    .long	FUN_8c219f40
.LkmCreateTABuffer_1a8:
    .long	FUN_8c20d540
.LkmCreateTABuffer_1ac:
    .long	FUN_8c20d560
.LkmCreateTABuffer_1b0:
    .long	kmiAllocSysConfig
    .balign 32
    .size kmCreateTABuffer,.-kmCreateTABuffer

    .section .text.kmiAllocSysConfig,"ax",@progbits
    .align 5
    .global kmiAllocSysConfig
    .type kmiAllocSysConfig,@function
kmiAllocSysConfig:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	#2,r10
    mov	r8,r0
    cmp/eq	#1,r0
    bf	.LkmiAllocSysConfig_3a
    add	#-4,r15
    mov.l	.LkmiAllocSysConfig_190,r1
    mov.l	@r1,r4
    mov.l	@(4,r1),r5
    mov.l	@(8,r1),r6
    mov.l	@(12,r1),r7
    mov.l	@(16,r1),r1
    mov.l	r1,@r15
    mov.l	.LkmiAllocSysConfig_194,r1
    jsr	@r1
    nop
    mov	r0,r13
    add	#4,r15
    tst	r13,r13
    bf	.LkmiAllocSysConfig_56
.LkmiAllocSysConfig_3a:
    mov	r8,r0
    cmp/eq	#2,r0
    bf	.LkmiAllocSysConfig_5a
    mov.l	.LkmiAllocSysConfig_190,r2
    mov	r2,r1
    add	#64,r1
    mov.l	@(24,r1),r5
    mov.l	.LkmiAllocSysConfig_198,r1
    mov.l	@r2,r4
    jsr	@r1
    nop
    mov	r0,r13
    tst	r13,r13
    bt	.LkmiAllocSysConfig_5a
.LkmiAllocSysConfig_56:
    bra	.LkmiAllocSysConfig_16e
    nop
.LkmiAllocSysConfig_5a:
    mov.l	.LkmiAllocSysConfig_190,r1
    mov.l	@(28,r1),r2
    mov.l	@(44,r1),r1
    cmp/eq	r1,r2
    bf	.LkmiAllocSysConfig_66
    mov	#1,r10
.LkmiAllocSysConfig_66:
    mov	#0,r8
    cmp/hs	r10,r8
    bt	.LkmiAllocSysConfig_a6
    mov.l	.LkmiAllocSysConfig_190,r9
    mov.l	.LkmiAllocSysConfig_19c,r12
    mov.l	.LkmiAllocSysConfig_1a0,r11
.LkmiAllocSysConfig_72:
    add	#-4,r15
    mov	r8,r2
    shll2	r2
    shll2	r2
    mov.l	.LkmiAllocSysConfig_1a4,r0
    mov.l	@(r0,r2),r4
    mov	r9,r1
    add	#32,r1
    mov	r1,r0
    mov.l	@(r0,r2),r5
    add	#4,r1
    mov	r1,r0
    mov.l	@(r0,r2),r6
    mov.l	@(24,r9),r7
    mov	r12,r0
    mov.l	@(r0,r2),r1
    mov.l	r1,@r15
    jsr	@r11
    nop
    mov	r0,r13
    add	#4,r15
    tst	r13,r13
    bf	.LkmiAllocSysConfig_16e
    add	#1,r8
    cmp/hs	r10,r8
    bf	.LkmiAllocSysConfig_72
.LkmiAllocSysConfig_a6:
    mov.l	.LkmiAllocSysConfig_190,r1
    mov	r1,r2
    add	#64,r2
    mov.l	@(0,r2),r5
    mov.l	@(24,r1),r6
    mov.l	@(4,r2),r7
    mov.l	.LkmiAllocSysConfig_1a8,r2
    mov.l	@(60,r1),r4
    jsr	@r2
    nop
    mov	r0,r13
    tst	r13,r13
    bf	.LkmiAllocSysConfig_16e
    mov.l	.LkmiAllocSysConfig_1ac,r1
    mov.l	@(12,r1),r0
    cmp/eq	#1,r0
    bt	.LkmiAllocSysConfig_d0
    mov.l	.LkmiAllocSysConfig_1b0,r1
    mov.l	@r1,r0
    cmp/eq	#1,r0
    bf	.LkmiAllocSysConfig_16c
.LkmiAllocSysConfig_d0:
    mov.l	.LkmiAllocSysConfig_1ac,r10
    mov.l	@(36,r10),r1
    mov.l	r1,@(44,r10)
    mov.l	@(36,r10),r1
    mov	r1,r0
    shll2	r0
    mov	r10,r1
    add	#20,r1
    mov	#0,r2
    mov.l	r2,@(r0,r1)
    mov	#1,r5
    mov.l	r5,@(60,r10)
    mov.l	@(36,r10),r0
    mov	#1,r12
    and	r0,r12
    mov.l	.LkmiAllocSysConfig_1b4,r9
    mov	#8,r4
    jsr	@r9
    nop
    mov	#8,r4
    mov	#0,r5
    jsr	@r9
    nop
    mov	#32,r11
    mul.l	r11,r12
    sts	macl,r0
    mov.l	.LkmiAllocSysConfig_1b8,r8
    mov	r8,r1
    add	#0,r1
    mov.l	@(r0,r1),r5
    mov.w	.LkmiAllocSysConfig_184,r4
    jsr	@r9
    nop
    mul.l	r11,r12
    sts	macl,r0
    mov	r8,r1
    add	#4,r1
    mov.l	@(r0,r1),r5
    mov.w	.LkmiAllocSysConfig_186,r4
    jsr	@r9
    nop
    mul.l	r11,r12
    sts	macl,r0
    mov	r8,r1
    add	#12,r1
    mov.l	@(r0,r1),r5
    mov.w	.LkmiAllocSysConfig_188,r4
    jsr	@r9
    nop
    mul.l	r11,r12
    sts	macl,r0
    mov	r8,r1
    add	#16,r1
    mov.l	@(r0,r1),r5
    mov.w	.LkmiAllocSysConfig_18a,r4
    jsr	@r9
    nop
    mul.l	r11,r12
    sts	macl,r0
    add	#8,r8
    mov.l	@(r0,r8),r5
    mov.w	.LkmiAllocSysConfig_18c,r4
    jsr	@r9
    nop
    mov.w	.LkmiAllocSysConfig_18e,r8
    mov.l	.LkmiAllocSysConfig_1bc,r5
    mov	r8,r4
    jsr	@r9
    nop
    mov.l	.LkmiAllocSysConfig_1c0,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	#0,r0
    mov.l	r0,@(52,r10)
    mov.l	.LkmiAllocSysConfig_1c4,r1
    mov.l	@(48,r1),r1
    mov.l	r1,@(48,r10)
.LkmiAllocSysConfig_16c:
    mov	r13,r0
.LkmiAllocSysConfig_16e:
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
.LkmiAllocSysConfig_184:
    .short	0x0124
.LkmiAllocSysConfig_186:
    .short	0x012c
.LkmiAllocSysConfig_188:
    .short	0x0128
.LkmiAllocSysConfig_18a:
    .short	0x0130
.LkmiAllocSysConfig_18c:
    .short	0x0164
.LkmiAllocSysConfig_18e:
    .short	0x0144
.LkmiAllocSysConfig_190:
    .long	_kmiDeviceExtension-0x80
.LkmiAllocSysConfig_194:
    .long	kmCreateVertexBuffer
.LkmiAllocSysConfig_198:
    .long	kmCreateTABuffer
.LkmiAllocSysConfig_19c:
    .long	_kmiDeviceExtension-0x58
.LkmiAllocSysConfig_1a0:
    .long	FUN_8c20a1e0
.LkmiAllocSysConfig_1a4:
    .long	_kmiDeviceExtension-0x64
.LkmiAllocSysConfig_1a8:
    .long	kmActivateFrameBuffer
.LkmiAllocSysConfig_1ac:
    .long	_kmiDeviceExtension+0x33c
.LkmiAllocSysConfig_1b0:
    .long	_kmiHardwareResource-0x278
.LkmiAllocSysConfig_1b4:
    .long	_kmiWriteRegister
.LkmiAllocSysConfig_1b8:
    .long	_kmiDeviceExtension+0x47c
.LkmiAllocSysConfig_1bc:
    .long	0x80000000
.LkmiAllocSysConfig_1c0:
    .long	FUN_8c217900
.LkmiAllocSysConfig_1c4:
    .long	_kmiDeviceExtension+0x43c
    .balign 32
    .size kmiAllocSysConfig,.-kmiAllocSysConfig

#endif
