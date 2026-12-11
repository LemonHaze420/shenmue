#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/collision_dc.h"
#include "s1/chrd_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/came_dc.h"
#include <mathf.h>

VFStageObject *g_vfStageObjects = nullptr;

void vfFreeStageObjects() {
    VFStageObject *object;
    for (object = g_vfStageObjects; object; object = object->next) {
        if (object->mode)
            continue;
        if (!(object->savedCollisionFlags & 0x80U))
            ccowDisableCharaFlags(object->character, 0x80U);
        if (object->savedCollisionFlags & 2U)
            ccowEnableCharaFlags(object->character, 2U);
        if (object->savedCollisionFlags & 4U)
            ccowEnableCharaFlags(object->character, 4U);
        if (object->savedCollisionFlags & 1U)
            ccowEnableCharaFlags(object->character, 1U);
    }
    g_vfStageObjects = nullptr;
}

static uint16_t ReadStyleU16(const SHEN_BYTE *bytes) {
    return ((uint16_t)((((uint16_t)(bytes[0])) << 8) | ((uint16_t)(bytes[1]))));
}

static float ReadStyleFixed16(const SHEN_BYTE *bytes) {
    const uint32_t value = (((uint32_t)(ReadStyleU16(bytes))) << 16) | ReadStyleU16(bytes + 2);
    return ((float)(((int32_t)(value)))) / 65536.0f;
}

static int32_t ReadStyleI32(const SHEN_BYTE *bytes) {
    const uint32_t value = (((uint32_t)(ReadStyleU16(bytes))) << 16) | ReadStyleU16(bytes + 2);
    return ((int32_t)(value));
}

void vfResetReactionQueueSlots(FightingMotionWorkPrefix *actor) {
    actor->reactionSlotPrimary = actor->reactionRingTail;
    actor->reactionSlotSecondary = actor->reactionRingTail;
    actor->reactionSlotCurrent = actor->reactionRingTail;
}

void vfResetActorReactionQueue(FightingMotionWorkPrefix *actor) {
    actor->midFrameQueuedReactionActionWord = 0;
    actor->endFrameQueuedReactionActionWord = 0;
    actor->activeContactCount = 0;
    actor->moveFlags |= 0x4000000U;
    actor->reactionStateFlags = 0;
    actor->reactionResumeProgramCounter = nullptr;
    actor->rootReactionVmProgramCounter = nullptr;
    actor->rewindReactionQueueTail = 0;
    actor->delayedReactionState = 0;
    actor->delayedReactionTimer = 0;
    actor->delayedReactionFramesRemaining = 0;
    actor->delayedReactionStateActive = 0;
    actor->inputAliasMaskA = 0;
    actor->inputAliasMaskB = 0;
    actor->reactionRingHead = 1;
    actor->reactionRingTail = 1;
    actor->inputHistory[0].mask = actor->inputFlags;
    actor->inputHistory[0].sectorMask = actor->inputFlags;
    actor->inputHistory[0].directionMask = actor->inputFlags;
    vfResetReactionQueueSlots(actor);
}

void vfInitMoveParamsFromFightStyle(FightingMotionWorkPrefix *actor) {
    float rate;
    uint8_t quadrant;
    actor->stateFlags = 0;
    actor->moveFlags = 0;
    {
MotionInformationPrefix *const motion = MOTN_getMOTM(actor->character);
    motion->playbackRate = 1.0f;
    rate = 0.9f;
    if (rate < 0.5f)
        rate = 0.5f;
    else if (rate > 1.5f)
        rate = 1.5f;
    motion->playbackRate = rate;
    actor->scale = rate;
    actor->inverseScale = 1.0f / rate;
    actor->timeScale = rate * actor->game->knockbackAmount;
    actor->knockbackStrength = actor->timeScale;
    actor->animationScale = 1.0f / actor->knockbackStrength;
    actor->knockbackAcceleration = 0.0f;
    {
const SHEN_BYTE *style = ((const SHEN_BYTE *)(g_vfStyleData[actor->fightStyleIndex]));
    if (!style)
        style = ((const SHEN_BYTE *)(g_vfStyleData[0]));
    motion->motionFlags |= 0x4000U;
    actor->reactionScriptBase = style + ReadStyleI32(style + 4);
    actor->aiInputSequences = style + ReadStyleI32(style + 8);
    actor->aiProfile = style + ReadStyleI32(style + 12);
    actor->contactProfile = style + ReadStyleI32(style + 16);
    actor->animationTable = style + ReadStyleI32(actor->contactProfile);
    actor->aiCommandTable = style + ReadStyleI32(actor->aiProfile);
    actor->knockbackBaseParameter = ReadStyleFixed16(actor->contactProfile + 24);
    actor->contactRangeFrontMin = ReadStyleFixed16(actor->contactProfile + 4);
    actor->contactRangeFrontMax = ReadStyleFixed16(actor->contactProfile + 8);
    actor->contactRangeSideMin = ReadStyleFixed16(actor->contactProfile + 12);
    actor->contactRangeSideMax = ReadStyleFixed16(actor->contactProfile + 16);
    actor->contactRangeBackMin = ReadStyleFixed16(actor->contactProfile + 20);
    actor->followupKnockbackAccelerationScale = ReadStyleFixed16(actor->contactProfile + 28);
    actor->facingAngle = ((uint16_t)(actor->motion->extractedYaw));
    CHAR_SetWorldYaw(actor->character, ((int16_t)(actor->facingAngle)));
    actor->facingYaw = ((int16_t)(actor->facingAngle));
    actor->temporaryFacingAngle = actor->facingAngle;
    CHAR_GetPosition(actor->character, &actor->u1.position);
    actor->previousContactPosition = actor->u1.position;
    actor->u2.cameraPosition = actor->u1.position;
    actor->previousContactPosition.y += 1.0f;
    actor->u2.cameraPosition.y += 1.0f;
    actor->u25.retaineda78 = 0;
    actor->moveVelocity.x = 0.0f;
    actor->moveVelocity.y = 0.0f;
    actor->moveVelocity.z = 0.0f;
    actor->moveDelta.x = 0.0f;
    actor->moveDelta.y = 0.0f;
    actor->moveDelta.z = 0.0f;
    actor->relativeMoveDelta.x = 0.0f;
    actor->relativeMoveDelta.y = 0.0f;
    actor->relativeMoveDelta.z = 0.0f;
    actor->knockbackSlide.x = 0.0f;
    actor->knockbackSlide.y = 0.0f;
    actor->knockbackSlide.z = 0.0f;
    *((uint32_t *)(&actor->action)) = 0;
    *((uint32_t *)(&actor->nextAction)) = 0;
    *((uint32_t *)(&actor->deferredPairAction)) = 0;
    actor->u9.retained384 = 0;
    actor->u10.cameraStateFlags = 0;
    actor->hitStateFlags = 0;
    actor->motionFlags = 0;
    actor->hitFlags = 0;
    actor->temporaryHitFlags = 0;
    actor->temporaryHitStateFlags = 0;
    actor->field3ac = 0;
    actor->reactionTimer = 0.0f;
    actor->counterReactionFlags = 0;
    actor->alternateRootReactionMode = 0;
    actor->scheduledReactionYaw = 0;
    actor->u18.contactProfileState = 0;
    actor->field438 = 0;
    actor->field43e = 0;
    actor->currentReactionAnimation = 0;
    actor->currentAnimationEndFrame = 0;
    actor->queuedReactionEvent = 0;
    actor->hitParameter = 0;
    actor->hitStateHoldTimer = 0;
    actor->inputFlags = 0;
    actor->latchedPairContactPriority = 0;
    actor->u14.retained3b4 = 0;
    actor->pairContactPriority = 0;
    actor->pairFollowupActionWord = 0;
    actor->pairActionTriggerFrame = 0;
    actor->hitTimeout = 0;
    actor->hitStunFrames = 0;
    actor->guardImpactAccum = 0;
    actor->minimumGroundY = 0.0f;
    actor->predictedGroundLanding = 0.0f;
    actor->targetGroundY = 0.0f;
    actor->groundY = actor->u1.position.y;
    actor->contactDecisionMask = 0;
    actor->midFrameQueuedReactionActionWord = 0;
    actor->endFrameQueuedReactionActionWord = 0;
    actor->fighterRankId = 0xff;
    actor->fighterIdAlt = 0xff;
    actor->triggerState = 0;
    actor->stageHitObjectIndex = -1;
    actor->followupState = 0;
    actor->forcedTurnState = 0;
    actor->fielda80 = 0;
    actor->fielda88 = 0.0f;
    quadrant = vfStageFindQuadrantForActor(actor);
    actor->previousQuadrant = quadrant;
    actor->cachedQuadrant = quadrant;
    actor->facingQuadrantStep = -1;
    actor->cameraActiveCounterFrames = 0;
    actor->cameraIdleCounterFrames = 0;
    actor->knockoutCount = 0;
    {
        float *blend;
        for (blend = &actor->effectorHeightBlend[0]; blend != &actor->effectorHeightBlend[0] + sizeof(actor->effectorHeightBlend) / sizeof(actor->effectorHeightBlend[0]); ++blend)
            (*blend) = -10000.0f;
    }
    vfUpdateHitFacingAndKnockback(actor);
    vfUpdateContactSlotsAndGroundFlags(actor);
    vfApplyMotionMirrorFlag(actor);
    actor->moveFlags |= 0x40000000U;

}

}
}

void vfApplyMotionMirrorFlag(FightingMotionWorkPrefix *actor) {
    if (actor->motion->motionFlags & 0x20000U)
        actor->moveFlags |= 0x40U;
}

void vfSelectCombatShadowLights(FightingMotionWorkPrefix *actor) {
    Character *const character = actor->character;
    if (LGHT_GetMode() == 2) {
        float nearestDistance;
        int32_t nearest;
        int32_t index;
        CHAR_SetShadowMode(character, 0);
        nearestDistance = 1000.0f;
        nearest = -1;
        for (index = 0; index < 32; ++index) {
            Vector3 position;
            float distance;
            lightDisableMaskBit(character, index);
            if (!GetLightEnabled(index))
                continue;

            GetLightPosition(index, &position);
            distance = CalculateDistanceSquaredBetweenPoints(&position, &actor->u2.cameraPosition);
            if (distance < nearestDistance) {
                nearest = index;
                nearestDistance = distance;
            }
        }
        if (nearest != -1)
            lightEnableMaskBit(character, nearest);
    } else {
        int32_t index;
        Vector3 eye;
        float distance;
        lightSetMaskCount(character, 0);
        for (index = 0; index < 32; ++index)
            lightEnableMaskBit(character, index);

        CAME_GetEyePosition(&eye);
        distance = CalculateDistanceBetweenPoints(&eye, &actor->u2.cameraPosition);
        if (distance > 20.0f) {
            CHAR_SetShadowVisible(character, 0);
        } else {
            CHAR_SetShadowVisible(character, 1);
            CHAR_SetShadowMode(character, distance > 10.0f ? 3 : 0);
        }
    }
}

void vfUpdateCharacterVisibleDistance(FightingMotionWorkPrefix *actor) {
    const uint8_t player = ((uint8_t)(actor->game->playerSlot));
    const bool visible =
        actor->slotIndex == player || actor->slotIndex == actor->game->actors[((int8_t)(player))]->targetSlotIndex || actor->contactPoints[player] < 5.0f;
    CHAR_SetWithinVisibleDistance(actor->character, visible ? 1 : 0);
}

void vfUpdateMotionTargetPointAndParams(FightingMotionWorkPrefix *actor) {
    if (actor->target->fightStyleIndex == 21 || (actor->moveFlags & 0x800000U))
        return;
    if (actor->contactPoints[actor->targetSlotIndex] > 4.0f || (actor->u10.cameraStateFlags & 0xec110U))
        return;
    if (actor->motionFlags & 0xc00U) {
        actor->motion->motionFlags &= ~0x4000U;
    } else {
        Vector3 position;
        actor->motion->motionFlags |= 0x4000U;

        MOTM_GetWorldNodePosition(actor->targetingCharacter, 47, &position);
        MOTM_SetWorldTarget(actor->character, 6, &position);
    }
}

void vfDisableHitStageObject(FightingMotionWorkPrefix *actor) {
    vfSetStageObjectHit(actor->stageHitObjectIndex, nullptr);
}

void vfPushHitStageObject(FightingMotionWorkPrefix *actor) {
    float z;
    float x;
    vfSetStageObjectHit(actor->stageHitObjectIndex, nullptr);
    z = -(CalculateFixedCosine(((int16_t)(actor->hitDirectionAngle))) * 0.19999999f);
    x = -(CalculateFixedSine(((int16_t)(actor->hitDirectionAngle))) * 0.19999999f);
    vfSetStageObjectVelocity(actor->stageHitObjectIndex, x, 0.099999994f, z);
}

void vfThrowStageObject(int16_t index, int32_t yaw) {
    float z;
    float x;
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + ((int16_t)(index * sizeof(VFStageObject)))));
    vfSetStageObjectHit(index, nullptr);
    z = -(CalculateFixedCosine(((int16_t)(yaw))) * (0.5f - object->definition->launchResponse * 0.0166f));
    x = -(CalculateFixedSine(((int16_t)(yaw))) * (0.5f - object->definition->launchResponse * 0.0166f));
    vfSetStageObjectVelocity(index, x, 0.19999999f, z);
    if (object->definition->flags & 0x380U)
        object->flags |= 2U;
}

void vfRotateRootTranslation(int32_t yaw, const Vector3 *input, Vector3 *output) {
    const int16_t angle = ((int16_t)(yaw));
    output->x = CalculateFixedCosine(angle) * input->x - CalculateFixedSine(angle) * input->z;
    output->y = input->y;
    output->z = SHEN_FMA(input->x, CalculateFixedSine(angle), CalculateFixedCosine(angle) * input->z);
}

void vfclUpdatePairingFacing(FightingMotionWorkPrefix *actor) {
    uint32_t state;
    uint32_t targetState;
    uint32_t motion;
    int16_t targetAngle;
    uint8_t mode;
    int16_t angle;
    int16_t limit;
    int16_t step;
    bool rejectReverse;
    int32_t change;
    const uint32_t move = actor->moveFlags;
    if (move & 0x400000U)
        return;
    {
FightingMotionWorkPrefix *const target = actor->target;
    state = actor->u10.cameraStateFlags;
    targetState = target->u10.cameraStateFlags;
    motion = actor->motionFlags;
    if ((move & 0x20U) || (state & 0x8404000U) || ((state & 0x1010U) == 0x1010U) || ((state & 0x10100U) == 0x10000U && (targetState & 0x110U)) ||
        (motion & 0xc00U))
        return;
    targetAngle = actor->contactAngles[actor->targetSlotIndex];
    if ((motion & 0x8000000U) && !(state & 0x100U))
        return;

    if ((motion & 0x1000U) || ((motion & 0x200000U) && (state & 4U))) {
        mode = 5;
    } else if (state & 0x10000000U) {
        mode = (state & 0x100U) ? 0 : actor->contactPoints[actor->targetSlotIndex] < 0.39999998f ? 2 : 3;
    } else if ((motion & 0x2000000U) || ((motion & 0x80000000U) && (state & 0x100U) && (state & 2U))) {
        mode = 2;
    } else if (state & 0x2000U) {
        mode = 0;
    } else if ((state & 0x400U) || (motion & 0x2000U)) {
        mode = 2;
    } else {
        if (target->hitStateFlags & 0x10000000U) {
            if ((state & 0x10000100U) || target->hitTimeout)
                return;
        }
        if (state & 0x40000U) {
            if (!(state & 2U))
                return;
            mode = 4;
        } else if (((motion & 0x800U) && (state & 0x100U)) || ((motion & 0x400U) && (targetState & 0x100U)) || ((state & 0x8000U) && (state & 0x100U))) {
            mode = 2;
        } else if (state & 4U) {
            if ((state & 0x14010U) || (actor->hitStateFlags & 0x100U))
                return;
            mode = 2;
        } else if ((state & 0x100U) || ((state & 0x1000U) && (state & 2U))) {
            mode = 2;
        } else if (state & 0x20000U) {
            mode = 0;
        } else if ((targetState & 0x4010U) == 0x4010U && !(state & 0x200U)) {
            mode = 2;
        } else {
            if (state & 2U)
                return;
            if (state & 0x8000U)
                mode = 0;
            else if (state & 0x40000000U)
                mode = 1;
            else
                return;
        }
    }
    angle = ((int16_t)(targetAngle - actor->facingYaw));
    limit = 0x5ffa;
    step = 0x71c;
    rejectReverse = false;
    switch (mode) {
    case 0:
        if (targetState & 0x8000U) {
            limit = 0x2aa8;
            step = 0xb6;
            rejectReverse = true;
        }
        break;
    case 1:
        limit = 0x2aa8;
        step = 0x2d8;
        rejectReverse = true;
        break;
    case 3:
        limit = 0x3ffc;
        step = 0x3ffc;
        break;
    case 4:
        angle = ((int16_t)(target->facingAngle - actor->facingAngle));
        break;
    case 5: {
        int32_t frames;
        angle = ((int16_t)(targetAngle - actor->facingAngle));
        limit = 0x7ff8;
        frames = ((int16_t)(actor->attackWindowEndFrame)) - ((int16_t)(actor->currentAnimationEndFrame)) + 1;
        if (((int16_t)(frames)) < 1)
            frames = 1;
        step = ((int16_t)(((int32_t)(angle)) / frames));
        break;
    }
    default:
        break;
    }
    if (angle < -limit || angle > limit) {
        if (rejectReverse)
            return;
        angle = ((int16_t)(angle + 0x8000));
    }
    if (angle < -step)
        angle = ((int16_t)(-step));
    else if (angle > step)
        angle = step;
    change = ((int32_t)(actor->knockbackStrength * ((float)(angle))));
    if (!(actor->moveFlags & 4U) || !(actor->skipAlignment & 1)) {
        Vector3 rotated;
        Vector3 displacement;
        displacement.x = actor->u1.position.x - actor->u2.cameraPosition.x;
        displacement.z = actor->u1.position.z - actor->u2.cameraPosition.z;

        vfRotateRootTranslation(-change, &displacement, &rotated);
        actor->u1.position.x = actor->u2.cameraPosition.x + rotated.x;
        actor->u1.position.z = actor->u2.cameraPosition.z + rotated.z;
    }
    actor->facingAngle = ((uint16_t)(actor->facingAngle + change));

}
}

void vfUpdateKnockbackPhysics(FightingMotionWorkPrefix *actor) {
    Vector3 previous;
    float drag;
    float slideDrag;
    bool moving;
    float slideSpeed;
    VFMADataPrefix *const game = actor->game;
    previous = actor->u1.position;
    drag = game->knockbackDragScale * actor->knockbackStrength;
    drag *= actor->knockbackStrength;
    drag *= game->knockbackGravityScale;
    drag *= actor->knockbackBaseParameter;
    drag *= 0.016666666f;
    drag *= actor->reactionTimer + 1.0f;
    slideDrag = drag * game->knockbackSlideDragScale;
    moving = false;
    if (!(actor->u10.cameraStateFlags & 0x10U)) {
        const float speed = SHEN_SQRT(SHEN_FMA(actor->moveVelocity.x, actor->moveVelocity.x, actor->moveVelocity.z * actor->moveVelocity.z));
        if (speed > drag) {
            const float scale = 1.0f - drag / speed;
            actor->moveVelocity.x *= scale;
            actor->moveVelocity.z *= scale;
            moving = true;
        } else {
            actor->moveVelocity.x = 0.0f;
            actor->moveVelocity.z = 0.0f;
        }
    }
    slideSpeed = SHEN_SQRT(SHEN_FMA(actor->knockbackSlide.x, actor->knockbackSlide.x, actor->knockbackSlide.z * actor->knockbackSlide.z));
    if (slideSpeed > slideDrag) {
        const float scale = 1.0f - slideDrag / slideSpeed;
        actor->knockbackSlide.x *= scale;
        actor->knockbackSlide.z *= scale;
    } else {
        actor->knockbackSlide.x = 0.0f;
        actor->knockbackSlide.z = 0.0f;
        if (!moving)
            actor->reactionTimer = 0.0f;
    }
    if (actor->moveFlags & 4U) {
        actor->moveVelocity.y -= (actor->knockbackStrength * actor->knockbackStrength) * game->knockbackGravityScale;
        actor->moveVelocity.y += actor->knockbackSlide.y;
    }
    actor->u1.position.x += actor->moveVelocity.x;
    actor->u1.position.y += actor->moveVelocity.y;
    actor->u1.position.z += actor->moveVelocity.z;
    actor->u1.position.x += actor->knockbackSlide.x;
    actor->u1.position.z += actor->knockbackSlide.z;
    actor->knockbackFrameDelta.x = actor->u1.position.x - previous.x;
    actor->knockbackFrameDelta.y = actor->u1.position.y - previous.y;
    actor->knockbackFrameDelta.z = actor->u1.position.z - previous.z;
}

float vfSumDefeatedEnemyGroundOffsets(const Vector3 *position, uint32_t *mask) {
    float height;
    uint8_t index;
    *mask = 0;
    height = 0.0f;
    for (index = 0; index < 16; ++index) {
        float x;
        float z;
        const VFEnemySlot *slot = &(g_vfEnemySlots[index]);
        if (!slot->character || slot->state != 3)
            continue;
        x = position->x - slot->position.x;
        z = position->z - slot->position.z;
        if (SHEN_SQRT(SHEN_FMA(x, x, z * z)) < 0.7f) {
            height += 0.12f;
            if (mask)
                *mask |= 1U << index;
        }
    }
    return height;
}

void vfUpdateGroundHeightAndEnemyContacts(FightingMotionWorkPrefix *actor) {
    uint8_t index;
    uint32_t mask;
    const float offset = vfSumDefeatedEnemyGroundOffsets(&actor->u1.position, &mask);
    const float height = actor->targetGroundY + offset;
    if (height == actor->targetGroundY) {
        if (actor->groundY > actor->targetGroundY) {
            actor->groundY = actor->targetGroundY;
            if (!(actor->moveFlags & 4U)) {
                actor->u1.position.y = actor->targetGroundY;
                CHAR_SetWorldPosition(actor->character, &actor->u1.position);
            }
        }
        return;
    }
    actor->groundY = height;
    if (actor->moveFlags & 4U)
        return;
    actor->u1.position.y = height;
    CHAR_SetWorldPosition(actor->character, &actor->u1.position);
    for (index = 0; index < 16; ++index) {
        uint16_t animation;
        VFEnemySlot *slot = &(g_vfEnemySlots[index]);
        if (!slot->character || slot->state != 3 || !(mask & (1U << index)) || (slot->activeMask & 4U))
            continue;
        slot->activeMask |= 4U;
        if ((slot->activeMask & 8U) || slot->motion->primaryEndFrame != slot->motion->cameraPresetMetric)
            continue;
        if (!(slot->activeMask & 2U)) {
            uint16_t yaw = ((uint16_t)(charaGetWorldYaw(slot->character)));
            if ((slot->activeMask & 1U) && !(slot->activeMask & 0x30U))
                yaw ^= 0x8000U;
            CHAR_SetWorldYaw(slot->character, ((int16_t)(yaw + slot->facingAngle)));
            slot->activeMask |= 2U;
        }
        animation = slot->activeMask & 0x10U ? 0x3c0U : slot->activeMask & 0x20U ? 0x3bfU : slot->activeMask & 1U ? 0x126U : 0x125U;
        vfUpdateDefaultReactionAnim(&(*slot), animation);
        slot->motion->motionFlags = (slot->motion->motionFlags & ~0x80U) | (slot->activeMask & 0x40U ? 0x80U : 0U);
    }
}

void vfResolveKnockbackLanding(FightingMotionWorkPrefix *actor) {
    if (actor->moveFlags & 4U) {
        if (!(*((const uint8_t *)(&actor->skipAlignment)) & 1)) {
            Vector3 delta;
            vfRotateRootTranslation(-((int16_t)(actor->facingAngle)), &actor->moveDelta, &delta);
            actor->u1.position.x -= delta.x;
            actor->u1.position.z -= delta.z;
        }
        actor->moveDelta.y = actor->u2.cameraPosition.y - actor->u1.position.y;
        actor->moveFlags &= ~4U;
        actor->u10.cameraStateFlags &= ~0x10U;
        actor->motion->motionFlags &= ~0x400U;
    }
}

void vfUpdateAirborneAnimationTiming(FightingMotionWorkPrefix *actor) {
    if (!(actor->moveFlags & 0x2000U)) {
        if (actor->moveFlags & 4U) {
            uint16_t limit;
            if (actor->moveVelocity.y < 0.0f)
                actor->moveFlags &= ~8U;
            if (actor->currentAnimationEndFrame > actor->knockbackAnimationStartParameter) {
                limit = ((uint16_t)(actor->knockbackAnimationEndFrame - actor->knockbackFramesRemaining + 1));
                if (limit <= 0 || actor->currentAnimationEndFrame > limit) {
                    --actor->currentAnimationEndFrame;
                    actor->u21.mirroredAnimationFrame = actor->currentAnimationEndFrame;
                }
            }
        }
    } else {
        if (actor->moveFlags & 4U) {
            actor->u1.position.y = actor->groundY;
            actor->moveVelocity.y = 0.0f;
            if (actor->groundY > actor->minimumGroundY) {
                actor->moveVelocity.z = 0.0f;
                actor->moveVelocity.x = 0.0f;
            }
            vfResolveKnockbackLanding(actor);
        }
        if (actor->knockbackAnimationEndFrame) {
            if (actor->knockbackAnimationEndFrame > actor->currentAnimationEndFrame && !(actor->motionFlags & 1U)) {
                actor->currentAnimationEndFrame = actor->knockbackAnimationEndFrame;
                actor->u21.mirroredAnimationFrame = actor->currentAnimationEndFrame;
            }
            actor->u10.cameraStateFlags |= 0x80U;
        }
    }
}

void vfUpdateAutoAdvanceLanding(FightingMotionWorkPrefix *actor) {
    if (!(actor->game->u.flags & 0x20U) && (actor->moveFlags & 0x80U)) {
        actor->moveFlags &= ~0x2000U;
        if (!(actor->moveFlags & 4U)) {
            if (actor->u1.position.y != actor->groundY)
                actor->u1.position.y = actor->groundY;
            actor->motion->motionCallback = vfUpdateMotionEffectors;
            actor->motion->motionCallbackUser = actor;
            if (!actor->u18.contactProfileState) {
                if (actor->hitStateFlags & 0x10U) {
                    actor->u10.cameraStateFlags |= 0x10U;
                    return;
                }
            } else {
                actor->u10.cameraStateFlags &= ~0x10U;
            }
        } else if (!(actor->moveFlags & 8U)) {
            const float nextHeight =
                actor->u1.position.y + actor->moveVelocity.y - (actor->knockbackStrength * actor->knockbackStrength) * actor->game->knockbackGravityScale;
            if (nextHeight < actor->knockbackReactionTime + actor->groundY)
                actor->moveFlags |= 0x2000U;
        }
    }
}

void vfActorUpdateState(FightingMotionWorkPrefix *actor, FightingMotionWorkPrefix *target) {
    int8_t quadrant;
    uint32_t flags;
    if ((actor->u10.cameraStateFlags & 0x10000002U) && (target->u10.cameraStateFlags & 0x100U))
        actor->hitTimeout = 5;
    if (((target->u10.cameraStateFlags & 2U) || !(target->u10.cameraStateFlags & 0x100U)) && actor->hitTimeout > 0)
        --actor->hitTimeout;
    actor->savedReactionStateFlags = actor->u10.cameraStateFlags;
    actor->retained464 = actor->currentReactionAnimation;
    quadrant = vfStageFindQuadrantForActor(actor);
    if (quadrant != (int8_t)actor->cachedQuadrant) {
        actor->previousQuadrant = actor->cachedQuadrant;
        actor->cachedQuadrant = quadrant;
    }
    flags = actor->moveFlags;
    flags &= ~0x801U;
    if (!actor->currentReactionAnimation) {
        flags |= 1U;
    } else if (actor->moveFlags & 0x80U) {
        actor->previousAnimationEndFrame = actor->currentAnimationEndFrame;
        ++actor->currentAnimationEndFrame;
        ++actor->actionPhaseFrameCounter;
        if (actor->currentAnimationEndFrame > actor->reactionAnimationEndFrame)
            flags |= 1U;
    }
    actor->moveFlags = flags;
    vfUpdateAirborneAnimationTiming(actor);
    vfPreUpdateAction(actor);
    *((uint32_t *)(&actor->nextAction)) = 0;
    UpdateVFQueuedActionLifecycle(actor);
    vfDispatchQueuedReactionEvent(actor);
    vfUpdateAnimFlagsAndEvents(actor);
    actor->moveCategory = vfGetActorMoveCategory(actor);
    vfclUpdatePairingFacing(actor);
    vfUpdateKnockbackPhysics(actor);
    actor->groundY = actor->targetGroundY = vfGetCharacterGroundHeight(actor->character, &actor->u2.cameraPosition);
    vfUpdateGroundHeightAndEnemyContacts(actor);
    vfUpdateAutoAdvanceLanding(actor);
    vfUpdateMotionTargetPointAndParams(actor);
    vfSelectCombatShadowLights(actor);
    vfUpdateCharacterVisibleDistance(actor);
    actor->forwardX = -CalculateFixedSine(((int16_t)(actor->temporaryFacingAngle)));
    actor->forwardZ = -CalculateFixedCosine(((int16_t)(actor->temporaryFacingAngle)));
}

float vfGetCharacterGroundHeight(Character *character, Vector3 *position) {
    float ground;
    const float height = position->y;
    position->y += 1.0f;
    ground = MapProbe_UpdateIntersectionStateAtPoint(position);
    position->y = height;
    if (character) {
        CharacterNodePrefix *node;
        for (node = CHAR_GetTransformNode(character)->transformLink; node; node = node->transformLink)
            ground += node->localPosition.y;
    }
    return ground;
}

void vfInitActorFromBattleSlot(VFMADataPrefix *game, uint8_t index) {
    Character *const character = game->characters[index];
    FightingMotionWorkPrefix *const actor = FGTM_GetWork(character);
    actor->slotIndex = index;
    actor->character = character;
    actor->motion = MOTN_getMOTM(character);
    actor->game = game;
    {
const VFFormationGroup *const formation = game->formations[index];
    actor->fightStyleIndex = formation->fightStyle;
    actor->triggerMask = formation->actorFlags;
    actor->soundHpFloor = formation->soundHpFloor;
    actor->groupHpFloor = formation->groupHpFloor;
    actor->requiredFighterRank = formation->requiredFighterRank;
    actor->fighterRankMin = formation->fighterRankMin;
    actor->fighterRankMax = formation->fighterRankMax;
    actor->hpTickPeriodFrames = formation->hpRegenRate;
    actor->retaineda97 = formation->hpRegenOffset;
    actor->cameraActiveTriggerFrames = formation->activeTriggerFrames;
    actor->cameraIdleTriggerFrames = formation->idleTriggerFrames;
    actor->u26.u.priorityRankByte = ((uint8_t)(formation->selectFlags));
    actor->pairedSlotIndex = formation->pairedSlotIndex;
    if (game->playerCharacter && character == game->playerCharacter) {
        actor->maximumHp = ((int16_t)(g_playerStats.defaultHealth));
        actor->currentHp = ((int16_t)(g_playerStats.defaultHealth));
    } else {
        actor->currentHp = ((int16_t)(formation->hpTotal));
        actor->maximumHp = ((int16_t)(formation->hpCurrent));
    }
    vfInitMoveParamsFromFightStyle(actor);
    if (formation->startType == -1) {
        if (game->battleType == 2)
            actor->stateFlags |= 8U;
        else if (game->battleType == 3)
            actor->stateFlags |= 4U;
    } else if (formation->startType == 2) {
        actor->stateFlags |= 8U;
    } else if (formation->startType == 1) {
        actor->stateFlags |= 4U;
    }
    if (game->battleType == 2 || game->battleType == 3 || (game->battleType == 1 && !(game->formations[((int8_t)(actor->slotIndex))]->selectFlags & 0x80U)))
        actor->stateFlags |= 2U;
    vfActorUpdateState(actor, actor->target);
    actor->moveFlags |= 0x10000080U;

}
}

void vfResetActorReactionStateForContact(VFMADataPrefix *game, uint8_t index) {
    vfInitActorFromBattleSlot(game, index);
    vfResetActorReactionQueue(game->actors[index]);
    vfResetActorCombatRuntimeState(game, index);
    if (game->playerCharacter && game->characters[index] == game->playerCharacter)
        game->playerSlot = ((int8_t)(index));
}

int32_t vfGetGuardLevelDifference(FightingMotionWorkPrefix *actor) {
    return actor->guardLevel - actor->target->guardLevel;
}

void vfSelectDefaultReactionAndGuardAnims(FightingMotionWorkPrefix *actor) {
    const uint16_t *offsets;
    if (actor->game->battleType == 2 && actor->contactPoints[actor->targetSlotIndex] < 4.0f) {
        actor->defaultReactionAnimationId = 1327;
        actor->defaultGuardAnimationId = 1325;
        actor->defaultStanceAnimationId = 1326;
        return;
    }

    {
constexpr uint16_t standard[3] = {0x126, 0x128, 0x12a};
    constexpr uint16_t distant[3] = {0x12c, 0x12e, 0x130};
    constexpr uint16_t lowHp[3] = {0x142, 0x128, 0x12a};
    constexpr uint16_t base[3] = {0, 0x10, 0x14};
    if (actor->slotIndex == ((uint8_t)(actor->game->playerSlot)) && ((int8_t)(vfGetGuardLevelDifference(actor))) > 0) {
        if (actor->currentHp < actor->maximumHp / 2)
            offsets = lowHp;
        else if (actor->contactPoints[actor->targetSlotIndex] < 4.0f)
            offsets = standard;
        else
            offsets = distant;
    } else if ((actor->fightStyleIndex == 0x1b && actor->slot->currentHpRegenerationPhase > 1) ||
        ((actor->fightStyleIndex == 0x1c || actor->fightStyleIndex == 0x1d) && actor->slot->currentHpRegenerationPhase > 2)) {
        offsets = lowHp;
    } else {
        offsets = base;
    }
    actor->defaultReactionAnimationId = ((int16_t)(ReadStyleU16(actor->animationTable + offsets[0])));
    actor->defaultGuardAnimationId = ((int16_t)(ReadStyleU16(actor->animationTable + offsets[1])));
    actor->defaultStanceAnimationId = ((int16_t)(ReadStyleU16(actor->animationTable + offsets[2])));

}
}

void vfUpdateGuardLevel(VFMADataPrefix *game, uint8_t index) {
    FightingMotionWorkPrefix *const actor = game->actors[index];
    VFSlotRuntimeState *const slot = game->slotRuntime[index];
    if (!actor || !slot)
        return;
    slot->slotIndex = index;
    slot->actor = actor;
    slot->word76 = 0;
    slot->word5c = 0;
    slot->word8a = 0;
    slot->word60 = 0;
    slot->word78 = 0;
    slot->word7e = 0;
    slot->word80 = 0;
    slot->word82 = 0;
    slot->word84 = 0;
    slot->word9c = 0;
    slot->word9e = 0;
    slot->updateFrames = 0;
    slot->word8e = 0;
    slot->byteb3 = 0;
    slot->bytec1 = 0;
    slot->bytec2 = 0;
    slot->worda0 = 0;
    slot->worda2 = 0;
    slot->worda4 = 0;
    slot->field18 = 0;
    slot->field19 = 0;
    slot->word1a = 0;
    slot->byteb1 = 0;
    slot->currentUpdateIndex = 0;
    slot->previousUpdateIndex = 0;
    slot->bytebb = 0;
    slot->bytebc = 0;
    slot->bytebd = 0;
    slot->word6c = 0;
    slot->word90 = 0;
    slot->bytebf = 0;
    slot->bytec0 = 0;
    slot->byte2a = 0;
    slot->byte2b = 0;
    slot->bytea8 = 0x7f;
    slot->byteaa = 0x7f;
    slot->byteac = 0x7f;
    slot->aiFlags = 1;
    {
const SHEN_BYTE *const style = actor->aiProfile;
    slot->assistWindowCurrent = ReadStyleFixed16(style + 4);
    slot->assistWindowGuard = ReadStyleFixed16(style + 8);
    slot->assistAngleLimit = ReadStyleU16(style + 0xc);
    slot->word42 = ReadStyleU16(style + 0xe);
    slot->specialTimerInitial = ReadStyleU16(style + 0x10);
    slot->phaseArgumentInitial = ((int8_t)(style[0x12]));
    actor->guardLevel = ((int8_t)(style[0x13]));
    slot->currentHpRegenerationPhase = actor->fightStyleIndex >= 0x1b && actor->fightStyleIndex <= 0x1d ? 0 : -1;
    if (game->battleType == 1) {
        if (index == ((uint8_t)(game->playerSlot)) || actor->fightStyleIndex == 0x14)
            actor->guardLevel = 50;
    } else if (game->battleType == 2) {
        actor->guardLevel = 1;
    }
    if (((uint8_t)(style[0x15])) & 1U)
        actor->moveFlags |= 0x40000U;

}
}

void vfHandleImpactSfxAndDefeat(FightingMotionWorkPrefix *actor, int16_t damage) {
    uint32_t flags;
    int16_t floor;
    if (!damage)
        return;
    {
FightingMotionWorkPrefix *const attacker =
        (actor->u10.cameraStateFlags & 0x80000U) || (actor->motionFlags & 0x800U) ? actor->u.secondActor : actor->damageSource;
    VFMADataPrefix *const game = actor->game;
    if (game->playerCharacter) {
        if (actor->character == game->playerCharacter) {
            damage = ((int16_t)(((int32_t)((1.0f - game->playerAssistScale) * damage))));
            if (damage < 1)
                damage = 1;
        }
        if (attacker->character == game->playerCharacter)
            damage = ((int16_t)(((int32_t)((game->playerReactionCameraScale + 1.0f) * damage))));
    }
    flags = actor->triggerMask;
    if ((flags & 0x10000U) || ((flags & 0x80000U) && damage >= actor->currentHp && ((int8_t)(actor->fighterIdAlt)) != actor->requiredFighterRank))
        return;
    floor = flags & 0x20000U ? ((int16_t)(actor->groupHpFloor)) : 0;
    if (floor < actor->currentHp) {
        actor->currentHp = ((int16_t)(actor->currentHp - damage));
        if (actor->currentHp < floor)
            actor->currentHp = floor;
        if (actor->currentHp == floor) {
            if (actor->character == game->playerCharacter || actor->game->state != 3)
                shenExecuteAICACommand(0xc77abU, 0, 0);
            else
                ++g_vfHitObjectHandled;
            ++attacker->knockoutCount;
            if (game->reactionTypeIndex == 1) {
                if (!attacker->fightStyleIndex) {
                    uint8_t index;
                    if (!(attacker->knockoutCount % 15)) {
                        vfMaybeAssignVoice(game, 10);
                        vfMaybeAssignVoice(game, 14);
                    }
                    for (index = 0; index < 4; ++index) {
                        if (!game->characters[index] || game->actors[index]->fightStyleIndex != 29)
                            continue;
                        {
FightingMotionWorkPrefix *const other = game->actors[index];
                        if (actor->contactPoints[index] < 5.0f && other->slot->currentHpRegenerationPhase == 3)
                            vfMaybeAssignVoice(game, 22);
                        if (((uint8_t)(other->knockoutCount + 10U)) < attacker->knockoutCount)
                            vfMaybeAssignVoice(game, 3);
                    
}
}
                } else if (attacker->fightStyleIndex == 29 && !(attacker->knockoutCount % 5)) {
                    vfMaybeAssignVoice(game, 0);
                    vfMaybeAssignVoice(game, 2);
                }
            }
        }
    }
    if (actor->currentHp && (flags & 1U) && actor->currentHp <= actor->soundHpFloor)
        actor->triggerState |= 1U;

}
}

void vfUpdatePoseWithSfx(FightingMotionWorkPrefix *actor) {
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(actor->character));
    vfActorUpdateState(actor, actor->target);
    if ((actor->triggerMask & 0x40000U) && (((uint8_t)(actor->hpTickPeriodFrames)) < 2 || !(actor->game->frameCount % ((uint8_t)(actor->hpTickPeriodFrames)))))
        vfHandleImpactSfxAndDefeat(actor, 1);
    if (!(actor->moveFlags & 0x20U)) {
        if (actor->currentHp >= actor->maximumHp)
            actor->hpRegenerationFrames = 0;
        if (actor->hpRegenerationFrames > 32 && actor->currentHp) {
            const uint8_t interval = actor->fightStyleIndex ? 8U : ((uint8_t)(6U - g_playerStats.vfHpRegenerationProfile));
            if (!(actor->hpRegenerationFrames % interval))
                ++actor->currentHp;
        }
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vf_setup_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/initialization_dc.h"
#include <string.h>

void vfUpdateHitFacingAndKnockback(FightingMotionWork *actor);
uint32_t vfUpdateContactSlotsAndGroundFlags(FightingMotionWork *self);
void vfActorUpdateState_FightingMotionWork_FightingMotionWork(FightingMotionWork *actor, FightingMotionWork *target);
void vfResetActorCombatRuntimeState(VFMAData *game, uint8_t index);

void vfInitMoveParamsFromFightStyle(FightingMotionWork *actor);
void vfUpdateContactAndDefaultReaction(FightingMotionWork *actor);
void vfSyncMoveFlagFromMotionFlags(FightingMotionWork *actor);

void vfResetActorReactionQueue(FightingMotionWork *actor) {
    actor->u4.midFrameQueuedReactionAction = 0;
    actor->u5.endFrameQueuedReactionAction = 0;
    actor->activeContactCount = 0;
    actor->moveFlags |= 0x4000000U;
    actor->reactionStateFlags = 0;
    actor->reactionResumeProgramCounter = nullptr;
    actor->rootReactionVmProgramCounter = nullptr;
    actor->otherPriorityFlags = 0;
    actor->delayedReactionTimer = 0;
    actor->delayedReactionFramesRemaining = 0;
    actor->delayedReactionStateActive = 0;
    actor->inputAliasMaskA = 0;
    actor->inputAliasMaskB = 0;
    actor->reactionRingHead = 1;
    actor->reactionRingTail = 1;
    actor->inputHistory[0].mask = actor->inputFlags;
    actor->inputHistory[0].sectorMask = actor->inputFlags;
    actor->inputHistory[0].directionMask = actor->inputFlags;
    actor->u9.u.stopSlotIndex = ((uint8_t)(actor->reactionRingTail));
    actor->u9.u.priorityIndex = actor->reactionRingTail;
    actor->reactionSlotCurrent = ((uint8_t)(actor->reactionRingTail));
}

void vfInitActorFromBattleSlot(VFMAData *game, uint8_t index) {
    const VFFormationGroup *formation;
    Character *const character = game->characters[index];
    FightingMotionWork *const actor = game->actors[index];
    actor->slotIndex = index;
    actor->character = character;
    actor->motion = MOTN_getMOTM(character);
    actor->game = game;
    formation = game->battleMeta.waves[index];
    actor->fightStyleIndex = formation->fightStyle;
    actor->triggerMask = formation->actorFlags;
    actor->soundHpFloor = formation->soundHpFloor;
    actor->groupHpFloor = formation->groupHpFloor;
    actor->requiredFighterRank = formation->requiredFighterRank;
    actor->fighterRankMin = formation->fighterRankMin;
    actor->fighterRankMax = formation->fighterRankMax;
    actor->hpTickPeriodFrames = formation->hpRegenRate;
    actor->cameraActiveTriggerFrames = formation->activeTriggerFrames;
    actor->cameraIdleTriggerFrames = formation->idleTriggerFrames;
    actor->u10.u.priorityRank = ((uint8_t)(formation->selectFlags));
    actor->pairedSlotIndex = ((int8_t)(formation->pairedSlotIndex));
    if (game->playerCharacter && character == game->playerCharacter) {
        actor->maximumHp = ((int16_t)(g_playerStats.defaultHealth));
        actor->currentHp = ((int16_t)(g_playerStats.defaultHealth));
    } else {
        actor->currentHp = ((int16_t)(formation->hpTotal));
        actor->maximumHp = ((int16_t)(formation->hpCurrent));
    }
    vfInitMoveParamsFromFightStyle(actor);
    if (formation->startType == -1)
        actor->stateFlags |= game->battleType == 2 ? 8U : 4U;
    else if (formation->startType == 2)
        actor->stateFlags |= 8U;
    else if (formation->startType == 1)
        actor->stateFlags |= 4U;
    if (game->battleType == 2 || game->battleType == 3 ||
        ((game->battleType == 1 || game->battleType == 5) && !(game->battleMeta.waves[actor->slotIndex]->selectFlags & 0x80U)))
        actor->stateFlags |= 2U;
    vfActorUpdateState_FightingMotionWork_FightingMotionWork(actor, actor->u1.target);
    actor->moveFlags |= 0x10000080U;
}

void vfInitMoveParamsFromFightStyle(FightingMotionWork *actor) {
    MotionInformationWork *motion;
    const SHEN_BYTE *style;
    float rate;
    uint8_t i;
    actor->stateFlags = 0;
    actor->moveFlags = 0;
    motion = MOTN_getMOTM(actor->character);
    motion->playbackRate = 1.0f;
    rate = motion->playbackRate * 0.9f;
    if (GetVideoMode() == 'P')
        rate *= 1.1999999f;
    if (0.5f > rate)
        rate = 0.5f;
    else if (rate > 1.5f)
        rate = 1.5f;
    motion->playbackRate = rate;
    actor->scale = rate;
    actor->inverseScale = 1.0f / rate;
    actor->timeScale = rate * actor->game->knockbackAmount;
    actor->knockbackStrength = actor->timeScale;
    actor->animationScale = 1.0f / actor->knockbackStrength;
    actor->knockbackAcceleration = 0.0f;
    style = ((const SHEN_BYTE *)(g_pFightStage->styles[actor->fightStyleIndex]));
    if (!style)
        style = ((const SHEN_BYTE *)(g_pFightStage->styles[0]));
    motion->motionFlags |= 0x4000U;
    actor->reactionScriptBase = style + ((((int32_t)((int16_t)((((const int8_t *)style)[4] << 8) | style[5]))) << 16) |
        ((uint16_t)((((const int8_t *)style)[6] << 8) | style[7])));
    actor->aiInputSequences = style + ((((int32_t)((int16_t)((((const int8_t *)style)[8] << 8) | style[9]))) << 16) |
        ((uint16_t)((((const int8_t *)style)[10] << 8) | style[11])));
    actor->aiProfile = style + ((((int32_t)((int16_t)((((const int8_t *)style)[12] << 8) | style[13]))) << 16) |
        ((uint16_t)((((const int8_t *)style)[14] << 8) | style[15])));
    actor->contactProfile = style + ((((int32_t)((int16_t)((((const int8_t *)style)[16] << 8) | style[17]))) << 16) |
        ((uint16_t)((((const int8_t *)style)[18] << 8) | style[19])));
    actor->animationTable = style + ((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[0] << 8) | actor->contactProfile[1]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[2] << 8) | actor->contactProfile[3])));
    actor->aiCommandTable = style + ((((int32_t)((int16_t)((((const int8_t *)actor->aiProfile)[0] << 8) | actor->aiProfile[1]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->aiProfile)[2] << 8) | actor->aiProfile[3])));
    actor->knockbackBaseParameter = ((float)(((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[24] << 8) | actor->contactProfile[25]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[26] << 8) | actor->contactProfile[27]))))) / 65536.0f;
    actor->contactRangeFrontMin = ((float)(((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[4] << 8) | actor->contactProfile[5]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[6] << 8) | actor->contactProfile[7]))))) / 65536.0f;
    actor->contactRangeFrontMax = ((float)(((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[8] << 8) | actor->contactProfile[9]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[10] << 8) | actor->contactProfile[11]))))) / 65536.0f;
    actor->contactRangeSideMin = ((float)(((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[12] << 8) | actor->contactProfile[13]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[14] << 8) | actor->contactProfile[15]))))) / 65536.0f;
    actor->contactRangeSideMax = ((float)(((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[16] << 8) | actor->contactProfile[17]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[18] << 8) | actor->contactProfile[19]))))) / 65536.0f;
    actor->contactRangeBackMin = ((float)(((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[20] << 8) | actor->contactProfile[21]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[22] << 8) | actor->contactProfile[23]))))) / 65536.0f;
    actor->followupKnockbackAccelerationScale =
        ((float)(((((int32_t)((int16_t)((((const int8_t *)actor->contactProfile)[28] << 8) | actor->contactProfile[29]))) << 16) |
        ((uint16_t)((((const int8_t *)actor->contactProfile)[30] << 8) | actor->contactProfile[31]))))) / 65536.0f;
    actor->facingAngle = ((uint16_t)(charaGetWorldYaw(actor->character)));
    actor->facingYaw = actor->temporaryFacingAngle = actor->facingAngle;
    actor->u2.collisionCandidatePosition.y += 1.0f;
    actor->previousContactPosition.x = actor->u2.collisionCandidatePosition.x;
    actor->previousContactPosition.y = actor->u2.collisionCandidatePosition.y;
    actor->previousContactPosition.z = actor->u2.collisionCandidatePosition.z;
    actor->headGroundDelta = 0.0f;
    actor->moveVelocity.z = 0.0f;
    actor->moveVelocity.y = 0.0f;
    actor->moveVelocity.x = 0.0f;
    actor->moveDelta.z = 0.0f;
    actor->moveDelta.y = 0.0f;
    actor->moveDelta.x = 0.0f;
    actor->relativeMoveDelta.z = 0.0f;
    actor->relativeMoveDelta.y = 0.0f;
    actor->relativeMoveDelta.x = 0.0f;
    actor->knockbackSlideZ = 0.0f;
    actor->knockbackAccelerationBias = 0.0f;
    actor->knockbackSlideX = 0.0f;
    *((uint32_t *)(&actor->action)) = 0;
    *((uint32_t *)(&actor->nextAction)) = 0;
    *((uint32_t *)(&actor->deferredPairAction)) = 0;
    *((uint32_t *)(&actor->queuedAction)) = 0;
    actor->hitStateFlags2 = 0;
    actor->hitFlags = 0;
    actor->motionFlags = 0;
    actor->hitStateFlags = 0;
    actor->savedReactionStateFlags = 0;
    actor->temporaryHitFlags = 0;
    actor->temporaryHitStateFlags = 0;
    actor->reactionTimer = 0.0f;
    actor->contactActionMask = 0;
    actor->rootReactionModeFlags = 0;
    actor->scheduledReactionYaw = 0;
    actor->u18.contactProfileState = 0;
    actor->u7.field3cc = 0;
    actor->u8.field3d2 = 0;
    actor->currentReactionAnimation = 0;
    actor->currentAnimationEndFrame = 0;
    actor->queuedReactionEvent = 0;
    actor->hitParameter = 0;
    actor->hitStateHoldTimer = 0;
    actor->inputFlags = 0;
    actor->latchedPairContactPriority = 0;
    actor->counterReactionFlags = 0;
    actor->pairContactPriority = 0;
    actor->u3.u.pairFollowupActionWord = 0;
    actor->u3.u.pairActionTriggerFrame = 0;
    actor->hitTimeout = 0;
    actor->hitStunFrames = 0;
    actor->guardImpactAccum = 0;
    actor->minimumGroundY = 0.0f;
    actor->predictedGroundLanding = 0.0f;
    actor->targetGroundY = 0.0f;
    actor->groundY = actor->position.y;
    actor->contactDecisionMask = 0;
    actor->u4.midFrameQueuedReactionAction = 0;
    actor->u5.endFrameQueuedReactionAction = 0;
    actor->fighterIdAlt2 = 80;
    actor->fighterIdAlt = 80;
    actor->fighterRankId = 80;
    actor->fighterIdAlt3 = 0xff;
    actor->triggerState = 0;
    actor->stageHitObjectIndex = -1;
    actor->followupState = 0;
    actor->forcedTurnState = 0;
    actor->u11.field96c = 0;
    actor->u12.field970 = 0.0f;
    actor->cachedQuadrant = actor->previousQuadrant =
        vfStageResolveQuadrantForPointXZ(actor->u2.collisionCandidatePosition.x, actor->u2.collisionCandidatePosition.z, 0xff);
    actor->facingQuadrantStep = -1;
    actor->cameraActiveCounterFrames = 0;
    actor->cameraIdleCounterFrames = 0;
    actor->knockoutCount = 0;
    for (i = 0; i < 7; ++i)
        actor->effectorHeightBlend[i] = -10000.0f;
    vfUpdateContactAndDefaultReaction(actor);
    vfSyncMoveFlagFromMotionFlags(actor);
    actor->moveFlags |= 0x40000000U;
}

void vfSyncMoveFlagFromMotionFlags(FightingMotionWork *actor) {
    if (actor->motion->motionFlags & 0x20000U)
        actor->moveFlags |= 0x40U;
}

#endif
