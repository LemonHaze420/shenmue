#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c207720,"ax",@progbits
    .align 5
    .global FUN_8c207720
    .type FUN_8c207720,@function
FUN_8c207720:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207720_5c,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r8
    mov.l	.LFUN_8c207720_60,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	.LFUN_8c207720_64,r1
    mov	r8,r4
    jsr	@r1
    nop
    mov	r0,r10
    mov.b	@r9,r1
    tst	r1,r1
    bt	.LFUN_8c207720_48
    mov.l	.LFUN_8c207720_68,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LFUN_8c207720_48
    mov.l	@r10,r0
    and	#2,r0
    tst	r0,r0
    bt	.LFUN_8c207720_48
    mov	#1,r0
    bra	.LFUN_8c207720_4a
    nop
.LFUN_8c207720_48:
    mov	#0,r0
.LFUN_8c207720_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c207720_5c:
    .long	_DAT_8c23d1fc
.LFUN_8c207720_60:
    .long	_kdGetDevice
.LFUN_8c207720_64:
    .long	FUN_8c1f2860_jp
.LFUN_8c207720_68:
    .long	FUN_8c1f2cc0_jp
    .balign 32
    .size FUN_8c207720,.-FUN_8c207720
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2077a0,"ax",@progbits
    .align 5
    .global FUN_8c2077a0
    .type FUN_8c2077a0,@function
FUN_8c2077a0:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r14,r2
    mov	r2,r3
    add	#1,r2
    tst	r5,r5
    mov	#0,r1
    bt	.LFUN_8c2077a0_16
    mov	#-1,r1
.LFUN_8c2077a0_16:
    mov.b	r1,@r3
    mov	r2,r3
    add	#1,r2
    tst	r6,r6
    mov	#0,r1
    bt	.LFUN_8c2077a0_24
    mov	#-1,r1
.LFUN_8c2077a0_24:
    mov.b	r1,@r3
    mov	r2,r3
    add	#1,r2
    tst	r7,r7
    mov	#0,r1
    bt	.LFUN_8c2077a0_32
    mov	#-1,r1
.LFUN_8c2077a0_32:
    mov.b	r1,@r3
    mov.l	@(12,r14),r1
    mov.b	r1,@r2
    add	#-4,r15
    mov	r14,r7
    mov	#1,r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c2077a0_58,r1
    mov	#2,r5
    mov	#31,r6
    jsr	@r1
    nop
    add	#4,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2077a0_58:
    .long	FUN_8c207fc0
    .balign 32
    .size FUN_8c2077a0,.-FUN_8c2077a0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c207800,"ax",@progbits
    .align 5
    .global FUN_8c207800
    .type FUN_8c207800,@function
FUN_8c207800:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r12
    mov.l	.LFUN_8c207800_1a8,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r10
    mov.l	.LFUN_8c207800_1ac,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207800_1b0,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c207800_3e
    mov.l	@r9,r0
    and	#2,r0
    tst	r0,r0
    bf	.LFUN_8c207800_42
.LFUN_8c207800_3e:
    bra	.LFUN_8c207800_180
    nop
.LFUN_8c207800_42:
    mov.l	.LFUN_8c207800_1b4,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r9,r2
    add	#20,r2
    mov.b	@r2,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c207800_6e
    mov	r9,r1
    add	#21,r1
    mov.b	@r1,r0
    cmp/eq	#65,r0
    bf	.LFUN_8c207800_6e
    add	#1,r1
    mov.b	@r1,r0
    cmp/eq	#78,r0
    bf	.LFUN_8c207800_6e
    add	#1,r1
    mov.b	@r1,r0
    cmp/eq	#75,r0
    bt	.LFUN_8c207800_72
.LFUN_8c207800_6e:
    bra	.LFUN_8c207800_170
    nop
.LFUN_8c207800_72:
    mov.l	.LFUN_8c207800_1ac,r13
    mov.l	.LFUN_8c207800_1b8,r11
    mov.l	.LFUN_8c207800_1bc,r9
    bra	.LFUN_8c207800_84
    nop
    nop
    nop
.LFUN_8c207800_80:
    jsr	@r9
    nop
.LFUN_8c207800_84:
    mov	r10,r4
    jsr	@r13
    nop
    add	#-4,r15
    mov.l	r12,@r15
    mov	r10,r4
    mov	#0,r5
    mov	#0,r6
    mov	#1,r7
    jsr	@r11
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pz	r8
    bf	.LFUN_8c207800_80
    mov.l	.LFUN_8c207800_1c0,r11
    mov.l	.LFUN_8c207800_1bc,r9
    bra	.LFUN_8c207800_c4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207800_c0:
    jsr	@r9
    nop
.LFUN_8c207800_c4:
    mov	r10,r4
    mov	r8,r5
    jsr	@r11
    nop
    tst	r0,r0
    bt	.LFUN_8c207800_c0
    mov.l	.LFUN_8c207800_1ac,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207800_1c4,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c207800_100
    mov.l	.LFUN_8c207800_1bc,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c207800_19e,r0
    bra	.LFUN_8c207800_188
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207800_100:
    mov.l	@(8,r8),r1
    mov	r1,r2
    add	#8,r2
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    mov.w	.LFUN_8c207800_1a0,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c207800_160
    cmp/gt	r1,r0
    bt	.LFUN_8c207800_120
    cmp/eq	#8,r0
    bt	.LFUN_8c207800_140
    bra	.LFUN_8c207800_186
    nop
.LFUN_8c207800_120:
    mov.w	.LFUN_8c207800_1a2,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c207800_72
    bra	.LFUN_8c207800_186
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207800_140:
    mov	r2,r1
    add	#3,r1
    mov.b	@r1,r1
    bra	.LFUN_8c207800_166
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207800_160:
    mov.w	.LFUN_8c207800_1a4,r0
    bra	.LFUN_8c207800_188
    nop
.LFUN_8c207800_166:
    cmp/eq	r12,r1
    bt	.LFUN_8c207800_170
    mov.l	.LFUN_8c207800_1c8,r0
    bra	.LFUN_8c207800_188
    nop
.LFUN_8c207800_170:
    mov	#0,r0
    bra	.LFUN_8c207800_188
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207800_180:
    mov.l	.LFUN_8c207800_1bc,r1
    jsr	@r1
    nop
.LFUN_8c207800_186:
    mov.w	.LFUN_8c207800_1a6,r0
.LFUN_8c207800_188:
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
.LFUN_8c207800_19e:
    .short	0xff30
.LFUN_8c207800_1a0:
    .short	0x00fb
.LFUN_8c207800_1a2:
    .short	0x00fc
.LFUN_8c207800_1a4:
    .short	0xff22
.LFUN_8c207800_1a6:
    .short	0xff01
.LFUN_8c207800_1a8:
    .long	_DAT_8c23d1fc
.LFUN_8c207800_1ac:
    .long	_kdGetDevice
.LFUN_8c207800_1b0:
    .long	FUN_8c1f2860_jp
.LFUN_8c207800_1b4:
    .long	FUN_8c1f2ce0_jp
.LFUN_8c207800_1b8:
    .long	FUN_8c2077a0
.LFUN_8c207800_1bc:
    .long	FUN_8c1fdf20_jp
.LFUN_8c207800_1c0:
    .long	FUN_8c1f28a0_jp
.LFUN_8c207800_1c4:
    .long	FUN_8c1f2cc0_jp
.LFUN_8c207800_1c8:
    .long	0xffff0000
    .balign 32
    .size FUN_8c207800,.-FUN_8c207800
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2079e0,"ax",@progbits
    .align 5
    .global FUN_8c2079e0
    .type FUN_8c2079e0,@function
FUN_8c2079e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r5,r13
    mov.l	.LFUN_8c2079e0_188,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r10
    mov.l	.LFUN_8c2079e0_18c,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c2079e0_190,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c2079e0_3e
    mov.l	@r9,r0
    and	#2,r0
    tst	r0,r0
    bf	.LFUN_8c2079e0_42
.LFUN_8c2079e0_3e:
    bra	.LFUN_8c2079e0_160
    nop
.LFUN_8c2079e0_42:
    mov.l	.LFUN_8c2079e0_194,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r9,r2
    add	#20,r2
    mov.b	@r2,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c2079e0_6e
    mov	r9,r1
    add	#21,r1
    mov.b	@r1,r0
    cmp/eq	#65,r0
    bf	.LFUN_8c2079e0_6e
    add	#1,r1
    mov.b	@r1,r0
    cmp/eq	#78,r0
    bf	.LFUN_8c2079e0_6e
    add	#1,r1
    mov.b	@r1,r0
    cmp/eq	#75,r0
    bt	.LFUN_8c2079e0_72
.LFUN_8c2079e0_6e:
    bra	.LFUN_8c2079e0_15a
    nop
.LFUN_8c2079e0_72:
    mov	#0,r12
    mov.l	.LFUN_8c2079e0_198,r11
    mov.l	.LFUN_8c2079e0_19c,r9
    bra	.LFUN_8c2079e0_84
    nop
    nop
    nop
.LFUN_8c2079e0_80:
    jsr	@r9
    nop
.LFUN_8c2079e0_84:
    mov	r10,r4
    mov.l	.LFUN_8c2079e0_18c,r1
    jsr	@r1
    nop
    add	#-4,r15
    mov.l	r12,@r15
    mov	r10,r4
    mov	#1,r5
    mov	r13,r6
    mov	#0,r7
    jsr	@r11
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pz	r8
    bf	.LFUN_8c2079e0_80
    mov.l	.LFUN_8c2079e0_1a0,r11
    mov.l	.LFUN_8c2079e0_19c,r9
    bra	.LFUN_8c2079e0_c4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2079e0_c0:
    jsr	@r9
    nop
.LFUN_8c2079e0_c4:
    mov	r10,r4
    mov	r8,r5
    jsr	@r11
    nop
    tst	r0,r0
    bt	.LFUN_8c2079e0_c0
    mov.l	.LFUN_8c2079e0_18c,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c2079e0_1a4,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c2079e0_100
    mov.l	.LFUN_8c2079e0_19c,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c2079e0_17e,r0
    bra	.LFUN_8c2079e0_168
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2079e0_100:
    mov.l	@(8,r8),r1
    mov	r1,r2
    add	#8,r2
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    mov.w	.LFUN_8c2079e0_180,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c2079e0_154
    cmp/gt	r1,r0
    bt	.LFUN_8c2079e0_120
    cmp/eq	#8,r0
    bt	.LFUN_8c2079e0_140
    bra	.LFUN_8c2079e0_166
    nop
.LFUN_8c2079e0_120:
    mov.w	.LFUN_8c2079e0_182,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c2079e0_72
    bra	.LFUN_8c2079e0_166
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2079e0_140:
    mov	r2,r1
    add	#1,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    tst	r13,r13
    mov	#0,r2
    bt	.LFUN_8c2079e0_150
    mov.w	.LFUN_8c2079e0_184,r2
.LFUN_8c2079e0_150:
    cmp/eq	r2,r1
    bt	.LFUN_8c2079e0_15a
.LFUN_8c2079e0_154:
    mov.l	.LFUN_8c2079e0_1a8,r0
    bra	.LFUN_8c2079e0_168
    nop
.LFUN_8c2079e0_15a:
    mov	#0,r0
    bra	.LFUN_8c2079e0_168
    nop
.LFUN_8c2079e0_160:
    mov.l	.LFUN_8c2079e0_19c,r1
    jsr	@r1
    nop
.LFUN_8c2079e0_166:
    mov.w	.LFUN_8c2079e0_186,r0
.LFUN_8c2079e0_168:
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
.LFUN_8c2079e0_17e:
    .short	0xff30
.LFUN_8c2079e0_180:
    .short	0x00fb
.LFUN_8c2079e0_182:
    .short	0x00fc
.LFUN_8c2079e0_184:
    .short	0x00ff
.LFUN_8c2079e0_186:
    .short	0xff01
.LFUN_8c2079e0_188:
    .long	_DAT_8c23d1fc
.LFUN_8c2079e0_18c:
    .long	_kdGetDevice
.LFUN_8c2079e0_190:
    .long	FUN_8c1f2860_jp
.LFUN_8c2079e0_194:
    .long	FUN_8c1f2ce0_jp
.LFUN_8c2079e0_198:
    .long	FUN_8c2077a0
.LFUN_8c2079e0_19c:
    .long	FUN_8c1fdf20_jp
.LFUN_8c2079e0_1a0:
    .long	FUN_8c1f28a0_jp
.LFUN_8c2079e0_1a4:
    .long	FUN_8c1f2cc0_jp
.LFUN_8c2079e0_1a8:
    .long	0xffff0000
    .balign 32
    .size FUN_8c2079e0,.-FUN_8c2079e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c207ba0,"ax",@progbits
    .align 5
    .global FUN_8c207ba0
    .type FUN_8c207ba0,@function
FUN_8c207ba0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-4,r15
    mov	r15,r14
    mov	r5,r12
    mov	r6,r13
    mov.l	r7,@r14
    mov.l	.LFUN_8c207ba0_1e8,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r10
    mov.l	.LFUN_8c207ba0_1ec,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207ba0_1f0,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.b	@r8,r1
    tst	r1,r1
    bt	.LFUN_8c207ba0_44
    mov.l	@r9,r0
    and	#2,r0
    tst	r0,r0
    bf	.LFUN_8c207ba0_48
.LFUN_8c207ba0_44:
    bra	.LFUN_8c207ba0_1c0
    nop
.LFUN_8c207ba0_48:
    mov.l	.LFUN_8c207ba0_1f4,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r9,r2
    add	#20,r2
    mov.b	@r2,r0
    cmp/eq	#66,r0
    bf	.LFUN_8c207ba0_74
    mov	r9,r1
    add	#21,r1
    mov.b	@r1,r0
    cmp/eq	#65,r0
    bf	.LFUN_8c207ba0_74
    add	#1,r1
    mov.b	@r1,r0
    cmp/eq	#78,r0
    bf	.LFUN_8c207ba0_74
    add	#1,r1
    mov.b	@r1,r0
    cmp/eq	#75,r0
    bt	.LFUN_8c207ba0_a0
.LFUN_8c207ba0_74:
    tst	r12,r12
    bt	.LFUN_8c207ba0_7c
    mov	#0,r1
    mov.l	r1,@r12
.LFUN_8c207ba0_7c:
    tst	r13,r13
    bt	.LFUN_8c207ba0_84
    mov	#0,r1
    mov.l	r1,@r13
.LFUN_8c207ba0_84:
    mov.l	@r14,r1
    tst	r1,r1
    bt	.LFUN_8c207ba0_90
    mov	#1,r1
    mov.l	@r14,r2
    mov.l	r1,@r2
.LFUN_8c207ba0_90:
    bra	.LFUN_8c207ba0_1ba
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207ba0_a0:
    mov.l	.LFUN_8c207ba0_1f8,r11
    mov.l	.LFUN_8c207ba0_1fc,r9
    bra	.LFUN_8c207ba0_c4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207ba0_c0:
    jsr	@r9
    nop
.LFUN_8c207ba0_c4:
    mov	r10,r4
    mov.l	.LFUN_8c207ba0_1ec,r1
    jsr	@r1
    nop
    add	#-4,r15
    mov	#0,r2
    mov.l	r2,@r15
    mov	r10,r4
    mov	#0,r5
    mov	#0,r6
    mov	#0,r7
    jsr	@r11
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pz	r8
    bf	.LFUN_8c207ba0_c0
    mov.l	.LFUN_8c207ba0_200,r11
    mov.l	.LFUN_8c207ba0_1fc,r9
    bra	.LFUN_8c207ba0_104
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207ba0_100:
    jsr	@r9
    nop
.LFUN_8c207ba0_104:
    mov	r10,r4
    mov	r8,r5
    jsr	@r11
    nop
    tst	r0,r0
    bt	.LFUN_8c207ba0_100
    mov.l	.LFUN_8c207ba0_1ec,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207ba0_204,r1
    mov	r10,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LFUN_8c207ba0_140
    mov.l	.LFUN_8c207ba0_1fc,r1
    jsr	@r1
    nop
    mov.w	.LFUN_8c207ba0_1e0,r0
    bra	.LFUN_8c207ba0_1c8
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207ba0_140:
    mov.l	@(8,r8),r1
    mov	r1,r2
    add	#8,r2
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    mov.w	.LFUN_8c207ba0_1e2,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c207ba0_1a0
    cmp/gt	r1,r0
    bt	.LFUN_8c207ba0_160
    cmp/eq	#8,r0
    bt	.LFUN_8c207ba0_180
    bra	.LFUN_8c207ba0_1c6
    nop
.LFUN_8c207ba0_160:
    mov.w	.LFUN_8c207ba0_1e4,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c207ba0_a0
    bra	.LFUN_8c207ba0_1c6
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207ba0_180:
    mov	r2,r1
    add	#1,r1
    mov.b	@r1,r1
    tst	r1,r1
    mov	#-1,r1
    negc	r1,r7
    mov	r2,r1
    add	#2,r1
    mov.b	@r1,r3
    add	#1,r3
    add	#1,r1
    mov.b	@r1,r1
    bra	.LFUN_8c207ba0_1a6
    nop
    nop
    nop
.LFUN_8c207ba0_1a0:
    mov.l	.LFUN_8c207ba0_208,r0
    bra	.LFUN_8c207ba0_1c8
    nop
.LFUN_8c207ba0_1a6:
    tst	r12,r12
    bt	.LFUN_8c207ba0_1ac
    mov.l	r1,@r12
.LFUN_8c207ba0_1ac:
    tst	r13,r13
    bt	.LFUN_8c207ba0_1b2
    mov.l	r7,@r13
.LFUN_8c207ba0_1b2:
    mov.l	@r14,r1
    tst	r1,r1
    bt	.LFUN_8c207ba0_1ba
    mov.l	r3,@r1
.LFUN_8c207ba0_1ba:
    mov	#0,r0
    bra	.LFUN_8c207ba0_1c8
    nop
.LFUN_8c207ba0_1c0:
    mov.l	.LFUN_8c207ba0_1fc,r1
    jsr	@r1
    nop
.LFUN_8c207ba0_1c6:
    mov.w	.LFUN_8c207ba0_1e6,r0
.LFUN_8c207ba0_1c8:
    add	#4,r14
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
.LFUN_8c207ba0_1e0:
    .short	0xff30
.LFUN_8c207ba0_1e2:
    .short	0x00fb
.LFUN_8c207ba0_1e4:
    .short	0x00fc
.LFUN_8c207ba0_1e6:
    .short	0xff01
.LFUN_8c207ba0_1e8:
    .long	_DAT_8c23d1fc
.LFUN_8c207ba0_1ec:
    .long	_kdGetDevice
.LFUN_8c207ba0_1f0:
    .long	FUN_8c1f2860_jp
.LFUN_8c207ba0_1f4:
    .long	FUN_8c1f2ce0_jp
.LFUN_8c207ba0_1f8:
    .long	FUN_8c2077a0
.LFUN_8c207ba0_1fc:
    .long	FUN_8c1fdf20_jp
.LFUN_8c207ba0_200:
    .long	FUN_8c1f28a0_jp
.LFUN_8c207ba0_204:
    .long	FUN_8c1f2cc0_jp
.LFUN_8c207ba0_208:
    .long	0xffff0000
    .balign 32, 0
    .size FUN_8c207ba0,.-FUN_8c207ba0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c207e00,"ax",@progbits
    .align 5
    .global FUN_8c207e00
    .type FUN_8c207e00,@function
FUN_8c207e00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.l	.LFUN_8c207e00_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c207e00_40
    mov.l	.LFUN_8c207e00_8c,r1
    mov.l	.LFUN_8c207e00_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c207e00_76
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c207e00_40:
    mov.l	.LFUN_8c207e00_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c207e00_5a
    mov.l	.LFUN_8c207e00_98,r1
    mov	r9,r4
    mov.l	@(16,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c207e00_5a:
    mov.l	.LFUN_8c207e00_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c207e00_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207e00_84,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207e00_74
    mov.l	.LFUN_8c207e00_a0,r1
    jsr	@r1
    nop
.LFUN_8c207e00_74:
    mov	r8,r0
.LFUN_8c207e00_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207e00_84:
    .short	0x10e8
    nop
.LFUN_8c207e00_88:
    .long	_DAT_8c1f6ce0
.LFUN_8c207e00_8c:
    .long	FUN_8c1f4ac0
.LFUN_8c207e00_90:
    .long	_DAT_8c23d1fc+32
.LFUN_8c207e00_94:
    .long	FUN_8c208280
.LFUN_8c207e00_98:
    .long	FUN_8c1f34e0
.LFUN_8c207e00_9c:
    .long	_DAT_8c30e3c4
.LFUN_8c207e00_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207e00,.-FUN_8c207e00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c207fc0,"ax",@progbits
    .align 5
    .global FUN_8c207fc0
    .type FUN_8c207fc0,@function
FUN_8c207fc0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    add	#-4,r15
    exts.b	r6,r6
    mov.l	r1,@r15
    mov.l	.LFUN_8c207fc0_3c,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207fc0_40,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207fc0_3a,r0
    add	#4,r15
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207fc0_2c
    mov.l	.LFUN_8c207fc0_44,r1
    jsr	@r1
    nop
.LFUN_8c207fc0_2c:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207fc0_3a:
    .short	0x10e8
.LFUN_8c207fc0_3c:
    .long	FUN_8c208380
.LFUN_8c207fc0_40:
    .long	_DAT_8c30e3c4
.LFUN_8c207fc0_44:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207fc0,.-FUN_8c207fc0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208020,"ax",@progbits
    .align 5
    .global FUN_8c208020
    .type FUN_8c208020,@function
FUN_8c208020:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    extu.b	r6,r6
    mov.l	.LFUN_8c208020_90,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c208020_40
    mov.l	.LFUN_8c208020_94,r1
    mov.l	.LFUN_8c208020_98,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c208020_80
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208020_40:
    add	#-4,r15
    exts.b	r6,r6
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c208020_9c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pl	r8
    bf	.LFUN_8c208020_64
    mov.l	.LFUN_8c208020_a0,r1
    mov	r9,r4
    mov.l	@(20,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c208020_64:
    mov.l	.LFUN_8c208020_90,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c208020_a4,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c208020_8e,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c208020_7e
    mov.l	.LFUN_8c208020_a8,r1
    jsr	@r1
    nop
.LFUN_8c208020_7e:
    mov	r8,r0
.LFUN_8c208020_80:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c208020_8e:
    .short	0x10e8
.LFUN_8c208020_90:
    .long	_DAT_8c1f6ce0
.LFUN_8c208020_94:
    .long	FUN_8c1f4ac0
.LFUN_8c208020_98:
    .long	_DAT_8c23d1fc+32
.LFUN_8c208020_9c:
    .long	FUN_8c208400
.LFUN_8c208020_a0:
    .long	FUN_8c1f34e0
.LFUN_8c208020_a4:
    .long	_DAT_8c30e3c4
.LFUN_8c208020_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c208020,.-FUN_8c208020
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2080e0,"ax",@progbits
    .align 5
    .global FUN_8c2080e0
    .type FUN_8c2080e0,@function
FUN_8c2080e0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	@(12,r14),r1
    mov.l	@(16,r14),r2
    add	#-8,r15
    exts.b	r5,r5
    mov.l	r1,@r15
    mov.l	r2,@(4,r15)
    mov.l	.LFUN_8c2080e0_40,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c2080e0_44,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c2080e0_3e,r0
    add	#8,r15
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c2080e0_30
    mov.l	.LFUN_8c2080e0_48,r1
    jsr	@r1
    nop
.LFUN_8c2080e0_30:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c2080e0_3e:
    .short	0x10e8
.LFUN_8c2080e0_40:
    .long	FUN_8c208440
.LFUN_8c2080e0_44:
    .long	_DAT_8c30e3c4
.LFUN_8c2080e0_48:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c2080e0,.-FUN_8c2080e0
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208140,"ax",@progbits
    .align 5
    .global FUN_8c208140
    .type FUN_8c208140,@function
FUN_8c208140:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    extu.b	r5,r5
    mov.l	.LFUN_8c208140_94,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c208140_40
    mov.l	.LFUN_8c208140_98,r1
    mov.l	.LFUN_8c208140_9c,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c208140_84
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208140_40:
    add	#-8,r15
    exts.b	r5,r5
    mov.l	@(16,r14),r1
    mov.l	r1,@r15
    mov.l	@(20,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c208140_a0,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    add	#8,r15
    cmp/pl	r8
    bf	.LFUN_8c208140_68
    mov.l	.LFUN_8c208140_a4,r1
    mov	r9,r4
    mov.l	@(24,r14),r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c208140_68:
    mov.l	.LFUN_8c208140_94,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c208140_a8,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c208140_92,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c208140_82
    mov.l	.LFUN_8c208140_ac,r1
    jsr	@r1
    nop
.LFUN_8c208140_82:
    mov	r8,r0
.LFUN_8c208140_84:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c208140_92:
    .short	0x10e8
.LFUN_8c208140_94:
    .long	_DAT_8c1f6ce0
.LFUN_8c208140_98:
    .long	FUN_8c1f4ac0
.LFUN_8c208140_9c:
    .long	_DAT_8c23d1fc+32
.LFUN_8c208140_a0:
    .long	FUN_8c2084c0
.LFUN_8c208140_a4:
    .long	FUN_8c1f34e0
.LFUN_8c208140_a8:
    .long	_DAT_8c30e3c4
.LFUN_8c208140_ac:
    .long	FUN_8c1f25a0
    .balign 32, 0
    .size FUN_8c208140,.-FUN_8c208140
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208380,"ax",@progbits
    .align 5
    .global FUN_8c208380
    .type FUN_8c208380,@function
FUN_8c208380:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    exts.b	r6,r6
    mov.l	.LFUN_8c208380_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c208380_40
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	.LFUN_8c208380_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c208380_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208380_40:
    mov.l	.LFUN_8c208380_60,r1
    mov.l	.LFUN_8c208380_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c208380_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c208380_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c208380_5c:
    .long	FUN_8c208400
.LFUN_8c208380_60:
    .long	FUN_8c1f4ac0
.LFUN_8c208380_64:
    .long	_DAT_8c23d244
    .balign 32
    .size FUN_8c208380,.-FUN_8c208380
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208440,"ax",@progbits
    .align 5
    .global FUN_8c208440
    .type FUN_8c208440,@function
FUN_8c208440:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    exts.b	r5,r5
    mov.l	.LFUN_8c208440_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c208440_40
    add	#-8,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	@(16,r14),r1
    mov.l	r1,@(4,r15)
    mov.l	.LFUN_8c208440_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c208440_4a
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208440_40:
    mov.l	.LFUN_8c208440_60,r1
    mov.l	.LFUN_8c208440_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c208440_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c208440_58:
    .long	_DAT_8c1f6ce0
.LFUN_8c208440_5c:
    .long	FUN_8c2084c0
.LFUN_8c208440_60:
    .long	FUN_8c1f4ac0
.LFUN_8c208440_64:
    .long	_DAT_8c23d244
    .balign 32
    .size FUN_8c208440,.-FUN_8c208440
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208b40,"ax",@progbits
    .align 5
    .global FUN_8c208b40
    .type FUN_8c208b40,@function
FUN_8c208b40:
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
    mov.l	r4,@(4,r14)
    mov.l	.LFUN_8c208b40_c0,r1
    mov.l	@(36,r1),r1
    shll2	r1
    mov.l	.LFUN_8c208b40_c4,r2
    mov	r1,r11
    add	r2,r11
    mov.l	.LFUN_8c208b40_c8,r2
    mov	r1,r10
    add	r2,r10
    mov	#0,r12
.LFUN_8c208b40_2a:
    mov.l	@r10,r1
    tst	r1,r1
    bt	.LFUN_8c208b40_9a
    mov.l	@(4,r14),r0
    cmp/eq	r12,r0
    bt	.LFUN_8c208b40_9a
    mov.l	.LFUN_8c208b40_cc,r1
    mov.l	@(60,r1),r0
    cmp/eq	#1,r0
    bf	.LFUN_8c208b40_7c
    mov	r12,r0
    cmp/eq	#1,r0
    bt	.LFUN_8c208b40_48
    cmp/eq	#3,r0
    bf	.LFUN_8c208b40_7c
.LFUN_8c208b40_48:
    mov.l	.LFUN_8c208b40_d0,r1
    mov.l	@(0,r1),r3
    mov.l	@(0,r1),r1
    mov.l	.LFUN_8c208b40_d4,r2
    mov.l	@r1,r1
    and	r2,r1
    mov	r12,r2
    shll16	r2
    shll8	r2
    or	r2,r1
    mov.l	r1,@r3
    mov.l	.LFUN_8c208b40_d0,r8
    mov	r14,r9
    mov.l	.LFUN_8c208b40_d8,r13
.LFUN_8c208b40_64:
    add	#-4,r15
    mov.l	@(0,r8),r5
    mov.l	@(4,r8),r6
    mov.l	r9,@r15
    mov.l	.LFUN_8c208b40_dc,r4
    mov	#16,r7
    jsr	@r13
    nop
    add	#4,r15
    mov.w	.LFUN_8c208b40_be,r1
    cmp/eq	r1,r0
    bt	.LFUN_8c208b40_64
.LFUN_8c208b40_7c:
    mov	r14,r8
    mov.l	.LFUN_8c208b40_d8,r13
    mov.w	.LFUN_8c208b40_be,r9
.LFUN_8c208b40_82:
    add	#-4,r15
    mov.l	@r11,r5
    mov.l	@r10,r6
    add	#32,r6
    mov.l	r8,@r15
    mov.l	.LFUN_8c208b40_dc,r4
    mov	#16,r7
    jsr	@r13
    nop
    add	#4,r15
    cmp/eq	r9,r0
    bt	.LFUN_8c208b40_82
.LFUN_8c208b40_9a:
    add	#16,r10
    add	#16,r11
    add	#1,r12
    mov	#4,r1
    cmp/hi	r1,r12
    bf	.LFUN_8c208b40_2a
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
.LFUN_8c208b40_be:
    .short	0x0100
.LFUN_8c208b40_c0:
    .long	_DAT_8c31820c
.LFUN_8c208b40_c4:
    .long	_DAT_8c318254
.LFUN_8c208b40_c8:
    .long	_DAT_8c3182a4
.LFUN_8c208b40_cc:
    .long	_DAT_8c3182cc
.LFUN_8c208b40_d0:
    .long	_DAT_8c31830c
.LFUN_8c208b40_d4:
    .long	0xf0ffffff
.LFUN_8c208b40_d8:
    .long	FUN_8c214b80
.LFUN_8c208b40_dc:
    .long	0x10000000
    .size FUN_8c208b40,.-FUN_8c208b40
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208f00,"ax",@progbits
    .align 5
    .global FUN_8c208f00
    .type FUN_8c208f00,@function
FUN_8c208f00:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c208f00_18,r2
    mov.l	@r2,r1
    mov	r1,r0
    add	#1,r0
    and	#1,r0
    mov.l	r0,@r2
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c208f00_18:
    .long	_DAT_8c265b24
    .balign 32
    .size FUN_8c208f00,.-FUN_8c208f00
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c208f20,"ax",@progbits
    .align 5
    .global FUN_8c208f20
    .type FUN_8c208f20,@function
FUN_8c208f20:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov.l	.LFUN_8c208f20_138,r2
    mov	#1,r1
    mov.l	r1,@(16,r2)
    mov.l	.LFUN_8c208f20_13c,r2
    mov.l	.LFUN_8c208f20_140,r1
    mov.l	@(44,r1),r0
    mov	#1,r11
    and	r0,r11
    mov.l	@(8,r2),r0
    and	#16,r0
    tst	r0,r0
    bt	.LFUN_8c208f20_3a
    mov.l	.LFUN_8c208f20_144,r8
    mov	#8,r4
    mov	#2,r5
    jsr	@r8
    nop
    mov	#8,r4
    mov	#0,r5
    jsr	@r8
    nop
.LFUN_8c208f20_3a:
    mov	#32,r9
    mul.l	r9,r11
    sts	macl,r0
    mov.l	.LFUN_8c208f20_148,r1
    mov.l	@(r0,r1),r5
    mov.l	.LFUN_8c208f20_144,r8
    mov	#44,r4
    jsr	@r8
    nop
    mul.l	r9,r11
    sts	macl,r0
    mov.l	.LFUN_8c208f20_14c,r1
    mov.l	@(r0,r1),r5
    mov	r9,r4
    jsr	@r8
    nop
    mov.l	@(8,r10),r5
    mov	#96,r4
    jsr	@r8
    nop
    mov.l	@r10,r5
    mov	#72,r4
    jsr	@r8
    nop
    mov.l	@(4,r10),r5
    mov	#76,r4
    jsr	@r8
    nop
    mov.l	@(12,r10),r5
    mov	#104,r4
    jsr	@r8
    nop
    mov.l	@(16,r10),r5
    mov	#108,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c208f20_140,r2
    mov	#0,r1
    mov.l	r1,@(56,r2)
    mov	#0,r10
    mov.l	.LFUN_8c208f20_138,r9
    mov.l	.LFUN_8c208f20_150,r8
    mov	r2,r11
.LFUN_8c208f20_90:
    mov.l	@(20,r9),r1
    tst	r1,r1
    bt	.LFUN_8c208f20_a8
    mov.l	@(52,r8),r4
    mov.l	@(48,r8),r1
    jsr	@r1
    nop
    mov.l	@(56,r11),r2
    mov.l	@(48,r9),r1
    cmp/hi	r1,r2
    bf	.LFUN_8c208f20_90
    mov	#1,r10
.LFUN_8c208f20_a8:
    tst	r10,r10
    bt	.LFUN_8c208f20_100
    mov.l	.LFUN_8c208f20_154,r9
    mov.l	@(20,r9),r5
    mov.l	.LFUN_8c208f20_144,r8
    mov	#72,r4
    jsr	@r8
    nop
    mov.l	@(12,r9),r5
    mov	#76,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c208f20_158,r1
    mov.l	@(60,r1),r5
    mov	#104,r4
    jsr	@r8
    nop
    mov.l	@(0,r9),r5
    mov	#108,r4
    jsr	@r8
    nop
    mov.l	.LFUN_8c208f20_138,r1
    mov	#0,r2
    mov.l	r2,@(20,r1)
    mov.l	.LFUN_8c208f20_15c,r1
    mov.l	r2,@(0,r1)
    mov.l	.LFUN_8c208f20_160,r1
    mov.l	.LFUN_8c208f20_164,r2
    mov.l	@r1,r4
    jsr	@r2
    nop
    bra	.LFUN_8c208f20_120
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c208f20_100:
    mov.l	.LFUN_8c208f20_168,r9
    mov.l	@(60,r9),r5
    mov.l	.LFUN_8c208f20_144,r8
    mov.w	.LFUN_8c208f20_132,r4
    jsr	@r8
    nop
    mov.l	@(56,r9),r5
    mov	#-16,r1
    and	r1,r5
    mov.w	.LFUN_8c208f20_134,r4
    jsr	@r8
    nop
    mov	#20,r4
    mov	#-1,r5
    jsr	@r8
    nop
.LFUN_8c208f20_120:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c208f20_132:
    .short	0x008c
.LFUN_8c208f20_134:
    .short	0x0088
    nop
.LFUN_8c208f20_138:
    .long	_DAT_8c3180cc
.LFUN_8c208f20_13c:
    .long	_kmiDeviceExtension
.LFUN_8c208f20_140:
    .long	_DAT_8c31820c
.LFUN_8c208f20_144:
    .long	FUN_8c2178a0
.LFUN_8c208f20_148:
    .long	_DAT_8c31830c+56
.LFUN_8c208f20_14c:
    .long	_DAT_8c318358
.LFUN_8c208f20_150:
    .long	_DAT_8c31810c
.LFUN_8c208f20_154:
    .long	_DAT_8c31818c
.LFUN_8c208f20_158:
    .long	_DAT_8c31814c
.LFUN_8c208f20_15c:
    .long	_DAT_8c31824c
.LFUN_8c208f20_160:
    .long	_DAT_8c265b24
.LFUN_8c208f20_164:
    .long	FUN_8c20c080
.LFUN_8c208f20_168:
    .long	_DAT_8c31804c
    .balign 32
    .size FUN_8c208f20,.-FUN_8c208f20
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
    .section .text.FUN_8c2090a0,"ax",@progbits
    .align 5
    .global FUN_8c2090a0
    .type FUN_8c2090a0,@function
FUN_8c2090a0:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.l	@(24,r4),r0
    and	#4,r0
    tst	r0,r0
    bf	.LFUN_8c2090a0_12
    mov.l	@(4,r4),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c2090a0_18
.LFUN_8c2090a0_12:
    mov	#4,r0
    bra	.LFUN_8c2090a0_b2
    nop
.LFUN_8c2090a0_18:
    mov.l	@(8,r4),r2
    mov.l	.LFUN_8c2090a0_bc,r1
    and	r1,r2
    mov.l	.LFUN_8c2090a0_c0,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c2090a0_80
    cmp/hi	r1,r2
    bt	.LFUN_8c2090a0_40
    tst	r2,r2
    bt	.LFUN_8c2090a0_60
    bra	.LFUN_8c2090a0_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2090a0_40:
    mov.l	.LFUN_8c2090a0_c4,r1
    cmp/eq	r1,r2
    bt	.LFUN_8c2090a0_a0
    bra	.LFUN_8c2090a0_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2090a0_60:
    mov	#3,r7
    bra	.LFUN_8c2090a0_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2090a0_80:
    mov	#1,r7
    bra	.LFUN_8c2090a0_a2
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LFUN_8c2090a0_a0:
    mov	#2,r7
.LFUN_8c2090a0_a2:
    mov.l	.LFUN_8c2090a0_c8,r3
    mov.l	.LFUN_8c2090a0_cc,r1
    mov.l	@(20,r1),r1
    mov	#-8,r2
    and	r2,r1
    or	r7,r1
    mov.l	r1,@r3
    mov	#0,r0
.LFUN_8c2090a0_b2:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
    nop
.LFUN_8c2090a0_bc:
    .long	0x38000000
.LFUN_8c2090a0_c0:
    .long	0x08000000
.LFUN_8c2090a0_c4:
    .long	0x10000000
.LFUN_8c2090a0_c8:
    .long	_DAT_8c317e2c
.LFUN_8c2090a0_cc:
    .long	_DAT_8c31818c
    .balign 32
    .size FUN_8c2090a0,.-FUN_8c2090a0
#endif

#endif
