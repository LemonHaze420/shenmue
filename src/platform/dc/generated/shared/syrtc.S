#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .rodata.syRtcCountToDate,"a",@progbits
    .align 2
.LdivideBy24:
    .long 0xaaaaaaab  /* Multiply high and shift by four to convert hours to days. */

    .section .text.syRtcCountToDate,"ax",@progbits
    .align 5
    .global _syRtcCountToDate
    .type _syRtcCountToDate,@function
_syRtcCountToDate:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-48,r15
    mov	r15,r14
    mov	r4,r6
    mov	r5,r9
    mov	#0,r1
    mov.l	r1,@r14
    mov	#31,r1
    mov.l	r1,@(4,r14)
    mov	#59,r1
    mov.l	r1,@(8,r14)
    mov	#90,r1
    mov.l	r1,@(12,r14)
    mov	#120,r1
    mov.l	r1,@(16,r14)
    add	#31,r1
    mov.l	r1,@(20,r14)
    add	#30,r1
    mov.l	r1,@(24,r14)
    add	#31,r1
    mov.l	r1,@(28,r14)
    add	#31,r1
    mov.l	r1,@(32,r14)
    add	#30,r1
    mov.l	r1,@(36,r14)
    add	#31,r1
    mov.l	r1,@(40,r14)
    add	#30,r1
    mov.l	r1,@(44,r14)
    mov	r9,r8
    add	#6,r8
    mov	#60,r5
    mov.l	.LdivideSeconds,r2
    jsr	@r2
    nop
    sts	fpul,r3
    mov	#60,r7
    mul.l	r7,r3
    sts	macl,r1
    sub	r1,r6
    mov.b	r6,@r8
    mov	r9,r6
    add	#5,r6
    mov	r3,r4
    mov	r7,r5
    jsr	@r2
    nop
    sts	fpul,r2
    mul.l	r7,r2
    sts	macl,r1
    sub	r1,r3
    mov.b	r3,@r6
    mov	r9,r7
    add	#4,r7
    mov.l	.LreciprocalDay,r1
    mov.l	@r1,r1
    dmulu.l	r1,r2
    sts	mach,r3
    shlr2	r3
    shlr2	r3
    mov	#24,r1
    mul.l	r1,r3
    sts	macl,r1
    sub	r1,r2
    mov.b	r2,@r7
    mov.l	.LreciprocalYear,r1
    dmulu.l	r1,r3
    sts	mach,r2
    mov	r3,r1
    sub	r2,r1
    shlr	r1
    add	r1,r2
    shlr8	r2
    mov.w	.LdaysInYear,r1
    mul.l	r1,r2
    sts	macl,r1
    sub	r1,r3
    mov	r2,r1
    add	#1,r1
    shlr2	r1
    cmp/hi	r3,r1
    bt	.LpreviousYear
    sub	r1,r3
    mov.w	.LepochYear,r1
    add	r2,r1
    mov.w	r1,@r9
    bra	.LfindMonth
    nop
.LpreviousYear:
    mov.w	.LdaysInYear,r1
    add	r1,r3
    mov	r2,r1
    add	#1,r1
    shlr2	r1
    sub	r1,r3
    mov.w	.LpriorYear,r1
    mov	r2,r0
    add	r1,r0
    mov.w	r0,@r9
    and	#3,r0
    tst	r0,r0
    bf	.LfindMonth
    add	#1,r3
.LfindMonth:
    mov	#1,r7
    mov.w	@r9,r0
    and	#3,r0
    tst	r0,r0
    bf	.LordinaryYear
    mov	#31,r1
    cmp/hs	r1,r3
    bf	.LsetMonth
    mov	#2,r7
    mov.l	@(8,r14),r1
    add	#1,r1
    cmp/hs	r1,r3
    bf	.LsetMonth
    mov	#11,r2
.LleapMonth:
    add	#1,r7
    cmp/hi	r2,r7
    bt	.LsetMonth
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    add	#1,r1
    cmp/hs	r1,r3
    bt	.LleapMonth
    bra	.LsetMonth
    nop
    .balign 32
.LordinaryYear:
    mov	#1,r7
    mov.l	@(4,r14),r1
    cmp/hs	r1,r3
    bf	.LsetMonth
    mov	#11,r2
.LnextMonth:
    add	#1,r7
    cmp/hi	r2,r7
    bt	.LsetMonth
    mov	r7,r0
    shll2	r0
    mov.l	@(r0,r14),r1
    cmp/hs	r1,r3
    bt	.LnextMonth
.LsetMonth:
    mov	r9,r2
    add	#2,r2
    mov.b	r7,@r2
    mov	r9,r6
    add	#3,r6
    mov	r7,r1
    add	#-1,r1
    mov	r1,r0
    shll2	r0
    mov.b	@(r0,r14),r1
    sub	r1,r3
    mov	r3,r1
    add	#1,r1
    mov.b	r1,@r6
    mov.w	@r9,r0
    and	#3,r0
    tst	r0,r0
    bf	.Lweekday
    mov.b	@r2,r2
    mov	#2,r1
    cmp/hi	r1,r2
    bf	.Lweekday
    mov.b	r3,@r6
.Lweekday:
    mov	r9,r1
    mov.w	@r1+,r4
    mov.b	@r1,r5
    extu.b	r5,r5
    mov	r9,r1
    add	#3,r1
    mov.b	@r1,r6
    extu.b	r6,r6
    mov.l	.LmakeWeekday,r1
    extu.w	r4,r4
    jsr	@r1
    nop
    mov	r9,r1
    add	#7,r1
    mov.b	r0,@r1
    mov.l	.LmoonAge,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r9,r1
    add	#8,r1
    mov.b	r0,@r1
    add	#48,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LdaysInYear:
    .short	365
.LepochYear:
    .short	1950
.LpriorYear:
    .short	1949
    nop
.LdivideSeconds:
    .long	___udivsi3_i4
.LreciprocalDay:
    .long	.LdivideBy24
.LreciprocalYear:
    .long	0x6719f361
.LmakeWeekday:
    .long	_syRtcMakeDayOfWeek
.LmoonAge:
    .long	_syRtcMakeAgeOfMoon
    .size _syRtcCountToDate,.-_syRtcCountToDate

#endif
