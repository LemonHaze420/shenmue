#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2











#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ed5e0,"ax",@progbits
    .align 5
    .global FUN_0c1ed5e0
    .type FUN_0c1ed5e0,@function
FUN_0c1ed5e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ed5e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ed5e0_40
    mov.l	.LFUN_0c1ed5e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1ed5e0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ed5e0_40:
    mov.l	.LFUN_0c1ed5e0_60,r1
    mov.l	.LFUN_0c1ed5e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ed5e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ed5e0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1ed5e0_5c:
    .long	_mpdrv_set_getcond_ns
.LFUN_0c1ed5e0_60:
    .long	_mpdrv_dpf
.LFUN_0c1ed5e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1ed5e0,.-FUN_0c1ed5e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ed6a0,"ax",@progbits
    .align 5
    .global FUN_0c1ed6a0
    .type FUN_0c1ed6a0,@function
FUN_0c1ed6a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ed6a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ed6a0_40
    mov.l	.LFUN_0c1ed6a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1ed6a0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ed6a0_40:
    mov.l	.LFUN_0c1ed6a0_60,r1
    mov.l	.LFUN_0c1ed6a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ed6a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ed6a0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1ed6a0_5c:
    .long	_mpdrv_set_dreq_ns
.LFUN_0c1ed6a0_60:
    .long	_mpdrv_dpf
.LFUN_0c1ed6a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1ed6a0,.-FUN_0c1ed6a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ed760,"ax",@progbits
    .align 5
    .global FUN_0c1ed760
    .type FUN_0c1ed760,@function
FUN_0c1ed760:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ed760_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ed760_40
    mov.l	.LFUN_0c1ed760_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1ed760_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ed760_40:
    mov.l	.LFUN_0c1ed760_60,r1
    mov.l	.LFUN_0c1ed760_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ed760_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ed760_58:
    .long	_DAT_0c1ee120
.LFUN_0c1ed760_5c:
    .long	_mpdrv_set_dkill_ns
.LFUN_0c1ed760_60:
    .long	_mpdrv_dpf
.LFUN_0c1ed760_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1ed760,.-FUN_0c1ed760
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ed820,"ax",@progbits
    .align 5
    .global FUN_0c1ed820
    .type FUN_0c1ed820,@function
FUN_0c1ed820:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ed820_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ed820_40
    mov.l	.LFUN_0c1ed820_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1ed820_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ed820_40:
    mov.l	.LFUN_0c1ed820_60,r1
    mov.l	.LFUN_0c1ed820_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ed820_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ed820_58:
    .long	_DAT_0c1ee120
.LFUN_0c1ed820_5c:
    .long	_mpdrv_set_dreset_ns
.LFUN_0c1ed820_60:
    .long	_mpdrv_dpf
.LFUN_0c1ed820_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1ed820,.-FUN_0c1ed820
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ed8e0,"ax",@progbits
    .align 5
    .global FUN_0c1ed8e0
    .type FUN_0c1ed8e0,@function
FUN_0c1ed8e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ed8e0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ed8e0_40
    mov.l	.LFUN_0c1ed8e0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1ed8e0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ed8e0_40:
    mov.l	.LFUN_0c1ed8e0_60,r1
    mov.l	.LFUN_0c1ed8e0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ed8e0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ed8e0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1ed8e0_5c:
    .long	_mpdrv_set_allstatreq_ns
.LFUN_0c1ed8e0_60:
    .long	_mpdrv_dpf
.LFUN_0c1ed8e0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1ed8e0,.-FUN_0c1ed8e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ed9a0,"ax",@progbits
    .align 5
    .global FUN_0c1ed9a0
    .type FUN_0c1ed9a0,@function
FUN_0c1ed9a0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ed9a0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ed9a0_40
    mov.l	.LFUN_0c1ed9a0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1ed9a0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ed9a0_40:
    mov.l	.LFUN_0c1ed9a0_60,r1
    mov.l	.LFUN_0c1ed9a0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ed9a0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ed9a0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1ed9a0_5c:
    .long	_mpdrv_set_getminfo_ns
.LFUN_0c1ed9a0_60:
    .long	_mpdrv_dpf
.LFUN_0c1ed9a0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1ed9a0,.-FUN_0c1ed9a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edca0,"ax",@progbits
    .align 5
    .global FUN_0c1edca0
    .type FUN_0c1edca0,@function
FUN_0c1edca0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edca0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1edca0_40
    mov.l	.LFUN_0c1edca0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1edca0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1edca0_40:
    mov.l	.LFUN_0c1edca0_60,r1
    mov.l	.LFUN_0c1edca0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1edca0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1edca0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1edca0_5c:
    .long	_mpdrv_set_transagain_ns
.LFUN_0c1edca0_60:
    .long	_mpdrv_dpf
.LFUN_0c1edca0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1edca0,.-FUN_0c1edca0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edd60,"ax",@progbits
    .align 5
    .global FUN_0c1edd60
    .type FUN_0c1edd60,@function
FUN_0c1edd60:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edd60_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1edd60_40
    mov.l	.LFUN_0c1edd60_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1edd60_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1edd60_40:
    mov.l	.LFUN_0c1edd60_60,r1
    mov.l	.LFUN_0c1edd60_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1edd60_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1edd60_58:
    .long	_DAT_0c1ee120
.LFUN_0c1edd60_5c:
    .long	_mpdrv_set_arctrl_ns
.LFUN_0c1edd60_60:
    .long	_mpdrv_dpf
.LFUN_0c1edd60_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1edd60,.-FUN_0c1edd60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1ede20,"ax",@progbits
    .align 5
    .global FUN_0c1ede20
    .type FUN_0c1ede20,@function
FUN_0c1ede20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1ede20_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1ede20_40
    mov.l	.LFUN_0c1ede20_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1ede20_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1ede20_40:
    mov.l	.LFUN_0c1ede20_60,r1
    mov.l	.LFUN_0c1ede20_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1ede20_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1ede20_58:
    .long	_DAT_0c1ee120
.LFUN_0c1ede20_5c:
    .long	_mpdrv_set_ft4ctrl_ns
.LFUN_0c1ede20_60:
    .long	_mpdrv_dpf
.LFUN_0c1ede20_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1ede20,.-FUN_0c1ede20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edee0,"ax",@progbits
    .align 5
    .global FUN_0c1edee0
    .type FUN_0c1edee0,@function
FUN_0c1edee0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edee0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1edee0_40
    mov.l	.LFUN_0c1edee0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1edee0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1edee0_40:
    mov.l	.LFUN_0c1edee0_60,r1
    mov.l	.LFUN_0c1edee0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1edee0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1edee0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1edee0_5c:
    .long	_mpdrv_set_setcond_ns
.LFUN_0c1edee0_60:
    .long	_mpdrv_dpf
.LFUN_0c1edee0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1edee0,.-FUN_0c1edee0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edfe0,"ax",@progbits
    .align 5
    .global FUN_0c1edfe0
    .type FUN_0c1edfe0,@function
FUN_0c1edfe0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edfe0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1edfe0_40
    mov.l	.LFUN_0c1edfe0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1edfe0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1edfe0_40:
    mov.l	.LFUN_0c1edfe0_60,r1
    mov.l	.LFUN_0c1edfe0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1edfe0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1edfe0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1edfe0_5c:
    .long	_mpdrv_set_end_ns
.LFUN_0c1edfe0_60:
    .long	_mpdrv_dpf
.LFUN_0c1edfe0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1edfe0,.-FUN_0c1edfe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1eda60,"ax",@progbits
    .align 5
    .global FUN_0c1eda60
    .type FUN_0c1eda60,@function
FUN_0c1eda60:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1eda60_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1eda60_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_0c1eda60_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1eda60_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1eda60_40:
    mov.l	.LFUN_0c1eda60_60,r1
    mov.l	.LFUN_0c1eda60_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1eda60_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1eda60_58:
    .long	_DAT_0c1ee120
.LFUN_0c1eda60_5c:
    .long	_mpdrv_set_bread_ns
.LFUN_0c1eda60_60:
    .long	_mpdrv_dpf
.LFUN_0c1eda60_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1eda60,.-FUN_0c1eda60
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edbe0,"ax",@progbits
    .align 5
    .global FUN_0c1edbe0
    .type FUN_0c1edbe0,@function
FUN_0c1edbe0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edbe0_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1edbe0_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_0c1edbe0_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1edbe0_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1edbe0_40:
    mov.l	.LFUN_0c1edbe0_60,r1
    mov.l	.LFUN_0c1edbe0_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1edbe0_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1edbe0_58:
    .long	_DAT_0c1ee120
.LFUN_0c1edbe0_5c:
    .long	_mpdrv_set_getlerr_ns
.LFUN_0c1edbe0_60:
    .long	_mpdrv_dpf
.LFUN_0c1edbe0_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1edbe0,.-FUN_0c1edbe0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_0c1edb20,"ax",@progbits
    .align 5
    .global FUN_0c1edb20
    .type FUN_0c1edb20,@function
FUN_0c1edb20:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_0c1edb20_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_0c1edb20_40
    add	#-12,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	@(20,r14),r1
    mov.l	r1,@(8,r15)
    mov.l	.LFUN_0c1edb20_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_0c1edb20_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_0c1edb20_40:
    mov.l	.LFUN_0c1edb20_60,r1
    mov.l	.LFUN_0c1edb20_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_0c1edb20_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_0c1edb20_58:
    .long	_DAT_0c1ee120
.LFUN_0c1edb20_5c:
    .long	_mpdrv_set_bwrite_ns
.LFUN_0c1edb20_60:
    .long	_mpdrv_dpf
.LFUN_0c1edb20_64:
    .long	_mpdrvBusyMessage
    .balign 32
    .size FUN_0c1edb20,.-FUN_0c1edb20
#endif









#endif
