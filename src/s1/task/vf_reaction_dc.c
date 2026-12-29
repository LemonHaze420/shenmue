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

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vf_internal_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/move_skill_retail_dc.h"

bool ApplyPendingHitReaction(VFActor *actor);
void vfPlayActorSound(uint32_t command, VFActor *actor);

SHEN_INLINE constexpr SHEN_ARRAY(uint32_t, 6, kVFMoveSfxTypes) = {0x003376abU, 0x003676abU, 0x003776abU, 0x004276abU, 0x000b09a9U, 0x000809a9U};
SHEN_INLINE constexpr SHEN_ARRAY(uint32_t, 4, kVFAicaSoundCommands) = {0x004076abU, 0x004176abU, 0x004376abU, 0x004476abU};

uint16_t VFCL_SelectContextReactionAnimation(VFActor *attacker, const VFActor *defender);

bool vfQueueCounterReaction(VFActor *actor, VFActor *other) {
    const SHEN_BYTE *header;
    uint32_t animation;
    uint16_t frame;
    int16_t window;
    const uint16_t lastHitMoveId = actor->lastHitMoveId;
    if ((actor->hitStateFlags2 & 0x2000U) == 0 || actor->lastProcessedHitMoveId != lastHitMoveId) {
        if ((actor->groundContactFlags & 1) != 0)
            goto noReaction;
        g_vfHitActionContext = 0;
        VFCL_SelectContextReactionAnimation(other, actor);
        animation = g_vfHitActionContext;
        if (!animation)
            goto noReaction;
        window = other->attackWindowEndFrame - actor->pairReferenceFrame;
        header = MOTN_FindAnimationExtraRecord(animation & 0x0fffU, 2);
        if (!header)
            goto noReaction;
        frame = *((const uint16_t *)(header + 2));
        if ((int16_t)(frame - 1) < window)
            goto noReaction;
        actor->pendingAnimationId = animation;
        ApplyPendingHitReaction(actor);
        actor->lastProcessedHitMoveId = lastHitMoveId;
    } else {
        frame = actor->attackWindowEndFrame;
        if (((int16_t)(frame)) > 1)
            --frame;
        if (((int16_t)(actor->currentAnimationEndFrame)) > ((int16_t)(frame))) {
            actor->currentAnimationEndFrame = frame;
            actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        }
    }
    return true;
noReaction:
    return false;
}

float vfClampReactionValue(float low, float high, float value) {
    if (value < low)
        value = low;
    if (value > high)
        value = high;
    return value;
}

void vfHandleImpactSfxAndDefeat(VFActor *self, int16_t damage, uint8_t attackerSelectMode) {
    VFActor *attacker;
    uint32_t triggerMask;
    int32_t groupHpFloor = 0;
    VFMAData *const game = self->game;
    if (game->playerSlot != -1 && (int8_t)self->slotIndex == game->playerSlot) {
        if ((game->flags & PlayerAggro) != 0)
            return;
    } else if ((game->flags & PlayerAggro) != 0 && (game->flags & EnemyAggro) != 0) {
        return;
    }
    if (damage == 0)
        return;

    switch (attackerSelectMode) {
    case 0:
        attacker = self->FMWP_U hitSourceActor;
        if (!attacker)
            attacker = self->pairedActor;
        break;
    case 1:
        attacker = self->pairedFighter;
        if (!attacker)
            attacker = self->FMW_U1 targetActor;
        break;
    default:
        attacker = nullptr;
        break;
    }
    if (self->game->playerCharacter && self->character == game->playerCharacter) {
        damage = (int16_t)(int32_t)((1.0f - game->playerAssistScale) * damage);
        if (damage < 1)
            damage = 1;
    }
    if (self->fightStyleIndex == 0x1bU && (int8_t)self->slot->VFSRS_U4_U currentHpRegenerationPhase == 3 &&
        ((int8_t)attacker->fighterRankId == 88 || (int8_t)attacker->fighterRankId == 89))
        damage = 10000;

    triggerMask = self->triggerMask;
    if ((triggerMask & 0x04010000U) != 0)
        return;
    if ((triggerMask & kWaveBased) != 0 && self->currentHp <= damage && (int8_t)self->fighterIdAlt3 != (int16_t)self->requiredFighterRank)
        return;
    if ((triggerMask & kHpTeamBased) != 0)
        groupHpFloor = (int16_t)self->groupHpFloor;
    if (self->currentHp > groupHpFloor) {
        self->currentHp -= damage;
        if (self->currentHp < groupHpFloor)
            self->currentHp = groupHpFloor;
        if (self->currentHp == 0) {
            if (game->soundFlag != 0 && (game->soundSlots[(int8_t)self->slotIndex] & 1) != 0)
                vfResetSfxTimers(game);
            game->soundSlots[(int8_t)self->slotIndex] = 0;
            if (self->fightStyleIndex != 0) {
                uint8_t randomSfx;
                uint8_t sample;
                randomSfx = 0;
                if ((self->moveFlags & 0x4000U) == 0) {
                    uint8_t sfxType;
                    switch (self->fightStyleIndex) {
                    case 0x14U:
                    case 0x1cU:
                    case 0x1dU:
                        sfxType = 4;
                        break;
                    case 0x06U:
                    case 0x1bU:
                        sfxType = 5;
                        break;
                    case 0x0dU:
                        sfxType = 2;
                        break;
                    case 0x11U:
                        sfxType = 3;
                        break;
                    case 0x21U:
                        sfxType = 0;
                        break;
                    case 0x05U:
                    case 0x2eU:
                        sfxType = 1;
                        break;
                    default:
                        randomSfx = 1;
                        sample = (int32_t)(RandomFloat() * 4.0f);
                        vfPlayActorSound(kVFAicaSoundCommands[sample], self);
                        break;
                    }
                    if (randomSfx != 1)
                        vfPlayActorSound(kVFMoveSfxTypes[sfxType], self);
                    self->moveFlags |= 0x4000U;
                }
            }

            if (self->character != game->playerCharacter && game->state == VFS_InBattle) {
                ++game->defeatedEnemies;
                if (attacker) {
                    if ((int8_t)attacker->slotIndex == game->playerSlot) {
                        ++game->timer2;
                        game->comboTimer = 15;
                    } else if (game->VFMAD_U1 slotTeamId[(int8_t)attacker->slotIndex] == game->VFMAD_U1 slotTeamId[game->playerSlot]) {
                        ++game->previousDefeatedEnemies;
                    }
                }
            } else {
                vfPlayActorSound(0x000c77abU, self);
                if ((self->hitStateFlags2 & 0x0001d010U) == 0) {
                    ((MotionInformationWork *)self->motion)->motionFlags &= ~8U;
                    ((MotionInformationWork *)self->motion)->mobjCallback = nullptr;
                    vfUpdateDefaultReactionAnim_s1(game->battleMeta.groups[(int8_t)self->slotIndex], 0x04ecU);
                    FIGP_SetMode(self->character, 0);
                    game->flags |= BattleCamUiLock;
                }
                if (g_areaId != SHEN_NAME4('G', 'M', 'C', 'T'))
                    ResetMoveUsageCounts();
            }

            if (attacker) {
                ++attacker->knockoutCount;
                if ((int8_t)game->reactionTypeIndex == 1) {
                    switch (attacker->fightStyleIndex) {
                    case 0: {
                        VFActor *strongestEnemy;
                        uint8_t slot;
                        Character **character;
                        uint8_t *team;
                        VFActor **actor;
                        VFActor *candidate;
                        if ((game->battleMeta.waves[(int8_t)self->slotIndex]->selectFlags & 0xa0U) == 0) {
                            vfAssignVoiceFor(game, 11);
                            vfAssignVoiceFor(game, 12);
                        }
                        if (attacker->knockoutCount % 15U == 0) {
                            vfmaAssignVoiceReactForFrame(game, 10);
                            vfmaAssignVoiceReactForFrame(game, 14);
                        }
                        strongestEnemy = nullptr;
                        for (slot = 0, character = game->characters, team = game->VFMAD_U1 slotTeamId, actor = game->actors; slot < 6; ++slot, ++actor, ++team, ++character) {
                            if (*character && *team == 0) {
                                candidate = *actor;
                                if (candidate->fightStyleIndex != 0)
                                    strongestEnemy = candidate;
                            }
                        }
                        if ((int8_t)game->primaryTargetSlot == -1 && attacker->knockoutCount > 25 && strongestEnemy &&
                            attacker->knockoutCount > (uint8_t)(strongestEnemy->knockoutCount + 15))
                            vfAssignVoiceFor(game, 3);
                        break;
                    }
                    case 0x1dU:
                        if ((game->battleMeta.waves[(int8_t)self->slotIndex]->selectFlags & 0xa0U) == 0) {
                            vfmaAssignVoiceReactForFrame(game, 1);
                            vfAssignVoiceFor(game, 2);
                        }
                        if (attacker->knockoutCount % 5U == 0)
                            vfmaAssignVoiceReactForFrame(game, 0);
                        break;
                    }
                }
            }
        }
    }
    if (self->currentHp != 0 && (triggerMask & kSfxEventPending) != 0 && self->currentHp <= self->soundHpFloor)
        self->triggerState |= kSfxEventPending;
}

#if defined(SHENMUE_S1_SHC)
#define VF_FALL_MIN_HEIGHT 0.8f
#else
#define VF_FALL_MIN_HEIGHT 0.79999995f
#endif

void vfSelectFallLandingMotion(VFActor *actor) {
    uint8_t queued = 0;
    if ((actor->moveFlags & 0x8000U) != 0 && (actor->motionFlags & 1U) == 0) {
        int16_t difference;
        if ((actor->hitStateFlags2 & 0x80000U) != 0 && actor->game->guardEffectTimer > 0U) {
            const uint16_t strength = actor->hitDamage;
            actor->hitStunFrames = (strength >> 1) + actor->guardImpactAccum;
            actor->guardImpactAccum = 0;
            if (strength != 0)
                vfHandleImpactSfxAndDefeat(actor, strength, 0);
        }
        difference = ArcTan2Fixed(actor->moveVelocity.x, actor->moveVelocity.z);
        difference -= (actor->hitStateFlags2 & 0x80000U) == 0 ? (int16_t)actor->facingAngle : (int16_t)actor->temporaryFacingAngle;
        if (difference < 0)
            difference = -difference;
        if (difference >= -0x4000 && difference <= 0x4000) {
            if (((int16_t)actor->airTiltAngle) >= -0x2000 && ((int16_t)actor->airTiltAngle) <= 0x2000 && (actor->hitStateFlags2 & 0x800U) == 0 &&
                actor->groundY + VF_FALL_MIN_HEIGHT <= actor->FMWP_U2 contactCurrentPosition.y) {
#if defined(SHENMUE_S1_SHC)
                const float minimum = actor->fightStyleIndex == 6 ? VF_FALL_MIN_HEIGHT : 0.6f;
                uint16_t animation;
                if (actor->guardProbeWorldPosition.y < minimum)
                    animation = 643;
                else
                    animation = actor->FMWP_U2 contactCurrentPosition.y > actor->groundY + 1.7f ? 644 : 630;
                actor->queuedReactionAnimationId = animation;
#else
                if (actor->guardProbeWorldPosition.y >= (actor->fightStyleIndex == 6 ? 0.79999995f : 0.59999996f))
                    actor->queuedReactionAnimationId = actor->FMWP_U2 contactCurrentPosition.y <= actor->groundY + 1.6999999f ? 630 : 644;
                else
                    actor->queuedReactionAnimationId = 643;
#endif
                queued = 1;
            }
        } else if (((int16_t)actor->airAngle) >= -0x2000 && ((int16_t)actor->airAngle) <= 0x2000 && (actor->hitStateFlags2 & 0x800U) != 0 &&
                   actor->groundY + VF_FALL_MIN_HEIGHT <= actor->FMWP_U2 contactCurrentPosition.y) {
            queued = 1;
            actor->queuedReactionAnimationId = 629;
        }
        if (queued == 1) {
            actor->FMWP_U2 contactCurrentPosition.x = actor->position.x;
            actor->FMWP_U2 contactCurrentPosition.z = actor->position.z;
            if (actor->moveVelocity.y > 0.0f)
                actor->moveVelocity.y *= 0.39999998f;
            actor->temporaryFacingAngle += actor->facingAngleStep;
            actor->queuedReactionEvent = 31;
            actor->knockbackAcceleration = actor->timeScale;
        }
    }
}

#undef VF_FALL_MIN_HEIGHT

void vfRecalculateKnockbackFallFrames(VFActor *actor) {
    Vector3 probe;
    float ground;
    float velocity;
    float threshold;
    uint8_t remaining;
    VFMAData *const game = actor->game;
    actor->predictedGroundLanding = actor->groundY;
    if (actor->moveVelocity.x == 0.0f && actor->moveVelocity.z == 0.0f)
        return;
    probe.x = actor->FMWP_U2 contactCurrentPosition.x + actor->moveVelocity.x * ((float)(((int16_t)(actor->knockbackFramesRemaining))));
    probe.y = actor->FMWP_U2 contactCurrentPosition.y;
    probe.z = actor->FMWP_U2 contactCurrentPosition.z + actor->moveVelocity.z * ((float)(((int16_t)(actor->knockbackFramesRemaining))));
    ground = shenCheckIntersectionWithOffset(actor->character, &probe);
    if (ground == actor->groundY)
        return;
    if (actor->groundY > ground) {
        remaining = ((uint8_t)(actor->knockbackFramesRemaining));
        velocity = -actor->moveVelocity.y;
    } else {
        remaining = 0;
        velocity = actor->moveVelocity.y;
        probe.x = actor->FMWP_U2 contactCurrentPosition.x;
        probe.z = actor->FMWP_U2 contactCurrentPosition.z;
    }
    probe.y = actor->FMWP_U2 contactCurrentPosition.y;
    threshold = ground + 0.02f;
    for (;;) {
        do {
            probe.x += actor->moveVelocity.x;
            probe.z += actor->moveVelocity.z;
            velocity = (velocity - actor->knockbackStrength * actor->knockbackStrength * game->knockbackGravityScale) + actor->knockbackAccelerationBias;
        } while (!(velocity < 0.0f));
        shenCheckIntersectionWithOffset(actor->character, &probe);
        probe.y += velocity;
        if (threshold > probe.y - actor->knockbackReactionTime && velocity < 0.0f) {
            actor->knockbackFramesRemaining = remaining;
            actor->predictedGroundLanding = ground;
            return;
        }
        ++remaining;
    }
}
#endif
