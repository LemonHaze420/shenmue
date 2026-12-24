#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2











#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f73a0,"ax",@progbits
    .align 5
    .global FUN_8c1f73a0
    .type FUN_8c1f73a0,@function
FUN_8c1f73a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f73a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f73a0_40
    mov.l	.LFUN_8c1f73a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f73a0_4a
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
.LFUN_8c1f73a0_40:
    mov.l	.LFUN_8c1f73a0_60,r1
    mov.l	.LFUN_8c1f73a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f73a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f73a0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f73a0_5c:
    .long	_mpdrv_set_getcond_ns
.LFUN_8c1f73a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f73a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f73a0,.-FUN_8c1f73a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7460,"ax",@progbits
    .align 5
    .global FUN_8c1f7460
    .type FUN_8c1f7460,@function
FUN_8c1f7460:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7460_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7460_40
    mov.l	.LFUN_8c1f7460_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7460_4a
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
.LFUN_8c1f7460_40:
    mov.l	.LFUN_8c1f7460_60,r1
    mov.l	.LFUN_8c1f7460_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7460_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7460_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7460_5c:
    .long	_mpdrv_set_dreq_ns
.LFUN_8c1f7460_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7460_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7460,.-FUN_8c1f7460
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7520,"ax",@progbits
    .align 5
    .global FUN_8c1f7520
    .type FUN_8c1f7520,@function
FUN_8c1f7520:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7520_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7520_40
    mov.l	.LFUN_8c1f7520_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7520_4a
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
.LFUN_8c1f7520_40:
    mov.l	.LFUN_8c1f7520_60,r1
    mov.l	.LFUN_8c1f7520_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7520_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7520_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7520_5c:
    .long	_mpdrv_set_dkill_ns
.LFUN_8c1f7520_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7520_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7520,.-FUN_8c1f7520
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f75e0,"ax",@progbits
    .align 5
    .global FUN_8c1f75e0
    .type FUN_8c1f75e0,@function
FUN_8c1f75e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f75e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f75e0_40
    mov.l	.LFUN_8c1f75e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f75e0_4a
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
.LFUN_8c1f75e0_40:
    mov.l	.LFUN_8c1f75e0_60,r1
    mov.l	.LFUN_8c1f75e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f75e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f75e0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f75e0_5c:
    .long	_mpdrv_set_dreset_ns
.LFUN_8c1f75e0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f75e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f75e0,.-FUN_8c1f75e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f76a0,"ax",@progbits
    .align 5
    .global FUN_8c1f76a0
    .type FUN_8c1f76a0,@function
FUN_8c1f76a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f76a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f76a0_40
    mov.l	.LFUN_8c1f76a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f76a0_4a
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
.LFUN_8c1f76a0_40:
    mov.l	.LFUN_8c1f76a0_60,r1
    mov.l	.LFUN_8c1f76a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f76a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f76a0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f76a0_5c:
    .long	_mpdrv_set_allstatreq_ns
.LFUN_8c1f76a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f76a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f76a0,.-FUN_8c1f76a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7760,"ax",@progbits
    .align 5
    .global FUN_8c1f7760
    .type FUN_8c1f7760,@function
FUN_8c1f7760:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7760_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7760_40
    mov.l	.LFUN_8c1f7760_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7760_4a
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
.LFUN_8c1f7760_40:
    mov.l	.LFUN_8c1f7760_60,r1
    mov.l	.LFUN_8c1f7760_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7760_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7760_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7760_5c:
    .long	_mpdrv_set_getminfo_ns
.LFUN_8c1f7760_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7760_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7760,.-FUN_8c1f7760
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7a60,"ax",@progbits
    .align 5
    .global FUN_8c1f7a60
    .type FUN_8c1f7a60,@function
FUN_8c1f7a60:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7a60_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7a60_40
    mov.l	.LFUN_8c1f7a60_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7a60_4a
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
.LFUN_8c1f7a60_40:
    mov.l	.LFUN_8c1f7a60_60,r1
    mov.l	.LFUN_8c1f7a60_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7a60_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7a60_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7a60_5c:
    .long	_mpdrv_set_transagain_ns
.LFUN_8c1f7a60_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7a60_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7a60,.-FUN_8c1f7a60
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7b20,"ax",@progbits
    .align 5
    .global FUN_8c1f7b20
    .type FUN_8c1f7b20,@function
FUN_8c1f7b20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7b20_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7b20_40
    mov.l	.LFUN_8c1f7b20_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7b20_4a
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
.LFUN_8c1f7b20_40:
    mov.l	.LFUN_8c1f7b20_60,r1
    mov.l	.LFUN_8c1f7b20_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7b20_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7b20_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7b20_5c:
    .long	_mpdrv_set_arctrl_ns
.LFUN_8c1f7b20_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7b20_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7b20,.-FUN_8c1f7b20
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7be0,"ax",@progbits
    .align 5
    .global FUN_8c1f7be0
    .type FUN_8c1f7be0,@function
FUN_8c1f7be0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7be0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7be0_40
    mov.l	.LFUN_8c1f7be0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7be0_4a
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
.LFUN_8c1f7be0_40:
    mov.l	.LFUN_8c1f7be0_60,r1
    mov.l	.LFUN_8c1f7be0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7be0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7be0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7be0_5c:
    .long	_mpdrv_set_ft4ctrl_ns
.LFUN_8c1f7be0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7be0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7be0,.-FUN_8c1f7be0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7ca0,"ax",@progbits
    .align 5
    .global FUN_8c1f7ca0
    .type FUN_8c1f7ca0,@function
FUN_8c1f7ca0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7ca0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7ca0_40
    mov.l	.LFUN_8c1f7ca0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7ca0_4a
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
.LFUN_8c1f7ca0_40:
    mov.l	.LFUN_8c1f7ca0_60,r1
    mov.l	.LFUN_8c1f7ca0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7ca0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7ca0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7ca0_5c:
    .long	_mpdrv_set_setcond_ns
.LFUN_8c1f7ca0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7ca0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7ca0,.-FUN_8c1f7ca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7da0,"ax",@progbits
    .align 5
    .global FUN_8c1f7da0
    .type FUN_8c1f7da0,@function
FUN_8c1f7da0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7da0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7da0_40
    mov.l	.LFUN_8c1f7da0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7da0_4a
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
.LFUN_8c1f7da0_40:
    mov.l	.LFUN_8c1f7da0_60,r1
    mov.l	.LFUN_8c1f7da0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7da0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7da0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7da0_5c:
    .long	_mpdrv_set_end_ns
.LFUN_8c1f7da0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7da0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7da0,.-FUN_8c1f7da0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c2094c0,"ax",@progbits
    .align 5
    .global FUN_8c2094c0
    .type FUN_8c2094c0,@function
FUN_8c2094c0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2094c0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c2094c0_40
    mov.l	.LFUN_8c2094c0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c2094c0_4a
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
.LFUN_8c2094c0_40:
    mov.l	.LFUN_8c2094c0_60,r1
    mov.l	.LFUN_8c2094c0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c2094c0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2094c0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c2094c0_5c:
    .long	FUN_8c208340
.LFUN_8c2094c0_60:
    .long	_mpdrv_dpf
.LFUN_8c2094c0_64:
    .long	_vmsportBusyMessage
    .balign 32
    .size FUN_8c2094c0,.-FUN_8c2094c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f7820,"ax",@progbits
    .align 5
    .global FUN_8c1f7820
    .type FUN_8c1f7820,@function
FUN_8c1f7820:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f7820_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f7820_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f7820_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f7820_4a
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
.LFUN_8c1f7820_40:
    mov.l	.LFUN_8c1f7820_60,r1
    mov.l	.LFUN_8c1f7820_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f7820_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f7820_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f7820_5c:
    .long	_mpdrv_set_bread_ns
.LFUN_8c1f7820_60:
    .long	_mpdrv_dpf
.LFUN_8c1f7820_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f7820,.-FUN_8c1f7820
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f79a0,"ax",@progbits
    .align 5
    .global FUN_8c1f79a0
    .type FUN_8c1f79a0,@function
FUN_8c1f79a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f79a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f79a0_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f79a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f79a0_4a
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
.LFUN_8c1f79a0_40:
    mov.l	.LFUN_8c1f79a0_60,r1
    mov.l	.LFUN_8c1f79a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f79a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f79a0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f79a0_5c:
    .long	_mpdrv_set_getlerr_ns
.LFUN_8c1f79a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f79a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f79a0,.-FUN_8c1f79a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c1f78e0,"ax",@progbits
    .align 5
    .global FUN_8c1f78e0
    .type FUN_8c1f78e0,@function
FUN_8c1f78e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f78e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f78e0_40
    add	#-12,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(20,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_8c1f78e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f78e0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f78e0_40:
    mov.l	.LFUN_8c1f78e0_60,r1
    mov.l	.LFUN_8c1f78e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f78e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f78e0_58:
    .long	_DAT_8c1f7ee0
.LFUN_8c1f78e0_5c:
    .long	_mpdrv_set_bwrite_ns
.LFUN_8c1f78e0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f78e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f78e0,.-FUN_8c1f78e0
#endif











#endif
