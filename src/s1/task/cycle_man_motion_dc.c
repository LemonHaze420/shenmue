#include "common/types_dc.h"
#include "shenmue_dc.h"

#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/task/time_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

uint32_t RestoreTimedPath(MobjCycle *cycle, const uint32_t *command, int32_t time, int32_t *commandState) {
    float speed;
    int32_t elapsed;
    float remaining;
    int32_t segmentCount;
    int32_t segment;
    float deltaX;
    float deltaZ;
    int32_t overshoot;
    const Vector3 * points;

    cycle->activeAnimationId = ((int32_t)(command[1]));
    cycle->motionRate = u32AsFloat((uint32_t)(command[4]));
    cycle->baseMoveSpeed = cycle->motionRate;
    cycle->animMoveSpeedScale = kCycleBaseMoveScale;
    cycle->pathPointCount = ((int16_t)(((uint16_t)(command[2]))));
    cycle->motionBlendFrames = 5;
    speed = cycle->animMoveSpeedScale * cycle->baseMoveSpeed;
    speed *= g_cycleTimeMultiplier / 0.5f;
    elapsed = ((int32_t)(((uint32_t)(time)) - ((uint32_t)(*commandState))));
    remaining = ((float)(elapsed)) * speed / g_cycleTimeMultiplier;
    segmentCount = ((int32_t)(command[2] - 1U));
    points = ((const Vector3 *)(command[3]));
    if (segmentCount < 1) {
        cycle->position = points[segmentCount];
        return 1;
    }
    segment = 0;

    if (remaining > 0.0f) {
        do {
            float deltaY;
            deltaX = points[1].x - points[0].x;
            deltaY = points[1].y - points[0].y;
            deltaZ = points[1].z - points[0].z;
            ++segment;
            remaining -= SHEN_SQRT(SHEN_FMA(deltaZ, deltaZ, SHEN_FMA(deltaX, deltaX, deltaY * deltaY)));
        } while (segment < segmentCount && remaining > 0.0f);
    }
    cycle->position = points[1];
    cycle->desiredPathYaw = Shenmue_Atan2DirectFixed(deltaX, deltaZ);
    if (segment < segmentCount) {
        cycle->pathSegmentDistance = 0.0f;
        cycle->pathPointIndex = ((int16_t)(((uint16_t)(((uint32_t)(segment)) + 1U))));
        cycle->pathPoints = ((Vector3 *)(points));
        return 0;
    }
    cycle->activeAnimationId = cycle->moveConfig->selectedMotionToken;
    overshoot = ((int32_t)(g_cycleTimeMultiplier * remaining / speed));
    *commandState = ((int32_t)(((uint32_t)(time)) - ((uint32_t)(overshoot))));
    return 1;
}

void HoldForConversation(MobjCycle *cycle) {
    Vector3 position;
    float offsetZ;
    float offsetX;
    Character *const character = cycle->object;
    MotionInformationPrefix *const motion = cycle->motion;
    if (!character || !motion)
        return;

    if (MOTI_IsAnimationComplete(motion)) {
        CHAR_GetPosition(character, &position);
        cycle->groundTransformState[0] = ((uint32_t)floatAsU32(cycle->position.x - position.x));
        cycle->groundTransformState[1] = ((uint32_t)floatAsU32(cycle->position.z - position.z));
    }
    if (u32AsFloat((uint32_t)(cycle->groundTransformState[0])) == 0.0f && u32AsFloat((uint32_t)(cycle->groundTransformState[1])) == 0.0f)
        return;
    offsetZ = u32AsFloat((uint32_t)(cycle->groundTransformState[1]));
    offsetX = u32AsFloat((uint32_t)(cycle->groundTransformState[0]));
    CHAR_GetPosition(character, &position);
    if (offsetX > kCycleConversationPositionStep) {
        cycle->groundTransformState[0] = ((uint32_t)floatAsU32(u32AsFloat((uint32_t)(cycle->groundTransformState[0])) - kCycleConversationPositionStep));
        position.x += kCycleConversationPositionStep;
    } else if (offsetX < -kCycleConversationPositionStep) {
        cycle->groundTransformState[0] = ((uint32_t)floatAsU32(u32AsFloat((uint32_t)(cycle->groundTransformState[0])) + kCycleConversationPositionStep));
        position.x -= kCycleConversationPositionStep;
    } else {
        position.x -= offsetX;
        cycle->groundTransformState[0] = 0;
    }
    if (offsetZ > kCycleConversationPositionStep) {
        cycle->groundTransformState[1] = ((uint32_t)floatAsU32(u32AsFloat((uint32_t)(cycle->groundTransformState[1])) - kCycleConversationPositionStep));
        position.z += kCycleConversationPositionStep;
    } else if (offsetZ < -kCycleConversationPositionStep) {
        cycle->groundTransformState[1] = ((uint32_t)floatAsU32(u32AsFloat((uint32_t)(cycle->groundTransformState[1])) + kCycleConversationPositionStep));
        position.z -= kCycleConversationPositionStep;
    } else {
        position.z -= offsetZ;
        cycle->groundTransformState[1] = 0;
    }
    CHAR_SetWorldPosition(character, &position);
}

uint32_t TickTimedPath(MobjCycle *cycle, int32_t unused) {
    float step;
    float distance;
    if (!cycle->currentOpcode || ((int32_t)(cycle->currentOpcode)) >= 32)
        return 0;
    cycle->baseMoveSpeed = cycle->motionRate;
    step = cycle->animMoveSpeedScale * cycle->motionRate;
    distance = cycle->pathSegmentDistance;
    if (distance > step) {
        cycle->pathSegmentDistance -= step;
        cycle->position.x -= step * cycle->pathDirection.x;
        cycle->position.y -= step * cycle->pathDirection.y;
        cycle->position.z -= step * cycle->pathDirection.z;
    } else {
    const Vector3 * target;

        cycle->position = cycle->pathPoints[((uint16_t)(cycle->pathPointIndex))];
        cycle->pathPointIndex = ((int16_t)(((uint16_t)(((uint16_t)(cycle->pathPointIndex)) + 1U))));
        step -= distance;
        if (((uint16_t)(cycle->pathPointIndex)) >= ((uint16_t)(cycle->pathPointCount))) {
            cycle->pathSegmentDistance = 0.0f;
            cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
            return 0;
        }
        target = cycle->pathPoints + ((uint16_t)(cycle->pathPointIndex));
        cycle->pathDirection.x = cycle->position.x - target->x;
        cycle->pathDirection.y = cycle->position.y - target->y;
        cycle->pathDirection.z = cycle->position.z - target->z;
        cycle->pathSegmentDistance = Vector3_NormalizeInPlace(&(cycle->pathDirection)) - step;
        cycle->desiredPathYaw = Shenmue_Atan2DirectFixed(cycle->pathDirection.x, cycle->pathDirection.z);
    }
    return 1;
}

void FinishTransitionMotion(MobjCycle *cycle, int32_t active) {
    uint16_t yaw;
    Character * character;
    const int32_t * motionTokens;

    if (active && !MOTI_IsAnimationComplete(cycle->motion))
        return;
    cycle->currentOpcode = cycle->u6.transitionReturnOpcode;
    yaw = ((uint16_t)(cycle->desiredPathYaw)) + ((uint16_t)(cycle->u7.transitionYawDelta));
    cycle->desiredPathYaw = ((int16_t)(yaw));
    cycle->activeAnimationId = cycle->u8.transitionReturnAnimation;
    {
MotionInformationPrefix *const motion = cycle->motion;
    if (!motion)
        return;
    character = cycle->object;
    motion->pendingTurnYaw = 0;
    motion->motionFlags &= ~0x80U;
    if (!active || !character)
        return;
    CHAR_GetPosition(character, &cycle->position);
    CHAR_SetWorldYaw(character, cycle->desiredPathYaw);
    if (MOTI_GetCurrentAnimationId(motion) == cycle->activeAnimationId)
        return;
    motion->blendMode = 1;
    MOTI_SetPendingAnimation(motion, ((uint16_t)(cycle->activeAnimationId)));
    motion->blendFrameCount = 8;
    MOTI_SetPlaybackRate(motion, 1.0f);
    motionTokens = ((const int32_t *)(cycle->moveConfig + 1));
    if (cycle->activeAnimationId == motionTokens[1])
        motion->startFrame = 8.0f;

}
}

float CalculateCycleMotionSpeed(MotionInformationPrefix *motion, uint16_t animation) {
    int32_t frameCount;
    int32_t endMarker;
    int32_t frames;
    float duration;
    Vector3 position;
    if (!motion)
        return kCycleBaseMoveScale;
    frameCount = MOTN_GetFrameCountFromAnimId(animation);
    endMarker = motnGetRootMotionEndMarker(animation);
    frames = ((int32_t)(((uint32_t)(frameCount)) - ((uint32_t)(endMarker))));
    duration = ((float)(frames));

    MOTN_ReadRootPositionAtFrame_Vector3Ptr(animation, motion->basePoseTemplateIndex, duration, &position);
    return -(position.z / duration);
}

uint32_t TickPositionApproach(MobjCycle *cycle) {
    Vector3 direction;
     float speed;
     float distance;
    uint32_t result;
    Character * character;

    direction = Vector3_Subtract(cycle->pathDirection, cycle->position);
    speed = cycle->animMoveSpeedScale;
    distance = Vector3_NormalizeInPlace(&(direction));

    if (distance > speed) {
        float stepZ;
        const uint32_t yaw = ((uint32_t)(cycle->desiredPathYaw));
        float stepX = (direction.x - CalculateFixedSine(yaw)) / 2.0f;
        const float cosine = CalculateFixedCosine(yaw);
        stepX *= speed;
        stepZ = (direction.z - cosine) / 2.0f;
        stepZ *= speed;
        cycle->desiredPathYaw = Shenmue_Atan2DirectFixed(-stepX, -stepZ);
        cycle->position.x += stepX;
        cycle->position.y = SHEN_FMA(speed, direction.y, cycle->position.y);
        cycle->position.z += stepZ;
        result = 1;
    } else {
        cycle->position = cycle->pathDirection;
        cycle->desiredPathYaw = cycle->u2.targetYaw;
        cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
        result = 0;
    }
    character = cycle->object;
    if (character) {
        InitializePathSegment(cycle, &g_cyclePlayerPosition);
        CHAR_SetWorldPosition(character, &cycle->position);
        CHAR_SetWorldYaw(character, cycle->desiredPathYaw);
    }
    return result;
}

uint32_t BeginPositionApproach(MobjCycle *cycle, const uint32_t *command, float snapDistance) {
    Vector3 direction;
    MobjMoveConfigPrefix * moveConfig;
    const int32_t * motionTokens;

    if (command) {
        cycle->pathDirection.x = u32AsFloat((uint32_t)(command[1]));
        cycle->pathDirection.y = u32AsFloat((uint32_t)(command[2]));
        cycle->pathDirection.z = u32AsFloat((uint32_t)(command[3]));
        cycle->u2.targetYaw = ((int32_t)(command[4]));
    }
    moveConfig = cycle->moveConfig;
    direction = Vector3_Subtract(cycle->pathDirection, cycle->position);
    if (Vector3_NormalizeInPlace(&(direction)) > snapDistance) {
    Character * character;

        cycle->position = cycle->pathDirection;
        cycle->desiredPathYaw = cycle->u2.targetYaw;
        cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
        character = cycle->object;
        if (character) {
            CHAR_SetWorldPosition(character, &cycle->position);
            CHAR_SetWorldYaw(character, cycle->desiredPathYaw);
        }
        return 0;
    }
    motionTokens = ((const int32_t *)(moveConfig + 1));
    BeginActiveAnimation(cycle, motionTokens[1]);
    cycle->animMoveSpeedScale = kCycleBaseMoveScale;
    return TickPositionApproach(cycle);
}

float CalculateCyclePointDistance(const Vector3 *first, const Vector3 *second) {
    Vector3 direction;
    direction = Vector3_Subtract(*first, *second);
    return Vector3_NormalizeInPlace(&(direction));
}

void InitializePathSegment(MobjCycle *cycle, const Vector3 *target) {
    MobjEntry *entry;
    const shen_name identifier = cycle->moveConfig->identifier;
    float x = cycle->position.x;
    const float y = cycle->position.y;
    float z = cycle->position.z;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        Vector3 direction;
        MobjCycle *const peer = entry->cycle;
        if (peer->moveConfig->identifier == identifier || peer->u3.linkedCycle == cycle)
            continue;
        {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = peer->position.x - x;
    initialValue0.y = peer->position.y - y;
    initialValue0.z = peer->position.z - z;
    direction = initialValue0;
}
        if (kCyclePeerSpacing > Vector3_NormalizeInPlace(&(direction))) {
            const float offsetX = direction.x * kCyclePeerSpacing;
            const float offsetZ = direction.z * kCyclePeerSpacing;
            x = peer->position.x - offsetX;
            z = peer->position.z - offsetZ;
        }
    }
    {
Vector3 direction = {0};
    direction.x = target->x - x;
    direction.y = target->y - y;
    direction.z = target->z - z;
    if (kCyclePlayerSpacing > Vector3_NormalizeInPlace(&(direction))) {
        const float offsetX = direction.x * kCyclePlayerSpacing;
        const float offsetZ = direction.z * kCyclePlayerSpacing;
        x = target->x - offsetX;
        z = target->z - offsetZ;
    }
    cycle->position.x = x;
    cycle->position.z = z;

}
}

int32_t ClassifySegmentRadius(const Vector3 *first, const Vector3 *second, const Vector3 *point, float radius) {
    float segmentX;
    float segmentZ;
    float segmentDistanceSquared;
    uint16_t firstYaw;
    uint16_t segmentYaw;
    int16_t angle;
    float sine;
    float perpendicularDistanceSquared;
    const float radiusSquared = radius * radius;
    const float firstZ = first->z - point->z;
    const float firstX = first->x - point->x;
    const float firstDistanceSquared = SHEN_FMA(firstX, firstX, firstZ * firstZ);
    const float secondX = second->x - point->x;
    const float secondZ = second->z - point->z;
    const float secondDistanceSquared = SHEN_FMA(secondX, secondX, secondZ * secondZ);
    if (radiusSquared > firstDistanceSquared && radiusSquared > secondDistanceSquared)
        return 1;
    segmentX = first->x - second->x;
    segmentZ = first->z - second->z;
    segmentDistanceSquared = SHEN_FMA(segmentX, segmentX, segmentZ * segmentZ);
    if (radiusSquared > firstDistanceSquared) {
        if (firstDistanceSquared > segmentDistanceSquared)
            return 2;
    } else if (radiusSquared > secondDistanceSquared) {
        return 3;
    }
    firstYaw = Shenmue_Atan2DirectFixed(firstX, firstZ);
    segmentYaw = Shenmue_Atan2DirectFixed(segmentX, segmentZ);
    angle = ((int16_t)(((uint16_t)(firstYaw - segmentYaw))));
    if (angle > 0x4000 || angle < -0x4000)
        return 0;
    sine = SinFixed(angle);
    perpendicularDistanceSquared = segmentDistanceSquared * sine;
    perpendicularDistanceSquared *= sine;
    if (perpendicularDistanceSquared > radiusSquared || firstDistanceSquared > segmentDistanceSquared)
        return 0;
    return 3;
}

#if SHENMUE_IS_DEMO
int32_t CYCLE_ReturnOne_11(void) {
    return 1;
}
#endif

uint32_t BeginTurnMotion(MobjCycle *cycle, int32_t yaw) {
    int16_t currentYaw;
    uint32_t difference;
    int32_t delta;
    int32_t offset;
    int32_t animation;
    int32_t residual;
    MotionInformationPrefix *const motion = cycle->motion;
    const int32_t * motionTokens;

    if (!cycle->object && !motion)
        return 0;
    currentYaw = ((int16_t)(((uint16_t)(cycle->desiredPathYaw))));
    difference = ((uint32_t)(yaw)) - ((uint32_t)(currentYaw));
    delta = ((int16_t)(((uint16_t)(difference))));
    if (delta < kCycleTurnYawLimits[0] && delta > -kCycleTurnYawLimits[0])
        return 0;
    motionTokens = ((const int32_t *)(cycle->moveConfig + 1));

    if (delta < kCycleTurnYawLimits[1] && delta > -kCycleTurnYawLimits[1]) {
        offset = delta >= 0 ? -0x2000 : 0x2000;
        animation = motionTokens[4];
    } else if (yaw < kCycleTurnYawLimits[2] && delta > -kCycleTurnYawLimits[2]) {
        offset = delta >= 0 ? -0x4000 : 0x4000;
        animation = motionTokens[5];
    } else if (delta < kCycleTurnYawLimits[3] && delta > -kCycleTurnYawLimits[3]) {
        offset = delta >= 0 ? -0x6000 : 0x6000;
        animation = motionTokens[6];
    } else {
        offset = -0x8000;
        animation = motionTokens[7];
    }
    residual = ((int16_t)(((uint16_t)(difference + ((uint32_t)(offset))))));
    if (delta < 0) {
        motion->motionFlags |= 0x80U;
        motion->trackedNodeIndex = 7;
    } else {
        motion->trackedNodeIndex = 6;
    }
    MOTM_SetBudgeted(cycle->object, 1);
    MOTI_SetPendingAnimation(motion, ((uint16_t)(animation)));
    cycle->u6.transitionReturnOpcode = cycle->currentOpcode;
    cycle->u7.transitionYawDelta = delta;
    cycle->u8.transitionReturnAnimation = cycle->activeAnimationId;
    cycle->currentOpcode = 30;
    cycle->activeAnimationId = animation;
    motion->blendMode = 1;
    motion->blendFrameCount = 10;
    MOTI_SetPlaybackRate(motion, 0.5f);
    motion->pendingTurnYaw = residual;
    return 1;
}

void BeginTimedPath(MobjCycle *cycle, const uint32_t *command, int32_t active) {
    float distance;
    uint16_t yaw;
    cycle->activeAnimationId = ((int32_t)(command[1]));
    cycle->u.pathTimer = 0.0f;
    if (active) {
        cycle->animMoveSpeedScale = CalculateCycleMotionSpeed(cycle->motion, ((uint16_t)(cycle->activeAnimationId)));
        if (cycle->animMoveSpeedScale == 0.0f)
            cycle->animMoveSpeedScale = kCycleBaseMoveScale;
    } else {
        cycle->animMoveSpeedScale = kCycleBaseMoveScale;
    }
    cycle->pathPointCount = ((int16_t)(((uint16_t)(command[2]))));
    cycle->pathPoints = ((Vector3 *)(command[3]));
    cycle->motionRate = u32AsFloat((uint32_t)(command[4]));
    cycle->baseMoveSpeed = cycle->motionRate;
    distance = CalculateCyclePointDistance(&cycle->position, cycle->pathPoints);
    if (distance > kCyclePathStartMaximumDistance || kCyclePathStartMinimumDistance > distance) {
        cycle->pathPointIndex = 1;
        cycle->position = cycle->pathPoints[0];
        cycle->pathDirection = Vector3_Subtract(cycle->position, cycle->pathPoints[((uint16_t)(cycle->pathPointIndex))]);
        cycle->pathSegmentDistance = Vector3_NormalizeInPlace(&(cycle->pathDirection));
        cycle->desiredPathYaw = Shenmue_Atan2DirectFixed(cycle->pathDirection.x, cycle->pathDirection.z);
        return;
    }
    cycle->pathPointIndex = distance > kCyclePathStartPointSplitDistance ? 0 : 1;
    cycle->pathDirection = Vector3_Subtract(cycle->position, cycle->pathPoints[((uint16_t)(cycle->pathPointIndex))]);
    cycle->pathSegmentDistance = Vector3_NormalizeInPlace(&(cycle->pathDirection));
    yaw = Shenmue_Atan2DirectFixed(cycle->pathDirection.x, cycle->pathDirection.z);
    if (cycle->moveConfig->cycleClass < 2) {
        BeginTurnMotion(cycle, yaw);
        return;
    }
    cycle->desiredPathYaw = yaw;
}

void ResetGroundTransformState(MobjCycle *cycle) {
    cycle->groundTransformState[0] = 0;
    cycle->groundTransformState[1] = 0;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_update_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/time_dc.h"
#include <mathf.h>

int32_t StartUmbrellaOverlay(MobjCycle *cycle, int32_t useDefault) {
    if (cycle->moveConfig && (int32_t)(cycle->moveConfig->cycleClassCode) < 2 && cycle->mot) {
        const uint16_t animation = useDefault ? 0x60b : ((uint16_t)(cycle->currentAnimToken));
        const int16_t node = useDefault ? 14 : 3;
        const float savedFrames = ((float)(cycle->mot->secondaryBlendFrames));
        cycle->mot->secondaryBlendFrames = 0;
        MOTN_TryPlaySecondaryMotion(cycle->mot, animation, node, 0.0f, useDefault != 0);
        cycle->mot->secondaryBlendFrames = ((uint8_t)(((int32_t)(savedFrames))));
        cycle->mot->mobjCallback = ((void *)(cyclUmbrellaHandCallback));
        cycle->mot->mobjCallbackUser = cycle;
        cycle->motnSteeringActive = 1;
    }
    return 1;
}

int32_t RestoreUmbrellaOverlay(MobjCycle *cycle) {
    int32_t result;
    int32_t useDefault;
    if (!cycle->currentAnimToken) {
        if (!cycle->mot)
            return 0;
        if (cycle->mot->secondaryAnimId)
            MOTN_ClearSecondaryMotion(cycle->mot);
        useDefault = 1;
    } else {
        if (!cycle->animHandleActive)
            return 0;
        if (cycle->mot)
            MOTN_ClearSecondaryMotion(cycle->mot);
        useDefault = 0;
    }
    result = StartUmbrellaOverlay(cycle, useDefault);
    if (result)
        RecomputeSteeringExtents(cycle);
    return result;
}

void ClearAuxiliaryMotion(MobjCycle *cycle) {
    if (cycle->currentAnimToken && cycle->animHandleActive) {
        cycle->currentAnimToken = 0;
        if (cycle->motnSteeringActive == 0) {
            if (cycle->mot)
                MOTN_RequestSecondaryMotionStop(cycle->mot);
        } else {
            if (cycle->mot)
                MOTN_ClearSecondaryMotion(cycle->mot);
            RestoreUmbrellaOverlay(cycle);
        }
        cycle->animHandleActive = 0;
    }
}

void ApplyAuxiliaryMotionCommand(MobjCycle *cycle, const uint32_t *command) {
    if (!command[1]) {
        ClearAuxiliaryMotion(cycle);
        return;
    }
    if (cycle->currentAnimToken != command[1]) {
        cycle->currentAnimToken = command[1];
        cycle->secondaryCommand = command;
        if (!cycle->motnSteeringActive) {
            if (cycle->mot)
                MOTN_TryPlaySecondaryMotion(cycle->mot, ((uint16_t)(command[1])), 7, 0.0f, 0);
        } else {
            FreeIfDoorOpeningAnim_MobjCycle(cycle);
            StartUmbrellaOverlay(cycle, 0);
        }
        cycle->animHandleActive = 1;
    }
}

#if SHENMUE_IS_S1
void CYCLE_NoOp_2(void) {
}
#endif

uint16_t SelectRandomMotionToken(MobjCycle *cycle) {
    const uint32_t choice = RandomInt() % 4U;
    return cycle->moveConfig->motionParamIds[choice + 1U];
}

void ApplyActiveAnimAndMotionVariant(MobjCycle *cycle, uint16_t animation, uint8_t facingConstraint) {
    if (cycle->obj)
        CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
    cycle->activeAnimId = animation;
    cycle->baseMoveSpeed = cycle->pathMoveSpeed = 1.0f;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    cycle->u7.selectedMotionToken = cycle->moveConfig->motionParamIds[(int32_t)RandomInt() % 4L + 1];
#else
    cycle->u7.selectedMotionToken = cycle->moveConfig->motionParamIds[RandomInt() % 4U + 1U];
#endif
    cycle->animStateMode = 0;
    cycle->facingConstraintFlag = facingConstraint;
}

void ApplySecondaryMotionCommand(MobjCycle *cycle, const uint32_t *command) {

    const struct SecondaryMotionCommand *args = (const struct SecondaryMotionCommand *)command;
    if (cycle->obj)
        CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
    if (cycle->mot && cycle->currentAnimToken) {
        MOTN_RequestSecondaryMotionStop(cycle->mot);
        cycle->currentAnimToken = 0;
    }
    cycle->currentAnimToken = args->token;
    cycle->baseMoveSpeed = cycle->pathMoveSpeed = 1.0f;
    cycle->activeCommandRecord = (const uint32_t *)args;
    cycle->secondaryCommand = (const uint32_t *)args;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    cycle->u7.selectedMotionToken = cycle->moveConfig->motionParamIds[(int32_t)RandomInt() % 4L + 1];
#else
    cycle->u7.selectedMotionToken = SelectRandomMotionToken(cycle);
#endif
    cycle->animStateMode = 0;
    cycle->animHandleActive = 0;
    if (cycle->mot && args->token) {
        MOTN_TryPlaySecondaryMotion(cycle->mot, (uint16_t)cycle->currentAnimToken, (int16_t)args->nodeId, 0.0f, args->flags);
        if (args->clearSecondaryLookup)
            cycle->mot->secondaryLookupAnimId = 0xffff;
    }
}

void ApplyAnimationStateCommand(MobjCycle *cycle, const uint32_t *command) {

    const struct AnimationStateCommand *args = (const struct AnimationStateCommand *)command;
    if (cycle->obj)
        CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
    if (args->animation != 0x618) {
        cycle->activeAnimId = (uint16_t)args->animation;
        cycle->facingConstraintFlag = 0;
    }
    if (args->token != 0x618)
        cycle->u7.selectedMotionToken = (int32_t)args->token;
    cycle->baseMoveSpeed = cycle->pathMoveSpeed = 1.0f;
    cycle->activeCommandRecord = (const uint32_t *)args;
    cycle->animStateMode = args->state;
}

#if SHENMUE_IS_S1
void CYCLE_NoOp_3(void) {
}
#endif

uint32_t RestoreTimedPath(MobjCycle *cycle, const uint32_t *command, int32_t time, int32_t *commandState) {
    float scaledSpeed;
    int32_t elapsed;
    float distance;
    float remaining;
    Vector3 position;
    uint32_t result;
    cycle->activeAnimId = ((uint16_t)(command[1]));
    cycle->u7.selectedMotionToken = cycle->forcedMotionToken ? (int32_t)(cycle->forcedMotionToken) : SelectRandomMotionToken(cycle);
    cycle->pathMoveSpeed = cycle->moveConfig->motionRadiusTimingScalar;
    cycle->baseMoveSpeed = cycle->pathMoveSpeed;
    cycle->animMoveSpeedScale = kCycleBaseMoveScale;
    cycle->pathPointCount = ((uint16_t)(command[2]));
    cycle->pathPoints = ((Vector3 *)(command[3]));
    cycle->pathPointIndex = 0;
    cycle->motionBlendFrames = 5;
    ResetPathSteeringState(cycle);
    scaledSpeed = GetCycleMovementStep(cycle) * g_cycleTimeMultiplier;
    elapsed = (int32_t)(((uint32_t)(time)) - ((uint32_t)(*commandState)));
    distance = ((float)(elapsed)) * scaledSpeed / g_cycleTimeMultiplier;
    remaining = distance * distance;

    result = 1;
    if (!GetWaypointPosition(cycle, &position)) {
        Vector3 delta;
        uint32_t end;
        do {
            Vector3 next;
            AdvanceWaypoint(cycle);

            end = GetWaypointPosition(cycle, &next);
            delta.x = next.x - position.x;
            delta.y = next.y - position.y;
            delta.z = next.z - position.z;
            remaining -= SHEN_FMA(delta.z, delta.z, SHEN_FMA(delta.x, delta.x, delta.y * delta.y));
            if (remaining < 0.0f) {
                result = 0;
                break;
            }
            position = next;
        } while (!end);
        cycle->desiredPathYaw = ((int16_t)(Shenmue_Atan2Fixed(-delta.x, -delta.z)));
        if (end) {
            float remainder;
            int32_t overshoot;
            cycle->activeAnimId = ((uint16_t)(cycle->u7.selectedMotionToken));
            remainder = SHEN_SQRT(remaining);
            overshoot = ((int32_t)(g_cycleTimeMultiplier * remainder / scaledSpeed));
            *commandState = (int32_t)(((uint32_t)(time)) - ((uint32_t)(overshoot)));
        }
    }
    cycle->pos = position;
    cycle->pathSegmentDistanceOrWork = 0.0f;
    return result;
}
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int32_t kCycleTurnYawLimits[4] = {0x1555, 0x31c7, 0x4e38, 0x71c7};
#endif
