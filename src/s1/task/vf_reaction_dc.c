#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"
#include "s1/task/vf_core_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/motion_dc.h"
#include <mathf.h>

static uint16_t ReadReactionWord(const SHEN_BYTE *bytes) {
    return ((uint16_t)(((uint8_t)(bytes[0])) | (((uint16_t)(((uint8_t)(bytes[1])))) << 8U)));
}
static uint32_t ReadReactionLong(const SHEN_BYTE *bytes) {
    return ReadReactionWord(bytes) | (((uint32_t)(ReadReactionWord(bytes + 2))) << 16U);
}

const SHEN_BYTE *g_vfReactionDecodeCursor = nullptr;

void vfclInitReactionProgramAndRunHandlers(FightingMotionWorkPrefix *actor) {
    uint16_t animation;
    uint16_t frames;
    uint32_t flags;
    VFCoreMotionState state;
    actor->postReactionAnimationId = 0;
    actor->reactionWindowPhase = 0;
    actor->facingAngleStep = 0;
    actor->reactionEventCount = 0;
    actor->stateFlags2 = 0;
    actor->reactionState02EndFrame = 0;
    actor->hitAttributeFlags = 0;
    actor->fallLandingWindowEndFrame = 0;
    actor->knockbackAnimationEndFrame = 0;
    actor->reactionAuxiliaryState = 0;
    actor->reactionRequestedMoveId = 0;
    actor->knockbackAnimationStartParameter = 0;
    if (!(actor->pendingAnimationId & 0xffffU))
        return;
    animation = ((uint16_t)(actor->pendingAnimationId & 0xfffU));
    g_vfReactionDecodeCursor = MOTN_FindAnimationExtraRecord(animation, 0x40);
    frames = ((uint16_t)(MOTN_GetFrameCountFromAnimId(animation)));
    {
const SHEN_BYTE *const reaction = g_vfReactionDecodeCursor;
    actor->reactionAnimationEndFrame = frames;
    actor->reactionMidFrame = frames;
    actor->reactionEndFrame = frames;
    actor->attackWindowEndFrame = 1;
    actor->temporaryHitFlags = actor->u10.cameraStateFlags;
    actor->temporaryHitStateFlags = actor->hitStateFlags;
    actor->field3ac = actor->hitFlags;
    actor->hitStateFlags = ReadReactionLong(reaction);
    actor->hitFlags = ReadReactionLong(reaction + 8);
    actor->reactionMotionRestartMode = ((int8_t)(((uint8_t)(reaction[4]))));
    actor->field2e1 = ((int8_t)(((uint8_t)(reaction[5]))));
    actor->previousHitStateFlags = ReadReactionWord(reaction + 6);
    g_vfReactionDecodeCursor += 12;
    flags = actor->hitStateFlags & ~0x200000U;
    if (actor->hitStateFlags & 0x40U)
        actor->facingAngleStep = 0x8000;
    if ((actor->hitStateFlags & 0x8100U) == 0x8100U)
        flags = (actor->hitStateFlags & ~0x208000U) | 0x10000U;
    actor->u10.cameraStateFlags = flags;
    actor->motionFlags = actor->hitFlags;
    FIGP_SetMode(actor->character, 0);

    state.hitFlags = actor->hitStateFlags;
    state.hitStateFlags = actor->hitFlags;
    state.hitStateFlags2 = actor->u10.cameraStateFlags;
    state.motionFlags = actor->motionFlags;
    state.stateFlags2 = actor->stateFlags2;
    state.counterReactionAnimationId = actor->counterReactionAnimationId;
    state.frameEventProgram = actor->reactionProgramCounter;
    state.reactionEventTable = ((const VFReactionEventEntry *)(actor->reactionEventTable));
    state.reactionAnimationEndFrame = actor->reactionAnimationEndFrame;
    state.reactionStateId = actor->reactionStateId;
    state.postReactionAnimationId = actor->postReactionAnimationId;
    state.reactionMidFrame = actor->reactionMidFrame;
    state.reactionEndFrame = actor->reactionEndFrame;
    state.attackWindowEndFrame = actor->attackWindowEndFrame;
    state.fallLandingWindowStartFrame = actor->fallLandingWindowStartFrame;
    state.fallLandingWindowEndFrame = actor->fallLandingWindowEndFrame;
    state.knockbackAnimationStartParameter = actor->knockbackAnimationStartParameter;
    state.knockbackAnimationEndFrame = actor->knockbackAnimationEndFrame;
    state.trackingSlideStartFrame = actor->trackingSlideStartFrame;
    state.knockbackTotalFrames = actor->knockbackTotalFrames;
    state.facingAngleStep = actor->facingAngleStep;
    state.previousHitStateFlags = actor->previousHitStateFlags;
    state.hitParameter = actor->hitParameter;
    state.hitDirectionAngle = actor->hitDirectionAngle;
    state.reactionState02EndFrame = actor->reactionState02EndFrame;
    state.midairRecoveryEndFrame = actor->midairRecoveryEndFrame;
    state.field324 = actor->field324;
    state.field332 = actor->field332;
    state.pairFollowupActionWord = actor->pairFollowupActionWord;
    state.pairActionTriggerFrame = actor->pairActionTriggerFrame;
    state.pairContactPriority = actor->pairContactPriority;
    state.activeContactCount = actor->activeContactCount;
    state.attackReach = actor->attackReach;
    state.hitReactionScaleX = actor->hitReactionScaleX;
    state.hitReactionScaleZ = actor->hitReactionScaleZ;
    state.knockbackReactionTime = actor->knockbackReactionTime;
    state.knockbackAcceleration = actor->knockbackAcceleration;
    state.knockbackAccelerationBias = actor->knockbackSlide.y;
    state.moveId = actor->moveCategoryIndex;
    state.guardState = actor->guardState;
    state.hitDamage = actor->hitDamage;
    state.hitGuardType = actor->hitGuardType;
    state.reactionEventCount = actor->reactionEventCount;
    state.reactionRequestedMoveId = actor->reactionRequestedMoveId;
    state.hitAttributeFlags = actor->hitAttributeFlags;
    state.hitStunOverride = actor->hitStunOverride;
    state.hitHeightClass = actor->hitHeightClass;
    state.hitHeightClass2 = actor->hitHeightClass2;
    state.reactionMotionRestartMode = actor->reactionMotionRestartMode;
    state.field2e1 = actor->field2e1;
    state.skipAlignment = actor->skipAlignment;
    state.field314 = actor->field314;
    state.field330 = actor->field330;
    state.reactionWindowPhase = actor->reactionWindowPhase;
    state.field322Low = ((uint8_t)(actor->field322));
    state.mirrorReaction = (actor->moveFlags & 0x40U) != 0;
    {
        VFCoreMotionDecodeInput input;
        input.reactionData = reaction;
        input.animationId = animation;
        input.frameCount = frames;
        input.pendingAnimationId = ((uint16_t)(actor->pendingAnimationId));
        input.animationScale = actor->animationScale;
        input.contactDistance = actor->contactPoints[actor->targetSlotIndex];
        input.guardStat = actor->guardStat;
        input.pairedFightStyleIndex = actor->u32.secondaryTarget ? ((int16_t)(actor->u32.secondaryTarget->fightStyleIndex)) : ((int16_t)(-1));
        input.mirrorReaction = (actor->moveFlags & 0x40U) != 0;
        input.knockbackStrength = actor->knockbackStrength;
        input.knockbackGravityScale = actor->game->knockbackGravityScale;
        VFCore_DecodeMotionCommands(&input, &state);
    }
    actor->hitStateFlags = state.hitFlags;
    actor->hitFlags = state.hitStateFlags;
    actor->u10.cameraStateFlags = state.hitStateFlags2;
    actor->motionFlags = state.motionFlags;
    actor->stateFlags2 = state.stateFlags2;
    actor->counterReactionAnimationId = state.counterReactionAnimationId;
    actor->reactionEventTable = ((const SHEN_BYTE *)(state.reactionEventTable));
    actor->reactionAnimationEndFrame = state.reactionAnimationEndFrame;
    actor->reactionStateId = state.reactionStateId;
    actor->postReactionAnimationId = state.postReactionAnimationId;
    actor->reactionMidFrame = state.reactionMidFrame;
    actor->reactionEndFrame = state.reactionEndFrame;
    actor->attackWindowEndFrame = state.attackWindowEndFrame;
    actor->fallLandingWindowStartFrame = state.fallLandingWindowStartFrame;
    actor->fallLandingWindowEndFrame = state.fallLandingWindowEndFrame;
    actor->knockbackAnimationStartParameter = state.knockbackAnimationStartParameter;
    actor->knockbackAnimationEndFrame = state.knockbackAnimationEndFrame;
    actor->trackingSlideStartFrame = state.trackingSlideStartFrame;
    actor->knockbackTotalFrames = state.knockbackTotalFrames;
    actor->facingAngleStep = state.facingAngleStep;
    actor->previousHitStateFlags = state.previousHitStateFlags;
    actor->hitParameter = state.hitParameter;
    actor->hitDirectionAngle = state.hitDirectionAngle;
    actor->reactionState02EndFrame = state.reactionState02EndFrame;
    actor->midairRecoveryEndFrame = state.midairRecoveryEndFrame;
    actor->field324 = state.field324;
    actor->field332 = state.field332;
    actor->pairFollowupActionWord = state.pairFollowupActionWord;
    actor->pairActionTriggerFrame = state.pairActionTriggerFrame;
    actor->pairContactPriority = state.pairContactPriority;
    actor->activeContactCount = state.activeContactCount;
    actor->attackReach = state.attackReach;
    actor->hitReactionScaleX = state.hitReactionScaleX;
    actor->hitReactionScaleZ = state.hitReactionScaleZ;
    actor->knockbackReactionTime = state.knockbackReactionTime;
    actor->knockbackAcceleration = state.knockbackAcceleration;
    actor->knockbackSlide.y = state.knockbackAccelerationBias;
    actor->moveCategoryIndex = state.moveId;
    actor->guardState = state.guardState;
    actor->hitDamage = state.hitDamage;
    actor->hitGuardType = state.hitGuardType;
    actor->reactionEventCount = state.reactionEventCount;
    actor->reactionRequestedMoveId = state.reactionRequestedMoveId;
    actor->hitAttributeFlags = state.hitAttributeFlags;
    actor->hitStunOverride = state.hitStunOverride;
    actor->hitHeightClass = state.hitHeightClass;
    actor->hitHeightClass2 = state.hitHeightClass2;
    actor->reactionMotionRestartMode = state.reactionMotionRestartMode;
    actor->field2e1 = state.field2e1;
    actor->skipAlignment = state.skipAlignment;
    actor->field314 = state.field314;
    actor->field330 = state.field330;
    actor->reactionWindowPhase = state.reactionWindowPhase;
    actor->reactionProgramStart = state.frameEventProgram;
    actor->reactionProgramCounter = state.frameEventProgram;
    actor->field322 = ((uint16_t)((actor->field322 & 0xff00U) | state.field322Low));
    actor->moveFlags = (actor->moveFlags & ~0x40U) | (state.mirrorReaction ? 0x40U : 0U);
    g_vfReactionDecodeCursor = state.decodeProgramCounter;

}
}

void vfUpdateMoveVelocityWithKnockback(FightingMotionWorkPrefix *actor, float strength) {
    float ratio;
    float square;
    actor->motion->playbackRate = strength;
    actor->knockbackStrength = strength;
    actor->animationScale = 1.0f / strength;
    ratio = actor->knockbackAcceleration / actor->knockbackStrength;
    square = ratio * ratio;
    actor->moveVelocity.x *= ratio;
    actor->moveVelocity.y *= square;
    actor->moveVelocity.z *= ratio;
    actor->knockbackSlide.x *= ratio;
    actor->knockbackSlide.y *= square;
    actor->knockbackSlide.z *= ratio;
    actor->pendingKnockback.x *= ratio;
    actor->pendingKnockback.y *= square;
    actor->pendingKnockback.z *= ratio;
}

uint32_t vfScaleFrames(float scale, uint32_t frames) {
    if (scale == 1.0f)
        return frames;
    if (((uint16_t)(frames)) == 1)
        return 1;
    return ((uint32_t)(((int32_t)(SHEN_FMA(scale, ((float)(((uint16_t)(frames)))), 0.5f)))));
}

void vfScaleFrameInPlace(float scale, uint16_t *frames) {
    if (*frames != 1)
        *frames = ((uint16_t)(((int32_t)(SHEN_FMA(scale, ((float)(*frames)), 0.5f)))));
}

void vfRescaleReactionFrameWindows(FightingMotionWorkPrefix *actor) {
    uint16_t attack;
    const float scale = actor->animationScale;
    if (scale == 1.0f)
        return;
    vfScaleFrameInPlace(scale, &actor->attackWindowEndFrame);
    vfScaleFrameInPlace(scale, &actor->reactionMidFrame);
    vfScaleFrameInPlace(scale, &actor->reactionEndFrame);
    vfScaleFrameInPlace(scale, &actor->reactionState02EndFrame);
    vfScaleFrameInPlace(scale, ((uint16_t *)(&actor->field314)));
    vfScaleFrameInPlace(scale, &actor->midairRecoveryEndFrame);
    vfScaleFrameInPlace(scale, ((uint16_t *)(&actor->field330)));
    vfScaleFrameInPlace(scale, &actor->fallLandingWindowStartFrame);
    vfScaleFrameInPlace(scale, &actor->knockbackAnimationStartParameter);
    vfScaleFrameInPlace(scale, &actor->knockbackAnimationEndFrame);
    vfScaleFrameInPlace(scale, &actor->fallLandingWindowEndFrame);
    vfScaleFrameInPlace(scale, &actor->reactionAnimationEndFrame);
    vfScaleFrameInPlace(scale, &actor->trackingSlideStartFrame);
    vfScaleFrameInPlace(scale, &actor->field324);
    vfScaleFrameInPlace(scale, &actor->pairActionTriggerFrame);
    attack = actor->attackWindowEndFrame;
    if (actor->reactionMidFrame <= attack) {
        uint16_t end;
        uint16_t middle = ((uint16_t)(attack + 1));
        if (middle > actor->reactionAnimationEndFrame)
            middle = actor->reactionAnimationEndFrame;
        end = ((uint16_t)(actor->reactionEndFrame - actor->reactionMidFrame + middle));
        if (end > actor->reactionAnimationEndFrame)
            end = actor->reactionAnimationEndFrame;
        actor->reactionMidFrame = middle;
        actor->reactionEndFrame = end;
    }
}

void ApplyPendingHitReactionMotion(FightingMotionWorkPrefix *actor, bool realignYaw) {
    uint32_t transition;
    uint8_t index;
    uint32_t pending;
    uint32_t flags;
    actor->knockbackSlide.y = 0.0f;
    actor->queuedReactionEvent = 0;
    actor->moveFlags &= ~0x10200U;
    transition = actor->u10.cameraStateFlags;
    if (!actor->pendingAnimationId) {
        actor->u10.cameraStateFlags &= 0x814068U;
        actor->currentReactionAnimation = 0;
        return;
    }
    actor->moveFlags |= 0x800U;
    actor->temporaryAnimationId = actor->currentReactionAnimation;
    if (actor->pendingAnimationId & 0x4000U)
        transition &= ~0x200060U;
    for (index = 0;; ++index) {
        if (kVfMotionTransitionAnimations[index] == ((uint16_t)(actor->pendingAnimationId))) {
            actor->moveFlags |= 0x20000000U;
            break;
        }
        if (!kVfMotionTransitionAnimations[((uint8_t)(index + 1))])
            break;
    }
    if (transition & 0x40U) {
        if (realignYaw && (transition & 0x4000U))
            actor->facingAngle = actor->temporaryFacingAngle;
        else
            actor->facingAngle = ((uint16_t)(actor->facingAngle + actor->facingAngleStep));
    }
    if (transition & 0x20U) {
        actor->u1.position.x = actor->u2.cameraPosition.x;
        actor->u1.position.z = actor->u2.cameraPosition.z;
    }
    if (transition & 0x800000U)
        actor->u1.position.y = actor->groundY;
    if (transition & 0x200000U)
        actor->moveFlags ^= 0x40U;
    if (actor->pendingAnimationId & 0x8000U)
        actor->moveFlags ^= 0x40U;
    pending = actor->pendingAnimationId;
    actor->currentReactionAnimation = ((uint16_t)(pending));
    actor->currentAnimationEndFrame = 1;
    actor->u21.mirroredAnimationFrame = actor->currentAnimationEndFrame;
    vfclInitReactionProgramAndRunHandlers(actor);
    if (actor->knockbackAcceleration == 0.0f) {
        if (actor->knockbackStrength != actor->timeScale)
            vfUpdateMoveVelocityWithKnockback(actor, actor->timeScale);
    } else {
        vfUpdateMoveVelocityWithKnockback(actor, actor->knockbackAcceleration);
        actor->knockbackAcceleration = 0.0f;
    }
    vfRescaleReactionFrameWindows(actor);
    flags = actor->u10.cameraStateFlags;
    if ((pending & 0x8000U) && (actor->hitStateFlags & 0x200000U)) {
        actor->hitStateFlags |= 0x200000U;
        if (!(actor->moveFlags & 0x40U))
            flags |= 0x200000U;
    }
    if (flags & 0x100U)
        ++actor->lastHitMoveId;
    if (flags & 0x800000U)
        actor->facingAngle = actor->temporaryFacingAngle;
    if (transition & 0x20U)
        flags |= 0x80U;
    actor->u10.cameraStateFlags = flags;
    actor->previousReactionAnimationId = actor->currentReactionAnimation;
    if (!(actor->moveFlags & 0x10U)) {
        uint16_t scheduled;
        if (!(flags & 0x100U))
            return;
        scheduled = actor->scheduledReactionYaw;
        actor->scheduledReactionYaw = 0;
        if (scheduled) {
            actor->alternateRootReactionMode = scheduled;
            actor->alternateRootReactionProgram = actor->pendingAlternateRootReactionProgram;
            return;
        }
    }
    actor->alternateRootReactionMode = 0;
}

void vfApplyHitReactionAndStartMotion(FightingMotionWorkPrefix *actor) {
    ApplyPendingHitReactionMotion(actor, false);
}

void vfApplyHitReactionAndStartMotionFromEvent(FightingMotionWorkPrefix *actor) {
    ApplyPendingHitReactionMotion(actor, false);
}

void vfApplyHitReactionAndRealign(FightingMotionWorkPrefix *actor) {
    ApplyPendingHitReactionMotion(actor, true);
}

const VFReactionEvent *vfFindReactionEvent(FightingMotionWorkPrefix *actor, int32_t event) {
    int8_t index;
    const VFReactionEvent *entry = ((const VFReactionEvent *)(actor->reactionEventTable));
    for (index = 0; index < actor->reactionEventCount; ++index, ++entry) {
        if (entry->event == event || (event == 4 && entry->event == 1))
            return entry;
    }
    return nullptr;
}

int32_t vfAngleIsWithin(int16_t angle, int16_t center, int16_t limit) {
    return SHEN_FABS(((float)(((int16_t)(angle - center))))) <= ((float)(limit));
}

void vfDispatchQueuedReactionEvent(FightingMotionWorkPrefix *actor) {
    if (!actor->queuedReactionEvent)
        return;
    if (actor->queuedReactionEvent == 31) {
        actor->pendingAnimationId = actor->queuedReactionAnimation;
        vfApplyHitReactionAndStartMotionFromEvent(actor);
    } else if (actor->queuedReactionEvent == 30) {
        if (actor->u10.cameraStateFlags & 0x100U) {
            actor->pendingAnimationId = actor->deferredReactionAnimation;
            actor->knockbackAcceleration = actor->game->knockbackAmount;
            vfApplyHitReactionAndStartMotionFromEvent(actor);
            actor->queuedReactionEvent = 0;
            actor->reactionEventCount = 0;
            actor->reactionEventTable = nullptr;
            actor->queuedReactionAnimation = 0;
        }
    } else {
        const VFReactionEvent *const event = vfFindReactionEvent(actor, actor->queuedReactionEvent);
        if (!event) {
            actor->queuedReactionEvent = 0;
        } else if (((uint16_t)(vfScaleFrames(actor->animationScale, ((int32_t)(((int16_t)(event->frame))))))) <= actor->currentAnimationEndFrame) {
            actor->pendingAnimationId = ((uint32_t)(((int32_t)(event->animation))));
            vfApplyHitReactionAndStartMotionFromEvent(actor);
        }
    }
}

#if SHENMUE_IS_DEMO
void VF_NoOp_43(void) {
}
#endif

void vfPreUpdateAction(FightingMotionWorkPrefix *actor) {
    actor->queuedActionWord = vfActionBits(actor->nextAction);
    if (actor->queuedActionWord)
        kVfPreActionHandlers[((int8_t)(actor->nextAction.state))](actor);
}

#if SHENMUE_IS_DEMO
void VF_NoOp_42(void) {
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const VFQueuedActionHandler kVfPreActionHandlers[46] = {vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields,
    vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields, vfStartQueuedAnimation7,
    vfStartQueuedAnimation8, vfActionNoOp, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields,
    vfCopyActionToQueuedActionAndResetHitPhase, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields,
    vfQueueStepAnimationIfDue, vfQueueKnockbackAnimationIfDue, vfQueueReactionEventFromEntryTable, vfClearQueuedActionFields, vfClearQueuedActionFields,
    vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields, vfUpdateQueuedActionIfChanged, vfClearQueuedActionFields,
    vfClearQueuedActionFields, vfStartQueuedAnimation29, vfStartQueuedAnimation30, vfUpdateQueuedActionIfChanged, vfUpdateQueuedActionIfChanged,
    vfApplyCameraRelativeDodgeOrStep, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields,
    vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields, vfClearQueuedActionFields,
    vfClearQueuedActionFields, vfClearQueuedActionFields, vfCopyNextAction};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint16_t kVfMotionTransitionAnimations[] = {494, 495, 496, 501, 385, 384, 383, 0};
#endif
