#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    /* BackupInfo fields and their corresponding VMU file header offsets. */
    .equ INFO_PALETTE,      68
    .equ INFO_ICONS,        72
    .equ INFO_ICON_COUNT,   76
    .equ INFO_ICON_SPEED,   78
    .equ INFO_EYECATCH,     80
    .equ INFO_TYPE,         84
    .equ INFO_DATA,         88
    .equ INFO_LENGTH,       92
    .equ HEADER_COUNT,      64
    .equ HEADER_SPEED,      66
    .equ HEADER_TYPE,       68
    .equ HEADER_CRC,        70
    .equ HEADER_LENGTH,     72
    .equ HEADER_PALETTE,    96
    .equ HEADER_SIZE,       128
    .equ BLOCK_SIZE,        512

    .section .text.buMakeBackupFileImage,"ax",@progbits
    .align 5
    .global _buMakeBackupFileImage
    .type _buMakeBackupFileImage,@function
_buMakeBackupFileImage:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r11,@-r15
    mov.l   r12,@-r15
    mov.l   r13,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    add     #-16,r15
    mov     r15,r14
    mov.l   r4,@r14
    mov     r5,r10

    /* Reject missing icons, invalid counts and unsupported eyecatch formats. */
    mov     r10,r1
    add     #INFO_ICON_COUNT,r1
    mov.w   @r1,r1
    tst     r1,r1
    bt      .Linvalid
    mov     r10,r1
    add     #INFO_ICON_COUNT,r1
    mov.w   @r1,r2
    mov     #3,r1
    cmp/hi  r1,r2
    bt      .Linvalid
    mov     r10,r1
    add     #INFO_TYPE,r1
    mov.w   @r1,r2
    mov     #3,r1
    cmp/hi  r1,r2
    bt      .Linvalid
    mov     r10,r1
    add     #64,r1
    mov.l   @(INFO_PALETTE-64,r1),r1
    tst     r1,r1
    bt      .Linvalid
    mov     r10,r1
    add     #64,r1
    mov.l   @(INFO_ICONS-64,r1),r1
    tst     r1,r1
    bt      .Linvalid
    mov     r10,r1
    add     #INFO_TYPE,r1
    mov.w   @r1,r1
    tst     r1,r1
    bt      .Lprepare
    mov     r10,r1
    add     #64,r1
    mov.l   @(INFO_EYECATCH-64,r1),r1
    tst     r1,r1
    bf      .Lprepare
.Linvalid:
    mov.w   .LinvalidParameter,r0
    bra     .Lreturn
    nop

    /* Space-pad both descriptions and zero-pad the application identifier. */
.Lprepare:
    mov.l   @r14,r11
    mov     #HEADER_PALETTE,r6
    mov.l   .LclearHeader,r8
    mov     r11,r4
    mov     #0,r5
    jsr     @r8
    nop
    mov     r11,r4
    mov     #32,r5
    mov     #16,r6
    jsr     @r8
    nop
    mov     r11,r4
    add     #16,r4
    mov     #32,r5
    mov     #32,r6
    jsr     @r8
    nop
    mov     r11,r2
    add     #48,r2
    mov     #0,r1
    mov.l   r1,@(48,r11)
    mov.l   r1,@(4,r2)
    mov.l   r1,@(8,r2)
    mov.l   r1,@(12,r2)

    mov     r11,r7
    mov     r10,r3
    mov     #0,r6
    mov     #15,r2
    mov.b   @r10,r1
    tst     r1,r1
    bt      .LlongDescription
.LcopyShort:
    mov.b   @r3+,r1
    mov.b   r1,@r7
    add     #1,r7
    add     #1,r6
    cmp/gt  r2,r6
    bt      .LlongDescription
    mov.b   @r3,r1
    tst     r1,r1
    bf      .LcopyShort

    .macro copy_field target, source, length
    mov     r11,r7
    add     #\target,r7
    mov     r10,r3
    add     #\source,r3
    mov     #0,r6
    mov     #(\length-1),r5
    mov.b   @r3,r1
    mov     r1,r2
    tst     r1,r1
    bt      2f
1:
    mov.b   r2,@r7
    add     #1,r3
    add     #1,r7
    add     #1,r6
    cmp/gt  r5,r6
    bt      2f
    mov.b   @r3,r2
    tst     r2,r2
    bf      1b
2:
    .endm
.LlongDescription:
    copy_field 16,18,32
    copy_field 48,52,16

    /* r13 holds icon bytes and r12 counts the complete unpadded image. */
    mov.l   .Licons,r1
    mov     r10,r6
    add     #INFO_ICON_COUNT,r6
    mov.w   @r6,r0
    and     #3,r0
    shll2   r0
    mov.l   @(r0,r1),r13
    mov.l   .Leyecatches,r1
    mov     r10,r7
    add     #INFO_TYPE,r7
    mov.w   @r7,r0
    and     #3,r0
    shll2   r0
    mov.l   @(r0,r1),r1
    mov.l   r1,@(4,r14)
    mov.w   .LheaderSize,r3
    add     r3,r1
    mov     r13,r12
    add     r1,r12
    mov     r10,r5
    add     #64,r5
    mov.l   @(INFO_LENGTH-64,r5),r1
    add     r1,r12
    mov     r11,r2
    add     #HEADER_SPEED,r2
    mov     r10,r1
    add     #INFO_ICON_SPEED,r1
    mov.w   @r1,r1
    mov.w   r1,@r2
    add     #(HEADER_COUNT-HEADER_SPEED),r2
    mov.w   @r6,r1
    mov.w   r1,@r2

    /* Save offsets for the optional eyecatch and application data. */
    mov.w   @r7,r1
    tst     r1,r1
    bt      .LnoEyecatch
    mov.l   @(INFO_EYECATCH-64,r5),r1
    tst     r1,r1
    bf      .LhasEyecatch
.LnoEyecatch:
    mov     r11,r2
    add     #HEADER_TYPE,r2
    mov     #0,r1
    mov.w   r1,@r2
    mov     #0,r1
    bra     .LsetEyecatchOffset
    nop
.LhasEyecatch:
    mov     r11,r2
    add     #HEADER_TYPE,r2
    mov     r10,r1
    add     #INFO_TYPE,r1
    mov.w   @r1,r1
    mov.w   r1,@r2
    mov.w   .LheaderSize,r1
    add     r13,r1
.LsetEyecatchOffset:
    mov.l   r1,@(8,r14)
    mov     r10,r2
    add     #64,r2
    mov.l   @(INFO_LENGTH-64,r2),r1
    tst     r1,r1
    bt      .LnoData
    mov.l   @(INFO_DATA-64,r2),r1
    tst     r1,r1
    bf      .LhasData
.LnoData:
    mov     r11,r2
    add     #64,r2
    mov     #0,r1
    mov.l   r1,@(HEADER_LENGTH-64,r2)
    bra     .LsetDataOffset
    nop

.LinvalidParameter: .short -256
.LheaderSize:       .short HEADER_SIZE
    .align 2
.LclearHeader:      .long _memset
.Licons:            .long _buIconBytes
.Leyecatches:       .long _buEyecatchBytes

.LhasData:
    mov     r11,r2
    add     #64,r2
    mov     r10,r1
    add     #64,r1
    mov.l   @(INFO_LENGTH-64,r1),r1
    mov.l   r1,@(HEADER_LENGTH-64,r2)
    mov.w   .Lpayload,r1
    mov.l   @(4,r14),r2
    add     r2,r1
    add     r13,r1
.LsetDataOffset:
    mov.l   r1,@(12,r14)

    tst     r13,r13
    bt      .LcopyEyecatch
    mov     r10,r8
    add     #64,r8
    mov.l   @(INFO_PALETTE-64,r8),r5
    mov     #32,r6
    mov.l   .Lcopy,r9
    mov.l   @r14,r4
    add     #HEADER_PALETTE,r4
    jsr     @r9
    nop
    mov.l   @(INFO_ICONS-64,r8),r5
    mov.l   @r14,r4
    mov.w   .Lpayload,r1
    add     r1,r4
    mov     r13,r6
    jsr     @r9
    nop
.LcopyEyecatch:
    mov.l   @(4,r14),r2
    tst     r2,r2
    bt      .LcopyData
    mov     r10,r1
    add     #64,r1
    mov.l   @(INFO_EYECATCH-64,r1),r5
    mov.l   .Lcopy,r1
    mov.l   @r14,r4
    mov.l   @(8,r14),r2
    add     r2,r4
    mov.l   @(4,r14),r6
    jsr     @r1
    nop
.LcopyData:
    mov     r10,r1
    add     #64,r1
    mov.l   @(INFO_LENGTH-64,r1),r6
    tst     r6,r6
    bt      .LpadBlock
    mov.l   @(INFO_DATA-64,r1),r5
    mov.l   .Lcopy,r1
    mov.l   @r14,r4
    mov.l   @(12,r14),r2
    add     r2,r4
    jsr     @r1
    nop

    /* Padding is excluded from the CRC and included in the block count. */
.LpadBlock:
    mov.w   .LblockMask,r1
    and     r12,r1
    tst     r1,r1
    bt      .Lchecksum
    mov.w   .LblockSize,r6
    sub     r1,r6
    mov.l   .LclearTail,r1
    mov.l   @r14,r4
    add     r12,r4
    mov     #0,r5
    jsr     @r1
    nop
.Lchecksum:
    mov.l   .Lcrc,r1
    mov.l   @r14,r4
    mov     r12,r5
    jsr     @r1
    nop
    mov     r11,r1
    add     #HEADER_CRC,r1
    mov.w   r0,@r1
    mov     r12,r2
    shlr8   r2
    shlr    r2
    mov.w   .LblockMask,r1
    tst     r1,r12
    mov     #-1,r1
    negc    r1,r0
    add     r2,r0
.Lreturn:
    add     #16,r14
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r13
    mov.l   @r15+,r12
    mov.l   @r15+,r11
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.Lpayload:    .short HEADER_SIZE
.LblockMask:  .short BLOCK_SIZE-1
.LblockSize:  .short BLOCK_SIZE
    .align 2
.Lcopy:       .long _memcpy
.LclearTail:  .long _memset
.Lcrc:        .long _buCalcCRC
    .balign 32
    .size _buMakeBackupFileImage,.-_buMakeBackupFileImage

#endif
