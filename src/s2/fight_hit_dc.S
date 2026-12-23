    .text
    .align 2
.Lepsilon:
    .float 0.01
.Lthreshold:
    .float 0.05
.Llow_height:
    .float 0.4
.Lhigh_height:
    .float 0.65
.Lthreshold_sq:
    .float 0.0025

    .macro swap_actors
    mov r14,r0
    mov r13,r14
    mov r0,r13
    .endm

    .type vfClGetBonePos,@function
vfClGetBonePos:
    tst r4,r4
    bt .Lbone_status
    swap_actors
.Lbone_status:
    mov.w .Lhit_state,r0
    mov.l @(r0,r14),r5
    mov.l @(r0,r13),r6
    mov.w .Lmove_type,r0
    mov.b @(r0,r13),r7
    mov #0,r1
    mov.w .Lexcluded,r0
    mov.l r1,@(r0,r14)
    mov.w .Lattack,r0
    tst r0,r6
    bt .Lbone_end
    mov #2,r0
    tst r0,r6
    bf .Lbone_end
    mov.w .Lcrouch,r0
    tst r0,r5
    bt .Lbone_check
    mov r7,r0
    cmp/eq #4,r0
    bt .Lbone_check
    mov.w .Lground,r0
    fmov @(r0,r14),fr7
    mov.l .Llow,r1
    fmov @r1,fr8
    bra .Lsample_bones
    fadd fr7,fr8
.Lhit_state:
    .short 0x32c
.Lmove_type:
    .short 0x2a9
.Lexcluded:
    .short 0x798
.Lattack:
    .short 0x100
.Lcrouch:
    .short 0x4000
.Lground:
    .short 0x408
    .align 2
.Llow:
    .long .Llow_height

.Lbone_check:
    mov.l .Lheld,r0
    tst r0,r5
    bt .Lbone_type
    mov r7,r0
    cmp/eq #4,r0
    bf/s .Lsave_bones
    mov #-1,r7
.Lbone_type:
    mov r7,r0
    cmp/eq #4,r0
    bt/s .Lsave_bones
    mov #-1,r7
    mov.w .Lis_crouching,r0
    tst r0,r5
    bf .Lbone_end
    mov r7,r0
    cmp/eq #6,r0
    bt .Lair
    cmp/eq #5,r0
    bt .Ltest_airborne
    cmp/eq #2,r0
    bf .Lbone_end
.Ltest_airborne:
    mov.w .Lairborne,r0
    tst r0,r5
    bf/s .Lsave_bones
    mov #-1,r7
    bra .Lbone_end
    nop
.Lis_crouching:
    .short 0x4000
.Lairborne:
    .short 0x1000
    .align 2
.Lheld:
    .long 0x1c000

.Lair:
    mov.w .Lcurrent_y,r0
    fmov @(r0,r14),fr0
    mov.w .Lprevious_y,r0
    fmov @(r0,r14),fr1
    fcmp/gt fr1,fr0
    bt/s .Lsave_bones
    mov #-1,r7
    mov.w .Lfloor,r0
    fmov @(r0,r14),fr7
    mov.l .Lhigh,r1
    fmov @r1,fr8
    fadd fr7,fr8
.Lsample_bones:
    mov #0,r7
    mov.l r11,@-r15
    mov.l r10,@-r15
    mov.l r9,@-r15
    mov.l r8,@-r15
    sts.l pr,@-r15
    add #-12,r15
    mov r15,r8
    mov #20,r0
    mov.l @(r0,r14),r9
    mov.w .Lshape_list,r0
    mov.l @(r0,r14),r10
    add #16,r10
    mov #10,r11
.Lsample:
    mov.l .Lbone_position,r0
    mov r9,r4
    mov.b @r10,r5
    jsr @r0
    mov r8,r6
    mov #4,r0
    fmov @(r0,r8),fr7
    fcmp/gt fr7,fr8
    bf .Lsample_next
    mov #2,r0
    mov.w @(r0,r10),r1
    extu.w r1,r1
    or r1,r7
.Lsample_next:
    dt r11
    bf/s .Lsample
    add #20,r10
    add #12,r15
    lds.l @r15+,pr
    mov.l @r15+,r8
    mov.l @r15+,r9
    mov.l @r15+,r10
    mov.l @r15+,r11
.Lsave_bones:
    mov.w .Lexcluded_mask,r0
    mov.l r7,@(r0,r14)
.Lbone_end:
    tst r4,r4
    bt .Lbone_return
    swap_actors
.Lbone_return:
    rts
    nop
.Lcurrent_y:
    .short 0xf0
.Lprevious_y:
    .short 0x144
.Lfloor:
    .short 0x408
.Lshape_list:
    .short 0x9a8
.Lexcluded_mask:
    .short 0x798
.Lhigh:
    .long .Lhigh_height
.Lbone_position:
    .long _mtwkGetBonePosition__Q27shenmue2s2PQ37shenmue2s210MotionWorklPQ27shenmuet8Vector3T1Zf
    .size vfClGetBonePos, .-vfClGetBonePos

    .macro resolve_hit self, other
    mov r12,r4
    mov \self,r5
    jsr @r10
    mov \other,r6
    .endm

    .global _vfRob_ResolveHitClash__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc
    .type _vfRob_ResolveHitClash__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc,@function
_vfRob_ResolveHitClash__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc:
    mov.l r10,@-r15
    mov.l r11,@-r15
    mov.l r12,@-r15
    mov.l r13,@-r15
    mov.l r14,@-r15
    mov.l r9,@-r15
    mov.l r8,@-r15
    sts.l pr,@-r15
    mov r4,r12
    mov r5,r8
    mov r6,r9
    mov.l @(4,r12),r0
    shll2 r5
    shll2 r6
    mov.w .Lactors,r1
    add r1,r0
    mov.l @(r0,r5),r14
    mov.l @(r0,r6),r13
    bsr vfClGetBonePos
    mov #0,r4
    bsr vfClGetBonePos
    mov #1,r4
    mov.l .Lcheck_hit,r0
    mov r8,r4
    jsr @r0
    mov r9,r5
    mov.l r0,@-r15
    mov.l .Lcheck_hit,r1
    mov r9,r4
    jsr @r1
    mov r8,r5
    mov r0,r4
    mov.l @r15+,r3
    mov #0,r7
    tst r3,r3
    bt .Lno_first_hit
    tst r4,r4
    bf .Lclash
    bra .Lhit_result
    mov #2,r7
.Lactors:
    .short 0xec
    .align 2
.Lcheck_hit:
    .long vfClGetBoneStates

.Lclash:
    mov.w .Lmotion_flags,r0
    mov.l @(r0,r14),r1
    mov.l @(r0,r13),r2
    xor r2,r1
    mov.l .Lpriority_bit,r0
    tst r0,r1
    bf .Lpriority
    mov.w .Lstrength,r0
    mov.b @(r0,r14),r3
    mov.b @(r0,r13),r4
    cmp/gt r4,r3
    bt/s .Lhit_result
    mov #2,r7
    cmp/gt r3,r4
    bt/s .Lhit_result
    mov #1,r7
    mov.w .Lframe,r0
    mov.w @(r0,r14),r3
    mov.w @(r0,r13),r4
    cmp/gt r3,r4
    bt/s .Lhit_result
    mov #2,r7
    cmp/gt r4,r3
    bt/s .Lhit_result
    mov #1,r7
    bra .Lhit_result
    mov #3,r7
.Lmotion_flags:
    .short 0x2e8
.Lstrength:
    .short 0x2aa
.Lframe:
    .short 0x290
.Lpriority_bit:
    .long 0x8000

.Lpriority:
    mov.l .Lsecond_priority,r0
    tst r0,r2
    bt/s .Lhit_result
    mov #2,r7
    bra .Lhit_result
    mov #1,r7
.Lsecond_priority:
    .long 0x8000
.Lno_first_hit:
    tst r4,r4
    bt .Lhit_result
    bra .Lhit_result
    mov #1,r7
.Lhits:
    .long .Lno_hit, .Lsecond_hit, .Lfirst_hit, .Lboth_hit
.Lhit_result:
    mov #4,r0
    cmp/ge r0,r7
    bt .Lhit_result
    mov.l .Lhit_table,r0
    shll2 r7
    mov.l @(r0,r7),r1
    mov.l .Lresolve_hit,r10
    jmp @r1
    nop
    .align 2
.Lhit_table:
    .long .Lhits
.Lresolve_hit:
    .long _vfclApplyHitResolutionForSlots__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc

.Lboth_hit:
    resolve_hit r8,r9
    resolve_hit r9,r8
    bra .Lno_hit
    nop
.Lsecond_hit:
    resolve_hit r9,r8
    bra .Lno_hit
    nop
.Lfirst_hit:
    resolve_hit r8,r9
.Lno_hit:
    lds.l @r15+,pr
    mov.l @r15+,r8
    mov.l @r15+,r9
    mov.l @r15+,r14
    mov.l @r15+,r13
    mov.l @r15+,r12
    mov.l @r15+,r11
    rts
    mov.l @r15+,r10
    .size _vfRob_ResolveHitClash__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc, .-_vfRob_ResolveHitClash__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc

    .global _vfclPrepareContact__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc
    .type _vfclPrepareContact__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc,@function
_vfclPrepareContact__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc:
    mov.l r12,@-r15
    mov r4,r12
    mov.l @(4,r12),r7
    shll2 r5
    shll2 r6
    fmov fr15,@-r15
    fmov fr14,@-r15
    fmov fr13,@-r15
    fmov fr12,@-r15
    mov.l r14,@-r15
    mov.l r13,@-r15
    mov.l r11,@-r15
    mov.l r10,@-r15
    mov.l r9,@-r15
    mov.l r8,@-r15
    sts.l pr,@-r15
    mov.w .Lslots,r0
    add r7,r0
    mov.l @(r0,r5),r14
    mov.l @(r0,r6),r13
    mov.l r14,@(8,r12)
    bsr vfclSetContactCategory
    mov.l r13,@(12,r12)
    mov.l @(16,r12),r0
    tst #1,r0
    bf .Lcontact_end
    nop
    bsr vfclSetMoveMask
    mov #0,r4
    bsr vfclSetMoveMask
    mov #1,r4
    mov.l .Loverlap,r0
    mov r12,r4
    mov r14,r5
    jsr @r0
    mov r13,r6
    mov #48,r0
    fmov @(r0,r12),fr5
    mov #52,r0
    fmov @(r0,r12),fr6
    fldi0 fr7
    mov.w .Lhistory,r1
    add r14,r1
    fmov @r1+,fr0
    fmov @r1+,fr1
    fmov @r1+,fr2
    fmov @r1+,fr3
    fmov fr0,fr4
    fadd fr1,fr4
    fadd fr2,fr4
    fadd fr3,fr4
    fmov fr2,@-r1
    fmov fr1,@-r1
    fmov fr0,@-r1
    mova .Lsample_count,r0
    fmov @r0,fr1
    fdiv fr1,fr4
    mov.w .Laverage,r0
    fmov fr4,@(r0,r14)
    fadd fr5,fr6
    fadd fr3,fr6
    fcmp/eq fr7,fr6
    bt .Lcontact_end
    mov.l .Lslide,r0
    jsr @r0
    mov r12,r4
.Lcontact_end:
    lds.l @r15+,pr
    mov.l @r15+,r8
    mov.l @r15+,r9
    mov.l @r15+,r10
    mov.l @r15+,r11
    mov.l @r15+,r13
    mov.l @r15+,r14
    fmov @r15+,fr12
    fmov @r15+,fr13
    fmov @r15+,fr14
    fmov @r15+,fr15
    rts
    mov.l @r15+,r12
.Lslots:
    .short 0xec
.Lhistory:
    .short 0x850
.Laverage:
    .short 0x84c
    .align 2
.Loverlap:
    .long _vfclComputePenetrationAndOverlap__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixPQ37shenmue2s223FightActorRuntimePrefixT2
.Lslide:
    .long _vfclAdjustForSlideAndStick__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefix
.Lsample_count:
    .float 4
    .size _vfclPrepareContact__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc, .-_vfclPrepareContact__Q27shenmue2s2PQ37shenmue2s227FightCollisionRuntimePrefixUcUc

    .type vfclSetMoveMask,@function
vfclSetMoveMask:
    shll2 r4
    add r12,r4
    mov.l @(8,r4),r6
    mov #0,r7
    mov.w .Lactor_flags,r0
    mov.w .Lattacking,r1
    mov.l @(r0,r6),r2
    tst r1,r2
    bt .Lstore_move
    mov #2,r1
    tst r1,r2
    bt .Lstore_move
    mov.w .Lmove_id,r0
    mov.b @(r0,r6),r0
    cmp/eq #41,r0
    bt .Lstore_move
    mov.l .Lmove_masks,r1
    shll2 r0
    mov.l @(r0,r1),r7
.Lstore_move:
    mov #40,r0
    rts
    mov.l r7,@(r0,r4)
.Lactor_flags:
    .short 0x32c
.Lattacking:
    .short 0x100
.Lmove_id:
    .short 0x2a8
    .align 2
.Lmove_masks:
    .long __Q27shenmue2s2.fightMoveCategoryMasks
    .size vfclSetMoveMask, .-vfclSetMoveMask

    .macro restrict_mask actor, offset
    mov.l .Lmove_pair,r3
    mov.w @r3+,r0
    cmp/eq r0,\actor
    bt .Lrestrict\@
    mov.w @r3,r0
    cmp/eq r0,\actor
    bf .Ldone\@
.Lrestrict\@:
    mov.l @(\offset,r12),r0
    mov.w .Lrestricted_mask,r1
    and r1,r0
    mov.l r0,@(\offset,r12)
.Ldone\@:
    .endm

    .type vfclSetContactCategory,@function
vfclSetContactCategory:
    mov #0,r7
    mov.w .Lstate_offset,r0
    mov.l @(r0,r14),r5
    mov.l @(r0,r13),r4
    mov r5,r1
    and r4,r1
    mov.w .Lattack_flag,r0
    tst r0,r1
    bt .Lboth_flags
    mov.w .Lanimation,r0
    mov.w @(r0,r14),r1
    mov.w @(r0,r13),r2
    mov.l .Lexception_list,r3
.Lmotion_id:
    mov.w @r3+,r0
    cmp/eq #-1,r0
    bt .Lboth_flags
    cmp/eq r0,r1
    bt .Lexcept
    cmp/eq r0,r2
    bf .Lmotion_id
.Lexcept:
    mov #2,r0
    bra .Lcontact_flags
    or r0,r7
.Lstate_offset:
    .short 0x32c
.Lattack_flag:
    .short 0x100
.Lanimation:
    .short 0x42c
.Lexception_list:
    .long __Q27shenmue2s2.vfclContactAnimations + 4

.Lboth_flags:
    mov r5,r1
    or r4,r1
    mov.l .Lignore,r0
    and r0,r1
    cmp/eq r0,r1
    bf .Lcheck_role
    mov #1,r0
    bra .Lcontact_flags
    or r0,r7
    .align 2
.Lignore:
    .long 0xc0000
.Lcheck_role:
    mov #2,r0
    mov.b @(r0,r13),r1
    mov #1,r2
    cmp/eq r1,r2
    bt .Ltype_a
    mov.b @(r0,r14),r1
    cmp/eq r1,r2
    bt .Ltype_b
    mov #24,r0
    mov.l @(r0,r14),r1
    mov #69,r0
    mov.b @(r0,r1),r0
    cmp/eq #9,r0
    bt .Ltype_b
    mov r5,r1
    xor r4,r1
    mov.w .Lattacking_flag,r0
    tst r0,r1
    bt .Lboth_attack
    mov.w .Lcategory,r0
    mov.b @(r0,r14),r1
    mov.b @(r0,r13),r2
    mov #41,r0
    cmp/eq r0,r1
    bt .Lboth_attack
    cmp/eq r0,r2
    bt .Lboth_attack
    mov #2,r0
    bra .Lcontact_flags
    or r0,r7
.Lattacking_flag:
    .short 0x100
.Lcategory:
    .short 0x2a8

.Lboth_attack:
    mov r5,r1
    and r4,r1
    mov.w .Lattack_bit,r0
    tst r0,r1
    bt .Lcontact_flags
    mov #4,r0
    or r0,r7
.Lcontact_flags:
    mov r5,r3
    or r4,r3
    mov.w .Lcrouch_flag,r0
    tst r0,r3
    bt .Ldetermine_type
    mov #8,r0
    or r0,r7
.Ldetermine_type:
    mov #0,r6
    mov #5,r0
    tst r0,r7
    bf .Lpublish
    mov.l .Lheld_bit,r0
    tst r0,r3
    bf .Lhas_grab
    mov.w .Llinked,r0
    mov.b @(r0,r14),r1
    tst r1,r1
    bf .Ltype_a
    mov.b @(r0,r13),r1
    tst r1,r1
    bf .Ltype_b
    mov.w .Lactive_shapes,r0
    mov.l @(r0,r14),r1
    tst r1,r1
    bf .Ltype_a
    mov.l @(r0,r13),r1
    tst r1,r1
    bf .Ltype_b
    mov.w .Lstatus,r0
    mov.l @(r0,r14),r1
    mov.l @(r0,r13),r2
    mov.l .Lignore_bits,r0
    tst r0,r1
    bf .Ltype_a
    tst r0,r2
    bf .Ltype_b
    mov #2,r0
    tst r0,r7
    bt .Lpublish
    mov.w .Lattack_bit,r0
    tst r0,r5
    bt/s .Lpublish
    mov #4,r6
    mov.l .Lguard_flags,r1
    mov r4,r2
    and r1,r2
    cmp/eq r2,r1
    bt .Ltype_b
    mov.w .Lactive_motion,r0
    mov.l @(r0,r13),r1
    mov.l .Lguard_motion,r0
    tst r0,r1
    bf .Ltype_b
    bra .Lpublish
    mov #3,r6
.Lattack_bit:
    .short 0x100
.Lcrouch_flag:
    .short 0x4000
.Llinked:
    .short 0x7a1
.Lactive_shapes:
    .short 0x844
.Lstatus:
    .short 0x32c
.Lactive_motion:
    .short 0x33c
.Lheld_bit:
    .long 0x10000
.Lignore_bits:
    .long 0xc0000
.Lguard_flags:
    .long 0x10002000
.Lguard_motion:
    .long 0x200000

.Ltype_a:
    bra .Lpublish
    mov #1,r6
.Ltype_b:
    bra .Lpublish
    mov #2,r6

.Lhas_grab:
    tst r5,r0
    bt .Lgrab_b
    mov.l .Lgrab_priority_a,r0
    tst r5,r0
    bf .Ltype_a
    mov.l .Lgrab_allowed_a,r0
    tst r4,r0
    bt .Ltype_a
    mov.w .Lmotion_a,r0
    mov.l @(r0,r13),r1
    mov.w .Lgrab_mask_a,r0
    tst r1,r0
    bt .Ltype_a
    bra .Lpublish
    mov #5,r6
.Lmotion_a:
    .short 0x2e8
.Lgrab_mask_a:
    .short 0x1010
    .align 2
.Lgrab_priority_a:
    .long 0x8000
.Lgrab_allowed_a:
    .long 0x400000
.Lgrab_b:
    mov.l .Lgrab_priority_b,r0
    tst r4,r0
    bf .Ltype_b
    mov.l .Lgrab_allowed_b,r0
    tst r5,r0
    bt .Ltype_b
    mov.w .Lmotion_b,r0
    mov.l @(r0,r14),r1
    mov.w .Lgrab_mask_b,r0
    tst r0,r1
    bt .Ltype_b
    mov #6,r6
.Lpublish:
    mov.l r7,@(16,r12)
    mov.l r6,@(20,r12)
    shll2 r6
    shll2 r6
    mov.l .Lcontacts,r1
    add r6,r1
    mov.l @r1+,r2
    mov.l @r1+,r3
    fmov @r1+,fr0
    fmov @r1,fr1
    mov.l r2,@(24,r12)
    mov.l r3,@(28,r12)
    mov #32,r0
    fmov fr0,@(r0,r12)
    add #4,r0
    fmov fr1,@(r0,r12)
    mov.w .Lanim_id,r0
    mov.w @(r0,r14),r1
    mov.w @(r0,r13),r2
    restrict_mask r1,24
    restrict_mask r2,28
    rts
    nop
.Lmotion_b:
    .short 0x2e8
.Lgrab_mask_b:
    .short 0x1010
.Lanim_id:
    .short 0x42c
.Lrestricted_mask:
    .short 0x93ff
    .align 2
.Lgrab_priority_b:
    .long 0x8000
.Lgrab_allowed_b:
    .long 0x400000
.Lcontacts:
    .long __Q27shenmue2s2.vfclContactMasks
.Lmove_pair:
    .long __Q27shenmue2s2.vfclContactAnimations
    .size vfclSetContactCategory, .-vfclSetContactCategory

    .macro clear_hit offset
    mov.w \offset,r0
    not r7,r2
    mov.b @(r0,r14),r1
    and r2,r1
    mov.b r1,@(r0,r14)
    .endm

    .type vfClGetBoneStates,@function
vfClGetBoneStates:
    mov.l r14,@-r15
    mov.l r13,@-r15
    mov r4,r2
    mov r5,r3
    mov.l @(4,r12),r1
    shll2 r4
    shll2 r5
    add r1,r4
    add r1,r5
    mov.w .Lslot_offset,r0
    mov.l @(r0,r4),r14
    mov.l @(r0,r5),r13
    mov #1,r7
    shld r3,r7
    mov.w .Lmotion_state,r0
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.w .Lcheckable,r4
#else
    mov.l .Lcheckable,r4
#endif
    mov.l @(r0,r13),r1
    tst r1,r4
    bf .Lcheck_attack
    mov.w .Linvulnerable,r4
    tst r1,r4
    bf .Lclear_hit
    mov.l @(4,r13),r1
    mov.l .Linactive,r0
    tst r0,r1
    bf .Lclear_hit
.Lcheck_attack:
    mov.w .Lhit_flags,r0
    mov.w .Lcan_hit,r4
    mov.l @(r0,r14),r1
    tst r1,r4
    bt .Lclear_hit
    mov.l @(r0,r13),r1
    mov.l .Ldisabled,r0
    tst r0,r1
    bf .Lclear_hit
    mov.l .Lcheck_owner,r0
    tst r0,r1
    bt .Lcheck_repeat
    mov #36,r0
    mov.l @(r0,r13),r1
    tst r1,r1
    bt .Lclear_hit
    mov.w .Lhit_flags,r0
    mov.l @(r0,r1),r1
    mov.l .Linactive,r0
    tst r0,r1
    bt .Lcheck_repeat
.Lclear_hit:
    clear_hit .Lhit_slots
    bra .Lhit_end
    mov #0,r0
.Lslot_offset:
    .short 0xec
.Lmotion_state:
    .short 0x33c
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.Lcheckable:
    .short 0x4000
#endif
.Linvulnerable:
    .short 0x200
.Lhit_flags:
    .short 0x32c
.Lcan_hit:
    .short 0x100
.Lhit_slots:
    .short 0x7a0
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.Lcheckable:
    .long 0x204000
#endif
    .align 2
.Linactive:
    .long 0x40000
.Ldisabled:
    .long 0x840000
.Lcheck_owner:
    .long 0x80000

.Lcheck_repeat:
    mov.w .Lanimation_id,r0
    mov.w @(r0,r14),r2
    mov.w .Llast_animation,r0
    mov.w @(r0,r14),r1
    cmp/eq r1,r2
    bt .Lrepeat
    clear_hit .Lhit_history
.Lrepeat:
    mov.w .Lhit_history,r0
    mov.b @(r0,r14),r1
    tst r1,r7
    bf/s .Lhit_end
    mov #0,r0
    mov.w .Lstate,r0
    mov #2,r1
    mov.l @(r0,r14),r2
    tst r1,r2
    bf/s .Lhit_end
    mov #0,r0
    mov.l r7,@-r15
    mov #0,r6
    mov.w .Lmove,r0
    mov.l .Lmasks,r2
    mov.b @(r0,r14),r0
    shll2 r0
    mov.l @(r0,r2),r5
    mov.w .Lshapes,r0
    mov.l @(r0,r14),r4
    add #18,r4
    mov #0,r3
.Lsource_shape:
    mov.w @r4,r1
    extu.w r1,r1
    tst r5,r1
    bt .Lnext_source
    mov #0,r2
    mov.w .Lshapes,r0
    mov.l @(r0,r13),r7
    add #18,r7
.Ltarget_shape:
    mov.w .Loverlaps,r1
    add r13,r1
    mov r2,r0
    shll2 r0
    mov.l @(r0,r1),r1
    mov.w @r4,r0
    tst r0,r1
    bt/s .Lnext_target
    mov #10,r1
    mov.w @r7,r0
    extu.w r0,r0
    or r0,r6
.Lnext_target:
    add #1,r2
    cmp/ge r1,r2
    bf/s .Ltarget_shape
    add #20,r7
.Lnext_source:
    mov #10,r0
    add #1,r3
    cmp/ge r0,r3
    bf/s .Lsource_shape
    add #20,r4
    mov.l @r15+,r7
    mov.w .Lexcluded_shapes,r0
    mov.l @(r0,r13),r1
    mov.w .Lhit_shapes,r0
    not r1,r1
    and r1,r6
    mov.l r6,@(r0,r13)
    tst r6,r6
    bt/s .Lhit_end
    mov #0,r0
    mov.w .Lhit_history,r0
    mov.b @(r0,r14),r1
    or r7,r1
    mov.b r1,@(r0,r14)
    mov.w .Lsequence,r0
    mov.w .Lconfirmed,r4
    mov.l @(r0,r14),r3
    add r14,r4
    mov #2,r2
    tst r2,r3
    bt .Lpublish_hit
    mov.w .Lsource_slot,r0
    mov.w .Lsequence_slot,r1
    add r14,r0
    add r14,r1
    mov.b @r0,r0
    mov.w @r1,r1
    cmp/eq r0,r1
    bf .Lpublish_hit
    mov.l @r4,r0
    or r2,r0
    mov.l r0,@r4
.Lpublish_hit:
    mov.w .Lsource_slot,r0
    mov.b @(r0,r14),r1
    mov.w .Ltarget_slot,r0
    mov.b r1,@(r0,r13)
    mov #1,r0
.Lhit_end:
    mov.l @r15+,r13
    rts
    mov.l @r15+,r14
.Lanimation_id:
    .short 0x42c
.Llast_animation:
    .short 0x430
.Lhit_history:
    .short 0x7a0
.Lstate:
    .short 0x32c
.Lmove:
    .short 0x2a8
.Lshapes:
    .short 0x9a8
.Loverlaps:
    .short 0x81c
.Lexcluded_shapes:
    .short 0x798
.Lhit_shapes:
    .short 0x79c
.Lsequence:
    .short 0x928
.Lconfirmed:
    .short 0x92c
.Lsource_slot:
    .short 0x87f
.Lsequence_slot:
    .short 0x934
.Ltarget_slot:
    .short 0x882
.Lmasks:
    .long __Q27shenmue2s2.fightMoveCategoryMasks
    .size vfClGetBoneStates, .-vfClGetBoneStates
