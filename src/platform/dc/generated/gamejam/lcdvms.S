#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2


#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c1f4680,"ax",@progbits
    .align 5
    .global FUN_8c1f4680
    .type FUN_8c1f4680,@function
FUN_8c1f4680:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4680_194,r0
    mov.l	@(r0,r1),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c1f4680_1c
    mov	#-3,r0
    bra	.LFUN_8c1f4680_186
    nop
.LFUN_8c1f4680_1c:
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4680_196,r0
    mov.l	@(r0,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c1f4680_32
    mov	#-1,r0
    bra	.LFUN_8c1f4680_186
    nop
.LFUN_8c1f4680_32:
    mov.l	.LFUN_8c1f4680_1a8,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c1f4680_60
    mov.l	.LFUN_8c1f4680_1ac,r1
    mov.l	.LFUN_8c1f4680_1b0,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c1f4680_186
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
.LFUN_8c1f4680_60:
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r7
    mov.w	.LFUN_8c1f4680_198,r1
    mov	r7,r3
    add	r1,r3
    mov.l	@(52,r3),r1
    mov.l	@(48,r3),r2
    cmp/eq	r2,r1
    bt	.LFUN_8c1f4680_e4
    mov.l	r2,@(52,r3)
    tst	r2,r2
    bt	.LFUN_8c1f4680_c0
    mov.w	.LFUN_8c1f4680_19a,r1
    add	r1,r7
    mov.l	.LFUN_8c1f4680_1b4,r1
    mov.l	@r1,r2
    mov	#50,r1
    mul.l	r1,r2
    sts	macl,r1
    shll16	r1
    mov.l	r1,@(4,r7)
    mov.l	@(56,r7),r2
    mov	#0,r1
    mov.l	r1,@(20,r2)
    mov.l	@(56,r7),r3
    add	#124,r3
    mov.l	@(4,r7),r1
    mov.l	@(20,r7),r2
    or	r2,r1
    mov.l	r1,@(4,r3)
    mov.l	@(56,r7),r2
    bra	.LFUN_8c1f4680_e0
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
.LFUN_8c1f4680_c0:
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r3
    mov.w	.LFUN_8c1f4680_19a,r1
    add	r1,r3
    mov.l	.LFUN_8c1f4680_1b8,r1
    mov.l	r1,@(4,r3)
    mov.l	@(56,r3),r2
    mov	#0,r1
    mov.l	r1,@(20,r2)
    mov.l	@(56,r3),r7
    add	#124,r7
    mov.l	@(4,r3),r1
    mov.l	@(20,r3),r2
    or	r2,r1
    mov.l	r1,@(4,r7)
    mov.l	@(56,r3),r2
.LFUN_8c1f4680_e0:
    mov	#1,r1
    mov.l	r1,@(20,r2)
.LFUN_8c1f4680_e4:
    mov.l	.LFUN_8c1f4680_1bc,r1
    jsr	@r1
    nop
    mov.l	.LFUN_8c1f4680_1a4,r8
    mov.l	@r8,r2
    mov.w	.LFUN_8c1f4680_19c,r9
    add	r9,r2
    mov.l	@(60,r2),r1
    mov	r1,r0
    shll2	r0
    mov	r2,r3
    add	#44,r3
    mov.l	@(r0,r3),r1
    mov.l	r1,@(52,r2)
    mov.l	.LFUN_8c1f4680_1c0,r1
    mov.l	@(r0,r3),r4
    jsr	@r1
    nop
    mov.l	@r8,r7
    mov.w	.LFUN_8c1f4680_19a,r1
    mov	r7,r2
    add	r1,r2
    mov.l	@(56,r2),r1
    mov.l	r0,@(4,r1)
    mov.l	@(56,r2),r2
    mov	#1,r1
    mov.l	r1,@(24,r2)
    mov.w	.LFUN_8c1f4680_19e,r1
    mov	r7,r3
    add	r1,r3
    mov	#0,r6
    mov.l	r6,@(28,r3)
    mov	r7,r2
    add	r9,r2
    mov.l	@(60,r2),r0
    xor	#1,r0
    mov.l	r0,@(60,r2)
    shll2	r0
    mov	r2,r1
    add	#44,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(16,r3)
    mov.l	@(56,r2),r0
    xor	#1,r0
    mov.l	r0,@(56,r2)
    mov.l	r6,@(32,r3)
    add	#40,r7
    mov	#0,r0
    mov	r8,r9
    mov.w	.LFUN_8c1f4680_1a0,r8
    mov	#0,r4
    mov	#0,r5
    mov	#23,r6
.LFUN_8c1f4680_14e:
    mov.l	@r9,r1
    add	r8,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c1f4680_16c
    mov	r7,r3
    add	#7,r3
    mov	r7,r2
    add	#6,r2
    mov.b	@r2,r1
    mov.b	r1,@r3
    mov.b	r4,@r2
    mov.l	@(24,r7),r1
    mov.l	r1,@(28,r7)
    mov.l	r5,@(24,r7)
.LFUN_8c1f4680_16c:
    add	#1,r0
    add	#44,r7
    cmp/gt	r6,r0
    bf	.LFUN_8c1f4680_14e
    mov.l	.LFUN_8c1f4680_1a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c1f4680_194,r0
    mov	#0,r2
    mov.l	r2,@(r0,r1)
    mov.l	.LFUN_8c1f4680_1a8,r1
    mov.l	@r1,r1
    mov.b	r2,@r1
    mov	#0,r0
.LFUN_8c1f4680_186:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c1f4680_194:
    .short	0x0fc0
.LFUN_8c1f4680_196:
    .short	0x10f4
.LFUN_8c1f4680_198:
    .short	0x0f7c
.LFUN_8c1f4680_19a:
    .short	0x10bc
.LFUN_8c1f4680_19c:
    .short	0x107c
.LFUN_8c1f4680_19e:
    .short	0x0fbc
.LFUN_8c1f4680_1a0:
    .short	0x0f90
    nop
.LFUN_8c1f4680_1a4:
    .long	_mpdrvState
.LFUN_8c1f4680_1a8:
    .long	_DAT_0c1ee120
.LFUN_8c1f4680_1ac:
    .long	_mpdrv_dpf
.LFUN_8c1f4680_1b0:
    .long	_mpapiBusyMessage
.LFUN_8c1f4680_1b4:
    .long	_kdgGunModeTimeout
.LFUN_8c1f4680_1b8:
    .long	0xc3500000
.LFUN_8c1f4680_1bc:
    .long	_mpdrv_set_frame
.LFUN_8c1f4680_1c0:
    .long	_mpdrv_physical_address
    .balign 32
    .size FUN_8c1f4680,.-FUN_8c1f4680
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ebca0,"ax",@progbits
    .align 5
    .global FUN_0c1ebca0
    .type FUN_0c1ebca0,@function
FUN_0c1ebca0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ebca0_58,r1
    mov.l	@r1,r1
    mov.w	.LFUN_0c1ebca0_54,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_0c1ebca0_18
    mov	#-3,r0
    bra	.LFUN_0c1ebca0_4a
    nop
.LFUN_0c1ebca0_18:
    mov.l	.LFUN_0c1ebca0_58,r1
    mov.l	@r1,r1
    mov.w	.LFUN_0c1ebca0_56,r0
    mov.l	@(r0,r1),r1
    mov.l	@(24,r1),r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_0c1ebca0_2e
    mov	#-1,r0
    bra	.LFUN_0c1ebca0_4a
    nop
.LFUN_0c1ebca0_2e:
    mov.l	.LFUN_0c1ebca0_5c,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ebca0_40
    mov	#0,r0
    bra	.LFUN_0c1ebca0_4a
    nop
.LFUN_0c1ebca0_40:
    mov.l	.LFUN_0c1ebca0_60,r1
    mov.l	.LFUN_0c1ebca0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ebca0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_0c1ebca0_54:
    .short	0x0fc0
.LFUN_0c1ebca0_56:
    .short	0x10f4
.LFUN_0c1ebca0_58:
    .long	_mpdrvState
.LFUN_0c1ebca0_5c:
    .long	_DAT_0c1ee120
.LFUN_0c1ebca0_60:
    .long	_mpdrv_dpf
.LFUN_0c1ebca0_64:
    .long	_mpapiBusyMessage
    .balign 32
    .size FUN_0c1ebca0,.-FUN_0c1ebca0
#endif





































#endif
