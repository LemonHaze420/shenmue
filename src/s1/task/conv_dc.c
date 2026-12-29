#include "shenmue_dc.h"
#include "s1/vector_copy_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/initialization_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/collision_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

#if defined(SHENMUE_S1_SHC)
float Vector3_Distance(const Vector3 *first, const Vector3 *second);
#endif

int32_t g_conversationCameraMode = 0;

ScenConversationCue g_tmpConversationCue = SHEN_ZERO;
ConversationCameraState g_Conv = SHEN_ZERO;
uint8_t g_conversationCameraForced = 0;
uint32_t g_conversationCameraSequenceCount = 0;
Vector3 g_conversationRequestedTarget = SHEN_ZERO;
Vector3 g_conversationDynamicEye = SHEN_ZERO;
Vector3 g_conversationDynamicTarget = SHEN_ZERO;
int32_t g_conversationDynamicViewYaw = 0;
int32_t g_conversationDynamicTargetYaw = 0;
int32_t g_conversationDynamicTargetReady = 0;
uint8_t g_conversationDynamicYawBlendEnabled = 0;
int32_t g_conversationDynamicBlendFrames = 0;
float g_conversationDynamicBlend = 0.0f;
int32_t g_conversationCameraEnabled = 0;
int32_t g_conversationCameraFollowOverride = 0;
int32_t g_conversationCameraControlState = 0;
int32_t g_conversationCameraCueState = 0;
ConversationVectorSmoothingState g_conversationEyeSmoothing = SHEN_ZERO;
ConversationVectorSmoothingState g_conversationTargetSmoothing = SHEN_ZERO;

void CONV_ResetVectorSmoothing(ConversationVectorSmoothingState *state) {
    memset(state, 0, sizeof(*state));
    state->deadZone = 0.299999983f;
    state->stopDistanceRatio = 0.19999999f;
    state->forwardAcceleration = 0.599999965f;
    state->reverseAcceleration = 0.16999999f;
    state->damping = 0.16999999f;
    state->speedLimitRatio = 0.19999999f;
}

void CONV_ResetCameraWork() {
    memset(&g_Conv, 0, sizeof(g_Conv));
    g_conversationCameraCueState = 0;
    CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
    CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
    g_Conv.targetSmoothingInitialized = 0;
    g_Conv.eyeSmoothingInitialized = 0;
}

void convCamInit() {
    g_conversationCameraEnabled = 0;
    g_conversationCameraFollowOverride = 0;
    g_conversationCameraControlState = 0;
    CONV_ResetCameraWork();
}

void CONV_CollectParticipants(Character *const *participants, int32_t count) {
    while (count > 0) {
        int32_t index = 0;
        while (index < g_Conv.participantCount && *participants != g_Conv.participantEntities[index])
            ++index;
        if (index == g_Conv.participantCount) {
            int32_t participantIndex;
            const int32_t restoreIndex = g_Conv.participantCount;
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            g_Conv.participantRestore[restoreIndex].characterId = SCEN_PromoteCharacterIndexNode(control->scenarioTask, *participants);
            participantIndex = g_Conv.participantCount;
            g_Conv.participantCount = ((int8_t)(g_Conv.participantCount + 1));
            g_Conv.participantEntities[participantIndex] = *participants;
        }
        --count;
        ++participants;
    }
}

void CONV_ParseMarkers() {
    ScenConversationCue *cue;
    int32_t index;
    Character *previousSpeaker = nullptr;
    Character *previousListener = nullptr;
    g_Conv.conversationCueCount = 0;
    g_Conv.hasVisibilityCue = 0;
    g_Conv.participantCount = 0;
    g_Conv.totalCueFrames = 0.0f;
    cue = ((const ScenConversationCue *)(g_Conv.markers));
    while (!(cue->flags & 1U)) {
        float frames;
        float frameRate;
    Character *const * speakers;

        g_Conv.conversationCues[g_Conv.conversationCueCount] = cue;
        g_Conv.cueTransitionFlags[g_Conv.conversationCueCount] = 0;
        speakers = ((Character *const *)(((const SHEN_BYTE *)(cue)) + 8));
        CONV_CollectParticipants(speakers, ((int8_t)(cue->kind)));
        CONV_CollectParticipants(speakers + ((int8_t)(cue->kind)), ((int8_t)(cue->variant)));
        if (cue->flags & 2U)
            g_Conv.hasVisibilityCue = 1;
        if (g_Conv.conversationCueCount &&
            ((previousSpeaker != speakers[0] && previousListener != speakers[0]) || (previousSpeaker != speakers[1] && previousListener != speakers[1])))
            g_Conv.cueTransitionFlags[g_Conv.conversationCueCount] |= 1U;
        frames = g_Conv.totalCueFrames;
        frameRate = 30.0f;
        frames = __builtin_fmaf(frameRate, cue->duration, frames);
        g_Conv.totalCueFrames = frames;
        previousListener = speakers[1];
        previousSpeaker = speakers[0];
        g_Conv.conversationCueCount = ((int8_t)(g_Conv.conversationCueCount + 1));
        cue = ((const ScenConversationCue *)(((const SHEN_BYTE *)(cue)) + ((int8_t)(cue->size)) * 4));
    }
    g_Conv.conversationCues[g_Conv.conversationCueCount] = cue;
    for (index = 0; index < g_Conv.participantCount; ++index) {
        Character *const character = g_Conv.participantEntities[index];
        g_Conv.participantRestore[index].hadMotmFlag2 = MOTM_GetCacheParticipation(character);
        g_Conv.participantRestore[index].savedPoseEvalStage = MOTM_GetPoseEvaluationStage(character);
        g_Conv.participantRestore[index].hadCpamBit0 = CPAM_SetEnabled(character, 0);
        if (g_Conv.participantRestore[index].hadMotmFlag2)
            MOTM_SetBudgeted(character, 0);
        MOTM_SetPoseEvaluationStage(character, 0);
    }
}

int32_t CONV_RestoreCharacterSimulation() {
    if (g_Conv.participantCount) {
        int32_t index;
        for (index = 0; index < g_Conv.participantCount; ++index) {
            Character *const character = g_Conv.participantEntities[index];
            if (cewpGetFlag(character) && g_Conv.participantRestore[index].hadCpamBit0)
                CPAM_SetEnabled(character, 1);
        }
        g_Conv.participantCount = 0;
    }
    return 1;
}

void NPC_ApplyCachedGroundTransforms();

int32_t CONV_SelectAnchorLayout(int32_t unused) {
    Vector3 playerPosition;
    Vector3 otherPosition;
    Vector3 direction;
    float width;
    float xScale;
    Vector3 offset;
    float zScale;
    uint8_t collisionMask[32];
    uint8_t temporaryMask[32];
    Vector3 otherAnchor;
    Vector3 playerAnchor;
    float radius;
    uint8_t positiveHits;
    uint8_t negativeHits;
    Character *speaker;
    Character *listener;
    CONV_GetRawCueParticipants(g_Conv.activeCueIndex, &speaker, &listener);
    if (speaker != g_Conv.cachedRyo) {
        listener = speaker;
        speaker = g_Conv.cachedRyo;
    }

    CHAR_GetPosition(speaker, &playerPosition);
    CHAR_GetPosition(listener, &otherPosition);
    {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = playerPosition.x - otherPosition.x;
    initialValue0.y = playerPosition.y - otherPosition.y;
    initialValue0.z = playerPosition.z - otherPosition.z;
    direction = initialValue0;
}
    direction.y = 0.0f;
    Vector3_NormalizeInPlace(&(direction));
    width = 0.59999996f;
    xScale = g_Conv.hasVisibilityCue ? 1.14f : 1.0f;

    offset.x = -((direction.z * xScale) * width);
    offset.y = 0.0f;
    zScale = g_Conv.hasVisibilityCue ? 1.14f : 1.0f;
    offset.z = (direction.x * zScale) * width;

    CopyAndClearCollisionMaskBit(collisionMask, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(temporaryMask, collisionMask, 9);
    CopyAndClearCollisionMaskBit(collisionMask, temporaryMask, 7);
    {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = otherPosition.x + offset.x;
    initialValue1.y = otherPosition.y + offset.y;
    initialValue1.z = otherPosition.z + offset.z;
    otherAnchor = initialValue1;
}
    {
    struct Vector3 initialValue2 = {0};
    initialValue2.x = playerPosition.x + offset.x;
    initialValue2.y = playerPosition.y + offset.y;
    initialValue2.z = playerPosition.z + offset.z;
    playerAnchor = initialValue2;
}
    radius = 0.29999998f;
    positiveHits = ctrlCheckColi(&otherAnchor, &playerAnchor, radius, collisionMask) != 0;
    if (ctrlCheckColi(&otherAnchor, &playerPosition, radius, collisionMask))
        ++positiveHits;
    if (ctrlCheckColi(&playerAnchor, &otherPosition, radius, collisionMask))
        ++positiveHits;
    {
    struct Vector3 initialValue3 = {0};
    initialValue3.x = otherPosition.x - offset.x;
    initialValue3.y = otherPosition.y - offset.y;
    initialValue3.z = otherPosition.z - offset.z;
    otherAnchor = initialValue3;
}
    {
    struct Vector3 initialValue4 = {0};
    initialValue4.x = playerPosition.x - offset.x;
    initialValue4.y = playerPosition.y - offset.y;
    initialValue4.z = playerPosition.z - offset.z;
    playerAnchor = initialValue4;
}
    negativeHits = ctrlCheckColi(&otherAnchor, &playerAnchor, radius, collisionMask) != 0;
    if (ctrlCheckColi(&otherAnchor, &playerPosition, radius, collisionMask))
        ++negativeHits;
    if (ctrlCheckColi(&playerAnchor, &otherPosition, radius, collisionMask))
        ++negativeHits;
    if (positiveHits > negativeHits)
        return 1;
    if (positiveHits < negativeHits)
        return 2;
    return positiveHits ? 3 : 0;
}

int32_t CONV_GetCueKind(int32_t cueIndex) {
    return g_Conv.cueCameraKinds[cueIndex];
}

void CONV_GetRawCueParticipants(int32_t cueIndex, Character **speaker, Character **listener) {
    const ScenConversationCue *const cue = g_Conv.conversationCues[cueIndex];
    *speaker = cue->speaker;
    *listener = cue->listener;
    if (*speaker != g_Conv.cachedRyo && *listener != g_Conv.cachedRyo)
        *listener = g_Conv.cachedRyo;
    if (*speaker == g_Conv.cachedRyo && *listener == g_Conv.cachedRyo) {
        int32_t index;
        for (index = 0; index < g_Conv.participantCount; ++index) {
            *speaker = g_Conv.participantEntities[index];
            if (*speaker != g_Conv.cachedRyo)
                break;
        }
    }
}

void CONV_GetCueParticipants(int32_t cueIndex, Character **speaker, Character **listener) {
    const uint8_t kind = ((uint8_t)(g_Conv.cueCameraKinds[cueIndex]));
    CONV_GetRawCueParticipants(cueIndex, speaker, listener);
    if (kind & 4U) {
        if (*speaker == g_Conv.cachedRyo) {
            Character *const character = *speaker;
            *speaker = *listener;
            *listener = character;
        }
    } else if ((kind & 8U) && *speaker != g_Conv.cachedRyo) {
        Character *const character = *speaker;
        *speaker = *listener;
        *listener = character;
    }
}

void CONV_GetCuePositions(int32_t cueIndex, Vector3 *speakerPosition, Vector3 *listenerPosition) {
    Character *speaker;
    Character *listener;
    CONV_GetCueParticipants(cueIndex, &speaker, &listener);
    CHAR_GetPosition(speaker, speakerPosition);
    CHAR_GetPosition(listener, listenerPosition);
}

int32_t CONV_GetCameraRegion() {
    int32_t values[4];
    CollisionPointQueryOutputs outputs;
    Vector3 world;
    Vector3 local;
    CHAR_GetPosition(g_Conv.cachedRyo, &world);
    CHAR_WorldToLocalPoint(g_Conv.cachedRyo, &world, &local);

    {
    struct CollisionPointQueryOutputs initialValue5 = {0};
    initialValue5.value4 = &values[0];
    initialValue5.value8 = &values[1];
    initialValue5.valueC = &values[2];
    initialValue5.value10 = &values[3];
    outputs = initialValue5;
}
    if (CheckIsPointIntersectWith(&local, &outputs, CONVERSATION_CAMERA_REGION))
        return values[0];
    return -1;
}

int32_t CONV_IsCameraSlotAllowedByRegion(int32_t slot) {
    int32_t region;
    if (slot == 0x202)
        return 0;
    if (!(MAPCTRL_GetRuntimeFlags() & 1U) && (slot == 0x200 || slot == 0x201 || slot == 0x202))
        return 0;
    region = CONV_GetCameraRegion();
    if (region == -1)
        return 1;
    if (region == 0) {
        if (slot == 0x200)
            return 0;
    } else if (region == 1) {
        if (slot == 0x200 || slot == 0x201)
            return 0;
    } else if (region == 2) {
        return slot != 0x200;
    } else if (region != 3) {
        return 1;
    }
    return slot != 0x202;
}

void CONV_TransformCartesianPoint(const Vector3 *offset, Vector3 *output, Character *first, Character *second, float mirrorSign, int32_t unused) {
    float slope;
    Vector3 adjusted;
    Vector3 firstPosition;
    Vector3 secondPosition;
    mtwkGetCharaBonePosition(first, 4, &firstPosition);
    mtwkGetCharaBonePosition(second, 4, &secondPosition);
    if (!g_Conv.eyeSmoothingInitialized) {
        if (first == g_Conv.cachedRyo) {
            CAME_SmoothPoint(&g_conversationEyeSmoothing, &secondPosition);
            CAME_SmoothPoint(&g_conversationTargetSmoothing, &firstPosition);
        } else {
            CAME_SmoothPoint(&g_conversationEyeSmoothing, &firstPosition);
            CAME_SmoothPoint(&g_conversationTargetSmoothing, &secondPosition);
        }
        g_Conv.eyeSmoothingInitialized = 1;
    } else if (first == g_Conv.cachedRyo) {
        firstPosition = g_conversationTargetSmoothing.position;
        secondPosition = g_conversationEyeSmoothing.position;
    } else {
        firstPosition = g_conversationEyeSmoothing.position;
        secondPosition = g_conversationTargetSmoothing.position;
    }
    {
const int16_t yaw = ((int16_t)(ArcTan2Fixed(firstPosition.x - secondPosition.x, firstPosition.z - secondPosition.z) + 0x8000U));
    slope = (secondPosition.y - firstPosition.y) / CalculateDistanceBetweenPoints(&firstPosition, &secondPosition);
    adjusted = *offset;
    if (0.0f > mirrorSign)
        adjusted.x *= -1.0f;
    adjusted.y = __builtin_fmaf(adjusted.z, slope, adjusted.y);
    RotateAroundYAndTransformWorldCoords(&adjusted, output, &secondPosition, yaw);

}
}

void CONV_RotatePolarPoint(const Vector3 *first, const Vector3 *second, int32_t angle, Vector3 *output, float distance) {
    float scale;
    Vector3 offset;
    Vector3 direction;
    direction = Vector3_Subtract(*second, *first);
    direction.y = 0.0f;
    scale = distance / Vector3_CalcMagnitude(&(direction));
    offset = Vector3_Scale(direction, scale);
    RotateAroundYAndTransformWorldCoords(&offset, output, first, angle);
}

void CONV_TransformPolarPoint(const ConversationAuthorPoint *point, Vector3 *output, Character *first, Character *second, float mirrorSign, int32_t unused) {
    float slope;
    float vertical;
    int32_t sign;
    int16_t angle;
    Vector3 firstPosition;
    Vector3 secondPosition;
    mtwkGetCharaBonePosition(first, 4, &firstPosition);
    mtwkGetCharaBonePosition(second, 4, &secondPosition);
    if (!g_Conv.eyeSmoothingInitialized) {
        if (first == g_Conv.cachedRyo) {
            CAME_SmoothPoint(&g_conversationEyeSmoothing, &secondPosition);
            CAME_SmoothPoint(&g_conversationTargetSmoothing, &firstPosition);
        } else {
            CAME_SmoothPoint(&g_conversationEyeSmoothing, &firstPosition);
            CAME_SmoothPoint(&g_conversationTargetSmoothing, &secondPosition);
        }
        g_Conv.eyeSmoothingInitialized = 1;
    } else if (first == g_Conv.cachedRyo) {
        firstPosition = g_conversationTargetSmoothing.position;
        secondPosition = g_conversationEyeSmoothing.position;
    } else {
        firstPosition = g_conversationEyeSmoothing.position;
        secondPosition = g_conversationTargetSmoothing.position;
    }
    firstPosition.y += point->height;
    slope = (secondPosition.y - firstPosition.y) / CalculateDistanceBetweenPoints(&firstPosition, &secondPosition);
    vertical = slope * CosFixed(point->angle);
    firstPosition.y = __builtin_fmaf(point->distance, vertical, firstPosition.y);
    sign = 0.0f > mirrorSign ? -1 : 1;
    angle = ((int16_t)(sign * ((int16_t)(point->angle))));
    CONV_RotatePolarPoint(&firstPosition, &secondPosition, angle, output, point->distance);
}

float CONV_GetCharacterDistance(Character *first, Character *second) {
    Vector3 firstPosition;
    Vector3 secondPosition;
    CHAR_GetPosition(first, &firstPosition);
    CHAR_GetPosition(second, &secondPosition);
#if defined(SHENMUE_S1_SHC)
    return Vector3_Distance(&firstPosition, &secondPosition);
#else
    return CalculateDistanceBetweenPoints(&firstPosition, &secondPosition);
#endif
}

void CONV_ComputeCartesianShot(uint32_t slot, Vector3 *eye, Vector3 *target, Character *first, Character *second, float mirrorSign, float alpha) {
    Vector3 endEye;
    Vector3 endTarget;
    const int32_t index = ((uint8_t)(slot));
    const int16_t offset = ((int16_t)(index * sizeof(ConversationOffsetShot)));
    const ConversationOffsetShot *const shot = ((const ConversationOffsetShot *)(((const SHEN_BYTE *)(kConversationOffsetShots)) + offset));

    CONV_TransformCartesianPoint(&shot->eye, eye, first, second, mirrorSign, index);
    CONV_TransformCartesianPoint(&shot->target, target, first, second, mirrorSign, index);
    CONV_TransformCartesianPoint(&shot->eyeEnd, &endEye, first, second, mirrorSign, index);
    CONV_TransformCartesianPoint(&shot->targetEnd, &endTarget, first, second, mirrorSign, index);
    InterpolateVector3InPlace(eye, &endEye, alpha);
    InterpolateVector3InPlace(target, &endTarget, alpha);
    if (!g_Conv.cameraPositionLocked)
        CAME_SetFieldOfView(CAME_GetBaseFieldOfView());
}

void CONV_ComputePolarShot(uint32_t slot, Vector3 *eye, Vector3 *target, Character *first, Character *second, float mirrorSign, float alpha) {
    int32_t index;
    int16_t offset;
    ConversationAuthorShot interpolated;
    int32_t pointIndex;
    int32_t step;
    int16_t fieldOfView;
    float separation = CONV_GetCharacterDistance(first, second) + -0.9f;
    const ConversationAuthorShot * close;
    const ConversationAuthorShot * far;

    if (0.0f > separation)
        separation = 0.0f;
    index = ((uint8_t)(slot));
    offset = ((int16_t)(index * sizeof(ConversationAuthorShot) * 2U));
    close = ((const ConversationAuthorShot *)(((const SHEN_BYTE *)(kConversationAuthorShots)) + offset));
    far = close + 1;

    {
const ConversationAuthorPoint *closePoints[4] = {0};
    closePoints[0] = &close->eye;
    closePoints[1] = &close->target;
    closePoints[2] = &close->eyeEnd;
    closePoints[3] = &close->targetEnd;
    {
const ConversationAuthorPoint *farPoints[4] = {0};
    farPoints[0] = &far->eye;
    farPoints[1] = &far->target;
    farPoints[2] = &far->eyeEnd;
    farPoints[3] = &far->targetEnd;
    {
ConversationAuthorPoint *points[4] = {0};
    points[0] = &interpolated.eye;
    points[1] = &interpolated.target;
    points[2] = &interpolated.eyeEnd;
    points[3] = &interpolated.targetEnd;
    for (pointIndex = 0; pointIndex < 4; ++pointIndex) {
        int32_t difference;
        float angle;
        const ConversationAuthorPoint *start = &(*closePoints[pointIndex]);
        const ConversationAuthorPoint *end = &(*farPoints[pointIndex]);
        ConversationAuthorPoint *point = &(*points[pointIndex]);
        const float divisor = 2.1f;
        float rate = (end->height - start->height) / divisor;
        point->height = start->height;
        point->height = __builtin_fmaf(separation, rate, point->height);
        rate = (end->distance - start->distance) / divisor;
        point->distance = start->distance;
        point->distance = __builtin_fmaf(separation, rate, point->distance);
        difference = ((int32_t)(((uint32_t)(end->angle)) - ((uint32_t)(start->angle))));
        rate = ((float)(difference)) / divisor;
        angle = ((float)(start->angle));
        angle = __builtin_fmaf(separation, rate, angle);
        point->angle = ((int16_t)(((int32_t)(angle))));
    }
    { int32_t pointIndex = 0;
for (; pointIndex < 2; ++pointIndex) {
        ConversationAuthorPoint point;
        float heightDelta;
        float distanceDelta;
        const ConversationAuthorPoint *start = &(*points[pointIndex]);
        const ConversationAuthorPoint *end = &(*points[pointIndex + 2]);
        const int32_t difference = ((int32_t)(((uint32_t)(end->angle)) - ((uint32_t)(start->angle))));
        float angle = ((float)(start->angle));
        angle = __builtin_fmaf(alpha, ((float)(difference)), angle);

        point.angle = ((int16_t)(((int32_t)(angle))));
        point.height = start->height;
        heightDelta = end->height - start->height;
        point.height = __builtin_fmaf(alpha, heightDelta, point.height);
        point.distance = start->distance;
        distanceDelta = end->distance - start->distance;
        point.distance = __builtin_fmaf(alpha, distanceDelta, point.distance);
        if (!pointIndex)
            CONV_TransformPolarPoint(&point, eye, first, second, mirrorSign, index * 2);
        else
            CONV_TransformPolarPoint(&point, target, second, first, mirrorSign, index * 2);
    }
}
    {
const int32_t difference = ((int32_t)(((uint32_t)(close->fovEnd)) - ((uint32_t)(close->fovStart))));
    step = ((int32_t)(((float)(difference)) * alpha));
    fieldOfView = ((int16_t)(((uint32_t)(step)) + ((uint32_t)(close->fovStart))));
    if (!g_Conv.cameraPositionLocked)
        CAME_SetFieldOfView(fieldOfView);

}

}

}
}
}

void CONV_ComputeCameraShot(
    uint32_t slot, Vector3 *eye, Vector3 *target, Character *first, Character *second, float mirrorSign, float elapsedFrames, float durationFrames) {
    int32_t angle;
    float alpha;
    float fraction = elapsedFrames / durationFrames;
    if (fraction > 1.0f)
        fraction = 1.0f;
    angle = ((int32_t)(fraction * 32768.0f));
    alpha = (-CosFixed(angle) + 1.0f) * 0.5f;
    if (0.0f > alpha)
        alpha = 0.0f;
    else if (alpha > 1.0f)
        alpha = 1.0f;
    if (first != g_Conv.cachedRyo)
        mirrorSign *= -1.0f;
    if (slot & 0x100U)
        CONV_ComputeCartesianShot(slot, eye, target, first, second, mirrorSign, alpha);
    else
        CONV_ComputePolarShot(slot, eye, target, first, second, mirrorSign, alpha);
}

int32_t CONV_TestCameraSlotCollision(int32_t cueIndex, uint32_t slot) {
    float mirrorSign;
    Character *first;
    Character *second;
    Vector3 firstPosition;
    Vector3 secondPosition;
    Vector3 startEye;
    Vector3 startTarget;
    Vector3 endEye;
    Vector3 endTarget;
    float radius;
    uint8_t mask[32];
    uint8_t temporary[32];
    CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(temporary, mask, 9);
    CopyAndClearCollisionMaskBit(mask, temporary, 7);
    mirrorSign = g_Conv.mirrorSign;

    CONV_GetCueParticipants(cueIndex, &first, &second);

    CONV_GetCuePositions(cueIndex, &firstPosition, &secondPosition);

    CONV_ComputeCameraShot(slot, &startEye, &startTarget, first, second, mirrorSign, 0.0f, 1.0f);
    CONV_ComputeCameraShot(slot, &endEye, &endTarget, first, second, mirrorSign, 1.0f, 1.0f);
    radius = 0.19999999f;
    if (slot & 0x100U) {
        if (ctrlCheckColi(&startEye, &firstPosition, radius, mask) || ctrlCheckColi(&endEye, &firstPosition, radius, mask))
            return 1;
    } else {
        if (ctrlCheckColi(&startEye, &firstPosition, radius, mask) || ctrlCheckColi(&startEye, &secondPosition, radius, mask) ||
            ctrlCheckColi(&endEye, &firstPosition, radius, mask) || ctrlCheckColi(&endEye, &secondPosition, radius, mask) ||
            ctrlCheckColi(&endEye, &endTarget, radius, mask))
            return 1;
    }
    return ctrlCheckColi(&startEye, &endEye, radius, mask) ? 1 : 0;
}

int32_t CONV_SelectCameraSlot(int32_t kind) {
    Character *first;
    Character *second;
    const int32_t cueIndex = g_Conv.activeCueIndex;
    const float duration = g_Conv.conversationCues[cueIndex]->duration * 30.0f;
    int32_t selected = -1;
    const MapControlData * control;
    Character * other;

    if (kind & 0x20) {
        selected = ((int16_t)(g_Conv.recentCameraCandidates[g_Conv.activeCueIndex]));
    } else if ((kind & 3) == 1) {
        int32_t index;
        if (g_Conv.conversationCues[cueIndex]->flags & 2U)
            return 0x209;
        for (index = 0; index < 15; ++index) {
            if (kConversationAuthorShots[index].minimumFrames > duration)
                continue;
            if (selected != -1 && RandomInt() % 15U > 1U)
                continue;
            if (!CONV_TestCameraSlotCollision(g_Conv.activeCueIndex, index + 0x200) && CONV_IsCameraSlotAllowedByRegion(index + 0x200))
                selected = index;
        }
        selected = selected == -1 ? 0x207 : selected + 0x200;
    } else {
        int32_t index;
        for (index = 0; index < 8; ++index) {
            int32_t current;
            if (kConversationOffsetShots[index].minimumFrames > duration)
                continue;
            if (selected != -1 && RandomInt() % 8U > 1U)
                continue;
            if ((kConversationOffsetShots[index].flags & 1U) && !(g_Conv.conversationCueCount > 5 && g_Conv.totalCueFrames > 450.0f && !g_Conv.anchorLayout))
                continue;
            current = g_Conv.activeCueIndex;
            if (current >= 1 && ((int16_t)(g_Conv.recentCameraCandidates[current - 1])) == index + 0x100)
                continue;
            if (current >= 2 && ((int16_t)(g_Conv.recentCameraCandidates[current - 2])) == index + 0x100)
                continue;
            if (!CONV_TestCameraSlotCollision(current, index + 0x100) && CONV_IsCameraSlotAllowedByRegion(index + 0x100))
                selected = index;
        }
        selected = selected == -1 ? 0x108 : selected + 0x100;
    }

    CONV_GetCueParticipants(g_Conv.activeCueIndex, &first, &second);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    other = first == g_Conv.cachedRyo ? second : first;
    g_Conv.restoreCameraState = SCEN_PromoteCharacterIndexNode(control->scenarioTask, other);
    return selected;
}

const ScenConversationCue *CONV_GetCue(int32_t cueIndex) {
    return g_Conv.conversationCues[cueIndex];
}

int32_t CONV_IsCameraEnabled() {
    return g_conversationCameraEnabled;
}

float shenGetElapsedCueFrames30Hz() {
    int32_t ticks;
    float frames;
    volatile uint32_t *const timer = ((volatile uint32_t *)(kTimerCounterRegister));
    ticks = ((int32_t)(g_conversationCueStartTicks - *timer));
    frames = ((float)(ticks));
    if (ticks < 0)
        frames += 4.2949673e+09f;
    frames *= 30.0f;
    return frames / 12500000.0f;
}

void CONV_ComputeActiveCueShot(uint32_t slot, int32_t unused, Vector3 *eye, Vector3 *target, float mirrorSign, float elapsedFrames, float durationFrames) {
    Character *first;
    Character *second;
    CONV_GetRawCueParticipants(g_Conv.activeCueIndex, &first, &second);
    g_Conv.cueSpeakerIsPlayer = first == g_Conv.cachedRyo;
    if ((slot & 0x100U) && !g_Conv.cameraPositionLocked) {
        second->renderOpacity = 0.0f;
        first->renderOpacity = 1.0f;
    } else {
        second->renderOpacity = 1.0f;
        first->renderOpacity = 1.0f;
    }
    CONV_ComputeCameraShot(slot, eye, target, first, second, mirrorSign, elapsedFrames, durationFrames);
}

void HandleDynamicInteractionState() {
    int32_t ticks;
    float elapsed;
    Vector3 eye;
    Vector3 target;
    Vector3 player;
    float minimumY;
    float radius;
    const MapControlData * control;
    volatile uint32_t * timer;

    g_Conv.targetSmoothingInitialized = 0;
    g_Conv.eyeSmoothingInitialized = 0;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_Conv.cachedRyo = control->ryo;
    timer = ((volatile uint32_t *)(kTimerCounterRegister));
    ticks = ((int32_t)(g_conversationCueStartTicks - *timer));
    elapsed = ((float)(ticks));
    if (ticks < 0)
        elapsed += 4.2949673e+09f;
    elapsed *= 30.0f;
    elapsed /= 12500000.0f;

    CONV_ComputeCameraShot(g_Conv.selectedCameraSlot, &eye, &target, g_Conv.participantEntities[0], g_Conv.participantEntities[1], g_Conv.mirrorSign, elapsed,
        g_Conv.totalCueFrames);

    CHAR_GetPosition(g_Conv.cachedRyo, &player);
    MaintainHorizontalDistance(&eye, &player, 0.39999998f);
    minimumY = player.y + 0.59999996f;
    if (minimumY > eye.y)
        eye.y = minimumY;
    player.y = eye.y;
    radius = 0.14999999f;
    if (g_Conv.selectedCameraSlot & 0x100U) {
        uint8_t mask[32];
        uint8_t temporary[32];
        CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(temporary, mask, 9);
        CopyAndClearCollisionMaskBit(mask, temporary, 7);
        CAME_ClampCameraSegment(&player, &eye, &eye, mask, 1, radius);
    } else {
        CAME_ClampCameraSegmentForPlayer(&player, &eye, &eye, radius);
    }
    CAME_SetEyePosition(&eye);
    CAME_SetTargetPosition(&target);
    g_Conv.participantEntities[0]->renderOpacity = 1.0f;
    g_Conv.participantEntities[1]->renderOpacity = 1.0f;
}

float CONV_GetParticipantSide(const Vector3 *point) {
    Vector3 player;
    Vector3 other;
    float slope;
    float line;
    float offset;
    Character *first;
    Character *second;
    CONV_GetCueParticipants(g_Conv.activeCueIndex, &first, &second);
    if (first != g_Conv.cachedRyo) {
        second = first;
        first = g_Conv.cachedRyo;
    }

    CHAR_GetPosition(first, &player);
    CHAR_GetPosition(second, &other);
    if (player.x - other.x == 0.0f)
        return other.x > point->x ? -1.0f : 1.0f;
    slope = (player.z - other.z) / (player.x - other.x);
    line = other.z;
    offset = point->x - other.x;
    line = __builtin_fmaf(offset, slope, line);
    return 0.0f > line - point->z ? -1.0f : 1.0f;
}

#if SHENMUE_IS_DEMO
void CONV_NoOp_11() {
}
#endif

int32_t CONV_IsDynamicEyeClear(const Vector3 *eye, const Vector3 * unused) {
    Vector3 first;
    Vector3 second;
    Vector3 extended;
    float scale;
    float radius;
    uint8_t mask[32];
    uint8_t temporary[32];
    CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(temporary, mask, 9);
    CopyAndClearCollisionMaskBit(mask, temporary, 7);

    CONV_GetCuePositions(g_Conv.activeCueIndex, &first, &second);
    extended = Vector3_Subtract(g_conversationRequestedTarget, *eye);
    scale = 5.0f / Vector3_CalcMagnitude(&(extended));
    extended = Vector3_Scale(extended, scale);
    extended = Vector3_Add(extended, *eye);
    radius = 0.099999994f;
    if (ctrlCheckColi(eye, &first, radius, mask) || ctrlCheckColi(eye, &second, radius, mask) || ctrlCheckColi(eye, &extended, radius, mask))
        return 0;
    return 1;
}

int32_t CONV_SelectForwardDynamicShot(Vector3 *eye, Vector3 *target, Character *first, Character *second) {
    int32_t slot;
    for (slot = 0x20f; slot < 0x217; ++slot) {
        CONV_ComputePolarShot(slot, eye, target, first, second, g_Conv.mirrorSign, 1.0f);
        if (CONV_IsDynamicEyeClear(eye, target))
            return 1;
    }
    CONV_ComputePolarShot(0x20f, eye, target, first, second, g_Conv.mirrorSign, 1.0f);
    return 1;
}

int32_t CONV_SelectReverseDynamicShot(Vector3 *eye, Vector3 *target, Character *first, Character *second) {
    CONV_ComputePolarShot(0x212, eye, target, first, second, g_Conv.mirrorSign, 1.0f);
    if (!CONV_IsDynamicEyeClear(eye, target))
        CONV_ComputePolarShot(0x20f, eye, target, first, second, g_Conv.mirrorSign, 1.0f);
    return 1;
}

void CONV_UpdateDynamicTarget() {
    int32_t yaw;
    Vector3 previousTarget;
    Vector3 offset;
    Vector3 eye;
    Vector3 target;
    Vector3 player;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    CHAR_GetPosition(g_Conv.cachedRyo, &player);
    SetNewAuthorGameState(9);
    if (g_conversationDynamicTargetReady) {
        Character *first;
        Character *second;
        Vector3 other;
        uint32_t requestedYaw;
        uint32_t playerYaw;
        int16_t difference;
        uint32_t currentYaw;
        int16_t yawDifference;
     uint32_t desiredYaw;

        g_conversationDynamicTargetReady = 0;

        CONV_GetCueParticipants(g_Conv.activeCueIndex, &first, &second);
        if (first == g_Conv.cachedRyo) {
            first = second;
            second = g_Conv.cachedRyo;
        }
        g_conversationDynamicBlendFrames = 0;
        g_conversationDynamicBlend = 0.0f;
        first->renderOpacity = 1.0f;
        second->renderOpacity = 1.0f;

        CHAR_GetPosition(first, &other);
        requestedYaw = ArcTan2Fixed(g_conversationRequestedTarget.z - other.z, g_conversationRequestedTarget.x - other.x);
        playerYaw = ArcTan2Fixed(player.z - other.z, player.x - other.x);
        difference = ((int16_t)(requestedYaw - playerYaw));
        if (difference < 0x1c71 && difference > -0x1c71) {
            g_Conv.mirrorSign *= -1.0f;
            g_conversationDynamicYawBlendEnabled = CONV_SelectForwardDynamicShot(&g_conversationDynamicEye, &g_conversationDynamicTarget, first, second);
            g_Conv.mirrorSign *= -1.0f;
        } else {
            const float eyeSide = CONV_GetParticipantSide(&eye);
            const float requestSide = CONV_GetParticipantSide(&g_conversationRequestedTarget);
            if (eyeSide == requestSide)
                g_conversationDynamicYawBlendEnabled = CONV_SelectForwardDynamicShot(&g_conversationDynamicEye, &g_conversationDynamicTarget, second, first);
            else
                g_conversationDynamicYawBlendEnabled = CONV_SelectReverseDynamicShot(&g_conversationDynamicEye, &g_conversationDynamicTarget, second, first);
        }
        g_conversationDynamicTarget.y = g_conversationDynamicEye.y;
        desiredYaw = ArcTan2Fixed(g_conversationDynamicTarget.z - g_conversationDynamicEye.z, g_conversationDynamicTarget.x - g_conversationDynamicEye.x);
        currentYaw = ArcTan2Fixed(target.z - eye.z, target.x - eye.x);
        yawDifference = ((int16_t)(desiredYaw - currentYaw));
        if (CalculateDistanceBetweenPoints(&g_conversationDynamicEye, &eye) > 1.0f || yawDifference > 0xaaa || yawDifference < -0xaaa) {
            eye = g_conversationDynamicEye;
            target = g_conversationDynamicTarget;
            if (!g_Conv.cameraPositionLocked) {
                NPC_ApplyCachedGroundTransforms();
                CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
                CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
                g_Conv.targetSmoothingInitialized = 0;
                g_Conv.eyeSmoothingInitialized = 0;
            }
        } else {
            g_conversationDynamicEye = eye;
            g_conversationDynamicTarget = target;
        }
        g_conversationDynamicViewYaw =
            ArcTan2Fixed(g_conversationDynamicTarget.z - g_conversationDynamicEye.z, g_conversationDynamicTarget.x - g_conversationDynamicEye.x);
        g_conversationDynamicTargetYaw =
            ArcTan2Fixed(g_conversationRequestedTarget.z - g_conversationDynamicEye.z, g_conversationRequestedTarget.x - g_conversationDynamicEye.x);
    }
    if (g_conversationDynamicBlendFrames >= 10) {
        const float remaining = 1.0f - g_conversationDynamicBlend;
        const float rate = 0.06499999f;
        g_conversationDynamicBlend = __builtin_fmaf(rate, remaining, g_conversationDynamicBlend);
        if (0.0f > g_conversationDynamicBlend)
            g_conversationDynamicBlend = 0.0f;
        else if (g_conversationDynamicBlend > 1.0f)
            g_conversationDynamicBlend = 1.0f;
    }
    g_conversationDynamicBlendFrames = ((int32_t)(((uint32_t)(g_conversationDynamicBlendFrames)) + 1U));
    yaw = g_conversationDynamicViewYaw;
    if (g_conversationDynamicYawBlendEnabled) {
        float angle;
        const int16_t difference = ((int16_t)(((uint32_t)(g_conversationDynamicTargetYaw)) - ((uint32_t)(yaw))));
        angle = ((float)(yaw));
        angle = __builtin_fmaf(g_conversationDynamicBlend, ((float)(difference)), angle);
        yaw = ((int16_t)(((int32_t)(angle))));
    }
    MaintainHorizontalDistance(&eye, &player, 0.39999998f);
    InterpolateVector3InPlace(&eye, &g_conversationDynamicEye, 0.01f);
    CAME_SetEyePosition(&eye);
    previousTarget = g_conversationDynamicTarget;
    {
    struct Vector3 initialValue6 = {0};
    initialValue6.x = 1.0f;
    initialValue6.y = 0.0f;
    initialValue6.z = 0.0f;
    offset = initialValue6;
}
    RotateAroundYAndTransformWorldCoords(&offset, &g_conversationDynamicTarget, &g_conversationDynamicEye, ((int32_t)(0U - ((uint32_t)(yaw)))));
    g_conversationDynamicTarget.y = previousTarget.y;
    InterpolateVector3InPlace(&target, &g_conversationDynamicTarget, 0.14999999f);
    CAME_SetTargetPosition(&target);
}

void CONV_UpdateCameraTimeline(int32_t unused) {
    int32_t index;
    int32_t cueIndex;
    int32_t ticks;
    float shotFrame;
    uint8_t visibilityCue;
    Vector3 eye;
    Vector3 target;
    float separation;
    float height;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_Conv.cachedRyo = control->ryo;
    if (!g_Conv.conversationCameraOverrideActive || g_Conv.activeCueIndex >= g_Conv.conversationCueCount || !g_Conv.cachedRyo)
        return;
    for (index = 0; index < g_Conv.participantCount; ++index) {
        if (!cewpGetFlag(g_Conv.participantEntities[index]))
            return;
    }
    g_Conv.targetSmoothingInitialized = 0;
    g_Conv.eyeSmoothingInitialized = 0;
    if (g_Conv.activeCueIndex < g_Conv.conversationCueCount - 1) {
        const float elapsed = shenGetElapsedCueFrames30Hz();
        const float duration = CONV_GetCue(g_Conv.activeCueIndex)->duration * 30.0f;
        if (!(duration > elapsed)) {
            int32_t kind;
            volatile uint32_t *const timer = ((volatile uint32_t *)(kTimerCounterRegister));
            g_conversationCueStartTicks = *timer;
            CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
            CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
            g_Conv.targetSmoothingInitialized = 0;
            g_Conv.eyeSmoothingInitialized = 0;
            if (g_Conv.activeCueIndex > 0) {
                const uint8_t slot = ((uint8_t)(g_Conv.selectedCameraSlot));
                uint32_t flags;
                if (g_Conv.selectedCameraSlot & 0x100U) {
                    const int16_t offset = ((int16_t)(slot * sizeof(ConversationOffsetShot)));
                    const ConversationOffsetShot *const shot = ((const ConversationOffsetShot *)(((const SHEN_BYTE *)(kConversationOffsetShots)) + offset));
                    flags = shot->flags;
                } else {
                    const int16_t offset = ((int16_t)(slot * sizeof(ConversationAuthorShot) * 2U));
                    const ConversationAuthorShot *const shot = ((const ConversationAuthorShot *)(((const SHEN_BYTE *)(kConversationAuthorShots)) + offset));
                    flags = shot->flags;
                }
                if (flags & 1U)
                    g_Conv.mirrorSign *= -1.0f;
            }
            g_Conv.activeCueIndex = ((int8_t)(g_Conv.activeCueIndex + 1));
            if (!(g_Conv.conversationCues[g_Conv.activeCueIndex]->flags & 2U) && !g_conversationCameraForced) {
                g_Conv.selectedCameraSlot = CONV_SelectCameraSlot(g_Conv.cueCameraKinds[g_Conv.activeCueIndex]);
                g_Conv.recentCameraCandidates[g_Conv.activeCueIndex] = g_Conv.selectedCameraSlot;
            }
            kind = g_Conv.cueCameraKinds[g_Conv.activeCueIndex];
            if (!(kind & 0x10) && !(CONV_GetCue(g_Conv.activeCueIndex)->flags & 2U) && !g_conversationCameraForced && !g_Conv.cameraPositionLocked) {
                NPC_ApplyCachedGroundTransforms();
                CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
                CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
                g_Conv.targetSmoothingInitialized = 0;
                g_Conv.eyeSmoothingInitialized = 0;
            }
        }
    }
    cueIndex = g_Conv.activeCueIndex;
    if (cueIndex >= g_Conv.conversationCueCount)
        return;
    {
volatile uint32_t *const timer = ((volatile uint32_t *)(kTimerCounterRegister));
    ticks = ((int32_t)(g_conversationCueStartTicks - *timer));
    {
float elapsed = ((float)(ticks));
    if (ticks < 0)
        elapsed += 4.2949673e+09f;
    elapsed *= 30.0f;
    elapsed /= 12500000.0f;
    {
const float duration = g_Conv.conversationCues[cueIndex]->duration * 30.0f;
    shotFrame = elapsed;
    if (!(duration > 140.0f)) {
        shotFrame = elapsed * 0.25f;
        shotFrame = __builtin_fmaf(0.75f, duration, shotFrame);
    }
    visibilityCue = g_Conv.conversationCues[cueIndex]->flags & 2U;
    if (visibilityCue || g_conversationCameraForced == 1) {
        if (!g_Conv.dynamicTargetActive && g_conversationCameraForced != 1) {
            if (elapsed > 10.0f && !g_Conv.recentCameraCandidates[g_Conv.activeCueIndex]) {
                Vector3 candidateEye;
                Vector3 previousTarget;
                Character *first;
                Character *second;
                CONV_GetCueParticipants(cueIndex, &first, &second);
                if (second == g_Conv.cachedRyo) {
                    second = first;
                    first = g_Conv.cachedRyo;
                }
                {
Vector3 offset = {0.37999997f, 0.089999996f, 0.45999998f};

                CONV_TransformCartesianPoint(&offset, &candidateEye, second, first, g_Conv.mirrorSign, 0);

                
                if (CalculateDistanceBetweenPoints(&candidateEye, &previousTarget) > 0.79999995f) {
                    Vector3 candidateTarget;
                    CAME_GetTargetPosition(&previousTarget);
                    {
    struct Vector3 initialValue7 = {0};
    initialValue7.x = -0.01f;
    initialValue7.y = 0.06999999f;
    initialValue7.z = -0.67999995f;
    offset = initialValue7;
}

                    CONV_TransformCartesianPoint(&offset, &candidateTarget, second, first, g_Conv.mirrorSign, 0);
                    if (CalculateDistanceBetweenPoints(&previousTarget, &offset) > 0.79999995f) {
                        CAME_SetTargetPosition(&candidateTarget);
                        CAME_SetEyePosition(&candidateEye);
                    }
                }
                second->renderOpacity = 1.0f;
                first->renderOpacity = 1.0f;
                g_Conv.recentCameraCandidates[g_Conv.activeCueIndex] = 1;
            
}
}
        } else {
            CONV_UpdateDynamicTarget();
            g_conversationCameraForced = 1;
        }
    }
    if (g_conversationCameraForced || ((int16_t)(g_Conv.recentCameraCandidates[g_Conv.activeCueIndex])) <= 1)
        return;

    CONV_ComputeActiveCueShot(
        g_Conv.selectedCameraSlot, g_Conv.cueCameraKinds[g_Conv.activeCueIndex], &eye, &target, g_Conv.mirrorSign, visibilityCue ? 0.0f : shotFrame, duration);
    separation = 0.39999998f;
    height = 0.59999996f;
    if (!g_Conv.mirrorSignForced && (CONV_GetCueKind(g_Conv.activeCueIndex) & 0x10)) {
        uint8_t mask[32];
        uint8_t temporary[32];
        float eyeY;
        float eyeBlend;
        float targetBlend;
        Vector3 player;
        CHAR_GetPosition(g_Conv.cachedRyo, &player);
        player.y = eye.y;

        CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(temporary, mask, 9);
        CopyAndClearCollisionMaskBit(mask, temporary, 7);
        eyeY = eye.y;
        CAME_ClampCameraSegment(&player, &eye, &eye, mask, 1, 0.14999999f);
        eye.y = eyeY;
        MaintainHorizontalDistance(&eye, &player, separation);
        CAME_GetEyePosition(&player);
        eyeBlend = CONV_IsCameraEnabled() ? 0.08f : 0.03f;
        InterpolateVector3InPlace(&player, &eye, eyeBlend);
        CHAR_GetPosition(g_Conv.cachedRyo, &eye);
        MaintainHorizontalDistance(&player, &eye, separation);
        if (eye.y + height > player.y)
            player.y = eye.y + height;
        if (!g_Conv.cameraPositionLocked)
            CAME_SetEyePosition(&player);
        CAME_GetTargetPosition(&player);
        targetBlend = CONV_IsCameraEnabled() ? 0.19999999f : 0.099999994f;
        InterpolateVector3InPlace(&player, &target, targetBlend);
        if (!g_Conv.cameraPositionLocked)
            CAME_SetTargetPosition(&player);
    } else {
        uint8_t mask[32];
        uint8_t temporary[32];
        float eyeY;
        Vector3 player;
        CHAR_GetPosition(g_Conv.cachedRyo, &player);
        player.y = eye.y;

        CopyAndClearCollisionMaskBit(mask, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(temporary, mask, 9);
        CopyAndClearCollisionMaskBit(mask, temporary, 7);
        eyeY = eye.y;
        CAME_ClampCameraSegment(&player, &eye, &eye, mask, 1, 0.14999999f);
        eye.y = eyeY;
        MaintainHorizontalDistance(&eye, &player, separation);
        CHAR_GetPosition(g_Conv.cachedRyo, &player);
        if (player.y + height > eye.y)
            eye.y = player.y + height;
        if (!g_Conv.cameraPositionLocked) {
            CAME_SetEyePosition(&eye);
            CAME_SetTargetPosition(&target);
        }
    }

}
}
}
}

float CONV_GetMirrorSign(const Vector3 *eye) {
    Vector3 player;
    Vector3 other;
    float deltaX;
    float slope;
    float x;
    float height;
    Character *speaker;
    Character *listener;
    CONV_GetRawCueParticipants(g_Conv.activeCueIndex, &speaker, &listener);
    if (speaker != g_Conv.cachedRyo) {
        listener = speaker;
        speaker = g_Conv.cachedRyo;
    }

    CHAR_GetPosition(speaker, &player);
    CHAR_GetPosition(listener, &other);
    deltaX = player.x - other.x;
    if (deltaX == 0.0f)
        return eye->x < other.x ? -1.0f : 1.0f;
    slope = (player.z - other.z) / deltaX;
    x = eye->x - other.x;
    height = other.z;
    height = __builtin_fmaf(x, slope, height);
    height -= eye->z;
    return height < 0.0f ? -1.0f : 1.0f;
}

void CONV_ConfigureCueKinds() {
    int32_t parameter;
    ++g_conversationCameraSequenceCount;

    CONV_GetCameraParameter(&parameter, 0);
    if (parameter == 0x62 || parameter == 0x61) {
        int32_t index;
        for (index = 0; index < g_Conv.conversationCueCount; ++index)
            g_Conv.cueCameraKinds[index] = parameter == 0x62 ? 0 : 1;
        g_Conv.mirrorSign = 1.0f;
        return;
    }
    if (g_Conv.conversationCueCount == 1) {
        g_Conv.cueCameraKinds[0] = 5;
        return;
    }
    if (g_Conv.conversationCueCount == 2) {
        if (g_Conv.savedCharacterFlag) {
            g_Conv.cueCameraKinds[0] = ((int8_t)((g_Conv.mirrorSignForced ? 0 : 0x10) | 5));
            g_Conv.cueCameraKinds[1] = 0;
        } else {
            g_Conv.cueCameraKinds[0] = 4;
            g_Conv.cueCameraKinds[1] = 5;
        }
        return;
    }
    { int32_t index = 0;
for (; index < g_Conv.conversationCueCount; ++index) {
        float frames;
        int32_t entry;
        uint8_t kind;
        const ScenConversationCue *const cue = g_Conv.conversationCues[index];
        frames = cue->duration * 30.0f;
        if (cue->flags & 2U) {
            if (index)
                g_Conv.cueCameraKinds[index - 1] = 0;
            g_Conv.cueCameraKinds[index] = 5;
            continue;
        }
        if (!index) {
            if ((g_Conv.savedCharacterFlag && !(frames < 110.0f)) || g_conversationCameraEnabled) {
                g_Conv.cueCameraKinds[0] = ((int8_t)((g_Conv.mirrorSignForced ? 0 : 0x10) | 5));
            } else if (!g_Conv.wasFreeLook) {
                g_Conv.cueCameraKinds[0] = 0;
            } else if (frames < 75.0f || !(g_conversationCameraSequenceCount & 3U)) {
                g_Conv.cueCameraKinds[0] = 5;
            } else {
                g_Conv.cueCameraKinds[0] = ((int8_t)((g_Conv.mirrorSignForced ? 0 : 0x10) | 5));
            }
            continue;
        }
        if (index == g_Conv.conversationCueCount - 1) {
            g_Conv.cueCameraKinds[index] = (g_Conv.cueTransitionFlags[index] & 1U) ? 0x15 : 5;
            continue;
        }
        entry = 0;
        if (g_Conv.cueTransitionFlags[index] & 1U) {
            entry = 1;
            CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
            g_Conv.targetSmoothingInitialized = 0;
            g_Conv.eyeSmoothingInitialized = 0;
        }
        entry = (entry * 2 + (CONV_GetCueKind(index - 1) & 3)) * 2;
        entry = (entry + ((CONV_GetCueKind(index - 1) & 4) >> 2)) * 3;
        if (!(frames < 150.0f))
            entry += frames < 300.0f ? 1 : 2;
        kind = kConversationCueTransitionKinds[entry];
        if (!(kind & 1U) && !(RandomInt() % 2U) && index != 1 && index != g_Conv.conversationCueCount - 2)
            kind |= 1U;
        g_Conv.cueCameraKinds[index] = ((int8_t)(kind));
    }
}
}

void CONV_BeginCameraWork(const void *markers) {
    int32_t index;
    int32_t parameter;
    const int32_t authorState = CAME_GetAuthorGameState();
    const MapControlData * control;
    volatile uint32_t * timer;

    if (authorState == 6 || authorState == 8)
        return;
    memset(g_Conv.recentCameraCandidates, 0, sizeof(g_Conv.recentCameraCandidates));
    CONV_RestoreCharacterSimulation();
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_Conv.cachedRyo = control->ryo;
    if (!g_Conv.cachedRyo)
        return;
    g_Conv.markers = markers;
    CONV_ParseMarkers();
    g_Conv.activeCueIndex = 0;
    g_conversationCameraForced = 0;
    g_conversationCameraCueState = 0;
    g_conversationCameraFollowOverride = 0;
    g_Conv.savedCharacterFlag = ((uint8_t)(SCNF_GetConversationCueFlag()));
    g_Conv.dynamicTargetActive = 0;
    g_Conv.cameraPositionLocked = 0;
    g_Conv.savedCameraMirror = ((uint8_t)(g_cameraOverrideFlipDirectionActive));
    for (index = 0; index < g_Conv.participantCount; ++index) {
        if (!cewpGetFlag(g_Conv.participantEntities[index]))
            return;
    }
    if (g_Conv.participantCount <= 1)
        return;
    g_Conv.wasFreeLook = authorState != 9;
    CONV_ConfigureCueKinds();
    if (g_scenConversationCameraOverride) {
        g_Conv.cueCameraKinds[0] = 4;
        if (g_Conv.conversationCueCount != 1)
            g_Conv.cueCameraKinds[1] |= 1;
        if (g_Conv.conversationCueCount >= 2 && (CONV_GetCueKind(g_Conv.conversationCueCount - 2) & 1)) {
            Character *speaker;
            Character *listener;
            CONV_GetCueParticipants(g_Conv.conversationCueCount - 2, &speaker, &listener);
            if (speaker != g_Conv.cachedRyo)
                g_Conv.cueCameraKinds[g_Conv.conversationCueCount - 1] = 8;
        }
    }
    if (authorState != 9) {
        Vector3 eye;
        CAME_GetEyePosition(&eye);
        g_Conv.anchorLayout = ((int8_t)(CONV_SelectAnchorLayout(0)));
        if (!g_Conv.anchorLayout || g_Conv.anchorLayout == 3) {
            g_Conv.mirrorSign = CONV_GetMirrorSign(&eye);
            g_Conv.mirrorSignForced = 0;
        } else {
            g_Conv.mirrorSign = g_Conv.anchorLayout & 1 ? 1.0f : -1.0f;
            g_Conv.mirrorSignForced = CONV_GetMirrorSign(&eye) != g_Conv.mirrorSign;
        }
    }
    if (g_Conv.savedCameraMirror)
        g_Conv.mirrorSignForced = 1;

    CONV_GetCameraParameter(&parameter, 0);
    if (parameter == 0x62) {
        g_Conv.mirrorSign = 1.0f;
        g_Conv.mirrorSignForced = 1;
        g_Conv.anchorLayout = 3;
    }
    timer = ((volatile uint32_t *)(kTimerCounterRegister));
    g_conversationCueStartTicks = *timer;
    g_conversationStartTicks = *timer;
    g_Conv.selectedCameraSlot = CONV_SelectCameraSlot(g_Conv.cueCameraKinds[g_Conv.activeCueIndex]);
    g_Conv.recentCameraCandidates[g_Conv.activeCueIndex] = g_Conv.selectedCameraSlot;
    CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
    CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
    g_Conv.targetSmoothingInitialized = 0;
    g_Conv.eyeSmoothingInitialized = 0;
    SetNewAuthorGameState(9);
    g_Conv.conversationCameraOverrideActive = 1;
    CAME_SetConversationInactive(0);
    CAME_SetOverrideActive(1);
    if ((g_Conv.mirrorSignForced || (CONV_GetCueKind(0) & 0x10)) && !g_Conv.cameraPositionLocked) {
        NPC_ApplyCachedGroundTransforms();
        CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
        CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
        g_Conv.targetSmoothingInitialized = 0;
        g_Conv.eyeSmoothingInitialized = 0;
    }
    CONV_UpdateCameraTimeline(1);
}

void CONV_SetCameraEnabled(int32_t mode) {
    if (mode)
        g_conversationCameraControlState = 1;
    g_conversationCameraEnabled = mode;
}

void convUpdateCameraPos(int32_t mode) {
    CONV_UpdateCameraTimeline(mode);
}

void convStartConversationCamera(const void *markers) {
    g_conversationCameraControlState = 0;
    CONV_BeginCameraWork(markers);
}

void convEndConversationCamera() {
    CONV_RestoreParticipants();
}

void CONV_RestoreParticipants() {
    Character *character;
    int32_t index;
    Vector3 eye;
    Vector3 player;
    int16_t playerYaw;
    int16_t groundAngle;
    CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
    CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
    g_Conv.targetSmoothingInitialized = 0;
    g_Conv.eyeSmoothingInitialized = 0;
    if (!g_Conv.conversationCameraOverrideActive)
        return;
    for (index = 0; index < g_Conv.participantCount; ++index) {
        character = g_Conv.participantEntities[index];
        if (cewpGetFlag(character)) {
            if (g_Conv.participantRestore[index].hadMotmFlag2)
                MOTM_SetBudgeted(character, 1);
            MOTM_SetPoseEvaluationStage(character, g_Conv.participantRestore[index].savedPoseEvalStage);
            character->renderOpacity = 1.0f;
        }
    }

    CAME_GetEyePosition(&eye);
    CHAR_GetPosition(g_Conv.cachedRyo, &player);
    playerYaw = ((int16_t)(MOTM_GetWorldYaw(g_Conv.cachedRyo)));
    groundAngle = ((int16_t)(ArcTan2Fixed(player.x - eye.x, player.z - eye.z)));
    CAME_StartFollowBlend(0.0009999999f, 85);
    if (g_Conv.conversationCueCount - 1 != g_Conv.activeCueIndex ||
        ((((int16_t)(ReturnCurrentFixed16Angle() + playerYaw)) > 0x2000 || ((int16_t)(ReturnCurrentFixed16Angle() + playerYaw)) < -0x2000) &&
            ((int16_t)(playerYaw - groundAngle)) < 0x31c7 && ((int16_t)(playerYaw - groundAngle)) > -0x31c7))
        g_conversationCameraCueState = 1;
    else
        g_conversationCameraCueState = 0;
    g_cam_frm_counter = 60;
    CAME_SetConversationInactive(0);
    g_Conv.restoreCameraState = 0;
    g_Conv.conversationCameraOverrideActive = 0;
    g_Conv.dynamicTargetActive = 0;
    g_conversationCameraForced = 0;
}

void CONV_ConfigureCamera(int32_t unused, int32_t unused1, int32_t unused2, int32_t unused3) {
}

void CONV_GetCameraParameter(int32_t *parameter, int32_t unused) {
    *parameter = g_conversationCameraMode;
}

#if SHENMUE_IS_DEMO
void CONV_NoOp_0() {
}
#endif

#if SHENMUE_IS_DEMO
int32_t CONV_ReturnZero_0() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_1() {
}
#endif

#if SHENMUE_IS_DEMO
int32_t CONV_ReturnZero_1() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_2() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_3() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_4() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_5() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_6() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_7() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_8() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_9() {
}
#endif

#if SHENMUE_IS_DEMO
void CONV_NoOp_10() {
}
#endif

void CONV_SetCameraTarget(int32_t unused, const Vector3 *point) {
    g_conversationRequestedTarget = *point;
    g_conversationDynamicTargetReady = 1;
    g_conversationDynamicTargetYaw = 0;
    g_conversationDynamicViewYaw = 0;
    g_conversationDynamicEye.z = 0.0f;
    g_conversationDynamicEye.y = 0.0f;
    g_conversationDynamicEye.x = 0.0f;
    g_Conv.dynamicTargetActive = 1;
}

void CONV_SetCameraParameter(int32_t parameter, int32_t unused) {
    g_conversationCameraMode = parameter;
}

void convInitStates(int32_t state, Character *participantA, Character *participantB, float mirrorSign, float durationFrames30Hz) {
    int32_t automatic = state == 0 || state == 1;
    int32_t force = state == 1;
    const MapControlData * control;
    volatile uint32_t * timer;

    g_Conv.targetSmoothingInitialized = 0;
    g_Conv.eyeSmoothingInitialized = 0;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_Conv.cachedRyo = control->ryo;
    g_Conv.activeCueIndex = 0;
    g_Conv.conversationCueCount = 1;
    g_Conv.participantCount = 2;
    g_Conv.conversationCues[0] = &g_tmpConversationCue;
    g_tmpConversationCue.duration = durationFrames30Hz / 30.0f;
    g_tmpConversationCue.speaker = participantA;
    g_tmpConversationCue.listener = participantB;
    g_tmpConversationCue.flags = 0;
    g_Conv.participantEntities[0] = participantA;
    g_Conv.participantEntities[1] = participantB;
    if (mirrorSign == 0.0f) {
        Vector3 eye;
        CAME_GetEyePosition(&eye);
        g_Conv.anchorLayout = ((int8_t)(CONV_SelectAnchorLayout(0)));
        if (!g_Conv.anchorLayout || g_Conv.anchorLayout == 3)
            g_Conv.mirrorSign = CONV_GetMirrorSign(&eye);
        else
            g_Conv.mirrorSign = g_Conv.anchorLayout & 1 ? 1.0f : -1.0f;
        if (g_Conv.anchorLayout)
            force = 0;
    } else {
        g_Conv.mirrorSign = mirrorSign;
    }
    CONV_ResetVectorSmoothing(&g_conversationTargetSmoothing);
    CONV_ResetVectorSmoothing(&g_conversationEyeSmoothing);
    g_Conv.targetSmoothingInitialized = 0;
    g_Conv.eyeSmoothingInitialized = 0;
    g_Conv.selectedCameraSlot = ((uint16_t)(automatic ? CONV_SelectCameraSlot(force) : state));
    SetNewAuthorGameState(7);
    g_Conv.totalCueFrames = durationFrames30Hz;
    g_Conv.totalCueFrames = durationFrames30Hz;
    timer = ((volatile uint32_t *)(kTimerCounterRegister));
    g_conversationCueStartTicks = *timer;
}

#elif !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "s1/collision_dc.h"
#include "s1/hlib_dc.h"
#include "s1/motion_dc.h"
#include "s1/timing_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/motion_information_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_manager_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/srch_dc.h"

#include <mathf.h>
#include <string.h>

SHEN_ARRAY(ScntConversationCue, 16, g_scntConversationCueBuffer) = SHEN_ZERO;
#define g_scntConversationCueWorkbuf g_scenConversationMarkers
#define CONV_MATRIX(name) Matrix4x4_##name
#define CONV_OUT(value) (&(value))
#define CONV_TRANSFORM_POINT(input, output) Matrix4x4_TransformPoint(&(input), &(output))

enum { kCharacterMotionEnded = 4 };

enum ConversationEntityQuadrant SHEN_ENUM_BASE(uint8_t) {
    kQuadrantNone = 0,
    kQuadrantFrontRight = 1,
    kQuadrantBackRight = 2,
    kQuadrantBackLeft = 3,
    kQuadrantFrontLeft = 4
};

static MapControlData *CurrentMapControl() {
    return ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
}

static ScntConversationCue *NextConversationCue(ScntConversationCue *cue) {
    return ((ScntConversationCue *)(((SHEN_BYTE *)(cue)) + 4 * cue->size));
}

static float ConversationSine(int32_t angle) {
    return sin_fixed16(((int16_t)(angle)));
}

static float ConversationCosine(int32_t angle) {
    return cos_fixed16(((uint16_t)(angle)));
}

static Vector3 ConversationEntityPosition(Character *character) {
    Vector3 result;
    CHAR_GetPosition(character, &result);
    return result;
}

static void ApplyPrePassTransform(const Vector3 *localPoint, Vector3 *worldPoint);

static bool IsInteractionCueOutsideForwardArc();

static ConversationEntityQuadrant shenGetEntityQuadrant() {
    Vector3 position;
    position = ConversationEntityPosition(g_Conv.selectedOtherParticipant);
    ApplyPrePassTransform(&position, &position);
    if (position.x < 0.0f)
        return position.z >= 0.0f ? kQuadrantFrontLeft : kQuadrantBackLeft;
    return position.z < 0.0f ? kQuadrantBackRight : kQuadrantFrontRight;
}

static void convLoadCueStream() {
    ScntConversationCue *cue = g_Conv.conversationCueLoadPtr;
    int32_t index;
    g_Conv.conversationCueCount = 0;
    g_Conv.participantCount = 0;
    if ((cue->flags & 1U) == 0) {
        bool finished = false;
        do {
            int8_t count;
            Character *const actor0 = cue->actor0;
            Character *const actor1 = cue->actor1;
            count = ((int8_t)(g_Conv.participantCount));
            if (actor0) {
                int8_t index = 0;
                while (index < count && actor0 != (&(g_Conv.participantEntities)[0])[index])
                    ++index;
                if (index == count) {
                    (&(g_Conv.participantEntities)[0])[count] = actor0;
                    count = ((int8_t)(++g_Conv.participantCount));
                }
            }
            if (actor1) {
                int8_t index = 0;
                while (index < count && actor1 != (&(g_Conv.participantEntities)[0])[index])
                    ++index;
                if (index == count) {
                    (&(g_Conv.participantEntities)[0])[count] = actor1;
                    ++g_Conv.participantCount;
                }
            }
            g_Conv.conversationCues[g_Conv.conversationCueCount++] = cue;
            cue = NextConversationCue(cue);
            finished = (cue->flags & 1U) != 0;
        } while (!finished);
    }

    for (index = 0; index < ((int8_t)(g_Conv.participantCount)); ++index) {
        ConversationParticipantRestoreState *restore;
        Character *const character = g_Conv.participantEntities[index];
        restore = &((&(g_Conv.participantRestore)[0])[index]);
        restore->characterId = ScenarioCharacterId(character);
        restore->hadMotmFlag2 = MOTM_IsBudgeted(character);
        restore->savedPoseEvalStage = MOTM_GetPoseEvaluationStage(character);
        restore->hadCpamBit0 = CPAM_SetEnabled(character, 0);
        if (restore->hadMotmFlag2)
            MOTM_SetBudgeted(character, 0);
        MOTM_SetPoseEvaluationStage(character, 0);
    }
}

static float GetTransformedDistanceBetweenTwoEntities() {
    Vector3 head;
    Vector3 root;
    float headHeight;
    float clearance;
    Vector3 eye;
    Vector3 target;
    const bool crossAxis = g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] != 0;
    Character *const anchor = crossAxis ? g_Conv.anchorEntityA : g_Conv.anchorEntityB;
    head = ConversationBonePosition(anchor, kMotnHeadBase);
    root = ConversationBonePosition(anchor, kMotnRoot);
    headHeight = head.y - root.y;
    clearance = ((float)(((double)(SHEN_SQRT((head.x - root.x) * (head.x - root.x) + (head.z - root.z) * (head.z - root.z)))) + 0.3));
    if (clearance <= 0.42)
        clearance = 0.41999999f;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    convBuildCamera(&eye, &target, g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex], g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex], 0.0f);
    if (crossAxis) {
        MatrixStack_WorldToYawFrame(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, &eye, &eye);
        if (headHeight > 0.25 || eye.z <= 0.0f)
            return 0.41999999f;
        return ((float)(((double)(clearance)) * 1.5));
    }
    MatrixStack_WorldToYawFrame(&eye, &target, &head, &head);
    MatrixStack_WorldToYawFrame(&eye, &target, &root, &root);
    return SHEN_FABS(head.z) > SHEN_FABS(root.z) ? clearance : 0.41999999f;
}

static int8_t CountConversationCueParticipants() {
    int8_t count;
    ScntConversationCue *cue;
    bool finished;
    SHEN_ARRAY(Character *, 7, participants) = SHEN_ZERO;
    count = 0;
    cue = g_Conv.conversationCueLoadPtr;
    if ((cue->flags & 1U) != 0)
        return 0;
    finished = false;
    do {
        Character *const actor0 = cue->actor0;
        Character *const actor1 = cue->actor1;
        if (actor0) {
            int8_t index = 0;
            while (index < count && actor0 != (&participants[0])[index])
                ++index;
            if (index == count)
                (&participants[0])[count++] = actor0;
        }
        if (actor1) {
            int8_t index = 0;
            while (index < count && actor1 != (&participants[0])[index])
                ++index;
            if (index == count)
                (&participants[0])[count++] = actor1;
        }
        cue = NextConversationCue(cue);
        finished = (cue->flags & 1U) != 0;
    } while (!finished);
    return count;
}

static void convCompactCueStream(ScntConversationCue *input) {
    float shortCueSeconds;
    ScntConversationCue *previous;
    int32_t cueIndex;
    ScntConversationCue *output = (&g_scntConversationCueBuffer[0]);
    shortCueSeconds = CountConversationCueParticipants() > 2 ? 1.5f : 2.5999999f;
    previous = nullptr;
    g_Conv.compactedLeadCueBiasPending = 0;
    for (cueIndex = 0; (input->flags & 1U) == 0; ++cueIndex) {
        const float durationSeconds = input->durationSeconds;
        if (cueIndex) {
            if (durationSeconds <= shortCueSeconds) {
                previous->durationSeconds = durationSeconds + previous->durationSeconds;
                if (g_Conv.compactedLeadCueBiasPending) {
                    previous->durationSeconds -= 0.66999996f;
                    g_Conv.compactedLeadCueBiasPending = 0;
                }
                previous->flags |= input->flags;
                input = NextConversationCue(input);
                continue;
            }
            memcpy(output, input, 4U * input->size);
            previous = output;
            if (g_Conv.compactedLeadCueBiasPending) {
                previous->durationSeconds -= 0.66999996f;
                g_Conv.compactedLeadCueBiasPending = 0;
            }
        } else {
            memcpy(output, input, 4U * input->size);
            previous = output;
            if (shortCueSeconds > output->durationSeconds) {
                previous->durationSeconds = output->durationSeconds + 0.66999996f;
                g_Conv.compactedLeadCueBiasPending = 1;
            }
        }
        output = NextConversationCue(output);
        input = NextConversationCue(input);
    }
    memcpy(output, input, 4U * input->size);
}

static void UpdateSubsTime() {
    int8_t cue;
    int8_t anyDoorCue;
    int8_t doorCueFound = 0;
    for (cue = 0; cue < g_Conv.conversationCueCount; ++cue) {
        if (g_Conv.conversationCueCount == 1)
            g_Conv.cueCameraSlotTable.domains[0] = kConvDomainCrossAxis;
        if (g_Conv.conversationCueCount == 2) {
            if (g_Conv.preserveInitialParticipantOrder) {
                g_Conv.cueCameraSlotTable.domains[0] = kConvDomainCrossAxis;
                g_Conv.cueCameraSlotTable.domains[1] = kConvDomainSameAxis;
            } else if (CONV_IsCameraEnabled()) {
                g_Conv.cueCameraSlotTable.domains[0] = kConvDomainSameAxis;
                g_Conv.cueCameraSlotTable.domains[1] = kConvDomainCrossAxis;
            } else {
                g_Conv.cueCameraSlotTable.domains[0] = kConvDomainCrossAxis;
                g_Conv.cueCameraSlotTable.domains[1] = kConvDomainSameAxis;
            }
        }
        if (g_Conv.conversationCueCount >= 3) {
            if (cue == 0) {
                if (g_Conv.preserveInitialParticipantOrder)
                    g_Conv.cueCameraSlotTable.domains[cue] = kConvDomainCrossAxis;
                else if (CONV_IsCameraEnabled())
                    g_Conv.cueCameraSlotTable.domains[cue] = kConvDomainSameAxis;
                else
                    g_Conv.cueCameraSlotTable.domains[cue] = kConvDomainCrossAxis;
            } else if (cue == g_Conv.conversationCueCount - 1) {
                g_Conv.cueCameraSlotTable.domains[cue] = kConvDomainCrossAxis;
            } else {
                g_Conv.cueCameraSlotTable.domains[cue] = cue % 2 ? 0 : 1;
            }
        }
        if (!doorCueFound && (g_Conv.conversationCues[cue]->flags & 2)) {
            ++doorCueFound;
            g_Conv.cueDoorInteractionFlags[cue] = 1;
        }
    }
    anyDoorCue = 0;
    for (cue = 0; cue < g_Conv.conversationCueCount; ++cue) {
        if (((int8_t)(g_Conv.cueDoorInteractionFlags[cue])) == 1)
            anyDoorCue = 1;
    }
    if (!anyDoorCue)
        return;
    for (cue = g_Conv.conversationCueCount - 1; cue >= 0; --cue) {
        if (g_Conv.conversationCueCount < 3) {
            g_Conv.cueCameraSlotTable.domains[0] = kConvDomainSameAxis;
            g_Conv.cueCameraSlotTable.domains[1] = kConvDomainCrossAxis;
        } else {
            g_Conv.cueCameraSlotTable.domains[cue] = cue % 2 ? 0 : 1;
            g_Conv.cueCameraSlotTable.domains[g_Conv.conversationCueCount - 2] = kConvDomainSameAxis;
            g_Conv.cueCameraSlotTable.domains[g_Conv.conversationCueCount - 1] = kConvDomainCrossAxis;
        }
    }
}

static void IncrementCamCounter() {
    const int8_t domain = ((int8_t)(g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex]));
    if (domain == 0) {
        ++g_Conv.cameraShotCounter;
        g_Conv.nonPrimaryCameraDomainStreak = 0;
    }
    if (domain == 1 || domain == 3) {
        ++g_Conv.nonPrimaryCameraDomainStreak;
        g_Conv.cameraShotCounter = 0;
    }
    if (((int8_t)(g_Conv.cameraShotCounter)) > 2)
        g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] = 1;
    if (((int8_t)(g_Conv.nonPrimaryCameraDomainStreak)) > 3)
        g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] = 0;
}

#if !defined(SHENMUE_S1_SHC)
static
#endif
float convAnchorDistanceXZ(const Vector3 *b, const Vector3 *a) {
    const float dx = b->x - a->x;
    const float dz = b->z - a->z;
    return SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
}

static void convUpdateCameraCollisionLock(Vector3 *eye, Vector3 *lockedEye) {
#if defined(SHENMUE_S1_SHC)
    float alpha;
    Vector3 nextEye;
    Vector3 nextTarget;
    Vector3 hit;
    if (!g_Conv.targetCollisionLockActive) {
        int32_t collision;
        alpha = ComputeConversationCameraSlotSpanAlpha(((int16_t)(g_Conv.activeCueBlendFrame + 1)));
        convBuildCamera(&nextEye, &nextTarget, g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex],
                        g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex], alpha);
        collision = coliTestPlane(eye, &nextEye, 0.19799998f, CONV_OUT(hit));
        if (collision == 1) {
            g_Conv.targetCollisionLockActive = 1;
            lockedEye->x = hit.x;
            lockedEye->z = hit.z;
            lockedEye->y = eye->y;
            g_Conv.targetCollisionLockPos = hit;
        } else {
            *lockedEye = *eye;
        }
    } else {
        lockedEye->x = g_Conv.targetCollisionLockPos.x;
        lockedEye->z = g_Conv.targetCollisionLockPos.z;
        lockedEye->y = eye->y;
    }
#else
    uint8_t activeCue;
    float alpha;
    Vector3 nextEye;
    Vector3 nextTarget;
    Vector3 hit;
    uint8_t mask[0x20];
    if (g_Conv.targetCollisionLockActive) {
        lockedEye->x = g_Conv.targetCollisionLockPos.x;
        lockedEye->z = g_Conv.targetCollisionLockPos.z;
        lockedEye->y = eye->y;
        return;
    }
    activeCue = g_Conv.activeCueIndex;
    alpha = ComputeConversationCameraSlotSpanAlpha(((int16_t)(g_Conv.activeCueBlendFrame + 1)));
    nextEye.x = 0.0f;
    nextEye.y = 0.0f;
    nextEye.z = 0.0f;
    nextTarget.x = 0.0f;
    nextTarget.y = 0.0f;
    nextTarget.z = 0.0f;
    convBuildCamera(&nextEye, &nextTarget, g_Conv.cueCameraSlotTable.domains[activeCue], g_Conv.cueCameraSlotTable.slots[activeCue], alpha);
    ConversationCollisionMask(mask);
    hit.x = 0.0f;
    hit.y = 0.0f;
    hit.z = 0.0f;
    if (coliTestPlane(eye, &nextEye, 0.19799998f, CONV_OUT(hit)) == 1) {
        g_Conv.targetCollisionLockActive = 1;
        lockedEye->x = hit.x;
        lockedEye->z = hit.z;
        lockedEye->y = eye->y;
        g_Conv.targetCollisionLockPos = hit;
    } else {
        *lockedEye = *eye;
    }
#endif
}

#if defined(SHENMUE_S1_SHC)
static int8_t convHasDistinctFlaggedParticipants() {
    if (!cewpGetFlag(g_Conv.cueParticipant0) || !cewpGetFlag(g_Conv.cueParticipant1) || g_Conv.cueParticipant0 == g_Conv.cueParticipant1)
        return 0;
    return 1;
}
#endif

void ResolveConversationCameraParticipants() {
    g_Conv.ryoCharaId = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cachedRyo);
    if (SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cueParticipant0) == g_Conv.ryoCharaId) {
        g_Conv.selectedOtherParticipant = g_Conv.cueParticipant1;
        g_Conv.selectedOtherCharaId = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cueParticipant1);
    } else {
        g_Conv.selectedOtherParticipant = g_Conv.cueParticipant0;
        g_Conv.selectedOtherCharaId = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cueParticipant0);
    }
    g_Conv.anchorEntityB = g_Conv.cueParticipant0;
    g_Conv.anchorEntityA = g_Conv.cueParticipant1;
    if (g_Conv.initialCueAnchorOverride == 1 && !g_Conv.activeCueIndex && !g_Conv.preserveInitialParticipantOrder) {
        g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
        g_Conv.anchorEntityA = g_Conv.cachedRyo;
    }
    if (g_Conv.cueDoorInteractionFlags[g_Conv.activeCueIndex]) {
        if (IsInteractionCueOutsideForwardArc() == 1) {
            g_Conv.anchorEntityB = g_Conv.cachedRyo;
            g_Conv.anchorEntityA = g_Conv.selectedOtherParticipant;
        } else {
            g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
            g_Conv.anchorEntityA = g_Conv.cachedRyo;
        }
    }
    if (g_Conv.selectedOtherCharaId == SHEN_NAME4('D', 'O', 'O', 'R')) {
        if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == 0) {
            g_Conv.anchorEntityB = g_Conv.cachedRyo;
            g_Conv.anchorEntityA = g_Conv.selectedOtherParticipant;
        } else {
            g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
            g_Conv.anchorEntityA = g_Conv.cachedRyo;
        }
    }
    if (CheckDistanceBetweenCoordinates() || isVerticalDifferenceLessThanHalf() || CheckPositionDifference() ||
        GetCycleFlagForSpecificChara(g_Conv.selectedOtherCharaId)) {
        if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == kConvDomainCrossAxis) {
            g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
            g_Conv.anchorEntityA = g_Conv.cachedRyo;
        }
    }
    if (g_Conv.selectedOtherCharaId == SHEN_NAME4('R', 'K', 'K', 'I') && GetCycleFlagForSpecificChara(g_Conv.selectedOtherCharaId)) {
        Character *small = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('S', 'M', 'A', 'L'));
        if (small) {
            int32_t active = CHAR_HasMotionFlags(small, 3);
            if (active) {
                if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == 0) {
                    g_Conv.anchorEntityB = g_Conv.cachedRyo;
                    g_Conv.anchorEntityA = g_Conv.selectedOtherParticipant;
                } else {
                    g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
                    g_Conv.anchorEntityA = g_Conv.cachedRyo;
                }
            }
        }
    }
    g_Conv.anchorCharaIdB = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityB);
    g_Conv.anchorCharaIdA = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityA);
}

void ResolveConvCamAnchorsFromSelectionHistory() {
    uint8_t *domain = &(g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex]);
    Character *small;
    if ((*domain) != g_recentConvCamSelections[g_recentConvCamSelectionReadCursor].domain)
        return;
    if (g_Conv.anchorCharaIdB != g_convActiveConversation[g_recentConvCamAnchorPairReadCursor].anchorB)
        return;
    *domain = *domain ? 0 : 1;
    if (g_Conv.selectedOtherCharaId == SHEN_NAME4('D', 'O', 'O', 'R')) {
        if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == 0) {
            g_Conv.anchorEntityB = g_Conv.cachedRyo;
            g_Conv.anchorEntityA = g_Conv.selectedOtherParticipant;
        } else {
            g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
            g_Conv.anchorEntityA = g_Conv.cachedRyo;
        }
        g_Conv.anchorCharaIdB = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityB);
        g_Conv.anchorCharaIdA = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityA);
    }
    if (CheckDistanceBetweenCoordinates() || isVerticalDifferenceLessThanHalf() || CheckPositionDifference() ||
        GetCycleFlagForSpecificChara(g_Conv.selectedOtherCharaId)) {
        if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == 0) {
            g_Conv.anchorEntityB = g_Conv.cueParticipant0;
            g_Conv.anchorEntityA = g_Conv.cueParticipant1;
        } else {
            g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
            g_Conv.anchorEntityA = g_Conv.cachedRyo;
        }
        g_Conv.anchorCharaIdB = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityB);
        g_Conv.anchorCharaIdA = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityA);
    }
    if (g_Conv.selectedOtherCharaId != SHEN_NAME4('R', 'K', 'K', 'I') || !GetCycleFlagForSpecificChara(g_Conv.selectedOtherCharaId))
        return;
    small = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('S', 'M', 'A', 'L'));
    if (!small)
        return;
    if (!CHAR_HasMotionFlags(small, 3))
        return;
    if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == 0) {
        g_Conv.anchorEntityB = g_Conv.cachedRyo;
        g_Conv.anchorEntityA = g_Conv.selectedOtherParticipant;
    } else {
        g_Conv.anchorEntityB = g_Conv.selectedOtherParticipant;
        g_Conv.anchorEntityA = g_Conv.cachedRyo;
    }
    g_Conv.anchorCharaIdB = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityB);
    g_Conv.anchorCharaIdA = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityA);
}

#if defined(SHENMUE_S1_SHC)
void RecordConvCamSelectionHistory() {
    ConversationCameraCandidate *const entry = &g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor];
    int8_t domain = (int8_t)g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex];
    if (domain == kConvDomainSameAxis || domain == kConvDomainCrossAxis) {
        entry->enabled = 1;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].domain = g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex];
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].index = g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex];
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].reserved = 4;
        g_recentConvCamSelectionReadCursor = g_recentConvCamSelectionWriteCursor;
        ++g_recentConvCamSelectionWriteCursor;
        if (g_recentConvCamSelectionWriteCursor >= 4)
            g_recentConvCamSelectionWriteCursor = 0;
        if (g_recentConvCamSelectionReadCursor >= 4)
            g_recentConvCamSelectionReadCursor = 0;
    } else {
        entry->enabled = 1;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].domain = kConvDomainCrossAxis;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].index = 3;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].reserved = 4;
        g_recentConvCamSelectionReadCursor = g_recentConvCamSelectionWriteCursor;
        ++g_recentConvCamSelectionWriteCursor;
        if (g_recentConvCamSelectionWriteCursor >= 4)
            g_recentConvCamSelectionWriteCursor = 0;
        if (g_recentConvCamSelectionReadCursor >= 4)
            g_recentConvCamSelectionReadCursor = 0;
    }
    g_convActiveConversation[g_recentConvCamAnchorPairWriteCursor].anchorB = g_Conv.anchorCharaIdB;
    g_convActiveConversation[g_recentConvCamAnchorPairWriteCursor].anchorA = g_Conv.anchorCharaIdA;
    g_recentConvCamAnchorPairReadCursor = g_recentConvCamAnchorPairWriteCursor;
    ++g_recentConvCamAnchorPairWriteCursor;
    if (g_recentConvCamAnchorPairWriteCursor >= 3)
        g_recentConvCamAnchorPairWriteCursor = 0;
    if (g_recentConvCamAnchorPairReadCursor >= 3)
        g_recentConvCamAnchorPairReadCursor = 0;
}
#endif

bool convShouldFlipSide() {
    Vector3 frame;
    if (!g_Conv.activeCueIndex || !CONV_IsCameraEnabled())
        return false;
    if (g_convActiveConversation[g_recentConvCamAnchorPairReadCursor].anchorB == g_Conv.ryoCharaId)
        MatrixStack_WorldToYawFrame(&g_Conv.previousAnchorB, &g_Conv.previousAnchorA, &g_Conv.transitionStartEye, &frame);
    else
        MatrixStack_WorldToYawFrame(&g_Conv.previousAnchorA, &g_Conv.previousAnchorB, &g_Conv.transitionStartEye, &frame);
    if (frame.x >= 0.0f && g_Conv.sideFlipSign == -1)
        return true;
    if (frame.x < 0.0f && g_Conv.sideFlipSign == 1)
        return true;
    return false;
}

#if defined(SHENMUE_S1_SHC)
static int8_t convOtherParticipantOnPositiveZSide();
static const ConversationAuthorSetup *g_conversationAuthorSlots[32] = {
    &kConversationAuthorSetups[0], &kConversationAuthorSetups[1], &kConversationAuthorSetups[2], &kConversationAuthorSetups[3],
    &kConversationAuthorSetups[4], &kConversationAuthorSetups[5], &kConversationAuthorSetups[6], &kConversationAuthorSetups[7],
    &kConversationAuthorSetups[8], &kConversationAuthorSetups[9], &kConversationAuthorSetups[10], &kConversationAuthorSetups[11],
    &kConversationAuthorSetups[12], &kConversationAuthorSetups[13], &kConversationAuthorSetups[14], &kConversationAuthorSetups[15],
    &kConversationAuthorSetups[16], &kConversationAuthorSetups[17], &kConversationAuthorSetups[18], &kConversationAuthorSetups[19],
    &kConversationAuthorSetups[20], &kConversationAuthorSetups[21], &kConversationAuthorSetups[22], &kConversationAuthorSetups[23],
    &kConversationAuthorSetups[24], &kConversationAuthorSetups[25], &kConversationAuthorSetups[26], &kConversationAuthorSetups[27],
    &kConversationAuthorSetups[28], &kConversationAuthorSetups[29], &kConversationAuthorSetups[30], &kConversationAuthorSetups[31],
};
#endif

void UpdateConversationMirrorState() {
#if defined(SHENMUE_S1_SHC)
    const ConversationCameraCandidate *selection = &(g_recentConvCamSelections[g_recentConvCamSelectionReadCursor]);
    if ((int8_t)selection->domain == kConvDomainSameAxis) {
        if (((const ConversationSameAxisShot *)((const SHEN_BYTE *)&kConversationSameAxisShots +
                                                (int16_t)((int8_t)selection->index * sizeof(ConversationSameAxisShot))))->flippedSign == 1)
            g_Conv.sideFlipSign *= -1;
    } else if ((int8_t)selection->domain == kConvDomainCrossAxis) {
        const ConversationAuthorSetup *setup = g_conversationAuthorSlots[(int8_t)selection->index];
        if (setup->closeRange.flippedSign == 1)
            g_Conv.sideFlipSign *= -1;
    }
    if ((int8_t)convShouldFlipSide() == 1)
        g_Conv.sideFlipSign *= -1;

    if (!convOtherParticipantOnPositiveZSide()) {
        if (g_Conv.sideFlipSign == 1) {
            if (g_Conv.anchorCharaIdA == g_Conv.ryoCharaId)
                g_Conv.mirrorSign = 1;
            else
                g_Conv.mirrorSign = -1;
        } else if (g_Conv.sideFlipSign == -1) {
            if (g_Conv.anchorCharaIdA == g_Conv.ryoCharaId)
                g_Conv.mirrorSign = -1;
            else
                g_Conv.mirrorSign = 1;
        }
    } else {
        if (g_Conv.sideFlipSign == 1) {
            if (g_Conv.anchorCharaIdA == g_Conv.ryoCharaId)
                g_Conv.mirrorSign = -1;
            else
                g_Conv.mirrorSign = 1;
        } else if (g_Conv.sideFlipSign == -1) {
            if (g_Conv.anchorCharaIdA == g_Conv.ryoCharaId)
                g_Conv.mirrorSign = 1;
            else
                g_Conv.mirrorSign = -1;
        }
    }
    g_Conv.mirrorSecondaryEnabled = 1;
#else
    Vector3 other;
    bool ryoAnchorA;
    const ConversationCameraCandidate *selection = &(g_recentConvCamSelections[g_recentConvCamSelectionReadCursor]);
    bool flipped = false;
    if (selection->domain == kConvDomainSameAxis)
        flipped = kConversationSameAxisShots[selection->index].flippedSign == 1;
    else if (selection->domain == kConvDomainCrossAxis)
        flipped = kConversationAuthorSetups[selection->index].closeRange.flippedSign == 1;
    if (flipped)
        g_Conv.sideFlipSign = ((int8_t)(-g_Conv.sideFlipSign));
    if (convShouldFlipSide())
        g_Conv.sideFlipSign = ((int8_t)(-g_Conv.sideFlipSign));

    other = ConversationEntityPosition(g_Conv.selectedOtherParticipant);
    ApplyPrePassTransform(&other, &other);
    ryoAnchorA = g_Conv.anchorCharaIdA == g_Conv.ryoCharaId;
    g_Conv.mirrorSecondaryEnabled = 1;
    if (other.z > 0.0f) {
        if (g_Conv.sideFlipSign == 1)
            g_Conv.mirrorSign = ryoAnchorA ? -1 : 1;
        else if (g_Conv.sideFlipSign == -1)
            g_Conv.mirrorSign = ryoAnchorA ? 1 : -1;
    } else if (g_Conv.sideFlipSign == 1) {
        g_Conv.mirrorSign = ryoAnchorA ? 1 : -1;
    } else if (g_Conv.sideFlipSign == -1) {
        g_Conv.mirrorSign = ryoAnchorA ? -1 : 1;
    }
#endif
}

float ComputeConversationTransitionEase() {
    ConversationCameraState *const conv = &g_Conv;
    int16_t span;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    float frame;
#endif
    float spanFrames;
    float ratio;
    ++conv->transitionStepCounter;
    if (((int8_t)(conv->cueDoorInteractionFlags[conv->activeCueIndex])) == 1 && CONV_UpdateDoorInteractionReady() == 1 &&
        ((int8_t)(conv->doorInteractionTransitionArmed)) == 1) {
        conv->invertedCueSetup = 1;
        conv->doorInteractionTransitionArmed = 0;
        conv->conversationDeltaFrameCounter = conv->transitionStepCounter;
    }
    if (conv->invertedCueSetup && !g_freetalk_timer_complete_flag) {
        if (((int8_t)(conv->initialSideSelectionFlag)) == 1) {
            conv->initialSideSelectionFlag = 0;
            conv->inversionBaseCueIndex = conv->timelineCueIndex;
        }
        if (((int8_t)(conv->timelineCueIndex)) >= ((int8_t)(conv->inversionBaseCueIndex)) + 1) {
            conv->invertedCueSetup = 0;
            conv->activeCueBlendFrame = 0;
            conv->doorInteractionTransitionArmed = 1;
        }
    }
    span = ((int16_t)(conv->totalConversationDurationFrames30Hz - conv->conversationDeltaFrameCounter));
    if (span >= 60)
        span = 60;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (conv->doorInteractionTransitionArmed == 0) {
        const int16_t counter = conv->conversationFrameCounter;
        if (counter <= span) {
            int32_t ticks;
            ++conv->conversationFrameCounter;
            frame = (float)conv->conversationFrameCounter;
            ticks = g_framePresentationPermission;
            if (ticks > 0 && conv->conversationFrameCounter < span)
                frame += 0.2f * (float)ticks;
        } else {
            frame = (float)counter;
        }
    } else {
        conv->conversationFrameCounter = 0;
        frame = 0.0f;
    }
    spanFrames = (float)span;
    if (1.1920929e-07f > SHEN_FABS(spanFrames))
        ratio = 0.0f;
    else
        ratio = frame / spanFrames;
#else
    if (conv->doorInteractionTransitionArmed == 0) {
        if (conv->conversationFrameCounter <= span)
            ++conv->conversationFrameCounter;
    } else {
        conv->conversationFrameCounter = 0;
    }
    spanFrames = ((float)(span));
    if (1.1920929e-07f > SHEN_FABS(spanFrames))
        ratio = 0.0f;
    else
        ratio = ((float)(conv->conversationFrameCounter)) / spanFrames;
#endif
    return ConversationHalfCosineEase(ratio);
}

#if defined(SHENMUE_S1_SHC)
float ConversationHalfCosineEase(float ratio) {
    const float frame = ratio;
    return (1.0f - CosFixed((int32_t)((frame * 1474560.0f) / 45.0f) & 0xffff)) * 0.5f;
}

static void convAdvanceActiveCueBlendFrame() {
    if (g_Conv.activeCueBlendFrame <= g_Conv.activeCueDurationFrames30Hz)
        ++g_Conv.activeCueBlendFrame;
    if ((int8_t)g_Conv.invertedCueSetup == 1) {
        int16_t duration = g_Conv.activeCueDurationFrames30Hz;
        if (g_Conv.activeCueBlendFrame >= duration)
            g_Conv.activeCueBlendFrame = duration;
    }
}

float ComputeConversationCameraSlotSpanAlpha(int16_t duration) {
    const float transition = 0.6f;
    const float initialScale = 0.9f;
    float frame = (float)duration;
    float ratio;
    const float cueFrames = (float)g_Conv.activeCueDurationFrames30Hz;
    float offset;
    float value;
    float scale;
    int8_t type;
    int8_t spanIndex;

#if defined(SHENMUE_TARGET_S1_DC_EU)
    if (duration < g_Conv.activeCueDurationFrames30Hz) {
        const int32_t ticks = g_framePresentationPermission;
        if (ticks > 0)
            frame += 0.2f * (float)ticks;
    }
#endif
    ratio = frame / cueFrames;
    if ((int8_t)g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == kConvDomainDirect0 ||
        (int8_t)g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == kConvDomainDirect1) {
        if (ratio <= transition)
            value = initialScale * ConversationHalfCosineEase(ratio / transition);
        else
            value = SHEN_FMA(ConversationHalfCosineEase((frame - cueFrames * transition) / (cueFrames * (1.0f - transition))),
                             1.0f - initialScale, initialScale);
    } else {
        const float durationScale = cueFrames / 180.0f;
        if (durationScale >= 1.0f)
            value = ConversationHalfCosineEase(ratio);
        else
            value = durationScale * ConversationHalfCosineEase(ratio);
    }
    if (SHEN_FABS(value) < 1.1920929e-07f)
        value = 0.0f;

    type = kConvSpanNone;
    for (spanIndex = 0; spanIndex < 32; ++spanIndex) {
        if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == g_secondarySlotPathSpanEntries[spanIndex].domain &&
            g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex] == g_secondarySlotPathSpanEntries[spanIndex].slot)
            type = g_secondarySlotPathSpanEntries[spanIndex].type;
    }

    switch (type) {
    case kConvSpan00To25:
        offset = 0.0f;
        scale = 0.25f;
        break;
    case kConvSpan25To50:
        offset = 0.25f;
        scale = 0.25f;
        break;
    case kConvSpan50To75:
        offset = 0.5f;
        scale = 0.25f;
        break;
    case kConvSpan75To100:
        offset = 0.75f;
        scale = 0.25f;
        break;
    case kConvSpan00To75:
        offset = 0.0f;
        scale = 0.75f;
        break;
    case kConvSpan25To100:
        offset = 0.25f;
        scale = 0.75f;
        break;
    case kConvSpan00To50:
        offset = 0.0f;
        scale = 0.5f;
        break;
    case kConvSpan25To75:
        offset = 0.25f;
        scale = 0.5f;
        break;
    case kConvSpan50To100:
        offset = 0.5f;
        scale = 0.5f;
        break;
    case kConvSpan00To100:
    default:
        offset = 0.0f;
        scale = 1.0f;
        break;
    }
    return SHEN_FMA(value, scale, offset);
}
#endif

#if defined(SHENMUE_S1_SHC)
void shenCalcTargetForEntityAB_Neck() {
    Vector3 anchorA;
    Vector3 anchorB;
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, 4, &g_Conv.smoothedAnchorB);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, 4, &g_Conv.smoothedAnchorA);
    CHAR_GetPosition(g_Conv.anchorEntityB, &anchorB);
    CHAR_GetPosition(g_Conv.anchorEntityA, &anchorA);
    if (g_Conv.anchorCharaIdB == g_Conv.ryoCharaId) {
        g_Conv.smoothedAnchorB.x = anchorB.x;
        g_Conv.smoothedAnchorB.z = anchorB.z;
    } else if (g_Conv.anchorCharaIdA == g_Conv.ryoCharaId) {
        g_Conv.smoothedAnchorA.x = anchorA.x;
        g_Conv.smoothedAnchorA.z = anchorA.z;
    }
}

void convUpdateAnchorSmoothing() {
    float stopThreshold;
    float verticalScale;
    Vector3 offsetB;
    Vector3 offsetA;
    Vector3 anchorB;
    Vector3 anchorA;
    float ease;
    float horizontalThreshold;
    const float zero = 0.0f;
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &anchorB);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &anchorA);
    MatrixStack_WorldToYawFrame(&anchorB, &anchorA, &g_Conv.smoothedAnchorB, &offsetB);
    horizontalThreshold = 0.29999998f;
    verticalScale = CONV_IsCameraEnabled() ? 0.79999995f : horizontalThreshold;
    stopThreshold = 0.01f;
    if (!g_Conv.anchorBSmoothingActive) {
        if (SHEN_FABS(offsetB.x) > horizontalThreshold || SHEN_FABS(offsetB.y) > verticalScale * horizontalThreshold || SHEN_FABS(offsetB.z) > horizontalThreshold) {
            g_Conv.anchorBSmoothingActive = 1;
            g_Conv.anchorBSmoothingStartFrame = g_Conv.activeCueBlendFrame;
        }
    } else if (SHEN_FABS(offsetB.x) < stopThreshold && SHEN_FABS(offsetB.y) < stopThreshold && SHEN_FABS(offsetB.z) < stopThreshold) {
        g_Conv.anchorBSmoothingActive = 0;
    }
    if (g_Conv.anchorBSmoothingActive == 1)
        ++g_Conv.anchorBSmoothingProgressFrames;
    else
        g_Conv.anchorBSmoothingProgressFrames = 0;
    if (g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorBSmoothingStartFrame <= 0 || SHEN_FABS((float)(g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorBSmoothingStartFrame)) < 1.1920929e-7f)
        ease = zero;
    else
        ease = ConversationHalfCosineEase((float)g_Conv.anchorBSmoothingProgressFrames / (float)(g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorBSmoothingStartFrame));
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &offsetB);
    Vector3_CalculatePartialVectorSubtraction(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorB, &offsetB, ease);

    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &anchorA);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &anchorB);
    MatrixStack_WorldToYawFrame(&anchorA, &anchorB, &g_Conv.smoothedAnchorA, &offsetA);
    if (!g_Conv.anchorASmoothingActive) {
        if (SHEN_FABS(offsetA.x) > horizontalThreshold || SHEN_FABS(offsetA.y) > verticalScale * horizontalThreshold || SHEN_FABS(offsetA.z) > horizontalThreshold) {
            g_Conv.anchorASmoothingActive = 1;
            g_Conv.anchorASmoothingStartFrame = g_Conv.activeCueBlendFrame;
        }
    } else if (SHEN_FABS(offsetA.x) < stopThreshold && SHEN_FABS(offsetA.y) < stopThreshold && SHEN_FABS(offsetA.z) < stopThreshold) {
        g_Conv.anchorASmoothingActive = 0;
    }
    if (!g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex])
        g_Conv.anchorASmoothingActive = 0;
    if (g_Conv.anchorASmoothingActive == 1)
        ++g_Conv.anchorASmoothingProgressFrames;
    else
        g_Conv.anchorASmoothingProgressFrames = 0;
    if (g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorASmoothingStartFrame <= 0 || SHEN_FABS((float)(g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorASmoothingStartFrame)) < 1.1920929e-7f)
        ease = zero;
    else
        ease = ConversationHalfCosineEase((float)g_Conv.anchorASmoothingProgressFrames / (float)(g_Conv.activeCueDurationFrames30Hz - g_Conv.anchorASmoothingStartFrame));
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &offsetA);
    Vector3_CalculatePartialVectorSubtraction(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorA, &offsetA, ease);
}
#endif

bool shenConvCamIsAnchorBOnSameRyoZSideAsPairA() {
    Vector3 anchorB;
    Vector3 previous;
    Character *const previousAnchor = CHID_Find(CurrentMapControl()->scenarioTask, g_convActiveConversation[g_recentConvCamAnchorPairReadCursor].anchorB);
    anchorB = ConversationEntityPosition(g_Conv.anchorEntityB);
    previous = ConversationEntityPosition(previousAnchor);
    ApplyEntityTransformWithInverse(g_Conv.cachedRyo, &anchorB, &anchorB);
    ApplyEntityTransformWithInverse(g_Conv.cachedRyo, &previous, &previous);
    return 0.0f <= previous.z * anchorB.z;
}

bool shenConvCamShouldUseSecondaryRearParticipantShot() {
    const ConversationCameraAnchorPair *pair = &(g_convActiveConversation[g_recentConvCamAnchorPairReadCursor]);
    if (g_Conv.anchorCharaIdA != pair->anchorA || g_Conv.anchorCharaIdA != g_Conv.ryoCharaId || g_Conv.anchorCharaIdB == pair->anchorB)
        return false;
    if (g_recentConvCamSelections[g_recentConvCamSelectionReadCursor].domain != kConvDomainCrossAxis || !shenConvCamIsAnchorBOnSameRyoZSideAsPairA())
        return false;
    if (shenGetEntityQuadrant() != kQuadrantBackRight && shenGetEntityQuadrant() != kQuadrantBackLeft)
        return false;
    return g_Conv.activeCueIndex != 0;
}

#if !defined(SHENMUE_S1_SHC)
static int8_t convHasDistinctFlaggedParticipants();
static void convAdvanceActiveCueBlendFrame();
#endif

void CONV_UpdateCameraTimeline() {
    Vector3 eye;
    Vector3 target;
    Vector3 boneA;
    Vector3 boneB;
    const int32_t groupSize = 3;
    g_Conv.cachedRyo = (Character *)((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    g_Conv.dynamicInteractionCameraActive = 0;
    g_Conv.elapsedCueFrames30Hz = (((float)(g_conversationCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister)))) * 30.0f) / 12500000.0f;
    g_Conv.transitionEaseYaw = ComputeConversationTransitionEase();
    g_Conv.cueEndReached = 0;
    if (g_Conv.timelineCueIndex < g_Conv.conversationCueCount - 1 &&
        !(SHEN_FMA(30.0f, g_Conv.conversationCues[g_Conv.timelineCueIndex]->durationSeconds, -1.0f) > g_Conv.elapsedCueFrames30Hz))
        g_Conv.cueEndReached = 1;
    if (g_Conv.timelineCueIndex < g_Conv.conversationCueCount - 1 &&
        !(g_Conv.conversationCues[g_Conv.timelineCueIndex]->durationSeconds * 30.0f > g_Conv.elapsedCueFrames30Hz)) {
        g_conversationCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister));
        CAME_GetEyePosition(&g_Conv.transitionStartEye);
        CAME_GetTargetPosition(&g_Conv.transitionStartTarget);
        g_Conv.transitionStartFovAngle16 = CAME_GetFieldOfView();
        S1_COPY_VECTOR3(g_Conv.previousAnchorB, g_Conv.smoothedAnchorB);
        S1_COPY_VECTOR3(g_Conv.previousAnchorA, g_Conv.smoothedAnchorA);
        ++g_Conv.timelineCueIndex;
        if (!g_Conv.invertedCueSetup)
            g_Conv.activeCueBlendFrame = 0;
        g_Conv.anchorBSmoothingProgressFrames = 0;
        g_Conv.anchorBSmoothingStartFrame = 0;
        g_Conv.anchorASmoothingProgressFrames = 0;
        g_Conv.anchorASmoothingStartFrame = 0;
    }
    if (!g_Conv.invertedCueSetup)
        g_Conv.activeCueIndex = g_Conv.timelineCueIndex;
    g_Conv.activeCueDurationFrames30Hz = ((int16_t)(((int32_t)(g_Conv.conversationCues[g_Conv.activeCueIndex]->durationSeconds * 30.0f))));
    if (!g_Conv.activeCueBlendFrame) {
        ++g_Conv.cueStartCount;
        g_Conv.targetCollisionLockActive = 0;
        g_Conv.anchorBSmoothingActive = 0;
        g_Conv.anchorASmoothingActive = 0;
        g_Conv.autoFovWideningActive = 0;
        g_Conv.autoFovWidenAngle16 = 0;
        g_Conv.anchorCorrectionMagnitude = 0.0f;
        g_Conv.anchorCorrectionScale = 0.0f;
        g_Conv.anchorCorrectionHoldFlags = 0;
        IncrementCamCounter();
        convUpdateForParticipants(g_Conv.activeCueIndex, &g_Conv.cueParticipant0, &g_Conv.cueParticipant1);
        g_Conv.singleParticipantFallbackActive = 0;
        if (convHasDistinctFlaggedParticipants()) {
            g_Conv.singleParticipantFallbackActive = 0;
            ResolveConversationCameraParticipants();
            ResolveConvCamAnchorsFromSelectionHistory();
            UpdateConversationMirrorState();
            shenCalcTargetForEntityAB_Neck();
            g_Conv.anchorDistanceXZ = convAnchorDistanceXZ(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA);
            g_Conv.anchorHeightDelta = g_Conv.smoothedAnchorA.y - g_Conv.smoothedAnchorB.y;
            ResetConvCamCandidateAndPathSpanTables();
            BuildEligibleConversationCameraSlots();
            BuildEnabledConvCamCandidateList();
            SelectConversationCameraSlot();
            if (g_Conv.activeCueIndex && g_Conv.participantCount >= groupSize && shenConvCamShouldUseSecondaryRearParticipantShot() == 1)
                g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] = kConvDomainDirect0;
            shenCalcTargetForEntityAB_Neck();
            RecordConvCamSelectionHistory();
            g_Conv.cameraClearanceScale = GetTransformedDistanceBetweenTwoEntities();
        } else {
            g_Conv.singleParticipantFallbackActive = 1;
            g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] = kConvDomainSameAxis;
            ResetConvCamCandidateAndPathSpanTables();
            BuildEnabledConvCamCandidateList();
            SelectConversationCameraSlot();
        }
    }
    if (!g_Conv.singleParticipantFallbackActive) {
        if (g_Conv.participantCount < groupSize && !g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] && g_Conv.anchorCharaIdA == g_Conv.ryoCharaId)
            g_Conv.cachedRyo->renderOpacity = 0.0f;
        else
            g_Conv.cachedRyo->renderOpacity = 1.0f;
    } else
        g_Conv.cachedRyo->renderOpacity = 1.0f;
    if (!g_Conv.singleParticipantFallbackActive) {
        if (CONV_IsCameraEnabled()) {
            mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnRoot, &boneB);
            mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnRoot, &boneA);
            g_Conv.smoothedAnchorB.x = boneB.x;
            g_Conv.smoothedAnchorB.z = boneB.z;
            g_Conv.smoothedAnchorA.x = boneA.x;
            g_Conv.smoothedAnchorA.z = boneA.z;
        }
        convUpdateAnchorSmoothing();
        g_Conv.anchorDistanceXZ = convAnchorDistanceXZ(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA);
        g_Conv.anchorHeightDelta = g_Conv.smoothedAnchorA.y - g_Conv.smoothedAnchorB.y;
        convAdvanceActiveCueBlendFrame();
        g_Conv.activeCuePathAlpha = ComputeConversationCameraSlotSpanAlpha(g_Conv.activeCueBlendFrame);
        convBuildCamera(&eye, &target, g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex], g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex],
            g_Conv.activeCuePathAlpha);
        FinalizeWorldTransform(&target, &target, &eye, &eye, g_Conv.transitionEaseYaw, g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex]);
        convUpdateCameraCollisionLock(&eye, &eye);
        if (!g_Conv.suppressCameraApply)
            convUpdateCamera(&eye, &target, g_Conv.conversationFovAngle16);
    } else {
        g_Conv.anchorDistanceXZ = 1.0f;
        g_Conv.anchorHeightDelta = 0.0f;
        convAdvanceActiveCueBlendFrame();
        g_Conv.activeCuePathAlpha = ComputeConversationCameraSlotSpanAlpha(g_Conv.activeCueBlendFrame);
        convBuildCamera(&eye, &target, g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex], g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex],
            g_Conv.activeCuePathAlpha);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        if (!g_Conv.suppressCameraApply && (!CONV_IsCameraEnabled() || g_framePresentationPermission != 1)) {
#else
        if (!g_Conv.suppressCameraApply) {
#endif
            CAME_SetEyePosition(&eye);
            CAME_SetTargetPosition(&target);
            CAME_SetFieldOfView(g_Conv.conversationFovAngle16);
        }
    }
}

#if !defined(SHENMUE_S1_SHC)
static int8_t convHasDistinctFlaggedParticipants() {
    if (!cewpGetFlag(g_Conv.cueParticipant0) || !cewpGetFlag(g_Conv.cueParticipant1) || g_Conv.cueParticipant0 == g_Conv.cueParticipant1)
        return 0;
    return 1;
}

static void convAdvanceActiveCueBlendFrame() {
    if (g_Conv.activeCueBlendFrame <= g_Conv.activeCueDurationFrames30Hz)
        ++g_Conv.activeCueBlendFrame;
    if ((int8_t)g_Conv.invertedCueSetup == 1) {
        int16_t duration = g_Conv.activeCueDurationFrames30Hz;
        if (g_Conv.activeCueBlendFrame >= duration)
            g_Conv.activeCueBlendFrame = duration;
    }
}
#endif

void CONV_BeginCameraWork(const void *markers) {
    int8_t cue;
    register int32_t authorState;
    g_Conv.activeCueDurationFrames30Hz = 0;
    g_Conv.activeCueBlendFrame = 0;
    g_Conv.activeCuePathAlpha = 0.0f;
    g_Conv.anchorDistanceXZ = 0.0f;
    g_Conv.anchorBSmoothingProgressFrames = 0;
    g_Conv.anchorBSmoothingStartFrame = 0;
    g_Conv.anchorBSmoothingActive = 0;
    g_Conv.anchorASmoothingProgressFrames = 0;
    g_Conv.anchorASmoothingStartFrame = 0;
    g_Conv.anchorASmoothingActive = 0;
    g_Conv.doorInteractionTransitionArmed = 1;
    g_Conv.conversationFrameCounter = 0;
    g_Conv.conversationDeltaFrameCounter = 0;
    g_Conv.transitionEaseYaw = 0.0f;
    g_Conv.doorInteractionReadyFrameCount = 0;
    g_Conv.elapsedCueFrames30Hz = 0.0f;
    g_Conv.autoFovWideningActive = 0;
    g_Conv.autoFovWidenAngle16 = 0;
    g_Conv.anchorCorrectionHoldFlags = 0;
    g_Conv.mirrorSecondaryEnabled = 1;
    g_Conv.inversionBaseCueIndex = 0;
    g_Conv.compactedLeadCueBiasPending = 0;
    g_Conv.totalConversationDurationFrames30Hz = 0;
    g_Conv.transitionStepCounter = 0;
    g_Conv.initialSideSelectionFlag = 1;
    g_Conv.invertedCueSetup = 0;
    g_Conv.dynamicInteractionCameraActive = 0;
    g_Conv.singleParticipantFallbackActive = 0;
    g_Conv.targetCollisionLockActive = 0;
    g_Conv.cueEndReached = 0;
    authorState = CAME_GetAuthorGameState();
    if (authorState == 6 || authorState == 8)
        return;

    convUpdateCharaSeqVisibility();
    g_Conv.cachedRyo = (Character *)((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!g_Conv.cachedRyo)
        return;
    g_Conv.conversationCueLoadPtr = ((ScntConversationCue *)(((void *)(markers))));
    convCompactCueStream(((ScntConversationCue *)(((void *)(markers)))));
    g_Conv.conversationCueLoadPtr = (&g_scntConversationCueBuffer[0]);
    convLoadCueStream();
    g_Conv.activeCueIndex = 0;
    g_Conv.preserveInitialParticipantOrder = ((uint8_t)(SCNF_GetConversationCueFlag()));
    g_conversationCameraControlState = 0;
    g_conversationCameraFollowOverride = 0;
    g_Conv.suppressCameraApply = 0;
    for (cue = 0; cue < g_Conv.conversationCueCount; ++cue)
        g_Conv.cueDoorInteractionFlags[cue] = 0;

    if (!g_Conv.cueStartCount) {
        convUpdateForParticipants(0, &g_Conv.cueParticipant0, &g_Conv.cueParticipant1);
        if (SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                g_Conv.cueParticipant0) == SHEN_NAME4('D', 'O', 'O', 'R') ||
            SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                g_Conv.cueParticipant1) == SHEN_NAME4('D', 'O', 'O', 'R')) {
            if (!convGetCueParticipantSign()) {
                g_Conv.sideFlipSign = 1;
                g_Conv.mirrorSign = 1;
            } else {
                g_Conv.sideFlipSign = -1;
                g_Conv.mirrorSign = -1;
            }
        } else {
            CHAR_GetPosition(g_Conv.cachedRyo, &g_Conv.initialRyoWorldPos);
            g_Conv.initialRyoYaw = CHAR_GetLocalYaw(g_Conv.cachedRyo);
            g_Conv.mirrorSign = ChooseConversationSideSignByCollision();
            if (g_Conv.mirrorSign == 1)
                g_Conv.sideFlipSign = 1;
            else
                g_Conv.sideFlipSign = -1;
        }
        if (SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                g_Conv.cueParticipant0) == SHEN_NAME4('T', 'O', 'S', 'K') ||
            SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                g_Conv.cueParticipant1) == SHEN_NAME4('T', 'O', 'S', 'K')) {
            g_Conv.sideFlipSign = 1;
            g_Conv.mirrorSign = 1;
        }
        g_Conv.initialCueAnchorOverride = 1;
    } else {
        g_Conv.initialCueAnchorOverride = 0;
    }

    UpdateSubsTime();
    g_conversationCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister));
    g_conversationStartTicks = *((volatile uint32_t *)(kTimerCounterRegister));
    SetNewAuthorGameState(9);
    g_Conv.conversationActive = 1;
    g_Conv.activeCueIndex = 0;
    g_Conv.timelineCueIndex = 0;
    CAME_SetConversationInactive(0);
    CAME_SetOverrideActive(1);
    CAME_GetEyePosition(&g_Conv.transitionStartEye);
    CAME_GetTargetPosition(&g_Conv.transitionStartTarget);
    g_Conv.transitionStartFovAngle16 = CAME_GetFieldOfView();
    for (cue = 0; cue < g_Conv.conversationCueCount; ++cue)
        g_Conv.totalConversationDurationFrames30Hz += (int16_t)(int32_t)(g_Conv.conversationCues[cue]->durationSeconds * 30.0f);
    CONV_UpdateCameraTimeline();
}

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

#if !MATCHING
void ApplyConvCamDoorInteractionCueFilter();
void ApplyConvCamStaticDoorActorFilter();
void DisableConvCamCandidateSlot(int8_t domain, int8_t index);
#endif
ConversationCameraCandidate g_enabledConvCamSlotCandidates[kConvCandidateCount] = SHEN_ZERO;
int8_t g_enabledConvCamCandidateCount = 0;
int8_t g_enabledPrimaryConvCamCandidateCount = 0;
int8_t g_enabledSecondaryConvCamCandidateCount = 0;

#if !defined(SHENMUE_S1_SHC)
void RecordConvCamSelectionHistory() {
    ConversationCameraCandidate *const entry = &g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor];
    int8_t domain = (int8_t)g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex];
    if (domain == kConvDomainSameAxis || domain == kConvDomainCrossAxis) {
        entry->enabled = 1;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].domain = g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex];
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].index = g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex];
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].reserved = 4;
        g_recentConvCamSelectionReadCursor = g_recentConvCamSelectionWriteCursor;
        ++g_recentConvCamSelectionWriteCursor;
        if (g_recentConvCamSelectionWriteCursor >= 4)
            g_recentConvCamSelectionWriteCursor = 0;
        if (g_recentConvCamSelectionReadCursor >= 4)
            g_recentConvCamSelectionReadCursor = 0;
    } else {
        entry->enabled = 1;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].domain = kConvDomainCrossAxis;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].index = 3;
        g_recentConvCamSelections[g_recentConvCamSelectionWriteCursor].reserved = 4;
        g_recentConvCamSelectionReadCursor = g_recentConvCamSelectionWriteCursor;
        ++g_recentConvCamSelectionWriteCursor;
        if (g_recentConvCamSelectionWriteCursor >= 4)
            g_recentConvCamSelectionWriteCursor = 0;
        if (g_recentConvCamSelectionReadCursor >= 4)
            g_recentConvCamSelectionReadCursor = 0;
    }
    g_convActiveConversation[g_recentConvCamAnchorPairWriteCursor].anchorB = g_Conv.anchorCharaIdB;
    g_convActiveConversation[g_recentConvCamAnchorPairWriteCursor].anchorA = g_Conv.anchorCharaIdA;
    g_recentConvCamAnchorPairReadCursor = g_recentConvCamAnchorPairWriteCursor;
    ++g_recentConvCamAnchorPairWriteCursor;
    if (g_recentConvCamAnchorPairWriteCursor >= 3)
        g_recentConvCamAnchorPairWriteCursor = 0;
    if (g_recentConvCamAnchorPairReadCursor >= 3)
        g_recentConvCamAnchorPairReadCursor = 0;
}
#endif

#if !defined(SHENMUE_S1_SHC)
void shenCalcTargetForEntityAB_Neck() {
    Vector3 anchorA;
    Vector3 anchorB;
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, 4, &g_Conv.smoothedAnchorB);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, 4, &g_Conv.smoothedAnchorA);
    CHAR_GetPosition(g_Conv.anchorEntityB, &anchorB);
    CHAR_GetPosition(g_Conv.anchorEntityA, &anchorA);
    if (g_Conv.anchorCharaIdB == g_Conv.ryoCharaId) {
        g_Conv.smoothedAnchorB.x = anchorB.x;
        g_Conv.smoothedAnchorB.z = anchorB.z;
    } else if (g_Conv.anchorCharaIdA == g_Conv.ryoCharaId) {
        g_Conv.smoothedAnchorA.x = anchorA.x;
        g_Conv.smoothedAnchorA.z = anchorA.z;
    }
}

float ConversationHalfCosineEase(float ratio) {
    const uint16_t angle = ((int32_t)((ratio * 1474560.0f) / 45.0f) & 0xffff);
    return (1.0f - CosFixed(angle)) * 0.5f;
}

float ComputeConversationCameraSlotSpanAlpha(int16_t duration) {
    const uint8_t activeCue = g_Conv.activeCueIndex;
    const uint8_t domain = g_Conv.cueCameraSlotTable.domains[activeCue];
    const float frame = ((float)(duration));
    const float cueFrames = ((float)(g_Conv.activeCueDurationFrames30Hz));
    const float ratio = frame / cueFrames;
    float value = 0.0f;
    uint8_t type;
    int32_t spanIndex;
    if (((uint8_t)(domain - kConvDomainDirect0)) <= 1) {
        constexpr float transition = 0.59999996f;
        constexpr float finalScale = 0.100000024f;
        constexpr float initialScale = 0.9f;
        if (ratio > transition)
            value = SHEN_FMA(ConversationHalfCosineEase((frame - cueFrames * transition) / (cueFrames * 0.40000004f)), finalScale, initialScale);
        else
            value = ConversationHalfCosineEase(ratio / transition) * initialScale;
    } else {
        const float scale = cueFrames / 180.0f;
        value = scale < 1.0f ? ConversationHalfCosineEase(ratio) * scale : ConversationHalfCosineEase(ratio);
    }
    if (SHEN_FABS(value) < 1.1920929e-07f)
        value = 0.0f;
    type = kConvSpanNone;
    for (spanIndex = 0; spanIndex < 32; ++spanIndex) {
        const ConversationCameraPathSpan *span = &(g_secondarySlotPathSpanEntries[spanIndex]);
        if (domain == span->domain && g_Conv.cueCameraSlotTable.slots[activeCue] == span->slot)
            type = span->type;
    }
    return SHEN_FMA(kConversationSpanScale[type], value, kConversationSpanOffset[type]);
}
#endif

void HandleDynamicInteractionState() {
    Vector3 eye;
    Vector3 target;
    int8_t rebuild;
    g_Conv.dynamicInteractionCameraActive = 1;
    g_Conv.singleParticipantFallbackActive = 0;
    g_Conv.cachedRyo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (g_Conv.activeCueBlendFrame >= g_Conv.activeCueDurationFrames30Hz)
        g_Conv.activeCueBlendFrame = g_Conv.activeCueDurationFrames30Hz;
    g_Conv.cueParticipant0 = g_Conv.participantEntities[0];
    g_Conv.cueParticipant1 = g_Conv.participantEntities[1];
    g_Conv.ryoCharaId = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cachedRyo);
    if (g_Conv.cueParticipant0 == g_Conv.cachedRyo) {
        g_Conv.selectedOtherParticipant = g_Conv.cueParticipant1;
        g_Conv.selectedOtherCharaId =
            SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cueParticipant1);
    } else {
        g_Conv.selectedOtherParticipant = g_Conv.cueParticipant0;
        g_Conv.selectedOtherCharaId =
            SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cueParticipant0);
    }
    g_Conv.anchorEntityB = g_Conv.participantEntities[0];
    g_Conv.anchorEntityA = g_Conv.participantEntities[1];
    g_Conv.anchorCharaIdB = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityB);
    g_Conv.anchorCharaIdA = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.anchorEntityA);
    g_Conv.mirrorSecondaryEnabled = 1;
    if (!g_Conv.activeCueBlendFrame) {
        shenCalcTargetForEntityAB_Neck();
        g_Conv.anchorDistanceXZ = convAnchorDistanceXZ(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA);
        g_Conv.anchorHeightDelta = g_Conv.smoothedAnchorA.y - g_Conv.smoothedAnchorB.y;
        if (g_Conv.scriptedCameraSlotOverride == 0) {
            g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] = kConvDomainSameAxis;
            rebuild = 1;
        } else if (g_Conv.scriptedCameraSlotOverride == 1) {
            g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] = kConvDomainCrossAxis;
            rebuild = 1;
        } else if (g_Conv.scriptedCameraSlotOverride >= 512) {
            g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] = kConvDomainCrossAxis;
            g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex] = ((uint8_t)(g_Conv.scriptedCameraSlotOverride));
            rebuild = 0;
        } else {
            g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex] = ((uint8_t)(g_Conv.scriptedCameraSlotOverride));
            rebuild = 0;
        }
        if (rebuild) {
            ResetConvCamCandidateAndPathSpanTables();
            BuildEligibleConversationCameraSlots();
            BuildEnabledConvCamCandidateList();
            SelectConversationCameraSlot();
            RecordConvCamSelectionHistory();
        }
    }
    convUpdateAnchorSmoothing();
    g_Conv.anchorDistanceXZ = convAnchorDistanceXZ(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA);
    g_Conv.anchorHeightDelta = g_Conv.smoothedAnchorA.y - g_Conv.smoothedAnchorB.y;
    convAdvanceActiveCueBlendFrame();
    g_Conv.activeCuePathAlpha = ComputeConversationCameraSlotSpanAlpha(g_Conv.activeCueBlendFrame);
    convBuildCamera(&eye, &target, g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex], g_Conv.cueCameraSlotTable.slots[g_Conv.activeCueIndex],
        g_Conv.activeCuePathAlpha);
    convUpdateCamera(&eye, &target, g_Conv.conversationFovAngle16);
}

int32_t convShouldComputeBetweenTwoEntities() {
    return 0;
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(FlushConversationEpsilon)
#endif
float FlushConversationEpsilon(float value) {
    return SHEN_FABS(value) < kConvEpsilon ? 0.0f : value;
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(BlendConversationValue)
#endif
float BlendConversationValue(float from, float to, float alpha) {
    const float delta = from - to;
    return SHEN_FABS(delta) >= kConvEpsilon ? from - delta * alpha : from;
}

Vector3 ConversationBonePosition(Character *character, int32_t nodeId) {
    Vector3 position = SHEN_ZERO;
    mtwkGetCharaBonePosition(character, nodeId, &position);
    return position;
}

#define CONV_INVERSE_FRAME(translation, angle, source, destination) \
    do { \
        Matrix4x4 inverse; \
        PushUnitMatrix(); \
        TranslateVector(translation); \
        CONV_MATRIX(RotateAroundY_Wrapper)(angle); \
        GetMatrix(&inverse); \
        InvertMatrix(&inverse); \
        CONV_MATRIX(Pop)(1); \
        PushUnitMatrix(); \
        LoadMatrix(&inverse); \
        CONV_TRANSFORM_POINT(*(source), *(destination)); \
        CONV_MATRIX(Pop)(1); \
    } while (0)

#if !defined(SHENMUE_S1_SHC)
void TransformPointByInverseYawFrame(SHEN_CREF(Vector3) origin, int32_t yaw, SHEN_CREF(Vector3) input, Vector3 *output) {
    CONV_INVERSE_FRAME(&origin, (uint16_t)yaw, &input, output);
}

uint16_t ConversationPairYaw(SHEN_CREF(Vector3) pointA, SHEN_CREF(Vector3) pointB) {
    return Shenmue_Atan2Fixed(pointA.x - pointB.x, pointA.z - pointB.z);
}
#endif

void ApplyEntityTransformWithInverse(Character *character, const Vector3 *input, Vector3 *output) {
    Vector3 origin;
    CHAR_GetPosition(character, &origin);
#if defined(SHENMUE_S1_SHC)
    CONV_INVERSE_FRAME(&origin, CHAR_GetLocalYaw(character), input, output);
#else
    TransformPointByInverseYawFrame(origin, character ? character->entity.node.rotation.y : 0, *input, output);
#endif
}

void TransformConversationLocalPointForChara(Character *character, const Vector3 *input, Vector3 *output) {
    Vector3 origin;
    mtwkGetCharaBonePosition(character, 4, &origin);
    PushUnitMatrix();
    TranslateVector(&origin);
    CONV_MATRIX(RotateAroundY_Wrapper)(CHAR_GetLocalYaw(character));
    CONV_TRANSFORM_POINT(*input, *output);
    CONV_MATRIX(Pop)(1);
}

void TransformForEntity(Character *character, const Vector3 *input, Vector3 *output) {
    Vector3 origin;
#if defined(SHENMUE_S1_SHC)
    mtwkGetCharaBonePosition(character, kMotnHeadBase, &origin);
    CONV_INVERSE_FRAME(&origin, CHAR_GetLocalYaw(character), input, output);
#else
    origin = ConversationBonePosition(character, kMotnHeadBase);
    TransformPointByInverseYawFrame(origin, character ? character->entity.node.rotation.y : 0, *input, output);
#endif
}

void Vector3_ApplyTransRotY(const Vector3 *pointA, const Vector3 *pointB, const Vector3 *localPoint, Vector3 *output) {
#if defined(SHENMUE_S1_SHC)
    PushUnitMatrix();
    TranslateVector(pointA);
    CONV_MATRIX(RotateAroundY_Wrapper)(Shenmue_Atan2Fixed(pointA->x - pointB->x, pointA->z - pointB->z));
    CONV_TRANSFORM_POINT(*localPoint, *output);
    CONV_MATRIX(Pop)(1);
#else
    Vector3 local;
    uint16_t yaw;
    local = *localPoint;
    PushUnitMatrix();
    CONV_MATRIX(preTranslate)(pointA->x, pointA->y, pointA->z);
    yaw = ConversationPairYaw(*pointA, *pointB);
    CONV_MATRIX(RotateAroundY_Wrapper)(yaw);
    CONV_TRANSFORM_POINT(local, *output);
    CONV_MATRIX(Pop)(1);
#endif
}

void MatrixStack_WorldToYawFrame(const Vector3 *pointA, const Vector3 *pointB, const Vector3 *input, Vector3 *output) {
#if defined(SHENMUE_S1_SHC)
    CONV_INVERSE_FRAME(pointA, Shenmue_Atan2Fixed(pointA->x - pointB->x, pointA->z - pointB->z), input, output);
#else
    Vector3 origin;
    origin = *pointA;
    TransformPointByInverseYawFrame(origin, ConversationPairYaw(*pointA, *pointB), *input, output);
#endif
}

static void ApplyPrePassTransform(const Vector3 *localPoint, Vector3 *worldPoint) {
#if defined(SHENMUE_S1_SHC)
    CONV_INVERSE_FRAME(&g_Conv.initialRyoWorldPos, g_Conv.initialRyoYaw, localPoint, worldPoint);
#else
    TransformPointByInverseYawFrame(g_Conv.initialRyoWorldPos, g_Conv.initialRyoYaw, *localPoint, worldPoint);
#endif
}

#undef CONV_INVERSE_FRAME

bool CheckAngleDifference() {
    Vector3 ryoHead;
    Vector3 forward;
    int32_t angle;
#if defined(SHENMUE_S1_SHC)
    mtwkGetCharaBonePosition(g_Conv.cachedRyo, kMotnHeadBase, &ryoHead);
#else
    ryoHead = ConversationBonePosition(g_Conv.cachedRyo, kMotnHeadBase);
#endif
    ApplyEntityTransformWithInverse(g_Conv.selectedOtherParticipant, &ryoHead, &ryoHead);
#if defined(SHENMUE_S1_SHC)
    ryoHead.y = 0.0f;
#endif
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = -1.0f;
#if !defined(SHENMUE_S1_SHC)
    ryoHead.y = 0.0f;
#endif
    angle = Vector3_AngleBetween(&ryoHead, &forward);
    if (angle > 16384)
        return false;
    return true;
}

static bool IsInteractionCueOutsideForwardArc() {
    int32_t angle;
#if defined(SHENMUE_S1_SHC)
    Vector3 cue;
    Vector3 ryo;
    Vector3 other;
    Vector3 forward;
    CHAR_GetPosition(g_Conv.cachedRyo, &ryo);
    CHAR_GetPosition(g_Conv.selectedOtherParticipant, &other);
#else
    Vector3 forward;
    Vector3 ryo;
    Vector3 other;
    Vector3 cue = SHEN_ZERO;
    ryo = ConversationEntityPosition(g_Conv.cachedRyo);
    other = ConversationEntityPosition(g_Conv.selectedOtherParticipant);
#endif
    MatrixStack_WorldToYawFrame(&ryo, &other, &g_Conv.interactionCueLocation, &cue);
#if defined(SHENMUE_S1_SHC)
    cue.y = 0.0f;
#endif
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = -1.0f;
#if !defined(SHENMUE_S1_SHC)
    cue.y = 0.0f;
#endif
    angle = Vector3_AngleBetween(&forward, &cue);
    if (angle > 21845)
        return true;
    return false;
}

void Vector3_CalculatePartialVectorSubtraction(Vector3 *output, const Vector3 *from, const Vector3 *to, float alpha) {
    const float blend = FlushConversationEpsilon(alpha);
    output->x = BlendConversationValue(from->x, to->x, blend);
    output->y = BlendConversationValue(from->y, to->y, blend);
    output->z = BlendConversationValue(from->z, to->z, blend);
}

int32_t Vector3_AngleBetween(const Vector3 *a, const Vector3 *b) {
#if defined(SHENMUE_S1_SHC)
    return acos_fixed16(njInnerProduct(a, b) / (njScalor(a) * njScalor(b)));
#else
    const float dot = njInnerProduct(a, b);
    const float lengthA = njScalor(a);
    const float lengthB = njScalor(b);
    const float cosine = dot / (lengthA * lengthB);
    if (SHEN_FABS(cosine) > 1.0f)
        return 0;
    return (0x4000U - ArcSinFixed(cosine)) & 0xffffU;
#endif
}

#if defined(SHENMUE_S1_SHC)
static int8_t convOtherParticipantOnPositiveZSide() {
    Vector3 position;
    CHAR_GetPosition(g_Conv.selectedOtherParticipant, &position);
    ApplyPrePassTransform(&position, &position);
    if (position.z > 0.0f)
        return 1;
    return 0;
}
#endif

float ConversationSmoothingEase(int16_t progress, int32_t span) {
    if (span <= 0 || SHEN_FABS(((float)(span))) < kConvEpsilon)
        return 0.0f;
    return ConversationHalfCosineEase(((float)(progress)) / ((float)(span)));
}

void ComputeCorrectedPointPosition(
    const Vector3 *anchorA, const Vector3 *anchorB, const Vector3 *pointA, const Vector3 *pointB, const Vector3 *input, Vector3 *output, float scale) {
#if defined(SHENMUE_S1_SHC)
    ConversationCameraState *conv;
    Vector3 anchored;
    Vector3 origin;
    Vector3 direction;
    Vector3 corrected;
    float magnitude;
    float x;
    float z;
    MatrixStack_WorldToYawFrame(pointA, pointB, input, &origin);
    conv = &g_Conv;
    x = origin.x;
    z = origin.z;
    magnitude = SHEN_SQRT(SHEN_FMA(x, x, z * z));
    if (!(scale < magnitude)) {
        direction.x = origin.x / magnitude;
        direction.z = origin.z / magnitude;
        direction.y = origin.y;
        origin.x = direction.x * scale;
        origin.z = direction.z * scale;
        origin.y = direction.y;
        Vector3_ApplyTransRotY(pointA, pointB, &origin, &corrected);
        MatrixStack_WorldToYawFrame(anchorA, anchorB, &corrected, &anchored);
        magnitude = SHEN_SQRT(SHEN_FMA(anchored.x, anchored.x, anchored.z * anchored.z));
        if (!CONV_IsCameraEnabled() && conv->anchorCorrectionMagnitude > magnitude)
            conv->anchorCorrectionHoldFlags = 1;
        if ((int8_t)conv->anchorCorrectionHoldFlags == 1) {
            origin.x = direction.x * conv->anchorCorrectionScale;
            origin.z = direction.z * conv->anchorCorrectionScale;
            origin.y = direction.y;
            Vector3_ApplyTransRotY(pointA, pointB, &origin, &corrected);
        } else {
            conv->anchorCorrectionMagnitude = magnitude;
            conv->anchorCorrectionScale = scale;
        }
        *output = corrected;
    } else if ((int8_t)conv->anchorCorrectionHoldFlags == 1) {
        direction.x = origin.x / magnitude;
        direction.z = origin.z / magnitude;
        direction.y = origin.y;
        origin.x = direction.x * conv->anchorCorrectionScale;
        origin.z = direction.z * conv->anchorCorrectionScale;
        origin.y = direction.y;
        Vector3_ApplyTransRotY(pointA, pointB, &origin, &corrected);
        *output = corrected;
    } else {
        *output = *input;
    }
#else
    Vector3 origin = SHEN_ZERO;
    float magnitude;
    float directionX = 0.0f;
    float directionZ = 0.0f;
    Vector3 corrected = SHEN_ZERO;
    MatrixStack_WorldToYawFrame(pointA, pointB, input, &origin);
    magnitude = SHEN_SQRT(SHEN_FMA(origin.x, origin.x, origin.z * origin.z));
    if (scale < magnitude) {
        if (g_Conv.anchorCorrectionHoldFlags != 1) {
            *output = *input;
            return;
        }
        directionX = origin.x / magnitude;
        directionZ = origin.z / magnitude;
    } else {
        Vector3 anchored = SHEN_ZERO;
        bool computeBetweenTwoEntities;
        directionZ = origin.z / magnitude;
        directionX = origin.x / magnitude;
        origin.z = directionZ * scale;
        origin.x = directionX * scale;
        Vector3_ApplyTransRotY(pointA, pointB, &origin, &corrected);
        MatrixStack_WorldToYawFrame(anchorA, anchorB, &corrected, &anchored);
        magnitude = SHEN_SQRT(SHEN_FMA(anchored.x, anchored.x, anchored.z * anchored.z));
        computeBetweenTwoEntities = CONV_IsCameraEnabled() != 0;
        if ((computeBetweenTwoEntities || !(g_Conv.anchorCorrectionMagnitude > magnitude)) && g_Conv.anchorCorrectionHoldFlags != 1) {
            g_Conv.anchorCorrectionMagnitude = magnitude;
            g_Conv.anchorCorrectionScale = scale;
            *output = corrected;
            return;
        }
        if (!computeBetweenTwoEntities && g_Conv.anchorCorrectionMagnitude > magnitude)
            g_Conv.anchorCorrectionHoldFlags = 1;
    }
    origin.x = g_Conv.anchorCorrectionScale * directionX;
    origin.z = g_Conv.anchorCorrectionScale * directionZ;
    Vector3_ApplyTransRotY(pointA, pointB, &origin, &corrected);
    *output = corrected;
#endif
}

static void TransformConversationCamera(const Vector3 *localEye, const Vector3 *localTarget, Vector3 *eye, Vector3 *target, int8_t domain);

void convBuildCamera(Vector3 *eye, Vector3 *target, uint8_t domain, uint8_t slot, float pathAlpha) {
    Vector3 localEye;
    Vector3 localTarget;
    shenBuildConversationCameraLocalTargetEyeAndFov(&localEye, &localTarget, domain, slot, pathAlpha);
    TransformConversationCamera(&localEye, &localTarget, eye, target, domain);
}

static void TransformConversationCamera(const Vector3 *localEye, const Vector3 *localTarget, Vector3 *eye, Vector3 *target, int8_t domain) {
    switch (domain) {
    case kConvDomainSameAxis:
        if (g_Conv.singleParticipantFallbackActive) {
            TransformConversationLocalPointForChara(g_Conv.cachedRyo, localTarget, target);
            TransformConversationLocalPointForChara(g_Conv.cachedRyo, localEye, eye);
        } else {
            Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA, localTarget, target);
            Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA, localEye, eye);
        }
        break;
    case kConvDomainCrossAxis:
    case kConvDomainCrossAxisSpan:
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA, localTarget, target);
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, localEye, eye);
        break;
    case kConvDomainDirect0:
    case kConvDomainDirect1:
        *eye = *localEye;
        *target = *localTarget;
        break;
    }
}

void convUpdateCamera(Vector3 *eye, Vector3 *target, int32_t fieldOfView) {
    Vector3 anchorA;
    Vector3 anchorB;
    float scale;
    register float clearance;
    float ground;
    float minimumHeight;
#if defined(SHENMUE_S1_SHC)
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &anchorB);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &anchorA);
#else
    anchorB = ConversationBonePosition(g_Conv.anchorEntityB, kMotnHeadBase);
    anchorA = ConversationBonePosition(g_Conv.anchorEntityA, kMotnHeadBase);
#endif
    if (!g_Conv.anchorCorrectionHoldFlags) {
        g_Conv.anchorBCorrectionRef = anchorB;
        g_Conv.anchorACorrectionRef = anchorA;
    }
#if defined(SHENMUE_S1_SHC)
    scale = g_Conv.cameraClearanceScale * 1.1f;
#else
    scale = g_Conv.cameraClearanceScale * 1.0999999f;
#endif
    if (!g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex]) {
        ComputeCorrectedPointPosition(
            &g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA, &g_Conv.anchorBCorrectionRef, &g_Conv.anchorACorrectionRef, eye, eye, scale);
    } else {
        ComputeCorrectedPointPosition(
            &g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, &g_Conv.anchorACorrectionRef, &g_Conv.anchorBCorrectionRef, eye, eye, scale);
    }
#if defined(SHENMUE_S1_SHC)
    clearance = !CheckPositionDifference() || CheckAngleDifference() ? 0.6f : 0.9f;
    ground = mapUpdateIntersectionStateAtLocalPoint(eye);
#else
    clearance = !CheckPositionDifference() || CheckAngleDifference() ? 0.59999996f : 0.9f;
    ground = MapProbe_UpdateIntersectionStateAtPoint(eye);
#endif
    minimumHeight = ground + clearance;
    if (minimumHeight > eye->y)
        eye->y = minimumHeight;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (!CONV_IsCameraEnabled() || g_framePresentationPermission != 1) {
        CAME_SetEyePosition(eye);
        CAME_SetTargetPosition(target);
    }
#else
    CAME_SetEyePosition(eye);
    CAME_SetTargetPosition(target);
#endif
    UpdateConversationAutoFov(eye, target);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (!CONV_IsCameraEnabled() || g_framePresentationPermission != 1)
        CAME_SetFieldOfView(fieldOfView);
#else
    CAME_SetFieldOfView(fieldOfView);
#endif
}

void UpdateConversationAutoFov(Vector3 *eye, Vector3 *target) {
#if defined(SHENMUE_S1_SHC)
    Matrix4x4 view;
    Vector3 anchorA;
    Vector3 anchorB;
    Vector3 screenA;
    Vector3 screenB;
    float deltaZX[2];
    float projection;
    int32_t maxFov;

    PushUnitMatrix();
    TranslateVector(eye);
    CONV_MATRIX(RotateAroundY_Wrapper)(Shenmue_Atan2Fixed(eye->x - target->x, eye->z - target->z));
    deltaZX[1] = eye->x - target->x;
    deltaZX[0] = eye->z - target->z;
    CONV_MATRIX(RotateAroundX_Wrapper)(Shenmue_Atan2Fixed(target->y - eye->y, SHEN_SQRT(deltaZX[1] * deltaZX[1] + deltaZX[0] * deltaZX[0])));
    GetMatrix(&view);
    InvertMatrix(&view);
    CONV_MATRIX(Pop)(1);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityB, kMotnHeadBase, &anchorB);
    mtwkGetCharaBonePosition(g_Conv.anchorEntityA, kMotnHeadBase, &anchorA);
    PushUnitMatrix();
    LoadMatrix(&view);
    CONV_TRANSFORM_POINT(anchorB, anchorB);
    CONV_TRANSFORM_POINT(anchorA, anchorA);
    CONV_MATRIX(Pop)(1);

    g_Conv.conversationFovAngle16 += g_Conv.autoFovWidenAngle16;
    projection = 320.0f / TanFixed(g_Conv.conversationFovAngle16 / 2);
    screenA.x = anchorA.x * projection / SHEN_SQRT(anchorA.z * anchorA.z);
    screenA.y = anchorA.y * projection / SHEN_SQRT(anchorA.z * anchorA.z);
    screenB.x = anchorB.x * projection / SHEN_SQRT(anchorB.z * anchorB.z);
    screenB.y = anchorB.y * projection / SHEN_SQRT(anchorB.z * anchorB.z);
    maxFov = 12743;
    if ((int8_t)g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == kConvDomainCrossAxis) {
        if (CONV_IsCameraEnabled()) {
            if (SHEN_FABS(screenA.x) > 383.99997f || SHEN_FABS(screenA.y) > 287.99997f) {
                if (!g_Conv.autoFovWideningActive)
                    g_Conv.autoFovWideningActive = 1;
            }
            if (SHEN_FABS(screenA.x) <= 303.99997f && SHEN_FABS(screenA.y) <= 227.999985f) {
                if ((int8_t)g_Conv.autoFovWideningActive == 1)
                    g_Conv.autoFovWideningActive = 0;
            }
            if (g_Conv.autoFovWideningActive && g_Conv.conversationFovAngle16 <= maxFov)
                g_Conv.autoFovWidenAngle16 += 60;
        }
    } else if (g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == kConvDomainSameAxis && !g_Conv.cueDoorInteractionFlags[g_Conv.activeCueIndex]) {
        if (SHEN_FABS(screenB.x) > 320.0f || SHEN_FABS(screenB.y) > 240.0f) {
            if (!g_Conv.autoFovWideningActive)
                g_Conv.autoFovWideningActive = 1;
        }
        if (SHEN_FABS(screenB.x) <= 303.99997f && SHEN_FABS(screenB.y) <= 227.999985f) {
            if ((int8_t)g_Conv.autoFovWideningActive == 1)
                g_Conv.autoFovWideningActive = 0;
        }
        if (g_Conv.autoFovWideningActive && g_Conv.conversationFovAngle16 <= maxFov)
            g_Conv.autoFovWidenAngle16 += 60;
    }
    if (g_Conv.conversationFovAngle16 >= maxFov)
        g_Conv.conversationFovAngle16 = maxFov;
#else
    Vector3 eyePosition;
    uint16_t yaw;
    float x;
    float z;
    float horizontal;
    uint16_t pitch;
    Matrix4x4 view;
    Vector3 anchorB;
    Vector3 anchorA;
    Vector3 viewB;
    Vector3 viewA;
    float projection;
    constexpr float crossEnterX = 383.99997f;
    constexpr float crossEnterY = 287.99997f;
    constexpr float exitX = 303.99997f;
    constexpr float exitY = 227.99998f;
    bool computeBetweenTwoEntities;
    uint32_t widenAngle;
    int32_t fov;
    int32_t halfFov;
    float depthA;
    float screenAX;
    float screenAY;
    float depthB;
    float screenBX;
    float screenBY;
    uint8_t domain;
    float screenX = 0.0f;
    float screenY = 0.0f;
    float enterX = 0.0f;
    float enterY = 0.0f;
    uint8_t widening;
    eyePosition = *eye;
    PushUnitMatrix();
    TranslateVector(&eyePosition);
    yaw = Shenmue_Atan2Fixed(eye->x - target->x, eye->z - target->z);
    CONV_MATRIX(RotateAroundY_Wrapper)(yaw);
    x = eye->x - target->x;
    z = eye->z - target->z;
    horizontal = SHEN_SQRT(SHEN_FMA(x, x, z * z));
    pitch = Shenmue_Atan2Fixed(target->y - eye->y, horizontal);
    CONV_MATRIX(RotateAroundX_Wrapper)(pitch);
    GetMatrix(&view);
    InvertMatrix(&view);
    CONV_MATRIX(Pop)(1);
    anchorB = ConversationBonePosition(g_Conv.anchorEntityB, kMotnHeadBase);
    anchorA = ConversationBonePosition(g_Conv.anchorEntityA, kMotnHeadBase);
    PushUnitMatrix();
    LoadMatrix(&view);
    CONV_TRANSFORM_POINT(anchorB, viewB);
    CONV_TRANSFORM_POINT(anchorA, viewA);
    CONV_MATRIX(Pop)(1);
    widenAngle = g_Conv.autoFovWidenAngle16;
    fov = ((int32_t)(widenAngle)) + g_Conv.conversationFovAngle16;
    halfFov = fov / 2;
    g_Conv.conversationFovAngle16 = fov;
    projection = 320.0f / TanFixed(halfFov);
    computeBetweenTwoEntities =
        g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == kConvDomainCrossAxis && CONV_IsCameraEnabled() != 0;
    depthA = SHEN_SQRT(viewA.z * viewA.z);
    screenAX = viewA.x * projection / depthA;
    screenAY = viewA.y * projection / depthA;
    depthB = SHEN_SQRT(viewB.z * viewB.z);
    screenBX = viewB.x * projection / depthB;
    screenBY = viewB.y * projection / depthB;
    domain = g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex];
    if (domain == kConvDomainCrossAxis && computeBetweenTwoEntities) {
        screenX = screenAX;
        screenY = screenAY;
        enterX = crossEnterX;
        enterY = crossEnterY;
    } else if (domain == kConvDomainSameAxis && !g_Conv.cueDoorInteractionFlags[g_Conv.activeCueIndex]) {
        screenX = screenBX;
        screenY = screenBY;
        enterX = 320.0f;
        enterY = 240.0f;
    } else {
        g_Conv.conversationFovAngle16 = fov >= 12743 ? 12743 : fov;
        return;
    }
    if (SHEN_FABS(screenX) > enterX || SHEN_FABS(screenY) > enterY) {
        if (!g_Conv.autoFovWideningActive)
            g_Conv.autoFovWideningActive = 1;
    }
    widening = g_Conv.autoFovWideningActive;
    if (SHEN_FABS(screenX) <= exitX && SHEN_FABS(screenY) <= exitY && widening == 1) {
        g_Conv.autoFovWideningActive = 0;
    } else if (widening && fov <= 12743) {
        g_Conv.autoFovWidenAngle16 = widenAngle + 60;
    }
    g_Conv.conversationFovAngle16 = fov >= 12743 ? 12743 : fov;
#endif
}

#if defined(SHENMUE_S1_SHC)
#define CONV_AUTHOR_EPSILON 1.1920929e-07f
#endif

int32_t BlendConversationAngle(int32_t from, int32_t to, float alpha) {
#if defined(SHENMUE_S1_SHC)
    if (SHEN_FABS((float)(from - to)) >= CONV_AUTHOR_EPSILON)
        return (int32_t)((float)from - alpha * (float)(from - to));
    return from;
#else
    const float delta = ((float)(from - to));
    return SHEN_FABS(delta) >= kConvEpsilon ? ((int32_t)(((float)(from)) - delta * alpha)) : from;
#endif
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(ComputeConversationAuthorPair)
#endif
void ComputeConversationAuthorPair(SHEN_CREF(ConversationAuthorPoint) closeEye, SHEN_CREF(ConversationAuthorPoint) farEye,
    SHEN_CREF(ConversationAuthorPoint) closeTarget, SHEN_CREF(ConversationAuthorPoint) farTarget, float distance, float heightDelta,
    ConversationAuthorPoint *eye, ConversationAuthorPoint *target) {
    const float mirror = g_Conv.mirrorSign == -1 ? -1.0f : 1.0f;
    const float slope = FlushConversationEpsilon(heightDelta / distance);
    const float blend = FlushConversationEpsilon((3.0f - distance) / 2.1f);
    float eyeAngle;
    float targetAngle;
    eye->distance = BlendConversationValue(farEye.distance, closeEye.distance, blend);
    eye->height = SHEN_FMA(eye->distance, slope, BlendConversationValue(farEye.height, closeEye.height, blend));
    eyeAngle = BlendConversationValue(((float)(farEye.angle)), ((float)(closeEye.angle)), blend);
    eye->angle = ((int32_t)(eyeAngle * mirror));
    target->distance = BlendConversationValue(farTarget.distance, closeTarget.distance, blend);
    target->height = BlendConversationValue(farTarget.height, closeTarget.height, blend) - slope * target->distance;
    targetAngle = BlendConversationValue(((float)(farTarget.angle)), ((float)(closeTarget.angle)), blend);
    target->angle = ((int32_t)(targetAngle * mirror));
}

#if defined(SHENMUE_S1_SHC)
#define CONV_SAMPLE_AUTHOR_PAIR(dstEye, dstTarget, distanceXZ, heightDiff, setupIndex, eyeField, targetField) \
    do { \
        const ConversationAuthorSetup *shots = g_conversationAuthorSlots[(int8_t)(setupIndex)]; \
        ConversationAuthorPoint closePoint; \
        ConversationAuthorPoint farPoint; \
        const ConversationAuthorShot *farShot; \
        float closeAngle; \
        float farAngle; \
        float slope; \
        float blend; \
        float mirror = 1.0f; \
        if (g_Conv.mirrorSign == -1) \
            mirror = -1.0f; \
        blend = (3.0f - (distanceXZ)) / 2.1f; \
        slope = (heightDiff) / (distanceXZ); \
        if (SHEN_FABS(blend) < CONV_AUTHOR_EPSILON) \
            blend = 0.0f; \
        if (SHEN_FABS(slope) < CONV_AUTHOR_EPSILON) \
            slope = 0.0f; \
        closePoint = shots->closeRange.eyeField; \
        farPoint = (farShot = &shots->farRange)->eyeField; \
        closeAngle = (float)closePoint.angle; \
        farAngle = (float)farPoint.angle; \
        if (SHEN_FABS(farPoint.distance - closePoint.distance) >= CONV_AUTHOR_EPSILON) \
            (dstEye)->distance = farPoint.distance - blend * (farPoint.distance - closePoint.distance); \
        else \
            (dstEye)->distance = farPoint.distance; \
        if (SHEN_FABS(farPoint.height - closePoint.height) >= CONV_AUTHOR_EPSILON) \
            (dstEye)->height = farPoint.height - blend * (farPoint.height - closePoint.height) + slope * (dstEye)->distance; \
        else \
            (dstEye)->height = farPoint.height + slope * (dstEye)->distance; \
        if (SHEN_FABS(farAngle - closeAngle) >= CONV_AUTHOR_EPSILON) \
            farAngle -= (farAngle - closeAngle) * blend; \
        (dstEye)->angle = (int32_t)(farAngle * mirror); \
        closePoint = shots->closeRange.targetField; \
        farPoint = farShot->targetField; \
        closeAngle = (float)closePoint.angle; \
        farAngle = (float)farPoint.angle; \
        if (SHEN_FABS(farPoint.distance - closePoint.distance) >= CONV_AUTHOR_EPSILON) \
            (dstTarget)->distance = farPoint.distance - blend * (farPoint.distance - closePoint.distance); \
        else \
            (dstTarget)->distance = farPoint.distance; \
        if (SHEN_FABS(farPoint.height - closePoint.height) >= CONV_AUTHOR_EPSILON) \
            (dstTarget)->height = farPoint.height - blend * (farPoint.height - closePoint.height) - slope * (dstTarget)->distance; \
        else \
            (dstTarget)->height = farPoint.height - slope * (dstTarget)->distance; \
        if (SHEN_FABS(farAngle - closeAngle) >= CONV_AUTHOR_EPSILON) \
            farAngle -= (farAngle - closeAngle) * blend; \
        (dstTarget)->angle = (int32_t)(farAngle * mirror); \
    } while (0)
#endif

void ComputeConversationAuthorPoints(ConversationAuthorPoint *eye, ConversationAuthorPoint *target, float distance, float heightDelta, uint8_t setup) {
#if defined(SHENMUE_S1_SHC)
    CONV_SAMPLE_AUTHOR_PAIR(eye, target, distance, heightDelta, setup, eye, target);
#else
    const ConversationAuthorSetup *shots = &(kConversationAuthorSetups[setup]);
    ComputeConversationAuthorPair(
        shots->closeRange.eye, shots->farRange.eye, shots->closeRange.target, shots->farRange.target, distance, heightDelta, &((*eye)), &((*target)));
#endif
}

void ComputeConversationAuthorCoords(ConversationAuthorPoint *eye, ConversationAuthorPoint *target, float distance, float heightDelta, uint8_t setup) {
#if defined(SHENMUE_S1_SHC)
    CONV_SAMPLE_AUTHOR_PAIR(eye, target, distance, heightDelta, setup, eyeEnd, targetEnd);
#else
    const ConversationAuthorSetup *shots = &(kConversationAuthorSetups[setup]);
    ComputeConversationAuthorPair(shots->closeRange.eyeEnd, shots->farRange.eyeEnd, shots->closeRange.targetEnd, shots->farRange.targetEnd, distance,
        heightDelta, &((*eye)), &((*target)));
#endif
}

#if defined(SHENMUE_S1_SHC)
#undef CONV_SAMPLE_AUTHOR_PAIR
#endif

#if defined(SHENMUE_S1_SHC)
void ConversationAuthorLocalPoint(const ConversationAuthorPoint *point, Vector3 *result) {
    result->x = -(point->distance * SinFixed(point->angle));
    result->y = point->height;
    result->z = -(point->distance * CosFixed(point->angle));
}
#else
Vector3 ConversationAuthorLocalPoint(int32_t angle, float distance, float height) {
    Vector3 result;
    result.x = -(SinFixed(angle) * distance);
    result.y = height;
    result.z = -(CosFixed(angle) * distance);
    return result;
}
#endif

static void GetSameAxisCameraStart(Vector3 *eye, Vector3 *target, int16_t slot) {
    float mirror = 1.0f;
    float secondary = 1.0f;
    const ConversationSameAxisShot *shot;
    if (g_Conv.mirrorSign == -1)
        mirror = -1.0f;
    if (!g_Conv.mirrorSecondaryEnabled)
        secondary = -1.0f;
    shot = &kConversationSameAxisShots[slot];
    eye->x = mirror * shot->eye.x;
    eye->y = shot->eye.y;
    eye->z = secondary * shot->eye.z;
    target->x = mirror * shot->target.x;
    target->y = shot->target.y;
    target->z = secondary * shot->target.z;
}

static void GetSameAxisCameraEnd(Vector3 *eye, Vector3 *target, int16_t slot) {
    float mirror = 1.0f;
    float secondary = 1.0f;
    const ConversationSameAxisShot *shot;
    if (g_Conv.mirrorSign == -1)
        mirror = -1.0f;
    if (!g_Conv.mirrorSecondaryEnabled)
        secondary = -1.0f;
    shot = &kConversationSameAxisShots[slot];
    eye->x = mirror * shot->eyeEnd.x;
    eye->y = shot->eyeEnd.y;
    eye->z = secondary * shot->eyeEnd.z;
    target->x = mirror * shot->targetEnd.x;
    target->y = shot->targetEnd.y;
    target->z = secondary * shot->targetEnd.z;
}

static void BlendConversationAuthorPoint(ConversationAuthorPoint *result, const ConversationAuthorPoint *from,
    const ConversationAuthorPoint *to, float alpha) {
#if defined(SHENMUE_S1_SHC)
    if (SHEN_FABS(alpha) < CONV_AUTHOR_EPSILON)
        alpha = 0.0f;
    if (SHEN_FABS((float)(from->angle - to->angle)) >= CONV_AUTHOR_EPSILON)
        result->angle = (int32_t)((float)from->angle - alpha * (float)(from->angle - to->angle));
    else
        result->angle = from->angle;
    if (SHEN_FABS(from->distance - to->distance) >= CONV_AUTHOR_EPSILON)
        result->distance = from->distance - alpha * (from->distance - to->distance);
    else
        result->distance = from->distance;
    if (SHEN_FABS(from->height - to->height) >= CONV_AUTHOR_EPSILON)
        result->height = from->height - alpha * (from->height - to->height);
    else
        result->height = from->height;
#else
    const float blend = FlushConversationEpsilon(alpha);
    result->angle = BlendConversationAngle(from->angle, to->angle, blend);
    result->distance = BlendConversationValue(from->distance, to->distance, blend);
    result->height = BlendConversationValue(from->height, to->height, blend);
#endif
}

#if defined(SHENMUE_S1_SHC)
#undef CONV_AUTHOR_EPSILON
#endif

void shenBuildConversationCameraLocalTargetEyeAndFov(Vector3 *eye, Vector3 *target, uint8_t domain, uint8_t slot, float pathAlpha) {
#if defined(SHENMUE_S1_SHC)
    int32_t fovStart;
    int32_t fovEnd;
    Vector3 startEye;
    Vector3 startTarget;
    Vector3 endEye;
    Vector3 endTarget;
    ConversationAuthorPoint eyePoint;
    ConversationAuthorPoint targetPoint;
    ConversationAuthorPoint eyeFrom;
    ConversationAuthorPoint targetFrom;
    ConversationAuthorPoint eyeTo;
    ConversationAuthorPoint targetTo;
    switch ((int8_t)domain) {
    case kConvDomainSameAxis:
        CAME_SetFieldOfView(10922);
        GetSameAxisCameraStart(&startEye, &startTarget, (int8_t)slot);
        GetSameAxisCameraEnd(&endEye, &endTarget, (int8_t)slot);
        fovStart = CAME_GetFieldOfView();
        fovEnd = CAME_GetFieldOfView();
        Vector3_CalculatePartialVectorSubtraction(eye, &startEye, &endEye, pathAlpha);
        Vector3_CalculatePartialVectorSubtraction(target, &startTarget, &endTarget, pathAlpha);
        break;
    case kConvDomainCrossAxis:
    case kConvDomainCrossAxisSpan:
        ComputeConversationAuthorPoints(&eyeFrom, &targetFrom, g_Conv.anchorDistanceXZ, g_Conv.anchorHeightDelta, slot);
        ComputeConversationAuthorCoords(&eyeTo, &targetTo, g_Conv.anchorDistanceXZ, g_Conv.anchorHeightDelta, slot);
        fovStart = g_conversationAuthorSlots[(int8_t)slot]->closeRange.fovStart;
        fovEnd = g_conversationAuthorSlots[(int8_t)slot]->closeRange.fovEnd;
        BlendConversationAuthorPoint(&eyePoint, &eyeFrom, &eyeTo, pathAlpha);
        BlendConversationAuthorPoint(&targetPoint, &targetFrom, &targetTo, pathAlpha);
        ConversationAuthorLocalPoint(&eyePoint, eye);
        ConversationAuthorLocalPoint(&targetPoint, target);
        break;
    case kConvDomainDirect0:
    case kConvDomainDirect1:
        fovStart = g_Conv.transitionStartFovAngle16;
        ComputeConversationAuthorCoords(&eyeTo, &targetTo, g_Conv.anchorDistanceXZ, g_Conv.anchorHeightDelta, 3);
        fovEnd = g_conversationAuthorSlots[3]->closeRange.fovEnd;
        ConversationAuthorLocalPoint(&eyeTo, &endEye);
        ConversationAuthorLocalPoint(&targetTo, &endTarget);
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, &endEye, &endEye);
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA, &endTarget, &endTarget);
        Vector3_CalculatePartialVectorSubtraction(eye, &g_Conv.transitionStartEye, &endEye, pathAlpha);
        Vector3_CalculatePartialVectorSubtraction(target, &g_Conv.transitionStartTarget, &endTarget, pathAlpha);
        break;
    default:
        return;
    }
    g_Conv.conversationFovAngle16 = BlendConversationAngle(fovStart, fovEnd, pathAlpha);
#else
    int32_t fovStart = g_Conv.conversationFovAngle16;
    int32_t fovEnd = fovStart;
    switch (domain) {
    case kConvDomainSameAxis: {
        Vector3 startEye;
        Vector3 startTarget;
        Vector3 endEye;
        Vector3 endTarget;
        CAME_SetFieldOfView(10922);
        GetSameAxisCameraStart(&startEye, &startTarget, slot);
        GetSameAxisCameraEnd(&endEye, &endTarget, slot);
        fovStart = CAME_GetFieldOfView();
        fovEnd = CAME_GetFieldOfView();
        Vector3_CalculatePartialVectorSubtraction(eye, &startEye, &endEye, pathAlpha);
        Vector3_CalculatePartialVectorSubtraction(target, &startTarget, &endTarget, pathAlpha);
        break;
    }
    case kConvDomainCrossAxis:
    case kConvDomainCrossAxisSpan: {
        const float heightDelta = g_Conv.anchorHeightDelta;
        const float distance = g_Conv.anchorDistanceXZ;
        ConversationAuthorPoint eyePoint;
        ConversationAuthorPoint targetPoint;
        ConversationAuthorPoint startEye;
        ConversationAuthorPoint startTarget;
        ConversationAuthorPoint endEye;
        ConversationAuthorPoint endTarget;
        ComputeConversationAuthorPoints(&startEye, &startTarget, distance, heightDelta, slot);
        ComputeConversationAuthorCoords(&endEye, &endTarget, distance, heightDelta, slot);
        fovStart = kConversationAuthorSetups[slot].closeRange.fovStart;
        fovEnd = kConversationAuthorSetups[slot].closeRange.fovEnd;
        BlendConversationAuthorPoint(&eyePoint, &startEye, &endEye, pathAlpha);
        BlendConversationAuthorPoint(&targetPoint, &startTarget, &endTarget, pathAlpha);
        *eye = ConversationAuthorLocalPoint(eyePoint.angle, eyePoint.distance, eyePoint.height);
        *target = ConversationAuthorLocalPoint(targetPoint.angle, targetPoint.distance, targetPoint.height);
        break;
    }
    case kConvDomainDirect0:
    case kConvDomainDirect1: {
        ConversationAuthorPoint endEye;
        ConversationAuthorPoint endTarget;
        Vector3 eyeWorld;
        Vector3 targetWorld;
        fovStart = g_Conv.transitionStartFovAngle16;
        ComputeConversationAuthorCoords(&(endEye), &(endTarget), g_Conv.anchorDistanceXZ, g_Conv.anchorHeightDelta, 3);
        fovEnd = kConversationAuthorSetups[3].closeRange.fovEnd;
        eyeWorld = ConversationAuthorLocalPoint(endEye.angle, endEye.distance, endEye.height);
        targetWorld = ConversationAuthorLocalPoint(endTarget.angle, endTarget.distance, endTarget.height);
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, &eyeWorld, &eyeWorld);
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorB, &g_Conv.smoothedAnchorA, &targetWorld, &targetWorld);
        Vector3_CalculatePartialVectorSubtraction(eye, &g_Conv.transitionStartEye, &eyeWorld, pathAlpha);
        Vector3_CalculatePartialVectorSubtraction(target, &g_Conv.transitionStartTarget, &targetWorld, pathAlpha);
        break;
    }
    }
    g_Conv.conversationFovAngle16 = BlendConversationAngle(fovStart, fovEnd, pathAlpha);
#endif
}

ScntConversationCue g_tmpConversationCue = SHEN_ZERO;
int32_t g_conversationCueParticipantSign = 0;

void CONV_RestoreParticipants() {
    register int32_t index;
    Vector3 eyeLocal;
    int32_t verticalAngle;
    float eyeHeight;
    Vector3 forward;
    int32_t groundAngle;
    if (!g_Conv.conversationActive)
        return;
    for (index = 0; index < g_Conv.participantCount; ++index) {
        register Character *const character = g_Conv.participantEntities[index];
        if (cewpGetFlag(character)) {
            if (g_Conv.participantRestore[index].hadMotmFlag2)
                MOTM_SetBudgeted(character, 1);
            MOTM_SetPoseEvaluationStage(character, g_Conv.participantRestore[index].savedPoseEvalStage);
            if (SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character) !=
                SHEN_NAME_VALUE(CONVERSATION_PLAYER))
                character->renderOpacity = 1.0f;
        }
    }
    CAME_GetEyePosition(&eyeLocal);
    TransformForEntity(g_Conv.cachedRyo, &eyeLocal, &eyeLocal);
    eyeHeight = eyeLocal.y;
    eyeLocal.y = 0.0f;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = -1.0f;
    groundAngle = Vector3_AngleBetween(&forward, &eyeLocal);
    eyeLocal.y = eyeHeight;
    eyeLocal.x = 0.0f;
    verticalAngle = Vector3_AngleBetween(&forward, &eyeLocal);
    CAME_StartFollowBlendRamp(0.0009999999f, 85);
    if (g_Conv.conversationCueCount - 1 == g_Conv.activeCueIndex && groundAngle > 15473 && verticalAngle > 20024 &&
        g_Conv.cueCameraSlotTable.domains[g_Conv.activeCueIndex] == kConvDomainCrossAxis && g_Conv.anchorCharaIdB == g_Conv.selectedOtherCharaId)
        g_conversationCameraControlState = 0;
    else
        g_conversationCameraControlState = 1;
    g_cam_frm_counter = 60;
    CAME_SetConversationInactive(0);
    g_Conv.conversationActive = 0;
}

uint32_t ScenarioCharacterId(Character *character) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
}

void convUpdateForParticipants(int32_t activeCue, Character **participantA, Character **participantB) {
    ScntConversationCue *const cue = g_Conv.conversationCues[activeCue];
    Character **const firstSlot = &(cue->actor0);
    Character **const secondSlot = firstSlot + 1;
#define first (*firstSlot)
#define second (*secondSlot)
    int32_t index;
    if (!first) {
        for (index = 0; index < ((int8_t)(g_Conv.participantCount)); ++index) {
            first = g_Conv.participantEntities[index];
            if (first != second)
                return;
        }
    }
    if (!second) {
        for (index = 0; index < ((int8_t)(g_Conv.participantCount)); ++index) {
            second = g_Conv.participantEntities[index];
            if (second != first)
                return;
        }
    }
    if (first != g_Conv.cachedRyo && second != g_Conv.cachedRyo)
        second = g_Conv.cachedRyo;
    if (first == g_Conv.cachedRyo && first == second) {
        for (index = 0; index < ((int8_t)(g_Conv.participantCount)); ++index) {
            first = g_Conv.participantEntities[index];
            if (first != g_Conv.cachedRyo)
                return;
        }
    }
    if (g_Conv.participantCount <= 1 || (!first && !second)) {
        first = g_Conv.cachedRyo;
        second = g_Conv.cachedRyo;
    }
    *participantA = first;
    *participantB = second;
}
#undef first
#undef second

int8_t ChooseConversationSideSignByCollision() {
    Vector3 ryoHead;
    Vector3 local;
    Vector3 otherHead;
    Vector3 world;
    SHEN_ARRAY(uint8_t, 0x20, mask);
    SHEN_ARRAY(uint8_t, 0x20, temporaryMask);
    Character *other;
    float rightDepth;
    float leftDepth;
    float leftRowDepth;
    register float rightRowDepth;
    float rightSide;
    float leftSide;
    int8_t row;
    int8_t column;
    int8_t hit;
    Character *participants[2];
    convUpdateForParticipants(0, &participants[0], &participants[1]);
    if (g_Conv.participantCount <= 1)
        return 1;
    if (participants[0] == participants[1])
        return 1;
    if (SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, participants[0]) ==
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cachedRyo))
        other = participants[1];
    else if (SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, participants[1]) ==
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_Conv.cachedRyo))
        other = participants[0];
    CopyAndClearCollisionMaskBit((&mask[0]), MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit((&temporaryMask[0]), (&mask[0]), 9);
    CopyAndClearCollisionMaskBit((&mask[0]), (&temporaryMask[0]), 7);
    mtwkGetCharaBonePosition(g_Conv.cachedRyo, kMotnHeadBase, &ryoHead);
    mtwkGetCharaBonePosition(other, kMotnHeadBase, &otherHead);
    rightSide = 5.0f;
    leftSide = 5.0f;
    hit = 0;
    for (row = 0; row < 15; ++row) {
        rightRowDepth = -(((float)(row)) * 0.2f);
        for (column = 1; column <= 15; ++column) {
            local.x = ((float)(column)) * 0.2f;
            local.z = rightRowDepth;
            local.y = ryoHead.y;
            Vector3_ApplyTransRotY(&ryoHead, &otherHead, &local, &world);
            if (ctrlCheckColi(&ryoHead, &world, 0.1f, (&mask[0]))) {
                rightSide = local.x;
                rightDepth = local.z;
                hit = 1;
                break;
            }
        }
        if (hit == 1)
            break;
    }
    hit = 0;
    for (row = 0; row < 15; ++row) {
        leftRowDepth = -(((float)(row)) * 0.2f);
        for (column = 1; column <= 15; ++column) {
            local.x = -(((float)(column)) * 0.2f);
            local.z = leftRowDepth;
            local.y = ryoHead.y;
            Vector3_ApplyTransRotY(&ryoHead, &otherHead, &local, &world);
            if (!ctrlCheckColi(&ryoHead, &world, 0.1f, &mask[0]))
                continue;
            leftSide = local.x;
            leftDepth = local.z;
            hit = 1;
            break;
        }
        if (hit == 1)
            break;
    }
    if (SHEN_SQRT(SHEN_FMA(leftSide, leftSide, leftDepth * leftDepth)) > SHEN_SQRT(SHEN_FMA(rightSide, rightSide, rightDepth * rightDepth)))
        return -1;
    if (SHEN_SQRT(SHEN_FMA(rightSide, rightSide, rightDepth * rightDepth)) > SHEN_SQRT(SHEN_FMA(leftSide, leftSide, leftDepth * leftDepth)))
        return 1;
    CHAR_GetPosition(g_Conv.cachedRyo, &ryoHead);
    ApplyEntityTransformWithInverse(other, &ryoHead, &ryoHead);
    return ryoHead.x > 0.0f ? 1 : -1;
}

void ConversationCollisionMask(uint8_t *mask) {
    SHEN_ARRAY(uint8_t, 0x20, temporary);
    memset(mask, 0, 0x20);
    CopyAndClearCollisionMaskBit((&temporary[0]), MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit((&mask[0]), (&temporary[0]), 9);
}

void DisableCrossAxisCandidate(uint8_t slot) {
    int32_t candidateIndex;
    for (candidateIndex = 0; candidateIndex < kConvCandidateCount; ++candidateIndex) {
        ConversationCameraCandidate *candidate = &(g_convCamCandidates[candidateIndex]);
        if (candidate->domain == kConvDomainCrossAxis && candidate->index == slot)
            candidate->enabled = 0;
    }
}

int32_t TestConversationParticipantLineCollision() {
    uint8_t mask[0x20];
    Vector3 participant0;
    Vector3 participant1;
    CHAR_GetPosition(g_Conv.cueParticipant0, &participant0);
    CHAR_GetPosition(g_Conv.cueParticipant1, &participant1);
    ConversationCollisionMask(mask);
    return CalculateVectorDistanceAndExecuteMathFn(&participant0, &participant1, 0.22f, (&mask[0]));
}

void FinalizeWorldTransform(Vector3 *targetIn, Vector3 *targetOut, Vector3 *eyeIn, Vector3 *eyeOut, float ease, bool useAnchors) {
    Vector3 target = SHEN_ZERO;
    Vector3 cue = SHEN_ZERO;
    Vector3 eye = SHEN_ZERO;
    float targetY;
    int32_t yaw;
    float targetZ;
    float targetX;
    int32_t pitch;
    Vector3 cross;
    Vector3 rotatedTarget;
    Vector3 rotatedEye;
    if (useAnchors) {
        MatrixStack_WorldToYawFrame(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, targetIn, &target);
        MatrixStack_WorldToYawFrame(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, &g_Conv.interactionCueLocation, &cue);
        MatrixStack_WorldToYawFrame(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, eyeIn, &eye);
    } else {
        MatrixStack_WorldToYawFrame(eyeIn, targetIn, targetIn, &target);
        MatrixStack_WorldToYawFrame(eyeIn, targetIn, &g_Conv.interactionCueLocation, &cue);
    }
    targetY = target.y;
    target.y = 0.0f;
    cue.y = 0.0f;
    yaw = ((int32_t)(((float)(Vector3_AngleBetween(&target, &cue))) * ease));
    targetZ = target.z;
    targetX = target.x;
    njOuterProduct(&target, &cue, &cross);
    if (cross.y < 0.0f)
        yaw = -yaw;
    target.y = targetY;
    target.x = 0.0f;
    cue.x = 0.0f;
    cue.y = 0.0f;
    cue.z = -1.0f;
    pitch = ((int32_t)(((float)(Vector3_AngleBetween(&target, &cue))) * ease));
    njOuterProduct(&target, &cue, &cross);
    if (cross.x < 0.0f)
        pitch = -pitch;
    target.x = targetX;
    PushUnitMatrix();
    if (useAnchors) {
        CONV_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(yaw)));
        CONV_MATRIX(RotateAroundX_Wrapper)(((uint16_t)(pitch)));
        CONV_TRANSFORM_POINT(target, rotatedTarget);
        CONV_MATRIX(Pop)(1);
        PushUnitMatrix();
        CONV_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(yaw)));
        CONV_TRANSFORM_POINT(eye, rotatedEye);
        CONV_MATRIX(Pop)(1);
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, &rotatedEye, eyeOut);
        Vector3_ApplyTransRotY(&g_Conv.smoothedAnchorA, &g_Conv.smoothedAnchorB, &rotatedTarget, targetOut);
        return;
    }
    CONV_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(yaw)));
    CONV_MATRIX(RotateAroundX_Wrapper)(((uint16_t)(pitch)));
    CONV_TRANSFORM_POINT(target, rotatedTarget);
    CONV_MATRIX(Pop)(1);
    Vector3_ApplyTransRotY(eyeIn, targetIn, &rotatedTarget, targetOut);
    *eyeOut = *eyeIn;
    CONV_MATRIX(Pop)(1);
}

void BuildCrossAxisWorldSample(uint8_t slot, float alpha, Vector3 *eye, Vector3 *target) {
    convBuildCamera(eye, target, kConvDomainCrossAxis, slot, alpha);
}

void BuildEligibleConversationCameraSlots() {
    DisableConvCamCandidateSlot(1, 15);
    if (!g_Conv.cueDoorInteractionFlags[g_Conv.activeCueIndex])
        DisableConvCamCandidateSlot(0, 15);
    if (g_Conv.participantCount > 2)
        DisableConvCamCandidateSlot(1, 16);
    ApplyConvCamAnchorAndMapCandidateFilters();
    ApplyConvCamConversationLengthCandidateFilters();
    ApplyConvCamTimingAndHistoryCandidateFilters();
    ApplyConvCamDoorInteractionCueFilter();
    ApplyConvCamCyclePolicyCandidateFilters();
    if (!g_Conv.dynamicInteractionCameraActive) {
        ForcePrimaryConversationSlotByDistance();
        ApplyConvCamStaticDoorActorFilter();
    }
    ApplyCurrentCycleConvCamCandidateFilter();
    ComputeSecondarySlotPathSpans();
    CullPrimaryCandidatesAgainstSecondaryPathSpans();
    if (!g_Conv.dynamicInteractionCameraActive)
        CullSecondaryCandidatesByPathCollision();
    CullConversationCameraSlotsByVerticalRange();
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void CONV_SetCameraPositionLocked(int32_t locked) {
    ConversationCameraState *const conv = &g_Conv;
    if (((int8_t)(conv->suppressCameraApply)) == 1 && !locked && conv->conversationActive)
        SetNewAuthorGameState(9);
    conv->suppressCameraApply = ((uint8_t)(locked));
}

void CONV_ReservedControl(uint32_t unused) {
}

int8_t CONV_FindCyclePolicy(uint32_t characterId) {
    int8_t index;
    for (index = 0; index < 289; ++index) {
        if (kConvCamCycleFilterPolicyByCharaId[index].characterId == characterId)
            return ((int8_t)(kConvCamCycleFilterPolicyByCharaId[index].policy));
    }
    return -1;
}

#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 13, kConvCamSlotFilterNoMapRuntimeFlag) = {SHEN_ARRAY_BEGIN{0, 1, 0, 13}, {0, 1, 1, 13},
    {0, 1, 2, 13}, {0, 1, 12, 13}, {0, 1, 17, 13}, {0, 1, 18, 13}, {0, 1, 19, 13}, {0, 1, 20, 13}, {0, 1, 23, 13}, {0, 1, 24, 13}, {0, 1, 29, 13},
    {0, 1, 30, 13}, {0, 1, 31, 13} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 17, kConvCamSlotFilterTwoEntityConversation) = {SHEN_ARRAY_BEGIN{0, 0, 9, 17},
    {0, 0, 10, 17}, {0, 1, 2, 17}, {0, 1, 5, 17}, {0, 1, 8, 17}, {0, 1, 11, 17}, {0, 1, 15, 17}, {0, 1, 16, 17}, {0, 1, 17, 17}, {0, 1, 18, 17}, {0, 1, 19, 17},
    {0, 1, 20, 17}, {0, 1, 21, 17}, {0, 1, 22, 17}, {0, 1, 23, 17}, {0, 1, 24, 17}, {0, 1, 25, 17} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 5, kConvCamSlotFilterShortOrMultiParticipantConversation) = {
    SHEN_ARRAY_BEGIN{0, 0, 4, 5}, {0, 0, 9, 5}, {0, 1, 20, 5}, {0, 1, 21, 5}, {0, 1, 22, 5} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 14, kConvCamSlotFilterAnchorAMac2Class0) = {SHEN_ARRAY_BEGIN{0, 1, 0, 14}, {0, 1, 1, 14},
    {0, 1, 2, 14}, {0, 1, 12, 14}, {0, 1, 13, 14}, {0, 1, 17, 14}, {0, 1, 18, 14}, {0, 1, 19, 14}, {0, 1, 20, 14}, {0, 1, 23, 14}, {0, 1, 24, 14},
    {0, 1, 29, 14}, {0, 1, 30, 14}, {0, 1, 31, 14} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 32, kConvCamSlotFilterAnchorAMac2Class4) = {SHEN_ARRAY_BEGIN{0, 1, 0, 32}, {0, 1, 1, 32},
    {0, 1, 2, 32}, {0, 1, 3, 32}, {0, 1, 4, 32}, {0, 1, 5, 32}, {0, 1, 6, 32}, {0, 1, 7, 32}, {0, 1, 8, 32}, {0, 1, 9, 32}, {0, 1, 10, 32}, {0, 1, 11, 32},
    {0, 1, 12, 32}, {0, 1, 13, 32}, {0, 1, 14, 32}, {0, 1, 15, 32}, {0, 1, 16, 32}, {0, 1, 17, 32}, {0, 1, 18, 32}, {0, 1, 19, 32}, {0, 1, 20, 32},
    {0, 1, 21, 32}, {0, 1, 22, 32}, {0, 1, 23, 32}, {0, 1, 24, 32}, {0, 1, 25, 32}, {0, 1, 26, 32}, {0, 1, 27, 32}, {0, 1, 28, 32}, {0, 1, 29, 32},
    {0, 1, 30, 32}, {0, 1, 31, 32} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 40, kConvCamSlotFilterDoorInteractionCue) = {SHEN_ARRAY_BEGIN{0, 0, 0, 40}, {0, 0, 1, 40},
    {0, 0, 4, 40}, {0, 0, 5, 40}, {0, 0, 6, 40}, {0, 0, 7, 40}, {0, 0, 8, 40}, {0, 0, 9, 40}, {0, 0, 10, 40}, {0, 0, 11, 40}, {0, 0, 12, 40}, {0, 0, 14, 40},
    {0, 1, 0, 40}, {0, 1, 1, 40}, {0, 1, 2, 40}, {0, 1, 3, 40}, {0, 1, 4, 40}, {0, 1, 5, 40}, {0, 1, 6, 40}, {0, 1, 7, 40}, {0, 1, 8, 40}, {0, 1, 9, 40},
    {0, 1, 10, 40}, {0, 1, 11, 40}, {0, 1, 12, 40}, {0, 1, 14, 40}, {0, 1, 15, 40}, {0, 1, 16, 40}, {0, 1, 17, 40}, {0, 1, 18, 40}, {0, 1, 19, 40},
    {0, 1, 20, 40}, {0, 1, 21, 40}, {0, 1, 22, 40}, {0, 1, 23, 40}, {0, 1, 24, 40}, {0, 1, 25, 40}, {0, 1, 26, 40}, {0, 1, 27, 40},
    {0, 1, 28, 40} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 5, kConvCamSlotFilterDefaultCyclePolicy) = {
    SHEN_ARRAY_BEGIN{0, 0, 4, 5}, {0, 0, 5, 5}, {0, 0, 6, 5}, {0, 0, 7, 5}, {0, 0, 8, 5} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 12, kConvCamSlotFilterCurrentStaticDoorActor) = {SHEN_ARRAY_BEGIN{0, 0, 0, 12},
    {0, 0, 1, 12}, {0, 0, 2, 12}, {0, 0, 3, 12}, {0, 0, 4, 12}, {0, 0, 9, 12}, {0, 0, 10, 12}, {0, 0, 11, 12}, {0, 0, 12, 12}, {0, 0, 13, 12}, {0, 0, 14, 12},
    {0, 0, 15, 12} SHEN_ARRAY_END};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(float, 11, kConversationSpanScale) = {1.0f, 0.25f, 0.25f, 0.25f, 0.25f, 0.75f, 0.75f, 0.5f, 0.5f, 0.5f, 1.0f};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(float, 11, kConversationSpanOffset) = {0.0f, 0.0f, 0.25f, 0.5f, 0.75f, 0.0f, 0.25f, 0.0f, 0.25f, 0.5f, 0.0f};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
#define CONV_SHOT_FLOAT(value, bits, exact) exact
const SHEN_ARRAY(ConversationAuthorSetup, 32, kConversationAuthorSetups) = {
    SHEN_ARRAY_BEGIN{{0, 10922, 10922, {2.87f, 45133, 0.21f}, {CONV_SHOT_FLOAT(0.91f, 0x3f68f5c2U, 0.909999967f), 47672, -0.83f},
                         {1.63f, 41553, CONV_SHOT_FLOAT(0.4f, 0x3eccccccU, 0.399999976f)}, {CONV_SHOT_FLOAT(0.91f, 0x3f68f5c2U, 0.909999967f), 44593, -0.82f}},
        {0, 10922, 10922, {2.87f, 45133, 0.21f}, {1.64f, 55296, CONV_SHOT_FLOAT(-1.07f, 0xbf88f5c2U, -1.06999993f)}, {1.63f, 41553, CONV_SHOT_FLOAT(0.4f, 0x3eccccccU, 0.399999976f)},
            {1.26f, 51712, -1.29f}}},
    {{0, 10922, 10922, {2.79f, 37180, -0.52f}, {0.63f, 41966, CONV_SHOT_FLOAT(-0.54f, 0xbf0a3d70U, -0.539999962f)}, {3.0f, 43833, -0.75f},
         {0.63f, 51726, CONV_SHOT_FLOAT(-0.54f, 0xbf0a3d70U, -0.539999962f)}},
        {0, 10922, 10922, {2.79f, 37180, -0.52f}, {0.9f, 53760, -0.64f}, {3.0f, 43833, -0.75f}, {1.56f, 59904, -0.64f}}},
    {{0, 10922, 10922, {CONV_SHOT_FLOAT(1.69f, 0x3fd851ebU, 1.68999994f), 46064, -0.52f}, {0.48f, 60416, -0.29f}, {2.82f, 39013, CONV_SHOT_FLOAT(-0.79f, 0xbf4a3d70U, -0.789999962f)},
         {CONV_SHOT_FLOAT(0.43f, 0x3edc28f5U, 0.429999977f), 48160, -0.52f}},
        {0, 10922, 10922, {CONV_SHOT_FLOAT(1.96f, 0x3ffae147U, 1.95999992f), 45552, -0.52f}, {CONV_SHOT_FLOAT(2.19f, 0x400c28f5U, 2.18999982f), 50688, 0.12f},
            {2.82f, 39013, CONV_SHOT_FLOAT(-0.79f, 0xbf4a3d70U, -0.789999962f)}, {CONV_SHOT_FLOAT(1.1f, 0x3f8cccccU, 1.0999999f), 56352, CONV_SHOT_FLOAT(-0.46f, 0xbeeb851eU, -0.459999979f)}}},
    {{0, 10922, 7281, {CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f), 39391, 0.24f}, {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 43281, CONV_SHOT_FLOAT(-0.34f, 0xbeae147aU, -0.339999974f)},
         {CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f), 39379, 0.24f}, {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 41796, -0.19f}},
        {0, 10922, 7281, {CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f), 38400, 0.16f}, {1.41f, 45568, -0.76f}, {CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f), 38400, 0.16f},
            {1.41f, 40448, -0.57f}}},
    {{0, 5461, 10922, {0.63f, 38900, 0.08f}, {CONV_SHOT_FLOAT(0.37f, 0x3ebd70a3U, 0.369999975f), 40053, 0.04f}, {0.76f, 42003, 0.0f},
         {CONV_SHOT_FLOAT(0.37f, 0x3ebd70a3U, 0.369999975f), 51870, -0.03f}},
        {0, 5461, 10922, {0.63f, 36352, CONV_SHOT_FLOAT(0.1f, 0x3dccccccU, 0.099999994f)}, {0.44f, 48125, -0.03f}, {0.76f, 40955, 0.06f},
            {CONV_SHOT_FLOAT(1.35f, 0x3facccccU, 1.3499999f), 52736, -0.38f}}},
    {{0, 10922, 7281, {CONV_SHOT_FLOAT(0.55f, 0x3f0cccccU, 0.549999952f), 45217, CONV_SHOT_FLOAT(-0.36f, 0xbeb851ebU, -0.359999985f)},
         {CONV_SHOT_FLOAT(0.3f, 0x3e999999U, 0.299999982f), 52356, CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f)}, {CONV_SHOT_FLOAT(0.56f, 0x3f0f5c28U, 0.559999943f), 39689, 0.11f},
         {CONV_SHOT_FLOAT(0.3f, 0x3e999999U, 0.299999982f), 44654, -0.03f}},
        {0, 10922, 7281, {CONV_SHOT_FLOAT(0.68f, 0x3f2e147aU, 0.679999948f), 41984, CONV_SHOT_FLOAT(-0.91f, 0xbf68f5c2U, -0.909999967f)},
            {1.5f, 44213, CONV_SHOT_FLOAT(-0.49f, 0xbefae147U, -0.48999998f)}, {CONV_SHOT_FLOAT(0.68f, 0x3f2e147aU, 0.679999948f), 39424, 0.12f},
            {1.5f, 45568, CONV_SHOT_FLOAT(-0.18f, 0xbe3851ebU, -0.179999992f)}}},
    {{0, 10922, 7281, {0.53f, 39406, 0.47f}, {CONV_SHOT_FLOAT(0.43f, 0x3edc28f5U, 0.429999977f), 44058, -0.44f}, {0.52f, 39520, 0.03f}, {0.42f, 41477, -0.01f}},
        {0, 10922, 7281, {CONV_SHOT_FLOAT(0.55f, 0x3f0cccccU, 0.549999952f), 40448, 0.32f}, {CONV_SHOT_FLOAT(1.09f, 0x3f8b851eU, 1.08999991f), 52405, -0.94f},
            {0.52f, 37888, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f)}, {CONV_SHOT_FLOAT(0.66f, 0x3f28f5c2U, 0.659999967f), 43701, -0.06f}}},
    {{0, 5461, 12743, {CONV_SHOT_FLOAT(0.4f, 0x3eccccccU, 0.399999976f), 38678, 0.02f}, {CONV_SHOT_FLOAT(0.8f, 0x3f4cccccU, 0.799999952f), 37074, 0.12f}, {0.57f, 43885, 0.11f},
         {CONV_SHOT_FLOAT(0.66f, 0x3f28f5c2U, 0.659999967f), 47294, -0.11f}},
        {0, 5461, 12743, {CONV_SHOT_FLOAT(0.62f, 0x3f1eb851U, 0.619999945f), 36864, 0.06f}, {CONV_SHOT_FLOAT(0.8f, 0x3f4cccccU, 0.799999952f), 39605, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f)},
            {0.7f, 43520, 0.08f}, {CONV_SHOT_FLOAT(1.58f, 0x3fca3d70U, 1.57999992f), 52405, CONV_SHOT_FLOAT(-0.33f, 0xbea8f5c2U, -0.329999983f)}}},
    {{0, 5461, 10922, {CONV_SHOT_FLOAT(0.49f, 0x3efae147U, 0.48999998f), 44143, CONV_SHOT_FLOAT(-0.23f, 0xbe6b851eU, -0.229999989f)}, {CONV_SHOT_FLOAT(0.49f, 0x3efae147U, 0.48999998f), 41565, 0.29f},
         {CONV_SHOT_FLOAT(0.66f, 0x3f28f5c2U, 0.659999967f), 44142, -0.25f}, {CONV_SHOT_FLOAT(0.49f, 0x3efae147U, 0.48999998f), 50450, CONV_SHOT_FLOAT(0.31f, 0x3e9eb851U, 0.309999973f)}},
        {0, 5461, 10922, {CONV_SHOT_FLOAT(0.49f, 0x3efae147U, 0.48999998f), 43008, CONV_SHOT_FLOAT(-0.23f, 0xbe6b851eU, -0.229999989f)},
            {CONV_SHOT_FLOAT(0.43f, 0x3edc28f5U, 0.429999977f), 50869, 0.29f}, {1.14f, 43520, -0.48f}, {1.66f, 48640, CONV_SHOT_FLOAT(1.45f, 0x3fb99999U, 1.44999993f)}}},
    {{0, 10922, 10922, {0.38f, 45570, CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f)}, {CONV_SHOT_FLOAT(0.61f, 0x3f1c28f5U, 0.609999955f), 45559, CONV_SHOT_FLOAT(0.36f, 0x3eb851ebU, 0.359999985f)},
         {CONV_SHOT_FLOAT(0.34f, 0x3eae147aU, 0.339999974f), 44544, 0.0f}, {0.48f, 46606, 0.21f}},
        {0, 10922, 10922, {0.38f, 44546, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)},
            {CONV_SHOT_FLOAT(1.09f, 0x3f8b851eU, 1.08999991f), 52727, CONV_SHOT_FLOAT(0.97f, 0x3f7851ebU, 0.969999969f)}, {0.32f, 42496, 0.0f}, {1.16f, 46606, 0.21f}}},
    {{0, 10922, 9102, {CONV_SHOT_FLOAT(0.34f, 0x3eae147aU, 0.339999974f), 43008, 0.06f}, {CONV_SHOT_FLOAT(0.61f, 0x3f1c28f5U, 0.609999955f), 41976, -0.03f},
         {CONV_SHOT_FLOAT(0.31f, 0x3e9eb851U, 0.309999973f), 41985, 0.06f}, {0.48f, 41964, 0.16f}},
        {0, 10922, 9102, {CONV_SHOT_FLOAT(0.34f, 0x3eae147aU, 0.339999974f), 43008, 0.06f}, {2.57f, 41976, -0.03f}, {CONV_SHOT_FLOAT(0.31f, 0x3e9eb851U, 0.309999973f), 41986, 0.06f},
            {CONV_SHOT_FLOAT(2.16f, 0x400a3d70U, 2.15999985f), 39916, 0.03f}}},
    {{0, 10922, 10922, {CONV_SHOT_FLOAT(0.34f, 0x3eae147aU, 0.339999974f), 45056, CONV_SHOT_FLOAT(0.18f, 0x3e3851ebU, 0.179999992f)}, {CONV_SHOT_FLOAT(0.61f, 0x3f1c28f5U, 0.609999955f), 46592, -0.25f},
         {CONV_SHOT_FLOAT(0.28f, 0x3e8f5c28U, 0.279999971f), 45067, 0.08f}, {0.63f, 43512, -0.03f}},
        {0, 10922, 10922, {CONV_SHOT_FLOAT(0.34f, 0x3eae147aU, 0.339999974f), 42496, CONV_SHOT_FLOAT(0.18f, 0x3e3851ebU, 0.179999992f)},
            {1.53f, 44544, CONV_SHOT_FLOAT(-0.99f, 0xbf7d70a3U, -0.98999995f)}, {CONV_SHOT_FLOAT(0.28f, 0x3e8f5c28U, 0.279999971f), 42507, 0.08f},
            {CONV_SHOT_FLOAT(1.74f, 0x3fdeb851U, 1.73999989f), 41464, -0.03f}}},
    {{0, 10922, 10922, {1.0f, 40960, -0.16f}, {0.42f, 51200, -0.03f}, {1.06f, 45056, CONV_SHOT_FLOAT(-0.34f, 0xbeae147aU, -0.339999974f)},
         {CONV_SHOT_FLOAT(0.46f, 0x3eeb851eU, 0.459999979f), 63488, CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f)}},
        {0, 10922, 10922, {1.41f, 42496, CONV_SHOT_FLOAT(-0.49f, 0xbefae147U, -0.48999998f)}, {1.29f, 56320, CONV_SHOT_FLOAT(0.28f, 0x3e8f5c28U, 0.279999971f)}, {1.93f, 44032, -0.69f},
            {1.64f, 62464, -0.29f}}},
    {{0, 10922, 10922, {0.95f, 44032, CONV_SHOT_FLOAT(0.15f, 0x3e199999U, 0.149999991f)}, {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 50176, CONV_SHOT_FLOAT(-0.28f, 0xbe8f5c28U, -0.279999971f)},
         {0.77f, 38400, CONV_SHOT_FLOAT(0.15f, 0x3e199999U, 0.149999991f)}, {0.59f, 42496, CONV_SHOT_FLOAT(-0.27f, 0xbe8a3d70U, -0.269999981f)}},
        {0, 10922, 10922, {1.77f, 44032, -0.13f}, {CONV_SHOT_FLOAT(1.44f, 0x3fb851ebU, 1.43999994f), 54784, -0.47f}, {1.38f, 38400, CONV_SHOT_FLOAT(-0.17f, 0xbe2e147aU, -0.169999987f)},
            {CONV_SHOT_FLOAT(1.24f, 0x3f9eb851U, 1.23999989f), 47616, -0.21f}}},
    {{0, 10922, 10922, {1.16f, 39936, 0.35f}, {0.45f, 45056, -0.57f}, {1.04f, 46080, 0.25f}, {0.64f, 51200, CONV_SHOT_FLOAT(-0.36f, 0xbeb851ebU, -0.359999985f)}},
        {0, 10922, 10922, {1.16f, 39936, CONV_SHOT_FLOAT(0.4f, 0x3eccccccU, 0.399999976f)}, {CONV_SHOT_FLOAT(1.11f, 0x3f8e147aU, 1.1099999f), 54784, -1.0f},
            {CONV_SHOT_FLOAT(2.22f, 0x400e147aU, 2.21999979f), 45056, 0.24f}, {CONV_SHOT_FLOAT(1.49f, 0x3fbeb851U, 1.48999989f), 57856, -1.14f}}},
    {{0, 10922, 10922, {0.45f, 58550, 0.0f}, {CONV_SHOT_FLOAT(1.23f, 0x3f9d70a3U, 1.2299999f), 62496, CONV_SHOT_FLOAT(0.18f, 0x3e3851ebU, 0.179999992f)},
         {CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f), 43024, CONV_SHOT_FLOAT(0.23f, 0x3e6b851eU, 0.229999989f)}, {0.83f, 44560, -0.42f}},
        {0, 10922, 10922, {CONV_SHOT_FLOAT(0.46f, 0x3eeb851eU, 0.459999979f), 58550, 0.0f}, {4.0f, 62496, CONV_SHOT_FLOAT(0.46f, 0x3eeb851eU, 0.459999979f)}, {0.63f, 40976, 0.25f},
            {CONV_SHOT_FLOAT(1.19f, 0x3f9851ebU, 1.18999994f), 51216, CONV_SHOT_FLOAT(-0.86f, 0xbf5c28f5U, -0.859999955f)}}},
    {{0, 10922, 10922, {0.48f, 39598, 0.06f}, {CONV_SHOT_FLOAT(0.54f, 0x3f0a3d70U, 0.539999962f), 45568, CONV_SHOT_FLOAT(0.15f, 0x3e199999U, 0.149999991f)},
         {CONV_SHOT_FLOAT(1.6f, 0x3fccccccU, 1.5999999f), 61440, 0.04f}, {1.68f, 59392, -0.01f}},
        {0, 10922, 10922, {CONV_SHOT_FLOAT(0.67f, 0x3f2b851eU, 0.669999957f), 40353, 0.03f},
            {CONV_SHOT_FLOAT(1.46f, 0x3fbae147U, 1.45999992f), 48640, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f)}, {3.82f, 62976, -0.04f}, {2.85f, 60416, -0.26f}}},
    {{0, 10922, 9102, {CONV_SHOT_FLOAT(1.7f, 0x3fd99999U, 1.69999993f), 40448, CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f)}, {0.5f, 51200, -0.63f},
         {CONV_SHOT_FLOAT(1.22f, 0x3f9c28f5U, 1.21999991f), 46592, 0.02f}, {0.5f, 55808, -0.11f}},
        {0, 10922, 9102, {CONV_SHOT_FLOAT(2.69f, 0x402c28f5U, 2.68999982f), 40960, CONV_SHOT_FLOAT(1.07f, 0x3f88f5c2U, 1.06999993f)}, {1.13f, 55296, -1.17f},
            {CONV_SHOT_FLOAT(2.68f, 0x402b851eU, 2.67999983f), 44544, CONV_SHOT_FLOAT(-0.31f, 0xbe9eb851U, -0.309999973f)}, {1.55f, 56320, -0.44f}}},
    {{0, 10922, 7281, {1.54f, 46080, CONV_SHOT_FLOAT(-0.73f, 0xbf3ae147U, -0.729999959f)}, {0.5f, 57856, -0.21f}, {0.58f, 40448, 0.02f}, {0.5f, 44032, 0.03f}},
        {0, 10922, 7281, {2.05f, 46080, CONV_SHOT_FLOAT(-1.12f, 0xbf8f5c28U, -1.11999989f)}, {CONV_SHOT_FLOAT(2.2f, 0x400cccccU, 2.19999981f), 50688, CONV_SHOT_FLOAT(0.56f, 0x3f0f5c28U, 0.559999943f)},
            {0.58f, 38912, 0.02f}, {0.88f, 46080, 0.03f}}},
    {{0, 10922, 10922, {CONV_SHOT_FLOAT(1.48f, 0x3fbd70a3U, 1.4799999f), 48128, -0.95f}, {0.53f, 57344, -1.68f},
         {CONV_SHOT_FLOAT(1.73f, 0x3fdd70a3U, 1.7299999f), 42496, CONV_SHOT_FLOAT(-0.91f, 0xbf68f5c2U, -0.909999967f)}, {0.48f, 50176, 0.04f}},
        {0, 10922, 10922, {2.54f, 46592, -0.95f}, {CONV_SHOT_FLOAT(2.13f, 0x400851ebU, 2.12999988f), 50688, CONV_SHOT_FLOAT(-2.74f, 0xc02f5c28U, -2.73999977f)},
            {2.31f, 40960, CONV_SHOT_FLOAT(-1.12f, 0xbf8f5c28U, -1.11999989f)}, {1.43f, 50176, 0.32f}}},
    {{1, 10922, 10922, {0.88f, 43008, -0.02f}, {0.5f, 49152, -0.06f}, {0.76f, 22528, CONV_SHOT_FLOAT(0.37f, 0x3ebd70a3U, 0.369999975f)},
         {0.76f, 20480, CONV_SHOT_FLOAT(-0.46f, 0xbeeb851eU, -0.459999979f)}},
        {1, 10922, 10922, {CONV_SHOT_FLOAT(1.24f, 0x3f9eb851U, 1.23999989f), 43008, -0.11f},
            {CONV_SHOT_FLOAT(1.36f, 0x3fae147aU, 1.3599999f), 54784, CONV_SHOT_FLOAT(-0.15f, 0xbe199999U, -0.149999991f)},
            {CONV_SHOT_FLOAT(1.36f, 0x3fae147aU, 1.3599999f), 22016, CONV_SHOT_FLOAT(0.86f, 0x3f5c28f5U, 0.859999955f)}, {1.5f, 12800, -1.15f}}},
    {{1, 10922, 10922, {1.5f, 39424, 0.41f}, {CONV_SHOT_FLOAT(1.23f, 0x3f9d70a3U, 1.2299999f), 41472, CONV_SHOT_FLOAT(-0.93f, 0xbf6e147aU, -0.929999948f)}, {0.64f, 22528, 0.16f},
         {CONV_SHOT_FLOAT(1.12f, 0x3f8f5c28U, 1.11999989f), 21504, CONV_SHOT_FLOAT(-0.28f, 0xbe8f5c28U, -0.279999971f)}},
        {1, 10922, 10922, {1.5f, 39424, 0.41f}, {CONV_SHOT_FLOAT(1.23f, 0x3f9d70a3U, 1.2299999f), 47616, CONV_SHOT_FLOAT(-1.21f, 0xbf9ae147U, -1.20999992f)},
            {CONV_SHOT_FLOAT(0.61f, 0x3f1c28f5U, 0.609999955f), 25600, 0.08f}, {CONV_SHOT_FLOAT(1.71f, 0x3fdae147U, 1.70999992f), 21504, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)}}},
    {{1, 10922, 10922, {0.38f, 40960, 0.01f}, {CONV_SHOT_FLOAT(0.68f, 0x3f2e147aU, 0.679999948f), 43520, 0.16f}, {0.47f, 21504, 0.0f},
         {CONV_SHOT_FLOAT(0.97f, 0x3f7851ebU, 0.969999969f), 21504, 0.01f}},
        {1, 10922, 10922, {0.38f, 40960, 0.01f}, {1.91f, 43520, 0.16f}, {0.35f, 24064, CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f)},
            {CONV_SHOT_FLOAT(2.42f, 0x401ae147U, 2.41999984f), 22528, 0.01f}}},
    {{0, 10922, 10922, {CONV_SHOT_FLOAT(4.42f, 0x408d70a3U, 4.4199996f), 44511, -1.39f}, {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 53009, CONV_SHOT_FLOAT(-0.28f, 0xbe8f5c28U, -0.279999971f)},
         {3.34f, 36819, 1.04f}, {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 43844, CONV_SHOT_FLOAT(-0.8f, 0xbf4cccccU, -0.799999952f)}},
        {0, 10922, 10922, {CONV_SHOT_FLOAT(4.42f, 0x408d70a3U, 4.4199996f), 44511, CONV_SHOT_FLOAT(-1.19f, 0xbf9851ebU, -1.18999994f)}, {3.1f, 47377, 0.25f}, {3.34f, 36307, 1.04f},
            {1.14f, 41284, CONV_SHOT_FLOAT(-1.61f, 0xbfce147aU, -1.6099999f)}}},
    {{0, 10922, 10922, {5.08f, 48095, -0.39f}, {1.17f, 53521, CONV_SHOT_FLOAT(-0.3f, 0xbe999999U, -0.299999982f)}, {2.36f, 36819, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f)},
         {1.14f, 38724, CONV_SHOT_FLOAT(-0.23f, 0xbe6b851eU, -0.229999989f)}},
        {0, 10922, 10922, {5.08f, 48095, -0.39f}, {2.35f, 53521, CONV_SHOT_FLOAT(-0.3f, 0xbe999999U, -0.299999982f)}, {1.79f, 38867, CONV_SHOT_FLOAT(-0.36f, 0xbeb851ebU, -0.359999985f)},
            {1.75f, 44356, -0.08f}}},
    {{0, 10922, 10922, {3.32f, 41951, -1.17f}, {CONV_SHOT_FLOAT(1.34f, 0x3fab851eU, 1.33999991f), 45332, 0.04f}, {CONV_SHOT_FLOAT(4.82f, 0x409a3d70U, 4.81999969f), 58835, 0.94f},
         {CONV_SHOT_FLOAT(0.81f, 0x3f4f5c28U, 0.809999943f), 61776, CONV_SHOT_FLOAT(-0.36f, 0xbeb851ebU, -0.359999985f)}},
        {0, 10922, 10922, {3.32f, 41951, -1.28f}, {CONV_SHOT_FLOAT(1.74f, 0x3fdeb851U, 1.73999989f), 49428, 0.25f}, {5.29f, 58835, 0.94f}, {2.05f, 60752, -1.0f}}},
    {{0, 10922, 10922, {1.06f, 46608, -0.25f}, {CONV_SHOT_FLOAT(0.61f, 0x3f1c28f5U, 0.609999955f), 51254, 0.03f}, {0.69f, 45045, CONV_SHOT_FLOAT(-0.14f, 0xbe0f5c28U, -0.139999986f)},
         {CONV_SHOT_FLOAT(0.85f, 0x3f599999U, 0.849999964f), 44533, CONV_SHOT_FLOAT(0.17f, 0x3e2e147aU, 0.169999987f)}},
        {0, 10922, 10922, {1.15f, 44048, -0.42f}, {CONV_SHOT_FLOAT(1.69f, 0x3fd851ebU, 1.68999994f), 48694, 0.77f},
            {CONV_SHOT_FLOAT(0.74f, 0x3f3d70a3U, 0.73999995f), 43509, CONV_SHOT_FLOAT(-0.14f, 0xbe0f5c28U, -0.139999986f)}, {2.56f, 44533, 0.53f}}},
    {{0, 10922, 9102, {1.03f, 37888, CONV_SHOT_FLOAT(-0.1f, 0xbdccccccU, -0.099999994f)}, {CONV_SHOT_FLOAT(0.74f, 0x3f3d70a3U, 0.73999995f), 41520, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)},
         {CONV_SHOT_FLOAT(0.87f, 0x3f5eb851U, 0.869999945f), 41984, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)},
         {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 45622, CONV_SHOT_FLOAT(0.1f, 0x3dccccccU, 0.099999994f)}},
        {0, 10922, 9102, {1.03f, 38400, -0.13f}, {1.3f, 48688, 0.04f}, {CONV_SHOT_FLOAT(0.86f, 0x3f5c28f5U, 0.859999955f), 39424, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)},
            {CONV_SHOT_FLOAT(1.48f, 0x3fbd70a3U, 1.4799999f), 43574, CONV_SHOT_FLOAT(0.43f, 0x3edc28f5U, 0.429999977f)}}},
    {{0, 10922, 9102, {0.89f, 39936, 0.13f}, {0.52f, 47207, CONV_SHOT_FLOAT(-0.23f, 0xbe6b851eU, -0.229999989f)}, {0.76f, 43509, 0.39f},
         {CONV_SHOT_FLOAT(0.91f, 0x3f68f5c2U, 0.909999967f), 45126, -0.57f}},
        {0, 10922, 9102, {0.7f, 40960, CONV_SHOT_FLOAT(0.17f, 0x3e2e147aU, 0.169999987f)}, {1.54f, 47207, CONV_SHOT_FLOAT(-0.73f, 0xbf3ae147U, -0.729999959f)},
            {1.17f, 42997, CONV_SHOT_FLOAT(0.55f, 0x3f0cccccU, 0.549999952f)}, {2.35f, 45126, CONV_SHOT_FLOAT(-1.74f, 0xbfdeb851U, -1.73999989f)}}},
    {{0, 10922, 10922, {0.94f, 39321, 0.22f}, {0.65f, 43474, -0.42f}, {0.88f, 42963, 0.02f},
         {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 48588, CONV_SHOT_FLOAT(-0.05f, 0xbd4cccccU, -0.049999997f)}},
        {0, 10922, 10922, {0.94f, 39319, 0.22f}, {CONV_SHOT_FLOAT(1.94f, 0x3ff851ebU, 1.93999994f), 42962, -1.03f}, {1.18f, 42962, 0.02f},
            {CONV_SHOT_FLOAT(1.69f, 0x3fd851ebU, 1.68999994f), 49610, CONV_SHOT_FLOAT(-0.05f, 0xbd4cccccU, -0.049999997f)}}},
    {{0, 10922, 10922, {0.52f, 44991, 0.0f}, {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 44977, CONV_SHOT_FLOAT(-0.1f, 0xbdccccccU, -0.099999994f)},
         {CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f), 39410, 0.01f}, {0.59f, 44492, 0.03f}},
        {0, 10922, 10922, {0.52f, 43450, 0.0f}, {CONV_SHOT_FLOAT(1.99f, 0x3ffeb851U, 1.98999989f), 44977, CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f)},
            {CONV_SHOT_FLOAT(0.73f, 0x3f3ae147U, 0.729999959f), 39410, 0.01f}, {1.67f, 43972, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f)}}},
    {{0, 10922, 10922, {1.67f, 39920, -0.21f}, {CONV_SHOT_FLOAT(0.6f, 0x3f199999U, 0.599999964f), 45025, -0.24f}, {CONV_SHOT_FLOAT(2.21f, 0x400d70a3U, 2.2099998f), 42964, 0.02f},
         {0.59f, 48094, CONV_SHOT_FLOAT(-0.66f, 0xbf28f5c2U, -0.659999967f)}},
        {0, 10922, 10922, {1.67f, 40884, -0.21f}, {CONV_SHOT_FLOAT(2.2f, 0x400cccccU, 2.19999981f), 45025, -0.24f}, {CONV_SHOT_FLOAT(2.21f, 0x400d70a3U, 2.2099998f), 42964, 0.02f},
            {2.07f, 48594, -1.05f}}} SHEN_ARRAY_END};
#undef CONV_SHOT_FLOAT
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
#define CONV_SHOT_FLOAT(value, bits, exact) exact
const SHEN_ARRAY(ConversationSameAxisShot, 16, kConversationSameAxisShots) = {
    SHEN_ARRAY_BEGIN{0, {-0.26f, 0.16f, -0.47f}, {0.12f, 0.04f, 0.06f}, {CONV_SHOT_FLOAT(-0.23f, 0xbe6b851eU, -0.229999989f), -0.02f, -0.47f},
        {0.13f, CONV_SHOT_FLOAT(0.1f, 0x3dccccccU, 0.099999994f), 0.06f}},
    {0, {-0.24f, 0.01f, CONV_SHOT_FLOAT(-0.61f, 0xbf1c28f5U, -0.609999955f)}, {CONV_SHOT_FLOAT(0.1f, 0x3dccccccU, 0.099999994f), 0.03f, CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f)},
        {CONV_SHOT_FLOAT(-0.18f, 0xbe3851ebU, -0.179999992f), 0.02f, -0.47f}, {0.11f, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f), 0.04f}},
    {0, {CONV_SHOT_FLOAT(-0.18f, 0xbe3851ebU, -0.179999992f), 0.02f, CONV_SHOT_FLOAT(-0.46f, 0xbeeb851eU, -0.459999979f)}, {0.04f, 0.08f, CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f)},
        {CONV_SHOT_FLOAT(-0.3f, 0xbe999999U, -0.299999982f), CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), -0.63f}, {CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f), 0.03f, -0.06f}},
    {0, {-0.39f, -0.04f, CONV_SHOT_FLOAT(-0.54f, 0xbf0a3d70U, -0.539999962f)}, {0.11f, CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f), -0.01f},
        {-0.21f, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f), CONV_SHOT_FLOAT(-0.62f, 0xbf1eb851U, -0.619999945f)}, {CONV_SHOT_FLOAT(0.1f, 0x3dccccccU, 0.099999994f), 0.02f, 0.02f}},
    {1, {-0.29f, CONV_SHOT_FLOAT(-0.05f, 0xbd4cccccU, -0.049999997f), CONV_SHOT_FLOAT(-0.46f, 0xbeeb851eU, -0.459999979f)}, {0.02f, CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), -0.11f},
        {0.39f, CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f), -0.44f}, {-0.03f, 0.06f, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)}},
    {0, {CONV_SHOT_FLOAT(-0.34f, 0xbeae147aU, -0.339999974f), CONV_SHOT_FLOAT(0.18f, 0x3e3851ebU, 0.179999992f), CONV_SHOT_FLOAT(-0.31f, 0xbe9eb851U, -0.309999973f)},
        {CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), 0.08f, -0.03f}, {-0.19f, 0.12f, -0.41f}, {0.06f, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f), -0.02f}},
    {0, {-0.16f, CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), CONV_SHOT_FLOAT(-0.4f, 0xbeccccccU, -0.399999976f)},
        {0.01f, CONV_SHOT_FLOAT(0.1f, 0x3dccccccU, 0.099999994f), CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)}, {CONV_SHOT_FLOAT(-0.27f, 0xbe8a3d70U, -0.269999981f), 0.08f, -0.39f},
        {CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f), CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f), CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f)}},
    {0, {-0.21f, CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), -0.41f}, {0.04f, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f), -0.02f},
        {-0.24f, CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f), -0.35f},
        {CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f), CONV_SHOT_FLOAT(0.1f, 0x3dccccccU, 0.099999994f), CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f)}},
    {0, {-0.19f, 0.0f, -0.42f}, {0.02f, CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f), -0.04f}, {-0.08f, 0.16f, -0.44f}, {0.03f, 0.08f, 0.03f}},
    {1, {-0.45f, -0.19f, -0.57f}, {CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), 0.02f, -0.03f}, {0.42f, CONV_SHOT_FLOAT(0.23f, 0x3e6b851eU, 0.229999989f), -0.52f},
        {-0.06f, 0.06f, -0.12f}},
    {0, {-0.53f, 0.19f, -0.53f}, {0.02f, 0.01f, -0.06f}, {-0.25f, -0.19f, -0.77f}, {0.02f, -0.01f, CONV_SHOT_FLOAT(-0.05f, 0xbd4cccccU, -0.049999997f)}},
    {0, {CONV_SHOT_FLOAT(-0.2f, 0xbe4cccccU, -0.199999988f), CONV_SHOT_FLOAT(0.09f, 0x3db851ebU, 0.0899999961f), CONV_SHOT_FLOAT(-0.61f, 0xbf1c28f5U, -0.609999955f)}, {-0.02f, 0.04f, -0.03f},
        {CONV_SHOT_FLOAT(-0.43f, 0xbedc28f5U, -0.429999977f), CONV_SHOT_FLOAT(-0.14f, 0xbe0f5c28U, -0.139999986f), -0.58f},
        {CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), 0.02f, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)}},
    {0, {CONV_SHOT_FLOAT(-0.55f, 0xbf0cccccU, -0.549999952f), 0.22f, CONV_SHOT_FLOAT(-0.62f, 0xbf1eb851U, -0.619999945f)}, {-0.01f, -0.02f, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)},
        {CONV_SHOT_FLOAT(-0.31f, 0xbe9eb851U, -0.309999973f), CONV_SHOT_FLOAT(0.17f, 0x3e2e147aU, 0.169999987f), CONV_SHOT_FLOAT(-0.81f, 0xbf4f5c28U, -0.809999943f)}, {-0.02f, -0.04f, -0.01f}},
    {0, {-0.5f, -0.19f, CONV_SHOT_FLOAT(-0.62f, 0xbf1eb851U, -0.619999945f)}, {0.0f, 0.0f, -0.08f}, {-0.24f, 0.0f, CONV_SHOT_FLOAT(-0.74f, 0xbf3d70a3U, -0.73999995f)},
        {0.0f, -0.01f, CONV_SHOT_FLOAT(-0.05f, 0xbd4cccccU, -0.049999997f)}},
    {0, {-0.52f, CONV_SHOT_FLOAT(-0.27f, 0xbe8a3d70U, -0.269999981f), -0.53f}, {0.08f, 0.01f, -0.03f}, {-0.38f, CONV_SHOT_FLOAT(-0.14f, 0xbe0f5c28U, -0.139999986f), -0.52f},
        {CONV_SHOT_FLOAT(0.07f, 0x3d8f5c28U, 0.0699999928f), 0.03f, -0.02f}},
    {0, {-0.51f, CONV_SHOT_FLOAT(-0.07f, 0xbd8f5c28U, -0.0699999928f), CONV_SHOT_FLOAT(-0.55f, 0xbf0cccccU, -0.549999952f)}, {-0.01f, 0.02f, CONV_SHOT_FLOAT(-0.09f, 0xbdb851ebU, -0.0899999961f)},
        {CONV_SHOT_FLOAT(-0.31f, 0xbe9eb851U, -0.309999973f), CONV_SHOT_FLOAT(0.05f, 0x3d4cccccU, 0.049999997f), -0.71f},
        {0.0f, -0.01f, CONV_SHOT_FLOAT(-0.05f, 0xbd4cccccU, -0.049999997f)}} SHEN_ARRAY_END};
#undef CONV_SHOT_FLOAT
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kConversationCueTransitionKinds[36] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const ConversationOffsetShot kConversationOffsetShots[9] = {{ 0U,
                                                                                 0U,
                                                                                 0.0f,
                                                                                 { -0.22f,  0.14999999f,  -0.41f},
                                                                                 { 0.11f,  0.03f,  0.06999999f},
                                                                                 { -0.19f,  0.02f,  -0.39999998f},
                                                                                 { 0.11f,  0.089999996f,  0.06999999f}},
    { 0U,
         0U,
         0.0f,
         { -0.22f,  -0.03f,  -0.57f},
         { 0.08f,  0.04f,  0.06f},
         { -0.19f,  0.02f,  -0.5f},
         { 0.08f,  0.049999997f,  0.06f}},
    { 0U,
         0U,
         0.0f,
         { -0.21f,  0.02f,  -0.48f},
         { 0.02f,  0.04f,  -0.049999997f},
         { -0.39f,  0.06999999f,  -0.57f},
         { 0.02f,  0.0f,  -0.04f}},
    { 0U,
         0U,
         0.0f,
         { -0.26999998f,  -0.19f,  -0.66999996f},
         { 0.08f,  0.0f,  0.02f},
         { -0.33999997f,  0.049999997f,  -0.48f},
         { 0.089999996f,  0.0f,  0.02f}},
    { 0U,
         1U,
         150.0f,
         { -0.44f,  -0.08f,  -0.51f},
         { -0.02f,  0.06999999f,  -0.13f},
         { 0.39f,  -0.089999996f,  -0.52f},
         { -0.02f,  0.06999999f,  -0.13f}},
    { 0U,
         0U,
         0.0f,
         { -0.41f,  0.26f,  -0.42999998f},
         { 0.08f,  0.01f,  -0.06999999f},
         { -0.22f,  0.25f,  -0.42f},
         { 0.08f,  0.04f,  -0.04f}},
    { 0U,
         0U,
         0.0f,
         { -0.13f,  0.08f,  -0.61999995f},
         { -0.01f,  0.08f,  -0.08f},
         { -0.41f,  0.0f,  -0.5f},
         { 0.06999999f,  0.03f,  -0.06999999f}},
    { 0U,
         0U,
         0.0f,
         { -0.22f,  -0.03f,  -0.44f},
         { 0.06f,  0.089999996f,  -0.03f},
         { -0.29f,  0.01f,  -0.30999997f},
         { 0.04f,  0.089999996f,  -0.06f}},
    { 0U,
         0U,
         0.0f,
         { -0.13999999f,  0.08f,  -0.45f},
         { 0.089999996f,  0.08f,  -0.04f},
         { -0.12f,  0.14999999f,  -0.42f},
         { 0.08f,  0.11f,  -0.01f}}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const ConversationAuthorShot kConversationAuthorShots[46] = {{ 0U,
                                                                                  0U,
                                                                                  90.0f,
                                                                                  10922,
                                                                                  10922,
                                                                                  { 2.87f,  45133,  0.21f},
                                                                                  { 0.90999997f,  47672,  -0.83f},
                                                                                  { 1.63f,  41553,  0.39999998f},
                                                                                  { 0.90999997f,  44593,  -0.82f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 2.87f,  45133,  0.21f},
         { 1.64f,  55296,  -1.0699999f},
         { 1.63f,  41553,  0.39999998f},
         { 1.26f,  51712,  -1.29f}},
    { 0U,
         0U,
         150.0f,
         10922,
         10922,
         { 2.79f,  37180,  -0.52f},
         { 0.63f,  41966,  -0.53999996f},
         { 3.0f,  43833,  -0.75f},
         { 0.63f,  51726,  -0.53999996f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 2.79f,  37180,  -0.52f},
         { 0.9f,  53760,  -0.64f},
         { 3.0f,  43833,  -0.75f},
         { 1.56f,  59904,  -0.64f}},
    { 0U,
         0U,
         150.0f,
         10922,
         10922,
         { 0.82f,  44573,  0.35f},
         { 0.39999998f,  55356,  -0.22999999f},
         { 2.79f,  40964,  -1.2199999f},
         { 0.39999998f,  60538,  -0.41f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 0.97999996f,  42496,  0.61999995f},
         { 1.3699999f,  53248,  -1.0f},
         { 2.79f,  45568,  -1.2199999f},
         { 1.75f,  56320,  -0.19f}},
    { 0U,
         0U,
         90.0f,
         10922,
         7281,
         { 0.72999996f,  39391,  0.24f},
         { 0.59999996f,  43281,  -0.33999997f},
         { 0.72999996f,  39379,  0.24f},
         { 0.59999996f,  41796,  -0.19f}},
    { 0U,
         0U,
         3.0f,
         10922,
         7281,
         { 0.72999996f,  38400,  0.16f},
         { 1.41f,  45568,  -0.76f},
         { 0.72999996f,  38400,  0.16f},
         { 1.41f,  40448,  -0.57f}},
    { 0U,
         0U,
         90.0f,
         5461,
         10922,
         { 0.63f,  38900,  0.08f},
         { 0.36999997f,  40053,  0.04f},
         { 0.76f,  42003,  0.0f},
         { 0.36999997f,  51870,  -0.03f}},
    { 0U,
         0U,
         3.0f,
         5461,
         10922,
         { 0.63f,  36352,  0.099999994f},
         { 0.44f,  48125,  -0.03f},
         { 0.76f,  40955,  0.06f},
         { 1.3499999f,  52736,  -0.38f}},
    { 0U,
         0U,
         300.0f,
         10922,
         7281,
         { 0.54999995f,  45217,  -0.35999998f},
         { 0.29999998f,  52356,  -0.06999999f},
         { 0.55999994f,  39689,  0.11f},
         { 0.29999998f,  44654,  -0.03f}},
    { 0U,
         0U,
         3.0f,
         10922,
         7281,
         { 0.67999995f,  41984,  -0.90999997f},
         { 1.5f,  44213,  -0.48999998f},
         { 0.67999995f,  39424,  0.12f},
         { 1.5f,  45568,  -0.17999999f}},
    { 0U,
         0U,
         90.0f,
         10922,
         7281,
         { 0.53f,  39406,  0.47f},
         { 0.42999998f,  44058,  -0.44f},
         { 0.52f,  39520,  0.03f},
         { 0.42f,  41477,  -0.01f}},
    { 0U,
         0U,
         3.0f,
         10922,
         7281,
         { 0.54999995f,  40448,  0.32f},
         { 1.0899999f,  52405,  -0.94f},
         { 0.52f,  37888,  0.089999996f},
         { 0.65999997f,  43701,  -0.06f}},
    { 0U,
         0U,
         150.0f,
         5461,
         12743,
         { 0.39999998f,  38678,  0.02f},
         { 0.79999995f,  37074,  0.12f},
         { 0.57f,  43885,  0.11f},
         { 0.65999997f,  47294,  -0.11f}},
    { 0U,
         0U,
         3.0f,
         5461,
         12743,
         { 0.61999995f,  36864,  0.06f},
         { 0.79999995f,  39605,  0.089999996f},
         { 0.7f,  43520,  0.08f},
         { 1.5799999f,  52405,  -0.32999998f}},
    { 0U,
         0U,
         300.0f,
         5461,
         10922,
         { 0.48999998f,  44143,  -0.22999999f},
         { 0.48999998f,  41565,  0.29f},
         { 0.65999997f,  44142,  -0.25f},
         { 0.48999998f,  50450,  0.30999997f}},
    { 0U,
         0U,
         3.0f,
         5461,
         10922,
         { 0.48999998f,  43008,  -0.22999999f},
         { 0.42999998f,  50869,  0.29f},
         { 1.14f,  43520,  -0.48f},
         { 1.66f,  48640,  1.4499999f}},
    { 0U,
         0U,
         60.0f,
         10922,
         9102,
         { 0.63f,  41984,  0.02f},
         { 0.60999995f,  51712,  0.02f},
         { 0.45999998f,  40960,  0.12f},
         { 0.48f,  49664,  -0.21f}},
    { 0U,
         0U,
         3.0f,
         10922,
         9102,
         { 0.63f,  40448,  0.049999997f},
         { 1.13f,  55989,  0.02f},
         { 0.39999998f,  40960,  0.099999994f},
         { 1.6899999f,  41984,  -0.11f}},
    { 0U,
         0U,
         60.0f,
         10922,
         7281,
         { 0.41f,  39936,  0.099999994f},
         { 0.60999995f,  45056,  -0.27999997f},
         { 0.39999998f,  39424,  0.06f},
         { 0.48f,  38400,  -0.12f}},
    { 0U,
         0U,
         3.0f,
         10922,
         7281,
         { 0.41f,  39936,  0.099999994f},
         { 1.3299999f,  48821,  0.27999997f},
         { 0.39999998f,  38409,  0.08f},
         { 0.48f,  48640,  -0.04f}},
    { 0U,
         0U,
         300.0f,
         9102,
         10922,
         { 0.22999999f,  48640,  0.099999994f},
         { 0.60999995f,  36864,  0.08f},
         { 0.35f,  39936,  0.08f},
         { 0.63f,  44544,  -0.049999997f}},
    { 0U,
         0U,
         3.0f,
         9102,
         10922,
         { 0.22999999f,  48640,  0.099999994f},
         { 0.60999995f,  36864,  -0.08f},
         { 0.51f,  38409,  0.11f},
         { 0.91999996f,  45568,  -0.16999999f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 1.0f,  40960,  -0.16f},
         { 0.42f,  51200,  -0.03f},
         { 1.06f,  45056,  -0.33999997f},
         { 0.45999998f,  63488,  -0.06999999f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 1.41f,  42496,  -0.48999998f},
         { 1.29f,  56320,  0.27999997f},
         { 1.93f,  44032,  -0.69f},
         { 1.64f,  62464,  -0.29f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 0.95f,  44032,  0.14999999f},
         { 0.59999996f,  50176,  -0.27999997f},
         { 0.77f,  38400,  0.14999999f},
         { 0.59f,  42496,  -0.26999998f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 1.77f,  44032,  -0.13f},
         { 1.4399999f,  54784,  -0.47f},
         { 1.38f,  38400,  -0.16999999f},
         { 1.2399999f,  47616,  -0.21f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 1.16f,  39936,  0.35f},
         { 0.45f,  45056,  -0.57f},
         { 1.04f,  46080,  0.25f},
         { 0.64f,  51200,  -0.35999998f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 1.16f,  39936,  0.39999998f},
         { 1.1099999f,  54784,  -1.0f},
         { 2.2199998f,  45056,  0.24f},
         { 1.4899999f,  57856,  -1.14f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 0.44f,  44544,  0.049999997f},
         { 0.39f,  55808,  -0.08f},
         { 0.44f,  44544,  0.049999997f},
         { 0.39f,  55808,  -0.08f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 0.42999998f,  40448,  0.049999997f},
         { 1.26f,  48640,  -0.03f},
         { 0.42999998f,  40448,  0.049999997f},
         { 1.26f,  48640,  -0.03f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 1.04f,  45056,  0.19f},
         { 0.41f,  56834,  -0.24f},
         { 1.04f,  45056,  0.19f},
         { 0.41f,  56834,  -0.24f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 1.02f,  41472,  0.01f},
         { 1.5899999f,  49687,  -0.38f},
         { 1.02f,  41472,  0.01f},
         { 1.5899999f,  49687,  -0.38f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 2.86f,  45056,  -0.42999998f},
         { 0.5f,  56855,  -0.59f},
         { 2.86f,  45056,  -0.42999998f},
         { 0.5f,  56855,  -0.59f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 2.86f,  45056,  -0.42999998f},
         { 1.7399999f,  63511,  -0.66999996f},
         { 2.86f,  45056,  -0.42999998f},
         { 1.7399999f,  63511,  -0.66999996f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 0.58f,  58368,  -0.04f},
         { 0.5f,  43520,  0.089999996f},
         { 0.58f,  58368,  -0.04f},
         { 0.5f,  43520,  0.089999996f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 2.1299999f,  62976,  0.01f},
         { 0.5f,  44544,  -0.099999994f},
         { 2.1299999f,  62976,  0.01f},
         { 0.5f,  44544,  -0.099999994f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 0.47f,  44032,  0.32999998f},
         { 0.5f,  53760,  -0.24f},
         { 0.47f,  44032,  0.32999998f},
         { 0.5f,  53760,  -0.24f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 0.89f,  41984,  0.26999998f},
         { 1.39f,  52736,  -0.88f},
         { 0.89f,  41984,  0.26999998f},
         { 1.39f,  52736,  -0.88f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 0.45f,  45056,  -0.06999999f},
         { 0.60999995f,  47616,  0.24f},
         { 0.45f,  45056,  -0.06999999f},
         { 0.60999995f,  47616,  0.24f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 1.5f,  43520,  -0.60999995f},
         { 1.8199999f,  50176,  0.97999996f},
         { 1.5f,  43520,  -0.60999995f},
         { 1.8199999f,  50176,  0.97999996f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 3.61f,  41984,  -0.01f},
         { 0.5f,  48640,  -0.52f},
         { 3.61f,  41984,  -0.01f},
         { 0.5f,  48640,  -0.52f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 3.61f,  41984,  -0.01f},
         { 1.3699999f,  56832,  -0.66999996f},
         { 3.61f,  41984,  -0.01f},
         { 1.3699999f,  56832,  -0.66999996f}},
    { 0U,
         0U,
         0.0f,
         10922,
         10922,
         { 4.1f,  40448,  0.0f},
         { 0.45f,  49152,  -0.19999999f},
         { 4.1f,  40448,  0.0f},
         { 0.45f,  49152,  -0.19999999f}},
    { 0U,
         0U,
         3.0f,
         10922,
         10922,
         { 4.1f,  40448,  0.0f},
         { 1.3599999f,  54272,  -0.45999998f},
         { 4.1f,  40448,  0.0f},
         { 1.3599999f,  54272,  -0.45999998f}}};
#endif

#if (!SHENMUE_IS_DC || SHENMUE_IS_S1)
const SHEN_ARRAY(ConversationCyclePolicy, 289, kConvCamCycleFilterPolicyByCharaId) = {SHEN_ARRAY_BEGIN{0, SHEN_NAME4('A', 'K', 'I', 'R')},
    {0, SHEN_NAME4('S', 'O', 'R', 'Y')}, {0, SHEN_NAME4('I', 'W', 'A', 'O')}, {0, SHEN_NAME4('J', 'A', 'K', 'R')}, {0, SHEN_NAME4('F', 'U', 'K', 'U')},
    {0, SHEN_NAME4('I', 'N', 'E', '_')}, {0, SHEN_NAME4('K', 'I', 'S', 'Y')}, {0, SHEN_NAME4('T', 'A', 'I', 'J')}, {0, SHEN_NAME4('C', 'H', 'A', 'I')},
    {0, SHEN_NAME4('K', 'U', 'R', 'A')}, {0, SHEN_NAME4('K', 'U', 'R', 'B')}, {0, SHEN_NAME4('K', 'A', 'M', 'E')}, {0, SHEN_NAME4('J', 'I', 'M', 'Y')},
    {0, SHEN_NAME4('T', 'O', 'N', 'Y')}, {0, SHEN_NAME4('S', 'M', 'T', 'H')}, {1, SHEN_NAME4('A', 'K', 'M', 'I')}, {2, SHEN_NAME4('Y', 'O', 'K', 'O')},
    {0, SHEN_NAME4('Y', 'U', 'K', 'K')}, {0, SHEN_NAME4('S', 'Y', 'Z', 'U')}, {0, SHEN_NAME4('J', 'U', 'K', 'Y')}, {2, SHEN_NAME4('O', 'I', 'S', 'I')},
    {0, SHEN_NAME4('N', 'A', 'M', 'S')}, {0, SHEN_NAME4('S', 'E', 'T', 'A')}, {0, SHEN_NAME4('M', 'T', 'U', 'K')}, {0, SHEN_NAME4('H', 'O', 'R', 'S')},
    {1, SHEN_NAME4('S', 'N', 'K', 'C')}, {0, SHEN_NAME4('Y', 'O', 'S', 'E')}, {0, SHEN_NAME4('M', 'R', 'I', 'G')}, {0, SHEN_NAME4('N', 'I', 'T', 'O')},
    {0, SHEN_NAME4('T', 'S', 'U', 'C')}, {0, SHEN_NAME4('H', 'A', 'T', 'O')}, {0, SHEN_NAME4('I', 'T', 'O', 'I')}, {1, SHEN_NAME4('T', 'U', 'R', 'U')},
    {0, SHEN_NAME4('K', 'U', 'R', 'I')}, {1, SHEN_NAME4('A', 'O', 'K', 'I')}, {1, SHEN_NAME4('M', 'A', 'D', 'A')}, {0, SHEN_NAME4('E', 'T', 'K', 'O')},
    {1, SHEN_NAME4('B', 'U', 'S', 'S')}, {0, SHEN_NAME4('T', 'O', 'M', '_')}, {1, SHEN_NAME4('H', 'I', 'R', 'A')}, {0, SHEN_NAME4('H', 'I', 'S', 'A')},
    {1, SHEN_NAME4('Y', 'U', 'R', 'I')}, {1, SHEN_NAME4('N', 'A', 'N', 'S')}, {0, SHEN_NAME4('H', 'R', 'K', 'O')}, {0, SHEN_NAME4('A', 'K', 'S', 'K')},
    {0, SHEN_NAME4('M', 'R', 'U', 'A')}, {2, SHEN_NAME4('H', 'O', 'N', 'D')}, {1, SHEN_NAME4('O', 'N', 'R', 'R')}, {1, SHEN_NAME4('T', 'A', 'T', 'M')},
    {1, SHEN_NAME4('K', 'Y', 'U', 'R')}, {1, SHEN_NAME4('U', 'N', 'O', '_')}, {1, SHEN_NAME4('K', 'Y', 'O', 'H')}, {0, SHEN_NAME4('A', 'S', 'D', 'A')},
    {0, SHEN_NAME4('Y', 'A', 'M', 'A')}, {0, SHEN_NAME4('M', 'I', 'S', 'M')}, {0, SHEN_NAME4('K', 'O', 'N', 'D')}, {1, SHEN_NAME4('R', 'N', 'K', 'T')},
    {0, SHEN_NAME4('N', 'O', 'R', 'K')}, {2, SHEN_NAME4('Y', 'I', 'W', 'A')}, {0, SHEN_NAME4('Y', 'N', 'H', 'S')}, {0, SHEN_NAME4('K', 'K', 'B', 'N')},
    {1, SHEN_NAME4('Y', 'O', 'P', 'A')}, {0, SHEN_NAME4('C', 'A', 'T', 'M')}, {2, SHEN_NAME4('K', 'J', 'I', 'Y')}, {2, SHEN_NAME4('T', 'S', 'H', 'P')},
    {0, SHEN_NAME4('E', 'I', 'I', 'U')}, {1, SHEN_NAME4('P', 'E', 'D', 'R')}, {1, SHEN_NAME4('P', 'A', 'U', 'R')}, {0, SHEN_NAME4('T', 'O', 'M', '1')},
    {1, SHEN_NAME4('K', 'E', 'B', 'A')}, {1, SHEN_NAME4('K', 'E', 'B', 'B')}, {1, SHEN_NAME4('K', 'E', 'B', 'C')}, {1, SHEN_NAME4('K', 'E', 'B', 'D')},
    {2, SHEN_NAME4('S', 'T', 'P', '1')}, {1, SHEN_NAME4('S', 'A', 'G', 'A')}, {0, SHEN_NAME4('M', 'S', 'Y', 'U')}, {0, SHEN_NAME4('R', 'Y', 'B', 'I')},
    {1, SHEN_NAME4('K', 'Y', 'A', 'S')}, {0, SHEN_NAME4('S', 'I', 'I', 'N')}, {0, SHEN_NAME4('S', 'K', 'G', 'K')}, {1, SHEN_NAME4('T', 'K', 'N', 'N')},
    {1, SHEN_NAME4('K', 'I', 'M', '_')}, {1, SHEN_NAME4('K', 'O', 'K', 'A')}, {1, SHEN_NAME4('M', 'I', 'K', 'M')}, {1, SHEN_NAME4('N', 'S', 'M', 'R')},
    {2, SHEN_NAME4('T', 'K', 'Y', 'M')}, {1, SHEN_NAME4('M', 'T', 'U', 'R')}, {1, SHEN_NAME4('E', 'D', 'S', 'T')}, {0, SHEN_NAME4('M', 'Y', 'K', 'N')},
    {0, SHEN_NAME4('T', 'M', 'N', 'Y')}, {0, SHEN_NAME4('M', 'Y', 'T', 'Y')}, {1, SHEN_NAME4('H', 'R', 'O', 'T')}, {1, SHEN_NAME4('K', 'Y', 'K', 'W')},
    {2, SHEN_NAME4('M', 'W', 'A', 'K')}, {0, SHEN_NAME4('M', 'K', 'I', 'I')}, {0, SHEN_NAME4('H', 'R', 'E', 'O')}, {0, SHEN_NAME4('S', 'C', 'K', 'O')},
    {1, SHEN_NAME4('E', 'I', 'K', 'K')}, {1, SHEN_NAME4('K', 'U', 'K', 'T')}, {0, SHEN_NAME4('J', 'O', 'H', 'N')}, {0, SHEN_NAME4('C', 'M', 'A', 'L')},
    {1, SHEN_NAME4('S', 'A', 'T', 'M')}, {1, SHEN_NAME4('B', 'I', 'K', 'A')}, {1, SHEN_NAME4('B', 'I', 'K', 'B')}, {1, SHEN_NAME4('T', 'M', 'M', 'R')},
    {1, SHEN_NAME4('M', 'E', 'Y', 'S')}, {1, SHEN_NAME4('T', 'Y', 'H', 'G')}, {1, SHEN_NAME4('K', 'J', 'H', 'S')}, {1, SHEN_NAME4('T', 'Y', 'M', 'K')},
    {2, SHEN_NAME4('F', 'S', 'M', 'I')}, {2, SHEN_NAME4('F', 'S', 'M', 'F')}, {1, SHEN_NAME4('S', 'I', 'N', 'D')}, {0, SHEN_NAME4('M', 'A', 'S', 'R')},
    {0, SHEN_NAME4('O', 'N', 'O', '_')}, {1, SHEN_NAME4('M', 'I', 'K', 'I')}, {1, SHEN_NAME4('H', 'A', 'T', 'R')}, {1, SHEN_NAME4('Y', 'A', 'M', 'O')},
    {1, SHEN_NAME4('N', 'O', 'M', 'R')}, {0, SHEN_NAME4('M', 'E', 'G', 'M')}, {0, SHEN_NAME4('M', 'A', 'Y', 'M')}, {1, SHEN_NAME4('Y', 'K', 'D', 'M')},
    {1, SHEN_NAME4('Y', 'O', 'S', '1')}, {1, SHEN_NAME4('Y', 'O', 'S', '2')}, {1, SHEN_NAME4('Y', 'O', 'B', '1')}, {1, SHEN_NAME4('Y', 'O', 'B', '2')},
    {1, SHEN_NAME4('Y', 'J', 'J', 'I')}, {1, SHEN_NAME4('Y', 'B', 'B', 'A')}, {1, SHEN_NAME4('S', 'U', 'M', 'I')}, {0, SHEN_NAME4('K', 'O', 'M', 'N')},
    {0, SHEN_NAME4('S', 'A', 'J', 'O')}, {2, SHEN_NAME4('K', 'O', 'T', 'D')}, {1, SHEN_NAME4('S', 'K', 'M', 'T')}, {0, SHEN_NAME4('K', 'O', 'T', 'A')},
    {0, SHEN_NAME4('Y', 'A', 'S', 'U')}, {0, SHEN_NAME4('K', 'A', 'Y', 'O')}, {2, SHEN_NAME4('K', 'T', 'E', 'L')}, {2, SHEN_NAME4('J', 'T', 'E', 'L')},
    {2, SHEN_NAME4('T', 'T', 'E', 'L')}, {2, SHEN_NAME4('B', 'T', 'E', 'L')}, {2, SHEN_NAME4('T', 'T', 'Y', 'A')}, {0, SHEN_NAME4('S', 'O', 'B', 'A')},
    {0, SHEN_NAME4('A', 'S', 'O', 'U')}, {0, SHEN_NAME4('H', 'I', 'N', 'A')}, {2, SHEN_NAME4('T', 'K', 'N', 'B')}, {0, SHEN_NAME4('T', 'O', 'S', 'K')},
    {1, SHEN_NAME4('S', 'E', 'R', 'A')}, {1, SHEN_NAME4('H', 'M', 'R', 'O')}, {1, SHEN_NAME4('B', 'S', 'J', 'M')}, {0, SHEN_NAME4('B', 'O', 'B', '_')},
    {1, SHEN_NAME4('F', 'K', 'S', 'M')}, {0, SHEN_NAME4('K', 'J', 'M', 'A')}, {0, SHEN_NAME4('N', 'R', 'S', 'K')}, {1, SHEN_NAME4('A', 'S', 'N', 'O')},
    {1, SHEN_NAME4('N', 'A', 'K', 'A')}, {0, SHEN_NAME4('N', 'M', 'K', 'I')}, {0, SHEN_NAME4('Y', 'M', 'G', 'C')}, {1, SHEN_NAME4('K', 'O', 'G', 'A')},
    {0, SHEN_NAME4('T', 'M', 'R', 'A')}, {1, SHEN_NAME4('M', 'I', 'T', 'A')}, {2, SHEN_NAME4('Y', 'A', 'Y', 'I')}, {1, SHEN_NAME4('H', 'T', 'S', 'I')},
    {0, SHEN_NAME4('J', 'O', 'E', '_')}, {0, SHEN_NAME4('S', 'A', 'K', 'I')}, {2, SHEN_NAME4('M', 'I', 'H', 'O')}, {1, SHEN_NAME4('E', 'N', 'D', 'O')},
    {1, SHEN_NAME4('Y', 'O', 'S', 'I')}, {1, SHEN_NAME4('T', 'K', 'S', 'A')}, {0, SHEN_NAME4('T', 'A', 'G', 'W')}, {0, SHEN_NAME4('R', 'Y', 'K', 'O')},
    {2, SHEN_NAME4('I', 'R', 'I', 'E')}, {1, SHEN_NAME4('K', 'U', 'R', 'T')}, {1, SHEN_NAME4('H', 'A', 'N', 'A')}, {1, SHEN_NAME4('S', 'I', 'M', 'Z')},
    {2, SHEN_NAME4('T', 'L', 'B', 'K')}, {0, SHEN_NAME4('D', 'I', 'C', 'K')}, {0, SHEN_NAME4('M', 'A', 'R', 'K')}, {0, SHEN_NAME4('R', 'B', 'R', 'T')},
    {0, SHEN_NAME4('H', 'A', 'R', 'Y')}, {0, SHEN_NAME4('J', 'O', 'N', 'Z')}, {0, SHEN_NAME4('T', 'A', 'K', 'I')}, {0, SHEN_NAME4('H', 'I', 'R', 'I')},
    {0, SHEN_NAME4('T', 'A', 'K', 'E')}, {0, SHEN_NAME4('A', 'K', 'T', 'G')}, {1, SHEN_NAME4('T', 'O', 'K', 'I')}, {1, SHEN_NAME4('K', 'N', 'J', 'I')},
    {0, SHEN_NAME4('R', 'I', 'K', 'A')}, {1, SHEN_NAME4('S', 'T', 'S', 'I')}, {0, SHEN_NAME4('G', 'O', 'R', 'O')}, {2, SHEN_NAME4('1', 'D', 'O', 'R')},
    {1, SHEN_NAME4('T', 'D', 'S', 'I')}, {1, SHEN_NAME4('H', 'R', 'N', 'O')}, {2, SHEN_NAME4('R', 'D', 'O', 'R')}, {1, SHEN_NAME4('K', 'U', 'D', 'O')},
    {1, SHEN_NAME4('M', 'U', 'R', 'I')}, {0, SHEN_NAME4('F', 'L', 'D', '1')}, {0, SHEN_NAME4('F', 'L', 'D', '2')}, {0, SHEN_NAME4('F', 'L', 'D', '3')},
    {0, SHEN_NAME4('F', 'L', 'D', '4')}, {0, SHEN_NAME4('F', 'L', 'D', '5')}, {0, SHEN_NAME4('F', 'L', 'D', '6')}, {0, SHEN_NAME4('F', 'L', 'D', '7')},
    {0, SHEN_NAME4('F', 'L', 'D', '8')}, {0, SHEN_NAME4('F', 'L', 'D', '9')}, {0, SHEN_NAME4('F', 'L', 'D', 'A')}, {0, SHEN_NAME4('F', 'L', 'D', 'B')},
    {0, SHEN_NAME4('F', 'L', 'D', 'C')}, {0, SHEN_NAME4('F', 'L', 'D', 'D')}, {1, SHEN_NAME4('K', 'E', 'B', 'E')}, {0, SHEN_NAME4('K', 'E', 'B', 'F')},
    {0, SHEN_NAME4('K', 'E', 'B', 'G')}, {1, SHEN_NAME4('K', 'E', 'B', 'H')}, {1, SHEN_NAME4('K', 'E', 'B', 'I')}, {1, SHEN_NAME4('K', 'E', 'B', 'J')},
    {0, SHEN_NAME4('K', 'E', 'B', 'K')}, {1, SHEN_NAME4('K', 'E', 'B', 'L')}, {1, SHEN_NAME4('Y', 'O', 'H', 'I')}, {1, SHEN_NAME4('N', 'G', 'A', 'I')},
    {0, SHEN_NAME4('I', 'T', 'O', 'H')}, {0, SHEN_NAME4('S', 'K', 'R', 'D')}, {1, SHEN_NAME4('Y', 'J', 'I', 'H')}, {0, SHEN_NAME4('T', 'J', 'M', 'A')},
    {0, SHEN_NAME4('J', 'O', 'N', 'O')}, {1, SHEN_NAME4('U', 'D', 'G', 'W')}, {0, SHEN_NAME4('O', 'K', 'Y', 'S')}, {1, SHEN_NAME4('I', 'S', 'D', 'A')},
    {1, SHEN_NAME4('M', 'U', 'R', 'A')}, {0, SHEN_NAME4('S', 'N', 'G', 'A')}, {1, SHEN_NAME4('M', 'I', 'T', 'I')}, {1, SHEN_NAME4('M', 'S', 'T', 'A')},
    {0, SHEN_NAME4('M', 'R', 'S', 'K')}, {0, SHEN_NAME4('M', 'N', 'W', 'A')}, {0, SHEN_NAME4('H', 'T', 'N', 'K')}, {0, SHEN_NAME4('H', 'R', 'S', 'K')},
    {1, SHEN_NAME4('N', 'M', 'N', 'O')}, {1, SHEN_NAME4('I', 'S', 'Y', 'M')}, {1, SHEN_NAME4('K', 'Y', 'M', 'A')}, {1, SHEN_NAME4('E', 'N', 'K', 'I')},
    {1, SHEN_NAME4('N', 'G', 'S', 'M')}, {1, SHEN_NAME4('T', 'K', 'H', 'S')}, {1, SHEN_NAME4('H', 'I', 'D', 'E')}, {1, SHEN_NAME4('K', 'T', 'R', 'O')},
    {1, SHEN_NAME4('K', 'E', 'N', 'I')}, {1, SHEN_NAME4('Y', 'M', 'S', 'T')}, {1, SHEN_NAME4('S', 'N', 'D', 'O')}, {1, SHEN_NAME4('N', 'M', 'T', 'O')},
    {1, SHEN_NAME4('K', 'W', 'M', 'T')}, {1, SHEN_NAME4('T', 'A', 'E', 'N')}, {1, SHEN_NAME4('K', 'Y', 'S', 'N')}, {1, SHEN_NAME4('S', 'A', 'T', 'O')},
    {1, SHEN_NAME4('Y', 'S', 'K', 'T')}, {1, SHEN_NAME4('S', 'T', 'A', 'K')}, {1, SHEN_NAME4('I', 'Z', 'W', 'A')}, {2, SHEN_NAME4('L', 'D', 'O', 'R')},
    {1, SHEN_NAME4('S', 'G', 'R', 'H')}, {1, SHEN_NAME4('M', 'T', 'R', 'I')}, {0, SHEN_NAME4('T', 'E', 'R', 'Y')}, {1, SHEN_NAME4('Y', 'K', 'H', 'I')},
    {2, SHEN_NAME4('D', 'T', 'R', 'Y')}, {2, SHEN_NAME4('2', 'D', 'O', 'R')}, {2, SHEN_NAME4('Y', 'D', 'O', 'R')}, {2, SHEN_NAME4('R', 'I', 'N', 'S')},
    {1, SHEN_NAME4('E', 'C', 'H', 'O')}, {1, SHEN_NAME4('K', 'D', 'O', 'R')}, {1, SHEN_NAME4('R', 'K', 'K', 'I')}, {1, SHEN_NAME4('G', 'R', 'K', 'N')},
    {1, SHEN_NAME4('M', 'A', 'G', 'O')}, {0, SHEN_NAME4('C', 'H', 'R', 'L')}, {2, SHEN_NAME4('A', 'D', 'O', 'R')}, {0, SHEN_NAME4('M', 'O', 'R', 'N')},
    {0, SHEN_NAME4('H', 'D', 'E', 'I')}, {0, SHEN_NAME4('T', 'E', 'Y', 'I')}, {1, SHEN_NAME4('T', 'O', 'M', 'H')}, {0, SHEN_NAME4('F', 'L', 'D', 'E')},
    {1, SHEN_NAME4('F', 'L', 'D', 'F')}, {0, SHEN_NAME4('F', 'L', 'D', 'G')}, {1, SHEN_NAME4('T', 'M', 'H', 'N')}, {1, SHEN_NAME4('D', 'J', 'U', 'N')},
    {2, SHEN_NAME4('H', 'M', 'O', 'N')}, {2, SHEN_NAME4('M', 'D', 'O', 'R')}, {0, SHEN_NAME4('G', 'J', 'H', 'M')}, {0, SHEN_NAME4('G', 'J', 'B', 'M')},
    {0, SHEN_NAME4('G', 'J', 'H', 'F')}, {0, SHEN_NAME4('G', 'J', 'B', 'F')}, {1, SHEN_NAME4('Y', 'U', 'M', 'M')}, {1, SHEN_NAME4('S', 'Y', 'K', 'U')},
    {1, SHEN_NAME4('H', 'T', 'S', 'K')}, {1, SHEN_NAME4('S', 'M', 'I', 'K')}, {1, SHEN_NAME4('S', 'N', 'J', 'Y')}, {2, SHEN_NAME4('G', 'R', 'Y', 'U')} SHEN_ARRAY_END};
#endif
