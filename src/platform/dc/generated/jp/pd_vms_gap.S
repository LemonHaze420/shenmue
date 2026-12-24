#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2











#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f61a0,"ax",@progbits
    .align 5
    .global FUN_8c1f61a0
    .type FUN_8c1f61a0,@function
FUN_8c1f61a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f61a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f61a0_40
    mov.l	.LFUN_8c1f61a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f61a0_4a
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
.LFUN_8c1f61a0_40:
    mov.l	.LFUN_8c1f61a0_60,r1
    mov.l	.LFUN_8c1f61a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f61a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f61a0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f61a0_5c:
    .long	_mpdrv_set_getcond_ns
.LFUN_8c1f61a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f61a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f61a0,.-FUN_8c1f61a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6260,"ax",@progbits
    .align 5
    .global FUN_8c1f6260
    .type FUN_8c1f6260,@function
FUN_8c1f6260:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6260_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6260_40
    mov.l	.LFUN_8c1f6260_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6260_4a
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
.LFUN_8c1f6260_40:
    mov.l	.LFUN_8c1f6260_60,r1
    mov.l	.LFUN_8c1f6260_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6260_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6260_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6260_5c:
    .long	_mpdrv_set_dreq_ns
.LFUN_8c1f6260_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6260_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6260,.-FUN_8c1f6260
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6320,"ax",@progbits
    .align 5
    .global FUN_8c1f6320
    .type FUN_8c1f6320,@function
FUN_8c1f6320:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6320_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6320_40
    mov.l	.LFUN_8c1f6320_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6320_4a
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
.LFUN_8c1f6320_40:
    mov.l	.LFUN_8c1f6320_60,r1
    mov.l	.LFUN_8c1f6320_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6320_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6320_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6320_5c:
    .long	_mpdrv_set_dkill_ns
.LFUN_8c1f6320_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6320_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6320,.-FUN_8c1f6320
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f63e0,"ax",@progbits
    .align 5
    .global FUN_8c1f63e0
    .type FUN_8c1f63e0,@function
FUN_8c1f63e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f63e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f63e0_40
    mov.l	.LFUN_8c1f63e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f63e0_4a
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
.LFUN_8c1f63e0_40:
    mov.l	.LFUN_8c1f63e0_60,r1
    mov.l	.LFUN_8c1f63e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f63e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f63e0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f63e0_5c:
    .long	_mpdrv_set_dreset_ns
.LFUN_8c1f63e0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f63e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f63e0,.-FUN_8c1f63e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f64a0,"ax",@progbits
    .align 5
    .global FUN_8c1f64a0
    .type FUN_8c1f64a0,@function
FUN_8c1f64a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f64a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f64a0_40
    mov.l	.LFUN_8c1f64a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f64a0_4a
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
.LFUN_8c1f64a0_40:
    mov.l	.LFUN_8c1f64a0_60,r1
    mov.l	.LFUN_8c1f64a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f64a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f64a0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f64a0_5c:
    .long	_mpdrv_set_allstatreq_ns
.LFUN_8c1f64a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f64a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f64a0,.-FUN_8c1f64a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6560,"ax",@progbits
    .align 5
    .global FUN_8c1f6560
    .type FUN_8c1f6560,@function
FUN_8c1f6560:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6560_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6560_40
    mov.l	.LFUN_8c1f6560_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6560_4a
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
.LFUN_8c1f6560_40:
    mov.l	.LFUN_8c1f6560_60,r1
    mov.l	.LFUN_8c1f6560_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6560_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6560_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6560_5c:
    .long	_mpdrv_set_getminfo_ns
.LFUN_8c1f6560_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6560_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6560,.-FUN_8c1f6560
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6860,"ax",@progbits
    .align 5
    .global FUN_8c1f6860
    .type FUN_8c1f6860,@function
FUN_8c1f6860:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6860_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6860_40
    mov.l	.LFUN_8c1f6860_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6860_4a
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
.LFUN_8c1f6860_40:
    mov.l	.LFUN_8c1f6860_60,r1
    mov.l	.LFUN_8c1f6860_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6860_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6860_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6860_5c:
    .long	_mpdrv_set_transagain_ns
.LFUN_8c1f6860_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6860_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6860,.-FUN_8c1f6860
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6920,"ax",@progbits
    .align 5
    .global FUN_8c1f6920
    .type FUN_8c1f6920,@function
FUN_8c1f6920:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6920_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6920_40
    mov.l	.LFUN_8c1f6920_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6920_4a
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
.LFUN_8c1f6920_40:
    mov.l	.LFUN_8c1f6920_60,r1
    mov.l	.LFUN_8c1f6920_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6920_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6920_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6920_5c:
    .long	_mpdrv_set_arctrl_ns
.LFUN_8c1f6920_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6920_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6920,.-FUN_8c1f6920
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f69e0,"ax",@progbits
    .align 5
    .global FUN_8c1f69e0
    .type FUN_8c1f69e0,@function
FUN_8c1f69e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f69e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f69e0_40
    mov.l	.LFUN_8c1f69e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f69e0_4a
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
.LFUN_8c1f69e0_40:
    mov.l	.LFUN_8c1f69e0_60,r1
    mov.l	.LFUN_8c1f69e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f69e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f69e0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f69e0_5c:
    .long	_mpdrv_set_ft4ctrl_ns
.LFUN_8c1f69e0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f69e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f69e0,.-FUN_8c1f69e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6aa0,"ax",@progbits
    .align 5
    .global FUN_8c1f6aa0
    .type FUN_8c1f6aa0,@function
FUN_8c1f6aa0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6aa0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6aa0_40
    mov.l	.LFUN_8c1f6aa0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6aa0_4a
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
.LFUN_8c1f6aa0_40:
    mov.l	.LFUN_8c1f6aa0_60,r1
    mov.l	.LFUN_8c1f6aa0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6aa0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6aa0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6aa0_5c:
    .long	_mpdrv_set_setcond_ns
.LFUN_8c1f6aa0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6aa0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6aa0,.-FUN_8c1f6aa0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6ba0,"ax",@progbits
    .align 5
    .global FUN_8c1f6ba0
    .type FUN_8c1f6ba0,@function
FUN_8c1f6ba0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6ba0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6ba0_40
    mov.l	.LFUN_8c1f6ba0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6ba0_4a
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
.LFUN_8c1f6ba0_40:
    mov.l	.LFUN_8c1f6ba0_60,r1
    mov.l	.LFUN_8c1f6ba0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6ba0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6ba0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6ba0_5c:
    .long	_mpdrv_set_end_ns
.LFUN_8c1f6ba0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6ba0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6ba0,.-FUN_8c1f6ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2082c0,"ax",@progbits
    .align 5
    .global FUN_8c2082c0
    .type FUN_8c2082c0,@function
FUN_8c2082c0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2082c0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c2082c0_40
    mov.l	.LFUN_8c2082c0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c2082c0_4a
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
.LFUN_8c2082c0_40:
    mov.l	.LFUN_8c2082c0_60,r1
    mov.l	.LFUN_8c2082c0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c2082c0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2082c0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c2082c0_5c:
    .long	FUN_8c208340
.LFUN_8c2082c0_60:
    .long	_mpdrv_dpf
.LFUN_8c2082c0_64:
    .long	_vmsportBusyMessage
    .balign 32
    .size FUN_8c2082c0,.-FUN_8c2082c0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f6620,"ax",@progbits
    .align 5
    .global FUN_8c1f6620
    .type FUN_8c1f6620,@function
FUN_8c1f6620:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f6620_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f6620_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f6620_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f6620_4a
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
.LFUN_8c1f6620_40:
    mov.l	.LFUN_8c1f6620_60,r1
    mov.l	.LFUN_8c1f6620_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f6620_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f6620_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f6620_5c:
    .long	_mpdrv_set_bread_ns
.LFUN_8c1f6620_60:
    .long	_mpdrv_dpf
.LFUN_8c1f6620_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f6620,.-FUN_8c1f6620
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f67a0,"ax",@progbits
    .align 5
    .global FUN_8c1f67a0
    .type FUN_8c1f67a0,@function
FUN_8c1f67a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f67a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f67a0_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c1f67a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f67a0_4a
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
.LFUN_8c1f67a0_40:
    mov.l	.LFUN_8c1f67a0_60,r1
    mov.l	.LFUN_8c1f67a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f67a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f67a0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f67a0_5c:
    .long	_mpdrv_set_getlerr_ns
.LFUN_8c1f67a0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f67a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f67a0,.-FUN_8c1f67a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c1f66e0,"ax",@progbits
    .align 5
    .global FUN_8c1f66e0
    .type FUN_8c1f66e0,@function
FUN_8c1f66e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c1f66e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c1f66e0_40
    add	#-12,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(20,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_8c1f66e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c1f66e0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c1f66e0_40:
    mov.l	.LFUN_8c1f66e0_60,r1
    mov.l	.LFUN_8c1f66e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c1f66e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c1f66e0_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c1f66e0_5c:
    .long	_mpdrv_set_bwrite_ns
.LFUN_8c1f66e0_60:
    .long	_mpdrv_dpf
.LFUN_8c1f66e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_8c1f66e0,.-FUN_8c1f66e0
#endif











#endif
