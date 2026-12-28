#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.kmyMemCopy,"ax",@progbits
    .align 2
    .global _kmyMemCopy
    .type _kmyMemCopy,@function
    .global _kmiMemCopy8
    .set _kmiMemCopy8,_kmyMemCopy
// @verified - d
_kmyMemCopy:
    mov	r4,r0
    or	r5,r0
    or	r6,r0
    tst	#7,r0
    bf	_kmiMemCopy4
    fschg
    shlr2	r6
    shlr	r6
.Lkmy_copy8:
    fmov	@r5+,fr0
    dt	r6
    fmov	fr0,@r4
    bf.s	.Lkmy_copy8
    add	#8,r4
    rts
    fschg
    .size _kmyMemCopy,.-_kmyMemCopy
    .global _kmiMemCopy4
    .type _kmiMemCopy4,@function
// @verified - d
_kmiMemCopy4:
    shlr2	r6
.Lkmy_copy4:
    mov.l	@r5+,r0
    dt	r6
    mov.l	r0,@r4
    bf.s	.Lkmy_copy4
    add	#4,r4
    rts
    nop
    .size _kmiMemCopy4,.-_kmiMemCopy4
    .global _kmyPurgeCache
    .type _kmyPurgeCache,@function
    .global _kmiPurgeCache
    .set _kmiPurgeCache,_kmyPurgeCache
// @verified - d
_kmyPurgeCache:
    ocbwb	@r4
    rts
    nop
    .size _kmyPurgeCache,.-_kmyPurgeCache
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KMY_CALLBACK_TRAMPOLINE FUN_0c210154
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KMY_CALLBACK_TRAMPOLINE FUN_8c21a2b4
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KMY_CALLBACK_TRAMPOLINE FUN_8c219f34
#else
#define KMY_CALLBACK_TRAMPOLINE FUN_8c21b4b4
#endif
    .global KMY_CALLBACK_TRAMPOLINE
    .type KMY_CALLBACK_TRAMPOLINE,@function
    .global _kmiExCallBackFunc
    .set _kmiExCallBackFunc,KMY_CALLBACK_TRAMPOLINE
// @verified - d
KMY_CALLBACK_TRAMPOLINE:
    sts	fpscr,r0
    mov.l	r0,@-r15
    mov	#16,r1
    shll16	r1
    not	r1,r1
    and	r1,r0
    lds	r0,fpscr
    fmov	fr0,@-r15
    fmov	fr1,@-r15
    fmov	fr2,@-r15
    fmov	fr3,@-r15
    fmov	fr4,@-r15
    fmov	fr5,@-r15
    fmov	fr6,@-r15
    fmov	fr7,@-r15
    fmov	fr8,@-r15
    fmov	fr9,@-r15
    fmov	fr10,@-r15
    fmov	fr11,@-r15
    fmov	fr12,@-r15
    fmov	fr13,@-r15
    fmov	fr14,@-r15
    fmov	fr15,@-r15
    sts.l	macl,@-r15
    sts.l	mach,@-r15
    sts.l	pr,@-r15
    mov	r4,r3
    jsr	@r3
    mov	r5,r4
    lds.l	@r15+,pr
    lds.l	@r15+,mach
    lds.l	@r15+,macl
    fmov	@r15+,fr15
    fmov	@r15+,fr14
    fmov	@r15+,fr13
    fmov	@r15+,fr12
    fmov	@r15+,fr11
    fmov	@r15+,fr10
    fmov	@r15+,fr9
    fmov	@r15+,fr8
    fmov	@r15+,fr7
    fmov	@r15+,fr6
    fmov	@r15+,fr5
    fmov	@r15+,fr4
    fmov	@r15+,fr3
    fmov	@r15+,fr2
    fmov	@r15+,fr1
    fmov	@r15+,fr0
    mov.l	@r15+,r0
    lds	r0,fpscr
    rts
    nop
    .size KMY_CALLBACK_TRAMPOLINE,.-KMY_CALLBACK_TRAMPOLINE

#endif
