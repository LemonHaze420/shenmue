#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text._vmsfs_isformat,"ax",@progbits
    .align 5
    .global _vmsfs_isformat
    .type _vmsfs_isformat,@function
_vmsfs_isformat:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.w	.L_vmsfs_isformat_bc,r3
    mul.l	r3,r8
    sts	macl,r1
    mov.l	.L_vmsfs_isformat_c4,r2
    mov	r1,r9
    add	r2,r9
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_isformat_36
    mov.l	.L_vmsfs_isformat_c8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_isformat_40
    mov.l	.L_vmsfs_isformat_cc,r1
    mov	r8,r4
    jsr	@r1
    nop
.L_vmsfs_isformat_36:
    mov.w	.L_vmsfs_isformat_be,r0
    bra	.L_vmsfs_isformat_ae
    nop
    nop
    nop
.L_vmsfs_isformat_40:
    mov.l	.L_vmsfs_isformat_d0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_isformat_36
    mov.w	.L_vmsfs_isformat_bc,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.L_vmsfs_isformat_d4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_isformat_36
    mov	#0,r7
    mov.l	@(32,r9),r2
    mov	#15,r3
.L_vmsfs_isformat_60:
    mov	r2,r0
    mov.b	@(r0,r7),r1
    mov	r1,r0
    cmp/eq	#85,r0
    bf	.L_vmsfs_isformat_a0
    add	#1,r7
    cmp/gt	r3,r7
    bf	.L_vmsfs_isformat_60
    mov.l	.L_vmsfs_isformat_d8,r1
    mov	r8,r0
    shll2	r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bf	.L_vmsfs_isformat_ac
    mov	#0,r0
    bra	.L_vmsfs_isformat_ae
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L_vmsfs_isformat_a0:
    mov	r9,r1
    add	#11,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
.L_vmsfs_isformat_ac:
    mov.w	.L_vmsfs_isformat_c0,r0
.L_vmsfs_isformat_ae:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_isformat_bc:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .short 0x148
#else
    .short 0x154
#endif
.L_vmsfs_isformat_be:
    .short	0xff01
.L_vmsfs_isformat_c0:
    .short	0xff03
    nop
.L_vmsfs_isformat_c4:
    .long	_vmsfsVolumes
.L_vmsfs_isformat_c8:
    .long	FUN_8c2076c0
.L_vmsfs_isformat_cc:
    .long	_vmsfs_unmount
.L_vmsfs_isformat_d0:
    .long	_vmsfs_checkmedia
.L_vmsfs_isformat_d4:
    .long	_vmsfsVolumes+8
.L_vmsfs_isformat_d8:
    .long	_vmsfsMediaState
    .balign 32
    .size _vmsfs_isformat,.-_vmsfs_isformat

    .section .text._vmsfs_stat,"ax",@progbits
    .align 5
    .global _vmsfs_stat
    .type _vmsfs_stat,@function
_vmsfs_stat:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size _vmsfs_stat,.-_vmsfs_stat

    .section .text.FUN_8c202020,"ax",@progbits
    .align 5
    .global FUN_8c202020
    .type FUN_8c202020,@function
FUN_8c202020:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	#0,r2
    mov.b	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c202020_26
    mov	#1,r0
    mov	#11,r3
.LFUN_8c202020_12:
    add	#1,r2
    add	#1,r4
    cmp/gt	r3,r2
    bt	.LFUN_8c202020_26
    mov.b	@r4,r1
    tst	r1,r1
    bt	.LFUN_8c202020_26
    add	#1,r0
    bra	.LFUN_8c202020_12
    nop
.LFUN_8c202020_26:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c202020,.-FUN_8c202020

    .section .text.FUN_8c202aa0,"ax",@progbits
    .align 5
    .global FUN_8c202aa0
    .type FUN_8c202aa0,@function
FUN_8c202aa0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	#72,r6
    mov.l	.LFUN_8c202aa0_1c,r1
    mov	#0,r5
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c202aa0_1c:
    .long	_memset
    .size FUN_8c202aa0,.-FUN_8c202aa0

    .section .text.FUN_8c202c00,"ax",@progbits
    .align 5
    .global FUN_8c202c00
    .type FUN_8c202c00,@function
FUN_8c202c00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r4,r0
    mov	r0,r2
    shlr2	r2
    shlr2	r2
    and	#15,r0
    mov	#10,r1
    mul.l	r1,r2
    sts	macl,r1
    add	r0,r1
    extu.w	r1,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .size FUN_8c202c00,.-FUN_8c202c00

    .section .text.FUN_8c204360,"ax",@progbits
    .align 5
    .global FUN_8c204360
    .type FUN_8c204360,@function
FUN_8c204360:
    mov.l	r14,@-r15
    mov	r15,r14
    bra	.LFUN_8c204360_2e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204360_20:
    mov.b	@r4+,r2
    mov.b	@r5+,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c204360_2e
    mov	#0,r0
    bra	.LFUN_8c204360_38
    nop
.LFUN_8c204360_2e:
    mov	r6,r1
    add	#-1,r6
    cmp/pl	r1
    bt	.LFUN_8c204360_20
    mov	#1,r0
.LFUN_8c204360_38:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .size FUN_8c204360,.-FUN_8c204360

    .section .text.FUN_8c2043a0,"ax",@progbits
    .align 5
    .global FUN_8c2043a0
    .type FUN_8c2043a0,@function
FUN_8c2043a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	r6,r1
    cmp/pz	r6
    bt	.LFUN_8c2043a0_c
    add	#3,r1
.LFUN_8c2043a0_c:
    shar	r1
    shar	r1
    mov	r1,r6
    bra	.LFUN_8c2043a0_28
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2043a0_20:
    mov.l	@r4+,r1
    mov.l	r1,@r5
    add	#4,r5
    mov	r6,r1
.LFUN_8c2043a0_28:
    add	#-1,r6
    cmp/pl	r1
    bt	.LFUN_8c2043a0_20
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2043a0,.-FUN_8c2043a0

    .section .text.FUN_8c2043e0,"ax",@progbits
    .align 5
    .global FUN_8c2043e0
    .type FUN_8c2043e0,@function
FUN_8c2043e0:
    mov.l	r14,@-r15
    mov	r15,r14
    bra	.LFUN_8c2043e0_26
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2043e0_20:
    mov.b	@r4+,r1
    mov.b	r1,@r5
    add	#1,r5
.LFUN_8c2043e0_26:
    mov	r6,r1
    add	#-1,r6
    cmp/pl	r1
    bt	.LFUN_8c2043e0_20
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    .balign 32
    .size FUN_8c2043e0,.-FUN_8c2043e0

    .section .text.FUN_8c204440,"ax",@progbits
    .align 5
    .global FUN_8c204440
    .type FUN_8c204440,@function
FUN_8c204440:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	#6,r1
    shld	r1,r5
    cmp/pl	r5
    bf	.LFUN_8c204440_2e
.LFUN_8c204440_e:
    mov.b	@r4+,r2
    mov	#8,r3
.LFUN_8c204440_12:
    mov.w	.LFUN_8c204440_36,r1
    and	r2,r1
    tst	r1,r1
    bf	.LFUN_8c204440_2e
    mov	r2,r1
    add	r1,r1
    exts.b	r1,r2
    add	#1,r0
    add	#-1,r3
    cmp/pl	r3
    bt	.LFUN_8c204440_12
    add	#-1,r5
    cmp/pl	r5
    bt	.LFUN_8c204440_e
.LFUN_8c204440_2e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c204440_36:
    .short	0x0080
    .balign 32
    .size FUN_8c204440,.-FUN_8c204440

    .section .text.FUN_8c204480,"ax",@progbits
    .align 5
    .global FUN_8c204480
    .type FUN_8c204480,@function
FUN_8c204480:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#6,r1
    shld	r1,r6
    cmp/pl	r6
    bf	.LFUN_8c204480_6a
    mov	#7,r8
    mov	#0,r7
    mov	#-1,r3
.LFUN_8c204480_14:
    cmp/gt	r8,r4
    bf	.LFUN_8c204480_22
    mov.b	r7,@r5
    add	#1,r5
    add	#-8,r4
    bra	.LFUN_8c204480_64
    nop
.LFUN_8c204480_22:
    cmp/pl	r4
    bf	.LFUN_8c204480_60
    mov	#8,r2
.LFUN_8c204480_28:
    mov	r0,r1
    add	r1,r1
    exts.b	r1,r0
    cmp/pl	r4
    bf	.LFUN_8c204480_38
    add	#-1,r4
    bra	.LFUN_8c204480_3c
    nop
.LFUN_8c204480_38:
    or	#1,r0
    exts.b	r0,r0
.LFUN_8c204480_3c:
    add	#-1,r2
    cmp/pl	r2
    bt	.LFUN_8c204480_28
    mov.b	r0,@r5
    bra	.LFUN_8c204480_62
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204480_60:
    mov.b	r3,@r5
.LFUN_8c204480_62:
    add	#1,r5
.LFUN_8c204480_64:
    add	#-1,r6
    cmp/pl	r6
    bt	.LFUN_8c204480_14
.LFUN_8c204480_6a:
    mov	#0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    .balign 32
    .size FUN_8c204480,.-FUN_8c204480

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c204500,"ax",@progbits
    .align 5
    .global FUN_8c204500
    .type FUN_8c204500,@function
FUN_8c204500:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r8
    mov	r8,r2
    add	#2,r2
    mov	#60,r3
    mov.w	.LFUN_8c204500_5c,r7
.LFUN_8c204500_12:
    mov.b	@r2+,r1
    extu.b	r1,r1
    cmp/eq	r7,r1
    bf	.LFUN_8c204500_38
    add	#-1,r3
    cmp/pl	r3
    bt	.LFUN_8c204500_12
    mov.l	.LFUN_8c204500_60,r1
    mov	#62,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r8,r1
    add	#62,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    extu.w	r0,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c204500_3e
.LFUN_8c204500_38:
    mov	#0,r0
    bra	.LFUN_8c204500_50
    nop
.LFUN_8c204500_3e:
    mov	r8,r2
    mov	#64,r3
    mov	#-1,r1
.LFUN_8c204500_44:
    mov.b	r1,@r2
    add	#1,r2
    add	#-1,r3
    cmp/pl	r3
    bt	.LFUN_8c204500_44
    mov	#1,r0
.LFUN_8c204500_50:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c204500_5c:
    .short	0x00ff
    nop
.LFUN_8c204500_60:
    .long	FUN_8c204ec0
    .balign 32
    .size FUN_8c204500,.-FUN_8c204500

    .section .text.FUN_8c204580,"ax",@progbits
    .align 5
    .global FUN_8c204580
    .type FUN_8c204580,@function
FUN_8c204580:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov.l	@(4,r11),r8
    mov.l	@(12,r11),r12
    mov.l	.LFUN_8c204580_f8,r1
    mov	r8,r4
    mov	r12,r5
    mov	#64,r6
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bt	.LFUN_8c204580_e2
    mov.l	@(20,r11),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r1
    shld	r1,r9
    mov	r12,r5
    add	r9,r5
    mov.l	@(24,r11),r6
    shld	r1,r6
    mov.l	.LFUN_8c204580_f8,r1
    mov	r8,r4
    add	r9,r4
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bt	.LFUN_8c204580_e2
    mov.l	@(24,r11),r5
    mov.l	.LFUN_8c204580_fc,r1
    mov	r12,r4
    add	r9,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	r10,@(16,r11)
    mov	r8,r9
    add	#64,r9
    mov	r11,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c204580_e0
    mov	r11,r8
    add	#52,r8
    mov.l	.LFUN_8c204580_100,r13
    bra	.LFUN_8c204580_ba
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204580_80:
    mov	#62,r4
    mov	r8,r5
    mov.l	.LFUN_8c204580_104,r1
    jsr	@r1
    nop
    mov	r8,r1
    add	#62,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    extu.w	r0,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c204580_b6
    mov.w	@r8,r1
    extu.w	r1,r2
    mov.l	@(20,r11),r1
    cmp/ge	r1,r2
    bt	.LFUN_8c204580_b6
    mov	r2,r1
    add	#1,r1
    mov	#6,r2
    shld	r2,r1
    mov	r12,r5
    add	r1,r5
    mov	r8,r4
    mov	#64,r6
    jsr	@r13
    nop
.LFUN_8c204580_b6:
    add	#64,r9
    add	#-1,r10
.LFUN_8c204580_ba:
    cmp/pl	r10
    bf	.LFUN_8c204580_d8
    mov	r9,r4
    mov	r8,r5
    mov	#64,r6
    mov.l	.LFUN_8c204580_f8,r1
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bt	.LFUN_8c204580_e2
    mov.w	@r8,r1
    extu.w	r1,r1
    mov.l	.LFUN_8c204580_108,r2
    cmp/eq	r2,r1
    bf	.LFUN_8c204580_80
.LFUN_8c204580_d8:
    mov	#0,r0
    bra	.LFUN_8c204580_e2
    nop
    nop
.LFUN_8c204580_e0:
    mov	#-6,r0
.LFUN_8c204580_e2:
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
.LFUN_8c204580_f8:
    .long	_syBtFlRead
.LFUN_8c204580_fc:
    .long	FUN_8c204440
.LFUN_8c204580_100:
    .long	FUN_8c2043a0
.LFUN_8c204580_104:
    .long	FUN_8c204ec0
.LFUN_8c204580_108:
    .long	0x0000ffff
    .balign 32
    .size FUN_8c204580,.-FUN_8c204580

    .section .text.FUN_8c2046a0,"ax",@progbits
    .align 5
    .global FUN_8c2046a0
    .type FUN_8c2046a0,@function
FUN_8c2046a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov.l	@(4,r11),r12
    mov	r11,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2046a0_c0
    mov.l	@(12,r11),r10
    mov	r12,r9
    mov	r10,r5
    add	#64,r10
    mov.l	.LFUN_8c2046a0_d8,r1
    mov	r12,r4
    mov	#64,r6
    jsr	@r1
    nop
    cmp/eq	#64,r0
    bf	.LFUN_8c2046a0_a8
    add	#64,r9
    mov	#0,r13
    mov.l	@(20,r11),r8
    cmp/pl	r8
    bf	.LFUN_8c2046a0_74
.LFUN_8c2046a0_40:
    mov.w	@r10,r1
    extu.w	r1,r1
    mov.l	.LFUN_8c2046a0_dc,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c2046a0_6c
    mov	r11,r4
    mov	r10,r5
    mov.l	.LFUN_8c2046a0_e0,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c2046a0_6c
    mov	r9,r4
    mov	r10,r5
    mov	#64,r6
    mov.l	.LFUN_8c2046a0_d8,r2
    jsr	@r2
    nop
    cmp/eq	#64,r0
    bf	.LFUN_8c2046a0_a8
    add	#64,r9
    add	#1,r13
.LFUN_8c2046a0_6c:
    add	#64,r10
    add	#-1,r8
    cmp/pl	r8
    bt	.LFUN_8c2046a0_40
.LFUN_8c2046a0_74:
    mov.l	@(20,r11),r8
    add	#1,r8
    mov	#6,r9
    shld	r9,r8
    mov.l	@(24,r11),r6
    mov.l	.LFUN_8c2046a0_e4,r1
    mov	r13,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	@(24,r11),r6
    shld	r9,r6
    mov.l	.LFUN_8c2046a0_d8,r1
    mov	r12,r4
    add	r8,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	@(24,r11),r1
    shld	r9,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c2046a0_a8
    mov.l	r13,@(16,r11)
    mov	#0,r0
    bra	.LFUN_8c2046a0_c2
    nop
.LFUN_8c2046a0_a8:
    mov	#-2,r0
    bra	.LFUN_8c2046a0_c2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2046a0_c0:
    mov	#-6,r0
.LFUN_8c2046a0_c2:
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
.LFUN_8c2046a0_d8:
    .long	_syBtFlWrite
.LFUN_8c2046a0_dc:
    .long	0x0000ffff
.LFUN_8c2046a0_e0:
    .long	FUN_8c204500
.LFUN_8c2046a0_e4:
    .long	FUN_8c204480
    .balign 32
    .size FUN_8c2046a0,.-FUN_8c2046a0

    .section .text.FUN_8c2047a0,"ax",@progbits
    .align 5
    .global FUN_8c2047a0
    .type FUN_8c2047a0,@function
FUN_8c2047a0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r10,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2047a0_e0
    mov	r10,r11
    add	#52,r11
    mov	r10,r1
    add	#40,r1
    mov.w	@r1,r1
    mov.w	r1,@r11
    mov	r10,r5
    add	#54,r5
    mov.l	.LFUN_8c2047a0_f4,r1
    mov.l	@(48,r10),r4
    mov	#60,r6
    jsr	@r1
    nop
    mov.l	.LFUN_8c2047a0_f8,r1
    mov	#62,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	r10,r1
    add	#114,r1
    mov.w	r0,@r1
    mov.l	@(40,r10),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r1
    shld	r1,r9
    mov.l	@(12,r10),r1
    mov	r9,r5
    add	r1,r5
    mov.l	.LFUN_8c2047a0_fc,r1
    mov	r11,r4
    mov	#64,r6
    jsr	@r1
    nop
    mov.l	@(16,r10),r2
    mov.l	@(20,r10),r1
    cmp/ge	r1,r2
    bf	.LFUN_8c2047a0_6c
    mov	#-10,r0
    bra	.LFUN_8c2047a0_e2
    nop
.LFUN_8c2047a0_6c:
    mov.l	@(20,r10),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r8
    shld	r8,r9
    mov.l	@(16,r10),r4
    mov.l	@(12,r10),r1
    mov	r9,r5
    add	r1,r5
    mov.l	@(24,r10),r6
    mov.l	.LFUN_8c2047a0_100,r1
    add	#1,r4
    jsr	@r1
    nop
    mov.l	@(4,r10),r2
    mov.l	@(12,r10),r1
    mov	r9,r5
    add	r1,r5
    mov.l	@(24,r10),r6
    shld	r8,r6
    mov.l	.LFUN_8c2047a0_104,r1
    mov	r9,r4
    add	r2,r4
    jsr	@r1
    nop
    mov.l	@(24,r10),r1
    shld	r8,r1
    cmp/eq	r1,r0
    bf	.LFUN_8c2047a0_c8
    mov.l	@(16,r10),r1
    mov	r1,r9
    add	#1,r9
    mov	#6,r2
    shld	r2,r9
    add	#1,r1
    mov.l	r1,@(16,r10)
    mov.l	@(4,r10),r1
    mov.l	.LFUN_8c2047a0_104,r2
    mov	r9,r4
    add	r1,r4
    mov	r11,r5
    mov	#64,r6
    jsr	@r2
    nop
    cmp/eq	#64,r0
    bt	.LFUN_8c2047a0_ce
.LFUN_8c2047a0_c8:
    mov	#-2,r0
    bra	.LFUN_8c2047a0_e2
    nop
.LFUN_8c2047a0_ce:
    mov	#0,r0
    bra	.LFUN_8c2047a0_e2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2047a0_e0:
    mov	#-6,r0
.LFUN_8c2047a0_e2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2047a0_f4:
    .long	FUN_8c2043e0
.LFUN_8c2047a0_f8:
    .long	FUN_8c204ec0
.LFUN_8c2047a0_fc:
    .long	FUN_8c2043a0
.LFUN_8c2047a0_100:
    .long	FUN_8c204480
.LFUN_8c2047a0_104:
    .long	_syBtFlWrite
    .balign 32
    .size FUN_8c2047a0,.-FUN_8c2047a0

    .section .text.FUN_8c2048c0,"ax",@progbits
    .align 5
    .global FUN_8c2048c0
    .type FUN_8c2048c0,@function
FUN_8c2048c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r1
    add	#2,r1
    mov.w	@r1,r1
    tst	r1,r1
    bf	.LFUN_8c2048c0_80
    mov.l	@(40,r4),r1
    add	#1,r1
    mov	#6,r2
    mov	r1,r10
    shld	r2,r10
    mov.l	@(12,r4),r9
    mov	r10,r8
    add	r9,r8
    mov.l	@(48,r4),r5
    mov.l	.LFUN_8c2048c0_94,r1
    mov	r8,r4
    add	#2,r4
    mov	#60,r6
    jsr	@r1
    nop
    mov	r10,r0
    mov.w	@(r0,r9),r1
    extu.w	r1,r1
    mov.l	.LFUN_8c2048c0_98,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c2048c0_5e
    mov.l	.LFUN_8c2048c0_9c,r1
    mov	#62,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r8,r1
    add	#62,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    extu.w	r0,r2
    cmp/eq	r2,r1
    bt	.LFUN_8c2048c0_5e
    mov	#-4,r0
    bra	.LFUN_8c2048c0_82
    nop
.LFUN_8c2048c0_5e:
    mov	#0,r0
    bra	.LFUN_8c2048c0_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2048c0_80:
    mov	#-6,r0
.LFUN_8c2048c0_82:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2048c0_94:
    .long	FUN_8c2043e0
.LFUN_8c2048c0_98:
    .long	0x0000ffff
.LFUN_8c2048c0_9c:
    .long	FUN_8c204ec0
    .size FUN_8c2048c0,.-FUN_8c2048c0

    .section .text.FUN_8c204960,"ax",@progbits
    .align 5
    .global FUN_8c204960
    .type FUN_8c204960,@function
FUN_8c204960:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.l	@(36,r8),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c204960_60
    mov	#1,r1
    cmp/gt	r1,r0
    bt	.LFUN_8c204960_20
    tst	r0,r0
    bt	.LFUN_8c204960_40
    bra	.LFUN_8c204960_a0
    nop
    nop
.LFUN_8c204960_20:
    cmp/eq	#2,r0
    bt	.LFUN_8c204960_80
    bra	.LFUN_8c204960_a0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204960_40:
    mov.l	.LFUN_8c204960_b0,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/eq	#-10,r0
    bf	.LFUN_8c204960_a2
    mov	#1,r1
    mov.l	r1,@(36,r8)
    mov	r1,r0
    bra	.LFUN_8c204960_a2
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204960_60:
    mov.l	.LFUN_8c204960_b4,r1
    mov.l	@(4,r8),r4
    jsr	@r1
    nop
    cmp/eq	#-1,r0
    bf	.LFUN_8c204960_72
    mov	#-3,r0
    bra	.LFUN_8c204960_a2
    nop
.LFUN_8c204960_72:
    mov	#2,r1
    mov.l	r1,@(36,r8)
    mov	#1,r0
    bra	.LFUN_8c204960_a2
    nop
    nop
    nop
.LFUN_8c204960_80:
    mov.l	.LFUN_8c204960_b8,r1
    mov	r8,r4
    jsr	@r1
    nop
    bra	.LFUN_8c204960_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c204960_a0:
    mov	#-2,r0
.LFUN_8c204960_a2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c204960_b0:
    .long	FUN_8c2047a0
.LFUN_8c204960_b4:
    .long	_syBtFlDeleteSct
.LFUN_8c204960_b8:
    .long	FUN_8c2046a0
    .balign 32
    .size FUN_8c204960,.-FUN_8c204960

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define vmsCrcTable _crctbl
#else
#define vmsCrcTable (_DAT_8c23cc9c + 18)
#endif

    .section .text.FUN_8c204ec0,"ax",@progbits
    .align 5
    .global FUN_8c204ec0
    .type FUN_8c204ec0,@function
FUN_8c204ec0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c204ec0_38,r0
    add	#-1,r4
    cmp/pz	r4
    bf	.LFUN_8c204ec0_2c
    mov.l	.LFUN_8c204ec0_3c,r7
.LFUN_8c204ec0_e:
    mov	r0,r3
    shll8	r3
    mov	r0,r2
    shlr8	r2
    mov.b	@r5+,r1
    extu.b	r1,r1
    xor	r1,r2
    mov	r2,r0
    add	r2,r0
    mov.w	@(r0,r7),r1
    xor	r1,r3
    extu.w	r3,r0
    add	#-1,r4
    cmp/pz	r4
    bt	.LFUN_8c204ec0_e
.LFUN_8c204ec0_2c:
    not	r0,r0
    extu.w	r0,r0
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c204ec0_38:
    .long	0x0000ffff
.LFUN_8c204ec0_3c:
    .long	vmsCrcTable
    .size FUN_8c204ec0,.-FUN_8c204ec0
#endif

#endif
