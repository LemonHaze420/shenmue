#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2











#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5e20,"ax",@progbits
    .align 5
    .global FUN_8c1f5e20
    .type FUN_8c1f5e20,@function
FUN_8c1f5e20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5e20_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5e20_40
    mov.l	.LFUN_8c1f5e20_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5e20_4a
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
.LFUN_8c1f5e20_40:
    mov.l	.LFUN_8c1f5e20_60,r1
    mov.l	.LFUN_8c1f5e20_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5e20_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5e20_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f5e20_5c:
    .long	_mpdrv_set_getcond_ns
.LFUN_8c1f5e20_60:
    .long	_mpdrv_dpf
.LFUN_8c1f5e20_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f5e20,.-FUN_8c1f5e20
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5ee0,"ax",@progbits
    .align 5
    .global FUN_8c1f5ee0
    .type FUN_8c1f5ee0,@function
FUN_8c1f5ee0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5ee0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5ee0_40
    mov.l	.LFUN_8c1f5ee0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5ee0_4a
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
.LFUN_8c1f5ee0_40:
    mov.l	.LFUN_8c1f5ee0_60,r1
    mov.l	.LFUN_8c1f5ee0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5ee0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5ee0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f5ee0_5c:
    .long	_mpdrv_set_dreq_ns
.LFUN_8c1f5ee0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f5ee0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f5ee0,.-FUN_8c1f5ee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f5fa0,"ax",@progbits
    .align 5
    .global FUN_8c1f5fa0
    .type FUN_8c1f5fa0,@function
FUN_8c1f5fa0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f5fa0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f5fa0_40
    mov.l	.LFUN_8c1f5fa0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f5fa0_4a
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
.LFUN_8c1f5fa0_40:
    mov.l	.LFUN_8c1f5fa0_60,r1
    mov.l	.LFUN_8c1f5fa0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f5fa0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f5fa0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f5fa0_5c:
    .long	_mpdrv_set_dkill_ns
.LFUN_8c1f5fa0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f5fa0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f5fa0,.-FUN_8c1f5fa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6060,"ax",@progbits
    .align 5
    .global FUN_8c1f6060
    .type FUN_8c1f6060,@function
FUN_8c1f6060:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6060_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6060_40
    mov.l	.LFUN_8c1f6060_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6060_4a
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
.LFUN_8c1f6060_40:
    mov.l	.LFUN_8c1f6060_60,r1
    mov.l	.LFUN_8c1f6060_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6060_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6060_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6060_5c:
    .long	_mpdrv_set_dreset_ns
.LFUN_8c1f6060_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6060_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6060,.-FUN_8c1f6060
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6120,"ax",@progbits
    .align 5
    .global FUN_8c1f6120
    .type FUN_8c1f6120,@function
FUN_8c1f6120:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6120_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6120_40
    mov.l	.LFUN_8c1f6120_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6120_4a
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
.LFUN_8c1f6120_40:
    mov.l	.LFUN_8c1f6120_60,r1
    mov.l	.LFUN_8c1f6120_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6120_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6120_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6120_5c:
    .long	_mpdrv_set_allstatreq_ns
.LFUN_8c1f6120_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6120_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6120,.-FUN_8c1f6120
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f61e0,"ax",@progbits
    .align 5
    .global FUN_8c1f61e0
    .type FUN_8c1f61e0,@function
FUN_8c1f61e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f61e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f61e0_40
    mov.l	.LFUN_8c1f61e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f61e0_4a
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
.LFUN_8c1f61e0_40:
    mov.l	.LFUN_8c1f61e0_60,r1
    mov.l	.LFUN_8c1f61e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f61e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f61e0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f61e0_5c:
    .long	_mpdrv_set_getminfo_ns
.LFUN_8c1f61e0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f61e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f61e0,.-FUN_8c1f61e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f64e0,"ax",@progbits
    .align 5
    .global FUN_8c1f64e0
    .type FUN_8c1f64e0,@function
FUN_8c1f64e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f64e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f64e0_40
    mov.l	.LFUN_8c1f64e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f64e0_4a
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
.LFUN_8c1f64e0_40:
    mov.l	.LFUN_8c1f64e0_60,r1
    mov.l	.LFUN_8c1f64e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f64e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f64e0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f64e0_5c:
    .long	_mpdrv_set_transagain_ns
.LFUN_8c1f64e0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f64e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f64e0,.-FUN_8c1f64e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f65a0,"ax",@progbits
    .align 5
    .global FUN_8c1f65a0
    .type FUN_8c1f65a0,@function
FUN_8c1f65a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f65a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f65a0_40
    mov.l	.LFUN_8c1f65a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f65a0_4a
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
.LFUN_8c1f65a0_40:
    mov.l	.LFUN_8c1f65a0_60,r1
    mov.l	.LFUN_8c1f65a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f65a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f65a0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f65a0_5c:
    .long	_mpdrv_set_arctrl_ns
.LFUN_8c1f65a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f65a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f65a0,.-FUN_8c1f65a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6660,"ax",@progbits
    .align 5
    .global FUN_8c1f6660
    .type FUN_8c1f6660,@function
FUN_8c1f6660:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6660_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6660_40
    mov.l	.LFUN_8c1f6660_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6660_4a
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
.LFUN_8c1f6660_40:
    mov.l	.LFUN_8c1f6660_60,r1
    mov.l	.LFUN_8c1f6660_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6660_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6660_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6660_5c:
    .long	_mpdrv_set_ft4ctrl_ns
.LFUN_8c1f6660_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6660_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6660,.-FUN_8c1f6660
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6720,"ax",@progbits
    .align 5
    .global FUN_8c1f6720
    .type FUN_8c1f6720,@function
FUN_8c1f6720:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6720_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6720_40
    mov.l	.LFUN_8c1f6720_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6720_4a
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
.LFUN_8c1f6720_40:
    mov.l	.LFUN_8c1f6720_60,r1
    mov.l	.LFUN_8c1f6720_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6720_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6720_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6720_5c:
    .long	_mpdrv_set_setcond_ns
.LFUN_8c1f6720_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6720_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6720,.-FUN_8c1f6720
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6820,"ax",@progbits
    .align 5
    .global FUN_8c1f6820
    .type FUN_8c1f6820,@function
FUN_8c1f6820:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6820_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6820_40
    mov.l	.LFUN_8c1f6820_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6820_4a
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
.LFUN_8c1f6820_40:
    mov.l	.LFUN_8c1f6820_60,r1
    mov.l	.LFUN_8c1f6820_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6820_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6820_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6820_5c:
    .long	_mpdrv_set_end_ns
.LFUN_8c1f6820_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6820_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6820,.-FUN_8c1f6820
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c207f40,"ax",@progbits
    .align 5
    .global FUN_8c207f40
    .type FUN_8c207f40,@function
FUN_8c207f40:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207f40_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c207f40_40
    mov.l	.LFUN_8c207f40_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c207f40_4a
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
.LFUN_8c207f40_40:
    mov.l	.LFUN_8c207f40_60,r1
    mov.l	.LFUN_8c207f40_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c207f40_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c207f40_58:
    .long	_DAT_8c1f6960
.LFUN_8c207f40_5c:
    .long	FUN_8c208340
.LFUN_8c207f40_60:
    .long	_mpdrv_dpf
.LFUN_8c207f40_64:
    .long	_vmsportBusyMessage
    .balign 32
    .size FUN_8c207f40,.-FUN_8c207f40
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f62a0,"ax",@progbits
    .align 5
    .global FUN_8c1f62a0
    .type FUN_8c1f62a0,@function
FUN_8c1f62a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f62a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f62a0_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f62a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f62a0_4a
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
.LFUN_8c1f62a0_40:
    mov.l	.LFUN_8c1f62a0_60,r1
    mov.l	.LFUN_8c1f62a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f62a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f62a0_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f62a0_5c:
    .long	_mpdrv_set_bread_ns
.LFUN_8c1f62a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f62a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f62a0,.-FUN_8c1f62a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6420,"ax",@progbits
    .align 5
    .global FUN_8c1f6420
    .type FUN_8c1f6420,@function
FUN_8c1f6420:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6420_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6420_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f6420_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6420_4a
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
.LFUN_8c1f6420_40:
    mov.l	.LFUN_8c1f6420_60,r1
    mov.l	.LFUN_8c1f6420_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6420_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6420_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6420_5c:
    .long	_mpdrv_set_getlerr_ns
.LFUN_8c1f6420_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6420_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6420,.-FUN_8c1f6420
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
    .section .text.FUN_8c1f6360,"ax",@progbits
    .align 5
    .global FUN_8c1f6360
    .type FUN_8c1f6360,@function
FUN_8c1f6360:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6360_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6360_40
    add	#-12,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(20,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_8c1f6360_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6360_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f6360_40:
    mov.l	.LFUN_8c1f6360_60,r1
    mov.l	.LFUN_8c1f6360_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6360_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6360_58:
    .long	_DAT_8c1f6960
.LFUN_8c1f6360_5c:
    .long	_mpdrv_set_bwrite_ns
.LFUN_8c1f6360_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6360_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6360,.-FUN_8c1f6360
#endif











#endif
