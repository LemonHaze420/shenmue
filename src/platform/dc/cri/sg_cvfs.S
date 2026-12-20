#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.sg_cvfs,"ax",@progbits
    .align 2
    .global _cvFsCallUsrErrFn
    .type _cvFsCallUsrErrFn,@function
// @verified - d
_cvFsCallUsrErrFn:
    mov.l	.Lsg_cvfs0,r3
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	@r3,r14
    tst	r14,r14
    bt	.Lsg_cvfs1
    mov.l	.Lsg_cvfs2,r1
    jsr	@r14
    mov.l	@r1,r4
.Lsg_cvfs1:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _cvFsCallUsrErrFn,.-_cvFsCallUsrErrFn

    .global _cvFsError
    .type _cvFsError,@function
// @verified - d
_cvFsError:
    add	#-4,r15
    mov	r4,r5
    mov.l	r4,@r15
    mov.l	.Lsg_cvfs2,r4
    mov	#0,r6
    bra	_cvFsCallUsrErrFn
    add	#4,r15
    .size _cvFsError,.-_cvFsError

    .global _cvFsInit
    .type _cvFsInit,@function
// @verified - d
_cvFsInit:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	.Lsg_cvfs3,r13
    sts.l	pr,@-r15
    mov.l	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs4
    mov.w	.Lsg_cvfs5,r5
    mov	#0,r14
    mov.l	.Lsg_cvfs6,r6
    add	r6,r5
    mov	r6,r4
.Lsg_cvfs7:
    mov.l	r14,@r4
    mov.l	r14,@(4,r4)
    add	#8,r4
    cmp/hs	r5,r4
    bf	.Lsg_cvfs7
    mov.w	.Lsg_cvfs8,r5
    mov.l	.Lsg_cvfs9,r6
    add	r6,r5
    mov	r6,r4
.Lsg_cvfs10:
    mov	r14,r0
    mov.b	r0,@(4,r4)
    add	#16,r4
    cmp/hs	r5,r4
    bf	.Lsg_cvfs10
    mov.l	.Lsg_cvfs11,r2
    mov	#9,r6
    mov.l	.Lsg_cvfs12,r4
    jsr	@r2
    mov	#0,r5
    mov.l	.Lsg_cvfs12,r3
    mov.b	r14,@r3
.Lsg_cvfs4:
    mov.l	@r13,r2
    add	#1,r2
    mov.l	r2,@r13
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsInit,.-_cvFsInit

    .global _cvFsFinish
    .type _cvFsFinish,@function
// @verified - d
_cvFsFinish:
    mov.l	r14,@-r15
    mov.l	.Lsg_cvfs3,r4
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    sts.l	pr,@-r15
    mov.l	@r4,r3
    add	#-1,r3
    mov	r3,r2
    tst	r2,r2
    bf.s	.Lsg_cvfs13
    mov.l	r3,@r4
    mov.w	.Lsg_cvfs5,r10
    mov	#0,r14
    mov.l	.Lsg_cvfs6,r5
    add	r5,r10
    mov	r5,r11
    mov	r5,r4
    mov	r5,r13
    mov	r5,r12
.Lsg_cvfs14:
    mov.l	@r11,r3
    tst	r3,r3
    bt	.Lsg_cvfs15
    mov.l	@r12,r3
    mov.l	@(20,r3),r2
    jsr	@r2
    mov.l	@(4,r12),r4
.Lsg_cvfs15:
    add	#8,r11
    mov.l	r14,@r13
    mov.l	r14,@(4,r13)
    cmp/hs	r10,r11
    add	#8,r13
    bf.s	.Lsg_cvfs14
    add	#8,r12
    mov.w	.Lsg_cvfs8,r5
    mov.l	.Lsg_cvfs9,r6
    add	r6,r5
    mov	r6,r4
.Lsg_cvfs16:
    mov	r14,r0
    mov.b	r0,@(4,r4)
    add	#16,r4
    cmp/hs	r5,r4
    bf	.Lsg_cvfs16
    mov.l	.Lsg_cvfs11,r2
    mov	#9,r6
    mov.l	.Lsg_cvfs12,r4
    jsr	@r2
    mov	#0,r5
    mov.l	.Lsg_cvfs12,r3
    mov.b	r14,@r3
.Lsg_cvfs13:
    lds.l	@r15+,pr
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsFinish,.-_cvFsFinish

    .global _cvFsAddDev
    .type _cvFsAddDev,@function
// @verified - d
_cvFsAddDev:
    mov.l	r14,@-r15
    tst	r4,r4
    sts.l	pr,@-r15
    bf	.Lsg_cvfs17
    mov.l	.Lsg_cvfs18,r4
    bra	.Lsg_cvfs19
    nop
.Lsg_cvfs17:
    tst	r5,r5
    bf	.Lsg_cvfs20
    mov.l	.Lsg_cvfs21,r4
.Lsg_cvfs19:
    lds.l	@r15+,pr
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs5:
    .word	0x0100
.Lsg_cvfs8:
    .word	0x0200
.Lsg_cvfs0:
    .long	.Lsg_cvfs_DSG+4
.Lsg_cvfs2:
    .long	.Lsg_cvfs_DSG+8
.Lsg_cvfs3:
    .long	.Lsg_cvfs_DSG+12
.Lsg_cvfs6:
    .long	.Lsg_cvfs_BSG
.Lsg_cvfs9:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs12:
    .long	.Lsg_cvfs_BSG+768
.Lsg_cvfs11:
    .long	_memset
.Lsg_cvfs18:
    .long	.Lsg_cvfs_CSG
.Lsg_cvfs21:
    .long	.Lsg_cvfs_CSG+36
.Lsg_cvfs20:
    bsr	sg_cvfs_extra0
    nop
    mov	r0,r14
    mov.l	@(4,r14),r2
    tst	r2,r2
    bt	.Lsg_cvfs22
    lds.l	@r15+,pr
    mov.l	.Lsg_cvfs23,r4
    mov	#0,r5
    mov.l	@(4,r14),r3
    jmp	@r3
    mov.l	@r15+,r14
.Lsg_cvfs22:
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _cvFsAddDev,.-_cvFsAddDev

    .type sg_cvfs_extra0,@function
// @verified - d
sg_cvfs_extra0:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	r5,@r15
    mov	r4,r14
    bsr	sg_cvfs_extra2
    mov	r14,r4
    mov.l	@r15,r13
    jsr	@r13
    nop
    mov	r0,r13
    bsr	sg_cvfs_extra1
    mov	r14,r4
    tst	r0,r0
    bf	.Lsg_cvfs24
    mov.l	.Lsg_cvfs25,r5
    mov	#32,r6
    mov	#0,r4
.Lsg_cvfs26:
    mov	r4,r3
    shll2	r3
    shll2	r3
    add	r5,r3
    mov.b	@(4,r3),r0
    tst	r0,r0
    bt	.Lsg_cvfs27
    add	#1,r4
    cmp/ge	r6,r4
    bf	.Lsg_cvfs26
.Lsg_cvfs27:
    mov	r4,r0
    cmp/eq	#32,r0
    bt	.Lsg_cvfs24
    shll2	r4
    mov.l	.Lsg_cvfs28,r3
    shll2	r4
    add	r5,r4
    mov.l	r4,@r15
    mov.l	r13,@r4
    jsr	@r3
    mov	r14,r4
    mov.l	@r15,r4
    mov	r0,r6
    mov.l	.Lsg_cvfs29,r3
    add	#1,r6
    mov	r14,r5
    jsr	@r3
    add	#4,r4
.Lsg_cvfs24:
    mov	r13,r0
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size sg_cvfs_extra0,.-sg_cvfs_extra0

    .type sg_cvfs_extra1,@function
// @verified - d
sg_cvfs_extra1:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    sts.l	pr,@-r15
    mov.l	.Lsg_cvfs28,r3
    jsr	@r3
    mov	r4,r12
    mov.w	.Lsg_cvfs30,r11
    mov	r0,r10
    mov.l	.Lsg_cvfs25,r5
    mov.l	.Lsg_cvfs31,r9
    add	r5,r11
    mov	r5,r14
    cmp/hs	r11,r14
    mov	r5,r4
    bt.s	.Lsg_cvfs32
    mov	r5,r13
.Lsg_cvfs33:
    mov	r14,r5
    add	#4,r5
    mov	r10,r6
    jsr	@r9
    mov	r12,r4
    tst	r0,r0
    bf	.Lsg_cvfs34
    bra	.Lsg_cvfs35
    mov.l	@r13,r0
.Lsg_cvfs34:
    add	#16,r14
    cmp/hs	r11,r14
    bf.s	.Lsg_cvfs33
    add	#16,r13
.Lsg_cvfs32:
    mov	#0,r0
.Lsg_cvfs35:
    lds.l	@r15+,pr
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lsg_cvfs30:
    .word	0x0200
    .word	0x0000
.Lsg_cvfs23:
    .long	_cvFsCallUsrErrFn
.Lsg_cvfs25:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs28:
    .long	_strlen
.Lsg_cvfs29:
    .long	_memcpy
.Lsg_cvfs31:
    .long	_strncmp
    .size sg_cvfs_extra1,.-sg_cvfs_extra1

    .type sg_cvfs_extra2,@function
// @verified - d
sg_cvfs_extra2:
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lsg_cvfs36,r3
    jsr	@r3
    mov.l	r4,@r15
    mov.l	@r15,r7
    mov	r0,r6
    mov	#0,r5
    mov	r7,r4
    mov	r7,r13
    mov	r6,r7
    add	#1,r7
    cmp/pl	r7
    bf.s	.Lsg_cvfs37
    mov	#97,r0
.Lsg_cvfs38:
    mov.b	@r13+,r6
    cmp/ge	r0,r6
    bf	.Lsg_cvfs39
    mov	#122,r2
    cmp/gt	r2,r6
    bt	.Lsg_cvfs39
    mov.b	@r4,r1
    add	#-32,r1
    mov.b	r1,@r4
.Lsg_cvfs39:
    add	#1,r5
    cmp/ge	r7,r5
    bf.s	.Lsg_cvfs38
    add	#1,r4
.Lsg_cvfs37:
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r13
    .size sg_cvfs_extra2,.-sg_cvfs_extra2

    .global _cvFsDelDev
    .type _cvFsDelDev,@function
// @verified - d
_cvFsDelDev:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov	r4,r12
    mov.l	r11,@-r15
    tst	r12,r12
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    bf	.Lsg_cvfs40
    lds.l	@r15+,pr
    mov.l	.Lsg_cvfs41,r4
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs40:
    mov.l	.Lsg_cvfs36,r3
    jsr	@r3
    mov	r12,r4
    mov.w	.Lsg_cvfs42,r10
    mov	r0,r9
    mov.l	.Lsg_cvfs43,r5
    mov.l	.Lsg_cvfs44,r8
    add	r5,r10
    mov	r5,r14
    cmp/hs	r10,r14
    mov	r5,r13
    mov	r5,r4
    bt.s	.Lsg_cvfs45
    mov	#0,r11
.Lsg_cvfs46:
    mov	r14,r5
    add	#4,r5
    mov	r9,r6
    jsr	@r8
    mov	r12,r4
    tst	r0,r0
    bf	.Lsg_cvfs47
    mov	r11,r0
    bra	.Lsg_cvfs45
    mov.b	r0,@(4,r13)
.Lsg_cvfs47:
    add	#16,r14
    cmp/hs	r10,r14
    bf.s	.Lsg_cvfs46
    add	#16,r13
.Lsg_cvfs45:
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsDelDev,.-_cvFsDelDev

    .global _cvFsSetDefDev
    .type _cvFsSetDefDev,@function
// @verified - d
_cvFsSetDefDev:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf	.Lsg_cvfs48
    lds.l	@r15+,pr
    mov.l	.Lsg_cvfs49,r4
    mov.l	@r15+,r13
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs48:
    mov.l	.Lsg_cvfs36,r3
    jsr	@r3
    mov	r14,r4
    mov	r0,r13
    cmp/pl	r13
    bt	.Lsg_cvfs50
    mov.l	.Lsg_cvfs51,r3
    mov	#0,r2
    bra	.Lsg_cvfs52
    mov.b	r2,@r3
.Lsg_cvfs50:
    bsr	sg_cvfs_extra2
    mov	r14,r4
    mov	r13,r5
    bsr	sg_cvfs_extra3
    mov	r14,r4
    cmp/eq	#1,r0
    bf	.Lsg_cvfs53
    lds.l	@r15+,pr
    mov	r13,r6
    mov.l	.Lsg_cvfs54,r2
    mov.l	.Lsg_cvfs51,r4
    add	#1,r6
    mov.l	@r15+,r13
    mov	r14,r5
    jmp	@r2
    mov.l	@r15+,r14
.Lsg_cvfs42:
    .word	0x0200
    .word	0x0000
.Lsg_cvfs36:
    .long	_strlen
.Lsg_cvfs41:
    .long	.Lsg_cvfs_CSG+72
.Lsg_cvfs43:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs44:
    .long	_strncmp
.Lsg_cvfs49:
    .long	.Lsg_cvfs_CSG+108
.Lsg_cvfs51:
    .long	.Lsg_cvfs_BSG+768
.Lsg_cvfs54:
    .long	_memcpy
.Lsg_cvfs53:
    lds.l	@r15+,pr
    mov.l	.Lsg_cvfs55,r4
    mov.l	@r15+,r13
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs52:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsSetDefDev,.-_cvFsSetDefDev

    .type sg_cvfs_extra3,@function
// @verified - d
sg_cvfs_extra3:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	r4,@(4,r15)
    mov.w	.Lsg_cvfs56,r13
    mov.l	.Lsg_cvfs57,r4
    mov.l	.Lsg_cvfs58,r12
    add	r4,r13
    mov	r4,r14
    cmp/hs	r13,r14
    bt.s	.Lsg_cvfs59
    mov.l	r5,@r15
.Lsg_cvfs60:
    mov	r14,r5
    mov.l	@r15,r6
    add	#4,r5
    jsr	@r12
    mov.l	@(4,r15),r4
    tst	r0,r0
    bf	.Lsg_cvfs61
    bra	.Lsg_cvfs62
    mov	#1,r0
.Lsg_cvfs61:
    add	#16,r14
    cmp/hs	r13,r14
    bf	.Lsg_cvfs60
.Lsg_cvfs59:
    mov	#0,r0
.Lsg_cvfs62:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size sg_cvfs_extra3,.-sg_cvfs_extra3

    .global _cvFsGetDefDev
    .type _cvFsGetDefDev,@function
// @verified - d
_cvFsGetDefDev:
    mov.l	.Lsg_cvfs63,r0
    rts
    nop
    .size _cvFsGetDefDev,.-_cvFsGetDefDev

    .global _cvFsOpen
    .type _cvFsOpen,@function
// @verified - d
_cvFsOpen:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-80,r15
    tst	r4,r4
    mov.l	r5,@(4,r15)
    bt.s	.Lsg_cvfs64
    mov.l	r6,@r15
    mov	r15,r12
    mov	r15,r13
    add	#44,r12
    mov	r4,r6
    mov	r12,r5
    add	#8,r13
    bsr	sg_cvfs_extra6
    mov	r13,r4
    mov.b	@r12,r3
    tst	r3,r3
    bf	.Lsg_cvfs65
.Lsg_cvfs64:
    mov.l	.Lsg_cvfs66,r4
    bra	.Lsg_cvfs67
    nop
.Lsg_cvfs65:
    mov.b	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs68
    bsr	sg_cvfs_extra7
    mov	r13,r4
    mov.b	@r13,r2
    tst	r2,r2
    bf	.Lsg_cvfs68
    mov.l	.Lsg_cvfs69,r4
    bra	.Lsg_cvfs70
    nop
.Lsg_cvfs68:
    bsr	sg_cvfs_extra4
    nop
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs71
    mov.l	.Lsg_cvfs72,r4
.Lsg_cvfs67:
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs73
    nop
.Lsg_cvfs71:
    bsr	sg_cvfs_extra1
    mov	r13,r4
    mov	r0,r2
    tst	r2,r2
    bf.s	.Lsg_cvfs74
    mov.l	r0,@r14
    bsr	sg_cvfs_extra5
    mov	r14,r4
    mov.l	.Lsg_cvfs75,r4
.Lsg_cvfs70:
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs73
    nop
.Lsg_cvfs74:
    mov.l	@r14,r3
    mov.l	@(16,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs76
    mov.l	@r14,r2
    mov.l	@(4,r15),r5
    mov.l	@r15,r6
    mov.l	@(16,r2),r3
    jsr	@r3
    mov	r12,r4
    bra	.Lsg_cvfs77
    mov.l	r0,@(4,r14)
.Lsg_cvfs56:
    .word	0x0200
    .word	0x0000
.Lsg_cvfs55:
    .long	.Lsg_cvfs_CSG+148
.Lsg_cvfs57:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs58:
    .long	_strncmp
.Lsg_cvfs63:
    .long	.Lsg_cvfs_BSG+768
.Lsg_cvfs66:
    .long	.Lsg_cvfs_CSG+188
.Lsg_cvfs69:
    .long	.Lsg_cvfs_CSG+220
.Lsg_cvfs72:
    .long	.Lsg_cvfs_CSG+252
.Lsg_cvfs75:
    .long	.Lsg_cvfs_CSG+288
.Lsg_cvfs76:
    mov.l	.Lsg_cvfs78,r4
    bra	.Lsg_cvfs70
    nop
.Lsg_cvfs77:
    mov.l	@(4,r14),r2
    tst	r2,r2
    bf	.Lsg_cvfs79
    bsr	sg_cvfs_extra5
    mov	r14,r4
    mov.l	.Lsg_cvfs80,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs73:
    bra	.Lsg_cvfs81
    mov	#0,r0
.Lsg_cvfs79:
    mov	r14,r0
.Lsg_cvfs81:
    add	#80,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsOpen,.-_cvFsOpen

    .type sg_cvfs_extra4,@function
// @verified - d
sg_cvfs_extra4:
    mov.l	.Lsg_cvfs82,r5
    mov	#32,r6
    mov	#0,r4
.Lsg_cvfs83:
    mov	r4,r3
    shll2	r3
    shll	r3
    add	r5,r3
    mov.l	@(4,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs84
    add	#1,r4
    cmp/ge	r6,r4
    bf	.Lsg_cvfs83
.Lsg_cvfs84:
    mov	r4,r0
    cmp/eq	#32,r0
    bf	.Lsg_cvfs85
    rts
    mov	#0,r0
.Lsg_cvfs85:
    shll2	r0
    shll	r0
    add	r5,r0
    rts
    nop
    .size sg_cvfs_extra4,.-sg_cvfs_extra4

    .type sg_cvfs_extra5,@function
// @verified - d
sg_cvfs_extra5:
    mov	#0,r5
    mov.l	r5,@(4,r4)
    rts
    mov.l	r5,@r4
    .size sg_cvfs_extra5,.-sg_cvfs_extra5

    .type sg_cvfs_extra6,@function
// @verified - d
sg_cvfs_extra6:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    mov	#0,r13
    mov.l	r12,@-r15
    mov	r13,r4
    sts.l	pr,@-r15
    mov.w	.Lsg_cvfs86,r7
    mov	r5,r12
.Lsg_cvfs87:
    mov	r4,r0
    mov.b	@(r0,r6),r0
    cmp/eq	#58,r0
    bt.s	.Lsg_cvfs88
    mov	r0,r5
    tst	r5,r5
    bt	.Lsg_cvfs88
    mov	r4,r0
    add	#1,r4
    mov.b	@(r0,r6),r3
    cmp/ge	r7,r4
    bf.s	.Lsg_cvfs87
    mov.b	r3,@(r0,r14)
.Lsg_cvfs88:
    mov	r4,r0
    mov.b	@(r0,r6),r3
    mov	r4,r5
    tst	r3,r3
    bf.s	.Lsg_cvfs89
    add	r14,r5
    mov.l	.Lsg_cvfs90,r2
    mov.b	r13,@r5
    jsr	@r2
    mov	r14,r4
    mov.l	.Lsg_cvfs91,r3
    mov	r0,r6
    mov	r14,r5
    add	#1,r6
    jsr	@r3
    mov	r12,r4
    bra	.Lsg_cvfs92
    mov.b	r13,@r14
.Lsg_cvfs89:
    add	#1,r4
    mov.b	r13,@r5
    mov	r4,r5
    cmp/ge	r7,r5
    bt	.Lsg_cvfs93
.Lsg_cvfs94:
    mov	r5,r0
    mov.b	@(r0,r6),r0
    cmp/eq	#58,r0
    bt.s	.Lsg_cvfs93
    mov	r0,r1
    tst	r1,r1
    bt	.Lsg_cvfs93
    mov	r5,r0
    mov	r5,r3
    mov.b	@(r0,r6),r2
    sub	r4,r3
    add	#1,r5
    add	r12,r3
    cmp/ge	r7,r5
    mov.b	r2,@r3
    bf	.Lsg_cvfs94
.Lsg_cvfs93:
    sub	r4,r5
    mov	r14,r4
    add	r12,r5
    mov.b	r13,@r5
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    bra	sg_cvfs_extra2
    mov.l	@r15+,r14
.Lsg_cvfs92:
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lsg_cvfs86:
    .word	0x0129
    .word	0x0000
.Lsg_cvfs78:
    .long	.Lsg_cvfs_CSG+320
.Lsg_cvfs80:
    .long	.Lsg_cvfs_CSG+344
.Lsg_cvfs82:
    .long	.Lsg_cvfs_BSG
.Lsg_cvfs90:
    .long	_strlen
.Lsg_cvfs91:
    .long	_memcpy
    .size sg_cvfs_extra6,.-sg_cvfs_extra6

    .type sg_cvfs_extra7,@function
// @verified - d
sg_cvfs_extra7:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Lsg_cvfs95,r3
    mov.l	.Lsg_cvfs96,r14
    mov.l	r4,@r15
    jsr	@r3
    mov	r14,r4
    mov.l	r0,@(4,r15)
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs97
    mov.l	@r15,r1
    mov	#0,r3
    mov.b	r3,@r1
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
.Lsg_cvfs97:
    mov.l	@r15,r4
    mov	r0,r6
    mov	r14,r5
    add	#1,r6
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	.Lsg_cvfs98,r3
    jmp	@r3
    mov.l	@r15+,r14
    .size sg_cvfs_extra7,.-sg_cvfs_extra7

    .type sg_cvfs_extra8,@function
// @verified - d
sg_cvfs_extra8:
    add	#8,r15
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size sg_cvfs_extra8,.-sg_cvfs_extra8

    .global _cvFsClose
    .type _cvFsClose,@function
// @verified - d
_cvFsClose:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    tst	r14,r14
    bf	.Lsg_cvfs99
    lds.l	@r15+,pr
    mov.l	.Lsg_cvfs100,r4
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs99:
    mov.l	@r14,r3
    mov.l	@(20,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs101
    mov.l	@r14,r2
    mov.l	@(20,r2),r3
    jsr	@r3
    mov.l	@(4,r14),r4
    lds.l	@r15+,pr
    mov	r14,r4
    bra	sg_cvfs_extra5
    mov.l	@r15+,r14
.Lsg_cvfs101:
    lds.l	@r15+,pr
    mov.l	.Lsg_cvfs102,r4
    bra	_cvFsError
    mov.l	@r15+,r14
    .size _cvFsClose,.-_cvFsClose

    .global _cvFsTell
    .type _cvFsTell,@function
// @verified - d
_cvFsTell:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf	.Lsg_cvfs103
    mov.l	.Lsg_cvfs104,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs105
    mov	#0,r0
.Lsg_cvfs103:
    mov.l	@r14,r3
    mov.l	@(28,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs106
    mov.l	@r14,r13
    mov.l	@(28,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs107
    mov	r0,r13
.Lsg_cvfs106:
    mov.l	.Lsg_cvfs108,r4
    bsr	_cvFsError
    mov	#0,r13
.Lsg_cvfs107:
    mov	r13,r0
.Lsg_cvfs105:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsTell,.-_cvFsTell

    .global _cvFsSeek
    .type _cvFsSeek,@function
// @verified - d
_cvFsSeek:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf	.Lsg_cvfs109
    mov.l	.Lsg_cvfs110,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs111
    mov	#0,r0
.Lsg_cvfs109:
    mov.l	@r14,r3
    mov.l	@(24,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs112
    mov.l	@r14,r13
    mov.l	@(24,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs113
    mov	r0,r13
.Lsg_cvfs112:
    mov.l	.Lsg_cvfs114,r4
    bsr	_cvFsError
    mov	#0,r13
.Lsg_cvfs113:
    mov	r13,r0
.Lsg_cvfs111:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsSeek,.-_cvFsSeek

    .global _cvFsReqRd
    .type _cvFsReqRd,@function
// @verified - d
_cvFsReqRd:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf	.Lsg_cvfs115
    mov.l	.Lsg_cvfs116,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs117
    mov	#0,r0
.Lsg_cvfs115:
    mov.l	@r14,r3
    mov.l	@(32,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs118
    mov.l	@r14,r13
    mov.l	@(32,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs119
    mov	r0,r13
.Lsg_cvfs118:
    mov.l	.Lsg_cvfs120,r4
    bsr	_cvFsError
    mov	#0,r13
.Lsg_cvfs119:
    mov	r13,r0
.Lsg_cvfs117:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsReqRd,.-_cvFsReqRd

    .global _cvFsReqWr
    .type _cvFsReqWr,@function
// @verified - d
_cvFsReqWr:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    tst	r14,r14
    bf	.Lsg_cvfs121
    mov.l	.Lsg_cvfs122,r4
    bsr	_cvFsError
    nop
    lds.l	@r15+,pr
    mov	#0,r0
    rts
    mov.l	@r15+,r14
.Lsg_cvfs121:
    mov.l	@r14,r3
    mov.l	@(36,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs123
    mov.l	@r14,r2
    mov.l	@(36,r2),r3
    jsr	@r3
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs124
    mov	r0,r4
.Lsg_cvfs123:
    mov.l	.Lsg_cvfs125,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs124:
    mov	r4,r0
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _cvFsReqWr,.-_cvFsReqWr

    .global _cvFsStopTr
    .type _cvFsStopTr,@function
// @verified - d
_cvFsStopTr:
    mov.l	r14,@-r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lsg_cvfs126
    mov.l	.Lsg_cvfs127,r4
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs126:
    mov.l	@r14,r3
    mov.l	@(40,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs128
    mov.l	@r14,r2
    mov.l	@(4,r14),r4
    mov.l	@(40,r2),r3
    jmp	@r3
    mov.l	@r15+,r14
.Lsg_cvfs128:
    mov.l	.Lsg_cvfs129,r4
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs96:
    .long	.Lsg_cvfs_BSG+768
.Lsg_cvfs95:
    .long	_strlen
.Lsg_cvfs98:
    .long	_memcpy
.Lsg_cvfs100:
    .long	.Lsg_cvfs_CSG+368
.Lsg_cvfs102:
    .long	.Lsg_cvfs_CSG+396
.Lsg_cvfs104:
    .long	.Lsg_cvfs_CSG+420
.Lsg_cvfs108:
    .long	.Lsg_cvfs_CSG+448
.Lsg_cvfs110:
    .long	.Lsg_cvfs_CSG+472
.Lsg_cvfs114:
    .long	.Lsg_cvfs_CSG+500
.Lsg_cvfs116:
    .long	.Lsg_cvfs_CSG+524
.Lsg_cvfs120:
    .long	.Lsg_cvfs_CSG+552
.Lsg_cvfs122:
    .long	.Lsg_cvfs_CSG+576
.Lsg_cvfs125:
    .long	.Lsg_cvfs_CSG+604
.Lsg_cvfs127:
    .long	.Lsg_cvfs_CSG+628
.Lsg_cvfs129:
    .long	.Lsg_cvfs_CSG+656
    .size _cvFsStopTr,.-_cvFsStopTr

    .global _cvFsExecServer
    .type _cvFsExecServer,@function
// @verified - d
_cvFsExecServer:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.w	.Lsg_cvfs130,r12
    mov.l	.Lsg_cvfs131,r4
    sts.l	pr,@-r15
    add	r4,r12
    mov	r4,r14
.Lsg_cvfs132:
    mov.l	@r14,r13
    tst	r13,r13
    bt	.Lsg_cvfs133
    mov.l	@r13,r2
    tst	r2,r2
    bt	.Lsg_cvfs133
    mov.l	@r13,r3
    jsr	@r3
    nop
.Lsg_cvfs133:
    add	#16,r14
    cmp/hs	r12,r14
    bf	.Lsg_cvfs132
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsExecServer,.-_cvFsExecServer

    .global _cvFsGetStat
    .type _cvFsGetStat,@function
// @verified - d
_cvFsGetStat:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf.s	.Lsg_cvfs134
    mov	#3,r13
    mov.l	.Lsg_cvfs135,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs136
    mov	#3,r0
.Lsg_cvfs134:
    mov.l	@r14,r3
    mov.l	@(44,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs137
    mov.l	@r14,r13
    mov.l	@(44,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs138
    mov	r0,r13
.Lsg_cvfs137:
    mov.l	.Lsg_cvfs139,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs138:
    mov	r13,r0
.Lsg_cvfs136:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsGetStat,.-_cvFsGetStat

    .global _cvFsGetFileSize
    .type _cvFsGetFileSize,@function
// @verified - d
_cvFsGetFileSize:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-72,r15
    tst	r4,r4
    bt	.Lsg_cvfs140
    mov	r15,r14
    mov	r15,r13
    mov	r13,r5
    mov	r4,r6
    add	#36,r14
    bsr	sg_cvfs_extra6
    mov	r14,r4
    mov.b	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs141
.Lsg_cvfs140:
    mov.l	.Lsg_cvfs142,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs143
    nop
.Lsg_cvfs141:
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs144
    bsr	sg_cvfs_extra7
    mov	r14,r4
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs144
    mov.l	.Lsg_cvfs145,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs143
    nop
.Lsg_cvfs144:
    bsr	sg_cvfs_extra1
    mov	r14,r4
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs146
    mov.l	.Lsg_cvfs147,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs143
    nop
.Lsg_cvfs146:
    mov.l	@(8,r14),r3
    tst	r3,r3
    bt	.Lsg_cvfs148
    mov.l	@(8,r14),r3
    jsr	@r3
    mov	r13,r4
    bra	.Lsg_cvfs149
    mov	r0,r4
.Lsg_cvfs130:
    .word	0x0200
.Lsg_cvfs131:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs135:
    .long	.Lsg_cvfs_CSG+684
.Lsg_cvfs139:
    .long	.Lsg_cvfs_CSG+712
.Lsg_cvfs142:
    .long	.Lsg_cvfs_CSG+740
.Lsg_cvfs145:
    .long	.Lsg_cvfs_CSG+780
.Lsg_cvfs147:
    .long	.Lsg_cvfs_CSG+820
.Lsg_cvfs148:
    mov.l	.Lsg_cvfs150,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs143:
    bra	.Lsg_cvfs151
    mov	#0,r0
.Lsg_cvfs149:
    mov	r4,r0
.Lsg_cvfs151:
    add	#72,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsGetFileSize,.-_cvFsGetFileSize

    .global _cvFsGetFileSizeEx
    .type _cvFsGetFileSizeEx,@function
// @verified - d
_cvFsGetFileSizeEx:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-76,r15
    tst	r4,r4
    bt.s	.Lsg_cvfs152
    mov.l	r5,@r15
    mov	r15,r13
    mov	r15,r14
    add	#4,r13
    mov	r4,r6
    mov	r13,r5
    add	#40,r14
    bsr	sg_cvfs_extra6
    mov	r14,r4
    mov.b	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs153
.Lsg_cvfs152:
    mov.l	.Lsg_cvfs154,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs155
    nop
.Lsg_cvfs153:
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs156
    bsr	sg_cvfs_extra7
    mov	r14,r4
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs156
    mov.l	.Lsg_cvfs157,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs155
    nop
.Lsg_cvfs156:
    bsr	sg_cvfs_extra1
    mov	r14,r4
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs158
    mov.l	.Lsg_cvfs159,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs155
    nop
.Lsg_cvfs158:
    mov	#92,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Lsg_cvfs160
    mov.l	@r15,r5
    mov.l	@(r0,r14),r3
    jsr	@r3
    mov	r13,r4
    bra	.Lsg_cvfs161
    mov	r0,r4
.Lsg_cvfs160:
    mov.l	.Lsg_cvfs150,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs155:
    bra	.Lsg_cvfs162
    mov	#0,r0
.Lsg_cvfs161:
    mov	r4,r0
.Lsg_cvfs162:
    add	#76,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsGetFileSizeEx,.-_cvFsGetFileSizeEx

    .global _cvFsGetFreeSize
    .type _cvFsGetFreeSize,@function
// @verified - d
_cvFsGetFreeSize:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-36,r15
    mov	r4,r14
    tst	r14,r14
    bt.s	.Lsg_cvfs163
    mov	r15,r12
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs164
.Lsg_cvfs163:
    bsr	sg_cvfs_extra7
    mov	r12,r4
    mov.b	@r12,r3
    tst	r3,r3
    bt	.Lsg_cvfs165
    bra	.Lsg_cvfs166
    nop
.Lsg_cvfs164:
    mov.l	.Lsg_cvfs167,r2
    jsr	@r2
    mov	r14,r4
    mov.l	.Lsg_cvfs168,r3
    mov	r0,r6
    mov	r14,r5
    add	#1,r6
    jsr	@r3
    mov	r12,r4
.Lsg_cvfs166:
    mov.l	.Lsg_cvfs167,r2
    jsr	@r2
    mov	r12,r4
    mov	r0,r10
    cmp/pl	r10
    bt	.Lsg_cvfs169
.Lsg_cvfs165:
    mov.l	.Lsg_cvfs170,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs171
    nop
    .word	0x0000
.Lsg_cvfs150:
    .long	.Lsg_cvfs_CSG+856
.Lsg_cvfs154:
    .long	.Lsg_cvfs_CSG+740
.Lsg_cvfs157:
    .long	.Lsg_cvfs_CSG+780
.Lsg_cvfs159:
    .long	.Lsg_cvfs_CSG+820
.Lsg_cvfs167:
    .long	_strlen
.Lsg_cvfs168:
    .long	_memcpy
.Lsg_cvfs170:
    .long	.Lsg_cvfs_CSG+888
.Lsg_cvfs169:
    mov.w	.Lsg_cvfs172,r9
    mov.l	.Lsg_cvfs173,r5
    add	r5,r9
    mov	r5,r14
    cmp/hs	r9,r14
    mov	r5,r4
    bt.s	.Lsg_cvfs174
    mov	r5,r13
.Lsg_cvfs175:
    mov	r14,r5
    mov.l	.Lsg_cvfs176,r11
    add	#4,r5
    mov	r10,r6
    jsr	@r11
    mov	r12,r4
    tst	r0,r0
    bf	.Lsg_cvfs177
    mov.l	@r13,r11
    tst	r11,r11
    bt	.Lsg_cvfs178
    mov.l	@(12,r11),r3
    tst	r3,r3
    bt	.Lsg_cvfs177
    mov.l	@(12,r11),r8
    jsr	@r8
    nop
    bra	.Lsg_cvfs177
    mov	r0,r8
.Lsg_cvfs178:
    mov.l	.Lsg_cvfs179,r14
    bsr	_cvFsError
    mov	r14,r4
.Lsg_cvfs171:
    bra	.Lsg_cvfs180
    mov	#0,r0
.Lsg_cvfs177:
    add	#16,r14
    cmp/hs	r9,r14
    bf.s	.Lsg_cvfs175
    add	#16,r13
.Lsg_cvfs174:
    mov	r8,r0
.Lsg_cvfs180:
    add	#36,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsGetFreeSize,.-_cvFsGetFreeSize

    .global _cvFsGetSctLen
    .type _cvFsGetSctLen,@function
// @verified - d
_cvFsGetSctLen:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf.s	.Lsg_cvfs181
    mov	#0,r13
    mov.l	.Lsg_cvfs182,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs183
    mov	#0,r0
.Lsg_cvfs181:
    mov.l	@r14,r3
    mov.l	@(48,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs184
    mov.l	@r14,r13
    mov.l	@(48,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs185
    mov	r0,r13
.Lsg_cvfs184:
    mov.l	.Lsg_cvfs186,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs185:
    mov	r13,r0
.Lsg_cvfs183:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsGetSctLen,.-_cvFsGetSctLen

    .global _cvFsSetSctLen
    .type _cvFsSetSctLen,@function
// @verified - d
_cvFsSetSctLen:
    mov.l	r14,@-r15
    mov	r4,r14
    tst	r14,r14
    bf	.Lsg_cvfs187
    mov.l	.Lsg_cvfs188,r4
    bra	_cvFsError
    mov.l	@r15+,r14
.Lsg_cvfs187:
    mov.l	@r14,r3
    mov.l	@(52,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs189
    mov.l	@r14,r2
    mov.l	@(4,r14),r4
    mov.l	@(52,r2),r3
    jmp	@r3
    mov.l	@r15+,r14
.Lsg_cvfs189:
    mov.l	.Lsg_cvfs190,r4
    bra	_cvFsError
    mov.l	@r15+,r14
    .size _cvFsSetSctLen,.-_cvFsSetSctLen

    .global _cvFsGetNumTr
    .type _cvFsGetNumTr,@function
// @verified - d
_cvFsGetNumTr:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf.s	.Lsg_cvfs191
    mov	#0,r13
    mov.l	.Lsg_cvfs192,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs193
    mov	#0,r0
.Lsg_cvfs191:
    mov.l	@r14,r3
    mov.l	@(56,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs194
    mov.l	@r14,r13
    mov.l	@(56,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs195
    mov	r0,r13
.Lsg_cvfs172:
    .word	0x0200
    .word	0x0000
.Lsg_cvfs173:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs176:
    .long	_strncmp
.Lsg_cvfs179:
    .long	.Lsg_cvfs_CSG+924
.Lsg_cvfs182:
    .long	.Lsg_cvfs_CSG+956
.Lsg_cvfs186:
    .long	.Lsg_cvfs_CSG+988
.Lsg_cvfs188:
    .long	.Lsg_cvfs_CSG+1016
.Lsg_cvfs190:
    .long	.Lsg_cvfs_CSG+1048
.Lsg_cvfs192:
    .long	.Lsg_cvfs_CSG+1076
.Lsg_cvfs194:
    mov.l	.Lsg_cvfs196,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs195:
    mov	r13,r0
.Lsg_cvfs193:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsGetNumTr,.-_cvFsGetNumTr

    .global _cvFsChangeDir
    .type _cvFsChangeDir,@function
// @verified - d
_cvFsChangeDir:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-72,r15
    tst	r4,r4
    bt	.Lsg_cvfs197
    mov	r15,r14
    mov	r15,r13
    mov	r13,r5
    mov	r4,r6
    add	#36,r14
    bsr	sg_cvfs_extra6
    mov	r14,r4
    mov.b	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs198
.Lsg_cvfs197:
    mov.l	.Lsg_cvfs199,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs200
    nop
.Lsg_cvfs198:
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs201
    bsr	sg_cvfs_extra7
    mov	r14,r4
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs201
    mov.l	.Lsg_cvfs202,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs200
    nop
.Lsg_cvfs201:
    bsr	sg_cvfs_extra1
    mov	r14,r4
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs203
    mov.l	.Lsg_cvfs204,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs200
    nop
.Lsg_cvfs203:
    mov.l	@(60,r14),r3
    tst	r3,r3
    bt	.Lsg_cvfs205
    mov.l	@(60,r14),r3
    jsr	@r3
    mov	r13,r4
    bra	.Lsg_cvfs206
    mov	r0,r4
.Lsg_cvfs205:
    mov.l	.Lsg_cvfs207,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs200:
    bra	.Lsg_cvfs208
    mov	#-1,r0
.Lsg_cvfs206:
    mov	r4,r0
.Lsg_cvfs208:
    add	#72,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsChangeDir,.-_cvFsChangeDir

    .global _cvFsIsExistFile
    .type _cvFsIsExistFile,@function
// @verified - d
_cvFsIsExistFile:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-72,r15
    mov	r15,r14
    mov	r15,r13
    mov	r13,r5
    mov	r4,r6
    add	#36,r14
    bsr	sg_cvfs_extra6
    mov	r14,r4
    mov.b	@r13,r2
    tst	r2,r2
    bf	.Lsg_cvfs209
    mov.l	.Lsg_cvfs210,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs211
    nop
.Lsg_cvfs209:
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs212
    bsr	sg_cvfs_extra7
    mov	r14,r4
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs212
    mov.l	.Lsg_cvfs213,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs211
    nop
.Lsg_cvfs212:
    bsr	sg_cvfs_extra1
    mov	r14,r4
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs214
    mov.l	.Lsg_cvfs215,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs211
    nop
.Lsg_cvfs214:
    mov	#64,r0
    mov.l	@(r0,r14),r2
    tst	r2,r2
    bt	.Lsg_cvfs216
    mov.l	@(r0,r14),r3
    jsr	@r3
    mov	r13,r4
    bra	.Lsg_cvfs217
    mov	r0,r4
.Lsg_cvfs216:
    mov.l	.Lsg_cvfs218,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs211:
    bra	.Lsg_cvfs219
    mov	#0,r0
.Lsg_cvfs217:
    mov	r4,r0
.Lsg_cvfs219:
    add	#72,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsIsExistFile,.-_cvFsIsExistFile

    .global _cvFsGetNumFiles
    .type _cvFsGetNumFiles,@function
// @verified - d
_cvFsGetNumFiles:
    mov.l	r14,@-r15
    tst	r4,r4
    sts.l	pr,@-r15
    bf	.Lsg_cvfs220
    bsr	sg_cvfs_extra9
    nop
    bra	.Lsg_cvfs221
    nop
.Lsg_cvfs220:
    bsr	sg_cvfs_extra10
    nop
.Lsg_cvfs221:
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs222
    mov.l	.Lsg_cvfs223,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs222:
    lds.l	@r15+,pr
    mov	r14,r0
    rts
    mov.l	@r15+,r14
    .word	0x0000
.Lsg_cvfs196:
    .long	.Lsg_cvfs_CSG+1108
.Lsg_cvfs199:
    .long	.Lsg_cvfs_CSG+1136
.Lsg_cvfs202:
    .long	.Lsg_cvfs_CSG+1176
.Lsg_cvfs204:
    .long	.Lsg_cvfs_CSG+1216
.Lsg_cvfs207:
    .long	.Lsg_cvfs_CSG+1252
.Lsg_cvfs210:
    .long	.Lsg_cvfs_CSG+1280
.Lsg_cvfs213:
    .long	.Lsg_cvfs_CSG+1320
.Lsg_cvfs215:
    .long	.Lsg_cvfs_CSG+1360
.Lsg_cvfs218:
    .long	.Lsg_cvfs_CSG+1396
.Lsg_cvfs223:
    .long	.Lsg_cvfs_CSG+1428
    .size _cvFsGetNumFiles,.-_cvFsGetNumFiles

    .type sg_cvfs_extra9,@function
// @verified - d
sg_cvfs_extra9:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov	#0,r12
    mov.l	r11,@-r15
    mov.l	.Lsg_cvfs224,r4
    mov.w	.Lsg_cvfs225,r11
    sts.l	pr,@-r15
    add	r4,r11
    mov	r4,r14
.Lsg_cvfs226:
    mov.l	@r14,r13
    tst	r13,r13
    bt	.Lsg_cvfs227
    mov	#68,r0
    mov.l	@(r0,r13),r2
    tst	r2,r2
    bt	.Lsg_cvfs227
    mov.l	@(r0,r13),r3
    jsr	@r3
    nop
    add	r0,r12
.Lsg_cvfs227:
    add	#16,r14
    cmp/hs	r11,r14
    bf	.Lsg_cvfs226
    lds.l	@r15+,pr
    mov	r12,r0
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size sg_cvfs_extra9,.-sg_cvfs_extra9

    .type sg_cvfs_extra10,@function
// @verified - d
sg_cvfs_extra10:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov	r4,r10
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    mov.l	.Lsg_cvfs228,r3
    jsr	@r3
    mov	#0,r11
    mov.w	.Lsg_cvfs225,r8
    mov	r0,r9
    mov.l	.Lsg_cvfs224,r5
    add	r5,r8
    mov	r5,r14
    cmp/hs	r8,r14
    mov	r5,r4
    bt.s	.Lsg_cvfs229
    mov	r5,r12
.Lsg_cvfs230:
    mov.l	.Lsg_cvfs231,r3
    mov	r14,r5
    mov	r9,r6
    add	#4,r5
    jsr	@r3
    mov	r10,r4
    tst	r0,r0
    bf	.Lsg_cvfs232
    mov.l	@r12,r13
    tst	r13,r13
    bt	.Lsg_cvfs232
    mov	#68,r0
    mov.l	@(r0,r13),r2
    tst	r2,r2
    bt	.Lsg_cvfs232
    mov.l	@(r0,r13),r11
    jsr	@r11
    nop
    bra	.Lsg_cvfs229
    mov	r0,r11
.Lsg_cvfs232:
    add	#16,r14
    cmp/hs	r8,r14
    bf.s	.Lsg_cvfs230
    add	#16,r12
.Lsg_cvfs229:
    lds.l	@r15+,pr
    mov	r11,r0
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size sg_cvfs_extra10,.-sg_cvfs_extra10

    .global _cvFsLoadDirInfo
    .type _cvFsLoadDirInfo,@function
// @verified - d
_cvFsLoadDirInfo:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov	r5,r12
    sts.l	pr,@-r15
    tst	r12,r12
    bf.s	.Lsg_cvfs233
    mov	r6,r13
    mov.l	.Lsg_cvfs234,r4
    bra	.Lsg_cvfs235
    nop
.Lsg_cvfs233:
    cmp/pz	r13
    bt	.Lsg_cvfs236
    mov.l	.Lsg_cvfs237,r4
.Lsg_cvfs235:
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs238
    nop
.Lsg_cvfs236:
    tst	r13,r13
    bf	.Lsg_cvfs239
.Lsg_cvfs238:
    bra	.Lsg_cvfs240
    mov	#0,r0
.Lsg_cvfs239:
    tst	r4,r4
    bf	.Lsg_cvfs241
    mov	r13,r5
    bsr	sg_cvfs_extra11
    mov	r12,r4
    bra	.Lsg_cvfs242
    nop
.Lsg_cvfs225:
    .word	0x0200
.Lsg_cvfs224:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs228:
    .long	_strlen
.Lsg_cvfs231:
    .long	_strncmp
.Lsg_cvfs234:
    .long	.Lsg_cvfs_CSG+1464
.Lsg_cvfs237:
    .long	.Lsg_cvfs_CSG+1500
.Lsg_cvfs241:
    mov	r13,r6
    bsr	sg_cvfs_extra12
    mov	r12,r5
.Lsg_cvfs242:
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs243
    mov.l	.Lsg_cvfs244,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs243:
    mov	r14,r0
.Lsg_cvfs240:
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsLoadDirInfo,.-_cvFsLoadDirInfo

    .type sg_cvfs_extra11,@function
// @verified - d
sg_cvfs_extra11:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov	r5,r13
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov	#0,r10
    mov.l	r9,@-r15
    mov	r4,r9
    mov.l	r8,@-r15
    mov.w	.Lsg_cvfs245,r8
    mov.l	.Lsg_cvfs246,r5
    sts.l	pr,@-r15
    mov	r5,r14
    add	r5,r8
    cmp/hs	r8,r14
    mov	r5,r4
    bt.s	.Lsg_cvfs247
    mov	r5,r12
.Lsg_cvfs248:
    mov.l	@r14,r11
    tst	r11,r11
    bt	.Lsg_cvfs249
    mov	#72,r0
    mov.l	@(r0,r11),r3
    tst	r3,r3
    bt	.Lsg_cvfs249
    mov.l	@(r0,r11),r3
    mov	r13,r5
    jsr	@r3
    mov	r9,r4
    mov	r12,r7
    mov	r13,r6
    mov	r10,r5
    mov	r0,r11
    add	#4,r7
    bsr	sg_cvfs_extra13
    mov	r9,r4
    sub	r11,r13
    add	r11,r10
.Lsg_cvfs249:
    cmp/pl	r13
    bf	.Lsg_cvfs247
    add	#16,r14
    cmp/hs	r8,r14
    bf.s	.Lsg_cvfs248
    add	#16,r12
.Lsg_cvfs247:
    lds.l	@r15+,pr
    mov	r10,r0
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size sg_cvfs_extra11,.-sg_cvfs_extra11

    .type sg_cvfs_extra12,@function
// @verified - d
sg_cvfs_extra12:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	.Lsg_cvfs250,r3
    mov	#0,r10
    mov.l	r6,@(4,r15)
    mov	r4,r8
    mov	r5,r9
    jsr	@r3
    mov	r8,r4
    mov.l	.Lsg_cvfs246,r5
    mov.w	.Lsg_cvfs245,r3
    mov	r5,r12
    mov	r5,r14
    mov	r5,r4
    mov	r5,r11
    add	r3,r5
    mov.l	r0,@(8,r15)
    mov	r5,r2
    cmp/hs	r2,r14
    bt.s	.Lsg_cvfs251
    mov.l	r5,@r15
.Lsg_cvfs252:
    mov.l	.Lsg_cvfs253,r3
    mov	r14,r5
    mov.l	@(8,r15),r6
    add	#4,r5
    jsr	@r3
    mov	r8,r4
    tst	r0,r0
    bf	.Lsg_cvfs254
    mov.l	@r12,r13
    tst	r13,r13
    bt	.Lsg_cvfs254
    mov	#72,r0
    mov.l	@(r0,r13),r2
    tst	r2,r2
    bt	.Lsg_cvfs254
    mov.l	@(4,r15),r5
    mov.l	@(r0,r13),r10
    jsr	@r10
    mov	r9,r4
    mov	r11,r7
    mov	r0,r6
    mov	#0,r5
    mov	r0,r10
    add	#4,r7
    bsr	sg_cvfs_extra13
    mov	r9,r4
    bra	.Lsg_cvfs251
    nop
.Lsg_cvfs254:
    mov.l	@r15,r3
    add	#16,r14
    add	#16,r11
    cmp/hs	r3,r14
    bf.s	.Lsg_cvfs252
    add	#16,r12
.Lsg_cvfs251:
    mov	r10,r0
    add	#12,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lsg_cvfs245:
    .word	0x0200
.Lsg_cvfs244:
    .long	.Lsg_cvfs_CSG+1532
.Lsg_cvfs246:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs250:
    .long	_strlen
.Lsg_cvfs253:
    .long	_strncmp
    .size sg_cvfs_extra12,.-sg_cvfs_extra12

    .type sg_cvfs_extra13,@function
// @verified - d
sg_cvfs_extra13:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Lsg_cvfs255,r3
    mov	r7,r12
    mov	r6,r11
    mov.l	r4,@(4,r15)
    mov.l	r5,@r15
    jsr	@r3
    mov	r7,r4
    mov.l	@r15,r14
    mov	r0,r4
    mov.l	@(4,r15),r2
    mov	r4,r10
    mov	r14,r3
    shll	r14
    add	r3,r14
    mov.l	.Lsg_cvfs256,r9
    shll2	r14
    cmp/pl	r11
    shll2	r14
    mov	#0,r13
    add	r2,r14
    bf.s	.Lsg_cvfs257
    add	#1,r10
.Lsg_cvfs258:
    mov	r12,r5
    mov	r10,r6
    jsr	@r9
    mov	r14,r4
    add	#1,r13
    cmp/ge	r11,r13
    bf.s	.Lsg_cvfs258
    add	#48,r14
.Lsg_cvfs257:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size sg_cvfs_extra13,.-sg_cvfs_extra13

    .global _cvFsGetMaxByteRate
    .type _cvFsGetMaxByteRate,@function
// @verified - d
_cvFsGetMaxByteRate:
    mov.l	r14,@-r15
    mov	r4,r14
    sts.l	pr,@-r15
    tst	r14,r14
    bf	.Lsg_cvfs259
    mov.l	.Lsg_cvfs260,r4
    bsr	_cvFsError
    nop
    lds.l	@r15+,pr
    mov	#0,r0
    rts
    mov.l	@r15+,r14
.Lsg_cvfs259:
    mov.l	@r14,r3
    mov	#76,r0
    mov.l	@(r0,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs261
    mov.l	@r14,r2
    mov.l	@(r0,r2),r3
    jsr	@r3
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs262
    mov	r0,r4
.Lsg_cvfs261:
    mov.l	.Lsg_cvfs263,r4
    bsr	_cvFsError
    nop
    mov	#0,r4
.Lsg_cvfs262:
    mov	r4,r0
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    .size _cvFsGetMaxByteRate,.-_cvFsGetMaxByteRate

    .global _cvFsMakeDir
    .type _cvFsMakeDir,@function
// @verified - d
_cvFsMakeDir:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-72,r15
    tst	r4,r4
    bt	.Lsg_cvfs264
    mov	r15,r14
    mov	r15,r13
    mov	r13,r5
    mov	r4,r6
    add	#36,r14
    bsr	sg_cvfs_extra6
    mov	r14,r4
    mov.b	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs265
.Lsg_cvfs264:
    mov.l	.Lsg_cvfs266,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs267
    nop
.Lsg_cvfs265:
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs268
    bsr	sg_cvfs_extra7
    mov	r14,r4
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs268
    mov.l	.Lsg_cvfs269,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs267
    nop
.Lsg_cvfs268:
    bsr	sg_cvfs_extra1
    mov	r14,r4
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs270
    mov.l	.Lsg_cvfs271,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs267
    nop
.Lsg_cvfs270:
    mov	#80,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Lsg_cvfs272
    mov.l	@(r0,r14),r3
    jsr	@r3
    mov	r13,r4
    bra	.Lsg_cvfs273
    mov	r0,r4
.Lsg_cvfs272:
    mov.l	.Lsg_cvfs274,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs267:
    bra	.Lsg_cvfs275
    mov	#-1,r0
.Lsg_cvfs273:
    mov	r4,r0
.Lsg_cvfs275:
    add	#72,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsMakeDir,.-_cvFsMakeDir

    .global _cvFsRemoveDir
    .type _cvFsRemoveDir,@function
// @verified - d
_cvFsRemoveDir:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-72,r15
    tst	r4,r4
    bt	.Lsg_cvfs276
    mov	r15,r14
    mov	r15,r13
    mov	r13,r5
    mov	r4,r6
    add	#36,r14
    bsr	sg_cvfs_extra6
    mov	r14,r4
    mov.b	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs277
.Lsg_cvfs276:
    mov.l	.Lsg_cvfs278,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs279
    nop
.Lsg_cvfs277:
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs280
    bsr	sg_cvfs_extra7
    mov	r14,r4
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs280
    mov.l	.Lsg_cvfs281,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs279
    nop
.Lsg_cvfs280:
    bsr	sg_cvfs_extra1
    mov	r14,r4
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs282
    mov.l	.Lsg_cvfs283,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs279
    nop
.Lsg_cvfs282:
    mov	#84,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Lsg_cvfs284
    mov.l	@(r0,r14),r3
    jsr	@r3
    mov	r13,r4
    bra	.Lsg_cvfs285
    mov	r0,r4
.Lsg_cvfs284:
    mov.l	.Lsg_cvfs286,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs279:
    bra	.Lsg_cvfs287
    mov	#-1,r0
.Lsg_cvfs285:
    mov	r4,r0
.Lsg_cvfs287:
    add	#72,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsRemoveDir,.-_cvFsRemoveDir

    .global _cvFsDeleteFile
    .type _cvFsDeleteFile,@function
// @verified - d
_cvFsDeleteFile:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-72,r15
    tst	r4,r4
    bt	.Lsg_cvfs288
    mov	r15,r14
    mov	r15,r13
    mov	r13,r5
    mov	r4,r6
    add	#36,r14
    bsr	sg_cvfs_extra6
    mov	r14,r4
    mov.b	@r13,r3
    tst	r3,r3
    bf	.Lsg_cvfs289
.Lsg_cvfs288:
    mov.l	.Lsg_cvfs290,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs291
    nop
.Lsg_cvfs289:
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lsg_cvfs292
    bsr	sg_cvfs_extra7
    mov	r14,r4
    mov.b	@r14,r2
    tst	r2,r2
    bf	.Lsg_cvfs292
    mov.l	.Lsg_cvfs293,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs291
    nop
.Lsg_cvfs255:
    .long	_strlen
.Lsg_cvfs256:
    .long	_memcpy
.Lsg_cvfs260:
    .long	.Lsg_cvfs_CSG+1568
.Lsg_cvfs263:
    .long	.Lsg_cvfs_CSG+1604
.Lsg_cvfs266:
    .long	.Lsg_cvfs_CSG+1640
.Lsg_cvfs269:
    .long	.Lsg_cvfs_CSG+1680
.Lsg_cvfs271:
    .long	.Lsg_cvfs_CSG+1716
.Lsg_cvfs274:
    .long	.Lsg_cvfs_CSG+1748
.Lsg_cvfs278:
    .long	.Lsg_cvfs_CSG+1776
.Lsg_cvfs281:
    .long	.Lsg_cvfs_CSG+1816
.Lsg_cvfs283:
    .long	.Lsg_cvfs_CSG+1856
.Lsg_cvfs286:
    .long	.Lsg_cvfs_CSG+1892
.Lsg_cvfs290:
    .long	.Lsg_cvfs_CSG+1920
.Lsg_cvfs293:
    .long	.Lsg_cvfs_CSG+1956
.Lsg_cvfs292:
    bsr	sg_cvfs_extra1
    mov	r14,r4
    mov	r0,r14
    tst	r14,r14
    bf	.Lsg_cvfs294
    mov.l	.Lsg_cvfs295,r4
    bsr	_cvFsError
    nop
    bra	.Lsg_cvfs291
    nop
.Lsg_cvfs294:
    mov	#88,r0
    mov.l	@(r0,r14),r3
    tst	r3,r3
    bt	.Lsg_cvfs296
    mov.l	@(r0,r14),r3
    jsr	@r3
    mov	r13,r4
    bra	.Lsg_cvfs297
    mov	r0,r4
.Lsg_cvfs296:
    mov.l	.Lsg_cvfs298,r4
    bsr	_cvFsError
    nop
.Lsg_cvfs291:
    bra	.Lsg_cvfs299
    mov	#-1,r0
.Lsg_cvfs297:
    mov	r4,r0
.Lsg_cvfs299:
    add	#72,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsDeleteFile,.-_cvFsDeleteFile

    .global _cvFsGetDevName
    .type _cvFsGetDevName,@function
// @verified - d
_cvFsGetDevName:
    sts.l	pr,@-r15
    tst	r4,r4
    bf	.Lsg_cvfs300
    mov.l	.Lsg_cvfs301,r4
    bsr	_cvFsError
    nop
    lds.l	@r15+,pr
    rts
    mov	#0,r0
.Lsg_cvfs300:
    mov.l	.Lsg_cvfs302,r7
    mov	#32,r6
    mov	#0,r5
.Lsg_cvfs303:
    mov	r5,r3
    shll2	r3
    shll2	r3
    mov.l	@r4,r2
    add	r7,r3
    mov.l	@r3,r1
    cmp/eq	r2,r1
    bt	.Lsg_cvfs304
    add	#1,r5
    cmp/ge	r6,r5
    bf	.Lsg_cvfs303
.Lsg_cvfs304:
    mov	r5,r0
    shll2	r0
    shll2	r0
    add	r7,r0
    add	#4,r0
    lds.l	@r15+,pr
    rts
    nop
    .size _cvFsGetDevName,.-_cvFsGetDevName

    .global _cvFsEntryErrFunc
    .type _cvFsEntryErrFunc,@function
// @verified - d
_cvFsEntryErrFunc:
    mov.l	.Lsg_cvfs305,r6
    tst	r4,r4
    mov.l	.Lsg_cvfs306,r7
    bf	.Lsg_cvfs307
    mov	#0,r4
    mov.l	r4,@r7
    rts
    mov.l	r4,@r6
.Lsg_cvfs307:
    mov.l	r4,@r7
    mov.l	r5,@r6
    rts
    nop
    .size _cvFsEntryErrFunc,.-_cvFsEntryErrFunc

    .global _cvFsOptFn1
    .type _cvFsOptFn1,@function
// @verified - d
_cvFsOptFn1:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf.s	.Lsg_cvfs308
    mov	#0,r13
    mov.l	.Lsg_cvfs309,r2
    mov.l	.Lsg_cvfs310,r4
    jsr	@r2
    nop
    bra	.Lsg_cvfs311
    mov	#0,r0
.Lsg_cvfs308:
    mov.l	@r14,r3
    mov	#96,r0
    mov.l	@(r0,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs312
    mov.l	@r14,r13
    mov.l	@(r0,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs313
    mov	r0,r13
.Lsg_cvfs312:
    mov.l	.Lsg_cvfs309,r2
    mov.l	.Lsg_cvfs314,r4
    jsr	@r2
    nop
.Lsg_cvfs313:
    mov	r13,r0
.Lsg_cvfs311:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .size _cvFsOptFn1,.-_cvFsOptFn1

    .global _cvFsOptFn2
    .type _cvFsOptFn2,@function
// @verified - d
_cvFsOptFn2:
    mov.l	r14,@-r15
    mov	r4,r14
    mov.l	r13,@-r15
    tst	r14,r14
    sts.l	pr,@-r15
    bf.s	.Lsg_cvfs315
    mov	#0,r13
    mov.l	.Lsg_cvfs309,r2
    mov.l	.Lsg_cvfs316,r4
    jsr	@r2
    nop
    bra	.Lsg_cvfs317
    mov	#0,r0
.Lsg_cvfs315:
    mov.l	@r14,r3
    mov	#100,r0
    mov.l	@(r0,r3),r2
    tst	r2,r2
    bt	.Lsg_cvfs318
    mov.l	@r14,r13
    mov.l	@(r0,r13),r13
    jsr	@r13
    mov.l	@(4,r14),r4
    bra	.Lsg_cvfs319
    mov	r0,r13
.Lsg_cvfs318:
    mov.l	.Lsg_cvfs309,r2
    mov.l	.Lsg_cvfs320,r4
    jsr	@r2
    nop
.Lsg_cvfs319:
    mov	r13,r0
.Lsg_cvfs317:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    .word	0x0000
.Lsg_cvfs295:
    .long	.Lsg_cvfs_CSG+1996
.Lsg_cvfs298:
    .long	.Lsg_cvfs_CSG+2032
.Lsg_cvfs301:
    .long	.Lsg_cvfs_CSG+2064
.Lsg_cvfs302:
    .long	.Lsg_cvfs_BSG+256
.Lsg_cvfs306:
    .long	.Lsg_cvfs_DSG+4
.Lsg_cvfs305:
    .long	.Lsg_cvfs_DSG+8
.Lsg_cvfs310:
    .long	.Lsg_cvfs_CSG+2096
.Lsg_cvfs309:
    .long	_cvFsError
.Lsg_cvfs314:
    .long	.Lsg_cvfs_CSG+2124
.Lsg_cvfs316:
    .long	.Lsg_cvfs_CSG+2152
.Lsg_cvfs320:
    .long	.Lsg_cvfs_CSG+2180
    .size _cvFsOptFn2,.-_cvFsOptFn2

    .section .rodata.sg_cvfs,"a",@progbits
    .align 2
.Lsg_cvfs_CSG:
    .asciz	"cvFsAddDev #1:illegal device name"
    .byte	0x00,0x00
    .asciz	"cvFsAddDev #2:illegal I/F func name"
    .asciz	"cvFsDelDev #1:illegal device name"
    .byte	0x00,0x00
    .asciz	"cvFsSetDefDev #1:illegal device name"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsSetDefDev #2:unknown device name"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsOpen #1:illegal file name"
    .byte	0x00,0x00
    .asciz	"cvFsOpen #2:illegal device name"
    .asciz	"cvFsOpen #3:failed handle alloced"
    .byte	0x00,0x00
    .asciz	"cvFsOpen #4:device not found"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsOpen #5:vtbl error"
    .byte	0x00
    .asciz	"cvFsOpen #6:open failed"
    .asciz	"cvFsClose #1:handle error"
    .byte	0x00,0x00
    .asciz	"cvFsClose #2:vtbl error"
    .asciz	"cvFsTell #1:handle error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsTell #2:vtbl error"
    .byte	0x00
    .asciz	"cvFsSeek #1:handle error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsSeek #2:vtbl error"
    .byte	0x00
    .asciz	"cvFsReqRd #1:handle error"
    .byte	0x00,0x00
    .asciz	"cvFsReqRd #2:vtbl error"
    .asciz	"cvFsReqWr #1:handle error"
    .byte	0x00,0x00
    .asciz	"cvFsReqWr #2:vtbl error"
    .asciz	"cvFsStopTr #1:handle error"
    .byte	0x00
    .asciz	"cvFsStopTr #2:vtbl error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsGetStat #1:handle error"
    .asciz	"cvFsGetStat #2:vtbl error"
    .byte	0x00,0x00
    .asciz	"cvFsGetFileSize #1:illegal file name"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsGetFileSize #2:illegal device name"
    .byte	0x00
    .asciz	"cvFsGetFileSize #3:device not found"
    .asciz	"cvFsGetFileSize #4:vtbl error"
    .byte	0x00,0x00
    .asciz	"cvFsGetFreeSize #5:device not found"
    .asciz	"cvFsGetFreeSize #6:vtbl error"
    .byte	0x00,0x00
    .asciz	"cvFsGetSctLen #1:handle error"
    .byte	0x00,0x00
    .asciz	"cvFsGetSctLen #2:vtbl error"
    .asciz	"cvFsSetSctLen #3:handle error"
    .byte	0x00,0x00
    .asciz	"cvFsSetSctLen #4:vtbl error"
    .asciz	"cvFsGetNumTr #1:handle error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsGetNumTr #2:vtbl error"
    .byte	0x00
    .asciz	"cvFsChangeDir #1:illegal directory name"
    .asciz	"cvFsChangeDir #2:illegal device name"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsChangeDir #3:device not found"
    .byte	0x00,0x00
    .asciz	"cvFsChangeDir #4:vtbl error"
    .asciz	"cvFsIsExistFile #1:illegal file name"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsIsExistFile #2:illegal device name"
    .byte	0x00
    .asciz	"cvFsIsExistFile #3:device not found"
    .asciz	"cvFsIsExistFile #4:vtbl error"
    .byte	0x00,0x00
    .asciz	"cvFsGetNumFiles #1:file info error"
    .byte	0x00
    .asciz	"cvFsLoadDirInfo #1:file info error"
    .byte	0x00
    .asciz	"cvFsLoadDirInfo #2:number error"
    .asciz	"cvFsLoadDirInfo #3:device not found"
    .asciz	"cvFsGetMaxByteRate #1:handle error"
    .byte	0x00
    .asciz	"cvFsGetMaxByteRate #2:vtbl error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsMakeDir #1:illegal directory name"
    .byte	0x00,0x00
    .asciz	"cvFsMakeDir #2:illegal device name"
    .byte	0x00
    .asciz	"cvFsMakeDir #3:device not found"
    .asciz	"cvFsMakeDir #4:vtbl error"
    .byte	0x00,0x00
    .asciz	"cvFsRemoveDir #1:illegal directory name"
    .asciz	"cvFsRemoveDir #2:illegal device name"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsRemoveDir #3:device not found"
    .byte	0x00,0x00
    .asciz	"cvFsRemoveDir #4:vtbl error"
    .asciz	"cvFsDeleteFile #1:illegal file name"
    .asciz	"cvFsDeleteFile #2:illegal device name"
    .byte	0x00,0x00
    .asciz	"cvFsDeleteFile #3:device not found"
    .byte	0x00
    .asciz	"cvFsDeleteFile #4:vtbl error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsGetDevName #1:vtbl error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsOptFn1 #1:handle error"
    .byte	0x00
    .asciz	"cvFsOptFn1 #2:vtbl error"
    .byte	0x00,0x00,0x00
    .asciz	"cvFsOptFn2 #1:handle error"
    .byte	0x00
    .asciz	"cvFsOptFn2 #2:vtbl error"
    .byte	0x00,0x00,0x00
    .asciz	"\ncvFs Ver.1.03 Build:Jul 06 2000 22:37:41\n"

    .section .data.sg_cvfs,"aw",@progbits
    .align 2
.Lsg_cvfs_DSG:
    .global _cvfs_build
_cvfs_build:
    .long	.Lsg_cvfs_CSG+2208
    .byte	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
    .global _cvfs_init_cnt
_cvfs_init_cnt:
    .byte	0x00,0x00,0x00,0x00

    .section .bss.sg_cvfs,"aw",@nobits
    .align 2
.Lsg_cvfs_BSG:
    .space	777

#endif
