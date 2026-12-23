#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define VMS_VOLUME_SIZE 0x148
#define VMS_DIRECTORY_BLOCK FUN_0c1f4f60
#define VMS_CLOSE_END FUN_0c1f8720
#define VMS_PROGRESS_SIZE 80
#define VMS_DEVICE_CONFIG _DAT_0c303a84
#define VMS_MOUNT_PROGRESS _DAT_0c25a73c
#define VMS_FORMAT_PROGRESS _DAT_0c25a744
#define VMS_FORMAT_BUFFER _DAT_0c2a76c4
#define VMS_CLOSE_PROGRESS _DAT_0c25a748
#define VMS_VALIDATE_NAME FUN_0c1f87e0_gamejam
#define VMS_FIND_FILE FUN_0c1f7e80
#define VMS_PACK_TIME FUN_0c1f8940
#define VMS_RENAME_PROGRESS _DAT_0c25a758
#define VMS_ATTRIBUTE_PROGRESS _DAT_0c25a760
#define VMS_CLOSE_BEGIN FUN_0c1f86e0
#define VMS_ALLOCATE FUN_0c1f83a0
#define VMS_SET_CHAIN FUN_0c1f8560
#define VMS_GET_CHAIN FUN_0c1f85a0
#define VMS_REMAP_FAT FUN_0c1f81e0
#define VMS_WRITE_BUFFER _DAT_0c25a8d0
#define KD_WRITE_BLOCK _kdSetBlockWrite
#define VMS_CONNECT_PROGRESS _DAT_0c25a780
#define VMS_DEFAULT_WORK _DAT_0c2a7218
#define VMS_READ_BUFFER _DAT_0c2a86c4
#define VMS_RETRY_COUNT _DAT_0c303b0c
#define VMS_DRIVES _DAT_0c2308d4
#define VMS_READ_ROOT FUN_0c1f8000
#define VMS_READ_FAT FUN_0c1f8080
#define VMS_READ_DIRECTORY FUN_0c1f7960
#define VMS_READ_BLOCK FUN_0c1fdda0
#define KD_RECOGNIZE_CHANGED FUN_8c1eeb00
#define KD_SET_MEDIA_INFO _kdSetGetMediaInfo
#define KD_GET_STATUS _kdGetStatus
#define KD_IS_CHANGED _kdIsChanged
#else
#define VMS_VOLUME_SIZE 0x154
#define VMS_DIRECTORY_BLOCK FUN_8c1ff160
#define VMS_CLOSE_END FUN_8c202a00
#define VMS_PROGRESS_SIZE 96
#define VMS_READ_FAT FUN_8c202360
#define VMS_READ_DIRECTORY FUN_8c201c40
#define VMS_READ_BLOCK FUN_8c2071a0
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#define VMS_DEVICE_CONFIG _DAT_8c317da0
#define VMS_DEVICE_PORTS _DAT_8c30e3c4
#define VMS_DEVICE_TABLE _DAT_8c1f6ce0
#define VMS_DEVICE_REQUEST FUN_8c1f4ac0
#define VMS_DEVICE_DONE FUN_8c2082c0
#define VMS_MOUNT_PROGRESS _DAT_8c265948
#define VMS_FORMAT_PROGRESS _DAT_8c265950
#define VMS_FORMAT_BUFFER _DAT_8c2bea08
#define VMS_CLOSE_PROGRESS _DAT_8c265954
#define VMS_VALIDATE_NAME FUN_8c202ac0_jp
#define VMS_DEFRAG_ENTRY FUN_8c2018c0
#define VMS_FIND_FILE FUN_8c202160
#define VMS_PACK_TIME FUN_8c202c20
#define VMS_RENAME_PROGRESS _DAT_8c265964
#define VMS_ATTRIBUTE_PROGRESS _DAT_8c26596c
#define VMS_DELETE_PROGRESS _DAT_8c265960
#define VMS_DELETE_EX_PROGRESS _DAT_8c265988
#define VMS_CLOSE_BEGIN FUN_8c2029c0
#define VMS_ALLOCATE FUN_8c202680
#define VMS_SET_CHAIN FUN_8c202840
#define VMS_GET_CHAIN FUN_8c202880
#define VMS_REMAP_FAT FUN_8c2024c0
#define VMS_WRITE_BUFFER _DAT_8c265b18
#define KD_WRITE_BLOCK FUN_8c1f2aa0
#define VMS_CONNECT_PROGRESS _DAT_8c26598c
#define VMS_DEFAULT_WORK _DAT_8c2be55c
#define VMS_READ_BUFFER _DAT_8c2bfa08
#define VMS_RETRY_COUNT _DAT_8c317e28
#define VMS_DRIVES _DAT_8c23d1fc
#define VMS_READ_ROOT FUN_8c2022e0
#define KD_RECOGNIZE_CHANGED FUN_8c1f2ce0_jp
#define KD_SET_MEDIA_INFO FUN_8c1f2a00_jp
#define KD_GET_STATUS FUN_8c1f28a0_jp
#define KD_IS_CHANGED FUN_8c1f2cc0_jp
#elif defined(SHENMUE_TARGET_S2_DC_EU)
#define VMS_DEVICE_CONFIG _DAT_8c31bf90
#define VMS_DEVICE_PORTS _DAT_8c3125b4
#define VMS_DEVICE_TABLE _DAT_8c1f7ee0
#define VMS_DEVICE_REQUEST FUN_8c1f5cc0
#define VMS_DEVICE_DONE FUN_8c2094c0
#define VMS_MOUNT_PROGRESS _DAT_8c261180
#define VMS_FORMAT_PROGRESS _DAT_8c261188
#define VMS_FORMAT_BUFFER _DAT_8c2c2be8
#define VMS_CLOSE_PROGRESS _DAT_8c26118c
#define VMS_VALIDATE_NAME FUN_8c203cc0_eu
#define VMS_DEFRAG_ENTRY FUN_8c202ac0
#define VMS_FIND_FILE FUN_8c202160
#define VMS_PACK_TIME FUN_8c203e20
#define VMS_RENAME_PROGRESS _DAT_8c26119c
#define VMS_ATTRIBUTE_PROGRESS _DAT_8c2611a4
#define VMS_DELETE_PROGRESS _DAT_8c261198
#define VMS_DELETE_EX_PROGRESS _DAT_8c2611c0
#define VMS_CLOSE_BEGIN FUN_8c203bc0
#define VMS_ALLOCATE FUN_8c203880
#define VMS_SET_CHAIN FUN_8c203a40
#define VMS_GET_CHAIN FUN_8c203a80
#define VMS_REMAP_FAT FUN_8c2036c0
#define VMS_WRITE_BUFFER _DAT_8c261350
#define KD_WRITE_BLOCK FUN_8c1f2aa0
#define VMS_CONNECT_PROGRESS _DAT_8c2611c4
#define VMS_DEFAULT_WORK _DAT_8c2c273c
#define VMS_READ_BUFFER _DAT_8c2c3be8
#define VMS_RETRY_COUNT _DAT_8c31c018
#define VMS_DRIVES _DAT_8c2394fc
#define VMS_READ_ROOT FUN_8c2034e0
#define KD_RECOGNIZE_CHANGED FUN_8c1f3ee0_eu
#define KD_SET_MEDIA_INFO FUN_8c1f3c00_eu
#define KD_GET_STATUS FUN_8c1f3aa0_eu
#define KD_IS_CHANGED FUN_8c1f3ec0_eu
#else
#define VMS_DEVICE_CONFIG _DAT_8c316960
#define VMS_DEVICE_PORTS _DAT_8c30cf84
#define VMS_DEVICE_TABLE _DAT_8c1f6960
#define VMS_DEVICE_REQUEST FUN_8c1f4740
#define VMS_DEVICE_DONE FUN_8c207f40
#define VMS_MOUNT_PROGRESS _DAT_8c2645a0
#define VMS_FORMAT_PROGRESS _DAT_8c2645a8
#define VMS_FORMAT_BUFFER _DAT_8c2bd5c8
#define VMS_CLOSE_PROGRESS _DAT_8c2645ac
#define VMS_VALIDATE_NAME FUN_8c202740_us
#define VMS_DEFRAG_ENTRY FUN_8c201540
#define VMS_FIND_FILE FUN_8c202160
#define VMS_PACK_TIME FUN_8c2028a0
#define VMS_RENAME_PROGRESS _DAT_8c2645bc
#define VMS_ATTRIBUTE_PROGRESS _DAT_8c2645c4
#define VMS_DELETE_PROGRESS _DAT_8c2645b8
#define VMS_DELETE_EX_PROGRESS _DAT_8c2645e0
#define VMS_CLOSE_BEGIN FUN_8c202640
#define VMS_ALLOCATE FUN_8c202300
#define VMS_SET_CHAIN FUN_8c2024c0
#define VMS_GET_CHAIN FUN_8c202500
#define VMS_REMAP_FAT FUN_8c202140
#define VMS_WRITE_BUFFER _DAT_8c264770
#define KD_WRITE_BLOCK FUN_8c1f2aa0
#define VMS_CONNECT_PROGRESS _DAT_8c2645e4
#define VMS_DEFAULT_WORK _DAT_8c2bd11c
#define VMS_READ_BUFFER _DAT_8c2be5c8
#define VMS_RETRY_COUNT _DAT_8c3169e8
#define VMS_DRIVES _DAT_8c23be3c
#define VMS_READ_ROOT FUN_8c201f60
#define KD_RECOGNIZE_CHANGED FUN_8c1f2960_us
#define KD_SET_MEDIA_INFO FUN_8c1f2680_us
#define KD_GET_STATUS FUN_8c1f2520_us
#define KD_IS_CHANGED FUN_8c1f2940_us
#endif
#endif

    .section .text._vmsfs_mount,"ax",@progbits
    .align 5
    .global _vmsfs_mount
    .type _vmsfs_mount,@function
_vmsfs_mount:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.w	.L_vmsfs_mount_110,r1
    mul.l	r1,r9
    sts	macl,r2
    mov.l	.L_vmsfs_mount_118,r1
    mov	r2,r8
    add	r1,r8
    mov.l	.L_vmsfs_mount_11c,r1
    mov.l	@r1,r1
    mov.l	@(8,r1),r0
    cmp/eq	#1,r0
    bf	.L_vmsfs_mount_40
    mov.l	.L_vmsfs_mount_120,r1
    jsr	@r1
    nop
    bra	.L_vmsfs_mount_102
    nop
    .balign 32
.L_vmsfs_mount_40:
    mov.w	.L_vmsfs_mount_110,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.L_vmsfs_mount_124,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bf	.L_vmsfs_mount_54
    mov.w	.L_vmsfs_mount_112,r0
    bra	.L_vmsfs_mount_102
    nop
.L_vmsfs_mount_54:
    mov.w	.L_vmsfs_mount_110,r6
    mul.l	r6,r9
    sts	macl,r2
    mov.l	.L_vmsfs_mount_118,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_mount_128,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r9
    sts	macl,r3
    add	r7,r3
    mov.w	.L_vmsfs_mount_114,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.L_vmsfs_mount_12c,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.L_vmsfs_mount_130,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov.l	@(28,r8),r5
    mov.l	.L_vmsfs_mount_134,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_mount_b4
    mov	r8,r1
    add	#9,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov.w	.L_vmsfs_mount_112,r0
    bra	.L_vmsfs_mount_102
    nop
.L_vmsfs_mount_b4:
    mov.l	.L_vmsfs_mount_138,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_mount_100
    mov.l	@(28,r8),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(48,r2)
    mov	r8,r1
    add	#9,r1
    mov	#1,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov	#0,r0
    add	#2,r1
    mov.b	r0,@r1
    add	#1,r1
    mov.b	r0,@r1
    add	#1,r1
    mov.b	r0,@r1
    mov.l	.L_vmsfs_mount_13c,r1
    mov	r9,r4
    jsr	@r1
    nop
    bra	.L_vmsfs_mount_102
    nop
    .balign 32
.L_vmsfs_mount_100:
    mov	#-125,r0
.L_vmsfs_mount_102:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_mount_110:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_mount_112:
    .short	0xff01
.L_vmsfs_mount_114:
    .short	0x0080
    nop
.L_vmsfs_mount_118:
    .long	_vmsfsVolumes
.L_vmsfs_mount_11c:
    .long	VMS_DEVICE_CONFIG
.L_vmsfs_mount_120:
    .long	_vmsfs_mount2
.L_vmsfs_mount_124:
    .long	_vmsfsVolumes+2
.L_vmsfs_mount_128:
    .long	VMS_MOUNT_PROGRESS
.L_vmsfs_mount_12c:
    .long	_buVmsCmd
.L_vmsfs_mount_130:
    .long	_vmsfs_c_progress
.L_vmsfs_mount_134:
    .long	_vmsfs_mediainfo_retry
.L_vmsfs_mount_138:
    .long	FUN_8c202dc0
.L_vmsfs_mount_13c:
    .long	_vmsfs_mount_filesystem
    .size _vmsfs_mount,.-_vmsfs_mount

    .section .text._vmsfs_connect,"ax",@progbits
    .align 5
    .global _vmsfs_connect
    .type _vmsfs_connect,@function
_vmsfs_connect:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov.w	.L_vmsfs_connect_150,r6
    mul.l	r6,r9
    sts	macl,r1
    mov.l	.L_vmsfs_connect_158,r7
    mov	r1,r8
    add	r7,r8
    mov	#76,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.L_vmsfs_connect_15c,r2
    add	r2,r1
    mov.l	r1,@(28,r8)
    mul.l	r6,r9
    sts	macl,r2
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_connect_160,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r9
    sts	macl,r3
    add	r7,r3
    mov.w	.L_vmsfs_connect_152,r1
    mul.l	r1,r9
    sts	macl,r1
    mov.l	.L_vmsfs_connect_164,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.L_vmsfs_connect_168,r1
    jsr	@r1
    nop
    mov.l	@(28,r8),r5
    mov.l	.L_vmsfs_connect_16c,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_connect_7e
    mov	r8,r1
    add	#9,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#-1,r1
    mov.b	r2,@r1
    mov.w	.L_vmsfs_connect_154,r0
    bra	.L_vmsfs_connect_142
    nop
.L_vmsfs_connect_7e:
    mov.l	.L_vmsfs_connect_170,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_connect_140
    mov.l	@(28,r8),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(48,r2)
    mov.l	.L_vmsfs_connect_174,r6
    mov.l	.L_vmsfs_connect_178,r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_connect_a6
    mov.w	.L_vmsfs_connect_154,r0
    bra	.L_vmsfs_connect_142
    nop
.L_vmsfs_connect_a6:
    mov	r8,r2
    add	#9,r2
    mov	#1,r1
    mov.b	r1,@r2
    mov	r8,r1
    add	#10,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    mov.l	@(4,r8),r2
    mov	#3,r1
    cmp/hi	r1,r2
    bt	.L_vmsfs_connect_140
    mova	.L_vmsfs_connect_d0,r0
    mov.b	@(r0,r2),r1
.LconnectDispatch:
    braf	r1
    nop
    nop
.L_vmsfs_connect_d0:
    .byte	.Lconnect0-(.LconnectDispatch+4)
    .byte	.Lconnect1-(.LconnectDispatch+4)
    .byte	.Lconnect2-(.LconnectDispatch+4)
    .byte	.Lconnect3-(.LconnectDispatch+4)
.Lconnect0:
    mov	#15,r0
    bra	.L_vmsfs_connect_142
    nop
    .balign 32
.Lconnect1:
    mov	#33,r0
    bra	.L_vmsfs_connect_142
    nop
    .balign 32
.Lconnect2:
    mov	#65,r0
    bra	.L_vmsfs_connect_142
    nop
    .balign 32
.Lconnect3:
    mov	#122,r0
    bra	.L_vmsfs_connect_142
    nop
    .balign 32
.L_vmsfs_connect_140:
    mov	#-125,r0
.L_vmsfs_connect_142:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_connect_150:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_connect_152:
    .short	0x0080
.L_vmsfs_connect_154:
    .short	0xff01
    nop
.L_vmsfs_connect_158:
    .long	_vmsfsVolumes
.L_vmsfs_connect_15c:
    .long	VMS_DEFAULT_WORK
.L_vmsfs_connect_160:
    .long	VMS_CONNECT_PROGRESS
.L_vmsfs_connect_164:
    .long	_buVmsCmd
.L_vmsfs_connect_168:
    .long	_vmsfs_c_progress
.L_vmsfs_connect_16c:
    .long	_vmsfs_mediainfo_retry
.L_vmsfs_connect_170:
    .long	FUN_8c202dc0
.L_vmsfs_connect_174:
    .long	VMS_READ_BUFFER
.L_vmsfs_connect_178:
    .long	VMS_READ_BLOCK
    .balign 32
    .size _vmsfs_connect,.-_vmsfs_connect

    .section .text._vmsfs_mount2,"ax",@progbits
    .align 5
    .global _vmsfs_mount2
    .type _vmsfs_mount2,@function
_vmsfs_mount2:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.w	.L_vmsfs_mount2_6e,r7
    mov.l	.L_vmsfs_mount2_74,r6
    mul.l	r7,r8
    sts	macl,r1
    add	r6,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_mount2_60
    sts	macl,r2
    add	r6,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_mount2_78,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r7,r8
    sts	macl,r3
    add	r6,r3
    mov.w	.L_vmsfs_mount2_70,r1
    mul.l	r1,r8
    sts	macl,r1
    mov.l	.L_vmsfs_mount2_7c,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.L_vmsfs_mount2_80,r1
    jsr	@r1
    nop
    mov.l	.L_vmsfs_mount2_84,r1
    mov	r8,r4
    jsr	@r1
    nop
    bra	.L_vmsfs_mount2_62
    nop
.L_vmsfs_mount2_60:
    mov.w	.L_vmsfs_mount2_72,r0
.L_vmsfs_mount2_62:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_mount2_6e:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_mount2_70:
    .short	0x0080
.L_vmsfs_mount2_72:
    .short	0xff01
.L_vmsfs_mount2_74:
    .long	_vmsfsVolumes
.L_vmsfs_mount2_78:
    .long	VMS_MOUNT_PROGRESS
.L_vmsfs_mount2_7c:
    .long	_buVmsCmd
.L_vmsfs_mount2_80:
    .long	_vmsfs_c_progress
.L_vmsfs_mount2_84:
    .long	_vmsfs_mount_filesystem
    .balign 32
    .size _vmsfs_mount2,.-_vmsfs_mount2

    .section .text._vmsfs_format,"ax",@progbits
    .align 5
    .global _vmsfs_format
    .type _vmsfs_format,@function
_vmsfs_format:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    add	#-12,r15
    mov	r15,r14
    mov	r4,r12
    mov	r5,r9
    mov.l	r6,@(8,r14)
#else
    add     #-16,r15
    mov     r15,r14
    mov     r4,r12
    mov     r5,r9
    mov     r6,r13
#endif
    mov	r7,r10
    mov.w	.L_vmsfs_format_104,r3
    mul.l	r3,r12
    sts	macl,r1
    mov.l	.L_vmsfs_format_10c,r2
    mov	r1,r11
    add	r2,r11
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_format_ee
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l	@(44,r14),r0
#else
    mov.l   @(48,r14),r0
#endif
    tst	r0,r0
    bt	.L_vmsfs_format_58
    mov.w	.L_vmsfs_format_104,r1
    mul.l	r1,r12
    sts	macl,r2
    mov.l	.L_vmsfs_format_10c,r1
    add	r1,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_format_110,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    bra	.L_vmsfs_format_7e
    nop
.L_vmsfs_format_58:
    mov.w	.L_vmsfs_format_104,r1
    mul.l	r1,r12
    sts	macl,r3
    mov.l	.L_vmsfs_format_10c,r1
    add	r1,r3
    mov	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(4,r3),r2
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r2
    sts	macl,r0
    mov.l	.L_vmsfs_format_110,r1
    mov.l	@(r0,r1),r4
    mov	#10,r5
    mov.l	.L_vmsfs_format_114,r1
    jsr	@r1
    nop
    sts	fpul,r1
    mov.l	r1,@(52,r3)
.L_vmsfs_format_7e:
    mov.l	.L_vmsfs_format_118,r1
    mov	r12,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_format_ee
    mov.w	.L_vmsfs_format_104,r1
    mul.l	r1,r12
    sts	macl,r0
    mov.l	.L_vmsfs_format_11c,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_format_ee
    mov	r12,r2
    shll8	r2
    add	r2,r2
    mov.l	.L_vmsfs_format_120,r1
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov	r2,r13
    add	r1,r13
#else
    add     r1,r2
    mov.l   r2,@(12,r14)
    mov     r14,r6
    add     #8,r6
    mov.l   .LfmtReadMode,r1
    mov     r12,r4
    mov     #0,r5
    mov     #0,r7
    jsr     @r1
    nop
    mov.l   .LfmtSetMode,r8
    mov     r12,r4
    mov     #1,r5
    jsr     @r8
    nop
#endif
    mov.w	.L_vmsfs_format_106,r6
    mov.l	.L_vmsfs_format_124,r1
    mov.l	@(32,r11),r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	@(28,r11),r1
    mov.l	@(8,r1),r5
    mov.l	@(32,r11),r6
    mov.l	.L_vmsfs_format_128,r1
    mov	r12,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_format_e0
    mov.w	.L_vmsfs_format_108,r1
    cmp/eq	r1,r0
    bf      .LfmtRestoreMediaError
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l   @(8,r14),r5
    mov     r12,r4
    jsr     @r8
    nop
#endif
    mov	#-127,r0
    bra	.L_vmsfs_format_414
    nop
    .balign 32
.L_vmsfs_format_e0:
    mov.l	@(28,r11),r5
    mov.l	.L_vmsfs_format_12c,r1
    mov	r12,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_format_f2
.LfmtRestoreMediaError:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l   @(8,r14),r5
    mov.l   .LfmtSetMode,r1
    mov     r12,r4
    jsr     @r1
    nop
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.L_vmsfs_format_ee:
    bra	.L_vmsfs_format_2e0
    nop
#else
.L_vmsfs_format_ee:
    mov.w   .LfmtMediaError,r0
    bra     .L_vmsfs_format_414
    nop
    .balign 32
#endif
.L_vmsfs_format_f2:
    mov.l	.L_vmsfs_format_130,r1
    mov	r11,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_format_140
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l   @(8,r14),r5
    mov.l   .LfmtSetMode,r1
    mov     r12,r4
    jsr     @r1
    nop
#endif
    mov	#-125,r0
    bra	.L_vmsfs_format_414
    nop
.L_vmsfs_format_104:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_format_106:
    .short	0x0200
.L_vmsfs_format_108:
    .short	0xff40
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    nop
#else
.LfmtMediaError:
    .short  0xff01
#endif
.L_vmsfs_format_10c:
    .long	_vmsfsVolumes
.L_vmsfs_format_110:
    .long	VMS_FORMAT_PROGRESS
.L_vmsfs_format_114:
    .long	___sdivsi3_i4
.L_vmsfs_format_118:
    .long	_vmsfs_checkmedia
.L_vmsfs_format_11c:
    .long	_vmsfsVolumes+8
.L_vmsfs_format_120:
    .long	VMS_FORMAT_BUFFER
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.LfmtReadMode:
    .long   _vmsfs_command23
.LfmtSetMode:
    .long   _vmsfs_command22
#endif
.L_vmsfs_format_124:
    .long	_memset
.L_vmsfs_format_128:
    .long	_vmsfs_write_retry
.L_vmsfs_format_12c:
    .long	_vmsfs_mediainfo_retry
.L_vmsfs_format_130:
    .long	FUN_8c202dc0
    .balign 32
.L_vmsfs_format_140:
    mov.l	@(28,r11),r2
    mov.l	@(28,r2),r1
    mov.l	r1,@(48,r2)
    mov.w	.L_vmsfs_format_30e,r6
    mov.l	.L_vmsfs_format_314,r8
    mov.l	@(32,r11),r4
    mov	#0,r5
    jsr	@r8
    nop
    mov.l	@(32,r11),r4
    add	#16,r4
    mov	#32,r5
    mov	#32,r6
    jsr	@r8
    nop
    mov	r9,r5
    mov	#0,r8
    mov	#31,r3
.L_vmsfs_format_164:
    mov.l	@(32,r11),r1
    add	r8,r1
    add	#16,r1
    mov.b	@r5+,r2
    mov.b	r2,@r1
    add	#1,r8
    cmp/gt	r3,r8
    bf	.L_vmsfs_format_164
    mov.l   .L_vmsfs_format_318,r1
    mov	r14,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov	#0,r8
    mov	#7,r3
.L_vmsfs_format_182:
    mov.l	@(32,r11),r1
    add	r8,r1
    add	#48,r1
    mov	r14,r0
    mov.b	@(r0,r8),r2
    mov.b	r2,@r1
    add	#1,r8
    cmp/gt	r3,r8
    bf	.L_vmsfs_format_182
    mov.l	@(28,r11),r1
    mov.l	@(12,r1),r10
    mov.l	@(20,r1),r9
    mov.l	.L_vmsfs_format_31c,r8
    mov.l	@r8,r2
    add	#4,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#66,r5
    jsr	@r1
    nop
    mov.l	@(32,r11),r1
    add	#78,r1
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov	#8,r0
    mov.b	@(r0,r14),r2
    mov.b	r2,@r1
#else
    mov.b   r13,@r1
#endif
    mov.l	@(32,r11),r1
    add	#79,r1
    mov	#0,r2
    mov.b	r2,@r1
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#64,r5
    jsr	@r1
    nop
    mov.l	@r8,r1
    extu.w	r9,r9
    mov.l	@(16,r1),r1
    mov.l	@(32,r11),r4
    mov	#74,r5
    mov	r9,r6
    jsr	@r1
    nop
    mov.l	@r8,r1
    extu.w	r10,r10
    mov.l	@(16,r1),r1
    mov.l	@(32,r11),r4
    mov	#70,r5
    mov	r10,r6
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#24,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#76,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#16,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#72,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#28,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#80,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#32,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#82,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#52,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#84,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    add	#56,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#86,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov.l	@(28,r11),r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov.l	@(32,r11),r4
    mov	#68,r5
    jsr	@r1
    nop
    mov.w	.L_vmsfs_format_30e,r6
    mov.l	.L_vmsfs_format_314,r1
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov	r13,r4
#else
    mov.l   @(12,r14),r4
#endif
    mov	#0,r5
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    cmp/ge	r1,r8
    bt	.L_vmsfs_format_354
    mov.l	.L_vmsfs_format_320,r10
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l   .LfmtSetModeLoop,r13
#endif
    mov.l	.L_vmsfs_format_324,r9
.L_vmsfs_format_296:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l	@(44,r14),r3
    tst	r3,r3
#else
    mov.l   @(48,r14),r1
    tst     r1,r1
#endif
    bt	.L_vmsfs_format_2c0
    mov	r12,r4
    mov	r8,r5
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov	r13,r6
#else
    mov.l   @(12,r14),r6
#endif
    jsr	@r10
    nop
    bra	.L_vmsfs_format_2c2
    nop
    .balign 32
.L_vmsfs_format_2c0:
    mov	#0,r0
.L_vmsfs_format_2c2:
    mov.w	.L_vmsfs_format_310,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_format_2e0
    add	#63,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_format_300
    bra	.L_vmsfs_format_340
    nop
    .balign 32
.L_vmsfs_format_2e0:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.w	.L_vmsfs_format_310,r0
    bra	.L_vmsfs_format_414
    nop
#else
    mov.l   @(8,r14),r5
    mov     r12,r4
    jsr     @r13
    nop
    bra     .L_vmsfs_format_ee
    nop
#endif
    .balign 32
.L_vmsfs_format_300:
    mov	r12,r4
    mov	r8,r5
    mov.l	.L_vmsfs_format_328,r6
    jsr	@r9
    nop
    bra	.L_vmsfs_format_34a
    nop
.L_vmsfs_format_30e:
    .short	0x0200
.L_vmsfs_format_310:
    .short	0xff01
    nop
.L_vmsfs_format_314:
    .long	_memset
.L_vmsfs_format_318:
    .long	VMS_PACK_TIME
.L_vmsfs_format_31c:
    .long	VMS_DEVICE_CONFIG
.L_vmsfs_format_320:
    .long	_vmsfs_write_retry
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.LfmtSetModeLoop:
    .long   _vmsfs_command22
#endif
.L_vmsfs_format_324:
    .long	VMS_SET_CHAIN
.L_vmsfs_format_328:
    .long	0x0000ffff
    .balign 32
.L_vmsfs_format_340:
    mov	r12,r4
    mov	r8,r5
    mov.l	.L_vmsfs_format_42c,r6
    jsr	@r9
    nop
.L_vmsfs_format_34a:
    add	#1,r8
    mov.l	@(28,r11),r1
    mov.l	@r1,r1
    cmp/ge	r1,r8
    bf	.L_vmsfs_format_296
.L_vmsfs_format_354:
    mov.l	@(28,r11),r1
    mov.l	@(24,r1),r6
    shll8	r6
    add	r6,r6
    mov.l	.L_vmsfs_format_430,r1
    mov.l	@(40,r11),r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	.L_vmsfs_format_434,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov.l	@(28,r11),r1
    mov.l	@(8,r1),r5
    mov.l	.L_vmsfs_format_438,r6
    mov.l	.L_vmsfs_format_43c,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov	r1,r2
    mov.l	@(16,r1),r1
    cmp/ge	r1,r8
    bt	.L_vmsfs_format_3a2
    mov.l	.L_vmsfs_format_43c,r9
.L_vmsfs_format_38a:
    mov.l	@(12,r2),r1
    mov	r8,r5
    add	r1,r5
    mov	r12,r4
    mov.l	.L_vmsfs_format_438,r6
    jsr	@r9
    nop
    add	#1,r8
    mov.l	@(28,r11),r2
.L_vmsfs_format_39c:
    mov.l	@(16,r2),r1
    cmp/ge	r1,r8
    bf	.L_vmsfs_format_38a
.L_vmsfs_format_3a2:
    mov.l	@(28,r11),r1
    mov.l	@(8,r1),r5
    mov.l	.L_vmsfs_format_438,r6
    mov.l	.L_vmsfs_format_43c,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r11),r1
    mov	r1,r2
    mov.l	@(16,r1),r1
    cmp/ge	r1,r8
    bt	.L_vmsfs_format_3d6
    mov.l	.L_vmsfs_format_43c,r9
.L_vmsfs_format_3be:
    mov.l	@(12,r2),r1
    mov	r8,r5
    add	r1,r5
    mov	r12,r4
    mov.l	.L_vmsfs_format_438,r6
    jsr	@r9
    nop
    add	#1,r8
    mov.l	@(28,r11),r2
    mov.l	@(16,r2),r1
    cmp/ge	r1,r8
    bf	.L_vmsfs_format_3be
.L_vmsfs_format_3d6:
    mov.l	.L_vmsfs_format_440,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov.l	.L_vmsfs_format_430,r8
    mov.l	@(32,r11),r4
    mov	#85,r5
    mov	#16,r6
    jsr	@r8
    nop
    mov.l	.L_vmsfs_format_444,r1
    mov	r12,r4
    jsr	@r1
    nop
    mov	#16,r6
    mov.l	@(32,r11),r4
    mov	#0,r5
    jsr	@r8
    nop
    mov	r11,r1
    add	#11,r1
    mov	#0,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#-2,r1
    mov.b	r2,@r1
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l   @(8,r14),r5
    mov.l   .LfmtSetModeFinish,r1
    mov     r12,r4
    jsr     @r1
    nop
#endif
    mov.l	.L_vmsfs_format_448,r1
    mov	r12,r4
    jsr	@r1
    nop
.L_vmsfs_format_414:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    add	#12,r14
#else
    add     #16,r14
#endif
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
    .balign 4
.L_vmsfs_format_42c:
    .long	0x0000fffc
.L_vmsfs_format_430:
    .long	_memset
.L_vmsfs_format_434:
    .long	_vmsfs_write_directory_entry
.L_vmsfs_format_438:
    .long	0x0000fffa
.L_vmsfs_format_43c:
    .long	VMS_SET_CHAIN
.L_vmsfs_format_440:
    .long	_vmsfs_flush_fat
.L_vmsfs_format_444:
    .long	_vmsfs_write_root
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.LfmtSetModeFinish:
    .long   _vmsfs_command22
#endif
.L_vmsfs_format_448:
    .long	_vmsfs_mount_filesystem
    .balign 32
    .size _vmsfs_format,.-_vmsfs_format

    .section .text._vmsfs_fclose,"ax",@progbits
    .align 5
    .global _vmsfs_fclose
    .type _vmsfs_fclose,@function
_vmsfs_fclose:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r10
    mov	r5,r12
    tst	r10,r10
    bf	.L_vmsfs_fclose_1e
    mov.w	.L_vmsfs_fclose_186,r0
    bra	.L_vmsfs_fclose_172
    nop
.L_vmsfs_fclose_1e:
    mov	#0,r8
    mov.l	.L_vmsfs_fclose_18c,r11
    mov.l	@(40,r10),r4
    mov.w	.L_vmsfs_fclose_188,r9
    mul.l	r9,r4
    sts	macl,r1
    add	r11,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_fclose_60
    mov.l	.L_vmsfs_fclose_190,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_fclose_60
    mov.l	@(40,r10),r4
    mul.l	r9,r4
    sts	macl,r1
    add	r11,r1
    add	#8,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_fclose_60
    mov.l	.L_vmsfs_fclose_194,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_fclose_80
    mov.l	.L_vmsfs_fclose_198,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
.L_vmsfs_fclose_60:
    bra	.L_vmsfs_fclose_168
    nop
    .balign 32
.L_vmsfs_fclose_80:
    mov.l	.L_vmsfs_fclose_19c,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_fclose_168
    mov.l	@(40,r10),r11
    mov.l	@(4,r10),r1
    tst	r1,r1
    bt	.L_vmsfs_fclose_166
    tst	r12,r12
    bt	.L_vmsfs_fclose_b4
    mov.w	.L_vmsfs_fclose_188,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.L_vmsfs_fclose_18c,r1
    add	r1,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_fclose_1a0,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
.L_vmsfs_fclose_b4:
    mov.l	@(44,r10),r5
    mov.l	.L_vmsfs_fclose_1a4,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r9
    mov.l	@(8,r10),r0
    cmp/eq	#1,r0
    mov	#51,r1
    bf	.L_vmsfs_fclose_ca
    mov.w	.L_vmsfs_fclose_18a,r1
.L_vmsfs_fclose_ca:
    mov.b	r1,@r9
    mov	r9,r2
    add	#1,r2
    mov	r10,r1
    add	#1,r1
    mov.b	@r1,r1
    mov.b	r1,@r2
    mov.l	.L_vmsfs_fclose_1a8,r8
    mov.l	@r8,r2
    mov	r10,r1
    add	#56,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov	r9,r4
    mov	#2,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	r10,r1
    add	#48,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov	r9,r4
    mov	#24,r5
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	r10,r1
    add	#2,r1
    mov.w	@r1,r6
    extu.w	r6,r6
    mov.l	@(16,r2),r1
    mov	r9,r4
    mov	#26,r5
    jsr	@r1
    nop
    mov	#0,r0
    mov	#11,r7
    mov	r10,r3
    add	#16,r3
.L_vmsfs_fclose_11e:
    mov	r0,r1
    add	r9,r1
    add	#4,r1
    mov.b	@(r0,r3),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r7,r0
    bf	.L_vmsfs_fclose_11e
    mov	#0,r0
    mov	#7,r7
    mov	r10,r3
    add	#32,r3
.L_vmsfs_fclose_136:
    mov	r0,r1
    add	r9,r1
    add	#16,r1
    mov.b	@(r0,r3),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r7,r0
    bf	.L_vmsfs_fclose_136
    mov.l	@(44,r10),r5
    mov.l	.L_vmsfs_fclose_1ac,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.l	.L_vmsfs_fclose_1b0,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.L_vmsfs_fclose_168
    mov.l	.L_vmsfs_fclose_1b4,r1
    mov	r11,r4
    jsr	@r1
    nop
.L_vmsfs_fclose_166:
    mov	#0,r8
.L_vmsfs_fclose_168:
    mov.l	.L_vmsfs_fclose_1b8,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	r8,r0
.L_vmsfs_fclose_172:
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
.L_vmsfs_fclose_186:
    .short	0xff00
.L_vmsfs_fclose_188:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_fclose_18a:
    .short	0x00cc
.L_vmsfs_fclose_18c:
    .long	_vmsfsVolumes
.L_vmsfs_fclose_190:
    .long	_vmsfs_checkmedia
.L_vmsfs_fclose_194:
    .long	FUN_8c2076c0
.L_vmsfs_fclose_198:
    .long	_vmsfs_unmount
.L_vmsfs_fclose_19c:
    .long	_buIsFormat
.L_vmsfs_fclose_1a0:
    .long	VMS_CLOSE_PROGRESS
.L_vmsfs_fclose_1a4:
    .long	VMS_CLOSE_BEGIN
.L_vmsfs_fclose_1a8:
    .long	VMS_DEVICE_CONFIG
.L_vmsfs_fclose_1ac:
    .long	VMS_CLOSE_END
.L_vmsfs_fclose_1b0:
    .long	_vmsfs_write_directory
.L_vmsfs_fclose_1b4:
    .long	_vmsfs_flush_fat
.L_vmsfs_fclose_1b8:
    .long	FUN_8c202aa0
    .balign 32
    .size _vmsfs_fclose,.-_vmsfs_fclose

    .section .text._vmsfs_fwrite,"ax",@progbits
    .align 5
    .global _vmsfs_fwrite
    .type _vmsfs_fwrite,@function
_vmsfs_fwrite:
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
    mov	r6,r11
    tst	r10,r10
    bf	.L_vmsfs_fwrite_20
    mov.w	.L_vmsfs_fwrite_ee,r0
    bra	.L_vmsfs_fwrite_d8
    nop
.L_vmsfs_fwrite_20:
    mov.l	@(40,r10),r1
    mov.w	.L_vmsfs_fwrite_f0,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.L_vmsfs_fwrite_f8,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bf	.L_vmsfs_fwrite_36
    mov.w	.L_vmsfs_fwrite_f2,r0
    bra	.L_vmsfs_fwrite_d8
    nop
.L_vmsfs_fwrite_36:
    mov.l	@(4,r10),r0
    cmp/eq	#1,r0
    bt	.L_vmsfs_fwrite_60
    cmp/eq	#2,r0
    bt	.L_vmsfs_fwrite_80
    bra	.L_vmsfs_fwrite_a0
    nop
    .balign 32
.L_vmsfs_fwrite_60:
    mov.l	.L_vmsfs_fwrite_fc,r12
    bra	.L_vmsfs_fwrite_a6
    nop
    .balign 32
.L_vmsfs_fwrite_80:
    mov.l	.L_vmsfs_fwrite_100,r12
    bra	.L_vmsfs_fwrite_a6
    nop
    .balign 32
.L_vmsfs_fwrite_a0:
    mov.w	.L_vmsfs_fwrite_f4,r0
    bra	.L_vmsfs_fwrite_d8
    nop
.L_vmsfs_fwrite_a6:
    mov	r5,r9
    mov.l	@(40,r10),r2
    mov.w	.L_vmsfs_fwrite_f0,r1
    mul.l	r1,r2
    sts	macl,r1
    mov.l	.L_vmsfs_fwrite_104,r2
    add	r2,r1
    mov	#1,r2
    mov.l	r2,@(48,r1)
    mov.l	r11,@(52,r1)
    mov	#0,r8
    cmp/ge	r11,r8
    bt	.L_vmsfs_fwrite_d6
    mov.w	.L_vmsfs_fwrite_f6,r13
.L_vmsfs_fwrite_c2:
    mov	r10,r4
    mov	r9,r5
    jsr	@r12
    nop
    cmp/pz	r0
    bf	.L_vmsfs_fwrite_d8
    add	r13,r9
    add	#1,r8
    cmp/ge	r11,r8
    bf	.L_vmsfs_fwrite_c2
.L_vmsfs_fwrite_d6:
    mov	#0,r0
.L_vmsfs_fwrite_d8:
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
.L_vmsfs_fwrite_ee:
    .short	0xff00
.L_vmsfs_fwrite_f0:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_fwrite_f2:
    .short	0xff01
.L_vmsfs_fwrite_f4:
    .short	0xff0b
.L_vmsfs_fwrite_f6:
    .short	0x0200
.L_vmsfs_fwrite_f8:
    .long	_vmsfsVolumes+2
.L_vmsfs_fwrite_fc:
    .long	_vmsfs_fwrite1
.L_vmsfs_fwrite_100:
    .long	_vmsfs_xwrite1
.L_vmsfs_fwrite_104:
    .long	_vmsfsVolumes
    .balign 32
    .size _vmsfs_fwrite,.-_vmsfs_fwrite

    .section .text._vmsfs_fwrite1,"ax",@progbits
    .align 5
    .global _vmsfs_fwrite1
    .type _vmsfs_fwrite1,@function
_vmsfs_fwrite1:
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
    mov	r5,r11
    mov.l	.L_vmsfs_fwrite1_118,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_fwrite1_40
    mov.l	.L_vmsfs_fwrite1_11c,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
.L_vmsfs_fwrite1_2a:
    mov.w	.L_vmsfs_fwrite1_110,r0
    bra	.L_vmsfs_fwrite1_fa
    nop
    .balign 32
.L_vmsfs_fwrite1_40:
    mov.l	.L_vmsfs_fwrite1_120,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_fwrite1_2a
    mov.l	@(40,r10),r1
    mov.w	.L_vmsfs_fwrite1_112,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.L_vmsfs_fwrite1_124,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_fwrite1_2a
    mov.l	.L_vmsfs_fwrite1_128,r1
    mov.l	@(40,r10),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fwrite1_6e
    mov.w	.L_vmsfs_fwrite1_114,r0
    bra	.L_vmsfs_fwrite1_fa
    nop
.L_vmsfs_fwrite1_6e:
    mov.l	@(40,r10),r9
    mov.l	.L_vmsfs_fwrite1_12c,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.L_vmsfs_fwrite1_84
.L_vmsfs_fwrite1_7e:
    mov.w	.L_vmsfs_fwrite1_116,r0
    bra	.L_vmsfs_fwrite1_fa
    nop
.L_vmsfs_fwrite1_84:
    mov.l	.L_vmsfs_fwrite1_130,r1
    mov	r9,r4
    mov	r8,r5
    mov	r11,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fwrite1_c6
    mov.w	.L_vmsfs_fwrite1_110,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_fwrite1_fa
    mov.l	.L_vmsfs_fwrite1_134,r13
    mov.l	.L_vmsfs_fwrite1_130,r12
.L_vmsfs_fwrite1_9e:
    mov	r9,r4
    mov	r8,r5
    mov.l	.L_vmsfs_fwrite1_138,r6
    mov.l	.L_vmsfs_fwrite1_13c,r1
    jsr	@r1
    nop
    mov	r9,r4
    mov.l	.L_vmsfs_fwrite1_140,r5
    jsr	@r13
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.L_vmsfs_fwrite1_7e
    mov	r9,r4
    mov	r8,r5
    mov	r11,r6
    jsr	@r12
    nop
    tst	r0,r0
    bf	.L_vmsfs_fwrite1_9e
.L_vmsfs_fwrite1_c6:
    mov.l	.L_vmsfs_fwrite1_144,r6
    mov.l	.L_vmsfs_fwrite1_13c,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov.l	@(56,r10),r2
    mov.l	.L_vmsfs_fwrite1_138,r1
    cmp/eq	r1,r2
    bf	.L_vmsfs_fwrite1_e2
    exts.w	r8,r1
    mov.l	r1,@(56,r10)
    bra	.L_vmsfs_fwrite1_f0
    nop
.L_vmsfs_fwrite1_e2:
    mov.l	@(60,r10),r5
    extu.w	r8,r6
    mov.l	.L_vmsfs_fwrite1_13c,r1
    mov	r9,r4
    jsr	@r1
    nop
    exts.w	r8,r1
.L_vmsfs_fwrite1_f0:
    mov.l	r1,@(60,r10)
    mov.l	@(48,r10),r1
    add	#1,r1
    mov.l	r1,@(48,r10)
    mov	#0,r0
.L_vmsfs_fwrite1_fa:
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
.L_vmsfs_fwrite1_110:
    .short	0xff01
.L_vmsfs_fwrite1_112:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_fwrite1_114:
    .short	0xff03
.L_vmsfs_fwrite1_116:
    .short	0xff04
.L_vmsfs_fwrite1_118:
    .long	FUN_8c2076c0
.L_vmsfs_fwrite1_11c:
    .long	_vmsfs_unmount
.L_vmsfs_fwrite1_120:
    .long	_vmsfs_checkmedia
.L_vmsfs_fwrite1_124:
    .long	_vmsfsVolumes+8
.L_vmsfs_fwrite1_128:
    .long	_buIsFormat
.L_vmsfs_fwrite1_12c:
    .long	FUN_8c202700
.L_vmsfs_fwrite1_130:
    .long	_vmsfs_write_retry
.L_vmsfs_fwrite1_134:
    .long	VMS_ALLOCATE
.L_vmsfs_fwrite1_138:
    .long	0x0000ffff
.L_vmsfs_fwrite1_13c:
    .long	VMS_SET_CHAIN
.L_vmsfs_fwrite1_140:
    .long	0x0000fffc
.L_vmsfs_fwrite1_144:
    .long	0x0000fffa
    .balign 32
    .size _vmsfs_fwrite1,.-_vmsfs_fwrite1

    .section .text._vmsfs_xwrite1,"ax",@progbits
    .align 5
    .global _vmsfs_xwrite1
    .type _vmsfs_xwrite1,@function
_vmsfs_xwrite1:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r12
    mov.l	@(40,r8),r4
    mov.w	.L_vmsfs_xwrite1_ea,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.L_vmsfs_xwrite1_f4,r1
    mov	r2,r11
    add	r1,r11
    mov.l	.L_vmsfs_xwrite1_f8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_xwrite1_40
    mov.l	.L_vmsfs_xwrite1_fc,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
.L_vmsfs_xwrite1_34:
    mov.w	.L_vmsfs_xwrite1_ec,r0
    bra	.L_vmsfs_xwrite1_d6
    nop
    .balign 32
.L_vmsfs_xwrite1_40:
    mov.l	.L_vmsfs_xwrite1_100,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_xwrite1_34
    mov.l	@(40,r8),r1
    mov.w	.L_vmsfs_xwrite1_ea,r2
    mul.l	r2,r1
    sts	macl,r0
    mov.l	.L_vmsfs_xwrite1_104,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_xwrite1_34
    mov.l	.L_vmsfs_xwrite1_108,r1
    mov.l	@(40,r8),r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_xwrite1_6e
    mov.w	.L_vmsfs_xwrite1_ee,r0
    bra	.L_vmsfs_xwrite1_d6
    nop
.L_vmsfs_xwrite1_6e:
    mov.l	@(40,r8),r10
    mov.l	@(48,r8),r9
    mov.l	.L_vmsfs_xwrite1_10c,r1
    mov	r10,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.L_vmsfs_xwrite1_110,r1
    cmp/eq	r1,r0
    bf	.L_vmsfs_xwrite1_8c
    mov.l	@(28,r11),r1
    mov.l	@(48,r8),r2
    mov.l	@(56,r1),r1
    cmp/ge	r1,r2
    bf	.L_vmsfs_xwrite1_92
.L_vmsfs_xwrite1_8c:
    mov.w	.L_vmsfs_xwrite1_f0,r0
    bra	.L_vmsfs_xwrite1_d6
    nop
.L_vmsfs_xwrite1_92:
    mov.l	.L_vmsfs_xwrite1_114,r1
    mov	r10,r4
    mov	r9,r5
    mov	r12,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_xwrite1_d6
    mov.l	.L_vmsfs_xwrite1_118,r6
    mov.l	.L_vmsfs_xwrite1_11c,r1
    mov	r10,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	@(56,r8),r2
    mov.l	.L_vmsfs_xwrite1_120,r1
    cmp/eq	r1,r2
    bf	.L_vmsfs_xwrite1_be
    exts.w	r9,r1
    mov.l	r1,@(56,r8)
    bra	.L_vmsfs_xwrite1_cc
    nop
.L_vmsfs_xwrite1_be:
    mov.l	@(60,r8),r5
    extu.w	r9,r6
    mov.l	.L_vmsfs_xwrite1_11c,r1
    mov	r10,r4
    jsr	@r1
    nop
    exts.w	r9,r1
.L_vmsfs_xwrite1_cc:
    mov.l	r1,@(60,r8)
    mov.l	@(48,r8),r1
    add	#1,r1
    mov.l	r1,@(48,r8)
    mov	#0,r0
.L_vmsfs_xwrite1_d6:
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
.L_vmsfs_xwrite1_ea:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_xwrite1_ec:
    .short	0xff01
.L_vmsfs_xwrite1_ee:
    .short	0xff03
.L_vmsfs_xwrite1_f0:
    .short	0xff04
    nop
.L_vmsfs_xwrite1_f4:
    .long	_vmsfsVolumes
.L_vmsfs_xwrite1_f8:
    .long	FUN_8c2076c0
.L_vmsfs_xwrite1_fc:
    .long	_vmsfs_unmount
.L_vmsfs_xwrite1_100:
    .long	_vmsfs_checkmedia
.L_vmsfs_xwrite1_104:
    .long	_vmsfsVolumes+8
.L_vmsfs_xwrite1_108:
    .long	_buIsFormat
.L_vmsfs_xwrite1_10c:
    .long	VMS_GET_CHAIN
.L_vmsfs_xwrite1_110:
    .long	0x0000fffc
.L_vmsfs_xwrite1_114:
    .long	_vmsfs_write_retry
.L_vmsfs_xwrite1_118:
    .long	0x0000fffa
.L_vmsfs_xwrite1_11c:
    .long	VMS_SET_CHAIN
.L_vmsfs_xwrite1_120:
    .long	0x0000ffff
    .balign 32
    .size _vmsfs_xwrite1,.-_vmsfs_xwrite1

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text._vmsfs_fdelete,"ax",@progbits
    .align 5
    .global _vmsfs_fdelete
    .type _vmsfs_fdelete,@function
_vmsfs_fdelete:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    add     #-4,r15
    mov     r15,r14
    mov     r4,r8
    mov     r5,r9
    mov.w   .LdeleteStride,r6
    mul.l   r6,r8
    sts     macl,r2
    mov.l   .LdeleteVolumes,r7
    add     r7,r2
    mov     #1,r1
    mov.l   r1,@(48,r2)
    mov.l   @(4,r2),r3
    mov     #VMS_PROGRESS_SIZE,r1
    mul.l   r1,r3
    sts     macl,r0
    mov.l   .LdeleteProgress,r1
    mov.l   @(r0,r1),r1
    mov.l   r1,@(52,r2)
    mul.l   r6,r8
    sts     macl,r1
    add     r7,r1
    add     #2,r1
    mov.b   @r1,r1
    tst     r1,r1
    bt      .LdeleteNoMedia
    mov.l   .LdeleteReady,r1
    mov     r8,r4
    jsr     @r1
    nop
    tst     r0,r0
    bf      .LdeleteCheck
    mov.l   .LdeleteUnmount,r1
    mov     r8,r4
    jsr     @r1
    nop
.LdeleteNoMedia:
    mov.w   .LdeleteMediaError,r0
    bra     .LdeleteReturn
    nop
    .balign 32
.LdeleteCheck:
    mov.l   .LdeleteMedia,r1
    mov     r8,r4
    jsr     @r1
    nop
    tst     r0,r0
    bt      .LdeleteNoMedia
    mov.w   .LdeleteStride,r1
    mul.l   r1,r8
    sts     macl,r0
    mov.l   .LdeleteMounted,r1
    mov.b   @(r0,r1),r1
    tst     r1,r1
    bt      .LdeleteNoMedia
    mov.l   .LdeleteFormat,r1
    mov     r8,r4
    jsr     @r1
    nop
    cmp/pz  r0
    bt      .LdeleteName
    mov.w   .LdeleteFormatError,r0
    bra     .LdeleteReturn
    nop
.LdeleteName:
    mov.l   .LdeleteValidate,r1
    mov     r8,r4
    mov     r9,r5
    jsr     @r1
    nop
    cmp/pz  r0
    bt      .LdeleteBegin
    mov.w   .LdeleteNameError,r9
    bra     .LdeleteRestore
    nop
.LdeleteBegin:
    mov     r14,r6
    mov.l   .LdeleteSaveMode,r1
    mov     r8,r4
    mov     #0,r5
    mov     #0,r7
    jsr     @r1
    nop
    mov.l   .LdeleteSetMode,r1
    mov     r8,r4
    mov     #1,r5
    jsr     @r1
    nop
    mov.l   .LdeleteRemove,r1
    mov     r8,r4
    mov     r9,r5
    jsr     @r1
    nop
    mov     r0,r9
    cmp/pz  r9
    bf      .LdeleteRestore
    mov.l   .LdeleteDirectory,r1
    mov     r8,r4
    jsr     @r1
    nop
    mov     r0,r9
    cmp/pz  r9
    bf      .LdeleteRestore
    mov.l   .LdeleteFat,r1
    mov     r8,r4
    jsr     @r1
    nop
    mov     r0,r9
.LdeleteRestore:
    mov.l   @r14,r5
    mov.l   .LdeleteSetMode,r1
    mov     r8,r4
    jsr     @r1
    nop
    mov     r9,r0
.LdeleteReturn:
    add     #4,r14
    mov     r14,r15
    lds.l   @r15+,pr
    mov.l   @r15+,r14
    mov.l   @r15+,r9
    mov.l   @r15+,r8
    rts
    nop
.LdeleteStride:
    .short  VMS_VOLUME_SIZE
.LdeleteMediaError:
    .short  0xff01
.LdeleteFormatError:
    .short  0xff03
.LdeleteNameError:
    .short  0xff0b
.LdeleteVolumes:
    .long   _vmsfsVolumes
.LdeleteProgress:
    .long   VMS_DELETE_PROGRESS
.LdeleteReady:
    .long   FUN_8c2076c0
.LdeleteUnmount:
    .long   _vmsfs_unmount
.LdeleteMedia:
    .long   _vmsfs_checkmedia
.LdeleteMounted:
    .long   _vmsfsVolumes+8
.LdeleteFormat:
    .long   _buIsFormat
.LdeleteValidate:
    .long   VMS_VALIDATE_NAME
.LdeleteSaveMode:
    .long   _vmsfs_command23
.LdeleteSetMode:
    .long   _vmsfs_command22
.LdeleteRemove:
    .long   FUN_8c200a80
.LdeleteDirectory:
    .long   _vmsfs_write_directory
.LdeleteFat:
    .long   _vmsfs_flush_fat
    .balign 32
    .size _vmsfs_fdelete,.-_vmsfs_fdelete

    .section .text._vmsfs_fdelete_ex,"ax",@progbits
    .align 5
    .global _vmsfs_fdelete_ex
    .type _vmsfs_fdelete_ex,@function
_vmsfs_fdelete_ex:
    mov.l   r8,@-r15
    mov.l   r9,@-r15
    mov.l   r10,@-r15
    mov.l   r11,@-r15
    mov.l   r12,@-r15
    mov.l   r13,@-r15
    mov.l   r14,@-r15
    sts.l   pr,@-r15
    add     #-4,r15
    mov     r15,r14
    mov     r4,r10
    mov     r5,r13
    mov     r6,r11
    mov.w   .LbatchStride,r6
    mul.l   r6,r10
    sts     macl,r2
    mov.l   .LbatchVolumes,r7
    add     r7,r2
    mov     #1,r1
    mov.l   r1,@(48,r2)
    mov.l   @(4,r2),r3
    mov     #VMS_PROGRESS_SIZE,r1
    mul.l   r1,r3
    sts     macl,r0
    mov.l   .LbatchProgress,r1
    mov.l   @(r0,r1),r1
    mov.l   r1,@(52,r2)
    mul.l   r6,r10
    sts     macl,r1
    add     r7,r1
    add     #2,r1
    mov.b   @r1,r1
    tst     r1,r1
    bt      .LbatchNoMedia
    mov.l   .LbatchReady,r1
    mov     r10,r4
    jsr     @r1
    nop
    tst     r0,r0
    bf      .LbatchCheck
    mov.l   .LbatchUnmount,r1
    mov     r10,r4
    jsr     @r1
    nop
.LbatchNoMedia:
    mov.w   .LbatchMediaError,r0
    bra     .LbatchReturn
    nop
    .balign 32
.LbatchCheck:
    mov.l   .LbatchMedia,r1
    mov     r10,r4
    jsr     @r1
    nop
    tst     r0,r0
    bt      .LbatchNoMedia
    mov.w   .LbatchStride,r1
    mul.l   r1,r10
    sts     macl,r0
    mov.l   .LbatchMounted,r1
    mov.b   @(r0,r1),r1
    tst     r1,r1
    bt      .LbatchNoMedia
    mov.l   .LbatchFormat,r1
    mov     r10,r4
    jsr     @r1
    nop
    cmp/pz  r0
    bt      .LbatchNames
    mov.w   .LbatchFormatError,r0
    bra     .LbatchReturn
    nop
    .balign 32
.LbatchInvalid:
    mov.w   .LbatchFailed,r0
    bra     .LbatchReturn
    nop
    .balign 32
.LbatchNames:
    mov     #0,r9
    cmp/ge  r11,r9
    bt      .LbatchStart
    mov.l   .LbatchValidate,r8
.LbatchNextName:
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r13),r5
    mov     r10,r4
    jsr     @r8
    nop
    cmp/pz  r0
    bf      .LbatchInvalid
    add     #1,r9
    cmp/ge  r11,r9
    bf      .LbatchNextName
.LbatchStart:
    mov     #0,r12
    mov     #0,r9
    cmp/ge  r11,r12
    bt      .LbatchCommit
.LbatchDelete:
    mov     r9,r0
    shll2   r0
    mov.l   @(r0,r13),r5
    mov     r10,r4
    mov.l   .LbatchRemove,r1
    jsr     @r1
    nop
    mov     r0,r8
    cmp/pz  r8
    bt      .LbatchNext
    mov     #1,r12
.LbatchNext:
    add     #1,r9
    cmp/ge  r11,r9
    bf      .LbatchDelete
.LbatchCommit:
    mov     r14,r6
    mov.l   .LbatchSaveMode,r1
    mov     r10,r4
    mov     #0,r5
    mov     #0,r7
    jsr     @r1
    nop
    mov.l   .LbatchSetMode,r1
    mov     r10,r4
    mov     #1,r5
    jsr     @r1
    nop
    mov.l   .LbatchDirectory,r1
    mov     r10,r4
    jsr     @r1
    nop
    mov     r0,r8
    cmp/pz  r8
    bf      .LbatchRestore
    mov.l   .LbatchFat,r1
    mov     r10,r4
    jsr     @r1
    nop
    mov     r0,r8
    cmp/pz  r8
    bf      .LbatchRestore
    tst     r12,r12
    bt      .LbatchRestore
    mov.w   .LbatchFailed,r8
.LbatchRestore:
    mov.l   @r14,r5
    mov.l   .LbatchSetMode,r1
    mov     r10,r4
    jsr     @r1
    nop
    mov     r8,r0
.LbatchReturn:
    add     #4,r14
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
.LbatchStride:
    .short  VMS_VOLUME_SIZE
.LbatchMediaError:
    .short  0xff01
.LbatchFormatError:
    .short  0xff03
.LbatchFailed:
    .short  0xff0a
.LbatchVolumes:
    .long   _vmsfsVolumes
.LbatchProgress:
    .long   VMS_DELETE_EX_PROGRESS
.LbatchReady:
    .long   FUN_8c2076c0
.LbatchUnmount:
    .long   _vmsfs_unmount
.LbatchMedia:
    .long   _vmsfs_checkmedia
.LbatchMounted:
    .long   _vmsfsVolumes+8
.LbatchFormat:
    .long   _buIsFormat
.LbatchValidate:
    .long   VMS_VALIDATE_NAME
.LbatchRemove:
    .long   FUN_8c200a80
.LbatchSaveMode:
    .long   _vmsfs_command23
.LbatchSetMode:
    .long   _vmsfs_command22
.LbatchDirectory:
    .long   _vmsfs_write_directory
.LbatchFat:
    .long   _vmsfs_flush_fat
    .balign 32
    .size _vmsfs_fdelete_ex,.-_vmsfs_fdelete_ex
#endif

    .section .text._vmsfs_frename,"ax",@progbits
    .align 5
    .global _vmsfs_frename
    .type _vmsfs_frename,@function
_vmsfs_frename:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov	r6,r10
    mov.w	.L_vmsfs_frename_112,r6
    mul.l	r6,r8
    sts	macl,r2
    mov.l	.L_vmsfs_frename_120,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_frename_124,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r8
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_frename_52
    mov.l	.L_vmsfs_frename_128,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_frename_60
    mov.l	.L_vmsfs_frename_12c,r1
    mov	r8,r4
    jsr	@r1
    nop
.L_vmsfs_frename_52:
    mov.w	.L_vmsfs_frename_114,r0
    bra	.L_vmsfs_frename_100
    nop
    .balign 32
.L_vmsfs_frename_60:
    mov.l	.L_vmsfs_frename_130,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_frename_52
    mov.w	.L_vmsfs_frename_112,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.L_vmsfs_frename_134,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_frename_52
    mov.l	.L_vmsfs_frename_138,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_frename_8c
    mov.w	.L_vmsfs_frename_116,r0
    bra	.L_vmsfs_frename_100
    nop
.L_vmsfs_frename_8c:
    mov.l	.L_vmsfs_frename_13c,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_frename_a0
    mov.w	.L_vmsfs_frename_118,r0
    bra	.L_vmsfs_frename_100
    nop
.L_vmsfs_frename_a0:
    mov.l	.L_vmsfs_frename_140,r1
    mov	r8,r4
    mov	r9,r5
    mov	r14,r6
    jsr	@r1
    nop
    mov	r0,r9
    cmp/pz	r9
    bt	.L_vmsfs_frename_b8
    mov.w	.L_vmsfs_frename_11a,r0
    bra	.L_vmsfs_frename_100
    nop
.L_vmsfs_frename_b8:
    mov.l	.L_vmsfs_frename_140,r1
    mov	r8,r4
    mov	r10,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_frename_ce
    mov.w	.L_vmsfs_frename_11c,r0
    bra	.L_vmsfs_frename_100
    nop
.L_vmsfs_frename_ce:
    mov.l	.L_vmsfs_frename_144,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r0,r7
    mov	#0,r0
    mov	#11,r3
.L_vmsfs_frename_de:
    mov	r0,r1
    add	r7,r1
    add	#4,r1
    mov.b	@(r0,r10),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r3,r0
    bf	.L_vmsfs_frename_de
    mov.l	.L_vmsfs_frename_148,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.L_vmsfs_frename_14c,r1
    mov	r8,r4
    jsr	@r1
    nop
.L_vmsfs_frename_100:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_frename_112:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_frename_114:
    .short	0xff01
.L_vmsfs_frename_116:
    .short	0xff03
.L_vmsfs_frename_118:
    .short	0xff0b
.L_vmsfs_frename_11a:
    .short	0xff05
.L_vmsfs_frename_11c:
    .short	0xff06
    nop
.L_vmsfs_frename_120:
    .long	_vmsfsVolumes
.L_vmsfs_frename_124:
    .long	VMS_RENAME_PROGRESS
.L_vmsfs_frename_128:
    .long	FUN_8c2076c0
.L_vmsfs_frename_12c:
    .long	_vmsfs_unmount
.L_vmsfs_frename_130:
    .long	_vmsfs_checkmedia
.L_vmsfs_frename_134:
    .long	_vmsfsVolumes+8
.L_vmsfs_frename_138:
    .long	_buIsFormat
.L_vmsfs_frename_13c:
    .long	VMS_VALIDATE_NAME
.L_vmsfs_frename_140:
    .long	VMS_FIND_FILE
.L_vmsfs_frename_144:
    .long	VMS_CLOSE_BEGIN
.L_vmsfs_frename_148:
    .long	VMS_CLOSE_END
.L_vmsfs_frename_14c:
    .long	_vmsfs_write_directory
    .balign 32
    .size _vmsfs_frename,.-_vmsfs_frename

    .section .text._vmsfs_fsettime,"ax",@progbits
    .align 5
    .global _vmsfs_fsettime
    .type _vmsfs_fsettime,@function
_vmsfs_fsettime:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-52,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov	r6,r11
    mov.w	.L_vmsfs_fsettime_10a,r6
    mul.l	r6,r8
    sts	macl,r2
    mov.l	.L_vmsfs_fsettime_114,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_fsettime_118,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r8
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_fsettime_54
    mov.l	.L_vmsfs_fsettime_11c,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_fsettime_60
    mov.l	.L_vmsfs_fsettime_120,r1
    mov	r8,r4
    jsr	@r1
    nop
.L_vmsfs_fsettime_54:
    mov.w	.L_vmsfs_fsettime_10c,r0
    bra	.L_vmsfs_fsettime_f6
    nop
    .balign 32
.L_vmsfs_fsettime_60:
    mov.l	.L_vmsfs_fsettime_124,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_fsettime_54
    mov.w	.L_vmsfs_fsettime_10a,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.L_vmsfs_fsettime_128,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_fsettime_54
    mov.l	.L_vmsfs_fsettime_12c,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fsettime_8c
    mov.w	.L_vmsfs_fsettime_10e,r0
    bra	.L_vmsfs_fsettime_f6
    nop
.L_vmsfs_fsettime_8c:
    mov.l	.L_vmsfs_fsettime_130,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fsettime_a0
    mov.w	.L_vmsfs_fsettime_110,r0
    bra	.L_vmsfs_fsettime_f6
    nop
.L_vmsfs_fsettime_a0:
    mov	r14,r6
    add	#8,r6
    mov.l	.L_vmsfs_fsettime_134,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r0,r9
    cmp/pz	r9
    bt	.L_vmsfs_fsettime_ba
    mov.w	.L_vmsfs_fsettime_112,r0
    bra	.L_vmsfs_fsettime_f6
    nop
.L_vmsfs_fsettime_ba:
    mov.l	.L_vmsfs_fsettime_138,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov	r0,r10
    mov.l	.L_vmsfs_fsettime_13c,r1
    mov	r14,r4
    mov	r11,r5
    jsr	@r1
    nop
    mov	#0,r0
    mov	#7,r3
.L_vmsfs_fsettime_d4:
    mov	r0,r1
    add	r10,r1
    add	#16,r1
    mov.b	@(r0,r14),r2
    mov.b	r2,@r1
    add	#1,r0
    cmp/gt	r3,r0
    bf	.L_vmsfs_fsettime_d4
    mov.l	.L_vmsfs_fsettime_140,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    mov.l	.L_vmsfs_fsettime_144,r1
    mov	r8,r4
    jsr	@r1
    nop
.L_vmsfs_fsettime_f6:
    add	#52,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r11
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_fsettime_10a:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_fsettime_10c:
    .short	0xff01
.L_vmsfs_fsettime_10e:
    .short	0xff03
.L_vmsfs_fsettime_110:
    .short	0xff0b
.L_vmsfs_fsettime_112:
    .short	0xff05
.L_vmsfs_fsettime_114:
    .long	_vmsfsVolumes
.L_vmsfs_fsettime_118:
    .long	VMS_ATTRIBUTE_PROGRESS
.L_vmsfs_fsettime_11c:
    .long	FUN_8c2076c0
.L_vmsfs_fsettime_120:
    .long	_vmsfs_unmount
.L_vmsfs_fsettime_124:
    .long	_vmsfs_checkmedia
.L_vmsfs_fsettime_128:
    .long	_vmsfsVolumes+8
.L_vmsfs_fsettime_12c:
    .long	_buIsFormat
.L_vmsfs_fsettime_130:
    .long	VMS_VALIDATE_NAME
.L_vmsfs_fsettime_134:
    .long	VMS_FIND_FILE
.L_vmsfs_fsettime_138:
    .long	VMS_CLOSE_BEGIN
.L_vmsfs_fsettime_13c:
    .long	VMS_PACK_TIME
.L_vmsfs_fsettime_140:
    .long	VMS_CLOSE_END
.L_vmsfs_fsettime_144:
    .long	_vmsfs_write_directory
    .balign 32
    .size _vmsfs_fsettime,.-_vmsfs_fsettime

    .section .text._vmsfs_fgettime,"ax",@progbits
    .align 5
    .global _vmsfs_fgettime
    .type _vmsfs_fgettime,@function
_vmsfs_fgettime:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-52,r15
    mov	r15,r14
    mov	r4,r8
    mov	r5,r9
    mov	r6,r10
    mov.w	.L_vmsfs_fgettime_da,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.L_vmsfs_fgettime_e4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_fgettime_36
    mov.l	.L_vmsfs_fgettime_e8,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_fgettime_40
    mov.l	.L_vmsfs_fgettime_ec,r1
    mov	r8,r4
    jsr	@r1
    nop
.L_vmsfs_fgettime_36:
    mov.w	.L_vmsfs_fgettime_dc,r0
    bra	.L_vmsfs_fgettime_c8
    nop
    nop
    nop
.L_vmsfs_fgettime_40:
    mov.l	.L_vmsfs_fgettime_f0,r1
    mov	r8,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_fgettime_36
    mov.w	.L_vmsfs_fgettime_da,r1
    mul.l	r1,r8
    sts	macl,r0
    mov.l	.L_vmsfs_fgettime_f4,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_fgettime_36
    mov.l	.L_vmsfs_fgettime_f8,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fgettime_6c
    mov.w	.L_vmsfs_fgettime_de,r0
    bra	.L_vmsfs_fgettime_c8
    nop
.L_vmsfs_fgettime_6c:
    mov.l	.L_vmsfs_fgettime_fc,r1
    mov	r8,r4
    mov	r9,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fgettime_80
    mov.w	.L_vmsfs_fgettime_e0,r0
    bra	.L_vmsfs_fgettime_c8
    nop
.L_vmsfs_fgettime_80:
    mov.l	.L_vmsfs_fgettime_100,r1
    mov	r8,r4
    mov	r9,r5
    mov	r14,r6
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fgettime_96
    mov.w	.L_vmsfs_fgettime_e2,r0
    bra	.L_vmsfs_fgettime_c8
    nop
.L_vmsfs_fgettime_96:
    mov.l	.L_vmsfs_fgettime_104,r1
    mov	r8,r4
    mov	r0,r5
    jsr	@r1
    nop
    mov	r0,r7
    mov	#0,r0
    mov	#7,r3
    mov	r14,r2
    add	#44,r2
.L_vmsfs_fgettime_aa:
    mov	r0,r1
    add	r7,r1
    add	#16,r1
    mov.b	@r1,r1
    mov.b	r1,@(r0,r2)
    add	#1,r0
    cmp/gt	r3,r0
    bf	.L_vmsfs_fgettime_aa
    mov	r14,r5
    add	#44,r5
    mov.l	.L_vmsfs_fgettime_108,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov	#0,r0
.L_vmsfs_fgettime_c8:
    add	#52,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_fgettime_da:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_fgettime_dc:
    .short	0xff01
.L_vmsfs_fgettime_de:
    .short	0xff03
.L_vmsfs_fgettime_e0:
    .short	0xff0b
.L_vmsfs_fgettime_e2:
    .short	0xff05
.L_vmsfs_fgettime_e4:
    .long	_vmsfsVolumes+2
.L_vmsfs_fgettime_e8:
    .long	FUN_8c2076c0
.L_vmsfs_fgettime_ec:
    .long	_vmsfs_unmount
.L_vmsfs_fgettime_f0:
    .long	_vmsfs_checkmedia
.L_vmsfs_fgettime_f4:
    .long	_vmsfsVolumes+8
.L_vmsfs_fgettime_f8:
    .long	_buIsFormat
.L_vmsfs_fgettime_fc:
    .long	VMS_VALIDATE_NAME
.L_vmsfs_fgettime_100:
    .long	VMS_FIND_FILE
.L_vmsfs_fgettime_104:
    .long	VMS_CLOSE_BEGIN
.L_vmsfs_fgettime_108:
    .long	FUN_8c202d00
    .balign 32
    .size _vmsfs_fgettime,.-_vmsfs_fgettime

    .section .text._vmsfs_fsetattr,"ax",@progbits
    .align 5
    .global _vmsfs_fsetattr
    .type _vmsfs_fsetattr,@function
_vmsfs_fsetattr:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-44,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r8
    extu.b	r7,r10
    mov.w	.L_vmsfs_fsetattr_f4,r6
    mul.l	r6,r9
    sts	macl,r2
    mov.l	.L_vmsfs_fsetattr_100,r7
    add	r7,r2
    mov	#1,r1
    mov.l	r1,@(48,r2)
    mov.l	@(4,r2),r3
    mov	#VMS_PROGRESS_SIZE,r1
    mul.l	r1,r3
    sts	macl,r0
    mov.l	.L_vmsfs_fsetattr_104,r1
    mov.l	@(r0,r1),r1
    mov.l	r1,@(52,r2)
    mul.l	r6,r9
    sts	macl,r1
    add	r7,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_fsetattr_52
    mov.l	.L_vmsfs_fsetattr_108,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_fsetattr_60
    mov.l	.L_vmsfs_fsetattr_10c,r1
    mov	r9,r4
    jsr	@r1
    nop
.L_vmsfs_fsetattr_52:
    mov.w	.L_vmsfs_fsetattr_f6,r0
    bra	.L_vmsfs_fsetattr_e2
    nop
    .balign 32
.L_vmsfs_fsetattr_60:
    mov.l	.L_vmsfs_fsetattr_110,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_fsetattr_52
    mov.w	.L_vmsfs_fsetattr_f4,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.L_vmsfs_fsetattr_114,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.L_vmsfs_fsetattr_52
    mov.l	.L_vmsfs_fsetattr_118,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fsetattr_8c
    mov.w	.L_vmsfs_fsetattr_f8,r0
    bra	.L_vmsfs_fsetattr_e2
    nop
.L_vmsfs_fsetattr_8c:
    mov.l	.L_vmsfs_fsetattr_11c,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_fsetattr_a0
    mov.w	.L_vmsfs_fsetattr_fa,r0
    bra	.L_vmsfs_fsetattr_e2
    nop
.L_vmsfs_fsetattr_a0:
    mov.l	.L_vmsfs_fsetattr_120,r1
    mov	r9,r4
    mov	r8,r5
    mov	r14,r6
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.L_vmsfs_fsetattr_e0
    mov.l	.L_vmsfs_fsetattr_124,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov	r0,r1
    add	#1,r1
    mov.b	r10,@r1
    mov.l	.L_vmsfs_fsetattr_128,r1
    mov	r9,r4
    mov	r8,r5
    jsr	@r1
    nop
    mov.l	.L_vmsfs_fsetattr_12c,r1
    mov	r9,r4
    jsr	@r1
    nop
    bra	.L_vmsfs_fsetattr_e2
    nop
    .balign 32
.L_vmsfs_fsetattr_e0:
    mov.w	.L_vmsfs_fsetattr_fc,r0
.L_vmsfs_fsetattr_e2:
    add	#44,r14
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_fsetattr_f4:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_fsetattr_f6:
    .short	0xff01
.L_vmsfs_fsetattr_f8:
    .short	0xff03
.L_vmsfs_fsetattr_fa:
    .short	0xff0b
.L_vmsfs_fsetattr_fc:
    .short	0xff05
    nop
.L_vmsfs_fsetattr_100:
    .long	_vmsfsVolumes
.L_vmsfs_fsetattr_104:
    .long	VMS_ATTRIBUTE_PROGRESS
.L_vmsfs_fsetattr_108:
    .long	FUN_8c2076c0
.L_vmsfs_fsetattr_10c:
    .long	_vmsfs_unmount
.L_vmsfs_fsetattr_110:
    .long	_vmsfs_checkmedia
.L_vmsfs_fsetattr_114:
    .long	_vmsfsVolumes+8
.L_vmsfs_fsetattr_118:
    .long	_buIsFormat
.L_vmsfs_fsetattr_11c:
    .long	VMS_VALIDATE_NAME
.L_vmsfs_fsetattr_120:
    .long	VMS_FIND_FILE
.L_vmsfs_fsetattr_124:
    .long	VMS_CLOSE_BEGIN
.L_vmsfs_fsetattr_128:
    .long	VMS_CLOSE_END
.L_vmsfs_fsetattr_12c:
    .long	_vmsfs_write_directory
    .balign 32
    .size _vmsfs_fsetattr,.-_vmsfs_fsetattr

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text._vmsfs_xdefrag,"ax",@progbits
    .align 5
    .global _vmsfs_xdefrag
    .type _vmsfs_xdefrag,@function
_vmsfs_xdefrag:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-24,r15
    mov	r15,r14
    mov	r4,r9
    mov	r5,r13
    mov.w	.LfragStride,r3
    mul.l	r3,r9
    sts	macl,r1
    mov.l	.LfragVolumes,r2
    add	r2,r1
    mov.l	r1,@(20,r14)
    sts	macl,r1
    add	r2,r1
    add	#2,r1
    mov.b	@r1,r1
    tst	r1,r1
    bt	.LfragNoMedia
    mov.l	.LfragReady,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bf	.LfragCheckMedia
    mov.l	.LfragUnmount,r1
    mov	r9,r4
    jsr	@r1
    nop
.LfragNoMedia:
    mov.w	.LfragMediaError,r0
    bra	.LfragReturn
    nop
    .balign 32
.LfragCheckMedia:
    mov.l	.LfragMedia,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.LfragNoMedia
    mov.w	.LfragStride,r1
    mul.l	r1,r9
    sts	macl,r0
    mov.l	.LfragMounted,r1
    mov.b	@(r0,r1),r1
    tst	r1,r1
    bt	.LfragNoMedia
    mov.l	.LfragFormat,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LfragCheckFiles
    mov.w	.LfragFormatError,r0
    bra	.LfragReturn
    nop
.LfragCheckFiles:
    mov.l	@(20,r14),r2
    mov.l	@(28,r2),r1
    mov.l	@(56,r1),r1
    tst	r1,r1
    bt	.LfragBadFile
    mov.l	.LfragFindFile,r1
    mov	r9,r4
    mov	r14,r5
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.LfragBadFile
    mov.l	.LfragCheckFile,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.LfragBegin
.LfragBadFile:
    mov.w	.LfragFileError,r0
    bra	.LfragReturn
    nop
.LfragBegin:
    mov     r14,r6
    add     #16,r6
    mov.l   .LfragGetMode,r1
    mov     r9,r4
    mov     #0,r5
    mov     #0,r7
    jsr     @r1
    nop
    mov.l   .LfragSetMode,r1
    mov     r9,r4
    mov     #1,r5
    jsr     @r1
    nop
    mov.l	.LfragSetChain,r12
    bra	.LfragFindSource
    nop
    .balign 32
.LfragMoveBlock:
    mov	r9,r4
    mov	r10,r5
    mov	r13,r6
    mov.l	.LfragReadBlock,r1
    jsr	@r1
    nop
    mov     r0,r8
    cmp/pz  r8
    bt      .LfragWrite
    bra     .LfragRestore
    nop
.LfragWrite:
    mov	r9,r4
    mov	r11,r5
    mov	r13,r6
    mov.l	.LfragWriteBlock,r2
    jsr	@r2
    nop
    mov     r0,r8
    cmp/pz  r8
    bf      .LfragRestore
    extu.w	r10,r5
    mov.l	.LfragFindLink,r1
    mov	r9,r4
    jsr	@r1
    nop
    cmp/pl	r0
    bf	.LfragFirstBlock
    extu.w	r11,r6
    mov	r9,r4
    mov	r0,r5
    jsr	@r12
    nop
    bra	.LfragLinkBlock
    nop
.LfragStride:
    .short	VMS_VOLUME_SIZE
.LfragMediaError:
    .short	0xff01
.LfragFormatError:
    .short	0xff03
.LfragFileError:
    .short	0xff0b
.LfragVolumes:
    .long	_vmsfsVolumes
.LfragReady:
    .long	FUN_8c2076c0
.LfragUnmount:
    .long	_vmsfs_unmount
.LfragMedia:
    .long	_vmsfs_checkmedia
.LfragMounted:
    .long	_vmsfsVolumes+8
.LfragFormat:
    .long	_buIsFormat
.LfragFindFile:
    .long	_vmsfs_xfind
.LfragCheckFile:
    .long	FUN_8c201940
.LfragGetMode:
    .long   _vmsfs_command23
.LfragSetMode:
    .long   _vmsfs_command22
.LfragSetChain:
    .long	VMS_SET_CHAIN
.LfragReadBlock:
    .long	FUN_8c206a20
.LfragWriteBlock:
    .long	_vmsfs_write_retry
.LfragFindLink:
    .long	VMS_ALLOCATE
    .balign 32
.LfragFirstBlock:
    mov.l	.LfragFindEntry,r1
    mov	r9,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov.l	.LfragConfig,r1
    mov.l	@r1,r1
    extu.w	r11,r6
    mov.l	@(16,r1),r1
    mov	r0,r4
    mov	#2,r5
    jsr	@r1
    nop
.LfragLinkBlock:
    mov.l	.LfragGetChain,r1
    mov	r9,r4
    mov	r10,r5
    jsr	@r1
    nop
    mov	r9,r4
    mov	r11,r5
    mov	r0,r6
    jsr	@r12
    nop
    mov	r9,r4
    mov	r10,r5
    mov.l	.LfragUnused,r6
    jsr	@r12
    nop
.LfragFindSource:
    mov.l	.LfragSource,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r10
    cmp/pz	r10
    bf	.LfragUpdateDirectory
    mov	r10,r5
    add	#1,r5
    mov	r9,r4
    mov.l	.LfragDestination,r1
    jsr	@r1
    nop
    mov	r0,r11
    cmp/pz	r11
    bt	.LfragMoveBlock
.LfragUpdateDirectory:
    mov	#0,r0
    mov.w	.LfragLastEntry,r2
    mov.l	@(20,r14),r1
    add	#72,r1
    mov	#1,r3
.LfragMarkDirty:
    mov.b	r3,@(r0,r1)
    add	#1,r0
    cmp/gt	r2,r0
    bf	.LfragMarkDirty
    mov.l	.LfragDirectory,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov     r0,r8
    cmp/pz  r8
    bf      .LfragRestore
    mov.l	.LfragFlushFat,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov     r0,r8
.LfragRestore:
    mov.l   @(16,r14),r5
    mov.l   .LfragSetMode2,r1
    mov     r9,r4
    jsr     @r1
    nop
    mov     r8,r0
.LfragReturn:
    add	#24,r14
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
.LfragLastEntry:
    .short	0x00ff
.LfragFindEntry:
    .long	VMS_DEFRAG_ENTRY
.LfragConfig:
    .long	VMS_DEVICE_CONFIG
.LfragGetChain:
    .long	VMS_GET_CHAIN
.LfragUnused:
    .long	0x0000fffc
.LfragSource:
    .long	FUN_8c2017c0
.LfragDestination:
    .long	FUN_8c201840
.LfragDirectory:
    .long	_vmsfs_write_directory
.LfragFlushFat:
    .long	_vmsfs_flush_fat
.LfragSetMode2:
    .long   _vmsfs_command22
    .balign 32
    .size _vmsfs_xdefrag,.-_vmsfs_xdefrag
#endif

    .section .text._vmsfs_write_directory_entry,"ax",@progbits
    .align 5
    .global _vmsfs_write_directory_entry
    .type _vmsfs_write_directory_entry,@function
_vmsfs_write_directory_entry:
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
    mov	r4,r10
    mov.w	.L_vmsfs_write_directory_entry_134,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.L_vmsfs_write_directory_entry_138,r1
    add	r1,r2
    mov.l	r2,@(4,r14)
    mov.l	@(28,r2),r2
    mov	r2,r1
    add	#20,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    mov.l	r1,@r14
    mov.l	@(24,r2),r13
    mov	r1,r9
    mov	#0,r12
    bra	.L_vmsfs_write_directory_entry_44
    nop
    .balign 32
.L_vmsfs_write_directory_entry_40:
    mov	r8,r9
    add	#1,r12
.L_vmsfs_write_directory_entry_44:
    cmp/ge	r13,r12
    bt	.L_vmsfs_write_directory_entry_6c
    mov	r10,r4
    mov	r9,r5
    mov.l	.L_vmsfs_write_directory_entry_13c,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.L_vmsfs_write_directory_entry_140,r11
    mov	r10,r4
    mov	r9,r5
    mov	r11,r6
    mov.l	.L_vmsfs_write_directory_entry_144,r2
    jsr	@r2
    nop
    mov.l	.L_vmsfs_write_directory_entry_148,r0
    cmp/eq	r0,r8
    bt	.L_vmsfs_write_directory_entry_6c
    cmp/eq	r11,r8
    bf	.L_vmsfs_write_directory_entry_40
.L_vmsfs_write_directory_entry_6c:
    mov.l	@r14,r9
    mov	#0,r12
    cmp/ge	r13,r12
    bt	.L_vmsfs_write_directory_entry_ec
.L_vmsfs_write_directory_entry_74:
    mov	r12,r8
    shll8	r8
    add	r8,r8
    bra	.L_vmsfs_write_directory_entry_9e
    nop
    nop
.L_vmsfs_write_directory_entry_80:
    mov.w	.L_vmsfs_write_directory_entry_136,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_write_directory_entry_11c
    mov	r10,r4
    mov	r9,r5
    mov.l	.L_vmsfs_write_directory_entry_14c,r6
    mov.l	.L_vmsfs_write_directory_entry_144,r1
    jsr	@r1
    nop
    mov	r10,r4
    mov.l	.L_vmsfs_write_directory_entry_140,r5
    mov.l	.L_vmsfs_write_directory_entry_150,r2
    jsr	@r2
    nop
    extu.w	r0,r9
.L_vmsfs_write_directory_entry_9e:
    mov.l	@(4,r14),r0
    mov.l	@(40,r0),r1
    mov	r8,r6
    add	r1,r6
    mov	r10,r4
    mov	r9,r5
    mov.l	.L_vmsfs_write_directory_entry_154,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_write_directory_entry_80
    tst	r12,r12
    bf	.L_vmsfs_write_directory_entry_ba
    mov.l	r9,@r14
.L_vmsfs_write_directory_entry_ba:
    mov.l	.L_vmsfs_write_directory_entry_144,r11
    mov	r10,r4
    mov	r9,r5
    mov.l	.L_vmsfs_write_directory_entry_148,r6
    jsr	@r11
    nop
    mov	r13,r1
    add	#-1,r1
    cmp/eq	r1,r12
    bt	.L_vmsfs_write_directory_entry_e6
    mov	r10,r4
    mov.l	.L_vmsfs_write_directory_entry_140,r5
    mov.l	.L_vmsfs_write_directory_entry_150,r2
    jsr	@r2
    nop
    extu.w	r0,r8
    mov	r10,r4
    mov	r9,r5
    mov	r8,r6
    jsr	@r11
    nop
    mov	r8,r9
.L_vmsfs_write_directory_entry_e6:
    add	#1,r12
    cmp/ge	r13,r12
    bf	.L_vmsfs_write_directory_entry_74
.L_vmsfs_write_directory_entry_ec:
    mov.l	@(4,r14),r0
    mov.l	@(28,r0),r1
    mov.l	@(20,r1),r1
    mov.l	@r14,r0
    cmp/eq	r1,r0
    bt	.L_vmsfs_write_directory_entry_11a
    mov.l	.L_vmsfs_write_directory_entry_158,r1
    mov.l	@r1,r1
    mov.l	@(16,r1),r1
    mov.l	@(4,r14),r2
    mov.l	@(32,r2),r4
    mov	#74,r5
    mov	r0,r6
    jsr	@r1
    nop
    mov.l	.L_vmsfs_write_directory_entry_15c,r1
    mov	r10,r4
    jsr	@r1
    nop
    mov.l	.L_vmsfs_write_directory_entry_160,r1
    mov	r10,r4
    jsr	@r1
    nop
.L_vmsfs_write_directory_entry_11a:
    mov	#0,r0
.L_vmsfs_write_directory_entry_11c:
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
.L_vmsfs_write_directory_entry_134:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_write_directory_entry_136:
    .short	0xff01
.L_vmsfs_write_directory_entry_138:
    .long	_vmsfsVolumes
.L_vmsfs_write_directory_entry_13c:
    .long	VMS_GET_CHAIN
.L_vmsfs_write_directory_entry_140:
    .long	0x0000fffc
.L_vmsfs_write_directory_entry_144:
    .long	VMS_SET_CHAIN
.L_vmsfs_write_directory_entry_148:
    .long	0x0000fffa
.L_vmsfs_write_directory_entry_14c:
    .long	0x0000ffff
.L_vmsfs_write_directory_entry_150:
    .long	VMS_DIRECTORY_BLOCK
.L_vmsfs_write_directory_entry_154:
    .long	_vmsfs_write_retry
.L_vmsfs_write_directory_entry_158:
    .long	VMS_DEVICE_CONFIG
.L_vmsfs_write_directory_entry_15c:
    .long	_vmsfs_flush_fat
.L_vmsfs_write_directory_entry_160:
    .long	_vmsfs_write_root
    .balign 32
    .size _vmsfs_write_directory_entry,.-_vmsfs_write_directory_entry

    .section .text._vmsfs_write_directory,"ax",@progbits
    .align 5
    .global _vmsfs_write_directory
    .type _vmsfs_write_directory,@function
_vmsfs_write_directory:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-20,r15
    mov	r15,r14
    mov	r4,r11
    mov.w	.L_vmsfs_write_directory_17a,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.L_vmsfs_write_directory_180,r1
    add	r1,r2
    mov.l	r2,@(8,r14)
    mov.l	@(28,r2),r2
    mov	r2,r1
    add	#20,r1
    mov.w	@r1,r1
    mov.l	@(24,r2),r2
    mov.l	r2,@r14
    extu.w	r1,r10
    mov	#0,r0
    mov.l	r0,@(4,r14)
    mov	#0,r13
    cmp/ge	r2,r0
    bt	.L_vmsfs_write_directory_118
    mov.l	@(8,r14),r1
    add	#72,r1
    mov.l	r1,@(12,r14)
.L_vmsfs_write_directory_40:
    mov.l	@(12,r14),r0
    mov.b	@(r0,r13),r1
    tst	r1,r1
    bt	.L_vmsfs_write_directory_100
    mov	r13,r1
    shll8	r1
    add	r1,r1
    mov.l	r1,@(16,r14)
    bra	.L_vmsfs_write_directory_d0
    nop
    .balign 32
.L_vmsfs_write_directory_60:
    mov.w	.L_vmsfs_write_directory_17c,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_write_directory_136
    mov	#1,r2
    mov.l	r2,@(4,r14)
    mov	r11,r4
    mov	r10,r5
    mov.l	.L_vmsfs_write_directory_184,r1
    jsr	@r1
    nop
    mov	r0,r9
    mov	r11,r4
    mov	r10,r5
    mov.l	.L_vmsfs_write_directory_188,r6
    mov.l	.L_vmsfs_write_directory_18c,r2
    jsr	@r2
    nop
    mov	r11,r4
    mov.l	.L_vmsfs_write_directory_190,r5
    mov.l	.L_vmsfs_write_directory_194,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.L_vmsfs_write_directory_140
    extu.w	r9,r6
    mov	r11,r4
    mov	r8,r5
    mov.l	.L_vmsfs_write_directory_18c,r2
    jsr	@r2
    nop
    tst	r13,r13
    bf	.L_vmsfs_write_directory_c0
    mov.l	.L_vmsfs_write_directory_198,r1
    mov.l	@r1,r1
    extu.w	r8,r6
    mov.l	@(16,r1),r1
    mov.l	@(8,r14),r0
    mov.l	@(32,r0),r4
    mov	#74,r5
    jsr	@r1
    nop
    bra	.L_vmsfs_write_directory_cc
    nop
    .balign 32
.L_vmsfs_write_directory_c0:
    extu.w	r8,r6
    mov	r11,r4
    mov	r12,r5
    mov.l	.L_vmsfs_write_directory_18c,r1
    jsr	@r1
    nop
.L_vmsfs_write_directory_cc:
    mov	r10,r12
    mov	r8,r10
.L_vmsfs_write_directory_d0:
    mov.l	@(8,r14),r2
    mov.l	@(40,r2),r1
    mov.l	@(16,r14),r6
    add	r1,r6
    mov	r11,r4
    mov	r10,r5
    mov.l	.L_vmsfs_write_directory_19c,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_write_directory_60
    mov	r11,r4
    mov	r10,r5
    mov.l	.L_vmsfs_write_directory_184,r2
    jsr	@r2
    nop
    mov	r0,r9
    mov	r10,r12
    mov	r9,r10
    mov	#0,r1
    mov.l	@(12,r14),r0
    mov.b	r1,@(r0,r13)
    bra	.L_vmsfs_write_directory_110
    nop
.L_vmsfs_write_directory_100:
    mov	r11,r4
    mov	r10,r5
    mov.l	.L_vmsfs_write_directory_184,r1
    jsr	@r1
    nop
    mov	r0,r9
    mov	r10,r12
    mov	r9,r10
.L_vmsfs_write_directory_110:
    add	#1,r13
    mov.l	@r14,r2
    cmp/ge	r2,r13
    bf	.L_vmsfs_write_directory_40
.L_vmsfs_write_directory_118:
    mov.l	@(4,r14),r0
    tst	r0,r0
    bt	.L_vmsfs_write_directory_160
    mov.l	.L_vmsfs_write_directory_1a0,r1
    mov	r11,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_write_directory_162
    mov.l	.L_vmsfs_write_directory_1a4,r1
    mov	r11,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_write_directory_160
.L_vmsfs_write_directory_136:
    bra	.L_vmsfs_write_directory_162
    nop
    .balign 32
.L_vmsfs_write_directory_140:
    mov.w	.L_vmsfs_write_directory_17e,r0
    bra	.L_vmsfs_write_directory_162
    nop
    .balign 32
.L_vmsfs_write_directory_160:
    mov	#0,r0
.L_vmsfs_write_directory_162:
    add	#20,r14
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
.L_vmsfs_write_directory_17a:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_write_directory_17c:
    .short	0xff01
.L_vmsfs_write_directory_17e:
    .short	0xff04
.L_vmsfs_write_directory_180:
    .long	_vmsfsVolumes
.L_vmsfs_write_directory_184:
    .long	VMS_GET_CHAIN
.L_vmsfs_write_directory_188:
    .long	0x0000ffff
.L_vmsfs_write_directory_18c:
    .long	VMS_SET_CHAIN
.L_vmsfs_write_directory_190:
    .long	0x0000fffc
.L_vmsfs_write_directory_194:
    .long	VMS_DIRECTORY_BLOCK
.L_vmsfs_write_directory_198:
    .long	VMS_DEVICE_CONFIG
.L_vmsfs_write_directory_19c:
    .long	_vmsfs_write_retry
.L_vmsfs_write_directory_1a0:
    .long	_vmsfs_flush_fat
.L_vmsfs_write_directory_1a4:
    .long	_vmsfs_write_root
    .balign 32
    .size _vmsfs_write_directory,.-_vmsfs_write_directory

    .section .text._vmsfs_write_root,"ax",@progbits
    .align 5
    .global _vmsfs_write_root
    .type _vmsfs_write_root,@function
_vmsfs_write_root:
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.w	.L_vmsfs_write_root_26,r1
    mul.l	r1,r4
    sts	macl,r1
    mov.l	.L_vmsfs_write_root_28,r2
    add	r2,r1
    mov.l	@(28,r1),r2
    mov.l	@(8,r2),r5
    mov.l	@(32,r1),r6
    mov.l	.L_vmsfs_write_root_2c,r1
    jsr	@r1
    nop
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    rts
    nop
.L_vmsfs_write_root_26:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_write_root_28:
    .long	_vmsfsVolumes
.L_vmsfs_write_root_2c:
    .long	_vmsfs_write_retry
    .balign 32
    .size _vmsfs_write_root,.-_vmsfs_write_root

    .section .text._vmsfs_write_fat,"ax",@progbits
    .align 5
    .global _vmsfs_write_fat
    .type _vmsfs_write_fat,@function
_vmsfs_write_fat:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov.w	.L_vmsfs_write_fat_ae,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.L_vmsfs_write_fat_b0,r1
    mov	r2,r10
    add	r1,r10
    mov.l	@(28,r10),r1
    mov.l	@(16,r1),r12
    mov	#0,r9
    cmp/ge	r12,r9
    bt	.L_vmsfs_write_fat_96
    mov.l	.L_vmsfs_write_fat_b4,r13
.L_vmsfs_write_fat_2c:
    mov.l	@(28,r10),r1
    mov.l	@(12,r1),r1
    mov	r9,r5
    add	r1,r5
    mov	r9,r6
    shll8	r6
    add	r6,r6
    mov.l	@(36,r10),r1
    add	r1,r6
    mov	r11,r4
    mov.l	.L_vmsfs_write_fat_b8,r1
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pz	r8
    bt	.L_vmsfs_write_fat_80
    mov.l	@(28,r10),r1
    mov.l	@(12,r1),r1
    mov	r9,r5
    add	r1,r5
    mov	r11,r4
    mov.l	.L_vmsfs_write_fat_bc,r6
    jsr	@r13
    nop
    mov	r8,r0
    bra	.L_vmsfs_write_fat_98
    nop
    .balign 32
.L_vmsfs_write_fat_80:
    mov.l	@(28,r10),r1
    mov.l	@(12,r1),r1
    mov	r9,r5
    add	r1,r5
    mov	r11,r4
    mov.l	.L_vmsfs_write_fat_c0,r6
    jsr	@r13
    nop
    add	#1,r9
    cmp/ge	r12,r9
    bf	.L_vmsfs_write_fat_2c
.L_vmsfs_write_fat_96:
    mov	#0,r0
.L_vmsfs_write_fat_98:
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
.L_vmsfs_write_fat_ae:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_write_fat_b0:
    .long	_vmsfsVolumes
.L_vmsfs_write_fat_b4:
    .long	VMS_SET_CHAIN
.L_vmsfs_write_fat_b8:
    .long	_vmsfs_write_retry
.L_vmsfs_write_fat_bc:
    .long	0x0000ffff
.L_vmsfs_write_fat_c0:
    .long	0x0000fffa
    .balign 32
    .size _vmsfs_write_fat,.-_vmsfs_write_fat

    .section .text._vmsfs_mount_filesystem,"ax",@progbits
    .align 5
    .global _vmsfs_mount_filesystem
    .type _vmsfs_mount_filesystem,@function
_vmsfs_mount_filesystem:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r8
    mov.w	.L_vmsfs_mount_filesystem_e0,r1
    mul.l	r1,r8
    sts	macl,r2
    mov.l	.L_vmsfs_mount_filesystem_e4,r1
    mov	r2,r9
    add	r1,r9
    mov.l	.L_vmsfs_mount_filesystem_e8,r2
    mov	r8,r0
    shll2	r0
    mov	#0,r1
    mov.l	r1,@(r0,r2)
    mov	r9,r1
    add	#10,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.L_vmsfs_mount_filesystem_36
    mov.l	.L_vmsfs_mount_filesystem_ec,r1
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_mount_filesystem_d2
.L_vmsfs_mount_filesystem_36:
    mov.l	.L_vmsfs_mount_filesystem_f0,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_mount_filesystem_d0
    mov	r9,r1
    add	#11,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.L_vmsfs_mount_filesystem_80
    mov.l	.L_vmsfs_mount_filesystem_f4,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_mount_filesystem_80
    mov.l	.L_vmsfs_mount_filesystem_f8,r1
    cmp/eq	r1,r0
    bf	.L_vmsfs_mount_filesystem_d2
    mov.l	.L_vmsfs_mount_filesystem_e8,r2
    mov	r8,r0
    shll2	r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    bra	.L_vmsfs_mount_filesystem_d0
    nop
    .balign 32
.L_vmsfs_mount_filesystem_80:
    mov	r9,r1
    add	#12,r1
    mov.b	@r1,r1
    tst	r1,r1
    bf	.L_vmsfs_mount_filesystem_c0
    mov.l	.L_vmsfs_mount_filesystem_fc,r1
    mov	r8,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_mount_filesystem_c0
    mov.l	.L_vmsfs_mount_filesystem_f8,r1
    cmp/eq	r1,r0
    bf	.L_vmsfs_mount_filesystem_d2
    mov.l	.L_vmsfs_mount_filesystem_e8,r2
    mov	r8,r0
    shll2	r0
    mov	#1,r1
    mov.l	r1,@(r0,r2)
    bra	.L_vmsfs_mount_filesystem_d0
    nop
    .balign 32
.L_vmsfs_mount_filesystem_c0:
    mov	r9,r1
    add	#10,r1
    mov	#1,r2
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
    add	#1,r1
    mov.b	r2,@r1
.L_vmsfs_mount_filesystem_d0:
    mov	#0,r0
.L_vmsfs_mount_filesystem_d2:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.L_vmsfs_mount_filesystem_e0:
    .short	VMS_VOLUME_SIZE
    nop
.L_vmsfs_mount_filesystem_e4:
    .long	_vmsfsVolumes
.L_vmsfs_mount_filesystem_e8:
    .long	_vmsfsMediaState
.L_vmsfs_mount_filesystem_ec:
    .long	VMS_READ_ROOT
.L_vmsfs_mount_filesystem_f0:
    .long	_vmsfs_isformat
.L_vmsfs_mount_filesystem_f4:
    .long	VMS_READ_FAT
.L_vmsfs_mount_filesystem_f8:
    .long	0xffff0000
.L_vmsfs_mount_filesystem_fc:
    .long	VMS_READ_DIRECTORY
    .size _vmsfs_mount_filesystem,.-_vmsfs_mount_filesystem

    .section .text._vmsfs_flush_fat,"ax",@progbits
    .align 5
    .global _vmsfs_flush_fat
    .type _vmsfs_flush_fat,@function
_vmsfs_flush_fat:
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
    mov.w	.L_vmsfs_flush_fat_c4,r1
    mul.l	r1,r10
    sts	macl,r2
    mov.l	.L_vmsfs_flush_fat_cc,r1
    mov	r2,r9
    add	r1,r9
    mov	#0,r8
    mov.l	.L_vmsfs_flush_fat_d0,r13
    mov.w	.L_vmsfs_flush_fat_c6,r12
.L_vmsfs_flush_fat_26:
    mov	r10,r4
    jsr	@r13
    nop
    cmp/eq	r12,r0
    bt	.L_vmsfs_flush_fat_40
    cmp/gt	r12,r0
    bt	.L_vmsfs_flush_fat_a0
    mov.w	.L_vmsfs_flush_fat_c8,r1
    cmp/eq	r1,r0
    bf	.L_vmsfs_flush_fat_a0
    mov.w	.L_vmsfs_flush_fat_c8,r0
    bra	.L_vmsfs_flush_fat_ae
    nop
.L_vmsfs_flush_fat_40:
    mov.l	.L_vmsfs_flush_fat_d4,r1
    mov	r10,r4
    jsr	@r1
    nop
    cmp/pz	r0
    bt	.L_vmsfs_flush_fat_52
    mov.w	.L_vmsfs_flush_fat_c6,r0
    bra	.L_vmsfs_flush_fat_ae
    nop
.L_vmsfs_flush_fat_52:
    mov.l	@(28,r9),r1
    mov.l	r0,@(12,r1)
    mov.l	.L_vmsfs_flush_fat_d8,r1
    mov.l	@r1,r1
    extu.w	r0,r6
    mov.l	@(16,r1),r1
    mov.l	@(32,r9),r4
    mov	#70,r5
    jsr	@r1
    nop
    mov	#0,r8
    mov.l	@(28,r9),r1
    mov	r1,r2
    mov.l	@(16,r1),r1
    cmp/ge	r1,r8
    bt	.L_vmsfs_flush_fat_8c
    mov.l	.L_vmsfs_flush_fat_dc,r11
.L_vmsfs_flush_fat_74:
    mov.l	@(12,r2),r1
    mov	r8,r5
    add	r1,r5
    mov	r10,r4
    mov.l	.L_vmsfs_flush_fat_e0,r6
    jsr	@r11
    nop
    add	#1,r8
    mov.l	@(28,r9),r2
    mov.l	@(16,r2),r1
    cmp/ge	r1,r8
    bf	.L_vmsfs_flush_fat_74
.L_vmsfs_flush_fat_8c:
    mov	#1,r8
    bra	.L_vmsfs_flush_fat_26
    nop
    .balign 32
.L_vmsfs_flush_fat_a0:
    tst	r8,r8
    bt	.L_vmsfs_flush_fat_ac
    mov.l	.L_vmsfs_flush_fat_e4,r1
    mov	r10,r4
    jsr	@r1
    nop
.L_vmsfs_flush_fat_ac:
    mov	#0,r0
.L_vmsfs_flush_fat_ae:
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
.L_vmsfs_flush_fat_c4:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_flush_fat_c6:
    .short	0xff40
.L_vmsfs_flush_fat_c8:
    .short	0xff01
    nop
.L_vmsfs_flush_fat_cc:
    .long	_vmsfsVolumes
.L_vmsfs_flush_fat_d0:
    .long	_vmsfs_write_fat
.L_vmsfs_flush_fat_d4:
    .long	VMS_REMAP_FAT
.L_vmsfs_flush_fat_d8:
    .long	VMS_DEVICE_CONFIG
.L_vmsfs_flush_fat_dc:
    .long	VMS_SET_CHAIN
.L_vmsfs_flush_fat_e0:
    .long	0x0000fffa
.L_vmsfs_flush_fat_e4:
    .long	_vmsfs_write_root
    .balign 32
    .size _vmsfs_flush_fat,.-_vmsfs_flush_fat

    .section .text._vmsfs_mediainfo_retry,"ax",@progbits
    .align 5
    .global _vmsfs_mediainfo_retry
    .type _vmsfs_mediainfo_retry,@function
_vmsfs_mediainfo_retry:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r12
    mov.l	.L_vmsfs_mediainfo_retry_e0,r1
    mov.l	@r1,r10
    mov.w	.L_vmsfs_mediainfo_retry_d8,r13
    mov.w	.L_vmsfs_mediainfo_retry_da,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.L_vmsfs_mediainfo_retry_e4,r1
    mov	r2,r9
    add	r1,r9
.L_vmsfs_mediainfo_retry_28:
    mov	r11,r4
    mov	r12,r5
    mov.l	.L_vmsfs_mediainfo_retry_e8,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.L_vmsfs_mediainfo_retry_52
    cmp/eq	r13,r8
    bt	.L_vmsfs_mediainfo_retry_a0
    mov.l	@(52,r9),r1
    add	#1,r1
    mov.l	r1,@(52,r9)
    add	#-1,r10
    mov	r10,r0
    cmp/eq	#-1,r0
    bf	.L_vmsfs_mediainfo_retry_28
    mov.l	.L_vmsfs_mediainfo_retry_e0,r1
    mov.l	@r1,r0
    cmp/eq	#-1,r0
    bt	.L_vmsfs_mediainfo_retry_28
.L_vmsfs_mediainfo_retry_52:
    mov.w	.L_vmsfs_mediainfo_retry_da,r1
    mul.l	r1,r11
    sts	macl,r3
    mov.l	.L_vmsfs_mediainfo_retry_e4,r1
    add	r1,r3
    mov.w	.L_vmsfs_mediainfo_retry_dc,r1
    mul.l	r1,r11
    sts	macl,r1
    mov.l	.L_vmsfs_mediainfo_retry_ec,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.L_vmsfs_mediainfo_retry_f0,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.w	.L_vmsfs_mediainfo_retry_de,r1
    cmp/eq	r1,r8
    bt	.L_vmsfs_mediainfo_retry_a0
    tst	r8,r8
    bf	.L_vmsfs_mediainfo_retry_c0
    mov	#0,r0
    bra	.L_vmsfs_mediainfo_retry_c2
    nop
    .balign 32
.L_vmsfs_mediainfo_retry_a0:
    mov.w	.L_vmsfs_mediainfo_retry_de,r0
    bra	.L_vmsfs_mediainfo_retry_c2
    nop
    .balign 32
.L_vmsfs_mediainfo_retry_c0:
    mov.l	.L_vmsfs_mediainfo_retry_f4,r0
.L_vmsfs_mediainfo_retry_c2:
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
.L_vmsfs_mediainfo_retry_d8:
    .short	0xff30
.L_vmsfs_mediainfo_retry_da:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_mediainfo_retry_dc:
    .short	0x0080
.L_vmsfs_mediainfo_retry_de:
    .short	0xff01
.L_vmsfs_mediainfo_retry_e0:
    .long	VMS_RETRY_COUNT
.L_vmsfs_mediainfo_retry_e4:
    .long	_vmsfsVolumes
.L_vmsfs_mediainfo_retry_e8:
    .long	_vmsfs_mediainfo
.L_vmsfs_mediainfo_retry_ec:
    .long	_buVmsCmd
.L_vmsfs_mediainfo_retry_f0:
    .long	_vmsfs_c_progress
.L_vmsfs_mediainfo_retry_f4:
    .long	0xffff0000
    .balign 32
    .size _vmsfs_mediainfo_retry,.-_vmsfs_mediainfo_retry

    .section .text._vmsfs_write_retry,"ax",@progbits
    .align 2
    .global _vmsfs_write_retry
    .type _vmsfs_write_retry,@function
_vmsfs_write_retry:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r11
    mov	r5,r13
    mov	r6,r12
    mov.l	.L_vmsfs_write_retry_124,r1
    mov.l	@r1,r9
    mov.w	.L_vmsfs_write_retry_118,r1
    mul.l	r1,r11
    sts	macl,r2
    mov.l	.L_vmsfs_write_retry_128,r1
    mov	r2,r10
    add	r1,r10
.L_vmsfs_write_retry_28:
    mov	r11,r4
    mov	r13,r5
    mov	r12,r6
    mov.l	.L_vmsfs_write_retry_12c,r1
    jsr	@r1
    nop
    mov	r0,r8
    tst	r8,r8
    bt	.L_vmsfs_write_retry_56
    mov.w	.L_vmsfs_write_retry_11a,r0
    cmp/eq	r0,r8
    bt	.L_vmsfs_write_retry_e0
    mov.l	@(52,r10),r1
    add	#1,r1
    mov.l	r1,@(52,r10)
    add	#-1,r9
    mov	r9,r0
    cmp/eq	#-1,r0
    bf	.L_vmsfs_write_retry_28
    mov.l	.L_vmsfs_write_retry_124,r1
    mov.l	@r1,r0
    cmp/eq	#-1,r0
    bt	.L_vmsfs_write_retry_28
.L_vmsfs_write_retry_56:
    mov.w	.L_vmsfs_write_retry_118,r1
    mul.l	r1,r11
    sts	macl,r3
    mov.l	.L_vmsfs_write_retry_128,r1
    add	r1,r3
    mov.w	.L_vmsfs_write_retry_11c,r1
    mul.l	r1,r11
    sts	macl,r1
    mov.l	.L_vmsfs_write_retry_130,r2
    add	r2,r1
    mov.l	@(8,r1),r5
    mov.l	@(48,r3),r1
    mov	r1,r6
    add	#1,r1
    mov.l	r1,@(48,r3)
    mov.l	@(52,r3),r7
    mov.l	.L_vmsfs_write_retry_134,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.w	.L_vmsfs_write_retry_11e,r1
    cmp/eq	r1,r8
    bt	.L_vmsfs_write_retry_c0
    cmp/gt	r1,r8
    bt	.L_vmsfs_write_retry_a0
    add	#-63,r1
    cmp/eq	r1,r8
    bt	.L_vmsfs_write_retry_e0
    bra	.L_vmsfs_write_retry_100
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L_vmsfs_write_retry_a0:
    tst	r8,r8
    bf	.L_vmsfs_write_retry_100
    mov	#0,r0
    bra	.L_vmsfs_write_retry_102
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
.L_vmsfs_write_retry_c0:
    mov.w	.L_vmsfs_write_retry_11e,r0
    bra	.L_vmsfs_write_retry_102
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
.L_vmsfs_write_retry_e0:
    mov.w	.L_vmsfs_write_retry_120,r0
    bra	.L_vmsfs_write_retry_102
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
.L_vmsfs_write_retry_100:
    mov.l	.L_vmsfs_write_retry_138,r0
.L_vmsfs_write_retry_102:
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
.L_vmsfs_write_retry_118:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_write_retry_11a:
    .short	0xff30
.L_vmsfs_write_retry_11c:
    .short	0x0080
.L_vmsfs_write_retry_11e:
    .short	0xff40
.L_vmsfs_write_retry_120:
    .short	0xff01
    nop
.L_vmsfs_write_retry_124:
    .long	VMS_RETRY_COUNT
.L_vmsfs_write_retry_128:
    .long	_vmsfsVolumes
.L_vmsfs_write_retry_12c:
    .long	_vmsfs_write_block
.L_vmsfs_write_retry_130:
    .long	_buVmsCmd
.L_vmsfs_write_retry_134:
    .long	_vmsfs_c_progress
.L_vmsfs_write_retry_138:
    .long	0xffff0000
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .balign 32
#endif
    .size _vmsfs_write_retry,.-_vmsfs_write_retry

    .section .text._vmsfs_mediainfo,"ax",@progbits
    .align 5
    .global _vmsfs_mediainfo
    .type _vmsfs_mediainfo,@function
_vmsfs_mediainfo:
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
    mov	r5,r10
    mov.l	.L_vmsfs_mediainfo_22c,r1
    mov	r4,r0
    shll2	r0
    mov.l	@(r0,r1),r11
    mov.l	.L_vmsfs_mediainfo_230,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.L_vmsfs_mediainfo_234,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.b	@r8,r1
    tst	r1,r1
    bt	.L_vmsfs_mediainfo_3e
    mov.l	@r0,r0
    and	#2,r0
    tst	r0,r0
    bf	.L_vmsfs_mediainfo_42
.L_vmsfs_mediainfo_3e:
    bra	.L_vmsfs_mediainfo_200
    nop
.L_vmsfs_mediainfo_42:
    mov.l	.L_vmsfs_mediainfo_238,r1
    mov	r11,r4
    jsr	@r1
    nop
.L_vmsfs_mediainfo_4a:
    mov.l	.L_vmsfs_mediainfo_230,r13
    mov.l	.L_vmsfs_mediainfo_23c,r12
    mov.l	.L_vmsfs_mediainfo_240,r9
    bra	.L_vmsfs_mediainfo_64
    nop
    .balign 32
.L_vmsfs_mediainfo_60:
    jsr	@r9
    nop
.L_vmsfs_mediainfo_64:
    mov	r11,r4
    jsr	@r13
    nop
    mov	r11,r4
    mov	#2,r5
    mov	#0,r6
    jsr	@r12
    nop
    mov	r0,r8
    cmp/pz	r8
    bf	.L_vmsfs_mediainfo_60
    mov.l	.L_vmsfs_mediainfo_244,r12
    mov.l	.L_vmsfs_mediainfo_240,r9
    bra	.L_vmsfs_mediainfo_a4
    nop
    .balign 32
.L_vmsfs_mediainfo_a0:
    jsr	@r9
    nop
.L_vmsfs_mediainfo_a4:
    mov	r11,r4
    mov	r8,r5
    jsr	@r12
    nop
    tst	r0,r0
    bt	.L_vmsfs_mediainfo_a0
    mov.l	.L_vmsfs_mediainfo_230,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.L_vmsfs_mediainfo_248,r1
    mov	r11,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_mediainfo_e0
    mov.l	.L_vmsfs_mediainfo_240,r1
    jsr	@r1
    nop
    mov.w	.L_vmsfs_mediainfo_220,r0
    bra	.L_vmsfs_mediainfo_208
    nop
    .balign 32
.L_vmsfs_mediainfo_e0:
    mov.l	@(8,r8),r1
    mov	r1,r9
    add	#8,r9
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    cmp/eq	#8,r0
    bt	.L_vmsfs_mediainfo_100
    mov.w	.L_vmsfs_mediainfo_222,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_mediainfo_4a
    bra	.L_vmsfs_mediainfo_206
    nop
    nop
    nop
.L_vmsfs_mediainfo_100:
    mov.l	.L_vmsfs_mediainfo_24c,r8
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#0,r5
    jsr	@r1
    nop
    mov.l	r0,@r10
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#2,r5
    jsr	@r1
    nop
    mov.l	r0,@(4,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#4,r5
    jsr	@r1
    nop
    mov.l	r0,@(8,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#6,r5
    jsr	@r1
    nop
    mov.l	r0,@(12,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#8,r5
    jsr	@r1
    nop
    mov.l	r0,@(16,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#10,r5
    jsr	@r1
    nop
    mov.l	r0,@(20,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#12,r5
    jsr	@r1
    nop
    mov.l	r0,@(24,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#16,r5
    jsr	@r1
    nop
    mov.l	r0,@(28,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#18,r5
    jsr	@r1
    nop
    mov.l	r0,@(32,r10)
    mov.l	@r8,r1
    mov.l	@(12,r1),r1
    mov	r9,r4
    mov	#20,r5
    jsr	@r1
    nop
    mov.l	r0,@(52,r10)
    mov.w	.L_vmsfs_mediainfo_224,r1
    mov.l	r1,@(56,r10)
    mov	r9,r1
    add	#14,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	r1,@(36,r10)
    mov	r9,r1
    add	#15,r1
    mov.b	@r1,r1
    extu.b	r1,r1
    mov.l	r1,@(40,r10)
    mov.w	.L_vmsfs_mediainfo_226,r1
    mov.l	r1,@(44,r10)
    mov.l	.L_vmsfs_mediainfo_234,r1
    mov	r11,r4
    jsr	@r1
    nop
    mov.l	.L_vmsfs_mediainfo_250,r1
    mov	r14,r4
    mov	r0,r5
    jsr	@r1
    nop
    cmp/pz	r0
    bf	.L_vmsfs_mediainfo_200
    mov	r14,r1
    add	#6,r1
    mov.w	@r1,r5
    extu.w	r5,r5
    mov.l	r5,@(60,r10)
    mov	r10,r3
    add	#64,r3
    add	#-2,r1
    mov.w	@r1,r1
    extu.w	r1,r1
    mov.l	r1,@(0,r3)
    mov.w	.L_vmsfs_mediainfo_228,r4
    mov.l	.L_vmsfs_mediainfo_254,r7
    jsr	@r7
    nop
    sts	fpul,r6
    mov.l	r6,@(4,r3)
    mov	r1,r5
    jsr	@r7
    nop
    sts	fpul,r1
    mov.l	r1,@(8,r3)
    mov	#0,r0
    bra	.L_vmsfs_mediainfo_208
    nop
    .balign 32
.L_vmsfs_mediainfo_200:
    mov.l	.L_vmsfs_mediainfo_240,r1
    jsr	@r1
    nop
.L_vmsfs_mediainfo_206:
    mov.w	.L_vmsfs_mediainfo_22a,r0
.L_vmsfs_mediainfo_208:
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
.L_vmsfs_mediainfo_220:
    .short	0xff30
.L_vmsfs_mediainfo_222:
    .short	0x00fc
.L_vmsfs_mediainfo_224:
    .short	0x0080
.L_vmsfs_mediainfo_226:
    .short	0x01ff
.L_vmsfs_mediainfo_228:
    .short	0x0200
.L_vmsfs_mediainfo_22a:
    .short	0xff01
.L_vmsfs_mediainfo_22c:
    .long	VMS_DRIVES
.L_vmsfs_mediainfo_230:
    .long	_kdGetDevice
.L_vmsfs_mediainfo_234:
    .long	_kdGetDeviceInfo
.L_vmsfs_mediainfo_238:
    .long	KD_RECOGNIZE_CHANGED
.L_vmsfs_mediainfo_23c:
    .long	KD_SET_MEDIA_INFO
.L_vmsfs_mediainfo_240:
    .long	_vmsfb_sleep
.L_vmsfs_mediainfo_244:
    .long	KD_GET_STATUS
.L_vmsfs_mediainfo_248:
    .long	KD_IS_CHANGED
.L_vmsfs_mediainfo_24c:
    .long	VMS_DEVICE_CONFIG
.L_vmsfs_mediainfo_250:
    .long	_kdDevGetStorageInfo
.L_vmsfs_mediainfo_254:
    .long	___sdivsi3_i4
    .balign 32
    .size _vmsfs_mediainfo,.-_vmsfs_mediainfo

    .section .text._vmsfs_write_block,"ax",@progbits
    .align 5
    .global _vmsfs_write_block
    .type _vmsfs_write_block,@function
_vmsfs_write_block:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    add	#-28,r15
    mov	r15,r14
    mov.l	r4,@(8,r14)
    mov.l	r5,@(12,r14)
    mov	r6,r8
    mov.w	.L_vmsfs_write_block_1cc,r1
    mul.l	r1,r4
    sts	macl,r2
    mov.l	.L_vmsfs_write_block_1d4,r1
    add	r1,r2
    mov.l	r2,@(24,r14)
    mov.l	.L_vmsfs_write_block_1d8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_write_block_40
    mov.l	.L_vmsfs_write_block_1dc,r1
    jsr	@r1
    nop
    bra	.L_vmsfs_write_block_2a0
    nop
    .balign 32
.L_vmsfs_write_block_40:
    mov.l	.L_vmsfs_write_block_1e0,r1
    mov.l	@(8,r14),r0
    shll2	r0
    mov.l	@(r0,r1),r9
    mov.l	.L_vmsfs_write_block_1e4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r8,r13
    mov.l	@(24,r14),r2
    mov.l	@(28,r2),r1
    add	#64,r1
    mov.l	@(8,r1),r10
    mov	#0,r2
    mov.l	r2,@(16,r14)
    mov.l	r2,@(20,r14)
    mov.l	@(0,r1),r1
    cmp/ge	r1,r2
    bt	.L_vmsfs_write_block_13c
.L_vmsfs_write_block_66:
    mov	r9,r4
    mov.l	.L_vmsfs_write_block_1e8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_write_block_76
    bra	.L_vmsfs_write_block_1c6
    nop
.L_vmsfs_write_block_76:
    add	#-12,r15
    mov	r15,r2
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov.l	r13,@(4,r15)
    mov	r10,r1
    cmp/pz	r10
    bt	.L_vmsfs_write_block_88
    add	#3,r1
.L_vmsfs_write_block_88:
    shar	r1
    shar	r1
    mov.l	r1,@(8,r2)
    mov	r9,r4
    mov	#2,r5
    mov	#0,r6
    mov.l	@(20,r14),r7
    mov.l	.L_vmsfs_write_block_1ec,r2
    jsr	@r2
    nop
    mov	r0,r8
    add	#12,r15
    cmp/pz	r8
    bt	.L_vmsfs_write_block_c0
    mov.l	.L_vmsfs_write_block_1dc,r1
    jsr	@r1
    nop
    bra	.L_vmsfs_write_block_66
    nop
    .balign 32
.L_vmsfs_write_block_c0:
    mov.l	.L_vmsfs_write_block_1f0,r12
    mov.l	.L_vmsfs_write_block_1dc,r11
    bra	.L_vmsfs_write_block_e4
    nop
    .balign 32
.L_vmsfs_write_block_e0:
    jsr	@r11
    nop
.L_vmsfs_write_block_e4:
    mov	r9,r4
    mov	r8,r5
    jsr	@r12
    nop
    tst	r0,r0
    bt	.L_vmsfs_write_block_e0
    mov.l	.L_vmsfs_write_block_1e4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov	r9,r4
    mov.l	.L_vmsfs_write_block_1e8,r1
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_write_block_1c6
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    extu.b	r1,r0
    cmp/eq	#7,r0
    bt	.L_vmsfs_write_block_120
    mov.w	.L_vmsfs_write_block_1ce,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_write_block_66
    bra	.L_vmsfs_write_block_2a0
    nop
    nop
    nop
.L_vmsfs_write_block_120:
    add	r10,r13
    mov.l	@(16,r14),r2
    add	#1,r2
    mov.l	r2,@(16,r14)
    mov.l	@(20,r14),r1
    add	#1,r1
    mov.l	r1,@(20,r14)
    mov.l	@(24,r14),r2
    mov.l	@(28,r2),r1
    add	#64,r1
    mov.l	@(0,r1),r1
    mov.l	@(16,r14),r2
    cmp/ge	r1,r2
    bf	.L_vmsfs_write_block_66
.L_vmsfs_write_block_13c:
    mov.l	.L_vmsfs_write_block_1e8,r12
    mov.l	.L_vmsfs_write_block_1f4,r11
    mov.l	.L_vmsfs_write_block_1dc,r10
    bra	.L_vmsfs_write_block_164
    nop
    .balign 32
.L_vmsfs_write_block_160:
    jsr	@r10
    nop
.L_vmsfs_write_block_164:
    mov	r9,r4
    jsr	@r12
    nop
    tst	r0,r0
    bf	.L_vmsfs_write_block_1c6
    add	#-4,r15
    mov.l	@(12,r14),r1
    mov.l	r1,@r15
    mov	r9,r4
    mov	#2,r5
    mov	#0,r6
    mov.l	@(20,r14),r7
    jsr	@r11
    nop
    mov	r0,r8
    add	#4,r15
    cmp/pz	r8
    bf	.L_vmsfs_write_block_160
    mov.l	.L_vmsfs_write_block_1f0,r11
    mov.l	.L_vmsfs_write_block_1dc,r10
    bra	.L_vmsfs_write_block_1a4
    nop
    .balign 32
.L_vmsfs_write_block_1a0:
    jsr	@r10
    nop
.L_vmsfs_write_block_1a4:
    mov	r9,r4
    mov	r8,r5
    jsr	@r11
    nop
    tst	r0,r0
    bt	.L_vmsfs_write_block_1a0
    mov.l	.L_vmsfs_write_block_1e4,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.L_vmsfs_write_block_1e8,r1
    mov	r9,r4
    jsr	@r1
    nop
    tst	r0,r0
    bt	.L_vmsfs_write_block_200
.L_vmsfs_write_block_1c6:
    mov.w	.L_vmsfs_write_block_1d0,r0
    bra	.L_vmsfs_write_block_2a2
    nop
.L_vmsfs_write_block_1cc:
    .short	VMS_VOLUME_SIZE
.L_vmsfs_write_block_1ce:
    .short	0x00fc
.L_vmsfs_write_block_1d0:
    .short	0xff30
    nop
.L_vmsfs_write_block_1d4:
    .long	_vmsfsVolumes
.L_vmsfs_write_block_1d8:
    .long	_vmsfs_checkmedia
.L_vmsfs_write_block_1dc:
    .long	_vmsfb_sleep
.L_vmsfs_write_block_1e0:
    .long	VMS_DRIVES
.L_vmsfs_write_block_1e4:
    .long	_kdGetDevice
.L_vmsfs_write_block_1e8:
    .long	KD_IS_CHANGED
.L_vmsfs_write_block_1ec:
    .long	KD_WRITE_BLOCK
.L_vmsfs_write_block_1f0:
    .long	KD_GET_STATUS
.L_vmsfs_write_block_1f4:
    .long	_kdSetGetLastError
    nop
    .balign 32
.L_vmsfs_write_block_200:
    mov.l	.L_vmsfs_write_block_2c4,r1
    mov.l	@r1,r1
    tst	r1,r1
    bt	.L_vmsfs_write_block_21a
    mov	r14,r7
    add	#4,r7
    mov.l	@(8,r14),r4
    mov.l	@(12,r14),r5
    mov	r14,r6
    jsr	@r1
    nop
    tst	r0,r0
    bf	.L_vmsfs_write_block_226
.L_vmsfs_write_block_21a:
    mov	r8,r1
    add	#4,r1
    mov.b	@r1,r1
    mov.b	r1,@r14
    mov.l	@(12,r8),r1
    mov.l	r1,@(4,r14)
.L_vmsfs_write_block_226:
    mov.b	@r14,r1
    extu.b	r1,r0
    mov.w	.L_vmsfs_write_block_2ba,r1
    cmp/eq	r1,r0
    bt	.L_vmsfs_write_block_280
    cmp/gt	r1,r0
    bt	.L_vmsfs_write_block_240
    cmp/eq	#7,r0
    bt	.L_vmsfs_write_block_260
    bra	.L_vmsfs_write_block_2a0
    nop
    nop
    nop
.L_vmsfs_write_block_240:
    mov.w	.L_vmsfs_write_block_2bc,r1
    cmp/eq	r1,r0
    bf	.L_vmsfs_write_block_24a
    bra	.L_vmsfs_write_block_13c
    nop
.L_vmsfs_write_block_24a:
    bra	.L_vmsfs_write_block_2a0
    nop
    .balign 32
.L_vmsfs_write_block_260:
    mov	#0,r0
    bra	.L_vmsfs_write_block_2a2
    nop
    .balign 32
.L_vmsfs_write_block_280:
    mov.w	.L_vmsfs_write_block_2be,r0
    bra	.L_vmsfs_write_block_2a2
    nop
    .balign 32
.L_vmsfs_write_block_2a0:
    mov.w	.L_vmsfs_write_block_2c0,r0
.L_vmsfs_write_block_2a2:
    add	#28,r14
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
.L_vmsfs_write_block_2ba:
    .short	0x00fb
.L_vmsfs_write_block_2bc:
    .short	0x00fc
.L_vmsfs_write_block_2be:
    .short	0xff40
.L_vmsfs_write_block_2c0:
    .short	0xff01
    nop
.L_vmsfs_write_block_2c4:
    .long	VMS_WRITE_BUFFER
    .balign 32
    .size _vmsfs_write_block,.-_vmsfs_write_block

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text._vmsfs_set_media,"ax",@progbits
    .align 5
    .global _vmsfs_set_media
    .type _vmsfs_set_media,@function
_vmsfs_set_media:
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
    mov	r5,r9
    mov.l	.L_vmsfs_set_media_e0,r1
    mov.l	@r1,r8
    mov.l	.L_vmsfs_set_media_e4,r13
    mov.w	.L_vmsfs_set_media_d8,r12
    mov	r1,r11
.L_vmsfs_set_media_20:
    mov	r10,r4
    mov	r9,r5
    jsr	@r13
    nop
    mov	r0,r2
    tst	r2,r2
    bt	.L_vmsfs_set_media_40
    cmp/eq	r12,r2
    bt	.L_vmsfs_set_media_a0
    add	#-1,r8
    mov	r8,r0
    cmp/eq	#-1,r0
    bf	.L_vmsfs_set_media_20
    mov.l	@r11,r0
    cmp/eq	#-1,r0
    bt	.L_vmsfs_set_media_20
.L_vmsfs_set_media_40:
    mov.w	.L_vmsfs_set_media_da,r1
    cmp/eq	r1,r2
    bt	.L_vmsfs_set_media_80
    cmp/gt	r1,r2
    bt	.L_vmsfs_set_media_60
    add	#-33,r1
    cmp/eq	r1,r2
    bt	.L_vmsfs_set_media_a0
    bra	.L_vmsfs_set_media_c0
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L_vmsfs_set_media_60:
    tst	r2,r2
    bf	.L_vmsfs_set_media_c0
    mov	#0,r0
    bra	.L_vmsfs_set_media_c2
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
.L_vmsfs_set_media_80:
    mov.w	.L_vmsfs_set_media_da,r0
    bra	.L_vmsfs_set_media_c2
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
.L_vmsfs_set_media_a0:
    mov.w	.L_vmsfs_set_media_dc,r0
    bra	.L_vmsfs_set_media_c2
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
.L_vmsfs_set_media_c0:
    mov.l	.L_vmsfs_set_media_e8,r0
.L_vmsfs_set_media_c2:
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
.L_vmsfs_set_media_d8:
    .short	0xff30
.L_vmsfs_set_media_da:
    .short	0xff22
.L_vmsfs_set_media_dc:
    .short	0xff01
    nop
.L_vmsfs_set_media_e0:
    .long	VMS_RETRY_COUNT
.L_vmsfs_set_media_e4:
    .long	FUN_8c207800
.L_vmsfs_set_media_e8:
    .long	0xffff0000
    .balign 32
    .size _vmsfs_set_media,.-_vmsfs_set_media

    .section .text._vmsfs_restore,"ax",@progbits
    .align 5
    .global _vmsfs_restore
    .type _vmsfs_restore,@function
_vmsfs_restore:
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
    mov	r5,r9
    mov.l	.L_vmsfs_restore_9c,r1
    mov.l	@r1,r8
    mov.l	.L_vmsfs_restore_a0,r13
    mov.w	.L_vmsfs_restore_98,r12
    mov	r1,r11
.L_vmsfs_restore_20:
    mov	r10,r4
    mov	r9,r5
    jsr	@r13
    nop
    mov	r0,r2
    tst	r2,r2
    bt	.L_vmsfs_restore_40
    cmp/eq	r12,r2
    bt	.L_vmsfs_restore_60
    add	#-1,r8
    mov	r8,r0
    cmp/eq	#-1,r0
    bf	.L_vmsfs_restore_20
    mov.l	@r11,r0
    cmp/eq	#-1,r0
    bt	.L_vmsfs_restore_20
.L_vmsfs_restore_40:
    mov.w	.L_vmsfs_restore_9a,r1
    cmp/eq	r1,r2
    bt	.L_vmsfs_restore_60
    tst	r2,r2
    bf	.L_vmsfs_restore_80
    mov	#0,r0
    bra	.L_vmsfs_restore_82
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.L_vmsfs_restore_60:
    mov.w	.L_vmsfs_restore_9a,r0
    bra	.L_vmsfs_restore_82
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
.L_vmsfs_restore_80:
    mov.l	.L_vmsfs_restore_a4,r0
.L_vmsfs_restore_82:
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
.L_vmsfs_restore_98:
    .short	0xff30
.L_vmsfs_restore_9a:
    .short	0xff01
.L_vmsfs_restore_9c:
    .long	VMS_RETRY_COUNT
.L_vmsfs_restore_a0:
    .long	FUN_8c2079e0
.L_vmsfs_restore_a4:
    .long	0xffff0000
    .balign 32
    .size _vmsfs_restore,.-_vmsfs_restore

    .section .text._vmsfs_preserve,"ax",@progbits
    .align 3
    .global _vmsfs_preserve
    .type _vmsfs_preserve,@function
_vmsfs_preserve:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r11,@-r15
    mov.l	r12,@-r15
    mov.l	r13,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r12
    mov	r5,r11
    mov	r6,r10
    mov	r7,r9
    mov.l	.L_vmsfs_preserve_9c,r1
    mov.l	@r1,r8
    mov	r1,r13
.L_vmsfs_preserve_20:
    mov	r12,r4
    mov	r11,r5
    mov	r10,r6
    mov	r9,r7
    mov.l	.L_vmsfs_preserve_a0,r1
    jsr	@r1
    nop
    mov	r0,r2
    tst	r2,r2
    bt	.L_vmsfs_preserve_48
    mov.w	.L_vmsfs_preserve_98,r0
    cmp/eq	r0,r2
    bt	.L_vmsfs_preserve_60
    add	#-1,r8
    mov	r8,r0
    cmp/eq	#-1,r0
    bf	.L_vmsfs_preserve_20
    mov.l	@r13,r0
    cmp/eq	#-1,r0
    bt	.L_vmsfs_preserve_20
.L_vmsfs_preserve_48:
    mov.w	.L_vmsfs_preserve_9a,r1
    cmp/eq	r1,r2
    bt	.L_vmsfs_preserve_60
    tst	r2,r2
    bf	.L_vmsfs_preserve_80
    mov	#0,r0
    bra	.L_vmsfs_preserve_82
    nop
    nop
    nop
    nop
    nop
.L_vmsfs_preserve_60:
    mov.w	.L_vmsfs_preserve_9a,r0
    bra	.L_vmsfs_preserve_82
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
.L_vmsfs_preserve_80:
    mov.l	.L_vmsfs_preserve_a4,r0
.L_vmsfs_preserve_82:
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
.L_vmsfs_preserve_98:
    .short	0xff30
.L_vmsfs_preserve_9a:
    .short	0xff01
.L_vmsfs_preserve_9c:
    .long	VMS_RETRY_COUNT
.L_vmsfs_preserve_a0:
    .long	FUN_8c207ba0
.L_vmsfs_preserve_a4:
    .long	0xffff0000
    .size _vmsfs_preserve,.-_vmsfs_preserve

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
    .long	VMS_DRIVES
.LFUN_8c207800_1ac:
    .long	_kdGetDevice
.LFUN_8c207800_1b0:
    .long	_kdGetDeviceInfo
.LFUN_8c207800_1b4:
    .long	KD_RECOGNIZE_CHANGED
.LFUN_8c207800_1b8:
    .long	FUN_8c2077a0
.LFUN_8c207800_1bc:
    .long	_vmsfb_sleep
.LFUN_8c207800_1c0:
    .long	KD_GET_STATUS
.LFUN_8c207800_1c4:
    .long	KD_IS_CHANGED
.LFUN_8c207800_1c8:
    .long	0xffff0000
    .balign 32
    .size FUN_8c207800,.-FUN_8c207800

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
    .long	VMS_DRIVES
.LFUN_8c2079e0_18c:
    .long	_kdGetDevice
.LFUN_8c2079e0_190:
    .long	_kdGetDeviceInfo
.LFUN_8c2079e0_194:
    .long	KD_RECOGNIZE_CHANGED
.LFUN_8c2079e0_198:
    .long	FUN_8c2077a0
.LFUN_8c2079e0_19c:
    .long	_vmsfb_sleep
.LFUN_8c2079e0_1a0:
    .long	KD_GET_STATUS
.LFUN_8c2079e0_1a4:
    .long	KD_IS_CHANGED
.LFUN_8c2079e0_1a8:
    .long	0xffff0000
    .balign 32
    .size FUN_8c2079e0,.-FUN_8c2079e0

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
    .long	VMS_DRIVES
.LFUN_8c207ba0_1ec:
    .long	_kdGetDevice
.LFUN_8c207ba0_1f0:
    .long	_kdGetDeviceInfo
.LFUN_8c207ba0_1f4:
    .long	KD_RECOGNIZE_CHANGED
.LFUN_8c207ba0_1f8:
    .long	FUN_8c2077a0
.LFUN_8c207ba0_1fc:
    .long	_vmsfb_sleep
.LFUN_8c207ba0_200:
    .long	KD_GET_STATUS
.LFUN_8c207ba0_204:
    .long	KD_IS_CHANGED
.LFUN_8c207ba0_208:
    .long	0xffff0000
    .balign 32, 0
    .size FUN_8c207ba0,.-FUN_8c207ba0

    .section .text.FUN_8c207dc0,"ax",@progbits
    .align 5
    .global FUN_8c207dc0
    .type FUN_8c207dc0,@function
FUN_8c207dc0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207dc0_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207dc0_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207dc0_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207dc0_22
    mov.l	.LFUN_8c207dc0_3c,r1
    jsr	@r1
    nop
.LFUN_8c207dc0_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207dc0_30:
    .short	0x10e8
    nop
.LFUN_8c207dc0_34:
    .long	FUN_8c208200
.LFUN_8c207dc0_38:
    .long	VMS_DEVICE_PORTS
.LFUN_8c207dc0_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c207dc0,.-FUN_8c207dc0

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
    .long	VMS_DEVICE_TABLE
.LFUN_8c207e00_8c:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c207e00_90:
    .long	VMS_DRIVES+32
.LFUN_8c207e00_94:
    .long	FUN_8c208280
.LFUN_8c207e00_98:
    .long	_kdSetCallback
.LFUN_8c207e00_9c:
    .long	VMS_DEVICE_PORTS
.LFUN_8c207e00_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207e00,.-FUN_8c207e00

    .section .text.FUN_8c207ec0,"ax",@progbits
    .align 5
    .global FUN_8c207ec0
    .type FUN_8c207ec0,@function
FUN_8c207ec0:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c207ec0_34,r1
    jsr	@r1
    nop
    mov	r0,r8
    mov.l	.LFUN_8c207ec0_38,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207ec0_30,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207ec0_22
    mov.l	.LFUN_8c207ec0_3c,r1
    jsr	@r1
    nop
.LFUN_8c207ec0_22:
    mov	r8,r0
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207ec0_30:
    .short	0x10e8
    nop
.LFUN_8c207ec0_34:
    .long	VMS_DEVICE_DONE
.LFUN_8c207ec0_38:
    .long	VMS_DEVICE_PORTS
.LFUN_8c207ec0_3c:
    .long	FUN_8c1f25a0
    .size FUN_8c207ec0,.-FUN_8c207ec0

    .section .text.FUN_8c207f00,"ax",@progbits
    .align 5
    .global FUN_8c207f00
    .type FUN_8c207f00,@function
FUN_8c207f00:
    mov.l	r8,@-r15
    mov.l	r9,@-r15
    mov.l	r10,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov	r4,r9
    mov	r6,r10
    mov.l	.LFUN_8c207f00_88,r1
    mov.l	@r1,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bf	.LFUN_8c207f00_40
    mov.l	.LFUN_8c207f00_8c,r1
    mov.l	.LFUN_8c207f00_90,r4
    jsr	@r1
    nop
    mov	#-2,r0
    bra	.LFUN_8c207f00_76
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
.LFUN_8c207f00_40:
    mov.l	.LFUN_8c207f00_94,r1
    mov	r9,r4
    jsr	@r1
    nop
    mov	r0,r8
    cmp/pl	r8
    bf	.LFUN_8c207f00_5a
    mov.l	.LFUN_8c207f00_98,r1
    mov	r9,r4
    mov	r10,r5
    mov	r8,r6
    jsr	@r1
    nop
.LFUN_8c207f00_5a:
    mov.l	.LFUN_8c207f00_88,r1
    mov.l	@r1,r2
    mov	#0,r1
    mov.b	r1,@r2
    mov.l	.LFUN_8c207f00_9c,r1
    mov.l	@r1,r1
    mov.w	.LFUN_8c207f00_86,r0
    mov.l	@(r0,r1),r1
    tst	r1,r1
    bt	.LFUN_8c207f00_74
    mov.l	.LFUN_8c207f00_a0,r1
    jsr	@r1
    nop
.LFUN_8c207f00_74:
    mov	r8,r0
.LFUN_8c207f00_76:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r10
    mov.l	@r15+,r9
    mov.l	@r15+,r8
    rts
    nop
.LFUN_8c207f00_86:
    .short	0x10e8
.LFUN_8c207f00_88:
    .long	VMS_DEVICE_TABLE
.LFUN_8c207f00_8c:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c207f00_90:
    .long	VMS_DRIVES+32
.LFUN_8c207f00_94:
    .long	FUN_8c208340
.LFUN_8c207f00_98:
    .long	_kdSetCallback
.LFUN_8c207f00_9c:
    .long	VMS_DEVICE_PORTS
.LFUN_8c207f00_a0:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207f00,.-FUN_8c207f00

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
    .long	VMS_DEVICE_PORTS
.LFUN_8c207fc0_44:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c207fc0,.-FUN_8c207fc0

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
    .long	VMS_DEVICE_TABLE
.LFUN_8c208020_94:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208020_98:
    .long	VMS_DRIVES+32
.LFUN_8c208020_9c:
    .long	FUN_8c208400
.LFUN_8c208020_a0:
    .long	_kdSetCallback
.LFUN_8c208020_a4:
    .long	VMS_DEVICE_PORTS
.LFUN_8c208020_a8:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c208020,.-FUN_8c208020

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
    .long	VMS_DEVICE_PORTS
.LFUN_8c2080e0_48:
    .long	FUN_8c1f25a0
    .balign 32
    .size FUN_8c2080e0,.-FUN_8c2080e0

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
    .long	VMS_DEVICE_TABLE
.LFUN_8c208140_98:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208140_9c:
    .long	VMS_DRIVES+32
.LFUN_8c208140_a0:
    .long	FUN_8c2084c0
.LFUN_8c208140_a4:
    .long	_kdSetCallback
.LFUN_8c208140_a8:
    .long	VMS_DEVICE_PORTS
.LFUN_8c208140_ac:
    .long	FUN_8c1f25a0
    .balign 32, 0
    .size FUN_8c208140,.-FUN_8c208140

    .section .text.FUN_8c208200,"ax",@progbits
    .align 5
    .global FUN_8c208200
    .type FUN_8c208200,@function
FUN_8c208200:
    mov.l	r8,@-r15
    mov.l	r14,@-r15
    sts.l	pr,@-r15
    mov	r15,r14
    mov.l	.LFUN_8c208200_58,r8
    mov.l	@r8,r1
    tas.b	@r1
    movt	r1
    tst	r1,r1
    bt	.LFUN_8c208200_40
    mov.l	.LFUN_8c208200_5c,r1
    jsr	@r1
    nop
    mov.l	@r8,r2
    mov	#0,r1
    mov.b	r1,@r2
    bra	.LFUN_8c208200_4a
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
    nop
.LFUN_8c208200_40:
    mov.l	.LFUN_8c208200_60,r1
    mov.l	.LFUN_8c208200_64,r4
    jsr	@r1
    nop
    mov	#-2,r0
.LFUN_8c208200_4a:
    mov	r14,r15
    lds.l	@r15+,pr
    mov.l	@r15+,r14
    mov.l	@r15+,r8
    rts
    nop
    nop
.LFUN_8c208200_58:
    .long	VMS_DEVICE_TABLE
.LFUN_8c208200_5c:
    .long	FUN_8c208280
.LFUN_8c208200_60:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208200_64:
    .long	VMS_DRIVES+72
    .balign 32
    .size FUN_8c208200,.-FUN_8c208200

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
    .long	VMS_DEVICE_TABLE
.LFUN_8c208380_5c:
    .long	FUN_8c208400
.LFUN_8c208380_60:
    .long	VMS_DEVICE_REQUEST
.LFUN_8c208380_64:
    .long	VMS_DRIVES+72
    .balign 32
    .size FUN_8c208380,.-FUN_8c208380
#endif

#endif
