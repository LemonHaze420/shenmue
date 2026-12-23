#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

    .section .text.motion_lookup,"ax",@progbits
    .align 2

    .global _MOTN_GetFileHandleForAnimId__Q27shenmue2s2Us
    .type _MOTN_GetFileHandleForAnimId__Q27shenmue2s2Us,@function
_MOTN_GetFileHandleForAnimId__Q27shenmue2s2Us:
    mov.l .LhandleHead,r1
    extu.w r4,r4
    mov.l @r1,r1
.LcheckHandle:
    mov.w @(8,r1),r0
    extu.w r0,r2
    mov.w @(10,r1),r0
    extu.w r0,r3
    cmp/hi r2,r4
    bf .LnextHandle
    cmp/hi r4,r3
    bf .LnextHandle
    rts
    mov.l @r1,r0
    .align 2
.LhandleHead:
    .long __Q27shenmue2s2.g_motionData
.LnextHandle:
    mov.l @(16,r1),r0
    mov r0,r1
    tst r1,r1
    bf .LcheckHandle
    rts
    mov #-1,r0
    .size _MOTN_GetFileHandleForAnimId__Q27shenmue2s2Us,.-_MOTN_GetFileHandleForAnimId__Q27shenmue2s2Us

    .align 2
    .global _MOTN_FindFileForAnimId__Q27shenmue2s2Us
    .type _MOTN_FindFileForAnimId__Q27shenmue2s2Us,@function
_MOTN_FindFileForAnimId__Q27shenmue2s2Us:
    mov.l .LfileHead,r1
    extu.w r4,r4
    mov.l @r1,r1
.LcheckFile:
    mov.w @(8,r1),r0
    extu.w r0,r2
    cmp/hi r2,r4
    bf .LnextFile
    mov.w @(10,r1),r0
    extu.w r0,r2
    cmp/hi r4,r2
    bf .LnextFile
    rts
    mov r1,r0
    .align 2
.LfileHead:
    .long __Q27shenmue2s2.g_motionData
.LnextFile:
    mov.l @(16,r1),r1
    tst r1,r1
    bf .LcheckFile
    rts
    mov #0,r0
    .size _MOTN_FindFileForAnimId__Q27shenmue2s2Us,.-_MOTN_FindFileForAnimId__Q27shenmue2s2Us

    .align 2
    // Search BaseMotionFile nodes for firstAnimation < id < endAnimation.
    // On success r1 is the node and r4 is the zero-based sequence number.
    .macro find_sequence
    mov.l .Lregistry\@,r1
    extu.w r4,r4
    mov.l @r1,r1
.Lcheck\@:
    mov.w @(8,r1),r0
    extu.w r0,r2
    cmp/hi r2,r4
    bf .Lnext\@
    mov.w @(10,r1),r0
    extu.w r0,r3
    cmp/hi r4,r3
    bt .Lfound\@
.Lnext\@:
    mov.l @(16,r1),r1
    tst r1,r1
    bf .Lcheck\@
    rts
    mov #0,r0
.Lregistry\@:
    .long __Q27shenmue2s2.g_motionData
.Lfound\@:
    add #-1,r4
    sub r2,r4
    .endm

    // Each table entry holds a sequence offset and a marker offset.
    .macro sequence_entry
    find_sequence
    shll2 r4
    mov.l @(4,r1),r2
    shll r4
    mov.l @r2,r0
    add r2,r0
    .endm

    .global _MOTN_GetDataForAnimId__Q27shenmue2s2Us
    .type _MOTN_GetDataForAnimId__Q27shenmue2s2Us,@function
_MOTN_GetDataForAnimId__Q27shenmue2s2Us:
    sequence_entry
    mov.l @(r0,r4),r1
    add r2,r1
    mov.l @(8,r2),r2
    add r2,r1
    rts
    mov r1,r0
    .size _MOTN_GetDataForAnimId__Q27shenmue2s2Us,.-_MOTN_GetDataForAnimId__Q27shenmue2s2Us

    .align 2
    .global _MOTN_GetMarkerData__Q27shenmue2s2Us
    .type _MOTN_GetMarkerData__Q27shenmue2s2Us,@function
_MOTN_GetMarkerData__Q27shenmue2s2Us:
    sequence_entry
    add #4,r0
    mov.l @(r0,r4),r1
    add r2,r1
    tst r1,r1
    bt .LmissingMarker
    rts
    mov r1,r0
.LmissingMarker:
    mov.l .LemptyMarkerPtr,r0
    rts
    nop
    .align 2
.LemptyMarkerPtr:
    .long .LemptyMarker
.LemptyMarker:
    .zero 14
    .size _MOTN_GetMarkerData__Q27shenmue2s2Us,.-_MOTN_GetMarkerData__Q27shenmue2s2Us

    .align 2
    .global _MOTN_GetNameForAnimId__Q27shenmue2s2Us
    .type _MOTN_GetNameForAnimId__Q27shenmue2s2Us,@function
_MOTN_GetNameForAnimId__Q27shenmue2s2Us:
    find_sequence
    mov.l @(4,r1),r2
    shll2 r4
    mov.l @(4,r2),r0
    add r2,r0
    mov.l @(r0,r4),r1
    add r2,r1
    rts
    mov r1,r0
    .size _MOTN_GetNameForAnimId__Q27shenmue2s2Us,.-_MOTN_GetNameForAnimId__Q27shenmue2s2Us

#endif
