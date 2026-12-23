#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.FUN_8c205220,"ax",@progbits
    .align 5
    .global FUN_8c205220
    .type FUN_8c205220,@function
FUN_8c205220:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c205220_2a,r1
    add	r1,r4
    mov.l	@(16,r4),r1
    add	#-1,r1
    mov.l	r1,@(16,r4)
    mov	#0,r1
    mov.l	r1,@(12,r5)
    mov.w	.LFUN_8c205220_2c,r0
    mov.l	@(r0,r5),r1
    tst	r1,r1
    bt	.LFUN_8c205220_20
    jsr	@r1
    nop
.LFUN_8c205220_20:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205220_2a:
    .short	0x01fc
.LFUN_8c205220_2c:
    .short	0x0118
    .balign 32
    .size FUN_8c205220,.-FUN_8c205220

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2052c0,"ax",@progbits
    .align 5
    .global FUN_8c2052c0
    .type FUN_8c2052c0,@function
FUN_8c2052c0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	#0,r10
    mov.w	.LFUN_8c2052c0_68,r1
    mov	r9,r8
    add	r1,r8
    mov.w	.LFUN_8c2052c0_6a,r0
    mov.l	@(r0,r9),r1
    cmp/ge	r1,r10
    bt	.LFUN_8c2052c0_46
    mov.l	.LFUN_8c2052c0_74,r13
    mov.w	.LFUN_8c2052c0_6c,r12
    mov.w	.LFUN_8c2052c0_6e,r1
    mov	r9,r11
    add	r1,r11
.LFUN_8c2052c0_2e:
    mov.l	@(12,r8),r1
    tst	r1,r1
    bt	.LFUN_8c2052c0_3c
    mov	r9,r4
    mov	r8,r5
    jsr	@r13
    nop
.LFUN_8c2052c0_3c:
    add	#1,r10
    add	r12,r8
    mov.l	@(12,r11),r1
    cmp/ge	r1,r10
    bf	.LFUN_8c2052c0_2e
.LFUN_8c2052c0_46:
    mov.w	.LFUN_8c2052c0_70,r6
    mov.l	.LFUN_8c2052c0_78,r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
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
.LFUN_8c2052c0_68:
    .short	0x0210
.LFUN_8c2052c0_6a:
    .short	0x0208
.LFUN_8c2052c0_6c:
    .short	0x0124
.LFUN_8c2052c0_6e:
    .short	0x01fc
.LFUN_8c2052c0_70:
    .short	0x0d7c
    nop
.LFUN_8c2052c0_74:
    .long	FUN_8c205220
.LFUN_8c2052c0_78:
    .long	_memset
    .balign 32
    .size FUN_8c2052c0,.-FUN_8c2052c0
#endif

    .section .text.FUN_8c205380,"ax",@progbits
    .align 5
    .global FUN_8c205380
    .type FUN_8c205380,@function
FUN_8c205380:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c205380_3a,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.w	.LFUN_8c205380_3c,r2
    add	r2,r1
    mov	r4,r8
    add	r1,r8
    mov.l	@(12,r8),r0
    cmp/eq	#1,r0
    bt	.LFUN_8c205380_22
    mov	#-1,r0
    bra	.LFUN_8c205380_2e
    nop
.LFUN_8c205380_22:
    mov.l	.LFUN_8c205380_40,r1
    jsr	@r1
    nop
    mov	#2,r1
    mov.l	r1,@(12,r8)
    mov	#0,r0
.LFUN_8c205380_2e:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c205380_3a:
    .short	0x0124
.LFUN_8c205380_3c:
    .short	0x0210
    nop
.LFUN_8c205380_40:
    .long	FUN_8c205460
    .balign 32
    .size FUN_8c205380,.-FUN_8c205380

    .section .text.FUN_8c2053e0,"ax",@progbits
    .align 5
    .global FUN_8c2053e0
    .type FUN_8c2053e0,@function
FUN_8c2053e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r12
    mov	#0,r9
    mov.w	.LFUN_8c2053e0_64,r1
    mov	r10,r8
    add	r1,r8
    mov.w	.LFUN_8c2053e0_66,r0
    mov.l	@(r0,r10),r1
    cmp/ge	r1,r9
    bt	.LFUN_8c2053e0_4e
    mov.w	.LFUN_8c2053e0_68,r13
    mov.w	.LFUN_8c2053e0_6a,r1
    mov	r10,r11
    add	r1,r11
.LFUN_8c2053e0_2e:
    mov.l	@(12,r8),r1
    tst	r1,r1
    bt	.LFUN_8c2053e0_44
    mov.l	@(16,r8),r1
    cmp/gt	r12,r1
    bt	.LFUN_8c2053e0_44
    mov	r10,r4
    mov	r9,r5
    mov.l	.LFUN_8c2053e0_6c,r1
    jsr	@r1
    nop
.LFUN_8c2053e0_44:
    add	#1,r9
    add	r13,r8
    mov.l	@(12,r11),r1
    cmp/ge	r1,r9
    bf	.LFUN_8c2053e0_2e
.LFUN_8c2053e0_4e:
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
.LFUN_8c2053e0_64:
    .short	0x0210
.LFUN_8c2053e0_66:
    .short	0x0208
.LFUN_8c2053e0_68:
    .short	0x0124
.LFUN_8c2053e0_6a:
    .short	0x01fc
.LFUN_8c2053e0_6c:
    .long	FUN_8c205380
    .balign 32
    .size FUN_8c2053e0,.-FUN_8c2053e0

    .section .text.FUN_8c205460,"ax",@progbits
    .align 5
    .global FUN_8c205460
    .type FUN_8c205460,@function
FUN_8c205460:
    mov.l	r14,@-r15
    mov	r15,r14
    mov.w	.LFUN_8c205460_26,r1
    mul.l	r1,r5
    sts	macl,r1
    mov.w	.LFUN_8c205460_28,r2
    add	r2,r1
    mov	r4,r2
    add	r1,r2
    mov.l	@(12,r2),r1
    tst	r1,r1
    bt	.LFUN_8c205460_1e
    mov.w	.LFUN_8c205460_2a,r0
    mov.l	@(r0,r4),r1
    mov.l	r1,@(20,r2)
.LFUN_8c205460_1e:
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.LFUN_8c205460_26:
    .short	0x0124
.LFUN_8c205460_28:
    .short	0x0210
.LFUN_8c205460_2a:
    .short	0x0204
    .balign 32
    .size FUN_8c205460,.-FUN_8c205460

    .section .text.syIntChkDump,"ax",@progbits
    .align 5
    .global syIntChkDump
    .type syIntChkDump,@function
syIntChkDump:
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
    extu.w	r4,r4
    mov.l	r4,@r14
    mov.w	.LsyIntChkDump_1b2,r1
    mov	r4,r0
    cmp/eq	r1,r0
    bt	.LsyIntChkDump_4e
    cmp/gt	r1,r0
    bt	.LsyIntChkDump_40
    add	#-64,r1
    cmp/eq	r1,r0
    bt	.LsyIntChkDump_4e
.LsyIntChkDump_2a:
    bra	.LsyIntChkDump_25e
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LsyIntChkDump_40:
    mov.w	.LsyIntChkDump_1b4,r1
    mov.l	@r14,r0
    cmp/eq	r1,r0
    bt	.LsyIntChkDump_4e
    add	#64,r1
    cmp/eq	r1,r0
    bf	.LsyIntChkDump_2a
.LsyIntChkDump_4e:
    mov.l	.LsyIntChkDump_1bc,r10
    mov.l	r5,@r10
    mov.l	.LsyIntChkDump_1c0,r1
    jsr	@r1
    nop
    mov.l	r0,@(4,r14)
    mov.l	.LsyIntChkDump_1c4,r12
    mov.l	.LsyIntChkDump_1c8,r4
    jsr	@r12
    nop
    mov.l	.LsyIntChkDump_1cc,r8
    mov.l	.LsyIntChkDump_1d0,r4
    mov	#10,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LsyIntChkDump_1d4,r4
    mov	#18,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LsyIntChkDump_1d8,r4
    mov	#26,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LsyIntChkDump_1dc,r4
    mov	#34,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LsyIntChkDump_1e0,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	#124,r1
    mov.l	.LsyIntChkDump_1e4,r9
    mov.l	@(44,r1),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_1e8,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	#124,r1
    mov.l	@(48,r1),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_1ec,r4
    mov	#45,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	@r10,r1
    mov.w	.LsyIntChkDump_1b6,r11
    mov	r1,r2
    add	r11,r2
    mov.l	@(52,r2),r13
    mov.l	@(4,r1),r1
    mov.l	r1,@(52,r2)
    mov.l	.LsyIntChkDump_1f0,r4
    mov	#53,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	r13,@(52,r1)
    mov.l	.LsyIntChkDump_1f4,r4
    mov	#2,r5
    mov	#8,r6
    jsr	@r8
    nop
    mov.l	.LsyIntChkDump_1f8,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	@(52,r1),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_1fc,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	@(56,r1),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_200,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r11,r1
    mov.l	@(60,r1),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_204,r4
    jsr	@r12
    nop
    mov.l	@r10,r0
    mov.w	.LsyIntChkDump_1b8,r8
    mov.l	@(r0,r8),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_208,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    mov.l	@r1,r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_20c,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r8,r1
    mov.l	@(4,r1),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_210,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r8,r1
    mov.l	@(8,r1),r4
    jsr	@r9
    nop
    mov.l	.LsyIntChkDump_214,r4
    jsr	@r12
    nop
    mov.l	@r10,r1
    add	r8,r1
    mov.l	@(12,r1),r4
    jsr	@r9
    nop
    mov	#0,r9
    mov	r12,r10
    mov.l	.LsyIntChkDump_218,r12
    mov.l	.LsyIntChkDump_1e4,r11
.LsyIntChkDump_166:
    mov	#3,r1
    and	r9,r1
    tst	r1,r1
    bf	.LsyIntChkDump_174
    mov.l	.LsyIntChkDump_21c,r4
    jsr	@r10
    nop
.LsyIntChkDump_174:
    mov	r9,r0
    shll2	r0
    mov.l	@(r0,r12),r8
    mov	r8,r4
    jsr	@r11
    nop
    mov.l	.LsyIntChkDump_220,r4
    jsr	@r10
    nop
    mov.l	@r8,r4
    jsr	@r11
    nop
    mov.l	.LsyIntChkDump_224,r4
    jsr	@r10
    nop
    add	#1,r9
    mov	#68,r1
    cmp/gt	r1,r9
    bf	.LsyIntChkDump_166
    mov.l	.LsyIntChkDump_1c4,r8
    mov.l	.LsyIntChkDump_21c,r4
    jsr	@r8
    nop
    mov.l	@(4,r14),r1
    tst	r1,r1
    bf	.LsyIntChkDump_240
    mov.l	.LsyIntChkDump_228,r4
    jsr	@r8
    nop
    bra	.LsyIntChkDump_248
    nop
.LsyIntChkDump_1b2:
    .short	0x0340
.LsyIntChkDump_1b4:
    .short	0x0380
.LsyIntChkDump_1b6:
    .short	0x00bc
.LsyIntChkDump_1b8:
    .short	0x00fc
    nop
.LsyIntChkDump_1bc:
    .long	syIntChkDumpWork
.LsyIntChkDump_1c0:
    .long	syIntAdrChk_init
.LsyIntChkDump_1c4:
    .long	syIntAdrChk_prints
.LsyIntChkDump_1c8:
    .long	_sygIntAdrChk_adress+0x114
.LsyIntChkDump_1cc:
    .long	syIntAdrChk_dumpline
.LsyIntChkDump_1d0:
    .long	_sygIntAdrChk_adress+0x138
.LsyIntChkDump_1d4:
    .long	_sygIntAdrChk_adress+0x144
.LsyIntChkDump_1d8:
    .long	_sygIntAdrChk_adress+0x150
.LsyIntChkDump_1dc:
    .long	_sygIntAdrChk_adress+0x15c
.LsyIntChkDump_1e0:
    .long	_sygIntAdrChk_adress+0x168
.LsyIntChkDump_1e4:
    .long	syIntAdrChk_printh
.LsyIntChkDump_1e8:
    .long	_sygIntAdrChk_adress+0x170
.LsyIntChkDump_1ec:
    .long	_sygIntAdrChk_adress+0x17c
.LsyIntChkDump_1f0:
    .long	_sygIntAdrChk_adress+0x18c
.LsyIntChkDump_1f4:
    .long	_sygIntAdrChk_adress+0x198
.LsyIntChkDump_1f8:
    .long	_sygIntAdrChk_adress+0x1a8
.LsyIntChkDump_1fc:
    .long	_sygIntAdrChk_adress+0x1b0
.LsyIntChkDump_200:
    .long	_sygIntAdrChk_adress+0x1b8
.LsyIntChkDump_204:
    .long	_sygIntAdrChk_adress+0x1c0
.LsyIntChkDump_208:
    .long	_sygIntAdrChk_adress+0x1c8
.LsyIntChkDump_20c:
    .long	_sygIntAdrChk_adress+0x1d0
.LsyIntChkDump_210:
    .long	_sygIntAdrChk_adress+0x1d8
.LsyIntChkDump_214:
    .long	_sygIntAdrChk_adress+0x1e0
.LsyIntChkDump_218:
    .long	_sygIntAdrChk_adress
.LsyIntChkDump_21c:
    .long	_sygIntAdrChk_adress+0x1e8
.LsyIntChkDump_220:
    .long	_sygIntAdrChk_adress+0x1ec
.LsyIntChkDump_224:
    .long	_sygIntAdrChk_adress+0x1f0
.LsyIntChkDump_228:
    .long	_sygIntAdrChk_adress+0x1f4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.LsyIntChkDump_240:
    mov.l	.LsyIntChkDump_278,r1
    mov.l	.LsyIntChkDump_27c,r4
    jsr	@r1
    nop
.LsyIntChkDump_248:
    mov.l	.LsyIntChkDump_280,r8
.LsyIntChkDump_24a:
    jsr	@r8
    nop
    cmp/eq	#13,r0
    bf	.LsyIntChkDump_24a
    mov.l	.LsyIntChkDump_284,r1
    mov.l	@r14,r2
    mov.l	r2,@r1
    mov.l	.LsyIntChkDump_288,r1
    jsr	@r1
    nop
.LsyIntChkDump_25e:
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
    nop
.LsyIntChkDump_278:
    .long	syIntAdrChk_prints
.LsyIntChkDump_27c:
    .long	_sygIntAdrChk_adress+0x240
.LsyIntChkDump_280:
    .long	syIntAdrChk_getchar
.LsyIntChkDump_284:
    .long	0xff000024
.LsyIntChkDump_288:
    .long	syIntAdrChk_finish
    .balign 32
    .size syIntChkDump,.-syIntChkDump

    .section .text.FUN_8c206220,"ax",@progbits
    .align 5
    .global syIntAdrChk_printh
    .type syIntAdrChk_printh,@function
syIntAdrChk_printh:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	#28,r8
    mov	#9,r11
    mov.l	.LFUN_8c206220_4c,r10
.LFUN_8c206220_16:
    neg	r8,r1
    mov	r9,r0
    shld	r1,r0
    and	#15,r0
    cmp/hi	r11,r0
    bf	.LFUN_8c206220_28
    add	#55,r0
    bra	.LFUN_8c206220_2e
    nop
.LFUN_8c206220_28:
    mov	r0,r1
    add	#48,r1
    extu.b	r1,r0
.LFUN_8c206220_2e:
    exts.b	r0,r4
    jsr	@r10
    nop
    add	#-4,r8
    cmp/pz	r8
    bt	.LFUN_8c206220_16
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c206220_4c:
    .long	syIntAdrChk_putchar
    .balign 32, 0
    .size syIntAdrChk_printh,.-syIntAdrChk_printh

    .section .text._vmsfs_compare_block,"ax",@progbits
    .align 5
    .global _vmsfs_compare_block
    .type _vmsfs_compare_block,@function
_vmsfs_compare_block:
    mov.l	r14,@-r15
    mov	r15,r14
    mov	#0,r0
    mov	#0,r3
    mov.w	.L_vmsfs_compare_block_2a,r7
.L_vmsfs_compare_block_a:
    mov.b	@r4,r2
    extu.b	r2,r2
    mov.b	@r5,r1
    extu.b	r1,r1
    cmp/eq	r1,r2
    bt	.L_vmsfs_compare_block_18
    mov	#-1,r0
.L_vmsfs_compare_block_18:
    add	#1,r3
    add	#1,r4
    add	#1,r5
    cmp/gt	r7,r3
    bf	.L_vmsfs_compare_block_a
    mov	r14,r15
    mov.l	@r15+,r14
    rts
    nop
.L_vmsfs_compare_block_2a:
    .short	0x01ff
    .balign 32
    .size _vmsfs_compare_block,.-_vmsfs_compare_block

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c204f40,"ax",@progbits
    .align 5
    .global FUN_8c204f40
    .type FUN_8c204f40,@function
FUN_8c204f40:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	#0,r10
    mov.w	.LFUN_8c204f40_68,r1
    mov	r9,r8
    add	r1,r8
    mov.w	.LFUN_8c204f40_6a,r0
    mov.l	@(r0,r9),r1
    cmp/ge	r1,r10
    bt	.LFUN_8c204f40_46
    mov.l	.LFUN_8c204f40_74,r13
    mov.w	.LFUN_8c204f40_6c,r12
    mov.w	.LFUN_8c204f40_6e,r1
    mov	r9,r11
    add	r1,r11
.LFUN_8c204f40_2e:
    mov.l	@(12,r8),r1
    tst	r1,r1
    bt	.LFUN_8c204f40_3c
    mov	r9,r4
    mov	r8,r5
    jsr	@r13
    nop
.LFUN_8c204f40_3c:
    add	#1,r10
    add	r12,r8
    mov.l	@(12,r11),r1
    cmp/ge	r1,r10
    bf	.LFUN_8c204f40_2e
.LFUN_8c204f40_46:
    mov.w	.LFUN_8c204f40_70,r6
    mov.l	.LFUN_8c204f40_78,r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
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
.LFUN_8c204f40_68:
    .short	0x0210
.LFUN_8c204f40_6a:
    .short	0x0208
.LFUN_8c204f40_6c:
    .short	0x0124
.LFUN_8c204f40_6e:
    .short	0x01fc
.LFUN_8c204f40_70:
    .short	0x0d7c
    nop
.LFUN_8c204f40_74:
    .long	FUN_8c205220
.LFUN_8c204f40_78:
    .long	_memset
    .balign 32
    .size FUN_8c204f40,.-FUN_8c204f40
#endif

#endif
