#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_TEXTURE_DESC FUN_8c20f9a0
#define KM_TEXTURE_WRITE FUN_8c2179a0
#define KM_TEXTURE_RELEASE FUN_8c211e60
#define KM_TEXTURE_MEMORY FUN_8c212100
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_TEXTURE_DESC FUN_0c205840
#define KM_TEXTURE_WRITE FUN_0c20d840
#define KM_TEXTURE_RELEASE FUN_8c211e60
#define KM_TEXTURE_MEMORY FUN_0c207fa0
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_TEXTURE_DESC FUN_8c20f620
#define KM_TEXTURE_WRITE FUN_8c217620
#define KM_TEXTURE_RELEASE FUN_8c211ae0
#define KM_TEXTURE_MEMORY FUN_8c211d80
#else
#define KM_TEXTURE_DESC FUN_8c210ba0
#define KM_TEXTURE_WRITE FUN_8c218ba0
#define KM_TEXTURE_RELEASE FUN_8c211ae0
#define KM_TEXTURE_MEMORY FUN_8c213300
#endif

    .section .text.kmSetStrideWidth,"ax",@progbits
    .align 5
    .global kmSetStrideWidth
    .type kmSetStrideWidth,@function
kmSetStrideWidth:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.w   .LstrideMask,r1
    mov     r4,r8
    and     r1,r8
    mov     #-5,r1
    shad    r1,r8
    mov.w   .LtextureControl,r9
    mov.l   .Lread,r1
    mov     r9,r4
    jsr     @r1
    nop
    mov     #-32,r1
    mov     r0,r5
    and     r1,r5
    or      r8,r5
    mov.l   .Lwrite,r1
    mov     r9,r4
    jsr     @r1
    nop
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LstrideMask:        .short 0x3e0
.LtextureControl:    .short 0xe4
    .align 2
.Lread:              .long FUN_8c217900
.Lwrite:             .long _kmiWriteRegister
    .balign 32
    .size kmSetStrideWidth,.-kmSetStrideWidth

    .section .text.kmCreateTextureSurface,"ax",@progbits
    .align 5
    .global kmCreateTextureSurface
    .type kmCreateTextureSurface,@function
kmCreateTextureSurface:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r9
    mov.l   .Ldescriptor,r1
    jsr     @r1
    nop
    mov     r0,r8
    tst     r8,r8
    bf      .LcreateReturn
    mov.l   @r9,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .Llinear
    mov.l   .LallocateVQ,r1
    mov     r9,r4
    jsr     @r1
    nop
    bra     .Lallocated
    nop
    .align 5
.Llinear:
    mov.l   .Lallocate,r1
    mov.l   @(20,r9),r4
    mov     r9,r5
    jsr     @r1
    nop
.Lallocated:
    mov     r0,r8
    mov     r8,r0
    cmp/eq  #3,r0
    bf      .LstoreAddress
    mov.l   .Lerror,r1
    mov     r8,r4
    jsr     @r1
    nop
.LstoreAddress:
    mov.l   .LlastAddress,r1
    mov.l   @(28,r9),r2
    mov.l   .Lvram,r3
    add     r3,r2
    mov.l   r2,@r1
    mov     r8,r0
.LcreateReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
    .align 2
.Ldescriptor:        .long KM_TEXTURE_DESC
.LallocateVQ:        .long FUN_8c211ce0
.Lallocate:          .long FUN_8c211a40
.Lerror:             .long FUN_8c217840
.LlastAddress:       .long _kmiHardwareResource-0x274
.Lvram:              .long 0x04000000
    .balign 32
    .size kmCreateTextureSurface,.-kmCreateTextureSurface

    .section .text.kmLoadTexture,"ax",@progbits
    .align 5
    .global kmLoadTexture
    .type kmLoadTexture,@function
kmLoadTexture:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r6,r0
    mov     r7,r1
    cmp/eq  #1,r0
    bt      .Lunsupported
    mov     r1,r0
    cmp/eq  #1,r0
    bf      .Lsource
.Lunsupported:
    mov     #4,r0
    bra     .LloadReturn
    nop
.Lsource:
    mov.l   @r4,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LcheckMip
    mov.l   @(12,r4),r6
    mov.l   @(24,r4),r7
    mov.l   .LloadVQ,r1
    mov.l   @(28,r4),r4
    jsr     @r1
    nop
    bra     .Lloaded
    nop
    .align 5
.LcheckMip:
    mov.l   @(24,r4),r0
    and     #45,r0
    cmp/eq  #5,r0
    bf      .Lraw
    mov.l   @(12,r4),r6
    mov.l   .LloadMip,r1
    mov.l   @(28,r4),r4
    jsr     @r1
    nop
    bra     .Lloaded
    nop
    .align 5
.Lraw:
    mov.l   @(20,r4),r6
    mov.l   .LloadRaw,r1
    mov.l   @(28,r4),r4
    jsr     @r1
    nop
.Lloaded:
    mov     #0,r0
.LloadReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LloadVQ:            .long FUN_8c210420
.LloadMip:           .long FUN_8c210220
.LloadRaw:           .long KM_TEXTURE_WRITE
    .balign 32
    .size kmLoadTexture,.-kmLoadTexture

    .section .text.kmLoadTextureBlock,"ax",@progbits
    .align 5
    .global kmLoadTextureBlock
    .type kmLoadTextureBlock,@function
kmLoadTextureBlock:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r3
    mov.l   @r3,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LblockOffset
    mov     #4,r0
    bra     .LblockReturn
    nop
.LblockOffset:
    mov.l   @(24,r3),r0
    and     #45,r0
    cmp/eq  #5,r0
    movt    r0
    neg     r0,r0
    and     #4,r0
    mov     #32,r1
    mul.l   r1,r7
    sts     macl,r2
    mul.l   r2,r6
    sts     macl,r4
    add     r0,r4
    mov.l   @(20,r3),r1
    mov     r1,r6
    sub     r4,r6
    cmp/hs  r1,r4
    bf      .LblockLength
    mov     #12,r0
    bra     .LblockReturn
    nop
.LblockLength:
    cmp/hi  r2,r6
    bf      .LblockCopy
    mov     r2,r6
.LblockCopy:
    mov.l   @(28,r3),r1
    mov.l   .LblockWrite,r2
    add     r1,r4
    jsr     @r2
    nop
    mov     #0,r0
.LblockReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LblockWrite:        .long KM_TEXTURE_WRITE
    .size kmLoadTextureBlock,.-kmLoadTextureBlock

    .section .text.kmLoadTexturePart,"ax",@progbits
    .align 5
    .global kmLoadTexturePart
    .type kmLoadTexturePart,@function
kmLoadTexturePart:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r2
    mov     #-4,r1
    mov     r6,r4
    and     r1,r4
    and     r1,r7
    tst     r7,r7
    bt      .LpartDone
    mov.l   @r2,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LpartOffset
    mov     #4,r0
    bra     .LpartReturn
    nop
.LpartOffset:
    mov.l   @(24,r2),r0
    and     #45,r0
    cmp/eq  #5,r0
    movt    r0
    neg     r0,r0
    and     #4,r0
    add     r0,r4
    mov.l   @(20,r2),r1
    mov     r1,r6
    sub     r4,r6
    cmp/hs  r1,r4
    bf      .LpartLength
    mov     #7,r0
    bra     .LpartReturn
    nop
.LpartLength:
    cmp/hi  r7,r6
    bf      .LpartCopy
    mov     r7,r6
.LpartCopy:
    mov.l   @(28,r2),r1
    mov.l   .LpartWrite,r2
    add     r1,r4
    jsr     @r2
    nop
.LpartDone:
    mov     #0,r0
.LpartReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LpartWrite:         .long KM_TEXTURE_WRITE
    .size kmLoadTexturePart,.-kmLoadTexturePart

    .section .text.kmFreeTexture,"ax",@progbits
    .align 5
    .global kmFreeTexture
    .type kmFreeTexture,@function
kmFreeTexture:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   @r4,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LfreeLinear
    mov.l   .LreleaseVQ,r1
    jsr     @r1
    nop
    bra     .LfreeReturn
    nop
    .align 5
.LfreeLinear:
    mov.l   .Lrelease,r1
    mov.l   @(28,r4),r4
    jsr     @r1
    nop
.LfreeReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LreleaseVQ:         .long FUN_8c211fc0
.Lrelease:           .long KM_TEXTURE_RELEASE
    .balign 32
    .size kmFreeTexture,.-kmFreeTexture

    .section .text.kmGetFreeTextureMem,"ax",@progbits
    .align 5
    .global kmGetFreeTextureMem
    .type kmGetFreeTextureMem,@function
kmGetFreeTextureMem:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    add     #-16,r15
    mov     r15,r14
    mov     r4,r8
    mov     r5,r9
    mov     r14,r4
    mov     r14,r5
    add     #4,r5
    mov     r14,r6
    add     #8,r6
    mov     r14,r7
    add     #12,r7
    mov.l   .LgetMemory,r1
    jsr     @r1
    nop
    mov.l   @r14,r1
    mov.l   @(4,r14),r2
    add     r2,r1
    mov.l   @(8,r14),r2
    add     r2,r1
    mov.l   r1,@r8
    mov.l   @(12,r14),r1
    mov.l   r1,@r9
    add     #16,r14
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LgetMemory:         .long KM_TEXTURE_MEMORY
    .balign 32
    .size kmGetFreeTextureMem,.-kmGetFreeTextureMem

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_CODEBOOK_SIZES _DAT_8c23d2ac+84
#define KM_START_DMA FUN_8c214b80
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_CODEBOOK_SIZES _DAT_0c230940+72
#define KM_START_DMA FUN_0c20aa20
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_CODEBOOK_SIZES _DAT_8c23beec+84
#define KM_START_DMA FUN_8c214800
#else
#define KM_CODEBOOK_SIZES _DAT_8c2395ac+84
#define KM_START_DMA FUN_8c215d80
#endif

    .section .text.kmCreateCombinedTextureSurface,"ax",@progbits
    .align 5
    .global kmCreateCombinedTextureSurface
    .type kmCreateCombinedTextureSurface,@function
kmCreateCombinedTextureSurface:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r9
    mov     r5,r10
    mov     r7,r1
    mov.l   @(20,r14),r7
    mov.l   .LcombinedDesc,r2
    mov     r6,r5
    mov     r1,r6
    jsr     @r2
    nop
    mov     r0,r8
    tst     r8,r8
    bf      .LcombinedReturn
    mov.l   @r9,r1
    mov.l   r1,@r10
    .irp off,4,8,12,16,20,24
    mov.l   @(\off,r9),r1
    mov.l   r1,@(\off,r10)
    .endr
    mov.l   @r9,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LcombinedLinear
    mov.l   .LcombinedVQ,r1
    mov     r9,r4
    jsr     @r1
    nop
    mov     r0,r8
    cmp/eq  #3,r0
    bt      .LcombinedError
    mov.l   .LcombinedVQ,r1
    mov     r10,r4
    jsr     @r1
    nop
    mov     r0,r8
    cmp/eq  #3,r0
    bf      .LcombinedDone
    mov.l   .LcombinedReleaseVQ,r1
    mov     r9,r4
    jsr     @r1
    nop
    bra     .LcombinedError
    nop
    .align 5
.LcombinedLinear:
    mov.l   .LcombinedAllocate,r1
    mov.l   @(20,r9),r4
    mov     r9,r5
    jsr     @r1
    nop
    mov     r0,r8
    cmp/eq  #3,r0
    bf      .Lsecond
.LcombinedError:
    mov.l   .LallocationError,r1
    mov     r8,r4
    jsr     @r1
    nop
    bra     .LcombinedDone
    nop
    .align 5
.Lsecond:
    mov.l   .LcombinedAllocate,r1
    mov.l   @(20,r10),r4
    mov     r10,r5
    jsr     @r1
    nop
    mov     r0,r8
    cmp/eq  #3,r0
    bf      .LcombinedDone
    mov.l   .LcombinedRelease,r1
    mov.l   @(28,r9),r4
    jsr     @r1
    nop
    mov.l   .LallocationError,r1
    mov     r8,r4
    jsr     @r1
    nop
.LcombinedDone:
    mov     r8,r0
.LcombinedReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
    .align 2
.LcombinedDesc:      .long KM_TEXTURE_DESC
.LcombinedVQ:        .long FUN_8c211ce0
.LcombinedReleaseVQ: .long FUN_8c211fc0
.LcombinedAllocate:  .long FUN_8c211a40
.LallocationError:   .long FUN_8c217840
.LcombinedRelease:   .long KM_TEXTURE_RELEASE
    .balign 32
    .size kmCreateCombinedTextureSurface,.-kmCreateCombinedTextureSurface

    .section .text.kmCreateContiguousTextureSurface,"ax",@progbits
    .align 5
    .global kmCreateContiguousTextureSurface
    .type kmCreateContiguousTextureSurface,@function
kmCreateContiguousTextureSurface:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r8
    mov     r5,r13
    mov     r7,r1
    mov.l   @(32,r14),r7
    mov.l   .LarrayDesc,r2
    mov     r6,r5
    mov     r1,r6
    jsr     @r2
    nop
    mov     r0,r11
    tst     r11,r11
    bf      .LarrayInvalid
    mov.l   @r8,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LarrayBegin
    mov     #4,r0
.LarrayInvalid:
    bra     .LarrayReturn
    nop
.LarrayBegin:
    mov     #1,r1
    cmp/gt  r1,r13
    bf      .LarrayAllocate
    mov     r1,r10
    cmp/ge  r13,r10
    bt      .LarrayAllocate
    mov     #40,r3
.LarrayCopy:
    mul.l   r3,r10
    sts     macl,r0
    mov.l   @r8,r1
    mov.l   r1,@(r0,r8)
    .irp off,4,8,12,16,20,24
    sts     macl,r1
    add     r8,r1
    mov.l   @(\off,r8),r2
    mov.l   r2,@(\off,r1)
    .endr
    add     #1,r10
    cmp/ge  r13,r10
    bf      .LarrayCopy

    /* Locate a contiguous span, then reserve each surface at its own offset. */
.LarrayAllocate:
    mov.l   @(20,r8),r1
    mul.l   r1,r13
    sts     macl,r4
    mov.l   .LarrayAlloc,r1
    mov     r8,r5
    jsr     @r1
    nop
    mov     r0,r11
    cmp/eq  #3,r0
    bf      .LarrayReserve
    mov.l   .LarrayError,r1
    mov     r11,r4
    jsr     @r1
    nop
    bra     .LarrayDone
    nop
    .align 5
.LarrayReserve:
    mov.l   @(28,r8),r9
    mov.l   .LarrayRelease,r1
    mov     r9,r4
    jsr     @r1
    nop
    mov     #0,r10
    cmp/ge  r13,r10
    bt      .LarrayDone
    mov     #40,r12
.Lreserve:
    mul.l   r12,r10
    sts     macl,r1
    add     r8,r1
    mov.l   r9,@(28,r1)
    sts     macl,r2
    add     r8,r2
    sts     macl,r1
    mov     r8,r5
    add     r1,r5
    mov.l   @(20,r2),r4
    mov.l   .LreserveAt,r1
    jsr     @r1
    nop
    mov     r0,r11
    mul.l   r12,r10
    sts     macl,r1
    add     r8,r1
    mov.l   @(20,r1),r1
    shlr2   r1
    shll2   r1
    add     r1,r9
    cmp/eq  #3,r0
    bf      .Lnext
    mov     #0,r9
    cmp/ge  r10,r9
    bt      .LarrayFailed
    mov     #40,r1
    mul.l   r1,r10
    sts     macl,r1
    add     r1,r8
    mov.l   .LarrayRelease,r12
.Lundo:
    mov.l   @(28,r8),r4
    jsr     @r12
    nop
    add     #1,r9
    cmp/ge  r10,r9
    bf      .Lundo
.LarrayFailed:
    mov     #3,r4
    mov.l   .LarrayError,r0
    jsr     @r0
    nop
    bra     .LarrayDone
    nop
    .align 5
.Lnext:
    add     #1,r10
    cmp/ge  r13,r10
    bf      .Lreserve
.LarrayDone:
    mov     r11,r0
.LarrayReturn:
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
    .align 2
.LarrayDesc:         .long KM_TEXTURE_DESC
.LarrayAlloc:        .long FUN_8c211a40
.LarrayError:        .long FUN_8c217840
.LarrayRelease:      .long KM_TEXTURE_RELEASE
.LreserveAt:         .long FUN_8c211b80
    .balign 32
    .size kmCreateContiguousTextureSurface,.-kmCreateContiguousTextureSurface

    .section .text.kmLoadRectangleTexturePart,"ax",@progbits
    .align 5
    .global kmLoadRectangleTexturePart
    .type kmLoadRectangleTexturePart,@function
kmLoadRectangleTexturePart:
    .irp reg,r8,r9,r10,r11,r12,r13,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    add     #-4,r15
    mov     r15,r14
    mov.l   r7,@r14
    mov.l   @(36,r14),r7
    mov.l   @(44,r14),r2
    mov.l   @(52,r14),r3
    mov.l   @(24,r4),r0
    tst     #45,r0
    bt      .Lrectangle
    mov     #4,r0
    bra     .LrectangleReturn
    nop
.Lrectangle:
    mov.l   @(12,r4),r1
    mov     r1,r13
    add     r1,r13
    mov     r6,r12
    add     r6,r12
    mov.l   @(40,r14),r1
    mul.l   r1,r13
    sts     macl,r9
    mov     r7,r1
    add     r7,r1
    add     r1,r9
    mov.l   @(28,r4),r1
    add     r1,r9
    tst     r3,r3
    bf      .LsourceOffset
    mov     r5,r8
    mov     r12,r3
    bra     .Lstride
    nop
.LsourceOffset:
    add     r3,r3
    mov.l   @(48,r14),r1
    mul.l   r1,r3
    sts     macl,r1
    add     r2,r2
    add     r2,r1
    shlr2   r1
    shll2   r1
    mov     r5,r8
    add     r1,r8
.Lstride:
    shlr2   r3
    mov     #0,r10
    mov.l   @r14,r1
    cmp/hs  r1,r10
    bt      .LrectangleDone
    mov     r3,r11
    shll2   r11
.Lrow:
    mov     r9,r4
    mov     r8,r5
    mov     r12,r6
    mov.l   .LrowCopy,r1
    jsr     @r1
    nop
    add     r13,r9
    add     r11,r8
    add     #1,r10
    mov.l   @r14,r1
    cmp/hs  r1,r10
    bf      .Lrow
.LrectangleDone:
    mov     #0,r0
.LrectangleReturn:
    add     #4,r14
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r13,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
    .align 2
.LrowCopy:           .long KM_TEXTURE_WRITE
    .balign 32
    .size kmLoadRectangleTexturePart,.-kmLoadRectangleTexturePart

    .section .text.kmLoadYUVTexture,"ax",@progbits
    .align 5
    .global kmLoadYUVTexture
    .type kmLoadYUVTexture,@function
kmLoadYUVTexture:
    .irp reg,r8,r9,r10,r11,r12,r14
    mov.l   \reg,@-r15
    .endr
    sts.l   pr,@-r15
    add     #-4,r15
    mov     r15,r14
    mov     r4,r10
    mov     r5,r12
    mov     r6,r3
    mov     #31,r1
    and     r12,r1
    tst     r1,r1
    bt      .LcheckYUV
    mov     #7,r0
    bra     .LyuvReturn
    nop
.LcheckYUV:
    mov.l   @(24,r10),r0
    tst     #45,r0
    bf      .LinvalidYUV
    mov.l   @(8,r10),r2
    mov.l   .LyuvMask,r1
    tst     r1,r2
    bt      .LinvalidYUV
    mov.l   @(32,r14),r0
    cmp/eq  #3,r0
    bt      .Lyuv422
    cmp/eq  #6,r0
    bf      .LinvalidYUV
    mov     #0,r5
    bra     .LyuvDimensions
    nop
    .align 5
.Lyuv422:
    mov     #1,r5
.LyuvDimensions:
    mov     r3,r2
    add     #-1,r2
    mov     #63,r1
    cmp/hi  r1,r2
    bt      .LinvalidYUV
    mov     r7,r2
    add     #-1,r2
    mov     #63,r1
    cmp/hi  r1,r2
    bf      .Lmacroblocks
.LinvalidYUV:
    mov     #4,r0
    bra     .LyuvReturn
    nop
.Lmacroblocks:
    mul.l   r7,r3
    sts     macl,r6
    mov     #1,r1
    cmp/gt  r1,r6
    bf      .LwholeTexture
    mov     r1,r4
    add     #-1,r3
    mov     r7,r0
    bra     .LblockHeight
    nop
.LwholeTexture:
    mov     #0,r4
    mov.l   @(12,r10),r1
    mov     r1,r3
    shlr2   r3
    shlr2   r3
    add     #-1,r3
    mov.l   @(16,r10),r1
    mov     r1,r0
    shlr2   r0
    shlr2   r0
.LblockHeight:
    add     #-1,r0
    tst     r5,r5
    bf      .Lsize422
    tst     r4,r4
    bf      .Lblocks420
    mov     r3,r9
    add     #1,r9
    mov     r0,r1
    add     #1,r1
    mov.w   .Lyuv420Size,r2
    mul.l   r2,r1
    sts     macl,r1
    bra     .LtextureBytes
    nop
.Lblocks420:
    mov.w   .Lyuv420Size,r1
    mul.l   r1,r6
    sts     macl,r9
    bra     .LyuvControl
    nop
    .align 5
.Lsize422:
    tst     r4,r4
    bf      .Lblocks422
    mov     r3,r9
    add     #1,r9
    mov     r0,r1
    add     #1,r1
    shll8   r1
    add     r1,r1
.LtextureBytes:
    mul.l   r1,r9
    sts     macl,r9
    bra     .LyuvControl
    nop
.Lblocks422:
    mov     r6,r9
    shll8   r9
    add     r9,r9
.LyuvControl:
    shll16  r5
    shll8   r5
    mov     r4,r1
    shll16  r1
    or      r1,r5
    and     #63,r0
    shll8   r0
    or      r0,r5
    mov     r3,r0
    and     #63,r0
    or      r0,r5
    mov.l   .LyuvWrite,r8
    mov.w   .LyuvControlRegister,r4
    jsr     @r8
    nop
    mov.l   @(28,r10),r2
    mov.l   .LyuvAddressMask,r1
    mov     r2,r5
    and     r1,r5
    mov.w   .LyuvAddressRegister,r4
    jsr     @r8
    nop
    mov     r14,r8
    mov.l   .LyuvDma,r11
    mov.w   .LyuvBusy,r10
.LyuvSubmit:
    add     #-4,r15
    mov.l   r8,@r15
    mov.l   .LyuvInput,r4
    mov     r12,r5
    mov     r9,r6
    mov     #24,r7
    jsr     @r11
    nop
    mov.l   @r14,r1
    mov.l   @r1,r4
    add     #4,r15
    cmp/eq  r10,r0
    bt      .LyuvSubmit
    tst     r0,r0
    bt      .LyuvWait
    mov     #8,r0
    bra     .LyuvReturn
    nop
.LyuvWait:
    mov.l   @(36,r14),r0
    cmp/eq  #1,r0
    bf      .LyuvDone
    mov.l   .LwaitDma,r1
    jsr     @r1
    nop
.LyuvDone:
    mov     #0,r0
.LyuvReturn:
    add     #4,r14
    mov     r14,r15
    lds.l   @r15+,pr
    .irp reg,r14,r12,r11,r10,r9,r8
    mov.l   @r15+,\reg
    .endr
    rts
    nop
.Lyuv420Size:         .short 384
.LyuvControlRegister: .short 0x14c
.LyuvAddressRegister: .short 0x148
.LyuvBusy:            .short 0x100
.LyuvMask:            .long 0x18000000
.LyuvWrite:           .long _kmiWriteRegister
.LyuvAddressMask:     .long 0x00fffff8
.LyuvDma:             .long KM_START_DMA
.LyuvInput:           .long 0x10800000
.LwaitDma:            .long FUN_8c215020
    .balign 32
    .size kmLoadYUVTexture,.-kmLoadYUVTexture

    .section .text.kmLoadVQCodebook,"ax",@progbits
    .align 5
    .global kmLoadVQCodebook
    .type kmLoadVQCodebook,@function
kmLoadVQCodebook:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r4,r8
    mov     r5,r9
    mov     #0,r10
    mov.l   @r8,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LfullCodebook
    mov.l   @(12,r8),r5
    mov.l   .LsizeIndex,r1
    mov     r5,r4
    jsr     @r1
    nop
    mov     r0,r2
    mov.l   @(24,r8),r0
    and     #1,r0
    tst     r0,r0
    bt      .Lplain
    mov.l   .LmipmapSizes,r1
    bra     .Llookup
    nop
.Lplain:
    mov.l   .LplainSizes,r1
.Llookup:
    mov     r2,r0
    shll2   r0
    mov.l   @(r0,r1),r6
    bra     .Lload
    nop
.LfullCodebook:
    mov.l   @(24,r8),r0
    and     #8,r0
    tst     r0,r0
    bt      .LinvalidCodebook
    mov.w   .LfullSize,r6
.Lload:
    mov.l   .LcodebookWrite,r1
    mov.l   @(28,r8),r4
    mov     r9,r5
    jsr     @r1
    nop
    bra     .LcodebookDone
    nop
    .align 5
.LinvalidCodebook:
    mov     #4,r10
.LcodebookDone:
    mov     r10,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r10
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LfullSize:          .short 2048
    .align 2
.LsizeIndex:         .long FUN_8c20fd20
.LmipmapSizes:       .long KM_CODEBOOK_SIZES+28
.LplainSizes:        .long KM_CODEBOOK_SIZES
.LcodebookWrite:     .long KM_TEXTURE_WRITE
    .balign 32
    .size kmLoadVQCodebook,.-kmLoadVQCodebook

#if defined(SHENMUE_TARGET_S2_DC_EU)
    .section .text.FUN_8c210420,"ax",@progbits
    .align 5
    .global FUN_8c210420
    .type FUN_8c210420,@function
FUN_8c210420:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r7,r8
    mov	r5,r10
    mov	r4,r12
    mov.l	.LFUN_8c210420_7c,r1
    mov	r6,r4
    mov	r6,r5
    jsr	@r1
    nop
    mov	r0,r2
    mov	r8,r0
    and	#1,r0
    tst	r0,r0
    bt	.LFUN_8c210420_3e
    mov.l	.LFUN_8c210420_80,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c210420_84,r1
    mov.l	@(r0,r1),r1
    mov	r1,r11
    add	#10,r11
    bra	.LFUN_8c210420_4a
    nop
.LFUN_8c210420_3e:
    mov.l	.LFUN_8c210420_88,r1
    mov	r2,r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.LFUN_8c210420_8c,r1
    mov.l	@(r0,r1),r11
.LFUN_8c210420_4a:
    mov.l	.LFUN_8c210420_90,r8
    mov	r12,r4
    mov	r10,r5
    mov	r9,r6
    jsr	@r8
    nop
    add	r9,r10
    mov.w	.LFUN_8c210420_7a,r1
    mov	r12,r4
    add	r1,r4
    mov	r10,r5
    mov	r11,r6
    jsr	@r8
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r12
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c210420_7a:
    .short	0x0800
.LFUN_8c210420_7c:
    .long	FUN_8c20fd20
.LFUN_8c210420_80:
    .long	_DAT_8c2395ac+112
.LFUN_8c210420_84:
    .long	_DAT_8c2396e8+44
.LFUN_8c210420_88:
    .long	_DAT_8c2395ac+84
.LFUN_8c210420_8c:
    .long	_DAT_8c2396e8
.LFUN_8c210420_90:
    .long	KM_TEXTURE_WRITE
    .balign 32
    .size FUN_8c210420,.-FUN_8c210420
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define KM_TEXTURE_READ FUN_8c217960
#define KM_TEXTURE_COLLECT FUN_8c212480
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_TEXTURE_READ FUN_8c217960
#define KM_TEXTURE_COLLECT FUN_0c208320
#elif defined(SHENMUE_TARGET_S2_DC_US)
#define KM_TEXTURE_READ FUN_8c2175e0_us
#define KM_TEXTURE_COLLECT FUN_8c212100
#else
#define KM_TEXTURE_READ FUN_8c218b60
#define KM_TEXTURE_COLLECT FUN_8c213680
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KM_READ_VQ FUN_0c206360
#define KM_READ_MIP FUN_0c206120
#define KM_RELOAD_VQ FUN_0c206800
#else
#define KM_READ_VQ FUN_8c2104c0
#define KM_READ_MIP FUN_8c210280
#if defined(SHENMUE_TARGET_S2_DC_US)
#define KM_RELOAD_VQ FUN_8c2105e0
#else
#define KM_RELOAD_VQ FUN_8c210960
#endif
#endif

    .section .text.kmReLoadMipmap,"ax",@progbits
    .align 5
    .global kmReLoadMipmap
    .type kmReLoadMipmap,@function
kmReLoadMipmap:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov.l   @(8,r4),r2
    mov.l   .Lpal4Format,r1
    cmp/eq  r1,r2
    bf      .LcheckPal8
    mov.l   @(24,r4),r0
    and     #1,r0
    tst     r0,r0
    bt      .LcheckPal8
    mov.l   .LreloadPal4,r1
    jsr     @r1
    nop
    bra     .LreloadEnd
    nop
    .balign 32
.LcheckPal8:
    mov.l   @(8,r4),r2
    mov.l   .Lpal8Format,r1
    cmp/eq  r1,r2
    bf      .LcheckVq
    mov.l   @(24,r4),r0
    and     #1,r0
    tst     r0,r0
    bt      .LcheckVq
    mov.l   .LreloadPal8,r1
    jsr     @r1
    nop
    bra     .LreloadEnd
    nop
    .balign 32
.LcheckVq:
    mov.l   @r4,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bt      .LloadVq
    mov.l   @(24,r4),r0
    and     #8,r0
    tst     r0,r0
    bt      .LreloadCheckMip
.LloadVq:
    mov.l   .LreloadVq,r1
    jsr     @r1
    nop
    bra     .LreloadEnd
    nop
    .balign 32
.LreloadCheckMip:
    mov.l   @(24,r4),r0
    and     #5,r0
    cmp/eq  #5,r0
    bf      .LreloadInvalid
    mov.l   .LreloadDirect,r1
    jsr     @r1
    nop
    bra     .LreloadEnd
    nop
    .balign 32
.LreloadInvalid:
    mov     #4,r0
.LreloadEnd:
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
.Lpal4Format:
    .long   0x28000000
.LreloadPal4:
    .long   FUN_8c2105a0
.Lpal8Format:
    .long   0x30000000
.LreloadPal8:
    .long   FUN_8c210780
.LreloadVq:
    .long   KM_RELOAD_VQ
.LreloadDirect:
    .long   FUN_8c210860
    .balign 32
    .size kmReLoadMipmap,.-kmReLoadMipmap

    .section .text.kmGetTexture,"ax",@progbits
    .align 5
    .global kmGetTexture
    .type kmGetTexture,@function
kmGetTexture:
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    mov     r15,r14
    mov     r5,r2
    mov.l   @r2,r0
    and     #3,r0
    cmp/eq  #1,r0
    bf      .LreadCheckVq
    mov.l   @(28,r2),r5
    mov.l   @(20,r2),r6
    mov.l   .LreadLinear,r1
    jsr     @r1
    nop
    bra     .LreadFinish
    nop
    .balign 32
.LreadCheckVq:
    mov.l   @r2,r1
    extu.w  r1,r0
    cmp/eq  #3,r0
    bf      .LreadCheckMip
    mov.l   @(28,r2),r5
    mov.l   @(12,r2),r6
    mov.l   @(24,r2),r7
    mov.l   .LreadVq,r1
    jsr     @r1
    nop
    bra     .LreadFinish
    nop
    .balign 32
.LreadCheckMip:
    mov.l   @(24,r2),r0
    and     #45,r0
    cmp/eq  #5,r0
    bf      .LreadNormally
    mov.l   @(28,r2),r5
    mov.l   @(12,r2),r6
    mov.l   .LreadMip,r1
    jsr     @r1
    nop
    bra     .LreadFinish
    nop
    .balign 32
.LreadNormally:
    mov.l   @(28,r2),r5
    mov.l   @(20,r2),r6
    mov.l   .LreadTexture,r1
    jsr     @r1
    nop
.LreadFinish:
    mov     #0,r0
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    rts
    nop
    .align 2
.LreadLinear:
    .long   KM_TEXTURE_READ
.LreadVq:
    .long   KM_READ_VQ
.LreadMip:
    .long   KM_READ_MIP
.LreadTexture:
    .long   FUN_8c217ac0
    .balign 32
    .size kmGetTexture,.-kmGetTexture

    .section .text.kmGarbageCollectTexture,"ax",@progbits
    .align 5
    .global kmGarbageCollectTexture
    .type kmGarbageCollectTexture,@function
kmGarbageCollectTexture:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LkmGarbageCollectTexture_1c,r1
    jsr	@r1
    nop
    mov.l	.LkmGarbageCollectTexture_20,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.LkmGarbageCollectTexture_1c:
    .long	KM_TEXTURE_COLLECT
.LkmGarbageCollectTexture_20:
    .long	FUN_8c2124e0
    .balign 32
    .size kmGarbageCollectTexture,.-kmGarbageCollectTexture

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.FUN_8c2124e0,"ax",@progbits
    .align 5
    .global FUN_8c2124e0
    .type FUN_8c2124e0,@function
FUN_8c2124e0:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c2124e0_48,r8
    mov	r8,r5
    add	#4,r5
    mov	r8,r6
    add	#-8,r6
    mov	r8,r7
    add	#-4,r7
    mov.l	.LFUN_8c2124e0_4c,r9
    mov	r8,r4
    jsr	@r9
    nop
    tst	r0,r0
    bf	.LFUN_8c2124e0_38
    mov	r8,r5
    add	#24,r5
    mov	r8,r6
    add	#12,r6
    mov	r8,r7
    add	#16,r7
    mov	r8,r4
    add	#20,r4
    jsr	@r9
    nop
.LFUN_8c2124e0_38:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c2124e0_48:
    .long	_kmiHardwareResource+0x24
.LFUN_8c2124e0_4c:
    .long	FUN_8c213980
    .balign 32
    .size FUN_8c2124e0,.-FUN_8c2124e0
#endif

#endif
