#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define VMS_DEVICE_TABLE _DAT_8c1f6ce0
#define VMS_DEVICE_REQUEST FUN_8c1f4ac0
#elif defined(SHENMUE_TARGET_S2_DC_EU)
#define VMS_DEVICE_TABLE _DAT_8c1f7ee0
#define VMS_DEVICE_REQUEST FUN_8c1f5cc0
#else
#define VMS_DEVICE_TABLE _DAT_8c1f6960
#define VMS_DEVICE_REQUEST FUN_8c1f4740
#endif
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c207e00,"ax",@progbits
    .align 5
    .global FUN_8c207e00
    .type FUN_8c207e00,@function
FUN_8c207e00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c207e00_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c207e00_40
    mov.l	.LFUN_8c207e00_8c,r1
    mov.l	.LFUN_8c207e00_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c207e00_76
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207e00_40:
    mov.l	.LFUN_8c207e00_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c207e00_5a
    mov.l	.LFUN_8c207e00_98,r1
    mov	r9,r4
    mov.l	@(16,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c207e00_5a:
    mov.l	.LFUN_8c207e00_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c207e00_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207e00_84,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207e00_74
    mov.l	.LFUN_8c207e00_a0,r1
    jsr	@r1
    nop
.LFUN_8c207e00_74:
    mov	r8,r0
.LFUN_8c207e00_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207e00_84:
    .short	0x10e8
    nop
.LFUN_8c207e00_88:
    .long	VMS_DEVICE_TABLE
.LFUN_8c207e00_8c:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c207e00_90:
    .long	_vmsioBusyMessage
.LFUN_8c207e00_94:
    .long	FUN_8c208280
.LFUN_8c207e00_98:
    .long	_kdSetCallback
.LFUN_8c207e00_9c:
    .long	_mpdrvState
.LFUN_8c207e00_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207e00,.-FUN_8c207e00

    .section .text.FUN_8c207f00,"ax",@progbits
    .align 5
    .global FUN_8c207f00
    .type FUN_8c207f00,@function
FUN_8c207f00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c207f00_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c207f00_40
    mov.l	.LFUN_8c207f00_8c,r1
    mov.l	.LFUN_8c207f00_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c207f00_76
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207f00_40:
    mov.l	.LFUN_8c207f00_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c207f00_5a
    mov.l	.LFUN_8c207f00_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c207f00_5a:
    mov.l	.LFUN_8c207f00_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c207f00_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207f00_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207f00_74
    mov.l	.LFUN_8c207f00_a0,r1
    jsr	@r1
    nop
.LFUN_8c207f00_74:
    mov	r8,r0
.LFUN_8c207f00_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207f00_86:
    .short	0x10e8
.LFUN_8c207f00_88:
    .long	VMS_DEVICE_TABLE
.LFUN_8c207f00_8c:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c207f00_90:
    .long	_vmsioBusyMessage
.LFUN_8c207f00_94:
    .long	FUN_8c208340
.LFUN_8c207f00_98:
    .long	_kdSetCallback
.LFUN_8c207f00_9c:
    .long	_mpdrvState
.LFUN_8c207f00_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207f00,.-FUN_8c207f00

    .section .text.FUN_8c208020,"ax",@progbits
    .align 5
    .global FUN_8c208020
    .type FUN_8c208020,@function
FUN_8c208020:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    extu.b	r6,r6
    mov.l	.LFUN_8c208020_90,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c208020_40
    mov.l	.LFUN_8c208020_94,r1
    mov.l	.LFUN_8c208020_98,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c208020_80
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208020_40:
    add	#-4,r15
    exts.b	r6,r6
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c208020_9c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c208020_64
    mov.l	.LFUN_8c208020_a0,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c208020_64:
    mov.l	.LFUN_8c208020_90,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c208020_a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c208020_8e,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c208020_7e
    mov.l	.LFUN_8c208020_a8,r1
    jsr	@r1
    nop
.LFUN_8c208020_7e:
    mov	r8,r0
.LFUN_8c208020_80:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c208020_8e:
    .short	0x10e8
.LFUN_8c208020_90:
    .long	VMS_DEVICE_TABLE
.LFUN_8c208020_94:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208020_98:
    .long	_vmsioBusyMessage
.LFUN_8c208020_9c:
    .long	FUN_8c208400
.LFUN_8c208020_a0:
    .long	_kdSetCallback
.LFUN_8c208020_a4:
    .long	_mpdrvState
.LFUN_8c208020_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c208020,.-FUN_8c208020

    .section .text.FUN_8c208140,"ax",@progbits
    .align 5
    .global FUN_8c208140
    .type FUN_8c208140,@function
FUN_8c208140:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    extu.b	r5,r5
    mov.l	.LFUN_8c208140_94,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c208140_40
    mov.l	.LFUN_8c208140_98,r1
    mov.l	.LFUN_8c208140_9c,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c208140_84
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208140_40:
    add	#-8,r15
    exts.b	r5,r5
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	@(20,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c208140_a0,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#8,r15
    cmp/pl	r8
    bf	.LFUN_8c208140_68
    mov.l	.LFUN_8c208140_a4,r1
    mov	r9,r4
    mov.l	@(24,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c208140_68:
    mov.l	.LFUN_8c208140_94,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c208140_a8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c208140_92,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c208140_82
    mov.l	.LFUN_8c208140_ac,r1
    jsr	@r1
    nop
.LFUN_8c208140_82:
    mov	r8,r0
.LFUN_8c208140_84:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c208140_92:
    .short	0x10e8
.LFUN_8c208140_94:
    .long	VMS_DEVICE_TABLE
.LFUN_8c208140_98:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208140_9c:
    .long	_vmsioBusyMessage
.LFUN_8c208140_a0:
    .long	FUN_8c2084c0
.LFUN_8c208140_a4:
    .long	_kdSetCallback
.LFUN_8c208140_a8:
    .long	_mpdrvState
.LFUN_8c208140_ac:
    .long	FUN_8c1f25a0
    .balign 32, 0
    .size FUN_8c208140,.-FUN_8c208140

    .section .text.FUN_8c208200,"ax",@progbits
    .align 5
    .global FUN_8c208200
    .type FUN_8c208200,@function
FUN_8c208200:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c208200_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c208200_40
    mov.l	.LFUN_8c208200_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c208200_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208200_40:
    mov.l	.LFUN_8c208200_60,r1
    mov.l	.LFUN_8c208200_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c208200_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c208200_58:
    .long	VMS_DEVICE_TABLE
.LFUN_8c208200_5c:
    .long	FUN_8c208280
.LFUN_8c208200_60:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208200_64:
    .long	_vmsportBusyMessage
    .balign 32
    .size FUN_8c208200,.-FUN_8c208200

    .section .text.FUN_8c208380,"ax",@progbits
    .align 5
    .global FUN_8c208380
    .type FUN_8c208380,@function
FUN_8c208380:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    exts.b	r6,r6
    mov.l	.LFUN_8c208380_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c208380_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c208380_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c208380_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208380_40:
    mov.l	.LFUN_8c208380_60,r1
    mov.l	.LFUN_8c208380_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c208380_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c208380_58:
    .long	VMS_DEVICE_TABLE
.LFUN_8c208380_5c:
    .long	FUN_8c208400
.LFUN_8c208380_60:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208380_64:
    .long	_vmsportBusyMessage
    .balign 32
    .size FUN_8c208380,.-FUN_8c208380
#endif

#endif
