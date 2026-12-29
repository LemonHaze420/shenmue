#include "shenmue.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_S2)

    .section .text.dc_disc_start,"ax"
    .global _dc_disc_start
    .type _dc_disc_start,@function
// @verified - d
_dc_disc_start:
    mov.l	.Lmon_1c,r0
    mov.l	.Lmon_20,r1
    mov.l	.Lmon_24,r2
.Lmon_6:
    mov.l	@r0,r3
    mov.l	r3,@r2
    add	#4,r0
    add	#4,r2
    cmp/eq	r0,r1
    bf	.Lmon_6
    mov.l	.Lmon_24,r0
    jmp	@r0
    nop
    bra	.Lmon_28
    nop
.Lmon_1c:
    .long	0xac010100
.Lmon_20:
    .long	0xac014000
.Lmon_24:
    .long	0xac004000
.Lmon_28:
    .rept 108
    .short	0xfffd
    .endr
    mov.l	.Lmon_134,r0
    mov.l	.Lmon_138,r1
    mov.l	r0,@r1
    mov.l	.Lmon_13c,r0
    mov.l	.Lmon_140,r1
    mov.l	r0,@r1
    mov.l	.Lmon_144,r15
    mov.l	.Lmon_148,r0
    ldc	r0,vbr
    stc	sr,r0
    mov.l	.Lmon_14c,r1
    and	r1,r0
    ldc	r0,ssr
    sts	fpscr,r0
    mov.l	.Lmon_150,r1
    or	r1,r0
    lds	r0,fpscr
    nop
    mov.l	.Lmon_1f0,r2
    mova	.Lmon_128,r0
.Lmon_128:
    mov.l	.Lmon_1f4,r3
    add	r0,r2
    mov	r2,r1
    or	r3,r1
    jmp	@r1
    nop
.Lmon_134:
    .long	0x00000808
.Lmon_138:
    .long	0xff00001c
.Lmon_13c:
    .long	0x00000000
.Lmon_140:
    .long	0xff000010
.Lmon_144:
    .long	0xac00fc00
.Lmon_148:
    .long	0x8c00f400
.Lmon_14c:
    .long	0xefffffff
.Lmon_150:
#if SHENMUE_IS_S1 || SHENMUE_KIND == SHENMUE_KIND_GAMEJAM
    .long	0x00100000
#else
    .long	0x00000000
#endif
    rts
    mov	#1,r0
    add	#-4,r15
    mov.l	.Lmon_1f8,r3
    mov.l	.Lmon_1fc,r2
    mov.l	@r3,r4
    shlr2	r4
    shlr	r4
    add	r2,r4
    mov.l	@r4,r4
    mov	r4,r0
    mov.l	r4,@r15
    jmp	@r0
    add	#4,r15
    add	#-20,r15
    mov.l	.Lmon_200,r3
    mova	.Lmon_178,r0
    mov.l	.Lmon_1f4,r14
.Lmon_178:
    add	r0,r3
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    nop
    mov.l	.Lmon_204,r3
    mova	.Lmon_188,r0
    add	r0,r3
.Lmon_188:
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    nop
    mov.l	.Lmon_208,r3
    mova	.Lmon_194,r0
.Lmon_194:
    add	r0,r3
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    nop
    mov.l	.Lmon_20c,r1
    mov	#2,r3
    mov.l	r3,@r1
    mov.l	.Lmon_210,r4
    mov.l	.Lmon_214,r2
    mov.w	@r2,r3
    mov.w	.Lmon_1e8,r0
    cmp/eq	r0,r3
    bf	.Lmon_1b6
    mov.w	.Lmon_1ea,r1
    bra	.Lmon_1be
    mov.l	r1,@r4
.Lmon_1b6:
    mov.l	.Lmon_218,r1
    mov.b	@r1,r3
    extu.b	r3,r3
    mov.l	r3,@r4
.Lmon_1be:
    mov.l	.Lmon_21c,r2
    mova	.Lmon_1c4,r0
    add	r0,r2
.Lmon_1c4:
    mov.l	.Lmon_220,r3
    mov	r2,r1
    mov.l	.Lmon_224,r2
    mova	.Lmon_1d4,r0
    add	r3,r1
    mov.l	r1,@r2
    mov.l	.Lmon_228,r3
    add	r0,r3
.Lmon_1d4:
    mov.l	.Lmon_22c,r0
    mov	#0,r10
    mov.l	.Lmon_230,r2
    mov	#3,r9
    add	r0,r3
    mov.l	r3,@r2
    mov.l	.Lmon_234,r12
    mov.w	.Lmon_1ec,r13
    bra	.Lmon_262
    mov	r10,r11
.Lmon_1e8:
    .short	0x3030
.Lmon_1ea:
    .short	0x008f
.Lmon_1ec:
    .short	0x00ff
    .short	0xfffd
.Lmon_1f0:
    .long	0x00000048
.Lmon_1f4:
    .long	0xa0000000
.Lmon_1f8:
    .long	0x8c00fa18
.Lmon_1fc:
    .long	0x8c00f5c0
.Lmon_200:
    .long	0x00000910
.Lmon_204:
    .long	0x00000910
.Lmon_208:
    .long	0x00000a84
.Lmon_20c:
    .long	0xac00f718
.Lmon_210:
    .long	0xac00f71c
.Lmon_214:
    .long	0x8c000070
.Lmon_218:
    .long	0xa30100c0
.Lmon_21c:
    .long	0xffffff3c
.Lmon_220:
    .long	0x00001ab0
.Lmon_224:
    .long	0xac00f700
.Lmon_228:
    .long	0xffffff2c
.Lmon_22c:
    .long	0x00001af8
.Lmon_230:
    .long	0xac00f704
.Lmon_234:
    .long	0x00020000
.Lmon_238:
    mov.l	.Lmon_32c,r3
    mova	.Lmon_23c,r0
.Lmon_23c:
    add	r0,r3
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    mov	r13,r4
    mov	r12,r4
.Lmon_248:
    dt	r4
    bf	.Lmon_248
    mov.l	.Lmon_330,r2
    mova	.Lmon_250,r0
.Lmon_250:
    add	r0,r2
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    mov	#0,r4
    mov	r12,r4
.Lmon_25c:
    dt	r4
    bf	.Lmon_25c
    add	#1,r11
.Lmon_262:
    cmp/ge	r9,r11
    bf	.Lmon_238
    mov.l	.Lmon_334,r2
    mova	.Lmon_26c,r0
    add	r0,r2
.Lmon_26c:
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    nop
    mov.l	.Lmon_338,r2
    mov	#1,r12
    mov.b	r12,@r2
    mov.l	.Lmon_33c,r11
    mov.l	.Lmon_340,r8
    mov.l	r10,@r11
    mov.l	r10,@r15
.Lmon_282:
    mov.l	.Lmon_344,r2
    mova	.Lmon_288,r0
    add	r0,r2
.Lmon_288:
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    nop
    mov.l	.Lmon_348,r3
    mova	.Lmon_29c,r0
    mov.l	@r15,r10
    mov	r13,r9
    add	r0,r3
    and	r12,r10
.Lmon_29c:
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    mov	r10,r4
    tst	r0,r0
    bt	.Lmon_2ba
    mov.l	.Lmon_34c,r9
    mova	.Lmon_2ac,r0
.Lmon_2ac:
    mov	r15,r5
    add	r0,r9
    add	#4,r5
    or	r14,r9
    jsr	@r9
    mov	r10,r4
    mov	r0,r9
.Lmon_2ba:
    cmp/eq	r13,r9
    bt	.Lmon_2d0
    mov.l	.Lmon_350,r2
    mova	.Lmon_2c4,r0
    add	r0,r2
.Lmon_2c4:
    mov	r15,r5
    mov	r2,r3
    add	#4,r5
    or	r14,r3
    jsr	@r3
    mov	r9,r4
.Lmon_2d0:
    mov.l	@r11,r2
    tst	r2,r2
    bf	.Lmon_324
    mov.l	.Lmon_354,r3
    mov.l	@r3,r0
    tst	#128,r0
    bt	.Lmon_324
    mov.l	@r8,r1
    tst	r1,r1
    bt	.Lmon_2f2
    mov.l	.Lmon_358,r2
    mova	.Lmon_2e8,r0
.Lmon_2e8:
    add	r0,r2
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    nop
.Lmon_2f2:
    mov.l	.Lmon_35c,r2
    mova	.Lmon_2f8,r0
    add	r0,r2
.Lmon_2f8:
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    mov	r13,r4
    mov.l	.Lmon_360,r2
    mova	.Lmon_304,r0
.Lmon_304:
    add	r0,r2
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    nop
    mov.l	@r8,r2
    tst	r2,r2
    bt	.Lmon_322
    mov.l	.Lmon_364,r2
    mova	.Lmon_318,r0
.Lmon_318:
    add	r0,r2
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    nop
.Lmon_322:
    mov.l	r12,@r11
.Lmon_324:
    mov.l	@r15,r2
    add	#1,r2
    bra	.Lmon_282
    mov.l	r2,@r15
.Lmon_32c:
    .long	0x000007ea
.Lmon_330:
    .long	0x000007d6
.Lmon_334:
    .long	0x000003c4
.Lmon_338:
    .long	0xac00f710
.Lmon_33c:
    .long	0xac00f714
.Lmon_340:
    .long	0xac00f708
.Lmon_344:
    .long	0x0000034c
.Lmon_348:
    .long	0x000005fe
.Lmon_34c:
    .long	0x000000fe
.Lmon_350:
    .long	0x0000013e
.Lmon_354:
    .long	0xac00f71c
.Lmon_358:
    .long	0x00000dfe
.Lmon_35c:
    .long	0x0000072e
.Lmon_360:
    .long	0x00000736
.Lmon_364:
    .long	0x00000d70
    mov.l	.Lmon_458,r3
    mov.w	.Lmon_450,r2
    mov.l	@r3,r4
    mov.l	.Lmon_45c,r5
    cmp/eq	r2,r4
    bf	.Lmon_37e
    mov.l	@r5,r0
    shar	r0
    shar	r0
    shll16	r0
    or	r0,r4
.Lmon_37e:
    mov.w	.Lmon_452,r3
    cmp/eq	r3,r4
    bf	.Lmon_38e
    mov.l	.Lmon_460,r2
    mov	#-3,r1
    mov.l	@r2,r0
    and	r1,r0
    mov.l	r0,@r2
.Lmon_38e:
    mov.l	.Lmon_464,r6
    tst	r4,r4
    bf	.Lmon_396
    mov.l	@r6,r4
.Lmon_396:
    mov.l	.Lmon_468,r3
    mov	#124,r0
    mov.l	@r3,r2
    mov.l	r4,@(r0,r2)
    mov	#0,r4
    mov.l	r4,@r6
    mov.l	.Lmon_46c,r2
    mov.l	r4,@r2
    rts
    mov.l	r4,@r5
    mov.l	r14,@-r15
    mov	#1,r3
    mov.l	r13,@-r15
    mova	.Lmon_3c4,r0
    mov.l	r12,@-r15
    mov	r5,r13
    mov.l	.Lmon_470,r2
    mov	r4,r14
    sts.l	pr,@-r15
    mov.l	r3,@r2
    mov.l	.Lmon_478,r3
    mov.l	.Lmon_474,r12
    add	r0,r3
.Lmon_3c4:
    mov	r3,r1
    or	r12,r1
    jsr	@r1
    mov	r13,r5
    tst	r14,r14
    bf	.Lmon_3f6
    mov.b	@r13,r0
    extu.b	r0,r0
    cmp/eq	#41,r0
    bt	.Lmon_3f6
    mov.l	.Lmon_47c,r2
    mova	.Lmon_3dc,r0
.Lmon_3dc:
    add	r0,r2
    mov	r2,r3
    or	r12,r3
    jsr	@r3
    mov	r13,r4
    mov.l	.Lmon_480,r2
    mova	.Lmon_3ec,r0
    add	r0,r2
.Lmon_3ec:
    mov	r2,r3
    or	r3,r12
    jsr	@r12
    nop
    mov.w	.Lmon_454,r14
.Lmon_3f6:
    lds.l	@r15+,pr
    mov	r14,r0
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.b	@(1,r5),r0
    mov	r4,r13
    mov.l	.Lmon_474,r14
    extu.b	r0,r0
    and	#240,r0
    cmp/eq	#0,r0
    bt.s	.Lmon_430
    mov	#7,r4
    cmp/eq	#16,r0
    bt	.Lmon_490
    cmp/eq	#32,r0
    bt	.Lmon_4b0
    cmp/eq	#48,r0
    bt	.Lmon_4d0
    mov.w	.Lmon_456,r1
    cmp/eq	r1,r0
    bt	.Lmon_4f6
    bra	.Lmon_58e
    nop
.Lmon_430:
    mov.l	.Lmon_484,r3
    mova	.Lmon_434,r0
.Lmon_434:
    add	r0,r3
    mov	r3,r2
    mov.l	.Lmon_488,r3
    or	r14,r2
    mov.l	@r3,r5
    mov	#64,r6
    jsr	@r2
    mov	r13,r4
    mov.l	.Lmon_48c,r2
    mova	.Lmon_448,r0
.Lmon_448:
    add	r0,r2
    mov	r2,r3
    bra	.Lmon_4ee
    or	r3,r14
.Lmon_450:
    .short	0x0160
.Lmon_452:
    .short	0x01c0
.Lmon_454:
    .short	0x00ff
.Lmon_456:
    .short	0x00f0
.Lmon_458:
    .long	0x8c00fa18
.Lmon_45c:
    .long	0xff000020
.Lmon_460:
    .long	0xffa00040
.Lmon_464:
    .long	0xff000024
.Lmon_468:
    .long	0x8c00fa1c
.Lmon_46c:
    .long	0xff000028
.Lmon_470:
    .long	0xac00f714
.Lmon_474:
    .long	0xa0000000
.Lmon_478:
    .long	0x00000526
.Lmon_47c:
    .long	0x00000fd8
.Lmon_480:
    .long	0x00000fa0
.Lmon_484:
    .long	0x00000520
.Lmon_488:
    .long	0xac00f700
.Lmon_48c:
    .long	0x0000057c
.Lmon_490:
    mov.b	@(1,r5),r0
    extu.b	r0,r0
    and	r4,r0
    mov.l	r0,@(4,r15)
    mov.l	@(4,r5),r3
    mov.l	r3,@r15
    mov.w	@(2,r5),r0
    mov.l	.Lmon_59c,r3
    extu.w	r0,r7
    mova	.Lmon_4a4,r0
.Lmon_4a4:
    add	r0,r3
    mov.l	@r15,r6
    mov	r3,r2
    or	r2,r14
    bra	.Lmon_4ee
    mov.l	@(4,r15),r5
.Lmon_4b0:
    mov.b	@(1,r5),r0
    extu.b	r0,r0
    and	r4,r0
    mov.l	r0,@r15
    mov.l	@(4,r5),r3
    mov.l	r3,@(4,r15)
    mov.w	@(2,r5),r0
    mov.l	.Lmon_5a0,r3
    extu.w	r0,r7
    mova	.Lmon_4c4,r0
.Lmon_4c4:
    add	r0,r3
    mov.l	@(4,r15),r6
    mov	r3,r2
    or	r2,r14
    bra	.Lmon_4ee
    mov.l	@r15,r5
.Lmon_4d0:
    mov.b	@(1,r5),r0
    extu.b	r0,r0
    and	r4,r0
    mov.l	r0,@r15
    mov.l	@(4,r5),r3
    mov.l	r3,@(4,r15)
    mov.w	@(2,r5),r0
    mov.l	.Lmon_5a4,r3
    extu.w	r0,r7
    mova	.Lmon_4e4,r0
.Lmon_4e4:
    add	r0,r3
    mov.l	@(4,r15),r6
    mov.l	@r15,r5
    mov	r3,r2
    or	r2,r14
.Lmon_4ee:
    jsr	@r14
    mov	r13,r4
    bra	.Lmon_58e
    nop
.Lmon_4f6:
    mov.l	.Lmon_5a8,r2
    mova	.Lmon_4fc,r0
    add	r0,r2
.Lmon_4fc:
    mov.w	.Lmon_598,r4
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    nop
    mov.l	.Lmon_5ac,r2
    mova	.Lmon_50c,r0
    add	r0,r2
.Lmon_50c:
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    mov	r13,r4
    mov.l	.Lmon_5b0,r3
    mov.l	@r3,r2
    tst	r2,r2
    bt	.Lmon_52a
    mov.l	.Lmon_5b4,r2
    mova	.Lmon_520,r0
.Lmon_520:
    add	r0,r2
    mov	r2,r1
    or	r14,r1
    jsr	@r1
    nop
.Lmon_52a:
    mov.l	.Lmon_5b8,r3
    mova	.Lmon_530,r0
    add	r0,r3
.Lmon_530:
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    nop
    mov.l	.Lmon_5b0,r1
    mov.l	@r1,r3
    tst	r3,r3
    bt	.Lmon_54e
    mov.l	.Lmon_5bc,r3
    mova	.Lmon_544,r0
.Lmon_544:
    add	r0,r3
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    nop
.Lmon_54e:
    mov.l	.Lmon_5c0,r1
    mov	#124,r0
    mov.l	.Lmon_5c4,r2
    mov.l	@r1,r3
    mov.l	@(r0,r3),r3
    mov	r13,r0
    cmp/eq	#1,r0
    mov.l	r3,@r2
    bf	.Lmon_58e
    mov.l	.Lmon_5c8,r1
    mova	.Lmon_564,r0
.Lmon_564:
    add	r0,r1
    mov	r1,r3
    or	r14,r3
    jsr	@r3
    mov	#0,r13
    tst	r0,r0
    bt	.Lmon_580
    mov.l	.Lmon_5cc,r13
    mova	.Lmon_578,r0
    add	r0,r13
.Lmon_578:
    or	r14,r13
    jsr	@r13
    nop
    mov	r0,r13
.Lmon_580:
    mov.l	.Lmon_5d0,r3
    mova	.Lmon_584,r0
.Lmon_584:
    add	r0,r3
    mov	r3,r2
    or	r2,r14
    jsr	@r14
    extu.b	r13,r4
.Lmon_58e:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lmon_598:
    .short	0x00ff
    .short	0xfffd
.Lmon_59c:
    .long	0x000001de
.Lmon_5a0:
    .long	0x00000290
.Lmon_5a4:
    .long	0x0000031a
.Lmon_5a8:
    .long	0x0000052a
.Lmon_5ac:
    .long	0x000004b8
.Lmon_5b0:
    .long	0xac00f708
.Lmon_5b4:
    .long	0x00000bc6
.Lmon_5b8:
    .long	0x0000090c
.Lmon_5bc:
    .long	0x00000b44
.Lmon_5c0:
    .long	0x8c00fa1c
.Lmon_5c4:
    .long	0x8c00f400
.Lmon_5c8:
    .long	0x00001586
.Lmon_5cc:
    .long	0x00001586
.Lmon_5d0:
    .long	0x000015a8
    mov.l	r14,@-r15
    mov.l	.Lmon_6c4,r4
    mov.w	.Lmon_6c0,r2
    mov.l	@r4,r3
    tst	r2,r3
    add	#1,r3
    bf.s	.Lmon_62c
    mov.l	r3,@r4
    mov.l	.Lmon_6c8,r4
    mov.l	.Lmon_6cc,r14
    mov.l	@r4,r3
    tst	r3,r3
    bf	.Lmon_5f6
    mov.b	@r14,r3
    shll	r3
    bra	.Lmon_5fe
    mov.b	r3,@r14
.Lmon_5f6:
    mov.b	@r14,r0
    extu.b	r0,r0
    shlr	r0
    mov.b	r0,@r14
.Lmon_5fe:
    mov.b	@r14,r3
    tst	r3,r3
    bf	.Lmon_618
    mov.l	@r4,r2
    tst	r2,r2
    bt	.Lmon_60e
    bra	.Lmon_610
    mov	#1,r3
.Lmon_60e:
    mov.w	.Lmon_6c2,r3
.Lmon_610:
    mov.b	r3,@r14
    mov.l	@r4,r1
    not	r1,r1
    mov.l	r1,@r4
.Lmon_618:
    mov.l	.Lmon_6d0,r3
    mova	.Lmon_61c,r0
.Lmon_61c:
    mov.b	@r14,r4
    add	r0,r3
    mov.l	.Lmon_6d4,r2
    mov	r3,r1
    extu.b	r4,r4
    or	r2,r1
    jmp	@r1
    mov.l	@r15+,r14
.Lmon_62c:
    rts
    mov.l	@r15+,r14
    sts.l	pr,@-r15
    mov.l	.Lmon_6d8,r3
    mov	#0,r4
    mov.l	r4,@r3
    mov.l	.Lmon_6dc,r2
    mov.l	r4,@r2
    mov.l	.Lmon_6e0,r1
    mov.l	@r1,r0
    and	#7,r0
    cmp/eq	#7,r0
    bt.s	.Lmon_660
    mov	r0,r4
    mov.l	.Lmon_6e4,r3
    mova	.Lmon_64c,r0
.Lmon_64c:
    add	r0,r3
    mov.l	.Lmon_6d4,r0
    or	r0,r3
    jsr	@r3
    nop
    tst	r0,r0
    bf	.Lmon_660
    mov.l	.Lmon_6d8,r2
    mov	#1,r3
    mov.l	r3,@r2
.Lmon_660:
    mov.l	.Lmon_6e8,r1
    mova	.Lmon_664,r0
.Lmon_664:
    mov.l	.Lmon_6d4,r3
    add	r0,r1
    mov.l	.Lmon_6ec,r5
    mov	r1,r2
    or	r3,r2
    jsr	@r2
    mov	#0,r4
    tst	r0,r0
    bf	.Lmon_67c
    mov.l	.Lmon_6dc,r3
    mov	#1,r2
    mov.l	r2,@r3
.Lmon_67c:
    lds.l	@r15+,pr
    rts
    nop
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    sts.l	macl,@-r15
    add	#-8,r15
    mov.l	r4,@r15
    mov	r7,r14
    mov.l	.Lmon_6f0,r4
    mov.l	r5,@(4,r15)
    mov.l	@(4,r15),r0
    cmp/eq	#1,r0
    bt.s	.Lmon_6a6
    mov	#0,r5
    cmp/eq	#2,r0
    bt	.Lmon_6f4
    cmp/eq	#4,r0
    bt	.Lmon_70e
    bra	.Lmon_724
    nop
.Lmon_6a6:
    cmp/pl	r14
    mov	r6,r7
    mov	r4,r0
    bf.s	.Lmon_724
    mov	r5,r4
.Lmon_6b0:
    mov.b	@r7+,r3
    add	#1,r4
    cmp/ge	r14,r4
    mov.b	r3,@r0
    bf.s	.Lmon_6b0
    add	#1,r0
    bra	.Lmon_724
    nop
.Lmon_6c0:
    .short	0x0fff
.Lmon_6c2:
    .short	0x0080
.Lmon_6c4:
    .long	0xac00f720
.Lmon_6c8:
    .long	0xac00f724
.Lmon_6cc:
    .long	0xac00f710
.Lmon_6d0:
    .long	0x0000040a
.Lmon_6d4:
    .long	0xa0000000
.Lmon_6d8:
    .long	0xac00f708
.Lmon_6dc:
    .long	0xac00f70c
.Lmon_6e0:
    .long	0xac00f71c
.Lmon_6e4:
    .long	0x000008f0
.Lmon_6e8:
    .long	0x0000142c
.Lmon_6ec:
    .long	0x0001c200
.Lmon_6f0:
    .long	0xac007800
.Lmon_6f4:
    cmp/pl	r14
    mov	r6,r0
    mov	r4,r7
    bf.s	.Lmon_724
    mov	r5,r4
.Lmon_6fe:
    mov.w	@r0+,r2
    add	#1,r4
    cmp/ge	r14,r4
    mov.w	r2,@r7
    bf.s	.Lmon_6fe
    add	#2,r7
    bra	.Lmon_724
    nop
.Lmon_70e:
    cmp/pl	r14
    mov	r6,r0
    mov	r4,r7
    bf.s	.Lmon_724
    mov	r5,r4
.Lmon_718:
    mov.l	@r0+,r3
    add	#1,r4
    cmp/ge	r14,r4
    mov.l	r3,@r7
    bf.s	.Lmon_718
    add	#4,r7
.Lmon_724:
    mov.l	.Lmon_908,r2
    mova	.Lmon_728,r0
.Lmon_728:
    mov.l	@(4,r15),r6
    add	r0,r2
    mov.l	.Lmon_90c,r3
    mov	r2,r1
    mul.l	r14,r6
    mov.l	.Lmon_910,r5
    or	r3,r1
    sts	macl,r6
    jsr	@r1
    mov.l	@r15,r4
    mov.l	.Lmon_914,r3
    mova	.Lmon_740,r0
.Lmon_740:
    mov.l	.Lmon_90c,r2
    add	r0,r3
    mov.l	@r15,r4
    mov	r3,r1
    or	r2,r1
    add	#8,r15
    lds.l	@r15+,macl
    lds.l	@r15+,pr
    jmp	@r1
    mov.l	@r15+,r14
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    sts.l	macl,@-r15
    add	#-8,r15
    mov.l	.Lmon_918,r3
    mova	.Lmon_76c,r0
    mov	r7,r14
    mov.l	r4,@r15
    add	r0,r3
    mov.l	r5,@(4,r15)
    mov	r6,r13
.Lmon_76c:
    mov	r5,r6
    mov.l	.Lmon_90c,r2
    mul.l	r14,r6
    mov.l	.Lmon_910,r5
    mov	r3,r1
    or	r2,r1
    sts	macl,r6
    jsr	@r1
    mov.l	@r15,r4
    mov.l	.Lmon_91c,r3
    mova	.Lmon_784,r0
    add	r0,r3
.Lmon_784:
    mov.l	.Lmon_90c,r2
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    mov.l	@r15,r4
    tst	r14,r14
    bt	.Lmon_7f2
    mov.l	@(4,r15),r0
    mov.l	.Lmon_910,r4
    cmp/eq	#1,r0
    bt.s	.Lmon_7a8
    mov	#0,r5
    cmp/eq	#2,r0
    bt	.Lmon_7c2
    cmp/eq	#4,r0
    bt	.Lmon_7dc
    bra	.Lmon_7f2
    nop
.Lmon_7a8:
    cmp/pl	r14
    mov	r13,r7
    mov	r4,r6
    bf.s	.Lmon_7f2
    mov	r5,r4
.Lmon_7b2:
    mov.b	@r6+,r3
    add	#1,r4
    cmp/ge	r14,r4
    mov.b	r3,@r7
    bf.s	.Lmon_7b2
    add	#1,r7
    bra	.Lmon_7f2
    nop
.Lmon_7c2:
    cmp/pl	r14
    mov	r13,r6
    mov	r4,r7
    bf.s	.Lmon_7f2
    mov	r5,r4
.Lmon_7cc:
    mov.w	@r7+,r2
    add	#1,r4
    cmp/ge	r14,r4
    mov.w	r2,@r6
    bf.s	.Lmon_7cc
    add	#2,r6
    bra	.Lmon_7f2
    nop
.Lmon_7dc:
    cmp/pl	r14
    mov	r13,r6
    mov	r4,r7
    bf.s	.Lmon_7f2
    mov	r5,r4
.Lmon_7e6:
    mov.l	@r7+,r3
    add	#1,r4
    cmp/ge	r14,r4
    mov.l	r3,@r6
    bf.s	.Lmon_7e6
    add	#4,r6
.Lmon_7f2:
    add	#8,r15
    lds.l	@r15+,macl
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	.Lmon_920,r3
    mova	.Lmon_814,r0
    mov	r7,r14
    mov.l	r4,@r15
    add	r0,r3
    mov.l	r5,@(4,r15)
    mov	r6,r13
.Lmon_814:
    mov	r5,r6
    mov.l	.Lmon_90c,r2
    mov.l	.Lmon_910,r5
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    mov.l	@r15,r4
    mov.l	.Lmon_924,r3
    mova	.Lmon_828,r0
    add	r0,r3
.Lmon_828:
    mov.l	.Lmon_90c,r2
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    mov.l	@r15,r4
    tst	r14,r14
    bt	.Lmon_890
    mov.l	@(4,r15),r0
    mov.l	.Lmon_910,r4
    cmp/eq	#1,r0
    bt.s	.Lmon_84c
    mov	#0,r5
    cmp/eq	#2,r0
    bt	.Lmon_864
    cmp/eq	#4,r0
    bt	.Lmon_87c
    bra	.Lmon_890
    nop
.Lmon_84c:
    mov.b	@r4,r6
    cmp/pl	r14
    mov	r13,r7
    bf.s	.Lmon_890
    mov	r5,r4
.Lmon_856:
    add	#1,r4
    mov.b	r6,@r7
    cmp/ge	r14,r4
    bf.s	.Lmon_856
    add	#1,r7
    bra	.Lmon_890
    nop
.Lmon_864:
    mov.w	@r4,r7
    cmp/pl	r14
    mov	r13,r6
    bf.s	.Lmon_890
    mov	r5,r4
.Lmon_86e:
    add	#1,r4
    mov.w	r7,@r6
    cmp/ge	r14,r4
    bf.s	.Lmon_86e
    add	#2,r6
    bra	.Lmon_890
    nop
.Lmon_87c:
    mov.l	@r4,r7
    cmp/pl	r14
    mov	r13,r6
    bf.s	.Lmon_890
    mov	r5,r4
.Lmon_886:
    add	#1,r4
    mov.l	r7,@r6
    cmp/ge	r14,r4
    bf.s	.Lmon_886
    add	#4,r6
.Lmon_890:
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lmon_928,r2
    mov.l	r4,@r15
    mov.l	@r2,r3
    tst	r3,r3
    bt.s	.Lmon_8c2
    mov	#0,r4
    mov.l	@r15,r3
    tst	r3,r3
    bf	.Lmon_8c2
    mov.l	.Lmon_92c,r3
    mova	.Lmon_8b4,r0
.Lmon_8b4:
    mov.l	.Lmon_90c,r2
    add	r0,r3
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    nop
    mov	r0,r4
.Lmon_8c2:
    mov.l	.Lmon_930,r2
    mov.l	@r2,r3
    tst	r3,r3
    bt	.Lmon_8e2
    mov.l	@r15,r0
    cmp/eq	#1,r0
    bf	.Lmon_8e2
    mov.l	.Lmon_934,r2
    mova	.Lmon_8d4,r0
.Lmon_8d4:
    mov.l	.Lmon_90c,r3
    add	r0,r2
    mov	r2,r1
    or	r3,r1
    jsr	@r1
    nop
    mov	r0,r4
.Lmon_8e2:
    add	#4,r15
    lds.l	@r15+,pr
    rts
    mov	r4,r0
    sts.l	pr,@-r15
    add	#-8,r15
    mov.l	r4,@(4,r15)
    mov.l	r5,@r15
    mov.l	@(4,r15),r3
    tst	r3,r3
    bt	.Lmon_93c
    mov.l	.Lmon_938,r3
    mova	.Lmon_8fc,r0
.Lmon_8fc:
    mov.l	.Lmon_90c,r2
    add	r0,r3
    mov	r3,r1
    bra	.Lmon_946
    nop
    .short	0xfffd
.Lmon_908:
    .long	0x0000022c
.Lmon_90c:
    .long	0xa0000000
.Lmon_910:
    .long	0xac007800
.Lmon_914:
    .long	0x00000284
.Lmon_918:
    .long	0x00000220
.Lmon_91c:
    .long	0x00000240
.Lmon_920:
    .long	0x00000178
.Lmon_924:
    .long	0x0000019c
.Lmon_928:
    .long	0xac00f708
.Lmon_92c:
    .long	0x00000876
.Lmon_930:
    .long	0xac00f70c
.Lmon_934:
    .long	0x000010ac
.Lmon_938:
    .long	0x000010ac
.Lmon_93c:
    mov.l	.Lmon_a54,r3
    mova	.Lmon_940,r0
.Lmon_940:
    mov.l	.Lmon_a58,r2
    add	r0,r3
    mov	r3,r1
.Lmon_946:
    or	r2,r1
    jsr	@r1
    mov.l	@r15,r4
    add	#8,r15
    lds.l	@r15+,pr
    rts
    nop
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	r4,@(8,r15)
    mov.l	r5,@(4,r15)
    mov.l	r6,@r15
    mov.l	@(8,r15),r3
    tst	r3,r3
    bt	.Lmon_972
    mov.l	.Lmon_a5c,r3
    mova	.Lmon_968,r0
.Lmon_968:
    mov.l	.Lmon_a58,r2
    add	r0,r3
    mov	r3,r1
    bra	.Lmon_97c
    nop
.Lmon_972:
    mov.l	.Lmon_a60,r3
    mova	.Lmon_978,r0
    add	r0,r3
.Lmon_978:
    mov.l	.Lmon_a58,r2
    mov	r3,r1
.Lmon_97c:
    mov.l	@r15,r5
    or	r2,r1
    jsr	@r1
    mov.l	@(4,r15),r4
    add	#12,r15
    lds.l	@r15+,pr
    rts
    nop
    sts.l	pr,@-r15
    add	#-12,r15
    mov.l	r4,@(8,r15)
    mov.l	r5,@(4,r15)
    mov.l	r6,@r15
    mov.l	@(8,r15),r3
    tst	r3,r3
    bt	.Lmon_9aa
    mov.l	.Lmon_a64,r3
    mova	.Lmon_9a0,r0
.Lmon_9a0:
    mov.l	.Lmon_a58,r2
    add	r0,r3
    mov	r3,r1
    bra	.Lmon_9b4
    nop
.Lmon_9aa:
    mov.l	.Lmon_a68,r3
    mova	.Lmon_9b0,r0
    add	r0,r3
.Lmon_9b0:
    mov.l	.Lmon_a58,r2
    mov	r3,r1
.Lmon_9b4:
    mov.l	@r15,r5
    or	r2,r1
    jsr	@r1
    mov.l	@(4,r15),r4
    add	#12,r15
    lds.l	@r15+,pr
    rts
    nop
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r4,r3
    tst	r3,r3
    bt.s	.Lmon_9de
    mov.l	r4,@r15
    mov.l	.Lmon_a6c,r3
    mova	.Lmon_9d4,r0
.Lmon_9d4:
    mov.l	.Lmon_a58,r2
    add	r0,r3
    mov	r3,r1
    bra	.Lmon_9e8
    nop
.Lmon_9de:
    mov.l	.Lmon_a70,r3
    mova	.Lmon_9e4,r0
    add	r0,r3
.Lmon_9e4:
    mov.l	.Lmon_a58,r2
    mov	r3,r1
.Lmon_9e8:
    or	r2,r1
    jsr	@r1
    nop
    add	#4,r15
    lds.l	@r15+,pr
    rts
    nop
    cmp/pl	r6
    mov	r5,r7
    mov	r4,r0
    bf.s	.Lmon_a0c
    mov	#0,r4
.Lmon_a00:
    mov.l	@r7+,r3
    add	#1,r4
    cmp/ge	r6,r4
    mov.l	r3,@r0
    bf.s	.Lmon_a00
    add	#4,r0
.Lmon_a0c:
    rts
    nop
    cmp/pl	r6
    mov	r4,r7
    bf.s	.Lmon_a22
    mov	#0,r4
.Lmon_a18:
    add	#1,r4
    mov.l	r5,@r7
    cmp/ge	r6,r4
    bf.s	.Lmon_a18
    add	#4,r7
.Lmon_a22:
    rts
    nop
    mov.l	.Lmon_a74,r1
    mov.w	.Lmon_a50,r3
    mov.l	@r1,r2
    cmp/eq	r3,r2
    bt	.Lmon_a36
    mov.l	.Lmon_a78,r3
    not	r4,r4
    mov.b	r4,@r3
.Lmon_a36:
    rts
    nop
    mov.l	.Lmon_a80,r3
    mova	.Lmon_a44,r0
    mov.l	.Lmon_a7c,r2
    mov.l	.Lmon_a84,r1
    mov.l	r3,@r2
.Lmon_a44:
    mov.l	.Lmon_a58,r3
    add	r0,r1
    mov	r1,r0
    or	r3,r0
    jmp	@r0
    nop
.Lmon_a50:
    .short	0x008f
    .short	0xfffd
.Lmon_a54:
    .long	0x0000083e
.Lmon_a58:
    .long	0xa0000000
.Lmon_a5c:
    .long	0x000010b4
.Lmon_a60:
    .long	0x0000094e
.Lmon_a64:
    .long	0x00001040
.Lmon_a68:
    .long	0x00000838
.Lmon_a6c:
    .long	0x00000fd0
.Lmon_a70:
    .long	0x000009a8
.Lmon_a74:
    .long	0xac00f71c
.Lmon_a78:
    .long	0xa30100a0
.Lmon_a7c:
    .long	0x8c00e078
.Lmon_a80:
    .long	0x0c020000
.Lmon_a84:
    .long	0x000003f8
    mov.l	.Lmon_b9c,r3
    mov	#0,r4
    mov.l	r4,@r3
    mov.l	.Lmon_ba0,r2
    mov.l	r4,@r2
    mov.l	.Lmon_ba4,r1
    rts
    mov.l	r4,@r1
    mov.l	r14,@-r15
    mova	.Lmon_aa4,r0
    mov.l	r13,@-r15
    sts.l	pr,@-r15
    mov.l	.Lmon_bac,r3
    mov.l	.Lmon_ba8,r14
.Lmon_aa4:
    add	r0,r3
    mov.w	.Lmon_b96,r6
    mov.l	.Lmon_bb0,r4
    mov	r3,r2
    or	r14,r2
    jsr	@r2
    mov	#0,r5
    mov.l	.Lmon_bb4,r3
    mova	.Lmon_ab8,r0
    add	r0,r3
.Lmon_ab8:
    mov.w	.Lmon_b98,r6
    mov	r3,r2
    mov.l	.Lmon_bb8,r4
    or	r14,r2
    jsr	@r2
    mov	#0,r5
    mov.l	.Lmon_bc0,r3
    mova	.Lmon_acc,r0
    mov.l	.Lmon_bbc,r13
    add	r0,r3
.Lmon_acc:
    mov.l	.Lmon_bc4,r5
    mova	.Lmon_ad8,r0
    mov	r3,r2
    or	r14,r2
    add	r0,r5
    mov	#8,r6
.Lmon_ad8:
    jsr	@r2
    mov	r13,r4
    mov.l	.Lmon_bc8,r3
    mova	.Lmon_ae0,r0
.Lmon_ae0:
    mov.l	.Lmon_bcc,r2
    add	r0,r3
    mova	.Lmon_ae8,r0
    add	r0,r2
.Lmon_ae8:
    sub	r2,r3
    mov.l	.Lmon_bd0,r2
    add	r13,r3
    mov.l	r2,@r3
    mova	.Lmon_af4,r0
    mov.l	.Lmon_bd4,r3
.Lmon_af4:
    mov.l	.Lmon_bd8,r2
    add	r0,r3
    mova	.Lmon_afc,r0
    mov.l	r13,@r3
.Lmon_afc:
    mov.l	.Lmon_bdc,r3
    add	r0,r2
    mova	.Lmon_b08,r0
    mov.l	r3,@r2
    mov.l	.Lmon_be0,r2
    add	r0,r2
.Lmon_b08:
    mov.l	.Lmon_be4,r13
    mova	.Lmon_b14,r0
    mov	r2,r3
    or	r14,r3
    add	r0,r13
    mov	#8,r6
.Lmon_b14:
    mov.l	.Lmon_be8,r4
    jsr	@r3
    mov	r13,r5
    mov.l	.Lmon_bec,r2
    mova	.Lmon_b20,r0
    add	r0,r2
.Lmon_b20:
    mov.l	.Lmon_bf0,r4
    mov	r2,r3
    mov	#8,r6
    or	r14,r3
    jsr	@r3
    mov	r13,r5
    mov.l	.Lmon_bf4,r2
    mova	.Lmon_b30,r0
.Lmon_b30:
    add	r0,r2
    mov.l	.Lmon_bf8,r4
    mov	r2,r3
    mov	#8,r6
    or	r3,r14
    jsr	@r14
    mov	r13,r5
    mov.l	.Lmon_bfc,r6
    mova	.Lmon_b44,r0
    add	r0,r6
.Lmon_b44:
    mov.l	.Lmon_c04,r4
    mova	.Lmon_b4c,r0
    mov.l	.Lmon_c00,r5
    add	r0,r4
.Lmon_b4c:
    mov.l	.Lmon_c08,r3
    mova	.Lmon_b50,r0
.Lmon_b50:
    add	r0,r3
    mov.l	.Lmon_be8,r2
    sub	r3,r4
    mov	r6,r3
    and	r5,r3
    add	r4,r2
    mov.l	r3,@r2
    and	r5,r6
    mov.l	.Lmon_bf0,r2
    mova	.Lmon_b70,r0
    add	r4,r2
    mov.l	r6,@r2
    mov.l	.Lmon_c0c,r2
    mov.l	.Lmon_bf8,r3
    add	r0,r2
    add	r3,r4
.Lmon_b70:
    mov	r2,r1
    and	r1,r5
    mov.l	r5,@r4
    mov	#66,r6
    mov.l	.Lmon_c10,r4
    mov	#0,r5
.Lmon_b7c:
    mov.l	.Lmon_c14,r3
    mova	.Lmon_b80,r0
.Lmon_b80:
    add	#1,r5
    add	r0,r3
    cmp/ge	r6,r5
    mov	r3,r2
    mov.l	r3,@r4
    bf.s	.Lmon_b7c
    add	#4,r4
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lmon_b96:
    .short	0x01c0
.Lmon_b98:
    .short	0x1000
    .short	0xfffd
.Lmon_b9c:
    .long	0xffa00008
.Lmon_ba0:
    .long	0xffa00018
.Lmon_ba4:
    .long	0xffa00028
.Lmon_ba8:
    .long	0xa0000000
.Lmon_bac:
    .long	0xffffff6c
.Lmon_bb0:
    .long	0x8c00f400
.Lmon_bb4:
    .long	0xffffff58
.Lmon_bb8:
    .long	0x0c010000
.Lmon_bbc:
    .long	0x8c00fa20
.Lmon_bc0:
    .long	0xffffff2a
.Lmon_bc4:
    .long	0x00000248
.Lmon_bc8:
    .long	0x0000024c
.Lmon_bcc:
    .long	0x00000238
.Lmon_bd0:
    .long	0x8c00fa30
.Lmon_bd4:
    .long	0x00000410
.Lmon_bd8:
    .long	0x0000040c
.Lmon_bdc:
    .long	0x8c00fa3c
.Lmon_be0:
    .long	0xfffffeee
.Lmon_be4:
    .long	0x0000022c
.Lmon_be8:
    .long	0x8c00f500
.Lmon_bec:
    .long	0xfffffed6
.Lmon_bf0:
    .long	0x8c00f800
.Lmon_bf4:
    .long	0xfffffec6
.Lmon_bf8:
    .long	0x8c00fa00
.Lmon_bfc:
    .long	0x0000021c
.Lmon_c00:
    .long	0x8fffffff
.Lmon_c04:
    .long	0x00000208
.Lmon_c08:
    .long	0x000001f0
.Lmon_c0c:
    .long	0x000001f6
.Lmon_c10:
    .long	0x8c00f5c0
.Lmon_c14:
    .long	0xfffff5d4
    mov.l	r14,@-r15
    mov	#66,r6
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov	#0,r12
    mov.l	r11,@-r15
    mov	r12,r4
    mov.l	r10,@-r15
    mov	r12,r5
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    mov.l	.Lmon_cec,r14
.Lmon_c32:
    mov	r14,r3
    add	#1,r5
    add	r4,r3
    cmp/ge	r6,r5
    mov.l	r12,@r3
    bf.s	.Lmon_c32
    add	#4,r4
    mov.l	.Lmon_cf0,r3
    mov	#112,r0
    mov.l	.Lmon_cf4,r2
    mov	#8,r11
    mov.l	r3,@(r0,r14)
    mov	#116,r0
    mov.l	.Lmon_cf8,r3
    mov	#1,r8
    mov.w	.Lmon_ce6,r13
    mov.l	r2,@(r0,r14)
    add	#80,r0
    mov.l	.Lmon_cfc,r9
    mov	r13,r10
    mov.l	r3,@(r0,r14)
.Lmon_c5c:
    mov.l	.Lmon_d00,r2
    mova	.Lmon_c60,r0
.Lmon_c60:
    mov.l	.Lmon_cec,r5
    add	r0,r2
    mov.w	.Lmon_ce8,r6
    mov	r2,r3
    mov	r5,r4
    or	r9,r3
    jsr	@r3
    add	r10,r4
    add	#1,r8
    cmp/ge	r11,r8
    bf.s	.Lmon_c5c
    add	r13,r10
    mov.l	.Lmon_d04,r8
    mov	r12,r4
    mov.w	.Lmon_cea,r5
    mov	r12,r10
    mov	r12,r6
    mov	r13,r7
.Lmon_c84:
    mov.l	.Lmon_cec,r2
    mov	r14,r3
    add	#60,r3
    mov	r14,r0
    add	r7,r2
    add	r4,r3
    mov.l	r2,@r3
    add	#120,r0
    mov.l	.Lmon_cec,r3
    add	#1,r10
    add	r13,r7
    cmp/ge	r11,r10
    add	r4,r3
    add	r5,r3
    mov.l	r3,@(r0,r4)
    mov.l	.Lmon_cec,r2
    mov.l	.Lmon_d08,r3
    add	r4,r2
    or	r6,r3
    add	r5,r2
    mov.l	r3,@r2
    add	r8,r6
    bf.s	.Lmon_c84
    add	r13,r4
    mov.l	.Lmon_d0c,r3
    mova	.Lmon_ccc,r0
    mov.l	.Lmon_d10,r1
    mov.l	r3,@(60,r14)
    mov.l	.Lmon_d14,r3
    mov.l	.Lmon_cec,r2
    mov.l	r2,@r1
    mov.l	r12,@r3
    mov.l	.Lmon_d1c,r3
    mov.l	.Lmon_d18,r1
    add	r0,r3
    mov.l	r2,@r1
.Lmon_ccc:
    mov	r3,r2
    or	r2,r9
    jsr	@r9
    nop
    lds.l	@r15+,pr
    mov.l	@r15+,r8
    mov.l	@r15+,r9
    mov.l	@r15+,r10
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lmon_ce6:
    .short	0x0200
.Lmon_ce8:
    .short	0x0080
.Lmon_cea:
    .short	0x0120
.Lmon_cec:
    .long	0x8c00e000
.Lmon_cf0:
    .long	0x8c00f400
.Lmon_cf4:
    .long	0x600000e0
.Lmon_cf8:
    .long	0x00040001
.Lmon_cfc:
    .long	0xa0000000
.Lmon_d00:
    .long	0xfffffd96
.Lmon_d04:
    .long	0x01000000
.Lmon_d08:
    .long	0x7001affe
.Lmon_d0c:
    .long	0x0c00f400
.Lmon_d10:
    .long	0x8c00f520
.Lmon_d14:
    .long	0x8c00fa18
.Lmon_d18:
    .long	0x8c00fa1c
.Lmon_d1c:
    .long	0xfffff69c
    mov.l	.Lmon_d2c,r0
    mov.l	@r0+,r2
    mov.l	@r0+,r1
    mov.l	@r0,r0
    rte
    mov	r0,r0
.Lmon_d2c:
    .long	0x00000c30
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    nop
    nop
    nop
    nop
    nop
    nop
    mov.l	r0,@-r15
    mov.l	.Lmon_d54,r0
    jmp	@r0
    mov.l	r1,@-r15
.Lmon_d54:
    .long	0x00000000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    mov.l	.Lmon_f10,r0
    bra	.Lmon_d6c
    mov.l	@r0,r1
    mov.l	.Lmon_f14,r0
    bra	.Lmon_d6c
    mov.l	@r0,r1
.Lmon_d6c:
    mov.l	.Lmon_f18,r0
    mov.l	r1,@r0
    mov.l	.Lmon_f1c,r1
    mov.l	@r1,r0
    add	#60,r0
    mov.l	r14,@-r0
    mov.l	r13,@-r0
    mov.l	r12,@-r0
    mov.l	r11,@-r0
    mov.l	r10,@-r0
    mov.l	r9,@-r0
    mov.l	r8,@-r0
    mov.l	r7,@-r0
    mov.l	r6,@-r0
    mov.l	r5,@-r0
    mov.l	r4,@-r0
    mov.l	r3,@-r0
    mov.l	r2,@-r0
    mov.l	@r15+,r1
    mov.l	r1,@-r0
    mov.l	@r15+,r1
    mov.l	r1,@-r0
    add	#60,r0
    mov.l	r15,@r0
    add	#64,r0
    stc.l	spc,@-r0
    stc.l	ssr,@-r0
    stc.l	vbr,@-r0
    stc.l	gbr,@-r0
    sts.l	pr,@-r0
    sts.l	macl,@-r0
    sts.l	mach,@-r0
    add	#104,r0
    sts.l	fpscr,@-r0
    sts.l	fpul,@-r0
    mov.l	.Lmon_f20,r1
    sts	fpscr,r2
    or	r1,r2
    lds	r2,fpscr
    add	#72,r0
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fmov	fr10,@-r0
    fmov	fr8,@-r0
    fmov	fr6,@-r0
    fmov	fr4,@-r0
    fmov	fr2,@-r0
    fmov	fr0,@-r0
    add	#-8,r0
#if SHENMUE_IS_S1 || SHENMUE_KIND == SHENMUE_KIND_GAMEJAM
    frchg
    fmov	fr14,@-r0
    fmov	fr12,@-r0
    fmov	fr10,@-r0
    fmov	fr8,@-r0
    fmov	fr6,@-r0
    fmov	fr4,@-r0
    fmov	fr2,@-r0
    fmov	fr0,@-r0
#else
    fmov	fr15,@-r0
    fmov	fr13,@-r0
    fmov	fr11,@-r0
    fmov	fr9,@-r0
    fmov	fr7,@-r0
    fmov	fr5,@-r0
    fmov	fr3,@-r0
    fmov	fr1,@-r0
    fschg
#endif
    add	#-32,r0
    stc.l	r7_bank,@-r0
    stc.l	r6_bank,@-r0
    stc.l	r5_bank,@-r0
    stc.l	r4_bank,@-r0
    stc.l	r3_bank,@-r0
    stc.l	r2_bank,@-r0
    stc.l	r1_bank,@-r0
    stc.l	r0_bank,@-r0
    mov.l	.Lmon_f24,r0
    jsr	@r0
    nop
    cmp/eq	#0,r0
    bt	.Lmon_e74
    mov.l	.Lmon_f28,r0
    mov.l	@r0,r15
    mov.l	.Lmon_f2c,r0
    jsr	@r0
    nop
    mov.l	.Lmon_f30,r0
    add	#4,r0
    mov.l	@r0+,r1
    mov.l	@r0+,r2
    mov.l	@r0+,r3
    mov.l	@r0+,r4
    mov.l	@r0+,r5
    mov.l	@r0+,r6
    mov.l	@r0+,r7
    mov.l	@r0+,r8
    mov.l	@r0+,r9
    mov.l	@r0+,r10
    mov.l	@r0+,r11
    mov.l	@r0+,r12
    mov.l	@r0+,r13
    mov.l	@r0+,r14
    add	#4,r0
    lds.l	@r0+,mach
    lds.l	@r0+,macl
    lds.l	@r0+,pr
    ldc.l	@r0+,gbr
    ldc.l	@r0+,vbr
    ldc.l	@r0+,sr
    add	#8,r0
    mov.l	.Lmon_f30,r0
    rts
    mov.l	@r0,r0
    mov.l	r0,@-r15
    mov.l	.Lmon_f30,r0
    add	#88,r0
    stc.l	sr,@-r0
    stc.l	vbr,@-r0
    stc.l	gbr,@-r0
    sts.l	pr,@-r0
    sts.l	macl,@-r0
    sts.l	mach,@-r0
    add	#-4,r0
    mov.l	r14,@-r0
    mov.l	r13,@-r0
    mov.l	r12,@-r0
    mov.l	r11,@-r0
    mov.l	r10,@-r0
    mov.l	r9,@-r0
    mov.l	r8,@-r0
    mov.l	r7,@-r0
    mov.l	r6,@-r0
    mov.l	r5,@-r0
    mov.l	r4,@-r0
    mov.l	r3,@-r0
    mov.l	r2,@-r0
    mov.l	r1,@-r0
    mov.l	@r15+,r1
    mov.l	r1,@-r0
    mov.l	.Lmon_f28,r0
    mov.l	r15,@r0
.Lmon_e74:
    mov.l	.Lmon_f34,r0
    mov.l	.Lmon_f38,r1
    mov.l	@r1,r1
    shll8	r1
    shll	r1
    add	r1,r0
    mov.l	.Lmon_f1c,r1
    mov.l	r0,@r1
    add	#64,r0
    ldc.l	@r0+,r0_bank
    ldc.l	@r0+,r1_bank
    ldc.l	@r0+,r2_bank
    ldc.l	@r0+,r3_bank
    ldc.l	@r0+,r4_bank
    ldc.l	@r0+,r5_bank
    ldc.l	@r0+,r6_bank
    ldc.l	@r0+,r7_bank
    add	#32,r0
#if SHENMUE_IS_S1 || SHENMUE_KIND == SHENMUE_KIND_GAMEJAM
    fmov	@r0+,fr0
    fmov	@r0+,fr2
    fmov	@r0+,fr4
    fmov	@r0+,fr6
    fmov	@r0+,fr8
    fmov	@r0+,fr10
    fmov	@r0+,fr12
    fmov	@r0+,fr14
#else
    fschg
    fmov	@r0+,fr1
    fmov	@r0+,fr3
    fmov	@r0+,fr5
    fmov	@r0+,fr7
    fmov	@r0+,fr9
    fmov	@r0+,fr11
    fmov	@r0+,fr13
    fmov	@r0+,fr15
#endif
    add	#8,r0
#if SHENMUE_IS_S1 || SHENMUE_KIND == SHENMUE_KIND_GAMEJAM
    frchg
#else
#endif
    fmov	@r0+,fr0
    fmov	@r0+,fr2
    fmov	@r0+,fr4
    fmov	@r0+,fr6
    fmov	@r0+,fr8
    fmov	@r0+,fr10
    fmov	@r0+,fr12
    fmov	@r0+,fr14
    add	#-72,r0
    lds.l	@r0+,fpul
    lds.l	@r0+,fpscr
    add	#-104,r0
    lds.l	@r0+,mach
    lds.l	@r0+,macl
    lds.l	@r0+,pr
    ldc.l	@r0+,gbr
    ldc.l	@r0+,vbr
    ldc.l	@r0+,ssr
    ldc.l	@r0+,spc
    add	#-112,r0
    mov.l	@r0+,r3
    mov.l	@r0+,r4
    mov.l	@r0+,r5
    mov.l	@r0+,r6
    mov.l	@r0+,r7
    mov.l	@r0+,r8
    mov.l	@r0+,r9
    mov.l	@r0+,r10
    mov.l	@r0+,r11
    mov.l	@r0+,r12
    mov.l	@r0+,r13
    mov.l	@r0+,r14
    mov.l	@r0+,r15
    add	#-64,r0
    mov.l	.Lmon_f08,r1
    mov.l	@r0+,r2
    mov.l	r2,@-r1
    mov.l	@r0+,r2
    mov.l	r2,@-r1
    mov.l	@r0+,r2
    mov.l	.Lmon_f04,r0
    jmp	@r0
    mov.l	r2,@-r1
    nop
.Lmon_f04:
    .long	0x00000000
.Lmon_f08:
    .long	0x00000000
    bra	.Lmon_f3c
    nop
.Lmon_f10:
    .long	0xff000024
.Lmon_f14:
    .long	0xff000028
.Lmon_f18:
    .long	0x8c00fa18
.Lmon_f1c:
    .long	0x8c00fa1c
.Lmon_f20:
    .long	0x00300000
.Lmon_f24:
    .long	0x8c004058
.Lmon_f28:
    .long	0xac00f59c
.Lmon_f2c:
    .long	0xac004268
.Lmon_f30:
    .long	0xac00f560
.Lmon_f34:
    .long	0x8c00e000
.Lmon_f38:
    .long	0xac00f528
.Lmon_f3c:
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	.Lmon_1048,r7
    sts.l	pr,@-r15
    mov.l	@r7,r0
    mov.l	.Lmon_1050,r5
    mov.l	.Lmon_104c,r13
    cmp/eq	#1,r0
    bt	.Lmon_f56
    cmp/eq	#2,r0
    bt	.Lmon_f68
    bra	.Lmon_f78
    nop
.Lmon_f56:
    mov.l	.Lmon_1054,r3
    mov.l	.Lmon_105c,r2
    mov.l	.Lmon_1058,r6
    mov.l	r3,@r13
    mov.l	.Lmon_1060,r3
    mov.l	r6,@r2
    mov.l	r6,@r5
    bra	.Lmon_f78
    mov.l	r6,@r3
.Lmon_f68:
    mov.l	.Lmon_1064,r2
    mov.l	.Lmon_105c,r3
    mov.l	r2,@r13
    mov.l	.Lmon_1060,r2
    mov.l	.Lmon_1068,r6
    mov.l	r6,@r3
    mov.l	r6,@r5
    mov.l	r6,@r2
.Lmon_f78:
    mov.l	@r7,r0
    cmp/eq	#1,r0
    bf	.Lmon_f98
    mov.l	.Lmon_106c,r2
    mov.w	.Lmon_1044,r6
    mov.l	r6,@r2
    mov.l	.Lmon_1070,r3
    mov.l	r6,@r3
    mov.l	.Lmon_1074,r0
    mov	#5,r1
    mov.l	r1,@r0
    mov.l	.Lmon_1078,r7
    mov.l	@r7,r6
    mov	#8,r2
    or	r2,r6
    mov.l	r6,@r7
.Lmon_f98:
    mov.l	@r13,r3
    mov	#60,r0
    mov	#-64,r2
    mov.b	r2,@(r0,r3)
    mov.l	@r5,r3
    mov	#11,r2
    mov.b	r2,@r3
    mov.l	@r5,r3
    mov	r4,r0
    mov.b	r0,@(4,r3)
    mov.l	@r5,r3
    mov	#67,r4
    mov	r4,r0
    mov.b	r0,@(8,r3)
    mov.l	@r5,r3
    mov	#0,r14
    mov	r14,r0
    mov.b	r0,@(12,r3)
    mov.l	@r5,r3
    mov	#16,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r5,r3
    mov	#20,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r5,r3
    mov	#24,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r5,r3
    mov	#28,r0
    mov	#1,r2
    mov.b	r2,@(r0,r3)
    mov.l	@r5,r3
    mov	#32,r0
    mov	#64,r2
    mov.b	r2,@(r0,r3)
    mov.l	@r5,r3
    mov	#36,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r5,r3
    mov	#40,r0
    mov	#51,r2
    mov.b	r2,@(r0,r3)
    mov.l	@r5,r3
    mov	#44,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r5,r3
    mov	#48,r0
    mov	#4,r2
    mov.b	r2,@(r0,r3)
    mov.l	@r5,r3
    mov	#52,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r5,r3
    mov	#60,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r13,r3
    mov	#20,r0
    mov.b	r4,@(r0,r3)
    mov.l	.Lmon_107c,r3
    mova	.Lmon_1010,r0
.Lmon_1010:
    mov.l	.Lmon_1080,r2
    add	r0,r3
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.Lmon_1024
    bra	.Lmon_103c
    mov	#1,r0
.Lmon_1024:
    mov.l	@r13,r2
    mov	#60,r0
    mov.b	r14,@(r0,r2)
    mov.l	.Lmon_1084,r3
    mova	.Lmon_1030,r0
    add	r0,r3
.Lmon_1030:
    mov.l	.Lmon_1080,r2
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    nop
    mov	#0,r0
.Lmon_103c:
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lmon_1044:
    .short	0x0511
    .short	0xfffd
.Lmon_1048:
    .long	0xac00f718
.Lmon_104c:
    .long	0xac00f728
.Lmon_1050:
    .long	0xac00f730
.Lmon_1054:
    .long	0xa05f7080
.Lmon_1058:
    .long	0xa05f70c0
.Lmon_105c:
    .long	0xac00f72c
.Lmon_1060:
    .long	0xac00f734
.Lmon_1064:
    .long	0xa3010000
.Lmon_1068:
    .long	0xa3010040
.Lmon_106c:
    .long	0xa05f7490
.Lmon_1070:
    .long	0xa05f7494
.Lmon_1074:
    .long	0xa05f74a0
.Lmon_1078:
    .long	0xa05f707c
.Lmon_107c:
    .long	0x000008e8
.Lmon_1080:
    .long	0xa0000000
.Lmon_1084:
    .long	0x00000588
    mov.l	r14,@-r15
    mov	#16,r5
    mov.l	r13,@-r15
    mov.l	.Lmon_11c8,r13
    sts.l	pr,@-r15
    mov.l	@r13,r4
.Lmon_1094:
    mov	#8,r3
    add	r4,r3
    mov.b	@r3,r3
    mov	#16,r2
    add	r4,r2
    mov.b	@r2,r2
    mov	#20,r3
    dt	r5
    add	r4,r3
    bf.s	.Lmon_1094
    mov.b	@r3,r3
    mov	#60,r0
    mov	#-64,r3
    mov.b	r3,@(r0,r4)
    mov.l	.Lmon_11cc,r4
    mov	#0,r14
    mov	r14,r0
    mov.l	@r4,r3
    mov.b	r0,@(12,r3)
    mov.l	@r4,r3
    mov	#36,r0
    mov.b	r14,@(r0,r3)
    mov.l	@r13,r3
    mov	#20,r0
    mov	#67,r2
    mov.b	r2,@(r0,r3)
    mov.l	.Lmon_11d0,r3
    mova	.Lmon_10cc,r0
.Lmon_10cc:
    mov.l	.Lmon_11d4,r2
    add	r0,r3
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    nop
    mov.l	@r13,r3
    mov	#60,r0
    mov.b	r14,@(r0,r3)
    lds.l	@r15+,pr
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	r14,@-r15
    mov	#60,r0
    mov.l	.Lmon_11c8,r14
    mov	#-64,r2
    sts.l	pr,@-r15
    mov.l	@r14,r3
    mov.b	r2,@(r0,r3)
    mov.l	.Lmon_11cc,r5
    mov	#-128,r4
    mov	r4,r0
    mov.l	@r5,r3
    mov.b	r0,@(12,r3)
    mov.l	@r5,r3
    mov	#36,r0
    mov.b	r4,@(r0,r3)
    mov.l	@r14,r3
    mov	#20,r0
    mov	#67,r2
    mov.b	r2,@(r0,r3)
    mov.l	.Lmon_11d8,r3
    mova	.Lmon_1110,r0
.Lmon_1110:
    mov.l	.Lmon_11d4,r2
    add	r0,r3
    mov	r3,r1
    or	r2,r1
    jsr	@r1
    nop
    mov.l	@r14,r3
    mov	#60,r0
    mov	#0,r2
    mov.b	r2,@(r0,r3)
    lds.l	@r15+,pr
    rts
    mov.l	@r15+,r14
    mov.l	.Lmon_11c8,r3
    sts.l	pr,@-r15
    mov.l	@r3,r4
    mov.w	.Lmon_11c2,r6
    mov.b	@(8,r4),r0
    tst	r6,r0
    bt	.Lmon_114e
    mov	#16,r0
    mov.b	@(r0,r4),r5
    extu.b	r5,r0
    mov	#20,r3
    cmp/eq	r6,r0
    add	r4,r3
    bt.s	.Lmon_1154
    mov.b	@r3,r3
    mov.w	.Lmon_11c4,r3
    cmp/eq	r3,r0
    bt	.Lmon_1154
.Lmon_114e:
    lds.l	@r15+,pr
    rts
    mov	#0,r0
.Lmon_1154:
    mov.w	.Lmon_11c4,r3
    cmp/eq	r3,r0
    bf	.Lmon_1176
    mov	#20,r0
    mov	#57,r1
    mov.b	r1,@(r0,r4)
    mov.l	.Lmon_11dc,r2
    mova	.Lmon_1164,r0
.Lmon_1164:
    mov.l	.Lmon_11d4,r1
    add	r0,r2
    mov	r2,r0
    or	r1,r0
    jsr	@r0
    nop
    mov.l	.Lmon_11e0,r2
    mov.l	@r2,r3
    mov.b	@r3,r1
.Lmon_1176:
    mov	#1,r0
    lds.l	@r15+,pr
    rts
    nop
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lmon_11c8,r2
    mov	#20,r0
    mov	#59,r1
    mov.l	r4,@r15
    mov.l	@r2,r3
    mov.b	r1,@(r0,r3)
    mov.l	.Lmon_11e4,r3
    mova	.Lmon_1194,r0
    add	r0,r3
.Lmon_1194:
    mov.l	.Lmon_11d4,r1
    mov	r3,r0
    or	r1,r0
    jsr	@r0
    nop
    mov.l	.Lmon_11e0,r1
    mov	#0,r6
    mov.l	@r15,r5
    mov	#16,r7
    mov	r6,r4
.Lmon_11a8:
    mov.l	@r1,r2
    add	r4,r2
    mov.b	@r2,r3
    add	#1,r6
    mov.b	r3,@r5
    cmp/ge	r7,r6
    add	#4,r4
    bf.s	.Lmon_11a8
    add	#1,r5
    add	#4,r15
    lds.l	@r15+,pr
    rts
    nop
.Lmon_11c2:
    .short	0x0080
.Lmon_11c4:
    .short	0x0081
    .short	0xfffd
.Lmon_11c8:
    .long	0xac00f728
.Lmon_11cc:
    .long	0xac00f730
.Lmon_11d0:
    .long	0x0000082c
.Lmon_11d4:
    .long	0xa0000000
.Lmon_11d8:
    .long	0x000007e8
.Lmon_11dc:
    .long	0x00000794
.Lmon_11e0:
    .long	0xac00f72c
.Lmon_11e4:
    .long	0x00000764
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    sts.l	pr,@-r15
    add	#-8,r15
    mov	r5,r0
    add	r4,r0
    mov.l	r0,@r15
    mov	r4,r12
    mov.b	@r0,r0
    mov	#0,r4
    mov.b	r0,@(4,r15)
    mov	#24,r0
    mov.l	.Lmon_146c,r14
    mov.l	@r14,r3
    mov.b	r4,@(r0,r3)
    mov.l	@r14,r3
    mov	#28,r0
    mov	#1,r2
    mov.b	r2,@(r0,r3)
    mov	r5,r2
    shlr16	r2
    mov.l	@r14,r3
    mov	#32,r0
    exts.w	r2,r2
    mov.b	r2,@(r0,r3)
    mov	#-8,r1
    mov	r5,r2
    mov.l	@r14,r3
    mov	#36,r0
    shad	r1,r2
    mov.b	r2,@(r0,r3)
    mov.l	@r14,r3
    mov	#40,r0
    mov.b	r5,@(r0,r3)
    mov.l	@r14,r3
    mov	#44,r0
    mov.b	r4,@(r0,r3)
    mov.l	.Lmon_1474,r3
    mova	.Lmon_123c,r0
    mov.l	.Lmon_1470,r13
    add	r0,r3
.Lmon_123c:
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	@r14,r3
    mov	#20,r0
    mov	#54,r2
    mov.b	r2,@(r0,r3)
    mov.l	.Lmon_1478,r3
    mova	.Lmon_1250,r0
.Lmon_1250:
    add	r0,r3
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	.Lmon_147c,r3
    mova	.Lmon_1260,r0
    add	r0,r3
.Lmon_1260:
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	.Lmon_1480,r3
    mova	.Lmon_126c,r0
.Lmon_126c:
    add	r0,r3
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	.Lmon_1484,r3
    mova	.Lmon_127c,r0
    add	r0,r3
.Lmon_127c:
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov	#4,r5
    mov	#64,r6
.Lmon_1288:
    mov.l	@r14,r4
    mov.b	@(8,r4),r0
    tst	r5,r0
    bt	.Lmon_12a0
    mov.b	@r4,r3
    mov.b	r3,@r12
    add	#1,r12
    mov.l	@r14,r3
    mov.b	@(4,r3),r0
    mov.b	r0,@r12
    bra	.Lmon_1288
    add	#1,r12
.Lmon_12a0:
    mov.b	@(8,r4),r0
    tst	r6,r0
    bf	.Lmon_1288
    mov.l	.Lmon_1488,r3
    mova	.Lmon_12ac,r0
    add	r0,r3
.Lmon_12ac:
    mov	r3,r2
    or	r2,r13
    jsr	@r13
    nop
    mov.b	@(4,r15),r0
    mov.l	@r15,r3
    mov.b	r0,@r3
    add	#8,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	r14,@-r15
    mov	#24,r0
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov	r4,r12
    mov.l	.Lmon_146c,r14
    mov	#0,r4
    sts.l	pr,@-r15
    mov.l	@r14,r3
    mov.b	r4,@(r0,r3)
    mov.l	@r14,r3
    mov	#28,r0
    mov	#1,r2
    mov.b	r2,@(r0,r3)
    mov	r5,r2
    shlr16	r2
    mov.l	@r14,r3
    mov	#32,r0
    exts.w	r2,r2
    mov.b	r2,@(r0,r3)
    mov	#-8,r1
    mov	r5,r2
    mov.l	@r14,r3
    mov	#36,r0
    shad	r1,r2
    mov.b	r2,@(r0,r3)
    mov.l	@r14,r3
    mov	#40,r0
    mov.b	r5,@(r0,r3)
    mov.l	@r14,r3
    mov	#44,r0
    mov.b	r4,@(r0,r3)
    mov.l	.Lmon_148c,r3
    mova	.Lmon_130c,r0
    mov.l	.Lmon_1470,r13
.Lmon_130c:
    add	r0,r3
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	@r14,r3
    mov	#20,r0
    mov	#52,r2
    mov.b	r2,@(r0,r3)
    mov.l	.Lmon_1490,r3
    mova	.Lmon_1324,r0
    add	r0,r3
.Lmon_1324:
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	.Lmon_1494,r3
    mova	.Lmon_1330,r0
.Lmon_1330:
    add	r0,r3
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	.Lmon_1498,r3
    mova	.Lmon_1340,r0
    add	r0,r3
.Lmon_1340:
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov.l	.Lmon_149c,r3
    mova	.Lmon_134c,r0
.Lmon_134c:
    add	r0,r3
    mov	r3,r2
    or	r13,r2
    jsr	@r2
    nop
    mov	#64,r5
    mov	#4,r6
.Lmon_135a:
    mov.l	@r14,r4
    mov.b	@(8,r4),r0
    tst	r6,r0
    bt	.Lmon_136e
    mov.b	@r12+,r3
    mov.b	r3,@r4
    mov.b	@r12+,r0
    mov.l	@r14,r2
    bra	.Lmon_135a
    mov.b	r0,@(4,r2)
.Lmon_136e:
    mov.b	@(8,r4),r0
    tst	r5,r0
    bf	.Lmon_135a
    mov.l	.Lmon_14a0,r3
    mova	.Lmon_1378,r0
.Lmon_1378:
    add	r0,r3
    mov	r3,r2
    or	r2,r13
    jsr	@r13
    nop
    lds.l	@r15+,pr
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	.Lmon_14a4,r5
    mov	#0,r4
    mov.l	@r5,r3
    mov.b	r4,@r3
    mov.l	@r5,r2
    mov	r4,r0
    mov.b	r0,@(4,r2)
    mov.l	.Lmon_146c,r2
    mov	#20,r0
    mov	#36,r1
    mov.l	@r2,r3
    mov.b	r1,@(r0,r3)
    mov.l	.Lmon_14a8,r3
    mova	.Lmon_13a8,r0
.Lmon_13a8:
    mov.l	.Lmon_1470,r1
    add	r0,r3
    mov	r3,r0
    or	r1,r0
    jmp	@r0
    nop
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov.l	r10,@-r15
    mov.l	r9,@-r15
    mov.l	r8,@-r15
    sts.l	pr,@-r15
    add	#-36,r15
    mov.b	@r4,r0
    mov	r4,r9
    mov	r4,r8
    mov	r4,r7
    mov	r4,r12
    mov	r4,r10
    extu.b	r0,r0
    mov.l	.Lmon_1470,r14
    mov	r4,r6
    mov	r15,r13
    cmp/eq	#0,r0
    mov	r4,r11
    add	#7,r12
    add	#6,r7
    add	#4,r6
    mov	#0,r5
    add	#4,r13
    add	#5,r10
    add	#3,r9
    add	#2,r8
    bf.s	.Lmon_13f6
    add	#8,r11
    bra	.Lmon_156c
    nop
.Lmon_13f6:
    cmp/eq	#3,r0
    bt	.Lmon_141a
    cmp/eq	#18,r0
    bt	.Lmon_1448
    cmp/eq	#27,r0
    bf	.Lmon_1406
    bra	.Lmon_156c
    nop
.Lmon_1406:
    cmp/eq	#37,r0
    bf	.Lmon_140e
    bra	.Lmon_1550
    nop
.Lmon_140e:
    cmp/eq	#40,r0
    bt	.Lmon_14b8
    cmp/eq	#42,r0
    bt	.Lmon_1504
    bra	.Lmon_156c
    nop
.Lmon_141a:
    mov	#32,r4
    mov	r13,r7
.Lmon_141e:
    dt	r4
    mov.b	r5,@r7
    bf.s	.Lmon_141e
    add	#1,r7
    mov.b	@r6,r4
    mov	#0,r2
    extu.b	r4,r4
    cmp/hi	r2,r4
    bt	.Lmon_1434
    bra	.Lmon_156c
    nop
.Lmon_1434:
    mov.l	.Lmon_14ac,r1
    mova	.Lmon_1438,r0
.Lmon_1438:
    add	r0,r1
    mov	r4,r5
    mov	r1,r3
    or	r3,r14
    jsr	@r14
    mov	r13,r4
    bra	.Lmon_156c
    nop
.Lmon_1448:
    mov.b	@r6,r5
    mov	#0,r3
    extu.b	r5,r5
    cmp/hi	r3,r5
    bt	.Lmon_1456
    bra	.Lmon_156c
    nop
.Lmon_1456:
    mov.l	.Lmon_14b0,r1
    mova	.Lmon_145c,r0
    add	r0,r1
.Lmon_145c:
    mov	r1,r2
    mov.l	.Lmon_14b4,r1
    or	r2,r14
    jsr	@r14
    mov.l	@r1,r4
    bra	.Lmon_156c
    nop
    .short	0xfffd
.Lmon_146c:
    .long	0xac00f728
.Lmon_1470:
    .long	0xa0000000
.Lmon_1474:
    .long	0x000006fe
.Lmon_1478:
    .long	0x00000708
.Lmon_147c:
    .long	0x000006f8
.Lmon_1480:
    .long	0x000006ec
.Lmon_1484:
    .long	0x000006dc
.Lmon_1488:
    .long	0x0000064c
.Lmon_148c:
    .long	0x0000062e
.Lmon_1490:
    .long	0x00000634
.Lmon_1494:
    .long	0x00000628
.Lmon_1498:
    .long	0x00000618
.Lmon_149c:
    .long	0x0000060c
.Lmon_14a0:
    .long	0x00000580
.Lmon_14a4:
    .long	0xac00f72c
.Lmon_14a8:
    .long	0x00000550
.Lmon_14ac:
    .long	0xfffffe8e
.Lmon_14b0:
    .long	0xfffffe6a
.Lmon_14b4:
    .long	0xac00f704
.Lmon_14b8:
    mov.b	@r8,r3
    mov.b	@r9,r2
    extu.b	r3,r3
    mov.b	@r6,r1
    extu.b	r2,r2
    shll16	r3
    shll16	r2
    shll8	r3
    add	r2,r3
    mov.b	@r10,r2
    extu.b	r1,r1
    shll8	r1
    extu.b	r2,r2
    add	r1,r3
    add	r2,r3
    mov.l	r3,@r15
    mov.b	@r7,r5
    mov.b	@r12,r2
    mov.b	@r11,r1
    extu.b	r5,r5
    extu.b	r2,r2
    shll8	r2
    shll16	r5
    extu.b	r1,r1
    add	r2,r5
    mov	#0,r2
    add	r1,r5
    cmp/hi	r2,r5
    bf	.Lmon_156c
    mov.l	.Lmon_15a4,r1
    mova	.Lmon_14f8,r0
    add	r0,r1
.Lmon_14f8:
    mov	r1,r0
    or	r0,r14
    jsr	@r14
    mov	r3,r4
    bra	.Lmon_156c
    nop
.Lmon_1504:
    mov.b	@r8,r2
    mov.b	@r9,r3
    extu.b	r2,r2
    mov.b	@r6,r1
    extu.b	r3,r3
    shll16	r2
    shll16	r3
    shll8	r2
    add	r3,r2
    mov.b	@r10,r3
    extu.b	r1,r1
    shll8	r1
    extu.b	r3,r3
    add	r1,r2
    add	r3,r2
    mov.l	r2,@r15
    mov.b	@r7,r5
    mov.b	@r12,r3
    mov.b	@r11,r1
    extu.b	r5,r5
    extu.b	r3,r3
    shll8	r3
    shll16	r5
    extu.b	r1,r1
    add	r3,r5
    mov	#0,r3
    add	r1,r5
    cmp/hi	r3,r5
    bf	.Lmon_156c
    mov.l	.Lmon_15a8,r1
    mova	.Lmon_1544,r0
    add	r0,r1
.Lmon_1544:
    mov	r1,r0
    or	r0,r14
    jsr	@r14
    mov	r2,r4
    bra	.Lmon_156c
    nop
.Lmon_1550:
    mov	#32,r4
    mov	r13,r6
.Lmon_1554:
    dt	r4
    mov.b	r5,@r6
    bf.s	.Lmon_1554
    add	#1,r6
    mov.l	.Lmon_15ac,r2
    mova	.Lmon_1560,r0
.Lmon_1560:
    add	r0,r2
    mov	r2,r3
    mov	#8,r5
    or	r3,r14
    jsr	@r14
    mov	r13,r4
.Lmon_156c:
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
    mov.l	.Lmon_15b0,r2
    mov	r4,r0
    shlr2	r0
    mov.l	@r2,r3
    mov	#60,r1
    shlr2	r0
    add	r3,r1
    or	#128,r0
    mov.b	r0,@r1
    mov.l	.Lmon_15b4,r1
    mov	#15,r0
    and	r0,r4
    mov.l	@r1,r3
    shll2	r4
    add	r3,r4
    rts
    mov.b	r5,@r4
    .short	0xfffd
.Lmon_15a4:
    .long	0xfffffdce
.Lmon_15a8:
    .long	0xfffffca4
.Lmon_15ac:
    .long	0xfffffd66
.Lmon_15b0:
    .long	0xac00f728
.Lmon_15b4:
    .long	0xac00f734
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov	#0,r11
    sts.l	pr,@-r15
    mov.l	.Lmon_1730,r14
    mov	r11,r13
    mov.w	.Lmon_1720,r12
.Lmon_15ca:
    mov.l	.Lmon_1734,r3
    mova	.Lmon_15d0,r0
    add	r0,r3
.Lmon_15d0:
    mov	r3,r2
    mov	#0,r5
    or	r14,r2
    jsr	@r2
    mov	r13,r4
    add	#1,r13
    cmp/ge	r12,r13
    bf	.Lmon_15ca
    mov.l	.Lmon_1738,r2
    mova	.Lmon_15e8,r0
    mov	r11,r13
    add	r0,r2
.Lmon_15e8:
    mov.w	.Lmon_1722,r5
    mov	r2,r3
    mov	r11,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_173c,r2
    mova	.Lmon_15f8,r0
.Lmon_15f8:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	#96,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1740,r2
    mova	.Lmon_160c,r0
    add	r0,r2
.Lmon_160c:
    mov.w	.Lmon_1724,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1744,r2
    mova	.Lmon_161c,r0
.Lmon_161c:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	#97,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1748,r2
    mova	.Lmon_1630,r0
    add	r0,r2
.Lmon_1630:
    mov.w	.Lmon_1726,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_174c,r2
    mova	.Lmon_1640,r0
.Lmon_1640:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	#96,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1750,r2
    mova	.Lmon_1654,r0
    add	r0,r2
.Lmon_1654:
    mov.w	.Lmon_1728,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1754,r2
    mova	.Lmon_1664,r0
.Lmon_1664:
    add	r0,r2
    mov.w	.Lmon_172a,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1758,r2
    mova	.Lmon_1678,r0
    add	r0,r2
.Lmon_1678:
    mov.w	.Lmon_172c,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_175c,r2
    mova	.Lmon_1688,r0
.Lmon_1688:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	#12,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1760,r2
    mova	.Lmon_169c,r0
    add	r0,r2
.Lmon_169c:
    mov	r2,r3
    mov	r13,r4
    mov	#57,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1764,r2
    mova	.Lmon_16ac,r0
.Lmon_16ac:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	#98,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1768,r2
    mova	.Lmon_16c0,r0
    add	r0,r2
.Lmon_16c0:
    mov	r2,r3
    mov	r13,r4
    mov	#59,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_176c,r2
    mova	.Lmon_16d0,r0
.Lmon_16d0:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	#112,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1770,r2
    mova	.Lmon_16e4,r0
    add	r0,r2
.Lmon_16e4:
    mov	r2,r3
    mov	r13,r4
    mov	#58,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1774,r2
    mova	.Lmon_16f4,r0
.Lmon_16f4:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	#100,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_1778,r2
    mova	.Lmon_1708,r0
    add	r0,r2
.Lmon_1708:
    mov	r2,r3
    mov	r13,r4
    mov	#56,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_177c,r2
    mova	.Lmon_1718,r0
.Lmon_1718:
    add	r0,r2
    mov	r2,r3
    bra	.Lmon_1780
    nop
.Lmon_1720:
    .short	0x0100
.Lmon_1722:
    .short	0x00ec
.Lmon_1724:
    .short	0x00ed
.Lmon_1726:
    .short	0x00e7
.Lmon_1728:
    .short	0x00c7
.Lmon_172a:
    .short	0x0081
.Lmon_172c:
    .short	0x00d1
    .short	0xfffd
.Lmon_1730:
    .long	0xa0000000
.Lmon_1734:
    .long	0xffffffb0
.Lmon_1738:
    .long	0xffffff98
.Lmon_173c:
    .long	0xffffff88
.Lmon_1740:
    .long	0xffffff74
.Lmon_1744:
    .long	0xffffff64
.Lmon_1748:
    .long	0xffffff50
.Lmon_174c:
    .long	0xffffff40
.Lmon_1750:
    .long	0xffffff2c
.Lmon_1754:
    .long	0xffffff1c
.Lmon_1758:
    .long	0xffffff08
.Lmon_175c:
    .long	0xfffffef8
.Lmon_1760:
    .long	0xfffffee4
.Lmon_1764:
    .long	0xfffffed4
.Lmon_1768:
    .long	0xfffffec0
.Lmon_176c:
    .long	0xfffffeb0
.Lmon_1770:
    .long	0xfffffe9c
.Lmon_1774:
    .long	0xfffffe8c
.Lmon_1778:
    .long	0xfffffe78
.Lmon_177c:
    .long	0xfffffe68
.Lmon_1780:
    mov	r13,r4
    mov	#101,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18b8,r2
    mova	.Lmon_1790,r0
    add	r0,r2
.Lmon_1790:
    mov	r2,r3
    mov	r13,r4
    mov	#51,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18bc,r2
    mova	.Lmon_17a4,r0
    mov.w	.Lmon_18aa,r12
    add	r0,r2
.Lmon_17a4:
    mov	r2,r3
    mov	r13,r4
    mov	r12,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18c0,r2
    mova	.Lmon_17b4,r0
.Lmon_17b4:
    add	r0,r2
    mov.w	.Lmon_18ac,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18c4,r2
    mova	.Lmon_17c8,r0
    add	r0,r2
.Lmon_17c8:
    mov	r2,r3
    mov	r13,r4
    mov	#112,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18c8,r2
    mova	.Lmon_17d8,r0
.Lmon_17d8:
    add	r0,r2
    mov.w	.Lmon_18ae,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18cc,r2
    mova	.Lmon_17ec,r0
    add	r0,r2
.Lmon_17ec:
    mov	r2,r3
    mov	r13,r4
    mov	#2,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18d0,r2
    mova	.Lmon_17fc,r0
.Lmon_17fc:
    add	r0,r2
    mov.w	.Lmon_18b0,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18d4,r2
    mova	.Lmon_1810,r0
    add	r0,r2
.Lmon_1810:
    mov	r2,r3
    mov	r13,r4
    mov	#28,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18d8,r2
    mova	.Lmon_1820,r0
.Lmon_1820:
    add	r0,r2
    mov.w	.Lmon_18b2,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18dc,r2
    mova	.Lmon_1834,r0
    add	r0,r2
.Lmon_1834:
    mov.w	.Lmon_18b4,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18e0,r2
    mova	.Lmon_1844,r0
.Lmon_1844:
    add	r0,r2
    mov.w	.Lmon_18b6,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18e4,r2
    mova	.Lmon_1858,r0
    add	r0,r2
.Lmon_1858:
    mov.w	.Lmon_18b4,r5
    mov	r2,r3
    mov	r13,r4
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18e8,r2
    mova	.Lmon_1868,r0
.Lmon_1868:
    add	r0,r2
    mov	r13,r4
    mov	r2,r3
    mov	r12,r5
    or	r14,r3
    jsr	@r3
    add	#1,r13
    mov.l	.Lmon_18ec,r2
    mova	.Lmon_187c,r0
    add	r0,r2
.Lmon_187c:
    mov	r2,r3
    mov	r12,r5
    or	r14,r3
    jsr	@r3
    mov	r13,r4
    mov.l	.Lmon_18f0,r2
    mova	.Lmon_188c,r0
    add	r0,r2
.Lmon_188c:
    mov	r2,r3
    mov	r12,r5
    or	r3,r14
    jsr	@r14
    mov	#100,r4
    mov.l	.Lmon_18f4,r3
    mov	#60,r0
    mov.l	@r3,r2
    mov.b	r11,@(r0,r2)
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
.Lmon_18aa:
    .short	0x0080
.Lmon_18ac:
    .short	0x00e7
.Lmon_18ae:
    .short	0x00c7
.Lmon_18b0:
    .short	0x00d1
.Lmon_18b2:
    .short	0x0091
.Lmon_18b4:
    .short	0x00e0
.Lmon_18b6:
    .short	0x0090
.Lmon_18b8:
    .long	0xfffffdf0
.Lmon_18bc:
    .long	0xfffffddc
.Lmon_18c0:
    .long	0xfffffdcc
.Lmon_18c4:
    .long	0xfffffdb8
.Lmon_18c8:
    .long	0xfffffda8
.Lmon_18cc:
    .long	0xfffffd94
.Lmon_18d0:
    .long	0xfffffd84
.Lmon_18d4:
    .long	0xfffffd70
.Lmon_18d8:
    .long	0xfffffd60
.Lmon_18dc:
    .long	0xfffffd4c
.Lmon_18e0:
    .long	0xfffffd3c
.Lmon_18e4:
    .long	0xfffffd28
.Lmon_18e8:
    .long	0xfffffd18
.Lmon_18ec:
    .long	0xfffffd04
.Lmon_18f0:
    .long	0xfffffcf4
.Lmon_18f4:
    .long	0xac00f728
    mov.l	.Lmon_197c,r3
    mov	#0,r4
    mov.w	.Lmon_1978,r6
    mov.l	@r3,r5
    mov.w	.Lmon_1976,r7
.Lmon_1902:
    mov.b	@(8,r5),r0
    tst	r7,r0
    bf	.Lmon_190e
    add	#1,r4
    cmp/ge	r6,r4
    bf	.Lmon_1902
.Lmon_190e:
    cmp/eq	r6,r4
    bt	.Lmon_1934
    mov	#16,r0
    mov.b	@(r0,r5),r6
    exts.b	r6,r4
    mov	r4,r0
    mov	#20,r3
    cmp/eq	#96,r0
    add	r5,r3
    bt.s	.Lmon_1930
    mov.b	@r3,r3
    mov	r4,r0
    cmp/eq	#97,r0
    bt	.Lmon_1930
    mov	r4,r0
    cmp/eq	#98,r0
    bf	.Lmon_1934
.Lmon_1930:
    rts
    mov	#0,r0
.Lmon_1934:
    mov	#1,r0
    rts
    nop
    mov.w	.Lmon_1978,r5
    mov	#0,r4
    mov.l	.Lmon_197c,r7
    mov	#64,r6
.Lmon_1942:
    mov.l	@r7,r3
    mov.b	@(8,r3),r0
    tst	r6,r0
    bt	.Lmon_1950
    add	#1,r4
    cmp/ge	r5,r4
    bf	.Lmon_1942
.Lmon_1950:
    cmp/eq	r5,r4
    movt	r0
    rts
    nop
    mov.w	.Lmon_1978,r5
    mov	#0,r4
    mov.l	.Lmon_197c,r7
    mov	#64,r6
.Lmon_1960:
    mov.l	@r7,r3
    mov.b	@(8,r3),r0
    tst	r6,r0
    bf	.Lmon_196e
    add	#1,r4
    cmp/ge	r5,r4
    bf	.Lmon_1960
.Lmon_196e:
    cmp/eq	r5,r4
    movt	r0
    rts
    nop
.Lmon_1976:
    .short	0x0080
.Lmon_1978:
    .short	0x270f
    .short	0xfffd
.Lmon_197c:
    .long	0xac00f728
    mov.l	.Lmon_1a74,r3
    mova	.Lmon_1988,r0
    sts.l	pr,@-r15
    add	r0,r3
.Lmon_1988:
    mov.l	.Lmon_1a78,r2
    mov	r3,r0
    or	r2,r0
    jsr	@r0
    nop
    tst	r0,r0
    bt	.Lmon_199c
    lds.l	@r15+,pr
    rts
    mov	#1,r0
.Lmon_199c:
    mov	#0,r0
    lds.l	@r15+,pr
    rts
    nop
    rts
    nop
    mov.l	r14,@-r15
    mov	#0,r14
    mov.l	r13,@-r15
    add	r4,r14
    mov.l	r12,@-r15
    mov	#0,r13
    mov.l	r11,@-r15
    mov	#8,r12
    sts.l	pr,@-r15
    mov.l	.Lmon_1a78,r11
.Lmon_19bc:
    mov.l	.Lmon_1a7c,r3
    mova	.Lmon_19c0,r0
.Lmon_19c0:
    add	r0,r3
    mov	r3,r2
    or	r11,r2
    jsr	@r2
    nop
    add	#1,r13
    mov.b	r0,@r14
    cmp/ge	r12,r13
    bf.s	.Lmon_19bc
    add	#1,r14
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	r14,@-r15
    mov	#0,r14
    mov.l	r13,@-r15
    mov	#0,r13
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    mov	r5,r11
    sts.l	pr,@-r15
    mov.l	.Lmon_1a78,r12
    cmp/pl	r11
    bf.s	.Lmon_1a10
    add	r4,r14
.Lmon_19f8:
    mov.l	.Lmon_1a80,r2
    mova	.Lmon_19fc,r0
.Lmon_19fc:
    add	r0,r2
    mov	r2,r3
    or	r12,r3
    jsr	@r3
    nop
    add	#1,r13
    mov.b	r0,@r14
    cmp/ge	r11,r13
    bf.s	.Lmon_19f8
    add	#1,r14
.Lmon_1a10:
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	r14,@-r15
    mov.l	r13,@-r15
    mov.l	r12,@-r15
    mov.l	r11,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov.l	.Lmon_1a78,r13
    mov	r5,r11
    cmp/pl	r11
    mov.l	r4,@r15
    mov	#0,r14
    bf.s	.Lmon_1a5e
    mov	#15,r12
.Lmon_1a36:
    mov	r14,r2
    tst	r12,r2
    bf	.Lmon_1a4a
    mov.l	.Lmon_1a84,r1
    mova	.Lmon_1a40,r0
.Lmon_1a40:
    add	r0,r1
    mov	r1,r3
    or	r13,r3
    jsr	@r3
    nop
.Lmon_1a4a:
    mov.l	.Lmon_1a88,r3
    mova	.Lmon_1a50,r0
    add	r0,r3
.Lmon_1a50:
    mov.l	@r15,r0
    or	r13,r3
    jsr	@r3
    mov.b	@(r0,r14),r4
    add	#1,r14
    cmp/ge	r11,r14
    bf	.Lmon_1a36
.Lmon_1a5e:
    add	#4,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r11
    mov.l	@r15+,r12
    mov.l	@r15+,r13
    rts
    mov.l	@r15+,r14
    mov.l	.Lmon_1a8c,r2
    mov	#2,r3
    rts
    mov.l	r3,@r2
.Lmon_1a74:
    .long	0x00000162
.Lmon_1a78:
    .long	0xa0000000
.Lmon_1a7c:
    .long	0x0000013e
.Lmon_1a80:
    .long	0x00000102
.Lmon_1a84:
    .long	0x000000be
.Lmon_1a88:
    .long	0x000000dc
.Lmon_1a8c:
    .long	0xac00f718
    add	#-4,r15
    mov.l	.Lmon_1b48,r7
    mov	r5,r0
    mov	#0,r6
    cmp/eq	#115,r0
    mov	#6,r3
    mov.w	r6,@r7
    mov.l	.Lmon_1b4c,r2
    mov.w	r3,@r2
    mov.l	.Lmon_1b50,r1
    mov.w	r6,@r1
    mov.l	.Lmon_1b54,r4
    bt	.Lmon_1ac6
    mov.w	.Lmon_1b46,r1
    cmp/eq	r1,r0
    bt	.Lmon_1ac0
    mov.l	.Lmon_1b58,r1
    cmp/eq	r1,r0
    bt	.Lmon_1ac0
    mov.l	.Lmon_1b5c,r1
    cmp/eq	r1,r0
    bt	.Lmon_1ac6
    bra	.Lmon_1aca
    nop
.Lmon_1ac0:
    mov	#40,r3
    bra	.Lmon_1aca
    mov.b	r3,@r4
.Lmon_1ac6:
    mov	#13,r2
    mov.b	r2,@r4
.Lmon_1aca:
    mov.l	.Lmon_1b60,r4
    bra	.Lmon_1ad6
    mov.l	r6,@r15
.Lmon_1ad0:
    mov.l	@r15,r2
    add	#1,r2
    mov.l	r2,@r15
.Lmon_1ad6:
    mov.l	@r15,r3
    cmp/ge	r4,r3
    bf	.Lmon_1ad0
    mov.l	.Lmon_1b4c,r1
    mov	#48,r3
    mov	#0,r0
    mov.w	r6,@r1
    mov.w	r3,@r7
    rts
    add	#4,r15
    mov.l	.Lmon_1b64,r3
    mov.w	@r3,r0
    extu.w	r0,r0
    and	#2,r0
    cmp/eq	#2,r0
    bf.s	.Lmon_1afa
    mov	#0,r4
    mov	#1,r4
.Lmon_1afa:
    rts
    mov	r4,r0
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov.l	.Lmon_1b68,r14
.Lmon_1b04:
    mov.l	.Lmon_1b6c,r2
    mova	.Lmon_1b08,r0
.Lmon_1b08:
    add	r0,r2
    mov	r2,r3
    or	r14,r3
    jsr	@r3
    nop
    tst	r0,r0
    bt	.Lmon_1b04
    mov.l	.Lmon_1b64,r3
    mov.l	.Lmon_1b74,r2
    mov.w	@r3,r0
    mov.l	.Lmon_1b70,r1
    lds.l	@r15+,pr
    and	r2,r0
    mov.b	@r1,r4
    mov.w	r0,@r3
    mov	r4,r0
    rts
    mov.l	@r15+,r14
    mov.l	.Lmon_1b64,r5
    mov	#32,r6
.Lmon_1b30:
    mov.w	@r5,r0
    extu.w	r0,r0
    and	r6,r0
    cmp/eq	#32,r0
    bf	.Lmon_1b30
    mov.l	.Lmon_1b78,r2
    mov.b	r4,@r2
    mov.w	@r5,r0
    and	#159,r0
    rts
    mov.w	r0,@r5
.Lmon_1b46:
    .short	0x0180
.Lmon_1b48:
    .long	0xffe80008
.Lmon_1b4c:
    .long	0xffe80018
.Lmon_1b50:
    .long	0xffe80000
.Lmon_1b54:
    .long	0xffe80004
.Lmon_1b58:
    .long	0x00009600
.Lmon_1b5c:
    .long	0x0001c200
.Lmon_1b60:
    .long	0x000186a0
.Lmon_1b64:
    .long	0xffe80010
.Lmon_1b68:
    .long	0xa0000000
.Lmon_1b6c:
    .long	0xffffffe2
.Lmon_1b70:
    .long	0xffe80014
.Lmon_1b74:
    .long	0x0000fffd
.Lmon_1b78:
    .long	0xffe8000c
    .short	0xfffd
    .short	0xfffd
    ldc	r1,spc
    mac.w	@r4+,@r13+
    .short	0x0049
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .asciz	"NAOMI&YUKA(G1) S.51"
    .short	0x0000
    .short	0x0000
    .asciz	"NAOMI&YUKA(G2) S.51"
    .short	0x0000
    .short	0x0000
    bsrf	r0
    stc	sr,r0
    mac.l	@r1+,@r0+
    .short	0x0000
    .asciz	"SEGA-AM NAOMI&YUKA(G1)  S.51"
    .byte	0x00
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    bsrf	r0
    stc	sr,r0
    mac.l	@r1+,@r0+
    .short	0x0000
    .asciz	"SEGA-AM NAOMI&YUKA(G2)  S.51"
    .byte	0x00
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .short	0x0000
    .rept 29164
    .short	0xfffd
    .endr
    .size _dc_disc_start,.-_dc_disc_start

#endif
