#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

/* RTC 1.02 uses the earlier counter checks and logs both AICA words. */
    .section .text.syRtcGetAndCheckCount,"ax",@progbits
    .align 5
    .global _syRtcGetAndCheckCount
    .type _syRtcGetAndCheckCount,@function
_syRtcGetAndCheckCount:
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
    mov	r4,r11
    mov.l	r11,@(8,r14)
    mov	#0,r9
    mov	r14,r10
    mov.l	.L_syRtcGetAndCheckCount_a4,r13
    mov	#1,r12
.L_syRtcGetAndCheckCount_20:
    mov	r9,r8
    shll2	r8
    mov	r8,r4
    add	r10,r4
    jsr	@r13
    nop
    tst	r0,r0
    bt	.L_syRtcGetAndCheckCount_34
    mov	r8,r0
    mov.l	r11,@(r0,r10)
.L_syRtcGetAndCheckCount_34:
    add	#1,r9
    cmp/gt	r12,r9
    bf	.L_syRtcGetAndCheckCount_20
    mov	#0,r7
    mov	#0,r9
    mov	r14,r1
    mov.l	@r14,r2
    mov.l	@(4,r1),r1
    bra	.L_syRtcGetAndCheckCount_7a
    nop
    .balign 32
.L_syRtcGetAndCheckCount_60:
    add	#1,r9
    cmp/pl	r9
    bt	.L_syRtcGetAndCheckCount_80
    mov	r9,r2
    shll2	r2
    mov	r14,r3
    mov	r9,r1
    add	#1,r1
    shll2	r1
    mov	r2,r0
    mov.l	@(r0,r3),r2
    mov	r1,r0
    mov.l	@(r0,r3),r1
.L_syRtcGetAndCheckCount_7a:
    cmp/eq	r1,r2
    bt	.L_syRtcGetAndCheckCount_60
    mov	#1,r7
.L_syRtcGetAndCheckCount_80:
    tst	r7,r7
    bf	.L_syRtcGetAndCheckCount_88
    mov.l	@r14,r1
    mov.l	r1,@(8,r14)
.L_syRtcGetAndCheckCount_88:
    mov.l	@(8,r14),r0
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
    nop
.L_syRtcGetAndCheckCount_a4:
    .long	_syRtcAicaGetCount
    .balign 32
    .size _syRtcGetAndCheckCount,.-_syRtcGetAndCheckCount

    .section .text.syRtcGetCountForce,"ax",@progbits
    .align 5
    .global _syRtcGetCountForce
    .type _syRtcGetCountForce,@function
_syRtcGetCountForce:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	#0,r9
    mov	#0,r12
    mov	r14,r8
    mov.l	.L_syRtcGetCountForce_a8,r11
    mov	#49,r10
.L_syRtcGetCountForce_1e:
    mov	r8,r4
    jsr	@r11
    nop
    tst	r0,r0
    bf	.L_syRtcGetCountForce_2a
    mov	#1,r9
.L_syRtcGetCountForce_2a:
    tst	r9,r9
    bf	.L_syRtcGetCountForce_32
    cmp/gt	r10,r12
    bf	.L_syRtcGetCountForce_1e
.L_syRtcGetCountForce_32:
    tst	r9,r9
    bf	.L_syRtcGetCountForce_3c
    mov	#-1,r0
    bra	.L_syRtcGetCountForce_90
    nop
.L_syRtcGetCountForce_3c:
    mov	#0,r9
    mov	#0,r12
    mov	#2,r11
    mov.l	.L_syRtcGetCountForce_a8,r10
    mov	#49,r13
.L_syRtcGetCountForce_46:
    mov	#0,r8
    bra	.L_syRtcGetCountForce_66
    nop
    .balign 32
.L_syRtcGetCountForce_60:
    mov.l	@(4,r14),r1
    mov.l	r1,@r14
    add	#1,r8
.L_syRtcGetCountForce_66:
    cmp/gt	r11,r8
    bt	.L_syRtcGetCountForce_7e
    mov	r14,r4
    add	#4,r4
    jsr	@r10
    nop
    tst	r0,r0
    bf	.L_syRtcGetCountForce_7e
    mov.l	@r14,r2
    mov.l	@(4,r14),r1
    cmp/eq	r1,r2
    bt	.L_syRtcGetCountForce_60
.L_syRtcGetCountForce_7e:
    mov	r8,r0
    cmp/eq	#3,r0
    bf	.L_syRtcGetCountForce_86
    mov	#1,r9
.L_syRtcGetCountForce_86:
    tst	r9,r9
    bf	.L_syRtcGetCountForce_8e
    cmp/gt	r13,r12
    bf	.L_syRtcGetCountForce_46
.L_syRtcGetCountForce_8e:
    mov.l	@(4,r14),r0
.L_syRtcGetCountForce_90:
    add	#8,r14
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
.L_syRtcGetCountForce_a8:
    .long	_syRtcAicaGetCount
    .balign 32
    .size _syRtcGetCountForce,.-_syRtcGetCountForce

    .section .text.syRtcAicaGetCount,"ax",@progbits
    .align 5
    .global _syRtcAicaGetCount
    .type _syRtcAicaGetCount,@function
_syRtcAicaGetCount:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r15,r14
    mov	r4,r8
    add	#-8,r15
    mov	r14,r9
    mov	#1,r1
    mov.l	r1,@r15
    mov.l	r1,@(4,r15)
    mov.l	.L_syRtcAicaGetCount_74,r1
    mov.l	.L_syRtcAicaGetCount_78,r4
    mov	r9,r5
    mov	#4,r6
    mov	#2,r7
    jsr	@r1
    nop
    add	#8,r15
    tst	r0,r0
    bf	.L_syRtcAicaGetCount_60
    mov.l	@r14,r1
    shll16	r1
    mov.l	@(4,r9),r2
    extu.w	r2,r2
    or	r2,r1
    mov.l	r1,@r8
    mov.l	.L_syRtcAicaGetCount_7c,r8
    mov.l	@r14,r4
    jsr	@r8
    nop
    mov.l	@(4,r9),r4
    jsr	@r8
    nop
    mov	#0,r0
    bra	.L_syRtcAicaGetCount_62
    nop
    .balign 32
.L_syRtcAicaGetCount_60:
    mov	#-1,r0
.L_syRtcAicaGetCount_62:
    add	#8,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.L_syRtcAicaGetCount_74:
    .long	_syG2Read
.L_syRtcAicaGetCount_78:
    .long	0xa0710000
.L_syRtcAicaGetCount_7c:
    .long	_syRtcDbgWriteLog
    .size _syRtcAicaGetCount,.-_syRtcAicaGetCount
#endif

#endif
