#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_vm_dc.h"
#include "s1/task/vf_collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/vf_ground_effect_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/sond_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"
#include <mathf.h>

static uint32_t vfAdvanceMotionFrameEvent(FightingMotionWorkPrefix *actor, uint32_t bytes) {
    actor->u8.frameEventCursor += bytes;
    return 0;
}

static uint32_t vfReadFrameEventWord(uint32_t offset) {
    const SHEN_BYTE *const data = g_vfReactionDecodeCursor + offset;
    return ((uint32_t)(data[0])) | (((uint32_t)(data[1])) << 8U) | (((uint32_t)(data[2])) << 16U) |
        (((uint32_t)(data[3])) << 24U);
}

static int16_t vfReadFrameEventHalfword(uint32_t offset) {
    const SHEN_BYTE *const data = g_vfReactionDecodeCursor + offset;
    return ((int16_t)(((uint16_t)(data[0])) | (((uint16_t)(data[1])) << 8U)));
}

static float vfReadFrameEventFixed16(uint32_t offset) {
    const SHEN_BYTE *const data = g_vfReactionDecodeCursor + offset;
    const uint32_t value = (((uint32_t)(data[0])) << 24U) | (((uint32_t)(data[1])) << 16U) |
        (((uint32_t)(data[2])) << 8U) | ((uint32_t)(data[3]));
    return ((float)(((int32_t)(value)))) / 65536.f;
}

static uint32_t vfFrameEnd(FightingMotionWorkPrefix *actor) {
    uint32_t state;
    actor->reactionProgramCounter = actor->u8.frameEventCursor;
    if ((actor->u10.hitStateFlags2 & 0x100000U) != 0) {
        actor->u10.hitStateFlags2 &= ~0x100000U;
        actor->facingAngle ^= 0x8000U;
        actor->trackedContactAngle ^= 0x8000U;
    }
    state = actor->u10.hitStateFlags2;
    if ((actor->hitStateFlags & 0x80U) != 0)
        state |= 0x20U;
    if ((state & 0x80U) != 0 && (actor->moveFlags & 4U) == 0) {
        Vector3 delta;
        state &= ~0x80U;
        vfRotateRootTranslation(-((int16_t)(actor->facingAngle)), &actor->moveDelta, &delta);
        actor->u1.position.x = actor->u2.contactCurrentPosition.x - delta.x;
        actor->u1.position.z = actor->u2.contactCurrentPosition.z - delta.z;
    }
    actor->u10.hitStateFlags2 = state;
    if ((actor->moveFlags & 0x1000U) != 0) {
        actor->moveFlags &= ~0x1000U;
        actor->u10.hitStateFlags2 |= 1U;
    }
    return 1;
}

static uint32_t vfFrameToggleReactionFlag(FightingMotionWorkPrefix *actor) {
    actor->u10.hitStateFlags2 ^= 0x200000U;
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameResetState(FightingMotionWorkPrefix *actor) {
    actor->motion->motionFlags &= ~8U;
    actor->action = vfMakeAction(0x0d000000U);
    actor->hitStunFrames = 0;
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSetKnockbackVelocity(FightingMotionWorkPrefix *actor) {
    int32_t yaw;
    float sine;
    float cosine;
    float scale;
    float horizontal;
    float vertical;
    float verticalScale;
    VFMADataPrefix *const game = actor->game;
    FightingMotionWorkPrefix *const pair = actor->u32.pairedActor;
    yaw = vfReadFrameEventHalfword(4);
    if ((actor->moveFlags & 0x200000U) != 0)
        yaw = -yaw;
    yaw = -((int16_t)(((int16_t)(actor->facingAngle)) - yaw));
    sine = CalculateFixedSine(yaw);
    cosine = CalculateFixedCosine(yaw);
    scale = pair->knockbackStrength;
    horizontal = scale * vfReadFrameEventFixed16(8);
    vertical = vfReadFrameEventFixed16(12) * scale;
    actor->moveVelocity.x = sine * horizontal;
    actor->moveVelocity.z = -cosine * horizontal;
    verticalScale = pair->knockbackStrength;
    actor->moveVelocity.y = ((verticalScale * verticalScale) * game->knockbackGravityScale) * vertical;
    vfBeginKnockbackRootMotion(actor);
    return vfAdvanceMotionFrameEvent(actor, 16);
}

static uint32_t vfFrameSkip04(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSetReactionFlags(FightingMotionWorkPrefix *actor) {
    actor->u10.hitStateFlags2 |= vfReadFrameEventWord(4);
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameMaskReactionFlags(FightingMotionWorkPrefix *actor) {
    actor->u10.hitStateFlags2 &= vfReadFrameEventWord(4);
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameToggleReactionFlags(FightingMotionWorkPrefix *actor) {
    actor->u10.hitStateFlags2 ^= vfReadFrameEventWord(4);
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameApplyGuardImpact(FightingMotionWorkPrefix *actor) {
    if (actor->game->guardEffectTimer != 0) {
        const int8_t parameter = ((int8_t)(((uint8_t)(g_vfReactionDecodeCursor[3]))));
        const float multiplier = SHEN_FMA(0.049999997f, ((float)(actor->guardStat)), 1.f);
        const uint8_t damage = ((uint8_t)(((int32_t)(((float)(parameter)) * multiplier))));
        actor->guardImpactAccum = ((uint16_t)(actor->guardImpactAccum + (damage >> 1U)));
        vfHandleImpactSfxAndDefeat(actor, damage);
    }
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFramePlaySound(FightingMotionWorkPrefix *actor) {
    if (!CVWK_IsSlotActive(nullptr) && actor->game->voiceCodeIndex == -1) {
        uint32_t command;
        const int8_t index = ((int8_t)(((uint8_t)(g_vfReactionDecodeCursor[3]))));
        const uint32_t *const commands = kVfFrameSoundCommands[index];
        command = commands[actor->fightStyleIndex != 0];
        if (command)
            sondExecuteAICACommand(command, 0, 0);
    }
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSkip10(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 16);
}

static uint32_t vfFrameQueueRandomReaction(FightingMotionWorkPrefix *actor) {
    const uint16_t threshold = ((uint16_t)(vfReadFrameEventHalfword(4)));
    if (threshold != 0 && threshold >= ((uint16_t)(RandomInt())))
        return vfAdvanceMotionFrameEvent(actor, 8);
    actor->queuedReactionEvent = 31;
    actor->queuedReactionAnimation = ((uint16_t)(vfReadFrameEventHalfword(6)));
    return 1;
}

static uint32_t vfFrameSkip12(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSetReactionToggle(FightingMotionWorkPrefix *actor) {
    if (g_vfReactionDecodeCursor[3] == 0)
        actor->u10.hitStateFlags2 |= 0x08000000U;
    else
        actor->u10.hitStateFlags2 &= ~0x08000000U;
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSetCameraShake(FightingMotionWorkPrefix *actor) {
    if (actor->currentAnimationEndFrame == g_vfFrameEventTime) {
        float shake = vfReadFrameEventFixed16(4);
        if (actor->slotIndex == ((uint8_t)(actor->game->playerSlot)))
            shake *= actor->game->playerReactionCameraScale + 1.5f;
        CAME_SetShakeParameters(0.f, shake, .5f);
    }
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameIncrementGuardStat(FightingMotionWorkPrefix *actor) {
    if (actor->guardStat < 8)
        ++actor->guardStat;
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSkip16(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSkip17(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSkip18(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSetHitStun(FightingMotionWorkPrefix *actor) {
    actor->hitStunFrames = ((uint16_t)(vfReadFrameEventHalfword(4)));
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameResetReactionResume(FightingMotionWorkPrefix *actor) {
    if (actor->currentAnimationEndFrame == g_vfFrameEventTime)
        actor->reactionResumeProgramCounter = nullptr;
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSetReactionCounter(FightingMotionWorkPrefix *actor) {
    if (actor->currentAnimationEndFrame == g_vfFrameEventTime)
        actor->u23.u.reactionCounter = ((int8_t)(((uint8_t)(g_vfReactionDecodeCursor[3]))));
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSetFacingStep(FightingMotionWorkPrefix *actor) {
    actor->facingAngleStep = ((uint16_t)(vfReadFrameEventHalfword(4)));
    actor->u10.hitStateFlags2 |= 0x40U;
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameQueueGroundReaction(FightingMotionWorkPrefix *actor) {
    bool advance = g_vfReactionDecodeCursor[3] == 0;
    if ((actor->u12.groundContactFlags & 1U) != 0)
        advance = !advance;
    if (advance)
        return vfAdvanceMotionFrameEvent(actor, 8);
    actor->queuedReactionEvent = 31;
    actor->queuedReactionAnimation = ((uint16_t)(vfReadFrameEventHalfword(4)));
    return 1;
}

static uint32_t vfFrameSkip24(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameQueueContactAction(FightingMotionWorkPrefix *actor) {
    if ((actor->contactDecisionMask & vfReadFrameEventWord(4)) != 0 && !(actor->contactPoints[actor->targetSlotIndex] > vfReadFrameEventFixed16(12)))
        actor->nextAction = vfMakeAction(vfReadFrameEventWord(8));
    return vfAdvanceMotionFrameEvent(actor, 16);
}

static uint32_t vfFrameSkip26(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 12);
}

static uint32_t vfFrameSkip27(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 28);
}

static uint32_t vfFrameSkip28(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSetMotionFlags(FightingMotionWorkPrefix *actor) {
    actor->motionFlags |= vfReadFrameEventWord(4);
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameMaskMotionFlags(FightingMotionWorkPrefix *actor) {
    actor->motionFlags &= vfReadFrameEventWord(4);
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip31(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameExecuteSoundCommand(FightingMotionWorkPrefix *actor) {
    sondExecuteAICACommand(vfReadFrameEventWord(4), 0, 0);
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip33(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip34(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip35(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip36(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip37(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 12);
}

static uint32_t vfFrameSkip38(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip39(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 12);
}

static uint32_t vfFrameSkip40(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip41(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip42(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameSkip43(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSkip44(FightingMotionWorkPrefix *actor) {
    return vfAdvanceMotionFrameEvent(actor, 8);
}

static uint32_t vfFrameSpawnGroundImpact(FightingMotionWorkPrefix *actor) {
    const int8_t event = ((int8_t)(((uint8_t)(g_vfReactionDecodeCursor[3]))));
    vfSpawnGroundImpactEffect(((uint8_t)(event)), actor);
    return vfAdvanceMotionFrameEvent(actor, 4);
}

static uint32_t vfFrameMarkStageObjectHit(FightingMotionWorkPrefix *actor) {
    vfAdvanceMotionFrameEvent(actor, 4);
    vfMarkStageObjectHit(actor);
    return 0;
}

static uint32_t vfFrameDisableStageObject(FightingMotionWorkPrefix *actor) {
    vfAdvanceMotionFrameEvent(actor, 4);
    vfDisableHitStageObject(actor);
    return 0;
}

static uint32_t vfFrameThrowStageObject(FightingMotionWorkPrefix *actor) {
    vfAdvanceMotionFrameEvent(actor, 4);
    vfThrowHitStageObject(actor);
    return 0;
}

const VFFrameEventHandler g_vfFrameEventHandlers[49] = {vfFrameEnd, vfFrameToggleReactionFlag, vfFrameResetState, vfFrameSetKnockbackVelocity, vfFrameSkip04,
    vfFrameSetReactionFlags, vfFrameMaskReactionFlags, vfFrameToggleReactionFlags, vfFrameApplyGuardImpact, vfFramePlaySound, vfFrameSkip10,
    vfFrameQueueRandomReaction, vfFrameSkip12, vfFrameSetReactionToggle, vfFrameSetCameraShake, vfFrameIncrementGuardStat, vfFrameSkip16, vfFrameSkip17,
    vfFrameSkip18, vfFrameSetHitStun, vfFrameResetReactionResume, vfFrameSetReactionCounter, vfFrameSetFacingStep, vfFrameQueueGroundReaction, vfFrameSkip24,
    vfFrameQueueContactAction, vfFrameSkip26, vfFrameSkip27, vfFrameSkip28, vfFrameSetMotionFlags, vfFrameMaskMotionFlags, vfFrameSkip31,
    vfFrameExecuteSoundCommand, vfFrameSkip33, vfFrameSkip34, vfFrameSkip35, vfFrameSkip36, vfFrameSkip37, vfFrameSkip38, vfFrameSkip39, vfFrameSkip40,
    vfFrameSkip41, vfFrameSkip42, vfFrameSkip43, vfFrameSkip44, vfFrameSpawnGroundImpact, vfFrameMarkStageObjectHit, vfFrameDisableStageObject,
    vfFrameThrowStageObject};
static int16_t vfReadAnimationTableWord(const FightingMotionWorkPrefix *actor, uint32_t offset) {
    const SHEN_BYTE *const entry = actor->animationTable + offset;
    return ((int16_t)((((uint16_t)(entry[0])) << 8U) | ((uint16_t)(entry[1]))));
}

void vfStartQueuedAnimation7(FightingMotionWorkPrefix *actor) {
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 40)))));
    vfApplyHitReactionAndStartMotion(actor);
    actor->u9.queuedAction = actor->nextAction;
}

void vfStartQueuedAnimation8(FightingMotionWorkPrefix *actor) {
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 42)))));
    vfApplyHitReactionAndStartMotion(actor);
    actor->u9.queuedAction = actor->nextAction;
}

void vfActionNoOp(FightingMotionWorkPrefix * unused) {
}

void vfCopyActionToQueuedActionAndResetHitPhase(FightingMotionWorkPrefix *actor) {
    if (actor->u9.queuedAction.state != 13)
        actor->u7.u.hitPhase = 0;
    actor->u9.queuedAction = actor->nextAction;
}

void vfQueueStepAnimationIfDue(FightingMotionWorkPrefix *actor) {
    if (actor->currentAnimationEndFrame > ((uint16_t)(vfScaleFrames(actor->animationScale, 9))) || actor->nextAction.state != actor->u9.queuedAction.state) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 286)))));
        vfApplyHitReactionAndStartMotion(actor);
        actor->u9.queuedAction = actor->nextAction;
    }
}

void vfQueueKnockbackAnimationIfDue(FightingMotionWorkPrefix *actor) {
    if (actor->currentAnimationEndFrame > ((uint16_t)(vfScaleFrames(actor->animationScale, 9))) || actor->nextAction.state != actor->u9.queuedAction.state) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 290)))));
        vfApplyHitReactionAndStartMotion(actor);
        actor->u9.queuedAction = actor->nextAction;
    }
}

void vfQueueReactionEventFromEntryTable(FightingMotionWorkPrefix *actor) {
    const int16_t event = ((int16_t)(vfActionBits(actor->nextAction)));
    if (vfFindReactionEvent(actor, event))
        actor->queuedReactionEvent = ((uint16_t)(event));
}

void vfStartQueuedAnimation29(FightingMotionWorkPrefix *actor) {
    if (actor->nextAction.state != actor->u9.queuedAction.state) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 36)))));
        vfApplyHitReactionAndStartMotion(actor);
        actor->u9.queuedAction = actor->nextAction;
    }
}

void vfStartQueuedAnimation30(FightingMotionWorkPrefix *actor) {
    if (actor->nextAction.state != actor->u9.queuedAction.state) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 38)))));
        vfApplyHitReactionAndStartMotion(actor);
        actor->u9.queuedAction = actor->nextAction;
    }
}

void vfApplyCameraRelativeDodgeOrStep(FightingMotionWorkPrefix *actor) {
    uint32_t groundFlags;
    uint32_t moveFlags;
    int16_t angle;
    uint16_t offset;
    if (actor->nextAction.state == actor->u9.queuedAction.state)
        return;
    groundFlags = actor->u12.groundContactFlags;
    moveFlags = actor->moveFlags;
    angle = actor->fightStyleIndex == 0 ? actor->targetRelativeInputAngle : ((int16_t)(actor->worldInputAngle));

    if ((groundFlags & 1U) == 0) {
        if (vfAngleIsWithin(angle, 0x4000, 0x2000))
            offset = (moveFlags & 0x40U) != 0 ? 30 : 32;
        else
            offset = (moveFlags & 0x40U) != 0 ? 32 : 30;
    } else {
        if (vfAngleIsWithin(angle, ((int16_t)(0xc000)), 0x2000))
            offset = (moveFlags & 0x40U) != 0 ? 236 : 238;
        else
            offset = (moveFlags & 0x40U) != 0 ? 238 : 236;
    }
    actor->pendingAnimationId = ((uint16_t)(vfReadAnimationTableWord(actor, offset)));
    vfApplyHitReactionAndStartMotion(actor);
    actor->u9.queuedAction = actor->nextAction;
}

void vfCopyNextAction(FightingMotionWorkPrefix *actor) {
    actor->u9.queuedAction = actor->nextAction;
}

void vfUpdateQueuedActionIfChanged(FightingMotionWorkPrefix *actor) {
    if (actor->nextAction.state != actor->u9.queuedAction.state) {
        actor->u9.queuedAction = actor->nextAction;
        actor->u7.u.hitPhase = 0;
        actor->actionPhaseFrameCounter = 0;
    }
}

void vfClearQueuedActionFields(FightingMotionWorkPrefix *actor) {
    actor->u9.queuedAction = actor->nextAction;
    actor->u7.u.hitPhase = 0;
    actor->actionPhaseFrameCounter = 0;
}

void vfProcessMotionFrameEvents(FightingMotionWorkPrefix *actor) {
    for (;;) {
        int16_t frame;
        uint8_t event;
        const VFFrameEventHeader *const header = ((const VFFrameEventHeader *)(actor->u8.frameEventCursor));
        frame = header->frame;
        event = header->opcode;
        g_vfFrameEventTime = ((uint16_t)(vfScaleFrames(actor->animationScale, ((uint32_t)(((int32_t)(frame)))))));
        if (actor->currentAnimationEndFrame < g_vfFrameEventTime)
            event = 0;
        g_vfReactionDecodeCursor = actor->u8.frameEventCursor;
        if (((uint8_t)(g_vfFrameEventHandlers[event](actor))))
            return;
    }
}

static void vfUpdateMotionStateCategory(FightingMotionWorkPrefix *actor) {
    actor->motion->blendFrameCount = (actor->u10.hitStateFlags2 & 0x20000U) != 0 ? 1 : 8;
}

static void vfUpdateReactAnimationFrames(FightingMotionWorkPrefix *actor) {
    uint8_t actorCount;
    uint16_t stateEnd;
    uint16_t reactionMid;
    uint16_t reactionEnd;
    float nearest;
    uint8_t index;
    Task *const task = HLib_FindTaskByOrder(9, 1);
    if (task && !HLib_GetTaskDataForTask(task))
        return;
    if ((actor->hitStateFlags & 0x40100U) == 0 && (actor->hitFlags & 0x20000000U) == 0)
        return;

    actorCount = 0;
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(actor->game->characters) / sizeof(actor->game->characters[0]); ++arrayIndex0) {
        Character *const character = actor->game->characters[arrayIndex0];

        if (character)
            ++actorCount;

    }
}
    if (actorCount == 2 && ((actor->target->u10.hitStateFlags2 & 0x9c000U) != 0 || (actor->u10.hitStateFlags2 & 0x40000U) != 0)) {
        uint16_t cueEnd;
        int32_t frameCount;
        const uint16_t animation = actor->currentReactionAnimation & 0xfffU;
        const VFMotionTimingPrefix *const cue = ((const VFMotionTimingPrefix *)(MOTN_FindAnimationExtraRecord(animation, 2)));
        cueEnd = cue->endFrame;
        actor->reactionEndFrame = ((uint16_t)(((int32_t)(SHEN_FMA(actor->animationScale, ((float)(cueEnd)), .5f)))));
        frameCount = MOTN_GetFrameCountFromAnimId(actor->currentReactionAnimation & 0xfffU);
        actor->reactionAnimationEndFrame = ((uint16_t)(((int32_t)(SHEN_FMA(actor->animationScale, ((float)(frameCount)), .5f)))));
        return;
    }

    stateEnd = actor->reactionState02EndFrame;
    reactionMid = actor->reactionMidFrame;
    {
const VFMotionTimingPrefix *const cue = ((const VFMotionTimingPrefix *)(MOTN_FindAnimationExtraRecord(actor->currentReactionAnimation & 0xfffU, 2)));
    reactionEnd = cue ? cue->endFrame : 0;
    if (stateEnd == 0 || stateEnd < reactionMid || stateEnd >= reactionEnd)
        return;

    nearest = 100.f;
    for (index = 0; index < 4; ++index) {
        VFMADataPrefix *const game = actor->game;
        const FightingMotionWorkPrefix *const other = game->actors[index];
        if (!game->characters[index] || !other || game->playerSlot == index || other->currentHp <= 0 || (other->hitStateFlags & 0x80000U) != 0)
            continue;
        if (nearest > actor->contactPoints[index])
            nearest = actor->contactPoints[index];
    }
    if (nearest <= 3.f) {
        reactionEnd = actor->reactionState02EndFrame;
    } else if (nearest < 8.f) {
        const float perUnit = (((float)(reactionEnd)) - ((float)(stateEnd))) / 5.f;
        const float distance = nearest - 3.f;
        const int32_t extraFrames = ((int32_t)(perUnit * distance + .5f));
        reactionEnd = ((uint16_t)(((uint32_t)(extraFrames)) + stateEnd));
    }
    if (actor->currentAnimationEndFrame <= actor->reactionEndFrame && actor->currentAnimationEndFrame > reactionEnd)
        reactionEnd = actor->currentAnimationEndFrame;
    actor->reactionEndFrame = reactionEnd;
    actor->reactionAnimationEndFrame = reactionEnd;
    if (actor->currentAnimationEndFrame >= reactionEnd) {
        const VFFrameEventHeader *const marker =
            ((const VFFrameEventHeader *)(MOTN_FindFrameEvent(1, actor->currentReactionAnimation & 0xfffU, 1.f, ((float)(reactionEnd)), 1)));
        if (marker) {
            const uint16_t markerFrame = ((uint16_t)(marker->frame));
            const uint16_t scaledFrame = ((uint16_t)(((int32_t)(SHEN_FMA(actor->animationScale, ((float)(markerFrame)), .5f)))));
            if (scaledFrame > reactionEnd)
                actor->u10.hitStateFlags2 ^= 0x200000U;
        }
        FIGP_SetMode(actor->character, 0);
    }
    if (actor->currentAnimationEndFrame > actor->reactionAnimationEndFrame) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        vfApplyHitReactionAndStartMotion(actor);
    }

}
}

void vfUpdateAnimFlagsAndEvents(FightingMotionWorkPrefix *actor) {
    uint8_t retainedAnimationFlags;
    uint8_t animationFlags;
    MotionInformationPrefix *const motion = actor->motion;
    if (actor->currentReactionAnimation == 0) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        vfApplyHitReactionAndStartMotion(actor);
    } else if (actor->currentAnimationEndFrame > actor->reactionAnimationEndFrame) {
        uint16_t next = actor->postReactionAnimationId;
        actor->pendingAnimationId = next;
        if (actor->game->timer2 == 1 && (actor->currentReactionAnimation & 0xfffU) == actor->game->formationControlParameter)
            next = 0xffffU;
        if (next == 0xffffU) {
            actor->reactionProgramCounter = actor->reactionProgramStart;
            actor->temporaryHitFlags = actor->u10.hitStateFlags2;
            actor->u21.motionTransitionFrame = 1;
            actor->currentAnimationEndFrame = 1;
        } else {
            if (next == 0)
                actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
            vfApplyHitReactionAndStartMotion(actor);
        }
    }
    if (actor->currentAnimationEndFrame == 0)
        actor->currentAnimationEndFrame = 1;
    if (actor->previousReactionAnimationId != 0xffffU || actor->u21.motionTransitionFrame != 0xffffU) {
        if (actor->previousReactionAnimationId == 0xffffU)
            actor->previousReactionAnimationId = actor->currentReactionAnimation;
        if (actor->u21.motionTransitionFrame == 0xffffU)
            actor->u21.motionTransitionFrame = 1;
        if (actor->previousReactionAnimationId != motion->currentAnimationId) {
            vfUpdateMotionStateCategory(actor);
            motion->blendMode = 1;
            if ((actor->moveFlags & 0x20000U) != 0) {
                actor->moveFlags &= ~0x20000U;
                actor->pendingAnimationId = motion->currentAnimationId;
                vfclInitReactionProgramAndRunHandlers(actor);
            } else {
                motion->pendingAnimationId = actor->previousReactionAnimationId & 0xfffU;
            }
        }
    }
    if ((actor->moveFlags & 0x40U) != 0)
        motion->motionFlags |= 0x80U;
    else
        motion->motionFlags &= ~0x80U;
    motCalcDeltaXZFromAnimTime(motion, (((float)(actor->currentAnimationEndFrame)) - 1.f) * actor->knockbackStrength, &actor->moveDelta);
    if (actor->u21.motionTransitionFrame == 1 && (actor->u10.hitStateFlags2 & 0x80U) == 0 && (actor->moveDelta.x != 0.f || actor->moveDelta.z != 0.f)) {
        Vector3 delta;
        vfRotateRootTranslation(-((int16_t)(actor->facingAngle)), &actor->moveDelta, &delta);
        actor->u1.position.x = actor->u2.contactCurrentPosition.x - delta.x;
        actor->u1.position.z = actor->u2.contactCurrentPosition.z - delta.z;
        actor->moveDelta.z = 0.f;
        actor->moveDelta.x = 0.f;
    }

    if (actor->reactionWindowPhase != 0) {
        const uint16_t frame = actor->currentAnimationEndFrame;
        uint32_t flags = actor->u10.hitStateFlags2;
        switch (actor->reactionWindowPhase) {
        case 1:
            if ((actor->hitStateFlags & 0x8100U) == 0x8100U && frame >= actor->attackWindowEndFrame)
                flags &= ~0x10000U;
            if (frame < actor->attackWindowEndFrame)
                break;
            flags &= ~2U;
            ++actor->reactionWindowPhase;
            SHEN_ATTR(fallthrough);
        case 2:
            if (frame < actor->reactionMidFrame)
                break;
            if ((flags & 0x100U) != 0)
                flags &= ~0x8000U;
            actor->motionFlags &= 0xffffedfbU;
            flags = (flags | 4U) & 0xeffefeffU;
            ++actor->reactionWindowPhase;
            SHEN_ATTR(fallthrough);
        case 3:
            if ((flags & 0x1010U) == 0x1010U && actor->fallLandingWindowEndFrame != 0 && frame >= actor->fallLandingWindowEndFrame)
                flags &= 1U;
            if (frame >= actor->reactionEndFrame) {
                flags &= 0xffffeffeU;
                ++actor->reactionWindowPhase;
            }
            break;
        default:
            break;
        }
        actor->u10.hitStateFlags2 = flags;
    }
    retainedAnimationFlags = actor->u27.u1.moveAnimationFlags & 0x78U;
    animationFlags = 0;
    if ((actor->hitStateFlags & 0x20000400U) == 0x400U) {
        animationFlags = 2;
        if ((actor->hitStateFlags & 2U) != 0 || (actor->temporaryHitFlags & 0x400U) == 0)
            animationFlags = 3;
        else if ((actor->u27.u1.previousMoveAnimationFlags & 0x78U) != retainedAnimationFlags)
            animationFlags = 0x82;
    } else if ((actor->temporaryHitStateFlags & 0x400U) != 0) {
        animationFlags = 4;
    }
    if ((animationFlags & 0x87U) == 0)
        retainedAnimationFlags = 0;
    actor->u27.u1.moveAnimationFlags = animationFlags | retainedAnimationFlags;
    vfUpdateReactAnimationFrames(actor);
    actor->u8.frameEventCursor = actor->reactionProgramCounter;
    vfProcessMotionFrameEvents(actor);
}

void vfRestartMotionReverseProgress(FightingMotionWorkPrefix *actor) {
    uint16_t product;
    const uint16_t previousEnd = actor->reactionAnimationEndFrame;
    const uint16_t reverseFrame = ((uint16_t)(previousEnd - actor->currentAnimationEndFrame + 2U));
    actor->u10.hitStateFlags2 |= 0x20U;
    vfApplyHitReactionAndStartMotion(actor);
    product = ((uint16_t)(((uint32_t)(actor->reactionAnimationEndFrame)) * reverseFrame));
    actor->currentAnimationEndFrame = ((uint16_t)(SignedDivide(product, previousEnd)));
    actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
}

void vfRestartMotionPreservingProgress(FightingMotionWorkPrefix *actor) {
    uint16_t product;
    const uint16_t previousEnd = actor->reactionAnimationEndFrame;
    const uint16_t previousFrame = actor->currentAnimationEndFrame;
    actor->u10.hitStateFlags2 |= 0x20U;
    vfApplyHitReactionAndStartMotion(actor);
    product = ((uint16_t)(((uint32_t)(actor->reactionAnimationEndFrame)) * previousFrame));
    actor->currentAnimationEndFrame = ((uint16_t)(SignedDivide(product, previousEnd)));
    actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
}

void vfSyncPairedReactionFrameToAttackerWindow(FightingMotionWorkPrefix *actor) {
    int16_t remaining;
    const FightingMotionWorkPrefix *const target = actor->target;
    if ((target->u10.hitStateFlags2 & 0x100U) == 0)
        return;
    remaining = ((int16_t)(target->attackWindowEndFrame - actor->u20.u.pairReferenceFrame));
    if (remaining > 1) {
        const int16_t duration = ((int16_t)(actor->reactionAnimationEndFrame - actor->currentAnimationEndFrame));
        actor->currentAnimationEndFrame += ((uint8_t)(SignedDivide(remaining, duration)));
    } else {
        actor->currentAnimationEndFrame = actor->reactionAnimationEndFrame;
    }
    actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
}

void vfSetContactKnockbackAcceleration(FightingMotionWorkPrefix *actor) {
    const float points = actor->contactPoints[actor->targetSlotIndex];
    if (points < 3.0f)
        actor->knockbackAcceleration = 1.1999999f;
    else if (points > 8.0f)
        actor->knockbackAcceleration = 1.3f;
    else
        actor->knockbackAcceleration = SHEN_FMA(0.020000003f, points + -3.0f, 1.1999999f);
}

void vfUpdateSimpleReactionLifecycle(FightingMotionWorkPrefix *actor) {
    MotionInformationPrefix *const motion = actor->motion;
    if (actor->u7.u.hitPhase == 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))))));
        vfApplyHitReactionAndStartMotion(actor);
        ++actor->u7.u.hitPhase;
    }
    if (motion->currentAnimationId == 0)
        actor->u9.queuedAction = vfMakeAction(0);
}

void vfUpdateFallbackGuardOrReaction(FightingMotionWorkPrefix *actor) {
    int32_t animation;
    const uint32_t moveFlags = actor->moveFlags;
    const uint32_t state = actor->u10.hitStateFlags2;
    const MotionInformationPrefix *const motion = actor->motion;
    if ((state & 8U) != 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 4)))));
        if (actor->reactionMotionRestartMode >= 0)
            vfRestartMotionReverseProgress(actor);
        else
            vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    if ((state & 0x200U) != 0)
        return;
    if (actor->postReactionAnimationId == 0 && (moveFlags & 1U) != 0) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    animation = vfReadAnimationTableWord(actor, 4);
    if (((int32_t)(motion->currentAnimationId)) == animation)
        return;
    if (actor->reactionMotionRestartMode < 0) {
        actor->pendingAnimationId = ((uint32_t)(animation));
        vfRestartMotionPreservingProgress(actor);
    } else if ((actor->hitStateFlags & 0x2000U) != 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 18)))));
        if ((state & 2U) != 0)
            vfRestartMotionReverseProgress(actor);
        else
            vfApplyHitReactionAndStartMotion(actor);
    } else if ((state & 4U) == 0) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        vfApplyHitReactionAndStartMotion(actor);
    }
}

void vfUpdateReactionState(FightingMotionWorkPrefix *actor) {
    const uint32_t moveFlags = actor->moveFlags;
    const uint32_t state = actor->u10.hitStateFlags2;
    const MotionInformationPrefix *const motion = actor->motion;
    if ((state & 8U) == 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 10)))));
        if (actor->reactionMotionRestartMode < 0)
            vfRestartMotionReverseProgress(actor);
        else
            vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    if ((state & 0x200U) != 0)
        return;
    if ((moveFlags & 1U) == 0) {
        const int32_t animation = vfReadAnimationTableWord(actor, 10);
        if (((int32_t)(motion->currentAnimationId)) == animation) {
            vfSyncPairedReactionFrameToAttackerWindow(actor);
            return;
        }
        if (actor->reactionMotionRestartMode >= 0) {
            actor->pendingAnimationId = ((uint32_t)(animation));
            vfRestartMotionPreservingProgress(actor);
            vfSyncPairedReactionFrameToAttackerWindow(actor);
            return;
        }
        if ((actor->hitStateFlags & 0x2000U) != 0) {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 22)))));
            if ((state & 2U) != 0)
                vfRestartMotionReverseProgress(actor);
            else
                vfApplyHitReactionAndStartMotion(actor);
            return;
        }
        if ((state & 4U) != 0)
            return;
    }
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 2)))));
    vfApplyHitReactionAndStartMotion(actor);
}

void vfQueuedReactionNoOp9(FightingMotionWorkPrefix * unused) {
}

void vfQueuedReactionNoOp20(FightingMotionWorkPrefix * unused) {
}

void vfQueuedReactionNoOp27(FightingMotionWorkPrefix * unused) {
}

void vfQueuedReactionNoOp28(FightingMotionWorkPrefix * unused) {
}

void vfTransitionToDefaultGuardAnim(FightingMotionWorkPrefix *actor) {
    uint16_t animation;
    uint16_t current;
    if ((actor->target->counterReactionFlags & 1U) != 0)
        actor->u10.hitStateFlags2 &= ~1U;
    animation = ((uint16_t)(actor->defaultGuardAnimationId));
    current = actor->currentReactionAnimation;
    actor->pendingAnimationId = animation;
    if (current != animation) {
        if ((actor->moveFlags & 1U) != 0)
            vfApplyHitReactionAndStartMotion(actor);
        else
            vfRestartMotionPreservingProgress(actor);
    }
}

void vfTransitionToDefaultStanceAnim(FightingMotionWorkPrefix *actor) {
    uint16_t animation;
    uint16_t current;
    if ((actor->target->counterReactionFlags & 2U) != 0)
        actor->u10.hitStateFlags2 &= ~1U;
    animation = ((uint16_t)(actor->defaultStanceAnimationId));
    current = actor->currentReactionAnimation;
    actor->pendingAnimationId = animation;
    if (current != animation) {
        if ((actor->moveFlags & 1U) != 0)
            vfApplyHitReactionAndStartMotion(actor);
        else
            vfRestartMotionPreservingProgress(actor);
    }
}

void vfUpdateQueuedReaction3(FightingMotionWorkPrefix *actor) {
    const uint32_t move = actor->moveFlags;
    const uint32_t state = actor->u10.hitStateFlags2;
    if ((state & 8U) != 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 6)))));
        if ((move & 0x400U) != 0)
            actor->pendingAnimationId = 0xc2;
        if (actor->reactionMotionRestartMode < 0) {
            vfSetContactKnockbackAcceleration(actor);
            vfApplyHitReactionAndStartMotion(actor);
        } else {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 6)))));
            vfSetContactKnockbackAcceleration(actor);
            vfRestartMotionReverseProgress(actor);
        }
        return;
    }
    if ((state & 0x400U) == 0) {
        if ((move & 1U) == 0 && actor->reactionMotionRestartMode < 0) {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 6)))));
            vfSetContactKnockbackAcceleration(actor);
            vfRestartMotionPreservingProgress(actor);
            return;
        }
    } else if ((state & 0x800U) == 0) {
        if ((actor->motion->motionFlags & 2U) == 0)
            return;
        if (actor->contactPoints[actor->targetSlotIndex] < 4.0f) {
            if (((int8_t)(vfGetGuardLevelDifference(actor))) < 0) {
                actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x2e)))));
                if ((state & 2U) != 0)
                    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x2c)))));
            } else {
                actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xf6)))));
            }
        } else {
            actor->pendingAnimationId = 0x31e;
        }
        vfSetContactKnockbackAcceleration(actor);
        vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    if (actor->contactPoints[actor->targetSlotIndex] < 4.0f) {
        const uint32_t offset = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x2c : 0xf6;
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, offset)))));
        if ((move & 0x400U) != 0)
            actor->pendingAnimationId = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x210 : 0x30e;
    } else {
        actor->pendingAnimationId = 0x31e;
    }
    vfSetContactKnockbackAcceleration(actor);
    vfApplyHitReactionAndStartMotion(actor);
}

void vfUpdateQueuedReaction4(FightingMotionWorkPrefix *actor) {
    uint32_t offset;
    const uint32_t move = actor->moveFlags;
    const uint32_t state = actor->u10.hitStateFlags2;
    if ((state & 8U) != 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 8)))));
        if ((move & 0x400U) != 0)
            actor->pendingAnimationId = 0xc0;
        if (actor->reactionMotionRestartMode < 0) {
            vfApplyHitReactionAndStartMotion(actor);
        } else {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 8)))));
            vfRestartMotionReverseProgress(actor);
        }
        return;
    }
    if ((state & 0x400U) == 0) {
        if ((move & 1U) == 0 && actor->reactionMotionRestartMode < 0) {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 8)))));
            vfRestartMotionPreservingProgress(actor);
            return;
        }
    } else if ((state & 0x800U) != 0) {
        if ((actor->motion->motionFlags & 2U) == 0)
            return;
        if (((int8_t)(vfGetGuardLevelDifference(actor))) < 0) {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x32)))));
            if ((state & 2U) != 0)
                actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x30)))));
        } else {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xf8)))));
        }
        vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    offset = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x30 : 0xf8;
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, offset)))));
    if ((move & 0x400U) != 0)
        actor->pendingAnimationId = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x20f : 0x30a;
    vfApplyHitReactionAndStartMotion(actor);
}

void vfUpdateQueuedReaction5(FightingMotionWorkPrefix *actor) {
    const uint32_t move = actor->moveFlags;
    const uint32_t state = actor->u10.hitStateFlags2;
    if ((state & 8U) == 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xc)))));
        if ((move & 0x400U) != 0)
            actor->pendingAnimationId = 0xce;
        if (actor->reactionMotionRestartMode >= 0) {
            vfApplyHitReactionAndStartMotion(actor);
        } else {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xc)))));
            vfRestartMotionReverseProgress(actor);
        }
        vfSyncPairedReactionFrameToAttackerWindow(actor);
        return;
    }
    if ((state & 0x400U) != 0) {
        if ((state & 0x800U) == 0) {
            if ((move & 1U) == 0) {
                if (actor->reactionMotionRestartMode >= 0)
                    vfSyncPairedReactionFrameToAttackerWindow(actor);
                return;
            }
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x36)))));
            if ((state & 2U) != 0)
                actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x34)))));
            vfApplyHitReactionAndStartMotion(actor);
            return;
        }
    } else if ((move & 1U) == 0 && actor->reactionMotionRestartMode >= 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xc)))));
        vfRestartMotionPreservingProgress(actor);
        vfSyncPairedReactionFrameToAttackerWindow(actor);
        return;
    }
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x34)))));
    vfApplyHitReactionAndStartMotion(actor);
}

void vfUpdateQueuedReaction6(FightingMotionWorkPrefix *actor) {
    const uint32_t move = actor->moveFlags;
    const uint32_t state = actor->u10.hitStateFlags2;
    if ((state & 8U) == 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xe)))));
        if ((move & 0x400U) != 0)
            actor->pendingAnimationId = 0xcc;
        if (actor->reactionMotionRestartMode >= 0) {
            vfApplyHitReactionAndStartMotion(actor);
        } else {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xe)))));
            vfRestartMotionReverseProgress(actor);
        }
        vfSyncPairedReactionFrameToAttackerWindow(actor);
        return;
    }
    if ((state & 0x400U) != 0) {
        if ((state & 0x800U) != 0) {
            if ((move & 1U) == 0) {
                if (actor->reactionMotionRestartMode >= 0)
                    vfSyncPairedReactionFrameToAttackerWindow(actor);
                return;
            }
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x3a)))));
            if ((state & 2U) != 0)
                actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x38)))));
            vfApplyHitReactionAndStartMotion(actor);
            return;
        }
    } else if ((move & 1U) == 0 && actor->reactionMotionRestartMode >= 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0xe)))));
        vfRestartMotionPreservingProgress(actor);
        vfSyncPairedReactionFrameToAttackerWindow(actor);
        return;
    }
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 0x38)))));
    vfApplyHitReactionAndStartMotion(actor);
}

void vfRemoveQueuedActionAtEnd(FightingMotionWorkPrefix *actor) {
    if (actor->currentAnimationEndFrame >= actor->reactionAnimationEndFrame)
        actor->u9.queuedAction = vfMakeAction(0);
}

bool vfQueueCounterReaction(FightingMotionWorkPrefix *actor, FightingMotionWorkPrefix *other) {
    int32_t animation;
    int16_t remaining;
    const uint16_t lastMove = actor->lastHitMoveId;
    if ((actor->u10.hitStateFlags2 & 0x2000U) != 0 && actor->u17.u.lastProcessedHitMoveId == lastMove) {
        int16_t frame = ((int16_t)(actor->attackWindowEndFrame));
        if (frame > 1)
            --frame;
        if (((int16_t)(actor->currentAnimationEndFrame)) > frame) {
            actor->currentAnimationEndFrame = ((uint16_t)(frame));
            actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        }
        return true;
    }
    if ((actor->u12.groundContactFlags & 1U) != 0)
        return false;
    g_vfContactReactionCode = 0;
    vfSelectContactReaction(other, actor, 0);
    animation = g_vfContactReactionCode;
    if (animation == 0)
        return false;
    remaining = ((int16_t)(other->attackWindowEndFrame - actor->u20.u.pairReferenceFrame));
    {
const VFReactionAnimationWindow *const window = ((const VFReactionAnimationWindow *)(MOTN_FindAnimationExtraRecord(((uint16_t)(animation & 0xfff)), 2)));
    if (((int16_t)(window->endFrame - 1)) < remaining)
        return false;
    actor->pendingAnimationId = ((uint32_t)(animation));
    vfApplyHitReactionAndStartMotion(actor);
    actor->u17.u.lastProcessedHitMoveId = lastMove;
    return true;

}
}

void vfUpdateHitReaction(FightingMotionWorkPrefix *actor) {
    uint32_t move;
    if ((actor->target->counterReactionFlags & 1U) != 0) {
        actor->pendingAnimationId = vfQueueCounterReaction(actor, actor->target) ? 1U : 0U;
        actor->u10.hitStateFlags2 &= ~1U;
        if (actor->pendingAnimationId != 0)
            return;
    }
    move = actor->moveFlags;
    if ((actor->u10.hitStateFlags2 & 8U) != 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 24)))));
        if ((move & 1U) == 0 && actor->reactionMotionRestartMode >= 0)
            vfRestartMotionReverseProgress(actor);
        else
            vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 16)))));
    if ((actor->hitStateFlags & 0x2000U) != 0) {
        if (actor->postReactionAnimationId == 0 && (move & 1U) != 0)
            vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    if ((move & 1U) != 0 || actor->reactionMotionRestartMode >= 0) {
        vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 24)))));
    vfRestartMotionPreservingProgress(actor);
}

void vfUpdatePairedGuardReaction(FightingMotionWorkPrefix *actor) {
    uint32_t move;
    FightingMotionWorkPrefix *const target = actor->target;
    if ((target->counterReactionFlags & 2U) != 0 && (actor->u12.groundContactFlags & 1U) == 0) {
        int32_t animation;
        g_vfContactReactionCode = 0;
        vfSelectContactReaction(target, actor, 0);
        animation = g_vfContactReactionCode;
        if (animation != 0) {
            int16_t remaining;
            if (actor->currentReactionAnimation == animation) {
                uint16_t frame = actor->attackWindowEndFrame;
                if (frame != 0)
                    --frame;
                if (frame < actor->currentAnimationEndFrame)
                    actor->currentAnimationEndFrame = frame;
                return;
            }
            remaining = ((int16_t)(target->attackWindowEndFrame - actor->u20.u.pairReferenceFrame));
            {
const VFReactionAnimationWindow *const window =
                ((const VFReactionAnimationWindow *)(MOTN_FindAnimationExtraRecord(((uint16_t)(animation & 0xfff)), 2)));
            if (((int16_t)(window->endFrame - 1)) >= remaining) {
                actor->pendingAnimationId = ((uint32_t)(animation));
                vfApplyHitReactionAndStartMotion(actor);
                return;
            }

}
}
    }
    move = actor->moveFlags;
    if ((actor->u10.hitStateFlags2 & 8U) == 0) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, 26)))));
        if ((move & 1U) != 0) {
            vfApplyHitReactionAndStartMotion(actor);
            return;
        }
        if (actor->reactionMotionRestartMode >= 0)
            vfApplyHitReactionAndStartMotion(actor);
        else
            vfRestartMotionReverseProgress(actor);
        vfSyncPairedReactionFrameToAttackerWindow(actor);
        return;
    }
    actor->pendingAnimationId = 0x3af;
    if ((actor->hitStateFlags & 0x2000U) == 0) {
        if ((move & 1U) == 0 && actor->reactionMotionRestartMode >= 0) {
            vfRestartMotionPreservingProgress(actor);
            vfSyncPairedReactionFrameToAttackerWindow(actor);
        } else {
            vfApplyHitReactionAndStartMotion(actor);
        }
        return;
    }
    if (actor->postReactionAnimationId == 0) {
        if ((move & 1U) != 0)
            vfApplyHitReactionAndStartMotion(actor);
        return;
    }
    if ((move & 1U) == 0 && actor->reactionMotionRestartMode >= 0)
        vfSyncPairedReactionFrameToAttackerWindow(actor);
}

void vfRecalculateKnockbackFallFrames(FightingMotionWorkPrefix *actor) {
    Vector3 probe;
    float ground;
    float velocity;
    uint32_t remaining;
    float threshold;
    VFMADataPrefix *const game = actor->game;
    actor->predictedGroundLanding = actor->groundY;
    if (actor->moveVelocity.x == 0.0f && actor->moveVelocity.z == 0.0f)
        return;

    probe.x = SHEN_FMA(((float)(((int16_t)(actor->knockbackFramesRemaining)))), actor->moveVelocity.x, actor->u2.contactCurrentPosition.x);
    probe.y = actor->u2.contactCurrentPosition.y;
    probe.z = SHEN_FMA(((float)(((int16_t)(actor->knockbackFramesRemaining)))), actor->moveVelocity.z, actor->u2.contactCurrentPosition.z);
    ground = vfGetCharacterGroundHeight(actor->character, &probe);
    if (actor->groundY == ground)
        return;

    if (actor->groundY > ground) {
        remaining = ((int32_t)(((int16_t)(actor->knockbackFramesRemaining))));
        velocity = -actor->moveVelocity.y;
    } else {
        remaining = 0;
        velocity = actor->moveVelocity.y;
        probe.x = actor->u2.contactCurrentPosition.x;
        probe.z = actor->u2.contactCurrentPosition.z;
    }
    probe.y = actor->u2.contactCurrentPosition.y;
    threshold = ground + 0.02f;
    for (;;) {
        do {
            probe.x += actor->moveVelocity.x;
            probe.z += actor->moveVelocity.z;
            velocity = (velocity - (actor->knockbackStrength * actor->knockbackStrength) * game->knockbackGravityScale) + actor->knockbackSlide.y;
        } while (!(velocity < 0.0f));
        vfGetCharacterGroundHeight(actor->character, &probe);
        probe.y += velocity;
        if (threshold > probe.y - actor->knockbackReactionTime && velocity < 0.0f) {
            actor->knockbackFramesRemaining = ((uint8_t)(remaining));
            actor->predictedGroundLanding = ground;
            return;
        }
        ++remaining;
    }
}

void vfSelectFallLandingMotion(FightingMotionWorkPrefix *actor) {
    int32_t direction;
    int16_t difference;
    int32_t magnitude;
    bool selected;
    if ((actor->moveFlags & 0x8000U) == 0 || (actor->motionFlags & 1U) != 0)
        return;
    if ((actor->u10.hitStateFlags2 & 0x80000U) != 0 && actor->game->guardEffectTimer != 0) {
        const uint8_t damage = actor->hitDamage;
        actor->hitStunFrames = ((uint16_t)(actor->guardImpactAccum + (damage >> 1U)));
        actor->guardImpactAccum = 0;
        if (damage != 0)
            vfHandleImpactSfxAndDefeat(actor, damage);
    }
    direction = atan2_fixed16(actor->moveVelocity.x, actor->moveVelocity.z);
    direction -= (actor->u10.hitStateFlags2 & 0x80000U) != 0 ? actor->facingYaw : ((int16_t)(actor->facingAngle));
    difference = ((int16_t)(direction));
    magnitude = difference < 0 ? -((int32_t)(difference)) : difference;
    selected = false;
    if (magnitude <= 16384) {
        if (((int16_t)(actor->airTiltAngle)) >= -8192 && ((int16_t)(actor->airTiltAngle)) <= 8192 && (actor->u10.hitStateFlags2 & 0x800U) == 0 &&
            !(actor->groundY + 0.79999995f > actor->u2.contactCurrentPosition.y)) {
            actor->queuedReactionAnimation =
                actor->currentAnimationEndFrame < 3 ? 643 : (actor->u2.contactCurrentPosition.y > actor->groundY + 1.6999999f ? 644 : 630);
            selected = true;
        }
    } else if (actor->airAngle >= -8192 && actor->airAngle <= 8192 && (actor->u10.hitStateFlags2 & 0x800U) != 0 &&
        !(actor->groundY + 0.79999995f > actor->u2.contactCurrentPosition.y)) {
        actor->queuedReactionAnimation = 629;
        selected = true;
    }
    if (selected) {
        actor->u2.contactCurrentPosition.x = actor->u1.position.x;
        actor->u2.contactCurrentPosition.z = actor->u1.position.z;
        if (actor->moveVelocity.y > 0.0f)
            actor->moveVelocity.y *= 0.39999998f;
        actor->facingYaw = ((int16_t)(actor->facingYaw + actor->facingAngleStep));
        actor->queuedReactionEvent = 31;
        actor->knockbackAcceleration = actor->timeScale;
    }
}

void vfUpdateHitReactionFollowThrough(FightingMotionWorkPrefix *actor) {
    switch (actor->u7.u.hitPhase) {
    default:
        actor->moveFlags |= 0x10U;
        actor->moveVelocity.x = 0.0f;
        actor->moveVelocity.y = 0.0f;
        actor->moveVelocity.z = 0.0f;
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))))));
        if (actor->u9.queuedAction.resolve == 1) {
            uint16_t yaw;
            actor->u10.hitStateFlags2 &= ~0x40U;
            yaw = actor->temporaryFacingAngle;
            if ((actor->u10.hitStateFlags2 & 0x800U) != 0)
                yaw ^= 0x8000U;
            actor->facingAngle = yaw;
            vfApplyHitReactionAndRealign(actor);
        } else {
            actor->knockbackAcceleration = actor->timeScale;
            vfApplyHitReactionAndRealign(actor);
            if (actor->u9.queuedAction.resolve != 2) {
                ++actor->u7.u.hitPhase;
                goto firstFrame;
            }
        }
        actor->u7.u.hitPhase = 4;
        break;
    case 1:
    firstFrame:
        if (actor->currentAnimationEndFrame < actor->fallLandingWindowStartFrame)
            return;
        actor->moveVelocity.x += actor->pendingKnockback.x;
        actor->moveVelocity.y += actor->pendingKnockback.y;
        actor->moveVelocity.z += actor->pendingKnockback.z;
        vfBeginKnockbackRootMotion(actor);
        vfRecalculateKnockbackFallFrames(actor);
        ++actor->u7.u.hitPhase;
    case 2:
        vfSelectFallLandingMotion(actor);
        if ((actor->moveFlags & 4U) != 0)
            return;
        if ((actor->motionFlags & 1U) == 0) {
            actor->currentAnimationEndFrame = actor->knockbackAnimationEndFrame;
            actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
            sondExecuteAICACommand(0x2776abU, 0, 0);
        }
        actor->u7.u.hitPhase = 4;
        break;
    case 3:
        if (actor->currentAnimationEndFrame < actor->knockbackAnimationEndFrame)
            return;
        sondExecuteAICACommand(0x2776abU, 0, 0);
        actor->u7.u.hitPhase = 4;
        break;
    case 4:
        break;
    }
    if (actor->currentAnimationEndFrame < actor->reactionAnimationEndFrame)
        return;
    if ((actor->moveFlags & 0x20U) != 0 || actor->currentHp <= 0)
        actor->u10.hitStateFlags2 |= 0x14000U;
    else if ((actor->u10.hitStateFlags2 & 0x8000U) == 0)
        actor->action = vfMakeAction(0x0d000000U);
    actor->moveFlags &= ~0x10U;
    actor->u9.queuedAction = vfMakeAction(0);
}

void vfUpdateQueuedReaction31(FightingMotionWorkPrefix *actor) {
    if (actor->u7.u.hitPhase != 1) {
        actor->pendingAnimationId = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x210U : 0x30eU;
        vfApplyHitReactionAndStartMotion(actor);
        ++actor->u7.u.hitPhase;
    }
    if (actor->currentAnimationEndFrame < actor->reactionAnimationEndFrame)
        actor->u9.queuedAction = vfMakeAction(0x03000000U);
}

void vfUpdateQueuedReaction32(FightingMotionWorkPrefix *actor) {
    if (actor->u7.u.hitPhase != 1) {
        actor->pendingAnimationId = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x20fU : 0x30aU;
        vfApplyHitReactionAndStartMotion(actor);
        ++actor->u7.u.hitPhase;
    }
    if (actor->currentAnimationEndFrame >= actor->reactionAnimationEndFrame)
        actor->u9.queuedAction = vfMakeAction(0x04000000U);
}

void vfUpdateQueuedReaction34(FightingMotionWorkPrefix *actor) {
    if (actor->u7.u.hitPhase != 1 && actor->u7.u.hitPhase != 2) {
        uint16_t yaw;
        vfApplyHitReactionAndStartMotion(actor);
        actor->u10.hitStateFlags2 &= ~0x40000U;
        yaw = 0;
        if ((actor->u10.hitStateFlags2 & 0x100000U) != 0) {
            actor->u10.hitStateFlags2 |= 0x40U;
            yaw = 0x8000U;
        }
        actor->facingAngleStep = yaw;
        ++actor->u7.u.hitPhase;
        return;
    }
    if (actor->u7.u.hitPhase == 1) {
        const uint16_t frame = actor->currentAnimationEndFrame;
        const uint16_t threshold = ((uint16_t)(vfScaleFrames(actor->animationScale, 10)));
        if (frame >= threshold)
            return;
        actor->u10.hitStateFlags2 |= 4U;
        ++actor->u7.u.hitPhase;
    }
    actor->currentAnimationEndFrame = ((uint16_t)(actor->currentAnimationEndFrame - 2U));
    actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
    if (actor->currentAnimationEndFrame <= 1) {
        actor->u10.hitStateFlags2 &= ~1U;
        actor->u9.queuedAction = vfMakeAction(0);
        actor->reactionAnimationEndFrame = 1;
    }
}

void vfUpdateKnockdownSequence(FightingMotionWorkPrefix *actor) {
    if (actor->u7.u.hitPhase != 1 && actor->u7.u.hitPhase != 2 && actor->u7.u.hitPhase != 3) {
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))))));
        vfApplyHitReactionAndStartMotion(actor);
        actor->minimumGroundY = actor->groundY;
        ++actor->u7.u.hitPhase;
        goto firstFrame;
    }
    if (actor->u7.u.hitPhase == 1) {
        int16_t threshold;
        int16_t current;
    firstFrame:
        actor->u1.position.y = actor->minimumGroundY;
        current = ((int16_t)(vfScaleFrames(actor->animationScale, ((uint32_t)(((int32_t)(((int16_t)(actor->currentAnimationEndFrame)))))))));
        threshold = ((int16_t)(vfScaleFrames(actor->animationScale, 14)));
        if (current <= threshold)
            return;
        ++actor->u7.u.hitPhase;
        goto sinking;
    }
    if (actor->u7.u.hitPhase == 2) {
    sinking:
        --actor->currentAnimationEndFrame;
        actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        actor->u1.position.y -= 0.19999999f;
        if (!(actor->u16.u.downedReferenceY + 0.5f > actor->u1.position.y))
            return;
        ++actor->u7.u.hitPhase;
    }
    if (actor->currentAnimationEndFrame >= actor->reactionMidFrame)
        actor->u9.queuedAction = vfMakeAction(0x0d000000U);
}

void vfUpdateQueuedReaction22(FightingMotionWorkPrefix *actor) {
    FightingMotionWorkPrefix *const paired = actor->u32.pairedActor;
    if (actor->u7.u.hitPhase != 1) {
        actor->u15.hitReactionAnimId = ((int16_t)(paired->currentReactionAnimation));
        actor->u7.u.hitPhase = 1;
    } else if ((paired->u10.hitStateFlags2 & 0x100U) != 0 && paired->currentReactionAnimation != 0) {
        actor->moveFlags |= 0x1000U;
        vfUpdateFallbackGuardOrReaction(actor);
        return;
    }
    actor->u10.hitStateFlags2 &= ~1U;
    actor->u9.queuedAction = vfMakeAction(0);
}

void vfUpdateQueuedReaction23(FightingMotionWorkPrefix *actor) {
    actor->u10.hitStateFlags2 &= ~0x100U;
    if (actor->currentAnimationEndFrame < actor->attackWindowEndFrame)
        return;
    if (actor->contactPoints[actor->targetSlotIndex] > actor->attackReach) {
        actor->u9.queuedAction = vfMakeAction(0);
        return;
    }
    actor->pendingAnimationId = ((uint32_t)(((int32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))))));
    actor->u9.queuedAction = vfMakeAction(actor->pendingAnimationId + 0x11000000U);
    vfApplyHitReactionAndStartMotion(actor);
    actor->moveVelocity.z = 0.0f;
    actor->moveVelocity.y = 0.0f;
    actor->moveVelocity.x = 0.0f;
    ++actor->u7.u.hitPhase;
}

void vfUpdateQueuedReaction24(FightingMotionWorkPrefix *actor) {
    if (actor->currentReactionAnimation < 0x1d7U || actor->currentReactionAnimation > 0x1d8U) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
    } else {
        int16_t previous;
        const int16_t current = ((int16_t)(actor->currentAnimationEndFrame));
        if (actor->u7.u.hitPhase != 1 && actor->currentReactionAnimation == 0x24cU) {
            if (current <= 3)
                return;
            actor->u7.u.hitPhase = 1;
        }
        previous = ((int16_t)(current - 2));
        actor->currentAnimationEndFrame = ((uint16_t)(previous));
        actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        if (previous >= 0) {
            if (((uint16_t)(actor->field314)) >= ((uint8_t)(previous)))
                actor->u10.hitStateFlags2 &= ~1U;
            return;
        }
        actor->pendingAnimationId = 0;
    }
    vfApplyHitReactionAndStartMotion(actor);
    actor->u9.queuedAction = vfMakeAction(0);
}

void vfUpdateQueuedReaction25(FightingMotionWorkPrefix *actor) {
    if (actor->u32.pairedActor->u9.queuedAction.state == 17) {
        actor->currentAnimationEndFrame = actor->midairRecoveryEndFrame;
        actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
    } else {
        int32_t end;
        const int32_t progress = ((int16_t)(actor->actionPhaseFrameCounter)) + 1;
        int32_t total = ((int16_t)(actor->u20.u.pairFrameOffset)) - ((int16_t)(actor->u20.u.pairReferenceFrame)) + progress;
        if (((int16_t)(total)) < 1)
            total = 1;
        end = ((int16_t)(actor->midairRecoveryEndFrame));
        actor->currentAnimationEndFrame = ((uint16_t)(SignedDivide((end - 1) * ((int16_t)(progress)), ((int16_t)(total))) + 1));
        actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        if (actor->currentAnimationEndFrame != end)
            return;
    }
    actor->u10.hitStateFlags2 |= 0x40000U;
    actor->u9.queuedAction = vfMakeAction(0x10000000U);
    actor->u7.u.hitPhase = 0;
    actor->moveVelocity.z = 0.0f;
    actor->moveVelocity.y = 0.0f;
    actor->moveVelocity.x = 0.0f;
    ++actor->u7.u.hitPhase;
}

void vfUpdateQueuedReaction26(FightingMotionWorkPrefix *actor) {
    const SHEN_BYTE *const table = actor->animationTable;
    switch (actor->u7.u.hitPhase) {
    case 0: {
        const uint32_t offset = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x1c : 0x108;
        const uint16_t animation = ((uint16_t)((((uint16_t)(table[offset])) << 8U) | ((uint16_t)(table[offset + 1]))));
        actor->pendingAnimationId = animation;
        if (actor->currentReactionAnimation != animation)
            vfApplyHitReactionAndStartMotion(actor);
        ++actor->u7.u.hitPhase;
    }
    case 1: {
        const uint16_t current = actor->currentAnimationEndFrame;
        if (current < ((uint16_t)(vfScaleFrames(actor->animationScale, 10))))
            return;
        if ((actor->u12.groundContactFlags & 4U) == 0) {
            actor->u9.queuedAction = vfMakeAction(0);
            return;
        }
        actor->pendingAnimationId = 0x328;
        vfApplyHitReactionAndStartMotion(actor);
        actor->currentAnimationEndFrame = ((uint16_t)(vfScaleFrames(actor->animationScale, 10)));
        actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        ++actor->u7.u.hitPhase;
    }
    case 2:
        if ((actor->moveFlags & 1U) == 0)
            return;
        if ((actor->u12.groundContactFlags & 4U) == 0) {
            if (actor->contactPoints[actor->targetSlotIndex] < 4.0f) {
                const uint32_t offset = ((int8_t)(vfGetGuardLevelDifference(actor))) < 0 ? 0x2e : 0xf6;
                const int16_t animation = ((int16_t)((((uint16_t)(table[offset])) << 8U) | ((uint16_t)(table[offset + 1]))));
                actor->pendingAnimationId = ((uint32_t)(((int32_t)(animation))));
            } else {
                actor->pendingAnimationId = 0x31e;
            }
            break;
        }
    default:
        actor->pendingAnimationId = 0x327;
        break;
    }
    vfApplyHitReactionAndStartMotion(actor);
}

int32_t vfResolveAnimIdFor(FightingMotionWorkPrefix *actor, uint16_t offset) {
    switch (offset) {
    case 0xf6:
        return 0x524;
    case 0xf8:
        return 0x523;
    case 0xfa:
        return 0x528;
    case 0xfc:
        return 0x525;
    case 0xfe:
        return 0x529;
    case 0x100:
        return 0x526;
    case 0x102:
        return 0x52a;
    case 0x104:
        return 0x527;
    default:
        return vfReadAnimationTableWord(actor, offset);
    }
}

void vfUpdateDirectionalMoveAnimation(FightingMotionWorkPrefix *actor) {
    uint8_t flags;
    bool active;
    const uint8_t oldFlags = actor->u27.u1.moveAnimationFlags;
    const bool running = (actor->moveFlags & 0x40U) != 0;
    const bool guarded = (actor->hitStateFlags & 2U) != 0;
    uint16_t offset = running ? 0x40 : 0;
    uint8_t directionFlags = 0;
    switch (actor->u24.u.moveState) {
    case 0:
        directionFlags = 8;
        offset = running ? 0x132 : 0xf6;
        if (running) {
            actor->moveFlags &= ~0x40U;
            actor->motion->motionFlags &= ~0x80U;
        }
        break;
    case 1:
        offset = running || guarded ? 0x102 : 0x11c;
        directionFlags = 0x48;
        break;
    case 2:
        offset = running ? 0xfa : 0xfc;
        directionFlags = 0x40;
        break;
    case 3:
        offset = running && !guarded ? 0x116 : 0x100;
        directionFlags = 0x50;
        break;
    case 4:
        directionFlags = 0x10;
        offset = running ? 0x134 : 0xf8;
        if (running) {
            actor->moveFlags &= ~0x40U;
            actor->motion->motionFlags &= ~0x80U;
        }
        break;
    case 5:
        offset = running || guarded ? 0x100 : 0x116;
        directionFlags = 0x30;
        break;
    case 6:
        offset = running ? 0xfc : 0xfa;
        directionFlags = 0x20;
        break;
    case 7:
        offset = running && !guarded ? 0x11c : 0x102;
        directionFlags = 0x28;
        break;
    }
    flags = ((uint8_t)((oldFlags & 0x87U) | directionFlags));
    active = (actor->u10.hitStateFlags2 & 0x400U) != 0 && (actor->motion->motionFlags & 2U) == 0;
    if (active &&
        (actor->u27.u.moveAngleTableIndex == actor->u27.u.moveAngleTableIndex2 ||
            ((actor->inputFlags ^ actor->u27.u1.u.previousCameraControlFlags) & 0xf0U) == 0))
        return;
    if (actor->game->battleType == 2 && actor->contactPoints[((int8_t)(actor->target->slotIndex))] < 4.0f)
        actor->pendingAnimationId = ((uint16_t)(vfResolveAnimIdFor(actor, offset)));
    else
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(vfReadAnimationTableWord(actor, offset)))));
    vfSetContactKnockbackAcceleration(actor);
    if (active) {
        actor->u27.u.moveAngleTableIndex2 = actor->u27.u.moveAngleTableIndex;
        actor->u9.queuedAction = vfMakeAction(0);
        actor->u27.u1.previousMoveAnimationFlags = actor->u27.u1.moveAnimationFlags;
        actor->u27.u1.moveAnimationFlags = flags;
        vfApplyHitReactionAndStartMotion(actor);
    } else {
        vfApplyHitReactionAndStartMotion(actor);
        actor->u27.u1.previousMoveAnimationFlags = actor->u27.u1.moveAnimationFlags;
        actor->u27.u1.moveAnimationFlags = flags;
        actor->u9.queuedAction = vfMakeAction(0);
        actor->u27.u.moveAngleTableIndex2 = actor->u27.u.moveAngleTableIndex;
    }
}

void vfUpdateSimpleHitReaction(FightingMotionWorkPrefix *actor) {
    int16_t stun;
    const uint16_t animation = ((uint16_t)((actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)) & 0xfffU));
    if (MOTN_FindAnimationExtraRecord(animation, 3) != nullptr) {
        if ((actor->u10.hitStateFlags2 & 0x4040U) == 0x4040U)
            actor->facingAngleStep = 0;
        vfUpdateHitReactionFollowThrough(actor);
        return;
    }
    actor->reactionTimer = SHEN_FMA(0.5f, actor->knockbackStrength, actor->reactionTimer);
    --actor->hitStunFrames;
    stun = ((int16_t)(actor->hitStunFrames));
    switch (actor->u7.u.hitPhase) {
    default:
        actor->moveFlags |= 0x10U;
        if (actor->u9.queuedAction.resolve != 1) {
            actor->moveVelocity.x = actor->pendingKnockback.x * 1.0f;
            actor->moveVelocity.z = actor->pendingKnockback.z * 1.0f;
            actor->knockbackSlide.x = actor->pendingKnockback.x * 5.0f;
            actor->knockbackSlide.z = actor->pendingKnockback.z * 5.0f;
        }
        actor->pendingAnimationId = ((uint32_t)(((int32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))))));
        if (actor->pendingAnimationId != 0) {
            actor->knockbackAcceleration = actor->timeScale;
            if ((actor->fightStyleIndex >= 1 && actor->fightStyleIndex <= 4) || actor->fightStyleIndex == 16) {
                const uint32_t command = kVfHitReactionVoices[((uint32_t)(RandomInt())) & 7U];
                sondExecuteAICACommand(command, 0, 0);
            }
            vfApplyHitReactionAndRealign(actor);
        }
        ++actor->u7.u.hitPhase;
        return;
    case 1:
        if (actor->currentAnimationEndFrame < ((uint16_t)(actor->reactionMidFrame - 1U)))
            return;
        ++actor->u7.u.hitPhase;
    case 2: {
        const int16_t remaining = ((int16_t)(stun - ((int16_t)(actor->reactionEndFrame)) + ((int16_t)(actor->reactionMidFrame)) - 1));
        if (remaining >= 0) {
            actor->currentAnimationEndFrame = ((uint16_t)(actor->reactionMidFrame - 1U));
            actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
            return;
        }
        ++actor->u7.u.hitPhase;
    }
    case 3:
        if (((uint8_t)(vfGetBattleSoundMode())) == 0 && stun <= 0 && (actor->u10.hitStateFlags2 & 0x1000000U) == 0)
            actor->u10.hitStateFlags2 &= ~1U;
        return;
    }
}

void vfSelectFollowupActionAndApply(FightingMotionWorkPrefix *actor) {
    bool stopped;
    int32_t animation;
    float scale;
    uint8_t direction = actor->u27.u.moveAngleTableIndex;
    if (actor->followupState == 3 && (actor->inputFlags & 0xf0U) == 0) {
        actor->inputFlags = 0x20;
        direction = 0;
    }
    if (actor->followupState == 2)
        actor->inputFlags = 0;
    stopped = (actor->inputFlags & 0xf0U) == 0;

    if (stopped) {
        bool injured;
        if ((actor->hitStateFlags & 4U) != 0 || ((actor->hitStateFlags & 2U) != 0 && (actor->motion->motionFlags & 2U) == 0))
            return;
        injured = actor->fightStyleIndex == 0 && actor->currentHp < actor->maximumHp / 2;
        if ((actor->moveFlags & 0x400U) == 0)
            animation = injured ? 0x49f : vfReadAnimationTableWord(actor, 0x13e);
        else
            animation = injured ? 0x849e : vfReadAnimationTableWord(actor, 0x140);
        if (actor->followupState == 1)
            animation = ((uint16_t)(actor->defaultReactionAnimationId));
    } else {
        const bool special = (actor->motionFlags & 0x8000000U) != 0 && (actor->u29.followupReactionMode != 1 || (actor->hitStateFlags & 4U) != 0) &&
            (actor->followupState != 3 || (actor->hitStateFlags & 0x20000000U) != 0);
        if (actor->fightStyleIndex == 0 && direction == 4) {
            animation = actor->followupState == 1 ? 0x3a7 : 0x26d;
        } else {
            if (special && (actor->hitStateFlags & 2U) == 0)
                actor->facingAngle = ((uint16_t)(actor->facingAngle + kVfFollowupYawOffsets[direction]));
            animation = vfReadAnimationTableWord(actor, actor->followupState == 1 ? 0x13a : 0x13c);
        }
        if (special && (actor->motion->motionFlags & 2U) == 0 && (actor->hitStateFlags & 4U) == 0)
            return;
    }
    actor->pendingAnimationId = ((uint32_t)(animation));
    scale = actor->followupState == 1 ? 1.1999999f : 0.84999996f;
    actor->knockbackAcceleration = actor->timeScale * scale;
    actor->knockbackAcceleration *= actor->followupKnockbackAccelerationScale;
    actor->moveFlags &= ~0x40U;
    if (!stopped) {
        actor->hitStateFlags &= ~0x200000U;
        actor->u10.hitStateFlags2 &= ~0x200000U;
    }
    vfApplyHitReactionAndStartMotion(actor);
    actor->u9.queuedAction = vfMakeAction(0);
}

void vfUpdateDefaultReaction(FightingMotionWorkPrefix *actor) {
    const uint32_t state = actor->u10.hitStateFlags2;
    const uint32_t move = actor->moveFlags;
    if ((state & 0x200U) != 0 && (actor->currentReactionAnimation & 0xfffU) == ((uint16_t)(actor->defaultReactionAnimationId)))
        return;
    if ((actor->postReactionAnimationId == 0 && (move & 1U) != 0) || (actor->hitStateFlags & 0x2000U) != 0 || (state & 4U) == 0) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        vfApplyHitReactionAndStartMotion(actor);
    }
}

void vfUpdateImmediateHitReaction(FightingMotionWorkPrefix *actor) {
    actor->reactionTimer = SHEN_FMA(1.0f, actor->knockbackStrength, actor->reactionTimer);
    --actor->hitStunFrames;
    if (actor->u7.u.hitPhase == 0) {
        actor->moveFlags |= 0x10U;
        actor->moveVelocity.x = actor->pendingKnockback.x * 1.0f;
        actor->moveVelocity.z = actor->pendingKnockback.z * 1.0f;
        actor->knockbackSlide.x = actor->pendingKnockback.x * 5.0f;
        actor->knockbackSlide.z = actor->pendingKnockback.z * 5.0f;
        actor->pendingAnimationId = actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U);
        actor->knockbackAcceleration = actor->timeScale;
        vfApplyHitReactionAndStartMotion(actor);
        actor->u10.hitStateFlags2 |= 1U;
        if (actor->reactionWindowPhase == 0) {
            actor->attackWindowEndFrame = 1;
            actor->reactionMidFrame = 1;
            actor->reactionEndFrame = actor->reactionAnimationEndFrame;
        }
        ++actor->u7.u.hitPhase;
    } else if (actor->u7.u.hitPhase == 1 && actor->currentAnimationEndFrame == actor->reactionMidFrame) {
        actor->u9.queuedAction = vfMakeAction(0);
        actor->u10.hitStateFlags2 &= ~1U;
        actor->moveFlags &= ~0x10U;
    }
}

void vfUpdateFollowTargetFacing(FightingMotionWorkPrefix *actor) {
    bool secondary;
    int32_t animation;
    bool hitEvent;
    const float dx = actor->u2.contactCurrentPosition.x - actor->u28.followTargetPosition.x;
    const float dz = actor->u2.contactCurrentPosition.z - actor->u28.followTargetPosition.z;
    const int16_t targetYaw = ((int16_t)(ArcTan2Fixed(dx, dz)));
    const int16_t delta = ((int16_t)(targetYaw - actor->facingAngle));
    if (actor->facingQuadrantStep != -1)
        actor->forcedTurnState = 0;
    if (actor->forcedTurnState == 0) {
        if (delta > 2048)
            actor->forcedTurnState = 1;
        else if (delta < -2048)
            actor->forcedTurnState = 2;
    } else if (delta >= -2048 && delta <= 2048) {
        actor->forcedTurnState = 0;
    }
    if (actor->forcedTurnState == 1)
        actor->facingAngle = ((uint16_t)(actor->facingAngle + 2048U));
    if (actor->forcedTurnState == 2)
        actor->facingAngle = ((uint16_t)(actor->facingAngle - 2048U));
    secondary = actor->followupState != 1;
    animation = vfReadAnimationTableWord(actor, secondary ? 0x13c : 0x13a);
    hitEvent = (actor->hitStateFlags & 0x400U) != 0;
    if ((actor->motionFlags & 0x8000000U) == 0 || (actor->hitStateFlags & 4U) != 0 || (actor->motion->motionFlags & 2U) != 0 || (hitEvent != !secondary)) {
        actor->pendingAnimationId = ((uint32_t)(animation));
        actor->moveFlags &= ~0x40U;
        if (secondary)
            actor->knockbackAcceleration = actor->timeScale * 0.79999995f;
        vfApplyHitReactionAndStartMotion(actor);
        actor->u9.queuedAction = vfMakeAction(0);
    }
}

void vfUpdateCameraAssistStep(FightingMotionWorkPrefix *actor) {
    bool mirror;
    bool sector2;
    uint32_t offset;
    float scale;
    float dx;
    float dz;
    const uint16_t input = actor->inputFlags;
    if ((input & 0xc0U) == 0)
        return;
    {
FightingMotionWorkPrefix *const target = actor->target;
    mirror = (actor->moveFlags & 0x40U) != 0;
    sector2 = (input & 0x80U) != 0;
    offset = sector2 == mirror ? 0xfa : 0xfc;
    scale = 0.005f / actor->contactPoints[((int8_t)(target->slotIndex))];
    dx = (target->u2.contactCurrentPosition.x - actor->u2.contactCurrentPosition.x) * scale;
    dz = (target->u2.contactCurrentPosition.z - actor->u2.contactCurrentPosition.z) * scale;
    if ((input & 0x20U) != 0) {
        actor->u1.position.x += dx;
        actor->u1.position.z += dz;
    } else if ((input & 0x10U) != 0) {
        actor->u1.position.x -= dx;
        actor->u1.position.z -= dz;
    }
    if ((actor->u10.hitStateFlags2 & 0x400U) == 0 || (actor->motion->motionFlags & 2U) != 0) {
        actor->pendingAnimationId = ((uint32_t)(vfReadAnimationTableWord(actor, offset)));
        vfApplyHitReactionAndStartMotion(actor);
    }

}
}

void vfUpdateSynchronizedReaction(FightingMotionWorkPrefix *actor) {
    FightingMotionWorkPrefix *const target = actor->target;
    if (actor->u7.u.hitPhase == 0) {
        uint16_t targetRemaining;
        uint16_t ownRemaining;
        actor->pendingAnimationId = ((uint32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))));
        vfApplyHitReactionAndStartMotion(actor);
        targetRemaining = ((uint16_t)(target->attackWindowEndFrame - target->currentAnimationEndFrame));
        ownRemaining = ((uint16_t)(actor->attackWindowEndFrame - 1U));
        if (targetRemaining < ownRemaining)
            actor->currentAnimationEndFrame = ((uint16_t)(actor->attackWindowEndFrame - target->attackWindowEndFrame + target->currentAnimationEndFrame));
        actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        ++actor->u7.u.hitPhase;
    } else if (actor->u7.u.hitPhase == 1 && actor->currentAnimationEndFrame >= actor->reactionMidFrame) {
        if ((target->u10.hitStateFlags2 & 4U) != 0 || (target->u10.hitStateFlags2 & 0x100U) == 0)
            ++actor->u7.u.hitPhase;
        else
            --actor->currentAnimationEndFrame;
    } else if (actor->u7.u.hitPhase == 2 && actor->currentAnimationEndFrame >= actor->reactionEndFrame) {
        actor->u9.queuedAction = vfMakeAction(0);
    }
}

int32_t vfGetInputSector(uint32_t input) {
    uint8_t index;
    const uint16_t direction = input & 0xf0U;
    for (index = 0; index < 8; ++index)
        if (direction == kVfDirectionMasks[index])
            return index;
    return -1;
}

int32_t vfGetCameraRelativeInputSector(int16_t yaw) {
    const uint32_t angle = ((uint32_t)(ReturnCurrentFixed16Angle())) + ((uint32_t)(yaw)) + 0x1000U;
    return (((int16_t)(angle)) >> 13) & 7;
}

void vfPlayAmbientVoice() {
    if (!CVWK_IsSlotActive(nullptr)) {
        const uint32_t index = ((uint32_t)(RandomInt())) % 5U;
        CVWKRuntimeSlot *const voice = CVWK_OpenSequenceVoice(kVfAmbientVoices[index]);
        CVWK_SetVolume(voice, 0);
    }
}

void vfUpdateAlternateHitReaction(FightingMotionWorkPrefix *actor) {
    int16_t stun;
    actor->reactionTimer = SHEN_FMA(0.5f, actor->knockbackStrength, actor->reactionTimer);
    --actor->hitStunFrames;
    stun = ((int16_t)(actor->hitStunFrames));
    switch (actor->u7.u.hitPhase) {
    default:
        actor->motion->motionFlags &= ~8U;
        actor->moveFlags |= 0x10U;
        if (actor->u9.queuedAction.resolve != 1) {
            actor->moveVelocity.x = actor->pendingKnockback.x * 1.0f;
            actor->moveVelocity.z = actor->pendingKnockback.z * 1.0f;
            actor->knockbackSlide.x = actor->pendingKnockback.x * 5.0f;
            actor->knockbackSlide.z = actor->pendingKnockback.z * 5.0f;
        }
        actor->pendingAnimationId = ((uint32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))));
        if (actor->pendingAnimationId != 0) {
            actor->knockbackAcceleration = actor->timeScale;
            vfApplyHitReactionAndRealign(actor);
        }
        if ((actor->hitStateFlags & 0x10U) != 0) {
            vfBeginKnockbackRootMotion(actor);
            actor->moveVelocity.x += actor->pendingKnockback.x;
            actor->moveVelocity.y += actor->pendingKnockback.y;
            actor->moveVelocity.z += actor->pendingKnockback.z;
            vfRecalculateKnockbackFallFrames(actor);
        }
        ++actor->u7.u.hitPhase;
        return;
    case 1:
        if (actor->currentAnimationEndFrame < ((uint16_t)(actor->reactionMidFrame - 1U)))
            return;
        ++actor->u7.u.hitPhase;
    case 2: {
        const int16_t remaining = ((int16_t)(stun - ((int16_t)(actor->reactionEndFrame)) + ((int16_t)(actor->reactionMidFrame)) - 1));
        if (remaining >= 0) {
            actor->currentAnimationEndFrame = ((uint16_t)(actor->reactionMidFrame - 1U));
            actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
            return;
        }
        actor->moveFlags &= ~0x10U;
        ++actor->u7.u.hitPhase;
    }
    case 3:
        if (stun <= 0) {
            actor->u9.queuedAction = vfMakeAction(0);
            if ((actor->u10.hitStateFlags2 & 0x1000000U) == 0)
                actor->u10.hitStateFlags2 &= ~1U;
        }
        return;
    }
}

#if SHENMUE_IS_DEMO
void VF_NoOp_44() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_45() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_46() {
}
#endif

void vfUpdateTrackingSlide(FightingMotionWorkPrefix *actor) {
    uint8_t phase;
    FightingMotionWorkPrefix *const target = actor->target;
    phase = actor->u7.u.hitPhase;
    if (phase != 1 && phase != 2) {
        actor->pendingAnimationId = ((uint32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))));
        vfApplyHitReactionAndStartMotion(actor);
        actor->u5.trackedHitPosition = target->u2.contactCurrentPosition;
        ++actor->u7.u.hitPhase;
    }
    if (phase != 2) {
        int16_t yaw;
        float dx;
        float dz;
        float distance;
        Vector3 root;
        Vector3 rotated;
        float remaining;
        float step;
        if (actor->currentAnimationEndFrame < actor->trackingSlideStartFrame)
            return;
        yaw = actor->contactAngles[actor->targetSlotIndex];
        actor->trackedContactAngle = yaw;
        actor->moveFlags |= 0x200U;
        dx = actor->u5.trackedHitPosition.x - actor->u2.contactCurrentPosition.x;
        dz = actor->u5.trackedHitPosition.z - actor->u2.contactCurrentPosition.z;
        distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
        if (distance > actor->attackReach)
            dx *= actor->attackReach / distance;
        {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = actor->hitReactionScaleX;
    initialValue0.y = 0.0f;
    initialValue0.z = actor->hitReactionScaleZ;
    root = initialValue0;
}

        vfRotateRootTranslation(actor->contactAngles[actor->targetSlotIndex], &root, &rotated);
        remaining = ((float)(actor->attackWindowEndFrame)) - ((float)(actor->currentAnimationEndFrame)) + 1.0f;
        step = (dx - rotated.x) / remaining;
        actor->u22.u.trackingSlideStepX = step;
        actor->u22.u.trackingSlideStepZ = step;
        ++actor->u7.u.hitPhase;
    }
    if (actor->currentAnimationEndFrame > actor->attackWindowEndFrame) {
        actor->u9.queuedAction = vfMakeAction(0);
    } else {
        actor->u1.position.x += actor->u22.u.trackingSlideStepX;
        actor->u1.position.z += actor->u22.u.trackingSlideStepZ;
    }
}

void vfUpdateStandingHitReaction(FightingMotionWorkPrefix *actor) {
    int16_t stun;
    const uint32_t entryFlags = actor->u10.hitStateFlags2;
    const SHEN_BYTE *const table = actor->animationTable;
    FightingMotionWorkPrefix *const target = actor->target;
    actor->reactionTimer += 1.0f;
    --actor->hitStunFrames;
    stun = ((int16_t)(actor->hitStunFrames));
    if (actor->u9.queuedAction.resolve == 1)
        actor->pendingAnimationId = vfQueueCounterReaction(actor, target) ? 1U : 0U;
    switch (actor->u7.u.hitPhase) {
    case 1:
        goto CheckMiddle;
    case 2:
        goto HoldMiddle;
    case 3:
        goto FinishStun;
    default:
        actor->moveFlags |= 0x10U;
        actor->moveVelocity.x = actor->pendingKnockback.x * 1.0f;
        actor->moveVelocity.z = actor->pendingKnockback.z * 1.0f;
        actor->knockbackSlide.x = actor->pendingKnockback.x * 5.0f;
        actor->knockbackSlide.z = actor->pendingKnockback.z * 5.0f;
        actor->pendingAnimationId = actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U);
        if (actor->pendingAnimationId == 0) {
            const SHEN_BYTE *const entry = table + ((entryFlags & 8U) != 0 ? 20 : 16);
            actor->pendingAnimationId = ((uint32_t)(((int16_t)((((uint16_t)(entry[0])) << 8U) | ((uint16_t)(entry[1]))))));
        }
        vfApplyHitReactionAndStartMotion(actor);
        actor->u10.hitStateFlags2 |= 1U;
        if (actor->reactionWindowPhase == 0) {
            actor->attackWindowEndFrame = 1;
            actor->reactionMidFrame = 1;
            actor->reactionEndFrame = 1;
        } else {
            if (actor->reactionEndFrame > actor->reactionAnimationEndFrame)
                actor->reactionEndFrame = actor->reactionAnimationEndFrame;
            actor->currentAnimationEndFrame = actor->attackWindowEndFrame;
            actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        }
        ++actor->u7.u.hitPhase;
    }
CheckMiddle:
    if (actor->currentAnimationEndFrame < ((uint16_t)(actor->reactionMidFrame - 1U)))
        return;
    ++actor->u7.u.hitPhase;
HoldMiddle:
    if (((int16_t)(stun - ((int16_t)(actor->reactionEndFrame)) + ((int16_t)(actor->reactionMidFrame)) - 1)) >= 0) {
        actor->currentAnimationEndFrame = ((uint16_t)(actor->reactionMidFrame - 1U));
        actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
        goto CheckCounter;
    }
    ++actor->u7.u.hitPhase;
FinishStun:
    if (stun <= 0) {
        actor->u9.queuedAction = vfMakeAction(0);
        actor->u10.hitStateFlags2 &= ~1U;
        actor->moveFlags &= ~0x10U;
    }
CheckCounter:
    if (((int16_t)(target->lastHitMoveId)) != ((int32_t)(actor->u17.u.lastProcessedHitMoveId)) && (target->counterReactionFlags & 3U) != 0) {
        actor->pendingAnimationId = vfQueueCounterReaction(actor, target) ? 1U : 0U;
        if (actor->pendingAnimationId != 0) {
            actor->u9.queuedAction.resolve = 1;
            actor->u7.u.hitPhase = 3;
        }
    }
}

void vfUpdatePairedHitReactionState(FightingMotionWorkPrefix *actor) {
    FightingMotionWorkPrefix *const source = actor->u.hitSourceActor;
    actor->motion->motionFlags &= ~8U;
    switch (actor->u7.u.hitPhase) {
    default:
        actor->pendingAnimationId = ((uint32_t)(((int16_t)(actor->u9.queuedAction.opcode | (((uint16_t)(actor->u9.queuedAction.index)) << 8U)))));
        actor->knockbackAcceleration = actor->timeScale;
        vfApplyHitReactionAndRealign(actor);
        actor->u27.pairFacingAngleStep = source->facingAngleStep;
        actor->moveFlags |= 0x10U;
        actor->moveVelocity.z = 0.0f;
        actor->moveVelocity.y = 0.0f;
        actor->moveVelocity.x = 0.0f;
        ++actor->u7.u.hitPhase;
        return;
    case 1:
        if (actor->currentAnimationEndFrame < actor->knockbackAnimationEndFrame) {
            if ((actor->u10.hitStateFlags2 & 0x10U) != 0)
                vfSelectFallLandingMotion(actor);
            if ((source->u10.hitStateFlags2 & 0x40000U) == 0 && (actor->u10.hitStateFlags2 & 0x80000U) != 0 &&
                ((uint16_t)(actor->field332)) > actor->currentAnimationEndFrame) {
                actor->moveFlags &= ~0x10U;
                actor->action = vfMakeAction(0x1000000U);
                actor->u10.hitStateFlags2 &= ~0x40U;
                if ((actor->hitStateFlags & 0x40U) != 0) {
                    actor->u10.hitStateFlags2 |= 0x40U;
                    actor->facingAngleStep = (int16_t)0x8000;
                }
            }
            return;
        }
        actor->moveFlags &= ~8U;
        ++actor->u7.u.hitPhase;
    case 2: {
        if ((actor->moveFlags & 4U) != 0) {
            actor->currentAnimationEndFrame = actor->knockbackAnimationEndFrame;
            actor->u21.motionTransitionFrame = actor->currentAnimationEndFrame;
            return;
        }
        actor->u10.hitStateFlags2 &= ~0x10U;
        if ((actor->motionFlags & 1U) == 0) {
            uint16_t damage = ((uint8_t)(TruncateToInt32(actor->animationScale * actor->hitDamage))) >> 1U;
            if ((actor->u10.hitStateFlags2 & 0x4000U) != 0) {
                actor->hitStunFrames = ((uint8_t)(damage + actor->guardImpactAccum));
                actor->guardImpactAccum = 0;
            }
            if ((actor->hitFlags & 0xc00U) != 0) {
                actor->u7.u.hitPhase = 4;
                goto Phase4;
            }
            damage = (source->hitFlags & 0x400U) != 0 ? ((uint8_t)(((uint16_t)(source->skipAlignment)) >> 8U)) : source->hitDamage;
            if (damage == 0) {
                if ((actor->u10.hitStateFlags2 & 0x4000U) == 0) {
                    actor->moveFlags &= ~0x10U;
                    actor->u9.queuedAction = vfMakeAction(0);
                    actor->motion->motionFlags &= ~8U;
                    return;
                }
            } else {
                vfHandleImpactSfxAndDefeat(actor, ((int16_t)(damage)));
                if (actor->fightStyleIndex != 0 && actor->currentHp == 0) {
                    const uint32_t command = kVfHitReactionVoices[((uint32_t)(RandomInt())) & 7U];
                    sondExecuteAICACommand(command, 0, 0);
                }
            }
            if ((actor->u10.hitStateFlags2 & 0x4000U) == 0) {
    const VFReactionEvent * event;

                if (actor->currentHp != 0) {
                    actor->moveFlags &= ~0x10U;
                    actor->u9.queuedAction = vfMakeAction(0);
                    return;
                }
                event = vfFindReactionEvent(actor, 3);
                if (event) {
                    actor->queuedReactionEvent = ((int8_t)(event->event));
                    ++actor->u7.u.hitPhase;
                } else {
                    actor->action = vfMakeAction(0x0c000207U);
                }
                return;
            }
        }
        ++actor->u7.u.hitPhase;
    }
    case 3:
        if (actor->currentAnimationEndFrame >= actor->reactionAnimationEndFrame) {
            if ((actor->moveFlags & 0x20U) != 0 || actor->currentHp <= 0) {
                actor->u10.hitStateFlags2 |= 0x14000U;
                actor->u10.hitStateFlags2 &= ~0x80000U;
            } else {
                actor->action = vfMakeAction(0xd000000U);
            }
        }
        return;
    case 4:
    Phase4:
        if (actor->currentAnimationEndFrame >= actor->reactionAnimationEndFrame) {
            const uint16_t followup = actor->postReactionAnimationId;
            if (followup != 0 && followup != 0xffffU && (actor->hitFlags & 0xc00U) != 0)
                actor->action = vfMakeAction(followup + 0x10000000U);
            actor->moveFlags &= ~0x10U;
            actor->u9.queuedAction = vfMakeAction(0);
        }
        return;
    }
}

#elif !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vf_internal_dc.h"
#define VFR_TO_INT(type, value) ((type)(value))
#define VFR_MIN(left, right) ((right) < (left) ? (right) : (left))
#define VFR_MAX(left, right) ((left) < (right) ? (right) : (left))
#define VFR_MAX_T(type, left, right) (((type)(left)) < ((type)(right)) ? ((type)(right)) : ((type)(left)))
#define VFR_CLAMP_T(type, value, low, high) \
    (((type)(value)) < ((type)(low)) ? ((type)(low)) : ((type)(high)) < ((type)(value)) ? ((type)(high)) : ((type)(value)))
#define VFR_GATE(name) name
#define VFR_REF(actor) (actor)
#define VFR_FIELD_CAST(field, value) (value)
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/move_skill_retail_dc.h"

#if !MATCHING
void vfRotateRootTranslation(int32_t yaw, const Vector3 *input, Vector3 *output);
#endif
bool ApplyPendingHitReaction(VFActor *actor);
bool ApplyPendingHitReactionAlt(VFActor *actor);
bool ApplyPendingHitReactionRealignYaw(VFActor *actor);

bool VFCameraNeedsDamping() {
    return CAME_ShouldApplyDamping() != 0;
}

void vfUpdateMoveVelocityWithKnockback(VFActor *actor, float strength) {
    float ratio;
    float squaredRatio;
    MotionInformationWork *const motion = ((MotionInformationWork *)(actor->motion));
    if (motion)
        motion->playbackRate = strength;
    ratio = actor->knockbackAcceleration / strength;
    squaredRatio = ratio * ratio;
    actor->knockbackStrength = strength;
    actor->animationScale = 1.0f / strength;
    actor->moveVelocity.x *= ratio;
    actor->moveVelocity.y *= squaredRatio;
    actor->moveVelocity.z *= ratio;
    actor->knockbackAccelerationBias *= squaredRatio;
    actor->knockbackSlideX *= ratio;
    actor->knockbackSlideZ *= ratio;
    actor->pendingKnockback.x *= ratio;
    actor->pendingKnockback.y *= squaredRatio;
    actor->pendingKnockback.z *= ratio;
}

void vfRescaleReactionFrameWindows(VFActor *actor) {
    if (actor->animationScale == 1.0f)
        return;
#define VFR_RESCALE_FRAME(frame) \
    do { \
        if (((uint16_t)(frame)) != 1) \
            (frame) = VFR_FIELD_CAST(frame, ((int32_t)(((float)(((uint16_t)(frame)))) * actor->animationScale + 0.5f))); \
    } while (0)
    VFR_RESCALE_FRAME(actor->attackWindowEndFrame);
    VFR_RESCALE_FRAME(actor->reactionMidFrame);
    VFR_RESCALE_FRAME(actor->reactionEndFrame);
    VFR_RESCALE_FRAME(actor->reactionState02EndFrame);
    VFR_RESCALE_FRAME(actor->field314);
    VFR_RESCALE_FRAME(actor->midairRecoveryEndFrame);
    VFR_RESCALE_FRAME(actor->field330);
    VFR_RESCALE_FRAME(actor->fallLandingWindowStartFrame);
    VFR_RESCALE_FRAME(actor->knockbackAnimationStartParameter);
    VFR_RESCALE_FRAME(actor->knockbackAnimationEndFrame);
    VFR_RESCALE_FRAME(actor->fallLandingWindowEndFrame);
    VFR_RESCALE_FRAME(actor->reactionAnimationEndFrame);
    VFR_RESCALE_FRAME(actor->trackingSlideStartFrame);
    VFR_RESCALE_FRAME(actor->field324);
    VFR_RESCALE_FRAME(actor->FMW_U3_U pairActionTriggerFrame);
    VFR_RESCALE_FRAME(actor->pairPriorityAnimationFrame);
    if (actor->attackWindowEndFrame >= actor->reactionMidFrame) {
        const uint16_t width = ((uint16_t)(actor->reactionEndFrame - actor->reactionMidFrame));
        const uint16_t duration = ((uint16_t)(actor->reactionAnimationEndFrame));
        actor->reactionMidFrame = VFR_MIN(((uint16_t)(actor->attackWindowEndFrame + 1U)), duration);
        actor->reactionEndFrame = VFR_MIN(((uint16_t)(actor->reactionMidFrame + width)), duration);
    }
#undef VFR_RESCALE_FRAME
}

#if defined(SHENMUE_S1_SHC)
const SHEN_BYTE *g_vfFrameEventCursor;
void vfRunReactionProgram(VFActor *actor);

void vfclInitReactionProgramAndRunHandlers(VFActor *actor) {
    uint32_t animation;
    uint16_t frames;
    uint32_t flags;

    actor->postReactionAnimationId = 0;
    actor->reactionWindowPhase = 0;
    actor->facingAngleStep = 0;
    actor->reactionEventCount = 0;
    actor->stateFlags2 = 0;
    actor->reactionState02EndFrame = 0;
    actor->hitAttributeFlags = 0;
    actor->fallLandingWindowEndFrame = 0;
    actor->knockbackAnimationEndFrame = 0;
    actor->field32c = 0;
    actor->reactionRequestedMoveId = 0;
    actor->knockbackAnimationStartParameter = 0;
    actor->knockbackAnimationId = 0;

    animation = actor->pendingAnimationId;
    if ((uint16_t)animation == 0)
        return;
    animation &= 0xfff;
    g_vfFrameEventCursor = MOTN_GetMarkerData(animation);
    frames = MOTN_GetFrameCountFromAnimId(animation);
    actor->reactionAnimationEndFrame = frames;
    actor->reactionMidFrame = frames;
    actor->reactionEndFrame = frames;
    actor->attackWindowEndFrame = 1;

    actor->savedReactionStateFlags = actor->hitStateFlags2;
    actor->temporaryHitFlags = actor->hitFlags;
    actor->temporaryHitStateFlags = actor->hitStateFlags;
    actor->hitFlags = *(const uint32_t *)g_vfFrameEventCursor;
    actor->hitStateFlags = *(const uint32_t *)(g_vfFrameEventCursor + 8);

    *(uint16_t *)&actor->reactionMotionRestartMode = *(const uint16_t *)(g_vfFrameEventCursor + 4);
    actor->previousHitStateFlags = *(const uint16_t *)(g_vfFrameEventCursor + 6);
    g_vfFrameEventCursor += 12;

    flags = actor->hitFlags;
    flags &= ~0x200000U;
    if (flags & 0x40U)
        actor->facingAngleStep = (int16_t)0x8000;
    if ((flags & 0x100U) && (flags & 0x8000U))
        flags = (flags & ~0x8000U) | 0x10000U;
    actor->hitStateFlags2 = flags;
    actor->motionFlags = actor->hitStateFlags;
    FIGP_SetMode(actor->character, 0);
    vfRunReactionProgram(actor);
}
#else
bool vfclInitReactionProgramAndRunHandlers(VFActor *actor, bool mirrorReaction) {
    int32_t frameCount;
    uint32_t previousHitState;
    size_t targetIndex;
    VFCoreMotionState motionState;
    bool decoded;
    FightPoseWork *figp;
    VFCoreMotionDecodeInput decodeInput;
    VFCoreMotionGate motionGate;
    const uint16_t animationId = ((uint16_t)(actor->pendingAnimationId & 0x0fffU));
    const SHEN_BYTE *const reactionData = MOTN_GetReactionDataForAnimId(animationId);
    if (animationId == 0 || !reactionData)
        return false;
    frameCount = MOTN_GetFrameCountFromAnimId(animationId);
    if (frameCount <= 0)
        return false;
    previousHitState = actor->hitStateFlags2;
    targetIndex = ((size_t)(actor->targetSlotIndex));
    memset(&motionState, 0, sizeof(motionState));
    motionState.attackWindowEndFrame = 1;

    motionState.reactionEventTable = actor->reactionEventTable;
    motionState.counterReactionAnimationId = actor->counterReactionAnimationId;
    motionState.reactionStateId = actor->reactionStateId;
    motionState.fallLandingWindowStartFrame = actor->fallLandingWindowStartFrame;
    motionState.trackingSlideStartFrame = actor->trackingSlideStartFrame;
    motionState.knockbackTotalFrames = actor->knockbackTotalFrames;
    motionState.activeContactCount = actor->activeContactCount;
    motionState.hitParameter = actor->hitParameter;
    motionState.hitDirectionAngle = actor->hitDirectionAngle;
    motionState.midairRecoveryEndFrame = actor->midairRecoveryEndFrame;
    motionState.field324 = actor->field324;
    motionState.field332 = actor->field332;
    motionState.pairPriorityAnimationFrame = actor->pairPriorityAnimationFrame;
    motionState.pairFollowupActionWord = actor->FMW_U3_U pairFollowupActionWord;
    motionState.pairActionTriggerFrame = actor->FMW_U3_U pairActionTriggerFrame;
    motionState.pairContactPriority = actor->pairContactPriority;
    motionState.attackReach = actor->attackReach;
    motionState.hitReactionScaleX = actor->hitReactionScaleX;
    motionState.hitReactionScaleZ = actor->hitReactionScaleZ;
    motionState.knockbackReactionTime = actor->knockbackReactionTime;
    motionState.knockbackAccelerationBias = actor->knockbackAccelerationBias;
    motionState.knockbackAcceleration = actor->knockbackAcceleration;
    motionState.moveId = actor->moveId;
    motionState.guardState = actor->guardState;
    motionState.hitDamage = actor->hitDamage;
    motionState.hitGuardType = actor->hitGuardType;
    motionState.hitStunOverride = actor->hitStunOverride;
    motionState.hitHeightClass = actor->hitHeightClass;
    motionState.hitHeightClass2 = actor->hitHeightClass2;
    motionState.skipAlignment = actor->skipAlignment;
    motionState.field314 = actor->field314;
    motionState.field330 = actor->field330;
    motionState.field322Low = ((uint8_t)(actor->field322));
    figp = FIGP_GetWork(actor->character);
    if (figp)
        figp->mode = 0;
    decodeInput.reactionData = reactionData;
    decodeInput.animationId = animationId;
    decodeInput.frameCount = ((uint16_t)(frameCount));
    decodeInput.pendingAnimationId = ((uint16_t)(actor->pendingAnimationId));
    decodeInput.animationScale = actor->animationScale;
    decodeInput.contactDistance = actor->FMW_U6 contactPoints[targetIndex];
    decodeInput.guardStat = ((uint8_t)(actor->guardStat));
    decodeInput.pairedFightStyleIndex = actor->pairedActor ? ((int16_t)(actor->pairedActor->fightStyleIndex)) : ((int16_t)(-1));
    decodeInput.mirrorReaction = mirrorReaction;
    decodeInput.knockbackStrength = actor->knockbackStrength;
    decodeInput.knockbackGravityScale = actor->game ? actor->game->knockbackGravityScale : 0.0f;
    motionGate = VFCore_DecodeNativeMotion(&decodeInput, &(motionState));
    decoded = motionGate == VFR_GATE(Ready);

    actor->temporaryHitFlags = actor->hitFlags;
    actor->temporaryHitStateFlags = actor->hitStateFlags;
    actor->knockbackAccelerationBias = motionState.knockbackAccelerationBias;
    actor->postReactionAnimationId = motionState.postReactionAnimationId;
    actor->reactionWindowPhase = ((int8_t)(motionState.reactionWindowPhase));
    actor->field32c = 0;
    actor->savedReactionStateFlags = previousHitState;
    actor->hitFlags = motionState.hitFlags;
    actor->hitStateFlags = motionState.hitStateFlags;
    actor->hitStateFlags2 = motionState.hitStateFlags2;
    actor->motionFlags = motionState.motionFlags;
    actor->stateFlags2 = motionState.stateFlags2;
    actor->counterReactionAnimationId = motionState.counterReactionAnimationId;
    actor->reactionStateId = motionState.reactionStateId;
    actor->reactionAnimationEndFrame = ((int16_t)(motionState.reactionAnimationEndFrame));
    actor->reactionMidFrame = motionState.reactionMidFrame;
    actor->reactionEndFrame = motionState.reactionEndFrame;
    actor->attackWindowEndFrame = motionState.attackWindowEndFrame;
    actor->fallLandingWindowStartFrame = motionState.fallLandingWindowStartFrame;
    actor->fallLandingWindowEndFrame = motionState.fallLandingWindowEndFrame;
    actor->knockbackAnimationStartParameter = motionState.knockbackAnimationStartParameter;
    actor->knockbackAnimationEndFrame = motionState.knockbackAnimationEndFrame;
    actor->trackingSlideStartFrame = motionState.trackingSlideStartFrame;
    actor->knockbackTotalFrames = motionState.knockbackTotalFrames;
    actor->field332 = motionState.field332;
    actor->facingAngleStep = motionState.facingAngleStep;
    actor->previousHitStateFlags = motionState.previousHitStateFlags;
    actor->hitParameter = motionState.hitParameter;
    actor->hitDirectionAngle = motionState.hitDirectionAngle;
    actor->reactionState02EndFrame = motionState.reactionState02EndFrame;
    actor->midairRecoveryEndFrame = motionState.midairRecoveryEndFrame;
    actor->field324 = motionState.field324;
    actor->pairPriorityAnimationFrame = motionState.pairPriorityAnimationFrame;
    actor->knockbackAnimationId = motionState.knockbackAnimationId;
    actor->FMW_U3_U pairFollowupActionWord = motionState.pairFollowupActionWord;
    actor->FMW_U3_U pairActionTriggerFrame = motionState.pairActionTriggerFrame;
    actor->pairContactPriority = motionState.pairContactPriority;
    actor->activeContactCount = motionState.activeContactCount;
    actor->attackReach = motionState.attackReach;
    actor->hitReactionScaleX = motionState.hitReactionScaleX;
    actor->hitReactionScaleZ = motionState.hitReactionScaleZ;
    actor->knockbackReactionTime = motionState.knockbackReactionTime;
    actor->knockbackAcceleration = motionState.knockbackAcceleration;
    actor->moveId = motionState.moveId;
    actor->guardState = motionState.guardState;
    actor->hitDamage = motionState.hitDamage;
    actor->hitGuardType = motionState.hitGuardType;
    actor->reactionEventCount = ((int8_t)(motionState.reactionEventCount));
    actor->reactionRequestedMoveId = motionState.reactionRequestedMoveId;
    actor->hitAttributeFlags = motionState.hitAttributeFlags;
    actor->hitStunOverride = motionState.hitStunOverride;
    actor->hitHeightClass = motionState.hitHeightClass;
    actor->hitHeightClass2 = motionState.hitHeightClass2;
    actor->reactionMotionRestartMode = motionState.reactionMotionRestartMode;
    actor->field2e1 = motionState.field2e1;
    actor->skipAlignment = motionState.skipAlignment;
    actor->field314 = motionState.field314;
    actor->field330 = motionState.field330;
    actor->field322 = ((int16_t)((((uint16_t)(actor->field322)) & 0xff00U) | motionState.field322Low));
    if (motionState.frameEventProgram) {
        actor->reactionEventTable = motionState.reactionEventTable;
        actor->reactionProgramStart = ((SHEN_BYTE *)(motionState.frameEventProgram));
        actor->reactionProgram = actor->reactionProgramStart;
        actor->reactionProgramCounter = actor->reactionProgram;
    }
    if (motionState.mirrorReaction)
        actor->moveFlags |= 0x40U;
    else
        actor->moveFlags &= ~0x40U;
    return decoded;
}
#endif

uint32_t ReadVFEventU32(const SHEN_BYTE *data) {
    uint32_t value = SHEN_ZERO;
    memcpy(&value, data, sizeof(value));
    return value;
}

float ReadVFFrameEventFixed16(const SHEN_BYTE *data) {
    const uint32_t value = (((uint32_t)(VFR_TO_INT(uint8_t, data[0]))) << 24U) | (((uint32_t)(VFR_TO_INT(uint8_t, data[1]))) << 16U) |
        (((uint32_t)(VFR_TO_INT(uint8_t, data[2]))) << 8U) | VFR_TO_INT(uint8_t, data[3]);
    return ((float)(((int32_t)(value)))) / 65536.0f;
}

uint16_t NextVFFrameEventRandomWord() {
    return ((uint16_t)(RandomInt()));
}

VFStageObject *VFFrameEventStageObject(const VFActor *actor) {
    if (actor->stageHitObjectIndex < 0 || ((size_t)(actor->stageHitObjectIndex)) >= sizeof(g_vfStageObjs) / sizeof(g_vfStageObjs[0])) {
        return nullptr;
    }
    return g_vfStageObjs[((size_t)(actor->stageHitObjectIndex))];
}

VOBJ *vfAssignStageObjVelocityXZ(int32_t index, int16_t velocityXZ) {
    int16_t folded;
    double speed;
    float z;
    VFStageObject *object = &(*g_vfStageObjs[index]);
    ResetStageObjectMotion(&((*object)));
    folded = ((uint16_t)(velocityXZ)) <= 0x8000U ? velocityXZ : ((int16_t)(-velocityXZ));
    speed = 0.5 - ((double)(object->VFSO_U2 object->timeScale)) * 0.0166;
    z = ((float)(((double)(-sin_fixed16(((int16_t)(0x4000 - folded))))) * speed));
    g_vfStageObjs[index]->VFSO_U8 localVelocity.x = ((float)(((double)(-sin_fixed16(velocityXZ))) * speed));
    g_vfStageObjs[index]->VFSO_U8 localVelocity.y = 0.2f;
    g_vfStageObjs[index]->VFSO_U8 localVelocity.z = z;
    if ((object->VFSO_U2 object->VFSAW_U1 entityFlags & 0x380U) != 0)
        object->VFSO_U3 stateFlags |= 2U;
    return object->VFSO_U2 object;
}

bool vfProcessHitStateAndMovement(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);

#if defined(SHENMUE_S1_SHC)
static const uint32_t kVFFrameEventSoundRows[12][8] = {
#else
static SHEN_CONSTEXPR const uint32_t kVFFrameEventSoundCommands[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
#endif
    {0x000377abU, 0x000009a9U, 0x000209a9U, 0x003476abU, 0x003c76abU, 0, 0, 0},
    {0x000477abU, 0x000209a9U, 0x000309a9U, 0x003276abU, 0x003276abU, 0, 0, 0},
    {0x000077abU, 0x000709a9U, 0x000409a9U, 0x003976abU, 0x003b76abU, 0, 0, 0},
    {0x000177abU, 0x000409a9U, 0, 0x003a76abU, 0x003f76abU, 0, 0, 0},
    {0x000577abU, 0x000909a9U, 0x000109a9U, 0, 0x003e76abU, 0, 0, 0},
    {0x000277abU, 0x000509a9U, 0x000509a9U, 0, 0, 0, 0, 0},
    {0x000877abU, 0x000609a9U, 0, 0, 0, 0, 0, 0},
#if defined(SHENMUE_S1_SHC)
    {0x000777abU},
    {0x000677abU},
    {0x000777abU},
    {0x000b77abU, 0x000a09a9U, 0x000709a9U},
    {0x000c77abU, 0, 0x000b09a9U}
#endif
};

#if defined(SHENMUE_S1_SHC)
static const uint32_t *const kVFFrameEventSoundCommands[19] = {
    nullptr, kVFFrameEventSoundRows[0], kVFFrameEventSoundRows[1], kVFFrameEventSoundRows[2],
    kVFFrameEventSoundRows[3], kVFFrameEventSoundRows[4], kVFFrameEventSoundRows[5], kVFFrameEventSoundRows[6],
    kVFFrameEventSoundRows[7], kVFFrameEventSoundRows[8], kVFFrameEventSoundRows[8], kVFFrameEventSoundRows[8],
    kVFFrameEventSoundRows[8], kVFFrameEventSoundRows[9], kVFFrameEventSoundRows[10], kVFFrameEventSoundRows[11],
    kVFFrameEventSoundRows[11], kVFFrameEventSoundRows[11], kVFFrameEventSoundRows[11]};
#endif

#if defined(SHENMUE_S1_SHC)
#pragma inline(VFFrameEventSoundStyleGroup)
#endif
size_t VFFrameEventSoundStyleGroup(uint8_t fightStyleIndex) {
    switch (fightStyleIndex) {
    case 0:
        return 0;
    case 20:
    case 28:
    case 29:
        return 1;
    case 6:
    case 27:
        return 2;
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 14:
    case 15:
    case 30:
    case 31:
    case 34:
    case 35:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 45:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
        return 3;
    case 5:
    case 13:
    case 17:
    case 18:
    case 19:
    case 33:
    case 46:
        return 4;
    default:
        return 7;
    }
}

int32_t vfScaleFrames(float scale, uint16_t frames) {
    return scale == 1.0f || frames == 1 ? frames : ((int32_t)(((float)(frames)) * scale + 0.5f));
}

#if defined(SHENMUE_S1_SHC)
void vfPlayActorSound(uint32_t command, VFActor *actor);

static uint16_t g_vfFrameEventTime;

#define VF_FRAME_WORD(offset) (*(const uint32_t *)(g_vfFrameEventCursor + (offset)))
#define VF_FRAME_HALF(offset) (*(const uint16_t *)(g_vfFrameEventCursor + (offset)))
#define VF_FRAME_PARAMETER (*(const int8_t *)(g_vfFrameEventCursor + 3))
#define VF_FRAME_ADVANCE(actor, size) (*(SHEN_BYTE **)&(actor)->reactionProgramCounter += (size))
#define VF_FRAME_SKIP(actor, size) VF_FRAME_ADVANCE(actor, size)
#define VF_FRAME_RANDOM() ((uint16_t)RandomInt())
#define VF_FRAME_TOGGLE_FLAG 0x08000000U
#define VF_FRAME_BE16(offset) \
    ((int16_t)(((uint32_t)*(const int8_t *)(g_vfFrameEventCursor + (offset)) << 8) | *(const uint8_t *)(g_vfFrameEventCursor + (offset) + 1)))
#define VF_FRAME_FIXED(offset) \
    ((float)(int32_t)(((uint32_t)VF_FRAME_BE16(offset) << 16) | (uint16_t)VF_FRAME_BE16((offset) + 2)) / 65536.0f)
#else
#define VF_FRAME_WORD(offset) ReadVFEventU32(cursor + (offset))
#define VF_FRAME_HALF(offset) ((uint16_t)((uint8_t)cursor[(offset)] | ((uint16_t)(uint8_t)cursor[(offset) + 1] << 8)))
#define VF_FRAME_PARAMETER ((int8_t)cursor[3])
#define VF_FRAME_ADVANCE(actor, size) ((actor)->reactionProgramCounter = (SHEN_BYTE *)(cursor + (size)))
#define VF_FRAME_SKIP(actor, size) ((actor)->reactionProgramCounter = (SHEN_BYTE *)(actor)->reactionProgramCounter + (size))
#define VF_FRAME_RANDOM() NextVFFrameEventRandomWord()
#define VF_FRAME_TOGGLE_FLAG 0x00004000U
#define VF_FRAME_FIXED(offset) ReadVFFrameEventFixed16(cursor + (offset))
#endif

bool vfFrameToggleReactionFlag(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->hitStateFlags2 ^= 0x00200000U;
    actor->reactionProgramCounter = (SHEN_BYTE *)actor->reactionProgramCounter + 4;
    return false;
}

bool vfFrameResetState(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    ((MotionInformationWork *)actor->motion)->motionFlags &= ~8U;
#if defined(SHENMUE_S1_SHC)
    *(VFActionBitsType *)&actor->action = 0x0d000000U;
    actor->hitStunFrames = 0;
    VF_FRAME_ADVANCE(actor, 4);
#else
    cursor += 4;
    actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
    actor->hitStunFrames = 0;
    memset(&actor->action, 0, sizeof(actor->action));
    actor->action.state = 13;
#endif
    return false;
}

void vfclSetupAirborneHit(VFActor *actor);

bool vfFrameSetKnockbackVelocity(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    VFMAData *game = actor->game;
    VFActor *pair = actor->pairedActor;
    int16_t angle = (int16_t)VF_FRAME_HALF(4);
    int16_t relative;
    float sine, cosine;
    float horizontal, vertical;

    if (actor->moveFlags & 0x40)
        angle = -angle;
    relative = -angle;
    relative += actor->facingAngle;
    sine = CalculateFixedSine(-relative);
    cosine = -CalculateFixedCosine(-relative);
    horizontal = pair->knockbackStrength * VF_FRAME_FIXED(8);
    vertical = VF_FRAME_FIXED(12) * pair->knockbackStrength;
    actor->moveVelocity.x = sine * horizontal;
    actor->moveVelocity.z = cosine * horizontal;
    actor->moveVelocity.y = pair->knockbackStrength * pair->knockbackStrength * game->knockbackGravityScale * vertical;
    vfclSetupAirborneHit(actor);
    VF_FRAME_ADVANCE(actor, 16);
    return false;
#else
    int16_t relative;
    float scale;
    float horizontal;
    VFActor *const pair = actor->pairedActor;
    MotionInformationWork *const motion = ((MotionInformationWork *)(actor->motion));
    int16_t angle = ((int16_t)(VFR_TO_INT(uint8_t, cursor[4]) | (((uint16_t)(VFR_TO_INT(uint8_t, cursor[5]))) << 8U)));
    if ((actor->moveFlags & 0x40U) != 0)
        angle = ((int16_t)(-angle));
    relative = ((int16_t)(angle - actor->facingAngle));
    scale = pair->knockbackStrength;
    horizontal = ReadVFFrameEventFixed16(cursor + 8) * scale;
    actor->moveVelocity.x = horizontal * sin_fixed16(relative);
    actor->moveVelocity.z = -horizontal * sin_fixed16(fixed16_cosine_angle(((uint16_t)(relative))));
    actor->moveVelocity.y = (scale * scale * actor->game->knockbackGravityScale) * (ReadVFFrameEventFixed16(cursor + 12) * scale);
    if ((actor->moveFlags & 4U) == 0) {
        actor->position.y = actor->FMWP_U2 contactCurrentPosition.y;
        if ((actor->skipAlignment & 1) == 0) {
            actor->position.x = actor->FMWP_U2 contactCurrentPosition.x;
            actor->position.z = actor->FMWP_U2 contactCurrentPosition.z;
        }
    }
    actor->hitStateFlags2 |= 0x10U;
    actor->moveFlags |= 0x0cU;
    motion->motionFlags |= 0x400U;
    cursor += 16;
    actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
    return false;
#endif
}

bool vfFrameSetReactionFlags(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->hitStateFlags2 |= VF_FRAME_WORD(4);
    VF_FRAME_SKIP(actor, 8);
    return false;
}

bool vfFrameMaskReactionFlags(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->hitStateFlags2 &= VF_FRAME_WORD(4);
    VF_FRAME_SKIP(actor, 8);
    return false;
}

bool vfFrameToggleReactionFlags(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->hitStateFlags2 ^= VF_FRAME_WORD(4);
    VF_FRAME_SKIP(actor, 8);
    return false;
}

bool VFActor_ProcessStepGuardImpact(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);

bool vfFramePlaySound(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    const uint32_t *commands;
    uint32_t command;
    uint32_t group;
    int8_t table;
    if (CVWK_IsSlotActive(nullptr) || actor->game->voiceCodeIndex != -1 || (actor->game->flags & PlayerAggro)) {
        VF_FRAME_ADVANCE(actor, 4);
        return false;
    }
    table = VF_FRAME_PARAMETER;
    if (table > 0 && table <= 18) {
        commands = kVFFrameEventSoundCommands[table];
        group = VFFrameEventSoundStyleGroup(actor->fightStyleIndex);
        command = commands[group];
        if (command)
            vfPlayActorSound(command, actor);
    }
    VF_FRAME_ADVANCE(actor, 4);
    return false;
#else
    VFMAData *game;
    bool dialogueActive = false;
    dialogueActive = g_pCVWK->slots[0].callback || g_pCVWK->slots[1].callback;
    game = &(*actor->game);
    if (!dialogueActive && game->voiceCodeIndex == -1 && (game->flags & PlayerAggro) == 0) {
        const size_t table = VFR_TO_INT(uint8_t, cursor[3]);
        const size_t styleGroup = VFFrameEventSoundStyleGroup(actor->fightStyleIndex);
        const uint32_t command =
            table < (sizeof(kVFFrameEventSoundCommands) / sizeof((kVFFrameEventSoundCommands)[0])) ? kVFFrameEventSoundCommands[table][styleGroup] : 0;
        if (command && actor->character && (game->flags & (PlayerAggro | FreeBattleIntroActive)) == 0) {
            SNDWrapper(command, 5U, actor->character);
        }
    }
    cursor += 4;
    actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
    return false;
#endif
}

bool vfFrameQueueRandomReaction(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    uint16_t threshold;
    if ((threshold = VF_FRAME_HALF(4)) == 0 || threshold < VF_FRAME_RANDOM()) {
#else
    uint16_t threshold = VF_FRAME_HALF(4);
    if (threshold == 0 || threshold < VF_FRAME_RANDOM()) {
#endif
        actor->queuedReactionEvent = 31;
        actor->queuedReactionAnimationId = VF_FRAME_HALF(6);
        return true;
    }
    VF_FRAME_ADVANCE(actor, 8);
    return false;
}

bool vfFrameSetReactionToggle(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    if (VF_FRAME_PARAMETER == 0)
        actor->hitStateFlags2 |= VF_FRAME_TOGGLE_FLAG;
    else
        actor->hitStateFlags2 &= ~VF_FRAME_TOGGLE_FLAG;
    VF_FRAME_SKIP(actor, 4);
    return false;
}

bool vfFrameSetCameraShake(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    if (actor->currentAnimationEndFrame == g_vfFrameEventTime) {
        float shake = VF_FRAME_FIXED(4);
        if (actor->slotIndex == (uint8_t)actor->game->playerSlot)
            shake *= actor->game->playerReactionCameraScale + 1.5f;
        if ((actor->game->flags & FreeBattleIntroActive) == 0)
            CAME_SetShakeParameters(0.0f, shake, 0.5f);
    }
    VF_FRAME_ADVANCE(actor, 8);
    return false;
#else
    const int32_t eventFrame = vfScaleFrames(actor->animationScale, ReadPackedU16(((const uint8_t *)(cursor))));
    if (actor->currentAnimationEndFrame == eventFrame) {
        float shake = ReadVFFrameEventFixed16(cursor + 4);
        VFMAData *game = &(*actor->game);
        if (actor->slotIndex == ((uint8_t)(game->playerSlot))) {
            shake *= game->playerReactionCameraScale + 1.5f;
        }
        if ((game->flags & FreeBattleIntroActive) == 0)
            CAME_SetShakeParameters(0.0f, shake, 0.5f);
    }
    cursor += 8;
    actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
    return false;
#endif
}

bool vfFrameIncrementGuardStat(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    if (((uint8_t)(actor->guardStat)) < 8U)
        ++actor->guardStat;
    actor->reactionProgramCounter = (SHEN_BYTE *)actor->reactionProgramCounter + 4;
    return false;
}

bool vfFrameSkip17(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = (SHEN_BYTE *)actor->reactionProgramCounter + 4;
    return false;
}

bool vfFrameSetHitStun(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->hitStunFrames = VF_FRAME_HALF(4);
    VF_FRAME_SKIP(actor, 8);
    return false;
}

bool vfFrameResetReactionResume(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    if (actor->currentAnimationEndFrame == g_vfFrameEventTime)
#else
    const int32_t eventFrame = vfScaleFrames(actor->animationScale, ReadPackedU16((const uint8_t *)cursor));
    if (actor->currentAnimationEndFrame == eventFrame)
#endif
        actor->reactionResumeProgramCounter = nullptr;
    VF_FRAME_ADVANCE(actor, 8);
    return false;
}

bool vfFrameSetFacingStep(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    actor->facingAngleStep = VF_FRAME_HALF(4);
    actor->hitStateFlags2 |= 0x00000040U;
#else
    actor->hitStateFlags2 |= 0x00000040U;
    actor->facingAngleStep = VF_FRAME_HALF(4);
#endif
    VF_FRAME_SKIP(actor, 8);
    return false;
}

bool vfFrameQueueGroundReaction(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    uint8_t skip = 0;
    if (VF_FRAME_PARAMETER == 0)
        skip = 1;
    if ((actor->groundContactFlags & 1) != 0)
        skip ^= 1;
    if (!skip) {
        actor->queuedReactionEvent = 31;
        actor->queuedReactionAnimationId = VF_FRAME_HALF(4);
        return true;
    }
    VF_FRAME_ADVANCE(actor, 8);
    return false;
#else
    const bool parameter = VFR_TO_INT(uint8_t, cursor[3]) != 0;
    const bool grounded = (actor->groundContactFlags & 1) != 0;
    if (grounded == parameter) {
        cursor += 8;
        actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
        return false;
    }
    actor->queuedReactionEvent = 31;
    actor->queuedReactionAnimationId = ((uint16_t)(VFR_TO_INT(uint8_t, cursor[4]) | (((uint16_t)(VFR_TO_INT(uint8_t, cursor[5]))) << 8U)));
    return true;
#endif
}

bool vfFrameQueueContactAction(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    if ((VF_FRAME_WORD(4) & actor->contactDecisionMask) != 0 &&
        VF_FRAME_FIXED(12) >= actor->FMW_U6 contactPoints[((size_t)(actor->targetSlotIndex))]) {
#if defined(SHENMUE_S1_SHC)
        *(VFActionBitsType *)&actor->nextAction = VF_FRAME_WORD(8);
#else
        actor->nextAction = vfMakeAction(VF_FRAME_WORD(8));
#endif
    }
    VF_FRAME_ADVANCE(actor, 16);
    return false;
}

bool vfFrameSetMotionFlags(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->motionFlags |= VF_FRAME_WORD(4);
    VF_FRAME_SKIP(actor, 8);
    return false;
}

bool vfFrameMaskMotionFlags(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->motionFlags &= VF_FRAME_WORD(4);
    VF_FRAME_SKIP(actor, 8);
    return false;
}

bool vfFrameExecuteSoundCommand(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
#if defined(SHENMUE_S1_SHC)
    vfPlayActorSound(VF_FRAME_WORD(4), actor);
#else
    const uint32_t command = VF_FRAME_WORD(4);
    if (actor->character && (actor->game->flags & (PlayerAggro | FreeBattleIntroActive)) == 0) {
        SNDWrapper(command, 5U, actor->character);
    }
#endif
    VF_FRAME_ADVANCE(actor, 8);
    return false;
}

bool vfFrameSpawnGroundImpact(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);

bool VFM_vfStageObjectResetAndActivateForChara(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    cursor += 4;
    actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
    vfStageObjectResetAndActivateForChara(actor->stageHitObjectIndex, actor->character);
    return false;
}

bool VFM_vfResetStageObjectMotion(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    cursor += 4;
    actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
    ResetStageObjectMotion(&(*VFFrameEventStageObject(actor)));
    return false;
}

bool VFM_vfSetFacingAng(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    cursor += 4;
    actor->reactionProgramCounter = ((SHEN_BYTE *)(cursor));
    (void)vfAssignStageObjVelocityXZ(actor->stageHitObjectIndex, ((int16_t)(actor->temporaryFacingAngle)));
    return false;
}

bool vfFrameSkip04(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip10(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip12(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip16(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip18(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip21(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip24(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip26(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip27(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip28(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip31(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip33(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip34(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip35(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip36(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip37(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip38(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip39(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip40(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip41(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip42(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip43(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
bool vfFrameSkip44(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);

typedef bool (*VFFrameEventHandler)(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor);
static const VFFrameEventHandler g_vfFrameEventHandlers[49] = {
    vfProcessHitStateAndMovement, vfFrameToggleReactionFlag, vfFrameResetState, vfFrameSetKnockbackVelocity,
    vfFrameSkip04, vfFrameSetReactionFlags, vfFrameMaskReactionFlags, vfFrameToggleReactionFlags,
    VFActor_ProcessStepGuardImpact, vfFramePlaySound, vfFrameSkip10, vfFrameQueueRandomReaction,
    vfFrameSkip12, vfFrameSetReactionToggle, vfFrameSetCameraShake, vfFrameIncrementGuardStat,
    vfFrameSkip16, vfFrameSkip17, vfFrameSkip18, vfFrameSetHitStun,
    vfFrameResetReactionResume, vfFrameSkip21, vfFrameSetFacingStep, vfFrameQueueGroundReaction,
    vfFrameSkip24, vfFrameQueueContactAction, vfFrameSkip26, vfFrameSkip27,
    vfFrameSkip28, vfFrameSetMotionFlags, vfFrameMaskMotionFlags, vfFrameSkip31,
    vfFrameExecuteSoundCommand, vfFrameSkip33, vfFrameSkip34, vfFrameSkip35,
    vfFrameSkip36, vfFrameSkip37, vfFrameSkip38, vfFrameSkip39,
    vfFrameSkip40, vfFrameSkip41, vfFrameSkip42, vfFrameSkip43,
    vfFrameSkip44, vfFrameSpawnGroundImpact, VFM_vfStageObjectResetAndActivateForChara, VFM_vfResetStageObjectMotion,
    VFM_vfSetFacingAng
};

void ConsumeVFFrameEvents(VFActor *actor) {
#if !defined(SHENMUE_S1_SHC)
    if (actor->reactionProgramCounter == nullptr)
        return;
#endif
    for (;;) {
        int32_t eventFrame;
        uint8_t command;
        const SHEN_BYTE *cursor = (const SHEN_BYTE *)actor->reactionProgramCounter;
#if defined(SHENMUE_S1_SHC)
        if (!cursor)
            return;
#endif
        eventFrame = vfScaleFrames(actor->animationScale, ReadPackedU16((const uint8_t *)cursor));
#if defined(SHENMUE_S1_SHC)
        g_vfFrameEventTime = (uint16_t)eventFrame;
        g_vfFrameEventCursor = cursor;
#endif
        if (actor->currentAnimationEndFrame < (uint16_t)eventFrame) {
            vfProcessHitStateAndMovement(actor, cursor);
            return;
        }
        command = (uint8_t)cursor[2];
        if (command >= 49 || g_vfFrameEventHandlers[command](actor, cursor))
            return;
    }
}

uint16_t VFAnimationTableValue(const VFActor *actor, size_t offset) {
    if (!actor->animationTable)
        return 0;
    return ((uint16_t)((((uint16_t)(actor->animationTable[offset])) << 8U) | ((uint16_t)(actor->animationTable[offset + 1U]))));
}

bool StartVFQueuedAnimation(VFActor *actor, uint16_t animation, bool useKnockbackAcceleration) {
    actor->pendingAnimationId = animation;
    if (useKnockbackAcceleration)
        actor->knockbackAcceleration = actor->timeScale;
    return ApplyPendingHitReaction(VFR_REF(actor));
}
void vfRestartMotionPreservingProgress(VFActor *actor) {
    uint16_t frame;
    const uint32_t previousEnd = ((uint16_t)(actor->reactionAnimationEndFrame));
    const int16_t previousFrame = ((int16_t)(actor->currentAnimationEndFrame));
    actor->hitStateFlags2 |= 0x20U;
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    frame = ((uint16_t)(((uint16_t)(((uint32_t)(((uint16_t)(actor->reactionAnimationEndFrame)))) * previousFrame)) / previousEnd));
    actor->currentAnimationEndFrame = frame;
    actor->previousAnimationEndFrame = frame;
}

void vfRestartMotionReverseProgress(VFActor *actor) {
    uint16_t frame;
    const uint32_t previousEnd = ((uint16_t)(actor->reactionAnimationEndFrame));
    const uint32_t reverseFrame = ((uint16_t)(previousEnd - actor->currentAnimationEndFrame + 2U));
    actor->hitStateFlags2 |= 0x20U;
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    frame = ((uint16_t)(((uint16_t)(((uint32_t)(((uint16_t)(actor->reactionAnimationEndFrame)))) * reverseFrame)) / previousEnd));
    actor->currentAnimationEndFrame = frame;
    actor->previousAnimationEndFrame = frame;
}

void vfSyncPairedReactionFrameToAttackerWindow(VFActor *actor) {
    uint16_t reactionEnd;
    int16_t current;
    int16_t remaining;
    uint16_t frame;
    VFActor *target = &(*actor->FMW_U1 targetActor);
    if ((target->hitStateFlags2 & 0x100U) == 0)
        return;
    reactionEnd = ((uint16_t)(actor->reactionAnimationEndFrame));
    current = ((int16_t)(actor->currentAnimationEndFrame));
    remaining = ((int16_t)(target->attackWindowEndFrame - actor->pairReferenceFrame));
    frame = remaining > 1 ? ((uint16_t)(current + ((uint8_t)(remaining / ((int16_t)(reactionEnd - current)))))) : reactionEnd;
    actor->currentAnimationEndFrame = frame;
    actor->previousAnimationEndFrame = frame;
}

#if defined(SHENMUE_S1_SHC)
const VFReactionEventEntry *vfFindQueuedReactionEventEntry(const VFActor *actor, uint8_t event) {
    int8_t remaining = actor->reactionEventCount;
    const VFReactionEventEntry *entry;
    if (remaining != 0) {
        entry = actor->reactionEventTable;
        for (; remaining != 0; --remaining, ++entry) {
            if ((int8_t)entry->event == event)
                return entry;
            if (event == 4 && (int8_t)entry->event == 1)
                return entry;
        }
    }
    return nullptr;
}
#endif

void ClearVFQueuedAction(VFActor *actor) {
    memset(&actor->queuedAction, 0, sizeof(actor->queuedAction));
}

bool vfQueueCounterReaction(VFActor *actor, VFActor *other);

void vfclSetupAirborneHit(VFActor *actor);
void vfRecalculateKnockbackFallFrames(VFActor *actor);

void vfclSetupAirborneHit(VFActor *actor) {
    if ((actor->moveFlags & 4U) == 0) {
        actor->position.y = actor->FMWP_U2 contactCurrentPosition.y;
#if defined(SHENMUE_S1_SHC)
        if (((uint8_t)actor->skipAlignment & 1) == 0) {
#else
        if ((actor->skipAlignment & 1) == 0) {
#endif
            actor->position.x = actor->FMWP_U2 contactCurrentPosition.x;
            actor->position.z = actor->FMWP_U2 contactCurrentPosition.z;
        }
    }
#if defined(SHENMUE_S1_SHC)
    actor->moveFlags |= 0x0cU;
    actor->hitStateFlags2 |= 0x10U;
#else
    actor->hitStateFlags2 |= 0x10U;
    actor->moveFlags |= 0x0cU;
#endif
    ((MotionInformationWork *)(actor->motion))->motionFlags |= 0x400U;
}

#if defined(SHENMUE_S1_SHC)
#define VFR_RESTART_REVERSED(actor) ((*(const uint16_t *)&(actor)->reactionMotionRestartMode & 0x80U) != 0)
#define VFR_ACTION_STATE(action) (((const int8_t *)&(action))[3])
#define VFR_ACTION_RESOLVE(action) (((int8_t *)&(action))[2])
#define VFR_TABLE_ENTRY(table, offset) ((int16_t)(((uint32_t)(int8_t)(table)[offset] << 8) | (table)[(offset) + 1]))
#define VFR_FIGHTER_ID(actor) ((int8_t)(actor)->fighterIdAlt)
#define VFR_TABLE_ANIMATION(actor, offset) ((int16_t)((actor)->animationTable[(offset) + 1] | ((uint32_t)(int8_t)(actor)->animationTable[offset] << 8)))
#define VFR_ACTION_ID(action) (*(const uint16_t *)&(action))
#define VFR_COPY_NEXT_ACTION(actor) (*(VFActionBitsType *)&(actor)->queuedAction = *(const VFActionBitsType *)&(actor)->nextAction)
#define VFR_CLEAR_ACTION(action) (*(VFActionBitsType *)&(action) = 0)
#else
#define VFR_RESTART_REVERSED(actor) ((actor)->reactionMotionRestartMode < 0)
#define VFR_ACTION_STATE(action) ((action).state)
#define VFR_ACTION_RESOLVE(action) ((action).resolve)
#define VFR_FIGHTER_ID(actor) ((actor)->fighterIdAlt)
#define VFR_TABLE_ANIMATION(actor, offset) VFAnimationTableValue(actor, offset)
#define VFR_ACTION_ID(action) VFCore_ActionAnimation((action).opcode, (action).index)
#define VFR_COPY_NEXT_ACTION(actor) ((actor)->queuedAction = (actor)->nextAction)
#define VFR_CLEAR_ACTION(action) memset(&(action), 0, sizeof(action))
#endif

void UpdateVFStandingHitReaction(VFActor *actor) {
    int16_t stun;
#if defined(SHENMUE_S1_SHC)
    uint8_t phase;
    int16_t remaining;
    VFActor *target = actor->FMW_U1 targetActor;
    const SHEN_BYTE *table = actor->animationTable;
#else
    VFActor *target;
#endif
    const uint32_t entryFlags = actor->hitStateFlags2;
#if defined(SHENMUE_S1_SHC)
    actor->reactionTimer += 1.0f;
    if ((int16_t)--actor->hitStunFrames < 0)
        actor->hitStunFrames = 0;
#else
    const int16_t decremented = ((int16_t)(actor->hitStunFrames - 1U));
    actor->hitStunFrames = decremented < 0 ? 0 : ((uint16_t)(decremented));
    actor->reactionTimer += 1.0f;
#endif
    stun = actor->hitStunFrames;
#if defined(SHENMUE_S1_SHC)
    if (VFR_ACTION_RESOLVE(actor->queuedAction) == 1)
        actor->pendingAnimationId = (uint8_t)vfQueueCounterReaction(actor, target);
    phase = actor->hitPhase;
    if (phase == 0)
        goto Start;
    if (phase == 1)
        goto CheckMiddle;
    if (phase == 2)
        goto HoldMiddle;
    if (phase == 3)
        goto FinishStun;
Start:
    {
#else
    if (actor->queuedAction.resolve == 1U) {
        actor->pendingAnimationId = actor->FMW_U1 targetActor && vfQueueCounterReaction(actor, &(*actor->FMW_U1 targetActor)) ? 1U : 0U;
    }

    if (actor->hitPhase == 0 || actor->hitPhase > 3) {
#endif
        actor->moveFlags |= 0x10U;
#if defined(SHENMUE_S1_SHC)
        actor->moveVelocity.x = actor->pendingKnockback.x * 1.0f;
        actor->moveVelocity.z = actor->pendingKnockback.z * 1.0f;
#else
        actor->moveVelocity.x = actor->pendingKnockback.x;
        actor->moveVelocity.z = actor->pendingKnockback.z;
#endif
        actor->knockbackSlideX = actor->pendingKnockback.x * 5.0f;
        actor->knockbackSlideZ = actor->pendingKnockback.z * 5.0f;
        actor->pendingAnimationId = VFR_ACTION_ID(actor->queuedAction);
        if (actor->pendingAnimationId == 0) {
#if defined(SHENMUE_S1_SHC)
            actor->pendingAnimationId = VFR_TABLE_ENTRY(table, 20);
            if ((entryFlags & 8U) == 0)
                actor->pendingAnimationId = VFR_TABLE_ENTRY(table, 16);
#else
            actor->pendingAnimationId = VFAnimationTableValue(actor, (entryFlags & 8U) != 0 ? 20U : 16U);
#endif
        }
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        actor->hitStateFlags2 |= 1U;
        if (actor->reactionWindowPhase == 0) {
            actor->attackWindowEndFrame = 1;
            actor->reactionMidFrame = 1;
            actor->reactionEndFrame = 1;
        } else {
            if (actor->reactionEndFrame > ((uint16_t)(actor->reactionAnimationEndFrame))) {
                actor->reactionEndFrame = ((uint16_t)(actor->reactionAnimationEndFrame));
            }
            actor->currentAnimationEndFrame = actor->attackWindowEndFrame;
            actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        }
        ++actor->hitPhase;
#if !defined(SHENMUE_S1_SHC)
        goto CheckMiddle;
#endif
    }
#if !defined(SHENMUE_S1_SHC)
    if (actor->hitPhase == 1)
        goto CheckMiddle;
    if (actor->hitPhase == 2)
        goto HoldMiddle;
    goto FinishStun;
#endif
CheckMiddle:
    if (actor->currentAnimationEndFrame < ((uint16_t)(actor->reactionMidFrame - 1U)))
        return;
    ++actor->hitPhase;
HoldMiddle:
#if defined(SHENMUE_S1_SHC)
    remaining = stun - actor->reactionEndFrame;
    if ((int16_t)(remaining + (actor->reactionMidFrame - 1)) >= 0) {
#else
    if (((int16_t)(stun + actor->reactionMidFrame - actor->reactionEndFrame)) > 0) {
#endif
        actor->currentAnimationEndFrame = ((uint16_t)(actor->reactionMidFrame - 1U));
        actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
    } else {
        ++actor->hitPhase;
    FinishStun:
        if (stun <= 0) {
#if defined(SHENMUE_S1_SHC)
            VFR_CLEAR_ACTION(actor->queuedAction);
#endif
            actor->hitStateFlags2 &= ~1U;
            actor->moveFlags &= ~0x10U;
#if !defined(SHENMUE_S1_SHC)
            ClearVFQueuedAction(actor);
#endif
        }
    }
#if !defined(SHENMUE_S1_SHC)
    target = &(*actor->FMW_U1 targetActor);
#endif
    if (((int16_t)(target->lastHitMoveId)) != actor->lastProcessedHitMoveId && (target->counterReactionFlags & 3U) != 0) {
#if defined(SHENMUE_S1_SHC)
        actor->pendingAnimationId = (uint8_t)vfQueueCounterReaction(actor, target);
        if (actor->pendingAnimationId != 0) {
#else
        const bool queued = vfQueueCounterReaction(actor, &((*target)));
        actor->pendingAnimationId = queued ? 1U : 0U;
        if (queued) {
#endif
            VFR_ACTION_RESOLVE(actor->queuedAction) = 1;
            actor->hitPhase = 3;
        }
    }
}

void UpdateVFAlternateHitReaction(VFActor *actor) {
    int16_t stun;
#if defined(SHENMUE_S1_SHC)
    uint8_t phase;
    int16_t hold;
    int16_t remaining;
    actor->reactionTimer += actor->knockbackStrength * 0.5f;
    if ((int16_t)--actor->hitStunFrames < 0)
        actor->hitStunFrames = 0;
    stun = actor->hitStunFrames;
    phase = actor->hitPhase;
    if (phase == 1)
        goto CheckMiddle;
    if (phase == 2)
        goto HoldMiddle;
    if (phase == 3)
        goto FinishStun;
    actor->motion->motionFlags &= ~8U;
#else
    const int16_t decremented = ((int16_t)(actor->hitStunFrames - 1U));
    actor->hitStunFrames = decremented < 0 ? 0 : ((uint16_t)(decremented));
    actor->reactionTimer += actor->knockbackStrength * 0.5f;
    stun = actor->hitStunFrames;
    if (actor->hitPhase == 1 && actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionMidFrame - 1U))) {
        actor->hitPhase = 2;
    }
    if (actor->hitPhase == 2) {
        const int32_t remaining = ((int16_t)(stun + actor->reactionMidFrame - actor->reactionEndFrame));
        if (remaining > 0) {
            const uint16_t hold = ((uint16_t)(actor->reactionMidFrame - 1U));
            actor->currentAnimationEndFrame = hold;
            actor->previousAnimationEndFrame = hold;
            return;
        }
        actor->moveFlags &= ~0x10U;
        actor->hitPhase = 3;
    }
    if (actor->hitPhase == 3) {
        if (stun <= 0) {
            memset(&actor->queuedAction, 0, sizeof(actor->queuedAction));
            if ((actor->hitStateFlags2 & 0x01000000U) == 0)
                actor->hitStateFlags2 &= ~1U;
        }
        return;
    }
    if (actor->hitPhase != 0 && actor->hitPhase <= 3)
        return;

    if (actor->motion) {
        ((MotionInformationWork *)(actor->motion))->motionFlags &= ~8U;
    }
#endif
    actor->moveFlags |= 0x10U;
    if (VFR_ACTION_RESOLVE(actor->queuedAction) != 1) {
#if defined(SHENMUE_S1_SHC)
        actor->moveVelocity.x = actor->pendingKnockback.x * 1.0f;
        actor->moveVelocity.z = actor->pendingKnockback.z * 1.0f;
#else
        actor->moveVelocity.x = actor->pendingKnockback.x;
        actor->moveVelocity.z = actor->pendingKnockback.z;
#endif
        actor->knockbackSlideX = actor->pendingKnockback.x * 5.0f;
        actor->knockbackSlideZ = actor->pendingKnockback.z * 5.0f;
    }
    actor->pendingAnimationId = (uint32_t)(int16_t)VFR_ACTION_ID(actor->queuedAction);
    if (actor->pendingAnimationId != 0) {
        actor->knockbackAcceleration = actor->timeScale;
        if ((actor->hitFlags & 0x00100000U) != 0 && (actor->hitStateFlags & 0x00000004U) == 0 &&
            (!actor->pairedFighter || VFR_FIGHTER_ID(actor->pairedFighter) != 44)) {
            actor->facingAngle ^= 0x8000U;
        }
        (void)ApplyPendingHitReactionRealignYaw(VFR_REF(actor));
    }
    if ((actor->hitFlags & 0x00000010U) != 0) {
        vfclSetupAirborneHit(actor);
        actor->moveVelocity.x += actor->pendingKnockback.x;
        actor->moveVelocity.y += actor->pendingKnockback.y;
        actor->moveVelocity.z += actor->pendingKnockback.z;
        vfRecalculateKnockbackFallFrames(actor);
    }
    ++actor->hitPhase;
#if defined(SHENMUE_S1_SHC)
    return;
CheckMiddle:
    if (actor->currentAnimationEndFrame < (uint16_t)(actor->reactionMidFrame - 1U))
        return;
    ++actor->hitPhase;
HoldMiddle:
    remaining = stun - actor->reactionEndFrame;
    hold = actor->reactionMidFrame - 1;
    if ((int16_t)(remaining + hold) >= 0) {
        actor->currentAnimationEndFrame = actor->reactionMidFrame - 1;
        actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        return;
    }
    actor->moveFlags &= ~0x10U;
    ++actor->hitPhase;
FinishStun:
    if (stun <= 0) {
        VFR_CLEAR_ACTION(actor->queuedAction);
        if ((actor->hitStateFlags2 & 0x01000000U) == 0)
            actor->hitStateFlags2 &= ~1U;
    }
#endif
}

#if defined(SHENMUE_S1_SHC)
void vfReactionApplyRootMotionAndReconcilePair(VFActor *actor) {
    VFActor *pair = actor->pairedActor;
    VFMAData *game = actor->game;
    MotionInformationWork *motion = (MotionInformationWork *)actor->motion;
    MotionInformationWork *pairedMotion = (MotionInformationWork *)pair->motion;
    Vector3 pairedRoot;
    Vector3 ownRoot;
    Vector3 pairedRotated;
    Vector3 ownRotated;

    if ((actor->hitFlags & 0xc0000U) && (int16_t)VFR_ACTION_ID(actor->queuedAction) != 0 &&
        actor->currentReactionAnimation != (int16_t)VFR_ACTION_ID(actor->queuedAction)) {
        uint8_t skipCarry;
        if (actor->hitFlags & 0x40000U)
            skipCarry = 0;
        else
            skipCarry = 1;
        actor->moveFlags &= ~0x10U;
        actor->pendingAnimationId = (int16_t)VFR_ACTION_ID(actor->queuedAction);
        actor->knockbackAcceleration = actor->timeScale;
        actor->hitStateFlags2 &= ~0x60U;
        MOTN_ReadVfRootPosition(motion, (float)(int16_t)((actor->currentAnimationEndFrame - 1.0f) * actor->knockbackAcceleration), &ownRoot);
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        if (skipCarry == 0 && !(actor->hitStateFlags2 & 0x80U)) {
            vfRotateRootTranslation(-(int16_t)actor->facingAngle, &ownRoot, &ownRotated);
            actor->position.x += ownRotated.x;
            actor->position.z += ownRotated.z;
            actor->FMWP_U2 contactCurrentPosition.x += ownRotated.x;
            actor->FMWP_U2 contactCurrentPosition.z += ownRotated.z;
            actor->separation.x = 0.0f;
            actor->separation.z = 0.0f;
        }
        if (actor->hitStateFlags & 0x400U)
            actor->moveFlags |= 0x10U;
        if (skipCarry == 1) {
            actor->hitPhase = 4;
        } else {
            actor->hitPhase = 3;
            return;
        }
    }

    if (actor->hitPhase == 1)
        goto ReadPairRoots;
    if (actor->hitPhase == 2)
        goto StartPairMotion;
    if (actor->hitPhase == 3)
        goto ApplyPairMotion;
    if (actor->hitPhase == 4)
        goto UpdatePairTriggers;

    actor->moveFlags &= ~0x10U;
    actor->pendingAnimationId = (int16_t)VFR_ACTION_ID(actor->queuedAction);
    actor->knockbackAcceleration = actor->timeScale;
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    if (game->reactionTypeIndex == 0) {
        if (*(const VFActionBitsType *)&actor->queuedAction & 0x10000U)
            vfSelectHitReactionSequence(actor, 4);
        else
            vfSelectHitReactionSequence(actor, 3);
    }
    actor->moveVelocity.z = 0.0f;
    actor->moveVelocity.y = 0.0f;
    actor->moveVelocity.x = 0.0f;
    ++actor->hitPhase;
    return;

ReadPairRoots:
    MOTN_ReadVfRootPosition(motion, 0.0f, &ownRoot);
    MOTN_ReadVfRootPosition(pairedMotion, 0.0f, &pairedRoot);
    vfRotateRootTranslation(-(int16_t)pair->facingAngle, &ownRoot, &ownRotated);
    vfRotateRootTranslation(-(int16_t)pair->facingAngle, &pairedRoot, &pairedRotated);
    actor->pairAnchor.x = actor->position.x - ownRotated.x;
    actor->pairAnchor.z = actor->position.z - ownRotated.z;
    actor->separation.x = pair->position.x - pairedRotated.x;
    actor->separation.z = pair->position.z - pairedRotated.z;
    actor->separation.x -= actor->pairAnchor.x;
    actor->separation.z -= actor->pairAnchor.z;
    ++actor->hitPhase;

StartPairMotion:
    ++actor->hitPhase;

ApplyPairMotion:
    if (actor->hitStateFlags & 0x400U)
        actor->moveFlags |= 0x10U;
    if (pair->hitStateFlags2 & 0x80000U) {
        const int16_t difference = (int16_t)(pair->facingAngle - actor->facingAngle);
        if (difference < -128 || difference > 128)
            actor->facingAngle += difference / 2;
    }
    if (SHEN_FABS(actor->separation.x) > 0.001f) {
        actor->separation.x /= 2.0f;
        actor->position.x += actor->separation.x;
        actor->FMWP_U2 contactCurrentPosition.x += actor->separation.x;
    }
    if (SHEN_FABS(actor->separation.z) > 0.001f) {
        actor->separation.z /= 2.0f;
        actor->position.z += actor->separation.z;
        actor->FMWP_U2 contactCurrentPosition.z += actor->separation.z;
    }

UpdatePairTriggers:
    if (!pair->latchedPairContactPriority) {
        if (actor->triggerMask & 8U)
            actor->triggerState |= 8U;
        if ((actor->triggerMask & 2U) && (int8_t)actor->fighterRankId == (int16_t)actor->requiredFighterRank)
            actor->triggerState |= 2U;
        pair->fighterIdAlt3 = actor->fighterRankId;
    }
    if (actor->currentAnimationEndFrame >= actor->reactionEndFrame)
        motion->motionFlags &= ~8U;
    if (actor->currentAnimationEndFrame >= (uint16_t)actor->reactionAnimationEndFrame) {
        if (actor->previousHitStateFlags != 4) {
            if ((uint16_t)actor->postReactionAnimationId != 0 && (actor->hitStateFlags & 0xc00U)) {
                if ((uint16_t)actor->postReactionAnimationId == 0xffffU)
                    *(VFActionBitsType *)&actor->action = 0x10000000U + actor->currentReactionAnimation;
                else
                    *(VFActionBitsType *)&actor->action = 0x10000000U + (uint16_t)actor->postReactionAnimationId;
            }
            VFR_CLEAR_ACTION(actor->queuedAction);
        } else {
            actor->hitStunFrames = 2;
            *(VFActionBitsType *)&actor->action = 0x0d000000U;
        }
        actor->moveFlags &= ~0x10U;
    }
}

void vfPlayHitReactionVoice(void);
#endif

void UpdateVFHitReactionPhase(VFActor *actor) {
    uint8_t selectionFlags;
    VFActionBitsType queued;
    static constexpr SHEN_ARRAY(uint16_t, 4, kReactionOffsets) = {70U, 74U, 72U, 76U};
    selectionFlags = actor->hitReactionAnimSelectFlags;
#if defined(SHENMUE_S1_SHC)
    queued = *(const VFActionBitsType *)&actor->queuedAction;
#else
    queued = vfActionBits(actor->queuedAction);
#endif
    if (actor->hitPhase == 0) {
        actor->hitStateFlags2 |= 0x10000U;
        actor->reactionResumeProgramCounter = nullptr;
        actor->hitPhase = 1;
    }
    if (actor->hitPhase == 1) {
        if ((actor->moveFlags & 1U) == 0)
            return;
        actor->pendingAnimationId = (actor->hitFlags & 0x04000000U) != 0 ? ((uint16_t)((~((uint8_t)(actor->hitFlags >> 10U)) & 0x02U) | 0x03bcU)) :
                                                                         VFR_TABLE_ANIMATION(actor, ((selectionFlags & 1U) != 0 ? 66U : 68U));
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        if ((actor->moveFlags & 0x20U) != 0 || actor->currentHp <= 0) {
            actor->hitPhase = 5;
            return;
        }
        ++actor->hitPhase;
        actor->hitPhaseWaitFrames = 0;
    }
    if (actor->hitPhase == 2) {
        const int16_t prior = actor->hitStunFrames;
        actor->hitStunFrames = ((uint16_t)(prior - 1));
        if (prior > ((int16_t)(4 * actor->hitPhaseWaitFrames)))
            return;
        actor->moveFlags &= ~0x10U;
        ++actor->hitPhase;
        actor->hitStunFrames = 0;
        actor->actionPhaseFrameCounter = 0;
        actor->knockbackUnknown = 0;
        actor->knockbackPhase = 0;
    }
    if (actor->hitPhase == 3) {
        size_t selection;
        actor->moveFlags &= ~0x20000040U;
        queued &= ~((VFActionBitsType)0x1f0U);
        selection = 0;
        if ((selectionFlags & 1U) == 0) {
            queued |= 0x200U;
            ++selection;
        }
        if ((selectionFlags & 2U) == 0) {
            queued |= 0x400U;
            selection += 2;
        }
        actor->pendingAnimationId = VFR_TABLE_ANIMATION(actor, kReactionOffsets[selection]);
        (void)ApplyPendingHitReaction(VFR_REF(actor));
#if defined(SHENMUE_S1_SHC)
        *(VFActionBitsType *)&actor->queuedAction = queued;
        if ((int8_t)actor->game->reactionTypeIndex == 1 && (actor->game->battleMeta.waves[(int8_t)actor->slotIndex]->selectFlags & 0xa0U) != 0)
            vfPlayHitReactionVoice();
#else
        memcpy(&actor->queuedAction, &queued, sizeof(actor->queuedAction));
        if (actor->game->reactionTypeIndex == 1U && (actor->game->battleMeta.waves[actor->slotIndex]->selectFlags & 0xa0U) != 0 &&
            g_pCVWK->slots[0].callback == nullptr && g_pCVWK->slots[1].callback == nullptr) {
            static SHEN_CONSTEXPR const char *voices[] = {"BVOICE018", "BVOICE024", "BVOICE025", "BVOICE031"};
            CVWKRuntimeSlot *const subtitle = ProcessSubtitleFile(voices[NextVFFrameEventRandomWord() & 3U], 0, 0, nullptr);
            CVWK_SetVolume(subtitle, 0);
        }
#endif
        ++actor->hitPhase;
    }
    if (actor->hitPhase == 4 && (actor->hitStateFlags2 & 4U) != 0)
        VFR_CLEAR_ACTION(actor->queuedAction);
}

void UpdateVFFallbackGuardOrReaction(VFActor *actor) {
    MotionInformationWork *motion;
    uint32_t hitState;
    const uint32_t state = actor->hitStateFlags2;
    const uint16_t fallback = VFAnimationTableValue(actor, 4U);
    if ((state & 8U) != 0) {
        actor->pendingAnimationId = fallback;
        if (actor->reactionMotionRestartMode >= 0)
            vfRestartMotionReverseProgress(actor);
        else
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        return;
    }
    if ((state & 0x200U) != 0)
        return;
    if (actor->postReactionAnimationId == 0 && (actor->moveFlags & 1U) != 0) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        return;
    }
    motion = ((MotionInformationWork *)(actor->motion));
    if (motion->currentAnimId == fallback)
        return;
    if (actor->reactionMotionRestartMode < 0) {
        actor->pendingAnimationId = fallback;
        vfRestartMotionPreservingProgress(actor);
        return;
    }
    if ((actor->hitFlags & 0x2000U) != 0) {
        actor->pendingAnimationId = VFAnimationTableValue(actor, 18U);
        if ((state & 2U) != 0)
            vfRestartMotionReverseProgress(actor);
        else
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        return;
    }
    hitState = actor->hitStateFlags;
    if ((hitState & 0x100U) != 0 || ((hitState & 0x08000000U) != 0 && (actor->hitFlags & 0x400U) != 0) || ((state & 4U) != 0 && (hitState & 0x08000000U) == 0)) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        (void)ApplyPendingHitReaction(VFR_REF(actor));
    }
}

void UpdateVFProcessReactionState(VFActor *actor) {
    const uint32_t state = actor->hitStateFlags2;
    if ((state & 8U) == 0) {
        actor->pendingAnimationId = VFAnimationTableValue(actor, 10U);
        if (actor->reactionMotionRestartMode < 0)
            vfRestartMotionReverseProgress(actor);
        else
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        return;
    }
    if ((state & 0x200U) != 0)
        return;
    if ((actor->moveFlags & 1U) == 0) {
        const uint16_t animation = VFAnimationTableValue(actor, 10U);
        const MotionInformationWork *motion = ((MotionInformationWork *)(actor->motion));
        if (motion->currentAnimId == animation) {
            vfSyncPairedReactionFrameToAttackerWindow(actor);
            return;
        }
        if (actor->reactionMotionRestartMode >= 0) {
            actor->pendingAnimationId = animation;
            vfRestartMotionPreservingProgress(actor);
            vfSyncPairedReactionFrameToAttackerWindow(actor);
            return;
        }
        if ((actor->hitFlags & 0x2000U) != 0) {
            actor->pendingAnimationId = VFAnimationTableValue(actor, 22U);
            if ((state & 2U) != 0)
                vfRestartMotionReverseProgress(actor);
            else
                (void)ApplyPendingHitReaction(VFR_REF(actor));
            return;
        }
        if ((state & 4U) != 0)
            return;
    }
    actor->pendingAnimationId = VFAnimationTableValue(actor, 2U);
    (void)ApplyPendingHitReaction(VFR_REF(actor));
}

void UpdateVFProcessHitReaction(VFActor *actor) {
    uint32_t moveFlags;
    if (actor->FMW_U1 targetActor && (actor->FMW_U1 targetActor->counterReactionFlags & 1U) != 0) {
        const bool queued = vfQueueCounterReaction(actor, &(*actor->FMW_U1 targetActor));
        actor->hitStateFlags2 &= ~1U;
        actor->pendingAnimationId = queued ? 1U : 0U;
        if (queued)
            return;
    }
    moveFlags = actor->moveFlags;
    if ((actor->hitStateFlags2 & 8U) != 0) {
        actor->pendingAnimationId = VFAnimationTableValue(actor, 24U);
        if ((moveFlags & 1U) == 0 && actor->reactionMotionRestartMode >= 0) {
            vfRestartMotionReverseProgress(actor);
        } else {
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        }
        return;
    }

    actor->pendingAnimationId = VFAnimationTableValue(actor, 16U);
    if ((actor->hitFlags & 0x2000U) != 0) {
        if (actor->postReactionAnimationId == 0 && (moveFlags & 1U) != 0) {
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        }
        return;
    }
    if ((moveFlags & 1U) != 0 || actor->reactionMotionRestartMode >= 0) {
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        return;
    }
    actor->pendingAnimationId = VFAnimationTableValue(actor, 24U);
    vfRestartMotionPreservingProgress(actor);
}

void VFCL_SelectContextReactionAnimation(VFActor *attacker, const VFActor *defender);

void UpdateVFPairedGuardReaction(VFActor *actor) {
    bool (*const applyReaction)(VFActor *) = ApplyPendingHitReaction;
    uint32_t moveFlags;
    VFActor *target = actor->FMW_U1 targetActor;
    if ((target->counterReactionFlags & 2U) != 0 && (actor->groundContactFlags & 1) == 0) {
#if defined(SHENMUE_S1_SHC)
        uint32_t animation;
        g_vfHitActionContext = 0;
        VFCL_SelectContextReactionAnimation(target, actor);
        animation = g_vfHitActionContext;
#else
        const uint16_t animation = VFCL_SelectReactionAnimation(target, actor, 0U);
#endif
        if (animation != 0) {
            const uint8_t *header;
#if defined(SHENMUE_S1_SHC)
            int16_t remaining;
#endif
            if (actor->currentReactionAnimation == animation) {
                uint16_t frame = actor->attackWindowEndFrame;
                if ((int16_t)frame != 0)
                    --frame;
                if (frame < actor->currentAnimationEndFrame) {
                    actor->currentAnimationEndFrame = frame;
                }
                return;
            }
#if defined(SHENMUE_S1_SHC)
            remaining = target->attackWindowEndFrame - actor->pairReferenceFrame;
            header = MOTN_FindAnimationExtraRecord(animation & 0x0fffU, 2);
            if (remaining <= (int16_t)(*(const int16_t *)(header + 2) - 1)) {
#else
            header = shenLookupAnimationIndex(animation & 0x0fffU, 2);
            if (((int16_t)(ReadPackedU16(header + 2))) > ((int16_t)(target->attackWindowEndFrame - actor->pairReferenceFrame))) {
#endif
                actor->pendingAnimationId = animation;
                (void)applyReaction(VFR_REF(actor));
                return;
            }
        }
    }
    moveFlags = actor->moveFlags;
    if ((actor->hitStateFlags2 & 8U) == 0) {
        actor->pendingAnimationId = VFR_TABLE_ANIMATION(actor, 26U);
        if ((moveFlags & 1U) != 0) {
            (void)applyReaction(VFR_REF(actor));
            return;
        } else if (VFR_RESTART_REVERSED(actor)) {
            vfRestartMotionReverseProgress(actor);
        } else {
            (void)applyReaction(VFR_REF(actor));
        }
        vfSyncPairedReactionFrameToAttackerWindow(actor);
        return;
    }

    actor->pendingAnimationId = 943U;
    if ((actor->hitFlags & 0x2000U) == 0) {
        if ((moveFlags & 1U) == 0 && !VFR_RESTART_REVERSED(actor)) {
            vfRestartMotionPreservingProgress(actor);
            vfSyncPairedReactionFrameToAttackerWindow(actor);
        } else {
            (void)applyReaction(VFR_REF(actor));
        }
        return;
    }
    if (actor->postReactionAnimationId == 0) {
        if ((moveFlags & 1U) != 0)
            (void)applyReaction(VFR_REF(actor));
        return;
    }
    if ((moveFlags & 1U) != 0 || VFR_RESTART_REVERSED(actor)) {
        return;
    }
    vfSyncPairedReactionFrameToAttackerWindow(actor);
}

void vfSelectFallLandingMotion(VFActor *actor);

void UpdateVFHitReactionFollowThrough(VFActor *actor) {
    const uint8_t phase = actor->hitPhase;
    switch (phase) {
    case 0: {
        const uint16_t animation = VFR_ACTION_ID(actor->queuedAction);
        actor->moveFlags |= 0x10U;
        actor->pendingAnimationId = animation;
        actor->knockbackAcceleration = actor->timeScale;
        if ((actor->hitFlags & 0x00100000U) != 0 && (actor->hitStateFlags & 4U) == 0 &&
            (actor->pairedFighter == nullptr || VFR_FIGHTER_ID(actor->pairedFighter) != 44))
            actor->facingAngle ^= 0x8000U;
        (void)ApplyPendingHitReactionRealignYaw(VFR_REF(actor));
#if defined(SHENMUE_S1_SHC)
        if (MOTN_FindAnimationExtraRecord(animation & 0x0fffU, 3)) {
            actor->moveVelocity.x = 0.0f;
            actor->moveVelocity.y = 0.0f;
            actor->moveVelocity.z = 0.0f;
            ++actor->hitPhase;
#else
        if (shenLookupAnimationIndex(animation & 0x0fffU, 3)) {
            ++actor->hitPhase;
            memset(&actor->moveVelocity, 0, sizeof(actor->moveVelocity));
#endif
        } else {
            actor->moveVelocity.x = actor->pendingKnockback.x * 1.0f;
            actor->moveVelocity.z = actor->pendingKnockback.z * 1.0f;
            actor->knockbackSlideX = actor->pendingKnockback.x * 5.0f;
            actor->knockbackSlideZ = actor->pendingKnockback.z * 5.0f;
            actor->hitPhase = 4;
        }
        return;
    }
    case 1:
        if (actor->currentAnimationEndFrame >= actor->fallLandingWindowStartFrame) {
            actor->moveVelocity.x += actor->pendingKnockback.x;
            actor->moveVelocity.y += actor->pendingKnockback.y;
            actor->moveVelocity.z += actor->pendingKnockback.z;
            vfclSetupAirborneHit(actor);
            vfRecalculateKnockbackFallFrames(actor);
            ++actor->hitPhase;
        }
        return;
    case 2:
        vfSelectFallLandingMotion(actor);
        if ((actor->moveFlags & 4U) == 0) {
            if ((actor->motionFlags & 1U) == 0) {
                actor->currentAnimationEndFrame = actor->knockbackAnimationEndFrame;
                actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
            }
            actor->hitPhase = 4;
        }
        return;
    case 4:
        if (actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionAnimationEndFrame))) {
            if ((actor->hitStateFlags2 & 0x8000U) == 0) {
#if defined(SHENMUE_S1_SHC)
                *(VFActionBitsType *)&actor->action = 0x0d000000U;
#else
                memset(&actor->action, 0, sizeof(actor->action));
                actor->action.state = 13;
#endif
            }
            actor->moveFlags &= ~0x10U;
            VFR_CLEAR_ACTION(actor->queuedAction);
        }
        return;
    default:
        return;
    }
}

#if !defined(SHENMUE_S1_SHC)
void UpdateVFCameraRelativeDodge(VFActor *actor) {
    const VFMAData *game;
    uint16_t camera;
    bool mirror;
    size_t offset;
    if (actor->nextAction.state == actor->queuedAction.state)
        return;
    game = actor->game;
    camera = game && actor->slotIndex == game->playerSlot && (game->gameFlags & 0x00400000U) == 0 ? actor->cameraAngleOffset : actor->cameraAngle;
    mirror = (actor->moveFlags & 0x40U) != 0;
    offset = 0;
    if ((actor->groundContactFlags & 1) != 0) {
        if (SHEN_ABS(((int32_t)(((int16_t)(camera + 0x4000U))))) <= 8192) {
            offset = mirror ? 204U : 206U;
        } else {
            offset = mirror ? 238U : 236U;
        }
    } else if (SHEN_ABS(((int32_t)(((int16_t)(camera - 0x4000U))))) <= 8192) {
        offset = mirror ? 30U : 32U;
    } else {
        offset = mirror ? 32U : 30U;
    }
    (void)StartVFQueuedAnimation(actor, VFAnimationTableValue(actor, offset), false);
    actor->queuedAction = actor->nextAction;
}
#endif

#if defined(SHENMUE_S1_SHC)
void vfPlayHitReactionVoice(void) {
    static SHEN_CONSTEXPR const char *voices[] = {"BVOICE018", "BVOICE024", "BVOICE025", "BVOICE031"};
    if (!CVWK_IsSlotActive(nullptr)) {
        CVWKRuntimeSlot *const subtitle = CVWK_OpenSequenceVoice(voices[RandomInt() & 3U]);
        CVWK_SetVolume(subtitle, 0);
    }
}
#endif

uint16_t vfResolveAnimIdFor(const VFActor *actor, uint16_t moveId) {
    switch (moveId) {
    case 246U:
        return 0x524U;
    case 248U:
        return 0x523U;
    case 250U:
        return 0x528U;
    case 252U:
        return 0x525U;
    case 254U:
        return 0x529U;
    case 256U:
        return 0x526U;
    case 258U:
        return 0x52aU;
    case 260U:
        return 0x527U;
    default:
        return VFAnimationTableValue(actor, moveId);
    }
}

void UpdateVFDirectionalMoveAnimation(VFActor *actor) {
    uint8_t previousFlags;
    uint16_t animation;
    uint8_t postStartFlags;
    MotionInformationWork *motion;
    bool useSparringMove;
    const bool running = (actor->moveFlags & 0x400U) != 0;
    const bool guarded = (actor->hitFlags & 2U) != 0;
    size_t offset = 246U;
    uint8_t flags = 8U;
    switch (actor->moveState) {
    case 0:
        if (running) {
            offset = 306U;
            actor->hitStateFlags2 &= ~0x00200000U;
            actor->moveFlags &= ~0x440U;
            motion = ((MotionInformationWork *)(actor->motion));
            if (motion) {
                motion->motionFlags &= ~0x80U;
            }
        }
        break;
    case 1:
        offset = running || guarded ? 258U : 284U;
        flags = 0x48U;
        break;
    case 2:
        offset = running ? 250U : 252U;
        flags = 0x40U;
        break;
    case 3:
        offset = running && !guarded ? 278U : 256U;
        flags = 0x50U;
        break;
    case 4:
        offset = running ? 308U : 248U;
        flags = 0x10U;
        if (running) {
            actor->hitStateFlags2 &= ~0x00200000U;
            actor->moveFlags &= ~0x440U;
            motion = ((MotionInformationWork *)(actor->motion));
            if (motion) {
                motion->motionFlags &= ~0x80U;
            }
        }
        break;
    case 5:
        offset = running || guarded ? 256U : 278U;
        flags = 0x30U;
        break;
    case 6:
        offset = running ? 250U : 252U;
        flags = 0x20U;
        break;
    case 7:
        offset = running && !guarded ? 284U : 258U;
        flags = 0x28U;
        break;
    }

    if ((actor->hitStateFlags2 & 0x400U) != 0 && actor->currentAnimationEndFrame <= actor->reactionEndFrame &&
        (actor->moveAngleTableIndex == actor->moveAngleTableIndex2 || ((actor->inputFlags ^ actor->previousCameraControlFlags) & 0x00f0U) == 0)) {
        return;
    }

    previousFlags = actor->moveAnimationFlags;
    useSparringMove = actor->game && actor->game->battleType == 2U && actor->FMW_U1 targetActor &&
        actor->FMW_U6 contactPoints[((size_t)(actor->FMW_U1 targetActor->slotIndex))] < 4.0f;
    animation = useSparringMove ? vfResolveAnimIdFor(actor, ((uint16_t)(offset))) : VFAnimationTableValue(actor, offset);
    if ((actor->hitStateFlags2 & 0x400U) != 0 && actor->currentAnimationEndFrame <= actor->reactionEndFrame) {
        actor->previousMoveAnimationFlags = ((int8_t)(previousFlags));
        actor->moveAngleTableIndex2 = actor->moveAngleTableIndex;
        actor->moveAnimationFlags = ((uint8_t)(flags | (previousFlags & 0x87U)));
        ClearVFQueuedAction(actor);
        (void)StartVFQueuedAnimation(actor, animation, false);
        return;
    }

    (void)StartVFQueuedAnimation(actor, animation, false);
    postStartFlags = actor->moveAnimationFlags;
    actor->previousMoveAnimationFlags = ((int8_t)(postStartFlags));
    actor->moveAngleTableIndex2 = actor->moveAngleTableIndex;
    actor->moveAnimationFlags = ((uint8_t)(flags | (postStartFlags & 0x87U)));
    ClearVFQueuedAction(actor);
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void UpdateVFSelectFollowupAnimation(VFActor *actor) {
    int32_t animation;
    uint8_t moveAngleIndex = actor->moveAngleTableIndex;
    uint8_t noSector = 0;
    if (actor->fightStyleIndex == 12 || actor->fightStyleIndex == 57 || actor->fightStyleIndex == 21)
        actor->followupState = 1;
    if (actor->followupState == 3 && (actor->inputFlags & 0xf0) == 0) {
        moveAngleIndex = 0;
        actor->inputFlags = 0x20;
    }
    if (actor->followupState == 2)
        actor->inputFlags = 0;

    if ((actor->inputFlags & 0xf0) == 0) {
        noSector = 1;
        if (actor->hitFlags & 4)
            return;
        if ((actor->hitFlags & 2) && !(((const MotionInformationWork *)actor->motion)->motionFlags & 2))
            return;
        if (!(actor->moveFlags & 0x400)) {
            if (actor->fightStyleIndex == 0 && (actor->currentHp < actor->maximumHp / 2 || actor->game->runningCooldownFrames > 0))
                animation = 1183;
            else
                animation = VFR_TABLE_ANIMATION(actor, 318);
        } else {
            if (actor->fightStyleIndex == 0 && (actor->currentHp < actor->maximumHp / 2 || actor->game->runningCooldownFrames > 0))
                animation = 0x849e;
            else
                animation = VFR_TABLE_ANIMATION(actor, 320);
        }
        if (actor->followupState == 1)
            animation = (uint16_t)actor->defaultReactionAnimationId;
    } else if (!(actor->motionFlags & 0x08000000) || (actor->reactionQueuePhase == 1 && !(actor->hitFlags & 4)) ||
               (actor->followupState == 3 && !(actor->hitFlags & 0x20000000))) {
        if (actor->fightStyleIndex == 0 && moveAngleIndex == 4)
            animation = actor->followupState == 1 ? 935 : 621;
        else
            animation = actor->followupState == 1 ? VFR_TABLE_ANIMATION(actor, 314) : VFR_TABLE_ANIMATION(actor, 316);
    } else {
        const int32_t current = actor->currentReactionAnimation & 0xfff;
        if (current != 935 && current != 621) {
            static constexpr int16_t kMoveAngles[] = {0, 1024, 2048, 3072, 4096, -3072, -2048, -1024};
            actor->facingAngle += kMoveAngles[moveAngleIndex];
        }
        animation = actor->followupState == 1 ? VFR_TABLE_ANIMATION(actor, 314) : VFR_TABLE_ANIMATION(actor, 316);
        if (!(((const MotionInformationWork *)actor->motion)->motionFlags & 2) && !(actor->hitFlags & 4))
            return;
    }

    actor->pendingAnimationId = animation;
    actor->knockbackAcceleration = actor->timeScale * (actor->followupState == 1 ? 1.5f : 0.85f);
    actor->knockbackAcceleration *= actor->followupKnockbackAccelerationScale;
    actor->moveFlags &= ~0x40;
    if (!noSector) {
        actor->hitFlags &= ~0x00200000;
        actor->hitStateFlags2 &= ~0x00200000;
    }
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    VFR_CLEAR_ACTION(actor->queuedAction);
}
#else
void UpdateVFSelectFollowupAnimation(VFActor *actor) {
    const MotionInformationWork *motion;
    uint8_t followup;
    bool primary;
    bool noSector;
    bool motionEnded;
    uint16_t animation;
    uint8_t moveAngleIndex = ((uint8_t)(actor->moveAngleTableIndex));
    const uint16_t style = actor->fightStyleIndex;
    if (style == 12U || style == 21U || style == 57U)
        actor->followupState = 1;

    followup = actor->followupState;
    if (followup == 3U && (actor->inputFlags & 0x00f0U) == 0) {
        moveAngleIndex = 0;
        actor->inputFlags = 0x20U;
    }
    if (followup == 2U)
        actor->inputFlags = 0;

    primary = followup == 1U;
    noSector = (actor->inputFlags & 0x00f0U) == 0;
    motion = ((const MotionInformationWork *)(actor->motion));
    motionEnded = motion && (motion->motionFlags & 2U) != 0;

    if (noSector) {
        bool exhausted;
        bool mirrored;
        if ((actor->hitFlags & 4U) != 0 || ((actor->hitFlags & 2U) != 0 && !motionEnded))
            return;
        exhausted = style == 0 && (actor->currentHp < actor->maximumHp / 2 || actor->game->runningCooldownFrames != 0);
        mirrored = (actor->moveFlags & 0x400U) != 0;
        animation = exhausted ? ((uint16_t)(mirrored ? 0x849eU : 1183U)) : VFAnimationTableValue(actor, mirrored ? 320U : 318U);
        if (primary)
            animation = ((uint16_t)(actor->defaultReactionAnimationId));
    } else if ((actor->motionFlags & 0x08000000U) == 0 || (actor->reactionQueuePhase == 1U && (actor->hitFlags & 4U) == 0) ||
        (followup == 3U && (actor->hitFlags & 0x20000000U) == 0)) {
        animation = style == 0 && moveAngleIndex == 4U ? ((uint16_t)(primary ? 935U : 621U)) : VFAnimationTableValue(actor, primary ? 314U : 316U);
    } else {
        const uint16_t current = actor->currentReactionAnimation & 0x0fffU;
        if (current != 935U && current != 621U) {
            static constexpr int16_t kMoveAngles[] = {0, 1024, 2048, 3072, 4096, -3072, -2048, -1024};
            actor->facingAngle = ((uint16_t)(actor->facingAngle + kMoveAngles[moveAngleIndex]));
        }
        animation = VFAnimationTableValue(actor, primary ? 314U : 316U);

        if (!motionEnded && (actor->hitFlags & 4U) == 0)
            return;
    }

    actor->moveFlags &= ~0x40U;
    actor->knockbackAcceleration = ((float)(((double)(actor->timeScale)) * (primary ? 1.5 : 0.85)));
    actor->knockbackAcceleration *= actor->followupKnockbackAccelerationScale;
    if (!noSector) {
        actor->hitFlags &= ~0x00200000U;
        actor->hitStateFlags2 &= ~0x00200000U;
    }
    (void)StartVFQueuedAnimation(actor, animation, false);
    ClearVFQueuedAction(actor);
}
#endif

void UpdateVFAutoFollowup(VFActor *actor) {
    bool needsMotion;
    const uint16_t animation = ((uint16_t)(actor->defaultReactionAnimationId));
    if ((actor->hitStateFlags2 & 0x200U) != 0 && (actor->currentReactionAnimation & 0x0fffU) == animation) {
        return;
    }
    needsMotion = (actor->postReactionAnimationId == 0 && (actor->moveFlags & 1U) != 0) ||
        (((actor->hitStateFlags & 0x08000000U) == 0 || (actor->hitFlags & 4U) == 0 || actor->currentAnimationEndFrame >= actor->reactionEndFrame) &&
            ((actor->hitFlags & 0x2000U) != 0 || (actor->hitStateFlags & 0x48000100U) != 0 || (actor->hitStateFlags2 & 4U) != 0) &&
            (actor->hitStateFlags & 0x00200000U) == 0);
    if (needsMotion)
        (void)StartVFQueuedAnimation(actor, animation, false);
}

void UpdateVFCameraAssistStep(VFActor *actor) {
    VFActor *target;
    bool mirror;
    bool sector2;
    size_t offset;
    float distance;
    float scale;
    float dx;
    float dz;
    const MotionInformationWork *motion;
    if ((actor->inputFlags & 0x00c0U) == 0)
        return;
    target = &(*actor->game->actors[((uint8_t)(actor->targetSlotIndex))]);
    mirror = (actor->moveFlags & 0x40U) != 0;
    sector2 = (actor->inputFlags & 0x80U) != 0;
    offset = sector2 == mirror ? 250U : 252U;
    distance = actor->FMW_U6 contactPoints[((uint8_t)(actor->targetSlotIndex))];
    scale = 0.005f / distance;
    dx = (target->FMWP_U2 contactCurrentPosition.x - actor->FMWP_U2 contactCurrentPosition.x) * scale;
    dz = (target->FMWP_U2 contactCurrentPosition.z - actor->FMWP_U2 contactCurrentPosition.z) * scale;
    if ((actor->inputFlags & 0x20U) != 0) {
        actor->position.x += dx;
        actor->position.z += dz;
    } else if ((actor->inputFlags & 0x10U) != 0) {
        actor->position.x -= dx;
        actor->position.z -= dz;
    }
    motion = ((const MotionInformationWork *)(actor->motion));
    if ((actor->hitStateFlags2 & 0x400U) == 0 || (motion->motionFlags & 2U) != 0) {
        (void)StartVFQueuedAnimation(actor, VFAnimationTableValue(actor, offset), false);
    }
}

void UpdateVFSynchronizedReaction(VFActor *actor) {
    VFActor *const target = actor->FMW_U1 targetActor;
    if (!target) {
        ClearVFQueuedAction(actor);
        return;
    }
    if (actor->hitPhase == 0) {
        uint16_t targetWindowRemaining;
        uint16_t ownWindowRemaining;
        actor->pendingAnimationId = VFCore_ActionAnimation(actor->queuedAction.opcode, actor->queuedAction.index);
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        targetWindowRemaining = ((uint16_t)(target->attackWindowEndFrame - target->currentAnimationEndFrame));
        ownWindowRemaining = ((uint16_t)(actor->attackWindowEndFrame - 1U));
        if (targetWindowRemaining < ownWindowRemaining) {
            actor->currentAnimationEndFrame = ((uint16_t)(target->currentAnimationEndFrame + actor->attackWindowEndFrame - target->attackWindowEndFrame));
        }
        actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        if (actor->game && (actor->game->flags & 9U) == 0 && actor->character) {
            SOND_EmitVFSynchronizedReactionSound(actor->character);
        }
        ++actor->hitPhase;
        return;
    }
    if (actor->hitPhase == 1 && actor->currentAnimationEndFrame >= actor->reactionMidFrame) {
        if ((target->hitStateFlags2 & 4U) != 0 || (target->hitStateFlags2 & 0x100U) == 0) {
            ++actor->hitPhase;
        } else {
            --actor->currentAnimationEndFrame;
        }
    } else if (actor->hitPhase == 2 && actor->currentAnimationEndFrame >= actor->reactionEndFrame) {
        ClearVFQueuedAction(actor);
    }
}

#if defined(SHENMUE_S1_SHC)
bool vfIsYawWithin(int32_t yaw, int32_t center, int16_t range);

void UpdateVFCameraRelativeDodge(VFActor *actor) {
    const VFMAData *game;
    uint32_t groundFlags;
    uint32_t moveFlags;
    int32_t angle;
    uint16_t offset;
    if (VFR_ACTION_STATE(actor->nextAction) == VFR_ACTION_STATE(actor->queuedAction))
        return;
    groundFlags = actor->groundContactFlags;
    moveFlags = actor->moveFlags;
    game = actor->game;
    angle = (int8_t)actor->slotIndex == game->playerSlot && (game->gameFlags & 0x00400000U) == 0
                ? (int16_t)actor->cameraAngleOffset
                : (int16_t)actor->cameraAngle;

    if ((groundFlags & 1U) == 0) {
        if (vfIsYawWithin(angle, 0x4000, 0x2000)) {
            offset = 30;
            if ((moveFlags & 0x40U) == 0)
                offset = 32;
        } else {
            offset = 32;
            if ((moveFlags & 0x40U) == 0)
                offset = 30;
        }
    } else {
        if (vfIsYawWithin(angle, -0x4000, 0x2000)) {
            offset = 236;
            if ((moveFlags & 0x40U) == 0)
                offset = 238;
        } else {
            offset = 238;
            if ((moveFlags & 0x40U) == 0)
                offset = 236;
        }
    }
    {
        const uint16_t animation = (uint16_t)VFR_TABLE_ANIMATION(actor, offset);
        actor->pendingAnimationId = animation;
    }
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    VFR_COPY_NEXT_ACTION(actor);
}
#endif

void UpdateVFSimpleReactionLifecycle(VFActor *actor) {
    MotionInformationWork *motion = ((MotionInformationWork *)(actor->motion));
    if (actor->hitPhase == 0) {
        actor->pendingAnimationId = (int16_t)VFR_ACTION_ID(actor->queuedAction);
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        ++actor->hitPhase;
    }
    if (motion->currentAnimId == 0)
        VFR_CLEAR_ACTION(actor->queuedAction);
}

#if defined(SHENMUE_S1_SHC)
void UpdateVFKnockdownSequence(VFActor *actor) {
    int16_t current;
    int16_t threshold;

    if (actor->hitPhase == 1)
        goto Hold;
    if (actor->hitPhase == 2)
        goto Sink;
    if (actor->hitPhase == 3)
        goto Finish;

    actor->pendingAnimationId = (int16_t)VFR_ACTION_ID(actor->queuedAction);
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    actor->minimumGroundY = actor->groundY;
    ++actor->hitPhase;

Hold:
    actor->position.y = actor->minimumGroundY;
    current = (int16_t)vfScaleFrames(actor->animationScale, actor->currentAnimationEndFrame);
    threshold = (int16_t)vfScaleFrames(actor->animationScale, 14);
    if (current <= threshold)
        return;
    ++actor->hitPhase;

Sink:
    --actor->currentAnimationEndFrame;
    actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
    actor->position.y -= 0.2f;
    if (!(actor->downedReferenceY + 0.5f > actor->position.y))
        return;
    ++actor->hitPhase;

Finish:
    if (actor->currentAnimationEndFrame >= actor->reactionMidFrame)
        *(VFActionBitsType *)&actor->queuedAction = 0x0d000000U;
}
#else
void UpdateVFKnockdownSequence(VFActor *actor) {
    if (actor->hitPhase != 1 && actor->hitPhase != 2 && actor->hitPhase != 3) {
        actor->pendingAnimationId = ((uint32_t)(((int16_t)(VFCore_ActionAnimation(actor->queuedAction.opcode, actor->queuedAction.index)))));
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        ++actor->hitPhase;
        actor->minimumGroundY = actor->groundY;
    }
    if (actor->hitPhase != 2 && actor->hitPhase != 3) {
        int16_t current;
        int16_t threshold;
        actor->position.y = actor->minimumGroundY;
        current = ((uint16_t)(vfScaleFrames(actor->animationScale, actor->currentAnimationEndFrame)));
        threshold = ((uint16_t)(vfScaleFrames(actor->animationScale, 14)));
        if (current <= threshold)
            return;
        ++actor->hitPhase;
    }
    if (actor->hitPhase == 2) {
        --actor->currentAnimationEndFrame;
        actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        actor->position.y = ((float)(((double)(actor->position.y)) - 0.2));
        if (((double)(actor->position.y)) >= ((double)(actor->downedReferenceY)) + 0.5)
            return;
        ++actor->hitPhase;
    }
    if (actor->currentAnimationEndFrame >= actor->reactionMidFrame) {
        memset(&actor->queuedAction, 0, sizeof(actor->queuedAction));
        actor->queuedAction.state = 13;
    }
}
#endif

void UpdateVFTrackingSlide(VFActor *actor) {
    VFActor *target = &(*actor->FMW_U1 targetActor);
    if (actor->hitPhase != 1 && actor->hitPhase != 2) {
        actor->pendingAnimationId = ((uint32_t)(((int16_t)(VFCore_ActionAnimation(actor->queuedAction.opcode, actor->queuedAction.index)))));
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        actor->trackedHitPosition = target->FMWP_U2 contactCurrentPosition;
        ++actor->hitPhase;
    }
    if (actor->hitPhase != 2) {
        float dz;
        float dx;
        uint16_t angle;
        float distance;
        float rootX;
        float rootZ;
        float step;
        const uint16_t current = actor->currentAnimationEndFrame;
        if (current < actor->trackingSlideStartFrame)
            return;
        dz = actor->trackedHitPosition.z - actor->FMWP_U2 contactCurrentPosition.z;
        dx = actor->trackedHitPosition.x - actor->FMWP_U2 contactCurrentPosition.x;
        angle = actor->contactAngles[actor->targetSlotIndex];
        actor->moveFlags |= 0x200U;
        actor->trackedContactAngle = angle;
        distance = SHEN_SQRT(dz * dz + dx * dx);
        if (distance > actor->attackReach)
            dx *= actor->attackReach / distance;
        rootX = sin_fixed16(fixed16_cosine_angle(angle)) * actor->hitReactionScaleX;
        rootZ = sin_fixed16(angle) * actor->hitReactionScaleZ;
        ++actor->hitPhase;
        step = (dx - (rootX - rootZ)) / ((float)(((double)(((float)(actor->attackWindowEndFrame)) - current)) + 1.0));
        actor->trackingSlideStepX = step;
        actor->trackingSlideStepZ = step;
    }
    if (actor->currentAnimationEndFrame > actor->attackWindowEndFrame) {
        memset(&actor->queuedAction, 0, sizeof(actor->queuedAction));
    } else {
        actor->position.x += actor->trackingSlideStepX;
        actor->position.z += actor->trackingSlideStepZ;
    }
}

void UpdateVFSimpleHitReaction(VFActor *actor) {
    const int16_t decremented = ((int16_t)(actor->hitStunFrames - 1U));
    actor->hitStunFrames = decremented < 0 ? 0U : ((uint16_t)(decremented));
    actor->reactionTimer += actor->knockbackStrength;
    if (actor->hitPhase == 0) {
        const uint16_t animation = VFCore_ActionAnimation(actor->queuedAction.opcode, actor->queuedAction.index);
        actor->moveFlags |= 0x10U;
        actor->moveVelocity.x = actor->pendingKnockback.x;
        actor->moveVelocity.z = actor->pendingKnockback.z;
        actor->knockbackSlideX = actor->pendingKnockback.x * 5.0f;
        actor->knockbackSlideZ = actor->pendingKnockback.z * 5.0f;
        (void)StartVFQueuedAnimation(actor, animation, true);
        actor->hitStateFlags2 |= 1U;
        if (actor->reactionWindowPhase == 0) {
            actor->reactionEndFrame = ((uint16_t)(actor->reactionAnimationEndFrame));
            actor->attackWindowEndFrame = 1;
            actor->reactionMidFrame = 1;
        }
        ++actor->hitPhase;
    } else if (actor->hitPhase == 1 && actor->currentAnimationEndFrame == actor->reactionMidFrame) {
        actor->hitStateFlags2 &= ~1U;
        actor->moveFlags &= ~0x10U;
        ClearVFQueuedAction(actor);
    }
}

void UpdateVFFollowupFacingAndMotion(VFActor *actor) {
    const MotionInformationWork *motion;
    float dx;
    float dz;
    int16_t targetYaw;
    int16_t delta;
    bool secondary;
    size_t animationOffset;
    bool hitEvent;
    int32_t animation;
    const VFActor *const target = actor->game->actors[actor->targetSlotIndex];
    dx = actor->FMWP_U2 contactCurrentPosition.x - actor->followTargetPosition.x;
    dz = actor->FMWP_U2 contactCurrentPosition.z - actor->followTargetPosition.z;
    targetYaw = ((int16_t)(Shenmue_Atan2Fixed(dx, dz)));
    delta = ((int16_t)(targetYaw - actor->facingAngle));
    if (actor->facingQuadrantStep != -1)
        actor->forcedTurnState = 0;
    if (actor->forcedTurnState != 0) {
        if (SHEN_ABS(((int32_t)(delta))) <= 4096)
            actor->forcedTurnState = 0;
    } else if (delta > 4096) {
        actor->forcedTurnState = 1;
    } else if (delta < -4096) {
        actor->forcedTurnState = 2;
    }
    if (actor->forcedTurnState == 1)
        actor->facingAngle = ((uint16_t)(actor->facingAngle + 4096U));
    else if (actor->forcedTurnState == 2)
        actor->facingAngle = ((uint16_t)(actor->facingAngle - 4096U));

    secondary = actor->followupState != 1U;
    animationOffset = secondary ? 316U : 314U;
    animation =
        ((int16_t)((((uint16_t)(actor->animationTable[animationOffset])) << 8U) | ((uint16_t)(actor->animationTable[animationOffset + 1U]))));
    motion = ((const MotionInformationWork *)(actor->motion));
    hitEvent = (actor->hitFlags & 0x400U) != 0;
    if ((actor->motionFlags & 0x08000000U) == 0 || (actor->hitFlags & 0x4U) != 0 || (motion->motionFlags & 2U) != 0 || (hitEvent != !secondary)) {
        actor->moveFlags &= ~0x40U;
        actor->pendingAnimationId = animation;
        if (secondary) {
            const double multiplier =
                (target->hitStateFlags2 & 0x20000000U) != 0 && (target->groundContactFlags & 1U) != 0 && (actor->groundContactFlags & 1U) == 0 ? 1.2 : 0.85;
            actor->knockbackAcceleration = ((float)(((double)(actor->timeScale)) * multiplier));
        }
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        ClearVFQueuedAction(actor);
    }
}

#if !defined(SHENMUE_S1_SHC)
const VFReactionEventEntry *vfFindQueuedReactionEventEntry(const VFActor *actor, uint8_t event) {
    uint8_t remaining;
    const VFReactionEventEntry *entry = actor->reactionEventTable;
    for (remaining = ((uint8_t)(actor->reactionEventCount)); remaining != 0; --remaining, ++entry) {
        if (((int8_t)(entry->event)) == event || (event == 4 && entry->event == 1))
            return entry;
    }
    return nullptr;
}
#endif

void vfCopyActionToQueuedActionAndResetHitPhase(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    if (VFR_ACTION_STATE(actor->queuedAction) != 13)
        actor->hitPhase = 0;
    VFR_COPY_NEXT_ACTION(actor);
#else
    const bool reset = actor->queuedAction.state != 13;
    actor->queuedAction = actor->nextAction;
    if (reset)
        actor->hitPhase = 0;
#endif
}

void VF_SetKnockbackAnimationVariablesAndTriggerReaction(VFActor *actor) {
    const uint16_t frame = actor->currentAnimationEndFrame;
    if (frame > (uint16_t)vfScaleFrames(actor->animationScale, 9) || VFR_ACTION_STATE(actor->nextAction) != VFR_ACTION_STATE(actor->queuedAction)) {
        actor->pendingAnimationId = VFR_TABLE_ANIMATION(actor, 290);
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        VFR_COPY_NEXT_ACTION(actor);
    }
}

void vfQueueStepAnimationIfDue(VFActor *actor) {
    const uint16_t frame = actor->currentAnimationEndFrame;
    if (frame > (uint16_t)vfScaleFrames(actor->animationScale, 9) || VFR_ACTION_STATE(actor->nextAction) != VFR_ACTION_STATE(actor->queuedAction)) {
        actor->pendingAnimationId = VFR_TABLE_ANIMATION(actor, 286);
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        VFR_COPY_NEXT_ACTION(actor);
    }
}

void vfQueueReactionEventFromEntryTable(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    const uint16_t event = VFR_ACTION_ID(actor->nextAction);
    if (vfFindQueuedReactionEventEntry(actor, (uint8_t)event))
        actor->queuedReactionEvent = event;
#else
    if (vfFindQueuedReactionEventEntry(actor, actor->nextAction.opcode))
        actor->queuedReactionEvent = VFCore_ActionAnimation(actor->nextAction.opcode, actor->nextAction.index);
#endif
}

void VFM_ResetHitPhase(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    actor->hitPhase = 0;
    VFR_COPY_NEXT_ACTION(actor);
#else
    actor->queuedAction = actor->nextAction;
    actor->hitPhase = 0;
#endif
}

void VFActor_UpdateQueuedActionIdx(VFActor *actor) {
    if (VFR_ACTION_STATE(actor->nextAction) != VFR_ACTION_STATE(actor->queuedAction)) {
        VFR_COPY_NEXT_ACTION(actor);
#if defined(SHENMUE_S1_SHC)
        actor->hitPhase = 0;
        actor->actionPhaseFrameCounter = 0;
#else
        actor->actionPhaseFrameCounter = 0;
        actor->hitPhase = 0;
#endif
    }
}

void VFActor_ClearActionFields(VFActor *actor) {
    VFR_COPY_NEXT_ACTION(actor);
#if defined(SHENMUE_S1_SHC)
    actor->hitPhase = 0;
    actor->actionPhaseFrameCounter = 0;
#else
    actor->actionPhaseFrameCounter = 0;
    actor->hitPhase = 0;
#endif
}

void vfActionNoOp(VFActor *actor) {
    (void)actor;
}

void vfDispatchQueuedReactionEvent(VFActor *actor) {
    switch (actor->queuedReactionEvent) {
    case 0:
        return;
    case 31:
        actor->pendingAnimationId = actor->queuedReactionAnimationId;
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        return;
    case 30:
        if ((actor->hitStateFlags2 & 0x100U) != 0) {
            actor->pendingAnimationId = actor->queuedKnockbackReactionAnimId;
            actor->knockbackAcceleration = actor->game->knockbackAmount;
            (void)ApplyPendingHitReaction(VFR_REF(actor));
            actor->queuedReactionEvent = 0;
            actor->reactionEventCount = 0;
            actor->reactionEventTable = nullptr;
            actor->queuedReactionAnimationId = 0;
        }
        return;
    default: {
        uint16_t frames;
        uint16_t threshold;
        const VFReactionEventEntry *entry = vfFindQueuedReactionEventEntry(actor, ((uint8_t)(actor->queuedReactionEvent)));
        if (!entry) {
            actor->queuedReactionEvent = 0;
            return;
        }
        frames = ReadPackedU16(&entry->frame);
        threshold = actor->animationScale == 1.0f ? frames : ((uint16_t)(actor->animationScale * frames + 0.5f));
        if (actor->currentAnimationEndFrame >= threshold) {
            actor->pendingAnimationId = ReadPackedU16(&entry->animation);
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        }
        return;
    }
    }
}

#if !defined(SHENMUE_S1_SHC)
void vfReactionApplyRootMotionAndReconcilePair(VFActor *actor) {
    VFActor *pair = &(*actor->pairedActor);
    MotionInformationWork *motion = ((MotionInformationWork *)(actor->motion));
    MotionInformationWork *pairedMotion = ((MotionInformationWork *)(pair->motion));
    const uint32_t flags = actor->hitFlags;
    const int32_t animation = ((int16_t)(VFCore_ActionAnimation(actor->queuedAction.opcode, actor->queuedAction.index)));
    if ((flags & 0xc0000U) != 0 && animation != 0 && actor->currentReactionAnimation != animation) {
        Vector3 outgoing = SHEN_ZERO;
        actor->moveFlags &= ~0x10U;
        actor->hitStateFlags2 &= ~0x60U;
        actor->pendingAnimationId = ((uint32_t)(animation));
        actor->knockbackAcceleration = actor->timeScale;
        (void)MOTN_ReadVfRootPosition(&((*motion)), ((float)(((int16_t)((((double)(actor->currentAnimationEndFrame)) - 1.0) * actor->timeScale)))), &(outgoing));
        (void)ApplyPendingHitReaction(VFR_REF(actor));
        if ((flags & 0x40000U) != 0 && (actor->hitStateFlags2 & 0x80U) == 0) {
            Vector3 carry;
            vfRotateRootTranslation(-((int16_t)(actor->facingAngle)), &outgoing, &carry);
            actor->separation.x = 0.0f;
            actor->separation.z = 0.0f;
            actor->position.x += carry.x;
            actor->position.z += carry.z;
            actor->FMWP_U2 contactCurrentPosition.x += carry.x;
            actor->FMWP_U2 contactCurrentPosition.z += carry.z;
        }
        if ((actor->hitStateFlags & 0x400U) != 0)
            actor->moveFlags |= 0x10U;
        if ((flags & 0x40000U) != 0) {
            actor->hitPhase = 3;
            return;
        }
        actor->hitPhase = 4;
    }
    if (actor->hitPhase == 1) {
        Vector3 ownRotated;
        Vector3 pairedRotated;
        Vector3 ownRoot = SHEN_ZERO;
        Vector3 pairedRoot = SHEN_ZERO;
        (void)MOTN_ReadVfRootPosition(&((*motion)), 0.0f, &(ownRoot));
        (void)MOTN_ReadVfRootPosition(&((*pairedMotion)), 0.0f, &(pairedRoot));
        vfRotateRootTranslation(-((int16_t)(pair->facingAngle)), &ownRoot, &ownRotated);
        vfRotateRootTranslation(-((int16_t)(pair->facingAngle)), &pairedRoot, &pairedRotated);
        actor->pairAnchor.x = actor->position.x - ownRotated.x;
        actor->pairAnchor.z = actor->position.z - ownRotated.z;
        actor->separation.x = pair->position.x - pairedRotated.x - actor->pairAnchor.x;
        actor->separation.z = pair->position.z - pairedRotated.z - actor->pairAnchor.z;
        actor->hitPhase = 3;
    } else if (actor->hitPhase == 2) {
        actor->hitPhase = 3;
    }
    if (actor->hitPhase == 3) {
        if ((actor->hitStateFlags & 0x400U) != 0)
            actor->moveFlags |= 0x10U;
        if ((pair->hitStateFlags2 & 0x80000U) != 0) {
            const int16_t difference = ((int16_t)(pair->facingAngle - actor->facingAngle));
            if (((uint16_t)(difference + 128)) > 256U)
                actor->facingAngle = ((uint16_t)(actor->facingAngle + difference / 2));
        }
        if (((double)(SHEN_FABS(actor->separation.x))) > 0.001) {
            actor->separation.x *= 0.5f;
            actor->position.x += actor->separation.x;
            actor->FMWP_U2 contactCurrentPosition.x += actor->separation.x;
        }
        if (((double)(SHEN_FABS(actor->separation.z))) > 0.001) {
            actor->separation.z *= 0.5f;
            actor->position.z += actor->separation.z;
            actor->FMWP_U2 contactCurrentPosition.z += actor->separation.z;
        }
    }
    if (actor->hitPhase == 3 || actor->hitPhase == 4) {
        if (pair->latchedPairContactPriority == 0) {
            if ((actor->triggerMask & 8U) != 0)
                actor->triggerState |= 8U;
            if ((actor->triggerMask & 2U) != 0 && ((uint16_t)(((int8_t)(actor->fighterRankId)))) == actor->requiredFighterRank)
                actor->triggerState |= 2U;
            pair->fighterIdAlt3 = actor->fighterRankId;
        }
        if (actor->currentAnimationEndFrame >= actor->reactionEndFrame)
            motion->motionFlags &= ~8U;
        if (actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionAnimationEndFrame))) {
            actor->moveFlags &= ~0x10U;
            if (actor->previousHitStateFlags == 4) {
                actor->hitStunFrames = 2;
                memset(&actor->action, 0, sizeof(actor->action));
                actor->action.state = 13;
            } else {
                const uint16_t followup = ((uint16_t)(actor->postReactionAnimationId));
                if (followup != 0 && (actor->hitStateFlags & 0xc00U) != 0) {
                    const uint16_t next = followup == 0xffffU ? actor->currentReactionAnimation : followup;
                    memset(&actor->action, 0, sizeof(actor->action));
                    actor->action.opcode = ((uint8_t)(next));
                    actor->action.index = ((uint8_t)(next >> 8U));
                    actor->action.state = 16;
                }
                memset(&actor->queuedAction, 0, sizeof(actor->queuedAction));
            }
        }
        return;
    }
    actor->moveFlags &= ~0x10U;
    actor->pendingAnimationId = ((uint32_t)(animation));
    actor->knockbackAcceleration = actor->timeScale;
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    if (actor->game->reactionTypeIndex == 0)
        vfSelectHitReactionSequence(actor, (actor->queuedAction.resolve & 1U) != 0 ? 4U : 3U);
    ++actor->hitPhase;
    memset(&actor->moveVelocity, 0, sizeof(actor->moveVelocity));
}
#endif

void vfUpdatePairedHitReactionState(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    VFActor *source = actor->FMWP_U hitSourceActor;
    uint8_t align;
    Vector3 sourceRoot;
    Vector3 outgoing;
    Vector3 aligned;
    ((MotionInformationWork *)actor->motion)->motionFlags &= ~8U;
    if (actor->hitPhase == 1)
        goto Phase1;
    if (actor->hitPhase == 2)
        goto Phase2;
    if (actor->hitPhase == 3)
        goto Phase3;
    if (actor->hitPhase == 4)
        goto Phase4;

    align = 0;
    actor->pendingAnimationId = (uint32_t)(int16_t)VFR_ACTION_ID(actor->queuedAction);
    actor->knockbackAcceleration = actor->timeScale;
    if ((actor->hitFlags & 0x80000U) != 0) {
        align = 1;
        (void)MOTN_ReadVfRootPosition((MotionInformationWork *)actor->motion,
                                      (float)(int16_t)((actor->currentAnimationEndFrame - 1.0f) * actor->knockbackAcceleration), &outgoing);
        actor->hitStateFlags2 &= ~0x40U;
        if ((actor->hitFlags & 0x100000U) != 0)
            actor->facingAngle ^= 0x8000U;
    }
    (void)ApplyPendingHitReactionRealignYaw(VFR_REF(actor));
    if (align == 1) {
        (void)MOTN_ReadVfRootPosition((MotionInformationWork *)source->motion, 0.0f, &sourceRoot);
        outgoing.x -= sourceRoot.x;
        outgoing.z -= sourceRoot.z;
        vfRotateRootTranslation(-(int16_t)source->facingAngle, &outgoing, &aligned);
        actor->position.x = source->position.x + aligned.x;
        actor->position.z = source->position.z + aligned.z;
    }
    actor->moveFacingAngle = source->facingAngleStep;
    actor->moveFlags |= 0x10U;
    actor->moveVelocity.x = actor->moveVelocity.y = actor->moveVelocity.z = 0.0f;
    ++actor->hitPhase;
    return;

Phase1:
    {
        if (actor->knockbackAnimationEndFrame > actor->currentAnimationEndFrame) {
#else
    bool align;
    Vector3 outgoing;
    VFActor *source = &(*actor->FMWP_U hitSourceActor);
    MotionInformationWork *motion = ((MotionInformationWork *)(actor->motion));
    motion->motionFlags &= ~8U;
    if (actor->hitPhase == 1) {
        if (actor->currentAnimationEndFrame < actor->knockbackAnimationEndFrame) {
#endif
            if ((actor->hitStateFlags2 & 0x10U) != 0)
                vfSelectFallLandingMotion(actor);
            if ((source->hitStateFlags2 & 0x40000U) == 0 && (actor->hitStateFlags2 & 0x80000U) != 0 &&
                (uint16_t)actor->field332 > actor->currentAnimationEndFrame) {
                actor->moveFlags &= ~0x10U;
#if defined(SHENMUE_S1_SHC)
                *(VFActionBitsType *)&actor->action = 0x01000000U;
                actor->hitStateFlags2 &= ~0x40U;
#else
                actor->hitStateFlags2 &= ~0x40U;
                memset(&actor->action, 0, sizeof(actor->action));
                actor->action.state = 1;
#endif
                if ((actor->hitFlags & 0x40U) != 0) {
                    actor->hitStateFlags2 |= 0x40U;
                    actor->facingAngleStep = 0x8000U;
                }
            }
            return;
        }
        actor->moveFlags &= ~8U;
#if defined(SHENMUE_S1_SHC)
        ++actor->hitPhase;
    }
Phase2:
    {
#else
        actor->hitPhase = 2;
    }
    if (actor->hitPhase == 2) {
#endif
        if ((actor->moveFlags & 4U) != 0) {
            actor->currentAnimationEndFrame = actor->knockbackAnimationEndFrame;
#if defined(SHENMUE_S1_SHC)
            actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
#else
            actor->previousAnimationEndFrame = actor->knockbackAnimationEndFrame;
#endif
            return;
        }
        actor->hitStateFlags2 &= ~0x10U;
        if ((actor->motionFlags & 1U) == 0) {
#if defined(SHENMUE_S1_SHC)
            const uint8_t stun = (uint8_t)(int)(actor->animationScale * (uint8_t)actor->hitDamage) >> 1;
            if ((actor->hitStateFlags2 & 0x4000U) != 0) {
                actor->hitStunFrames = (uint8_t)(stun + actor->guardImpactAccum);
#else
            const bool special = (actor->hitStateFlags2 & 0x4000U) != 0;
            if (special) {
                actor->hitStunFrames =
                    ((uint8_t)(((uint8_t)(actor->guardImpactAccum)) + (((uint8_t)(((int)(((uint8_t)(actor->hitDamage)) * actor->animationScale)))) >> 1U)));
#endif
                actor->guardImpactAccum = 0;
            }
            if ((actor->hitStateFlags & 0xc00U) != 0) {
                actor->hitPhase = 4;
#if defined(SHENMUE_S1_SHC)
                goto Phase4;
#endif
            } else {
                uint8_t selection;
#if defined(SHENMUE_S1_SHC)
                int16_t damage = (source->hitStateFlags & 0x400U) != 0 ? ((const uint8_t *)&source->skipAlignment)[1] : (uint8_t)source->hitDamage;
                selection = (uint8_t)actor->game->battleMeta.waves[(int8_t)actor->slotIndex]->selectFlags;
#else
                int16_t damage =
                    (source->hitStateFlags & 0x400U) != 0 ? ((uint8_t)(((uint16_t)(source->skipAlignment)) >> 8U)) : ((uint8_t)(source->hitDamage));
                selection = ((uint8_t)(actor->game->battleMeta.waves[actor->slotIndex]->selectFlags));
#endif
                if (((selection & 0x80U) != 0 && (source->hitStateFlags & 0x4000008U) != 0) ||
                    ((selection & 0x20U) != 0 && (source->hitStateFlags & 0x4000000U) != 0))
                    damage = actor->currentHp;
#if defined(SHENMUE_S1_SHC)
                if (damage == 0) {
                    if ((actor->hitStateFlags2 & 0x4000U) == 0) {
                        actor->moveFlags &= ~0x10U;
                        VFR_CLEAR_ACTION(actor->queuedAction);
                        ((MotionInformationWork *)actor->motion)->motionFlags &= ~8U;
                        return;
                    }
                } else {
                    damage = (int16_t)(int)(damage * VF_GetLocalActorAnimScale(source) + 0.5f);
                    vfHandleImpactSfxAndDefeat(actor, damage, 0);
                }
#else
                if (damage != 0) {
                    vfHandleImpactSfxAndDefeat(actor, ((int16_t)(((int32_t)(((double)(VF_GetLocalActorAnimScale(source) * damage)) + 0.5)))), 0);
                } else if (!special) {
                    actor->moveFlags &= ~0x10U;
                    VFR_CLEAR_ACTION(actor->queuedAction);
                    motion->motionFlags &= ~8U;
                    return;
                }
#endif
                if ((actor->hitStateFlags2 & 0x4000U) == 0) {
#if defined(SHENMUE_S1_SHC)
                    if (!actor->currentHp) {
                        const VFReactionEventEntry *entry = vfFindQueuedReactionEventEntry(actor, 3);
                        if (entry) {
                            actor->queuedReactionEvent = (int8_t)entry->event;
                            ++actor->hitPhase;
                        } else {
                            *(VFActionBitsType *)&actor->action = 0x0c000207U;
                        }
                    } else {
                        actor->moveFlags &= ~0x10U;
                        VFR_CLEAR_ACTION(actor->queuedAction);
                    }
#else
                    if (actor->currentHp != 0) {
                        actor->moveFlags &= ~0x10U;
                        VFR_CLEAR_ACTION(actor->queuedAction);
                        return;
                    }
                    if (vfFindQueuedReactionEventEntry(actor, 3)) {
                        actor->queuedReactionEvent = 3;
                        ++actor->hitPhase;
                    } else {
                        memset(&actor->action, 0, sizeof(actor->action));
                        actor->action.opcode = 7;
                        actor->action.index = 2;
                        actor->action.state = 12;
                    }
#endif
                    return;
                }
            }
        }
#if defined(SHENMUE_S1_SHC)
        ++actor->hitPhase;
    }
Phase3:
    if (actor->currentAnimationEndFrame >= (uint16_t)actor->reactionAnimationEndFrame) {
        if ((actor->moveFlags & 0x20U) != 0 || actor->currentHp <= 0) {
            actor->hitStateFlags2 |= 0x14000U;
            actor->hitStateFlags2 &= ~0x80000U;
        } else {
            *(VFActionBitsType *)&actor->action = 0x0d000000U;
        }
    }
    return;
Phase4:
    {
#else
        if (actor->hitPhase == 2)
            ++actor->hitPhase;
    }
    if (actor->hitPhase == 4) {
#endif
        if (actor->currentAnimationEndFrame >= (uint16_t)actor->reactionAnimationEndFrame) {
#if defined(SHENMUE_S1_SHC)
            const uint32_t followup = (uint16_t)actor->postReactionAnimationId;
            if (followup != 0 && followup != 0xffffU && (actor->hitStateFlags & 0xc00U) != 0)
                *(VFActionBitsType *)&actor->action = 0x10000000U + (uint16_t)actor->postReactionAnimationId;
#else
            const uint16_t followup = ((uint16_t)(actor->postReactionAnimationId));
            if (((uint16_t)(followup - 1U)) <= 65533U && (actor->hitStateFlags & 0xc00U) != 0) {
                memset(&actor->action, 0, sizeof(actor->action));
                actor->action.opcode = ((uint8_t)(followup));
                actor->action.index = ((uint8_t)(followup >> 8U));
                actor->action.state = 16;
            }
#endif
            actor->moveFlags &= ~0x10U;
            VFR_CLEAR_ACTION(actor->queuedAction);
        }
        return;
    }
#if !defined(SHENMUE_S1_SHC)
    if (actor->hitPhase == 3) {
        if (actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionAnimationEndFrame))) {
            if ((actor->moveFlags & 0x20U) != 0 || actor->currentHp <= 0) {
                actor->hitStateFlags2 = (actor->hitStateFlags2 & ~0x94000U) | 0x14000U;
            } else {
                memset(&actor->action, 0, sizeof(actor->action));
                actor->action.state = 13;
            }
        }
        return;
    }
    align = (actor->hitFlags & 0x80000U) != 0;
    memset(&outgoing, 0, sizeof(outgoing));
    actor->pendingAnimationId = ((uint32_t)(((int16_t)(VFCore_ActionAnimation(actor->queuedAction.opcode, actor->queuedAction.index)))));
    actor->knockbackAcceleration = actor->timeScale;
    if (align) {
        (void)MOTN_ReadVfRootPosition(&((*motion)), ((float)(((int16_t)((((double)(actor->currentAnimationEndFrame)) - 1.0) * actor->timeScale)))), &(outgoing));
        actor->hitStateFlags2 &= ~0x40U;
        if ((actor->hitFlags & 0x100000U) != 0)
            actor->facingAngle ^= 0x8000U;
    }
    (void)ApplyPendingHitReactionRealignYaw(VFR_REF(actor));
    if (align) {
        Vector3 sourceRoot = SHEN_ZERO;
        Vector3 alignedOffset;
        Vector3 aligned;
        (void)MOTN_ReadVfRootPosition(&(*((MotionInformationWork *)(source->motion))), 0.0f, &(sourceRoot));
        alignedOffset.x = outgoing.x - sourceRoot.x;
        alignedOffset.y = 0.0f;
        alignedOffset.z = outgoing.z - sourceRoot.z;
        vfRotateRootTranslation(-((int16_t)(source->facingAngle)), &alignedOffset, &aligned);
        actor->position.x = source->position.x + aligned.x;
        actor->position.z = source->position.z + aligned.z;
    }
    actor->moveFlags |= 0x10U;
    actor->moveFacingAngle = source->facingAngleStep;
    memset(&actor->moveVelocity, 0, sizeof(actor->moveVelocity));
    ++actor->hitPhase;
#endif
}

void vfRemoveQueuedActionAtEnd(VFActor *actor) {
    if (actor->currentAnimationEndFrame >= ((uint16_t)(actor->reactionAnimationEndFrame)))
        VFR_CLEAR_ACTION(actor->queuedAction);
}

#undef VFR_ACTION_STATE
#undef VFR_RESTART_REVERSED
#undef VFR_ACTION_RESOLVE
#undef VFR_TABLE_ENTRY
#undef VFR_FIGHTER_ID
#undef VFR_TABLE_ANIMATION
#undef VFR_ACTION_ID
#undef VFR_COPY_NEXT_ACTION
#undef VFR_CLEAR_ACTION

void vfUpdatePairedReactionSupervisor(VFActor *actor) {

    const VFActor *pair = &(*actor->pairedActor);
    if (actor->hitPhase != 1) {
        actor->hitReactionAnimId = ((int16_t)(pair->currentReactionAnimation));
        actor->hitPhase = 1;
    } else if ((pair->hitStateFlags2 & 0x100U) != 0 && pair->currentReactionAnimation != 0) {
        actor->moveFlags |= 0x1000U;
        UpdateVFFallbackGuardOrReaction(actor);
        return;
    }
    actor->hitStateFlags2 &= ~1U;
    ClearVFQueuedAction(actor);
    return;
}

void VF_SetHitReactionAndClearAction(VFActor *actor) {
    int32_t animation;

    actor->hitStateFlags2 &= ~0x100U;
    if (actor->currentAnimationEndFrame < actor->attackWindowEndFrame)
        return;
    if (actor->FMW_U6 contactPoints[actor->targetSlotIndex] > actor->attackReach) {
        ClearVFQueuedAction(actor);
        return;
    }
    animation = ((int16_t)(VFCore_ActionAnimation(actor->queuedAction.opcode, actor->queuedAction.index)));
    actor->pendingAnimationId = ((uint32_t)(animation));
    actor->queuedAction = vfMakeAction(((uint32_t)(animation + 0x11000000)));
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    ++actor->hitPhase;
    memset(&actor->moveVelocity, 0, sizeof(actor->moveVelocity));
    return;
}

void VFActor_SetupMidAirRecoveryAnimation(VFActor *actor) {
    const int16_t end = ((int16_t)(actor->midairRecoveryEndFrame));
    uint16_t frame = ((uint16_t)(end));
    const bool pairedRecovery = actor->pairedActor->queuedAction.state == 17;
    if (!pairedRecovery) {
        const int16_t elapsed = ((int16_t)(actor->actionPhaseFrameCounter + 1));
        const short duration = VFR_MAX_T(int16_t, 1, ((int16_t)(elapsed + actor->pairFrameOffset - actor->pairReferenceFrame)));
        frame = ((uint16_t)(elapsed * (end - 1) / duration + 1));
    }
    actor->currentAnimationEndFrame = frame;
    actor->previousAnimationEndFrame = frame;
    if (pairedRecovery || frame == end) {
        actor->hitStateFlags2 |= 0x40000U;
        memset(&actor->queuedAction, 0, sizeof(actor->queuedAction));
        actor->queuedAction.state = 16;
        memset(&actor->moveVelocity, 0, sizeof(actor->moveVelocity));
        actor->hitPhase = 1;
    }
    return;
}

void VF_UpdateHitReactionState(VFActor *actor) {
    if (actor->hitPhase == 1) {
        const uint16_t threshold = actor->animationScale == 1.0f ? 10U : ((uint16_t)(actor->animationScale * 10.0f + 0.5f));
        if (actor->currentAnimationEndFrame >= threshold)
            return;
        actor->hitStateFlags2 |= 4U;
        actor->hitPhase = 2;
    }
    if (actor->hitPhase == 2) {
        actor->currentAnimationEndFrame = ((uint16_t)(actor->currentAnimationEndFrame - 2U));
        actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        if (actor->currentAnimationEndFrame <= 1U) {
            actor->hitStateFlags2 &= ~1U;
            ClearVFQueuedAction(actor);
            actor->reactionAnimationEndFrame = 1;
        }
        return;
    }
    (void)ApplyPendingHitReaction(VFR_REF(actor));
    actor->hitStateFlags2 &= ~0x00040000U;
    ++actor->hitPhase;
    if ((actor->hitStateFlags2 & 0x00100000U) != 0) {
        actor->hitStateFlags2 |= 0x40U;
        actor->facingAngleStep = 0x8000U;
    } else {
        actor->facingAngleStep = 0;
    }
    return;
}

void vfTransitionToDefaultGuardAnim(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    const VFActor *target = actor->FMW_U1 targetActor;
    if ((target->counterReactionFlags & 1U) != 0)
        actor->hitStateFlags2 &= ~1U;
    actor->pendingAnimationId = ((uint16_t)(actor->defaultGuardAnimationId));
    if (actor->currentReactionAnimation != actor->pendingAnimationId) {
#else
    uint16_t animation;
    uint16_t current;
    if ((actor->FMW_U1 targetActor->counterReactionFlags & 1U) != 0)
        actor->hitStateFlags2 &= ~1U;
    animation = ((uint16_t)(actor->defaultGuardAnimationId));
    current = actor->currentReactionAnimation;
    actor->pendingAnimationId = animation;
    if (current != animation) {
#endif
        if ((actor->moveFlags & 1U) != 0)
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        else
            vfRestartMotionPreservingProgress(actor);
    }
    return;
}

void vfTransitionToDefaultStanceAnim(VFActor *actor) {
#if defined(SHENMUE_S1_SHC)
    const VFActor *target = actor->FMW_U1 targetActor;
    if ((target->counterReactionFlags & 2U) != 0)
        actor->hitStateFlags2 &= ~1U;
    actor->pendingAnimationId = ((uint16_t)(actor->defaultStanceAnimationId));
    if (actor->currentReactionAnimation != actor->pendingAnimationId) {
#else
    uint16_t animation;
    uint16_t current;
    if ((actor->FMW_U1 targetActor->counterReactionFlags & 2U) != 0)
        actor->hitStateFlags2 &= ~1U;
    animation = ((uint16_t)(actor->defaultStanceAnimationId));
    current = actor->currentReactionAnimation;
    actor->pendingAnimationId = animation;
    if (current != animation) {
#endif
        if ((actor->moveFlags & 1U) != 0)
            (void)ApplyPendingHitReaction(VFR_REF(actor));
        else
            vfRestartMotionPreservingProgress(actor);
    }
    return;
}

void UpdateVFAutoAdvanceLanding(VFActor *actor) {
    VFMAData *const game = actor->game;
    MotionInformationWork *const motion = ((MotionInformationWork *)(actor->motion));
    float groundY;
    if ((game->gameFlags & 0x20U) != 0 || (actor->moveFlags & 0x80U) == 0)
        return;
    actor->moveFlags &= ~0x2000U;
    groundY = actor->groundY;
    if ((actor->moveFlags & 4U) == 0) {
        if (groundY != actor->position.y)
            actor->position.y = groundY;
        motion->mobjCallback = ((void *)(vfclResolveContactPoseConstraints));
        motion->mobjCallbackUser = actor;
        if ((actor->hitFlags & 0x10U) != 0) {
            if (actor->currentAnimationEndFrame >= actor->fallLandingWindowStartFrame && actor->currentAnimationEndFrame < actor->knockbackAnimationEndFrame)
                actor->hitStateFlags2 |= 0x10U;
            else
                actor->hitStateFlags2 &= ~0x10U;
        }
    } else if ((actor->moveFlags & 8U) == 0 &&
               actor->position.y + actor->moveVelocity.y - actor->knockbackStrength * actor->knockbackStrength * game->knockbackGravityScale <
                   actor->knockbackReactionTime + actor->groundY)
        actor->moveFlags |= 0x2000U;
}

void vfUpdateMotionTargetPointAndParams(VFActor *actor) {
    Vector3 position;
    int32_t publish;
    const uint32_t state = actor->hitStateFlags2;
    int32_t angle = 2048;
    const uint32_t flags = actor->motionFlags;
    if ((CAME_ShouldApplyDamping() && ((int8_t)(actor->slotIndex)) == ((int8_t)(actor->game->playerSlot))) || actor->FMW_U1 targetActor->fightStyleIndex == 0x15U ||
        (actor->moveFlags & 0x800000U) != 0 || actor->FMW_U6 contactPoints[actor->targetSlotIndex] > 4.0f || (actor->motionFlags & 0xc00U) != 0 ||
        (state & 0x000fc010U) != 0)
        publish = 0;
    else if ((state & 0x101U) != 0 && (flags & 0x210000U) == 0) {
        publish = 0;
        angle = 16384;
    } else if ((actor->fightStyleIndex == 6U || actor->fightStyleIndex == 0x1bU) && (flags & 0x08000000U) != 0)
        publish = 0;
    else
        publish = 1;
    ((MotionInformationWork *)(actor->motion))->headLookAngleCommand = angle;
    if (publish) {
        mtwkGetCharaBonePosition(actor->targetingCharacter, 47, &position);
        MOTM_SetWorldTarget(actor->character, 6, &position);
    }
}

void vfUpdateMotionStateCategory(VFActor *actor) {
    uint16_t blendFrames;
    const uint32_t hitStateFlags2 = actor->hitStateFlags2;
    const uint32_t motionFlags = actor->motionFlags;
#if !defined(SHENMUE_S1_SHC)
    if (!actor->motion)
        return;
#endif
    if ((hitStateFlags2 & 0x00010000U) != 0) {
        blendFrames = 5;
    } else if ((hitStateFlags2 & 0x00024000U) != 0 || (motionFlags & 0x00200000U) != 0) {
        blendFrames = 1;
    } else if ((hitStateFlags2 & 0x10000000U) != 0 || (motionFlags & 0x02000000U) != 0) {
        blendFrames = 2;
    } else if ((hitStateFlags2 & 0x00000100U) != 0) {
        blendFrames = (uint16_t)(actor->attackWindowEndFrame - actor->currentAnimationEndFrame);
    } else {
        blendFrames = 8;
    }
    blendFrames = (uint16_t)vfScaleFrames(actor->animationScale, blendFrames);
    if (blendFrames == 0)
        blendFrames = 1;
    else if (blendFrames > 8)
        blendFrames = 8;
#if defined(SHENMUE_S1_SHC)
    if ((actor->game->gameFlags & 0x01000000U) != 0 || (actor->hitStateFlags & 0x00008000U) != 0)
        blendFrames = 1;
    ((MotionInformationWork *)actor->motion)->blendFrameCount = blendFrames;
    ((MotionInformationWork *)actor->motion)->blendMode = 1;
#else
    if ((actor->game && (actor->game->gameFlags & 0x01000000U) != 0) || (actor->hitStateFlags & 0x00000004U) != 0)
        blendFrames = 1;
    ((MotionInformationWork *)actor->motion)->blendFrameCount = blendFrames;
#endif
}

void vfSelectCombatShadowLights(VFActor *actor) {
    Character *const character = actor->character;

    CHAR_SetShadowMode(character, 0);
    switch (LGHT_GetMode()) {
    case 2: {
        int32_t index;
        int32_t nearest = -1;
        float nearestDistance = 1000.0f;
        Vector3 position;
        for (index = 0; index < 32; ++index) {
            float distance;
            lightDisableMaskBit(character, index);
            if (!GetLightEnabled(index))
                continue;
            GetLightPosition(index, &position);
            distance = CalculateDistanceSquaredBetweenPoints(&position, &actor->u2.contactCurrentPosition);
            if (nearestDistance > distance) {
                nearest = index;
                nearestDistance = distance;
            }
        }
        if (nearest != -1)
            lightEnableMaskBit(character, nearest);
        break;
    }
    case 3:
    default: {
        int32_t index;
        for (index = 0; index < 32; ++index) {
            if (index == 0 || index == 2)
                lightEnableMaskBit(character, index);
            else
                lightDisableMaskBit(character, index);
        }
        break;
    }
    }
}

void vfUpdateReactAnimationFrames(VFActor *actor);

void vfResolveKnockbackLanding(VFActor *actor);

void UpdateRepeatedReactionHistory(register VFActor *actor) {
    register uint8_t first;
    uint8_t second;
    uint8_t rankIndex;
    VFActor *hitSource;
    VFSlotRuntimeState *const slot = g_pFightMain->slotRuntime[((int8_t)(actor->slotIndex))];
    VFActor *const target = g_pFightMain->actors[actor->targetSlotIndex];
    const uint32_t targetHitFlags = target->hitFlags;
    if ((targetHitFlags & 0x100U) != 0 && (actor->hitStateFlags2 & 0x00024000U) != 0 && actor->currentReactionAnimation != actor->previousAnimationId &&
        (targetHitFlags & 0x2U) == 0 && (actor->hitStateFlags2 & 0x10000U) == 0) {
        slot->VFSRS_U4_U reactionAnimationHistory[slot->VFSRS_U4_U reactionAnimationHistoryIndex] = target->currentReactionAnimation & 0x0fffU;
        ++slot->VFSRS_U4_U reactionAnimationHistoryIndex;
        if (slot->VFSRS_U4_U reactionAnimationHistoryIndex > 3)
            slot->VFSRS_U4_U reactionAnimationHistoryIndex = 0;
    }
    slot->aiFlags &= ~0x400U;
    for (first = 0; first < 3; ++first) {
        const int32_t animation = slot->VFSRS_U4_U reactionAnimationHistory[first];
        if (animation == 0)
            continue;
        for (second = first + 1; second < 4; ++second) {
            if (slot->VFSRS_U4_U reactionAnimationHistory[second] == animation) {
                slot->aiFlags |= 0x400U;
                slot->VFSRS_U4_U repeatedReactionAnimation = animation;
                break;
            }
        }
        if ((slot->aiFlags & 0x400U) != 0)
            break;
    }
    hitSource = actor->FMWP_U hitSourceActor;
    if ((actor->previousHitStateFlags2 & 0x80000U) == 0 && (actor->hitStateFlags2 & 0x80000U) != 0 && hitSource && hitSource->fightStyleIndex == 0 &&
        hitSource->pairContactPriority != 0) {
        slot->VFSRS_U4_U rankHistory[slot->VFSRS_U4_U rankHistoryIndex] = ((int8_t)(hitSource->fighterRankId));
        ++slot->VFSRS_U4_U rankHistoryIndex;
        if (slot->VFSRS_U4_U rankHistoryIndex == 3)
            slot->VFSRS_U4_U rankHistoryIndex = 0;
    }
    slot->VFSRS_U4_U repeatedRankCount = 0;
    if (hitSource && hitSource->fightStyleIndex == 0 && slot->VFSRS_U4_U rankHistory[1] != 0) {
        for (rankIndex = 0; rankIndex < 3; ++rankIndex) {
            if (((uint16_t)(slot->VFSRS_U4_U rankHistory[rankIndex])) == ((int8_t)(hitSource->fighterRankId)))
                ++slot->VFSRS_U4_U repeatedRankCount;
        }
    }
}

int32_t vfPredictKnockbackFramesToZ(const VFActor *actor, float targetY) {
    float frames;
    float height;
    float velocity;
    if ((actor->moveFlags & 4U) == 0)
        return 0;
    frames = 0.0f;
    height = actor->FMWP_U2 contactCurrentPosition.y;
    velocity = actor->moveVelocity.y;
    for (;;) {
        velocity -= (actor->knockbackStrength * actor->knockbackStrength * actor->game->knockbackGravityScale) - actor->knockbackAccelerationBias;
        height += velocity;
        if (targetY > height && velocity < 0.0f)
            break;
        frames += 1.0f;
    }
    return ((int32_t)(frames));
}

void vfAssignPrimaryTarget_s1(VFMAData *game, uint8_t index, uint8_t target) {
    VFActor *const actor = game->actors[index];
    Character *previous;
    actor->targetSlotIndex = target;
    actor->u1.target = game->actors[target];
    previous = actor->targetingCharacter;
    actor->targetingCharacter = game->characters[target];
    if ((game->battleType == 1 || game->battleType == 5) && game->playerSlot == index)
        CAME_SetCombatCameraAvailability(((int32_t)(actor->targetingCharacter)));
    if (previous != actor->targetingCharacter)
        actor->facingQuadrantStep = -1;
}

void vfSelectHitReactionSequence(VFActor *actor, uint8_t index) {
    int8_t bank;
    uint8_t entry;
    const uint8_t *row;
    static SHEN_CONSTEXPR const uint8_t kRow0[] = {3, 8, 11, 12};
    static SHEN_CONSTEXPR const uint8_t kRow1[] = {7, 0, 7, 8, 9, 10, 20, 21};
    static SHEN_CONSTEXPR const uint8_t kRow3[] = {3, 14, 15, 16};
    static SHEN_CONSTEXPR const uint8_t kRow5[] = {2, 2, 17};
    static SHEN_CONSTEXPR const uint8_t kRow6[] = {1, 4};
    static SHEN_CONSTEXPR const uint8_t kRow7[] = {2, 13, 19};
    static SHEN_CONSTEXPR const uint8_t kRow8[] = {1, 6};
    static SHEN_CONSTEXPR const uint8_t kRow9[] = {1, 18};
    static const uint8_t *const commands[2][5] = {{kRow0, kRow1, nullptr, kRow3, nullptr}, {kRow5, kRow6, kRow7, kRow8, kRow9}};
    static SHEN_CONSTEXPR const float probabilities[5] = {0.3f, 0.3f, 1.0f, 0.2f, 1.0f};
    VFMAData *const game = actor->game;
    bank = -1;
    if (CVWK_IsSlotActive(nullptr))
        return;
    if (game->voiceDelay > 0 || game->frameCount < 150U)
        return;
    if (actor->fightStyleIndex == 12 || actor->fightStyleIndex == 57)
        bank = 0;
    else if (actor->fightStyleIndex == 0)
        bank = 1;
    if (bank == -1)
        return;
    row = commands[bank][index];
    if (!row)
        return;
    if (RandomFloat() > probabilities[index])
        return;
    for (entry = 1; entry < row[0] + 1; ++entry) {
        if (vfAssignVoiceFor(game, row[entry]) == 1)
            break;
    }
}

void vfUpdateAirborneAnimationTiming(VFActor *actor) {
    if ((actor->moveFlags & 0x2000U) == 0) {
        if ((actor->moveFlags & 4U) != 0) {
            if (actor->moveVelocity.y < 0.0f)
                actor->moveFlags &= ~8U;
            if (actor->currentAnimationEndFrame > actor->knockbackAnimationStartParameter) {
                const uint16_t remaining = ((uint16_t)(actor->knockbackAnimationEndFrame - actor->knockbackFramesRemaining + 1U));
                if (remaining == 0 || actor->currentAnimationEndFrame > remaining) {
                    --actor->currentAnimationEndFrame;
                    actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
                }
            }
        }
    } else {
        if ((actor->moveFlags & 4U) != 0) {
            actor->position.y = actor->groundY;
            actor->moveVelocity.y = 0.0f;
            if (actor->groundY > actor->minimumGroundY) {
                actor->moveVelocity.z = 0.0f;
                actor->moveVelocity.x = 0.0f;
            }
            vfResolveKnockbackLanding(actor);
        }
        if (actor->knockbackAnimationEndFrame != 0 && actor->knockbackAnimationEndFrame > actor->currentAnimationEndFrame && (actor->motionFlags & 1U) == 0) {
            actor->currentAnimationEndFrame = actor->knockbackAnimationEndFrame;
            actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        }
    }
}

void vfUpdateAnimFlagsAndEvents(VFActor *actor) {
    bool (*const applyReaction)(VFActor *) = ApplyPendingHitReaction;
    int8_t windowPhase;
    uint8_t animationFlags;
    uint8_t retained;
    uint32_t hitFlags;
    uint32_t hitActive;
    MotionInformationWork *const motion = ((MotionInformationWork *)(actor->motion));
    if (actor->currentReactionAnimation == 0) {
        actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
        (void)applyReaction(actor);
    } else if (((uint16_t)(actor->reactionAnimationEndFrame)) < actor->currentAnimationEndFrame) {
        actor->pendingAnimationId = (uint16_t)actor->postReactionAnimationId;
        if ((uint16_t)actor->postReactionAnimationId == 0xffffU) {
            actor->reactionProgram = actor->reactionProgramStart;
            actor->savedReactionStateFlags = actor->hitStateFlags2;
            actor->previousAnimationEndFrame = 1;
            actor->currentAnimationEndFrame = 1;
        } else {
            if (actor->postReactionAnimationId == 0)
                actor->pendingAnimationId = ((uint16_t)(actor->defaultReactionAnimationId));
            (void)applyReaction(actor);
        }
    }
    if (actor->currentAnimationEndFrame < 1)
        actor->currentAnimationEndFrame = 1;
    if (actor->previousReactionAnimationId != 0xffffU || actor->previousAnimationEndFrame != 0xffffU) {
        if (actor->previousReactionAnimationId == 0xffffU)
            actor->previousReactionAnimationId = actor->currentReactionAnimation;
        if (actor->previousAnimationEndFrame == 0xffffU)
            actor->previousAnimationEndFrame = 1;
        vfUpdateMotionStateCategory(&((*actor)));
        motion->blendMode = 1;
        if ((actor->moveFlags & 0x20000U) != 0) {
            actor->moveFlags &= ~0x20000U;
            actor->pendingAnimationId = motion->currentAnimId;
#if defined(SHENMUE_S1_SHC)
            (void)vfclInitReactionProgramAndRunHandlers(actor);
#else
            (void)vfclInitReactionProgramAndRunHandlers(actor, (actor->moveFlags & 0x40U) != 0);
#endif
        } else {
            motion->pendingAnimId = actor->previousReactionAnimationId & 0x0fffU;
        }
    }
    if ((actor->moveFlags & 0x40U) != 0)
        motion->motionFlags |= 0x80U;
    else
        motion->motionFlags &= ~0x80U;
    (void)motCalcDeltaXZFromAnimTime(motion, actor->knockbackStrength * ((float)actor->currentAnimationEndFrame - 1.0f), &actor->moveDelta);
    windowPhase = actor->reactionWindowPhase;
    if (windowPhase != 0) {
        const uint16_t frame = actor->currentAnimationEndFrame;
        uint32_t flags = actor->hitStateFlags2;
        switch (windowPhase) {
        case 1:
            if ((actor->hitFlags & 0x100U) != 0 && (actor->hitFlags & 0x8000U) != 0 && frame >= actor->attackWindowEndFrame)
                flags &= ~0x10000U;
            if (frame < actor->attackWindowEndFrame)
                break;
            flags &= ~2U;
            ++actor->reactionWindowPhase;
            SHEN_ATTR(fallthrough);
        case 2:
            if (frame < actor->reactionMidFrame)
                break;
            if ((flags & 0x100U) != 0)
                flags &= ~0x8000U;
            actor->motionFlags &= 0x7fffadffU;
            flags |= 4U;
            flags &= 0xeffefeffU;
            ++actor->reactionWindowPhase;
            SHEN_ATTR(fallthrough);
        case 3:
            if ((flags & 0x1000U) != 0 && (flags & 0x10U) != 0 && actor->fallLandingWindowEndFrame != 0 && frame >= actor->fallLandingWindowEndFrame)
                flags &= 1U;
            if (frame >= actor->reactionEndFrame) {
                flags &= 0xffffeffeU;
                ++actor->reactionWindowPhase;
            }
            break;
        default:
            break;
        }
        actor->hitStateFlags2 = flags;
    }
    retained = actor->moveAnimationFlags & 0x78U;
    hitFlags = actor->hitFlags;
    animationFlags = 0;
    hitActive = hitFlags & 0x400U;
    if (hitActive != 0 && (hitFlags & 0x20000000U) == 0) {
        animationFlags = 2;
        if ((hitFlags & 2U) != 0 || ((actor->savedReactionStateFlags & 0x400U) == 0 && hitActive != 0)) {
            animationFlags = 3;
        } else {
#if defined(SHENMUE_S1_SHC)
            if (((uint8_t)actor->previousMoveAnimationFlags & 0x78U) ^ retained)
#else
            if (((uint8_t)actor->previousMoveAnimationFlags & 0x78U) != retained)
#endif
                animationFlags = 0x82;
        }
    } else if ((actor->temporaryHitFlags & 0x400U) != 0) {
        animationFlags = 4;
    }
    if ((animationFlags & 0x87U) == 0)
        retained = 0;
    actor->moveAnimationFlags = animationFlags | retained;
    if ((actor->hitStateFlags2 & 0x80000U) != 0 && (actor->hitStateFlags2 & 0x100U) != 0)
        actor->motionFlags |= 0x80000000U;
    if (((actor->frameInputPressed & 0x30fU) != 0 || (actor->inputFlags & 0x4000U) != 0) && (actor->motionFlags & 0x10000U) != 0) {
        actor->motionFlags &= ~0x10000U;
        actor->hitStateFlags2 &= ~1U;
    }
    vfUpdateReactAnimationFrames(&((*actor)));
    actor->reactionProgramCounter = actor->reactionProgram;
    ConsumeVFFrameEvents(&((*actor)));
}

void vfUpdateReactAnimationFrames(VFActor *actor) {
    Task *task;
    uint8_t index;
    uint8_t count;
    if ((task = HLib_FindTaskByOrder(9, 1)) != nullptr) {
        TaskData *const data = HLib_GetTaskDataForTask(task);
        if (!data)
            return;
    }
    if ((actor->hitFlags & 0x00040100U) == 0 && (actor->hitStateFlags & 0x20000000U) == 0)
        return;
    if (((actor->hitStateFlags2 ^ actor->previousHitStateFlags2) & 4U) == 0 && ((actor->motionFlags ^ actor->previousMotionFlags) & 0x20000000U) == 0)
        return;
    for (index = count = 0; index < 6; ++index) {
        if (!actor->game->characters[index])
            continue;
        ++count;
    }
    if (count == 2 && ((actor->FMW_U1 targetActor->hitStateFlags2 & 0x0009c000U) != 0 || (actor->hitStateFlags2 & 0x00040000U) != 0)) {
        const SHEN_BYTE *const extra = MOTN_FindAnimationExtraRecord(actor->currentReactionAnimation & 0x0fffU, 2);
        actor->reactionEndFrame = ((uint16_t)(((int32_t)(actor->animationScale * ((float)(*((const uint16_t *)(extra + 6)))) + 0.5f))));
        actor->reactionAnimationEndFrame =
            ((int16_t)(((int32_t)(actor->animationScale * ((float)(MOTN_GetFrameCountFromAnimId(actor->currentReactionAnimation & 0x0fffU))) + 0.5f))));
    } else {
        const uint16_t stateEnd = actor->reactionState02EndFrame;
        const uint16_t reactionMid = actor->reactionMidFrame;
        const SHEN_BYTE *const extra = MOTN_FindAnimationExtraRecord(actor->currentReactionAnimation & 0x0fffU, 2);
        uint16_t reactionEnd;
        if (!extra)
            reactionEnd = 0;
        else
            reactionEnd = *((const int16_t *)(extra + 6));
        if (stateEnd != 0 && reactionMid <= stateEnd && stateEnd < reactionEnd) {
            float nearest = 100.0f;
            for (index = 0; index < 6; ++index) {
                if (actor->game->characters[index] && actor->game->actors[index] && actor->game->playerSlot != index && actor->game->actors[index]->currentHp > 0 &&
                    (actor->game->actors[index]->hitFlags & 0x00080000U) == 0 && actor->FMW_U6 contactPoints[index] < nearest)
                    nearest = actor->FMW_U6 contactPoints[index];
            }
            if (nearest > 3.0f) {
                if (nearest < 8.0f)
                    reactionEnd = ((int32_t)((((float)(reactionEnd)) - ((float)(stateEnd))) / 5.0f * (nearest - 3.0f) + 0.5f)) + ((int16_t)(stateEnd));
            } else {
                reactionEnd = actor->reactionState02EndFrame;
            }
            if (reactionEnd < ((uint16_t)(reactionMid + 3)))
                reactionEnd = reactionMid + 3;
            if (actor->currentAnimationEndFrame <= actor->reactionEndFrame && reactionEnd < actor->currentAnimationEndFrame)
                reactionEnd = actor->currentAnimationEndFrame;
            actor->reactionEndFrame = reactionEnd;
            actor->reactionAnimationEndFrame = reactionEnd;
            if (reactionEnd <= actor->currentAnimationEndFrame) {
                const SHEN_BYTE *const event = MOTN_FindFrameEvent(1, actor->currentReactionAnimation & 0x0fffU, 1.0f, ((float)(reactionEnd)), 1);
                if (event && reactionEnd < ((uint16_t)(((int32_t)(actor->animationScale * ((float)(*((const uint16_t *)(event)))) + 0.5f)))))
                    actor->hitStateFlags2 ^= 0x00200000U;
                FIGP_SetMode(actor->character, 0);
            }
            if (((uint16_t)(actor->reactionAnimationEndFrame)) < actor->currentAnimationEndFrame) {
                actor->pendingAnimationId = actor->defaultReactionAnimationId;
                (void)ApplyPendingHitReaction(actor);
            }
        }
    }
}

void UpdateVFQueuedActionLifecycle(VFActor *actor) {
    switch (actor->queuedAction.state) {
    case 0:
        UpdateVFSimpleReactionLifecycle(actor);
        return;
    case 1:
        UpdateVFFallbackGuardOrReaction(actor);
        return;
    case 2:
        UpdateVFProcessReactionState(actor);
        return;
    case 10:
        UpdateVFProcessHitReaction(actor);
        return;
    case 11:
        UpdateVFPairedGuardReaction(actor);
        return;
    case 12:
        UpdateVFHitReactionFollowThrough(actor);
        return;
    case 13:
        UpdateVFHitReactionPhase(actor);
        return;
    case 14:
        UpdateVFStandingHitReaction(actor);
        return;
    case 15:
        UpdateVFAlternateHitReaction(actor);
        return;
    case 16:
        vfReactionApplyRootMotionAndReconcilePair(actor);
        return;
    case 17:
        vfUpdatePairedHitReactionState(actor);
        return;
    case 7:
    case 8:
    case 18:
    case 19:
    case 29:
    case 30:
    case 33:
        vfRemoveQueuedActionAtEnd(actor);
        return;
    case 21:
        UpdateVFTrackingSlide(actor);
        return;
    case 22:
        vfUpdatePairedReactionSupervisor(actor);
        return;
    case 23:
        VF_SetHitReactionAndClearAction(actor);
        return;
    case 25:
        VFActor_SetupMidAirRecoveryAnimation(actor);
        return;
    case 34:
        VF_UpdateHitReactionState(actor);
        return;
    case 35:
        UpdateVFKnockdownSequence(actor);
        return;
    case 37:
        UpdateVFDirectionalMoveAnimation(actor);
        return;
    case 38:
        UpdateVFSelectFollowupAnimation(actor);
        return;
    case 39:
        UpdateVFAutoFollowup(actor);
        return;
    case 40:
        vfTransitionToDefaultGuardAnim(actor);
        return;
    case 41:
        vfTransitionToDefaultStanceAnim(actor);
        return;
    case 42:
        UpdateVFSimpleHitReaction(actor);
        return;
    case 43:
        UpdateVFFollowupFacingAndMotion(actor);
        return;
    case 44:
        UpdateVFCameraAssistStep(actor);
        return;
    case 45:
        UpdateVFSynchronizedReaction(actor);
        return;
    default:
        vfActionNoOp(actor);
        return;
    }
}

void vfclUpdatePairingFacing(VFActor *actor) {
    uint32_t state;
    uint32_t targetState;
    uint32_t motion;
    uint32_t specialThrowState;
    uint32_t lightReaction;
    uint32_t attackActive;
    int16_t contact;
    uint8_t mode;
    int16_t delta;
    int16_t stepLimit;
    int16_t angleLimit;
    uint8_t rejectReverse;
    int32_t step;
    const VFActor *target;
    if ((actor->moveFlags & 0x00400000U) != 0)
        return;
    target = actor->FMW_U1 targetActor;
    state = actor->hitStateFlags2;
    targetState = target->hitStateFlags2;
    motion = actor->motionFlags;
    if ((actor->moveFlags & 0x20U) != 0)
        return;
    if ((state & 0x08404000U) != 0)
        return;
    lightReaction = state & 0x1000U;
    if (lightReaction != 0 && (state & 0x10U) != 0)
        return;
    if ((state & 0x10000U) != 0 && (state & 0x100U) == 0 && (targetState & 0x110U) != 0)
        return;
    if ((motion & 0xc00U) != 0)
        return;
    if ((motion & 0x00200004U) != 0)
        return;
    contact = actor->contactAngles[actor->targetSlotIndex];
    if ((actor->motionFlags & 0x08000000U) != 0 && (actor->hitStateFlags2 & 0x100U) == 0) {
        int16_t animation;
        if (actor->fightStyleIndex != 0)
            return;
        if ((actor->hitFlags & 4U) == 0)
            return;
        if (actor->FMW_U6 contactPoints[actor->targetSlotIndex] >= 3.0f)
            return;
        if ((actor->groundContactFlags & 1U) != 0)
            return;
        animation = actor->currentReactionAnimation & 0x0fffU;
        if (animation == 1183U)
            return;
        if (animation == 1182U)
            return;
    }
    attackActive = state & 0x100U;
    if ((motion & 0x1000U) != 0) {
        mode = 5;
    } else if ((state & 0x10000000U) != 0) {
        if (attackActive != 0)
            mode = 0;
        else if (actor->FMW_U6 contactPoints[actor->targetSlotIndex] < 0.4f)
            mode = 2;
        else
            mode = 3;
    } else if ((motion & 0x02000000U) != 0) {
        mode = 2;
    } else if ((state & 0x2000U) != 0) {
        mode = 0;
    } else if ((state & 0x400U) != 0) {
        mode = 2;
    } else {
        if ((target->hitFlags & 0x10000000U) != 0) {
            if ((state & 0x10000100U) != 0)
                return;
            if (target->hitTimeout > 0)
                return;
        }
        specialThrowState = state & 0x8000U;
        if ((state & 0x000c0000U) != 0) {
            if ((state & 2U) == 0)
                return;
            mode = 4;
        } else if (((motion & 0x800U) != 0 && (state & 0x100U) != 0) || ((motion & 0x400U) != 0 && (targetState & 0x100U) != 0) ||
            (specialThrowState != 0 && attackActive != 0)) {
            mode = 2;
        } else if ((state & 4U) != 0) {
            if ((state & 0x14010U) != 0)
                return;
            if ((actor->hitFlags & 0x100U) != 0)
                return;
            mode = 2;
        } else if (attackActive != 0 || (lightReaction != 0 && (state & 2U) != 0)) {
            mode = 2;
        } else if ((state & 0x20000U) != 0) {
            mode = 0;
        } else if ((targetState & 0x4000U) != 0 && (targetState & 0x10U) != 0 && (state & 0x200U) == 0) {
            mode = 2;
        } else {
            if ((state & 2U) != 0)
                return;
            if (specialThrowState != 0)
                mode = 0;
            else if ((state & 0x40000000U) != 0)
                mode = 1;
            else
                return;
        }
    }
    stepLimit = 1820;
    angleLimit = 24570;
    rejectReverse = 0;
    switch (mode) {
    case 0:
        if ((targetState & 0x8000U) != 0) {
            stepLimit = 182;
            delta = ((int16_t)(contact - actor->temporaryFacingAngle));
            angleLimit = 10920;
            rejectReverse = 1;
            break;
        }
        delta = ((int16_t)(contact - actor->temporaryFacingAngle));
        break;
    case 1:
        stepLimit = 728;
        delta = ((int16_t)(contact - actor->temporaryFacingAngle));
        angleLimit = 10920;
        rejectReverse = 1;
        break;
    case 2:
        delta = ((int16_t)(contact - actor->temporaryFacingAngle));
        break;
    case 3:
        stepLimit = 16380;
        delta = ((int16_t)(contact - actor->temporaryFacingAngle));
        angleLimit = 16380;
        break;
    case 4:
        delta = ((int16_t)(target->facingAngle - actor->facingAngle));
        break;
    case 5: {
        int16_t frames;
        delta = ((int16_t)(contact - actor->facingAngle));
        frames = VFR_MAX_T(int16_t, 1, ((int16_t)(actor->attackWindowEndFrame - actor->currentAnimationEndFrame + 1)));
        stepLimit = ((int16_t)(delta / frames));
        angleLimit = 32760;
        break;
    }
    default:
        break;
    }
    if (delta < -angleLimit || delta > angleLimit) {
        if (rejectReverse != 0)
            return;
        delta = ((int16_t)(delta - 0x8000));
    }
    if (delta < -stepLimit)
        delta = ((int16_t)(-stepLimit));
    else if (delta > stepLimit)
        delta = stepLimit;
    step = ((int32_t)(actor->knockbackStrength * ((float)(delta))));
    if ((actor->moveFlags & 4U) == 0 || (actor->skipAlignment & 1) == 0) {
        Vector3 offset;
        Vector3 rotated;
        offset.x = actor->position.x - actor->FMWP_U2 contactCurrentPosition.x;
        offset.z = actor->position.z - actor->FMWP_U2 contactCurrentPosition.z;
        vfRotateRootTranslation(-step, &offset, &rotated);
        actor->position.x = actor->FMWP_U2 contactCurrentPosition.x + rotated.x;
        actor->position.z = actor->FMWP_U2 contactCurrentPosition.z + rotated.z;
    }
    actor->facingAngle = ((uint16_t)(actor->facingAngle + step));
}

void vfPreUpdateAction(VFActor *actor) {
    switch (actor->nextAction.state) {
    case 7:
    case 8:
        (void)StartVFQueuedAnimation(&((*actor)), VFAnimationTableValue(actor, actor->nextAction.state == 7 ? 40U : 42U), false);
        actor->queuedAction = actor->nextAction;
        return;
    case 9:
    case 29:
    case 30:
        vfActionNoOp(actor);
        return;
    case 13:
        vfCopyActionToQueuedActionAndResetHitPhase(actor);
        return;
    case 18:
        vfQueueStepAnimationIfDue(actor);
        return;
    case 19:
        VF_SetKnockbackAnimationVariablesAndTriggerReaction(actor);
        return;
    case 20:
        vfQueueReactionEventFromEntryTable(actor);
        return;
    case 26:
    case 31:
    case 32:
        VFActor_UpdateQueuedActionIdx(actor);
        return;
    case 33:
        UpdateVFCameraRelativeDodge(actor);
        return;
    case 45:
        VFM_ResetHitPhase(actor);
        return;
    default:
        VFActor_ClearActionFields(actor);
        return;
    }
}

void vfUpdateHPRegeneration(VFActor *actor) {
    uint8_t interval;
    VFMAData *const game = actor->game;
    static constexpr SHEN_ARRAY(uint8_t, 5, kIntervals) = {13, 12, 10, 8, 5};
    if (actor->currentHp >= actor->maximumHp) {
        actor->hpRegenerationFrames = 0;
        return;
    }
    interval = 8;
    switch (actor->fightStyleIndex) {
    case 0: {
        uint8_t profile = g_playerStats.vfHpRegenerationProfile;
        if (profile > 4)
            profile = 4;
        interval = kIntervals[profile];
        if (actor->currentHp < 100) {
            interval = ((uint8_t)(((int32_t)((((float)(actor->currentHp)) * 0.003f + 0.7f) * ((float)(((int8_t)(interval)))) + 0.5f))));
            if (((int8_t)(interval)) < 5)
                interval = 5;
        }
        break;
    }
    case 6:
    case 20:
    case 27:
    case 28:
    case 33:
        if ((actor->linkFlags & 1U) != 0)
            return;
        interval = 8;
        break;
    case 29:
        if (game->voiceDelay == 1 && game->voiceCodeIndex >= 15 && game->voiceCodeIndex <= 18) {
            actor->currentHp = actor->maximumHp;
            return;
        }
        if ((actor->linkFlags & 2U) != 0)
            return;
        interval = 8;
        break;
    default:
        return;
    }
    if ((actor->moveFlags & 0x20U) != 0 || actor->currentHp <= 0 || actor->hpRegenerationFrames <= 30U || actor->hpRegenerationFrames % interval != 0)
        return;
    ++actor->currentHp;
}

void UpdateVFKnockbackPhysics(VFActor *actor) {
    float drag;
    float slideDrag;
    float speed;
    float factor;
    uint8_t moving;
    VFMAData *const game = actor->game;
    const float previousX = actor->position.x;
    const float previousY = actor->position.y;
    const float previousZ = actor->position.z;
    drag = game->knockbackDragScale * actor->knockbackStrength * actor->knockbackStrength * game->knockbackGravityScale * actor->knockbackBaseParameter * 0.016666666f;
    drag *= actor->reactionTimer + 1.0f;
    slideDrag = drag * game->knockbackSlideDragScale;
    moving = 0;
    if ((actor->hitStateFlags2 & 0x10U) == 0) {
        speed = SHEN_SQRT(actor->moveVelocity.x * actor->moveVelocity.x + actor->moveVelocity.z * actor->moveVelocity.z);
        if (speed > drag) {
            factor = 1.0f - drag / speed;
            actor->moveVelocity.x *= factor;
            actor->moveVelocity.z *= factor;
            moving = 1;
        } else {
            actor->moveVelocity.x = 0.0f;
            actor->moveVelocity.z = 0.0f;
        }
    }
    speed = SHEN_SQRT(actor->knockbackSlideX * actor->knockbackSlideX + actor->knockbackSlideZ * actor->knockbackSlideZ);
    if (speed > slideDrag) {
        factor = 1.0f - slideDrag / speed;
        actor->knockbackSlideX *= factor;
        actor->knockbackSlideZ *= factor;
    } else {
        actor->knockbackSlideX = 0.0f;
        actor->knockbackSlideZ = 0.0f;
        if (!moving)
            actor->reactionTimer = 0.0f;
    }
    if ((actor->moveFlags & 4U) != 0) {
        actor->moveVelocity.y -= actor->knockbackStrength * actor->knockbackStrength * game->knockbackGravityScale;
        actor->moveVelocity.y += actor->knockbackAccelerationBias;
    }
    actor->position.x += actor->moveVelocity.x;
    actor->position.y += actor->moveVelocity.y;
    actor->position.z += actor->moveVelocity.z;
    actor->position.x += actor->knockbackSlideX;
    actor->position.z += actor->knockbackSlideZ;
    actor->knockbackFrameDelta.x = actor->position.x - previousX;
    actor->knockbackFrameDelta.y = actor->position.y - previousY;
    actor->knockbackFrameDelta.z = actor->position.z - previousZ;
}

static const uint16_t kVfFlaggedReactionAnimations[] = {2429, 2430, 0};

bool ApplyPendingHitReaction(VFActor *actor) {
    return ApplyPendingHitReactionMotion(actor, false);
}

bool ApplyPendingHitReactionAlt(VFActor *actor) {
    return ApplyPendingHitReactionMotion(actor, false);
}

bool ApplyPendingHitReactionRealignYaw(VFActor *actor) {
    return ApplyPendingHitReactionMotion(actor, true);
}

bool ApplyPendingHitReactionMotion(VFActor *actor, bool guardRealignYaw) {
    uint16_t pending;
    uint16_t animationId;
    uint32_t transitionState;
    uint32_t snapToContact;
    uint32_t hitState;
    uint8_t index;
    enum { kTransitionFlags = 0x00000020U | 0x00000040U | 0x00200000U };
    enum { kMirrorReactionAngle = 0x00000040U };
    enum { kSnapToContact = 0x00000020U };
    enum { kSnapToContactApplied = 0x00000080U };
    enum { kAttackActive = 0x00000100U };
    enum { kAlignedToGround = 0x00800000U };
    enum { kMotionOverride = 0x00200000U };
    enum { kHitReactionLock = 0x00000010U };
    enum { kHasHitbox = 0x00000100U };

    const float zero = 0.0f;
    actor->knockbackAccelerationBias = zero;
    actor->queuedReactionEvent = 0;
    actor->moveFlags &= ~0x00010200U;
    transitionState = actor->hitStateFlags2;
    if (actor->pendingAnimationId == 0) {
        actor->hitStateFlags2 &= ~(0x00000008U | kSnapToContact | kMirrorReactionAngle | 0x00004000U | 0x00010000U | kAlignedToGround);
        actor->currentReactionAnimation = 0;
        return false;
    }

    actor->moveFlags |= 0x00000800U;
    actor->temporaryAnimationId = actor->currentReactionAnimation;
    if ((actor->pendingAnimationId & 0x4000U) != 0)
        transitionState &= ~kTransitionFlags;
    animationId = ((uint16_t)(actor->pendingAnimationId & 0x0fffU));
    for (index = 0; kVfFlaggedReactionAnimations[index] != 0; ++index) {
        if (kVfFlaggedReactionAnimations[index] == animationId) {
            actor->moveFlags |= 0x20000000U;
            break;
        }
    }

    if ((transitionState & kMirrorReactionAngle) != 0) {
        if (guardRealignYaw == 1 && (transitionState & 0x4000U) != 0)
            actor->facingAngle = actor->facingYaw;
        else
            actor->facingAngle += actor->facingAngleStep;
    }
    snapToContact = transitionState & kSnapToContact;
    if (snapToContact != 0) {
        actor->position.x = actor->FMWP_U2 contactCurrentPosition.x;
        actor->position.z = actor->FMWP_U2 contactCurrentPosition.z;
    }
    if ((transitionState & kAlignedToGround) != 0)
        actor->position.y = actor->groundY;
    if ((transitionState & kMotionOverride) != 0)
        actor->moveFlags ^= kMirrorReactionAngle;
    if ((actor->pendingAnimationId & 0x8000U) != 0)
        actor->moveFlags ^= kMirrorReactionAngle;

    pending = ((uint16_t)(actor->pendingAnimationId));
    actor->currentReactionAnimation = pending;
    actor->currentAnimationEndFrame = 1;
    actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
#if defined(SHENMUE_S1_SHC)
    (void)vfclInitReactionProgramAndRunHandlers(actor);
#else
    (void)vfclInitReactionProgramAndRunHandlers(actor, (actor->moveFlags & kMirrorReactionAngle) != 0);
#endif
    if (actor->knockbackAcceleration != zero) {
        vfUpdateMoveVelocityWithKnockback(actor, actor->knockbackAcceleration);
        actor->knockbackAcceleration = zero;
    } else if (actor->knockbackStrength != actor->timeScale) {
        vfUpdateMoveVelocityWithKnockback(actor, actor->timeScale);
    }
    vfRescaleReactionFrameWindows(actor);

    hitState = actor->hitStateFlags2;

    if ((pending & 0x8000U) != 0 && (actor->hitFlags & kMotionOverride) != 0) {
        hitState |= kMotionOverride;
    }
    if ((hitState & kAttackActive) != 0)
        ++actor->lastHitMoveId;
    if ((hitState & kAlignedToGround) != 0)
        actor->facingAngle = actor->facingYaw;
    if (snapToContact != 0)
        hitState |= kSnapToContactApplied;
    actor->hitStateFlags2 = hitState;
    actor->previousReactionAnimationId = actor->currentReactionAnimation;

    if ((actor->moveFlags & kHitReactionLock) == 0) {
        if ((hitState & kAttackActive) != 0) {
            const uint16_t scheduledYaw = actor->scheduledReactionYaw;
            actor->scheduledReactionYaw = 0;
            if (scheduledYaw == 0) {
                actor->rootReactionModeFlags = 0;
            } else {
                actor->rootReactionModeFlags = scheduledYaw;
                actor->alternateRootReactionProgram = actor->pendingAlternateRootReactionProgram;
            }
        }
    } else {
        actor->rootReactionModeFlags = 0;
    }
    actor->copiedGroundDelta = ((actor->hitFlags & kHasHitbox) != 0) ? actor->FMW_U1 targetActor->headGroundDelta : 0.0f;

    return true;
}

void vfResolveKnockbackLanding(VFActor *actor) {
    Vector3 rotated;
    if ((actor->moveFlags & 4U) == 0)
        return;
    if ((((uint8_t *)(&actor->skipAlignment))[0] & 1) == 0) {
        vfRotateRootTranslation(-((int16_t)(actor->facingAngle)), &actor->moveDelta, &rotated);
        actor->position.x -= rotated.x;
        actor->position.z -= rotated.z;
    }
    actor->moveDelta.y = actor->FMWP_U2 contactCurrentPosition.y - actor->position.y;
    actor->moveFlags &= ~4U;
    actor->hitStateFlags2 &= ~0x10U;
    ((MotionInformationWork *)(actor->motion))->motionFlags &= ~0x400U;
}

bool vfProcessHitStateAndMovement(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    uint32_t hitState;
    Vector3 delta;
    actor->reactionProgram = actor->reactionProgramCounter;
    if ((actor->hitStateFlags2 & 0x00100000U) != 0) {
        actor->hitStateFlags2 &= ~0x00100000U;
        actor->facingAngle ^= 0x8000U;
        actor->trackedContactAngle ^= 0x8000U;
    }
    hitState = actor->hitStateFlags2;
    if ((actor->hitFlags & 0x80U) != 0)
        hitState |= 0x20U;
    if (actor->currentAnimationEndFrame == 1U) {
        if (actor->moveDelta.x != 0.0f || actor->moveDelta.z != 0.0f) {
            vfRotateRootTranslation(-((int16_t)(actor->facingAngle)), &actor->moveDelta, &delta);
            actor->position.x = actor->FMWP_U2 contactCurrentPosition.x - (&delta)->x;
            actor->position.z = actor->FMWP_U2 contactCurrentPosition.z - (&delta)->z;
            if ((hitState & 0x80U) == 0) {
                actor->moveDelta.z = 0.0f;
                actor->moveDelta.x = 0.0f;
            }
        }
        hitState &= ~0x80U;
    }
    actor->hitStateFlags2 = hitState;
    if ((actor->moveFlags & 0x1000U) != 0) {
        actor->moveFlags &= ~0x1000U;
        actor->hitStateFlags2 |= 1U;
    }
    return true;
}

bool VFActor_ProcessStepGuardImpact(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    if ((uint32_t)actor->game->guardEffectTimer <= 0U) {
        VF_FRAME_ADVANCE(actor, 4);
        return false;
    }
    {
#if defined(SHENMUE_S1_SHC)
        const uint8_t scaled = (int32_t)((float)VF_FRAME_PARAMETER * ((float)actor->guardStat * 0.049999998f + 1.0f));
        const float amount = (float)scaled * VF_GetLocalActorAnimScale(actor->FMWP_U hitSourceActor);
#else
        VFActor *source = actor->FMWP_U hitSourceActor;
        const uint8_t scaled = (int32_t)((float)VF_FRAME_PARAMETER * ((float)actor->guardStat * 0.049999998f + 1.0f));
        const float amount = (float)scaled * VF_GetLocalActorAnimScale(source);
#endif
        const uint8_t damage = (int32_t)(amount + 0.5f);
        actor->guardImpactAccum += (uint8_t)(int32_t)(amount * 0.5f + 0.5f);
        vfHandleImpactSfxAndDefeat(actor, damage, 0);
    }
    VF_FRAME_ADVANCE(actor, 4);
    return false;
}

int32_t vfGetGuardLevelDifference(VFActor *actor) {
    int32_t targetLevel = actor->FMW_U1 targetActor->guardLevel;
    return actor->guardLevel - targetLevel;
}

#if defined(SHENMUE_S1_SHC)
bool VF_ReturnZero_1(VFActor *actor) {
#else
int32_t VF_ReturnZero_1() {
#endif
    return 0;
}

bool vfFrameSkip04(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip10(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 16;
    return false;
}

bool vfFrameSkip12(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip16(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 4;
    return false;
}

bool vfFrameSkip18(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip21(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 4;
    return false;
}

bool vfFrameSkip24(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip26(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 12;
    return false;
}

bool vfFrameSkip27(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 28;
    return false;
}

bool vfFrameSkip28(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 4;
    return false;
}

bool vfFrameSkip31(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 4;
    return false;
}

bool vfFrameSkip33(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip34(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip35(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

#endif

const char kVfAmbientVoices[5][12] = {"BVOICE018", "BVOICE024", "BVOICE025", "BVOICE031", "BVOICE032"};

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint16_t kVfDirectionMasks[8] = {0x20, 0xa0, 0x80, 0x90, 0x10, 0x50, 0x40, 0x60};
#endif
