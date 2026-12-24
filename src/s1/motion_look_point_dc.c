#include "shenmue_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_decode_dc.h"
#include "s1/motion_head_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_registry_dc.h"
#endif
#include "platform/dc/sdk_dc.h"
#include "common/matrix_stack_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1

void MOTN_ReadHeadAngleAcceleration(
    int32_t type, int32_t direction, int16_t target, int16_t previous, int16_t current, int16_t decelerationOrigin, int16_t *limit, float *scale) {
    float positiveCurve;
    float brakingCurve;
    float negativeCurve;
    int16_t command;
    int16_t progressed;
    int32_t total;
    int16_t cutoff;
    float baseScale;
    int16_t baseLimit;
    float quarterTurn;
    brakingCurve = 0.0f;
    positiveCurve = 0.0f;
    negativeCurve = 0.0f;
    if (type > 2)
        return;
    command = g_pMotion->headLookAngleCommand;
    progressed = ((int16_t)(current - previous));
    total = target - previous;
    if ((command & 0x7fff) == 102) {
        baseScale = kMotionHeadAccelerationScales[type];
        baseLimit = kMotionHeadAccelerationLimits[type];
    } else if ((command & 0x7fff) == 104) {
        baseScale = kMotionHeadAccelerationScales[type + 3];
        baseLimit = kMotionHeadAccelerationLimits[type + 3];
    } else {
        baseScale = kMotionHeadAccelerationScales[type + 6];
        baseLimit = kMotionHeadAccelerationLimits[type + 6];
    }
    quarterTurn = 16384.0f;
    cutoff = ((int16_t)(total - ((int32_t)(((float)(decelerationOrigin)) * 0.32999998f))));
    if (((direction == 1 && progressed >= cutoff) || (direction == -1 && progressed <= cutoff)) && decelerationOrigin) {
        if (((direction == 1 && current >= 0) || (direction == -1 && current < 0)) && SHEN_FABS(((float)(target - current))) < quarterTurn)
            negativeCurve = -SHEN_FABS((kMotionHeadCurveBias[type] * CosFixed(((uint16_t)(target - current)))) * 0.5f);
    } else if ((direction == 1 && previous >= 0) || (direction == -1 && previous < 0)) {
        if (SHEN_FABS(((float)(previous))) < quarterTurn)
            positiveCurve = -SHEN_FABS(kMotionHeadCurveBias[type] * SinFixed(((uint16_t)(previous))));
    } else {
        brakingCurve = SHEN_FABS((kMotionHeadCurveBias[type] * SinFixed(((uint16_t)(previous)))) * 2.0f);
    }
    baseScale *= ((baseScale + positiveCurve) + brakingCurve) + negativeCurve;
    if (!(baseScale > 1.005f))
        baseScale = 1.005f;
    negativeCurve = SHEN_FMA(2.0f, brakingCurve, negativeCurve * 2.0f);
    *limit = ((int16_t)(((int32_t)(((float)(baseLimit)) * ((negativeCurve + positiveCurve) + 0.7f)))));
    *scale = baseScale;
}

int32_t MOTI_EstimateLookPointFrames(MotionInformationWork *motion) {
#else
int32_t MOTI_EstimateLookPointFrames(MotionInformationPrefix *motion) {
#endif
    int16_t current;
    int16_t target;
    int16_t acceleration;
    int16_t decelerationOrigin;
    int16_t velocity;
    int16_t previousTarget;
    int16_t previousCurrent;
    MotionHeadAngleRefs refs;
#if SHENMUE_IS_S1
    MotionInformationWork *previousMotion;
#else
    MotionInformationPrefix *previousMotion;
#endif
    uint32_t savedFlags;
    uint32_t savedState;
    int32_t frames = 0;
    if (!motion)
        return -1;
#if SHENMUE_IS_S1
    current = ((int16_t)(motion->lookAtFlags));
    target = motion->targetTurnAngle;
    acceleration = motion->turnCurveState[1];
    decelerationOrigin = motion->turnCurveState[2];
    velocity = motion->turnCurveState[0];
    previousTarget = motion->currentTurnAngle;
    previousCurrent = ((int16_t)(motion->lookAtFlags));
#else
    current = motion->headLookScratch[3];
    target = motion->headLookFinalAngle;
    acceleration = motion->headLookScratch[6];
    decelerationOrigin = motion->headLookScratch[9];
    velocity = motion->headLookScratch[2];
    previousTarget = motion->savedHeadLookAngles[2];
    previousCurrent = motion->headLookScratch[3];
#endif
    refs.acceleration = &acceleration;
    refs.decelerationOrigin = &decelerationOrigin;
    refs.velocity = &velocity;
    refs.previousTarget = &previousTarget;
    refs.current = &previousCurrent;
    previousMotion = g_pMotion;
    g_pMotion = motion;
    savedFlags = motion->motionFlags;
#if SHENMUE_IS_S1
    savedState = motion->rootAngleFlags;
    if (!(g_pMotion->rootAngleFlags & 0x2000U) && target != current) {
#else
    savedState = motion->motionStateFlags;
    if (!(g_pMotion->motionStateFlags & 0x2000U) && target != current) {
#endif
        do {
            MOTN_UpdateHeadAngle(&refs, &target, &current, 0);
            previousCurrent = current;
            if (frames > 100)
                break;
            ++frames;
#if SHENMUE_IS_S1
            if (g_pMotion->rootAngleFlags & 0x2000U)
#else
            if (g_pMotion->motionStateFlags & 0x2000U)
#endif
                break;
        } while (target != current);
    }
    g_pMotion = previousMotion;
    motion->motionFlags = savedFlags;
#if SHENMUE_IS_S1
    motion->rootAngleFlags = savedState;
#else
    motion->motionStateFlags = savedState;
#endif
    return frames;
}


#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void MOTN_UpdateHeadAngle(MotionHeadAngleRefs *refsPointer, SHEN_CONST int16_t *targetPointer, int16_t *outputPointer, int32_t type) {
    int16_t accelerationLimit;
    float accelerationScale;
    int16_t stopDistance;
    int32_t reset;
    int16_t previousTarget;
    int32_t total;
    int16_t progressed;
    int32_t remaining;
    int16_t step;
    int32_t direction;
    stopDistance = 3072;
    reset = 0;
    previousTarget = *refsPointer->previousTarget;
    total = *targetPointer - previousTarget;
    progressed = ((int16_t)(*refsPointer->current - previousTarget));
    remaining = total - progressed;
    step = ((int16_t)(4 * ((*targetPointer - *refsPointer->current) / (((int32_t)(g_pMotion->headLookAngleCommand & 0x7fffU)) - 100))));
    if (type == 2)
        stopDistance = 384;
    direction = remaining >= 0 ? 1 : -1;
    if (total != progressed && !MOTN_ProcessHeadStopFlag(g_pMotion, type, 2)) {
        MOTN_ReadHeadAngleAcceleration(type, direction, *targetPointer, previousTarget, *refsPointer->current, *refsPointer->decelerationOrigin, &accelerationLimit,
            &accelerationScale);
        if ((direction == 1 && progressed < (total >> 1)) || (direction == -1 && progressed > (total >> 1))) {
            if (((float)(accelerationLimit)) > SHEN_FABS(((float)(*refsPointer->velocity)))) {
                if (!MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 2)) {
                    *refsPointer->acceleration = ((int16_t)(direction * 12));
                    MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 1);
                }
                *refsPointer->acceleration = ((int16_t)(((int32_t)(((float)(*refsPointer->acceleration)) * accelerationScale))));
                step = *refsPointer->acceleration;
                if (SHEN_FABS(((float)(step))) > ((float)(accelerationLimit))) {
                    if (!MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                        MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 1);
                        *refsPointer->decelerationOrigin = progressed;
                    }
                    *refsPointer->acceleration = ((int16_t)(((int32_t)(((float)(*refsPointer->acceleration)) / accelerationScale))));
                    step = ((int16_t)(accelerationLimit * direction));
                }
            } else {
                if (SHEN_FABS(((float)(*refsPointer->velocity))) > ((float)(accelerationLimit))) {
                    *refsPointer->acceleration = ((int16_t)(accelerationLimit * direction));
                    step = *refsPointer->acceleration;
                } else {
                    step = *refsPointer->velocity;
                }
                if (!MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                    MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 1);
                    *refsPointer->decelerationOrigin = progressed;
                }
            }
        } else {
            if (!MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 1);
                *refsPointer->decelerationOrigin = ((int16_t)(total >> 1));
            }
            if ((direction == 1 && progressed >= total - *refsPointer->decelerationOrigin) ||
                (direction == -1 && progressed <= total - *refsPointer->decelerationOrigin)) {
                if (SHEN_FABS(((float)(*refsPointer->velocity))) > 0.0f) {
                    if (SHEN_FABS(((float)(*refsPointer->acceleration))) / accelerationScale < 12.0f)
                        *refsPointer->acceleration = ((int16_t)(direction * 12));
                    else if (SHEN_FABS(((float)(*refsPointer->acceleration)) / accelerationScale) > ((float)(accelerationLimit)))
                        *refsPointer->acceleration = ((int16_t)(accelerationLimit * direction));
                    else
                        *refsPointer->acceleration = ((int16_t)(((int32_t)(((float)(*refsPointer->acceleration)) / accelerationScale))));
                }
                step = *refsPointer->acceleration;
            } else {
                if (SHEN_FABS(((float)(*refsPointer->velocity))) > ((float)(accelerationLimit))) {
                    *refsPointer->acceleration = ((int16_t)(accelerationLimit * direction));
                    step = *refsPointer->acceleration;
                } else {
                    step = *refsPointer->velocity;
                }
            }
        }
        if (SHEN_FABS(((float)(step))) > ((float)(accelerationLimit)))
            step = ((int16_t)(accelerationLimit * direction));
    }
    if (MOTN_ProcessHeadStopFlag(g_pMotion, type, 2) && SHEN_FABS(((float)(remaining))) > ((float)(stopDistance))) {
        step = 0;
        *refsPointer->previousTarget = *refsPointer->current;
        MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 0);
        MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 0);
        MOTN_ProcessHeadStopFlag(g_pMotion, type, 0);
        reset = 1;
    }
    if (!MOTN_ProcessHeadStopFlag(g_pMotion, type, 2)) {
        if (*refsPointer->velocity * direction < 0 && reset != 1) {
            if (SHEN_FABS(((float)(remaining))) > ((float)(stopDistance))) {
                *outputPointer = *refsPointer->current;
                *refsPointer->previousTarget = *outputPointer;
                MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 0);
                MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 0);
            } else {
                *outputPointer = *targetPointer;
                MOTN_ProcessHeadStopFlag(g_pMotion, type, 1);
            }
        } else if (SHEN_FABS(((float)(remaining))) < 12.0f) {
            *outputPointer = *targetPointer;
            MOTN_ProcessHeadStopFlag(g_pMotion, type, 1);
        } else {
            *outputPointer = ((int16_t)(*refsPointer->current + step));
            if ((*refsPointer->velocity * direction >= 0 && direction == 1 && *outputPointer > *targetPointer) || (direction == -1 && *outputPointer < *targetPointer)) {
                if (reset == 1)
                    *outputPointer = *refsPointer->current;
                else if (MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 2)) {
                    *outputPointer = *targetPointer;
                    MOTN_ProcessHeadStopFlag(g_pMotion, type, 1);
                }
            } else if (*refsPointer->velocity * direction < 0 && reset == 1) {
                *outputPointer = *refsPointer->current;
                *refsPointer->previousTarget = *outputPointer;
                MOTN_ProcessHeadAccelerationFlag(g_pMotion, type, 0);
                MOTN_ProcessHeadDecelerationFlag(g_pMotion, type, 0);
            }
        }
    } else {
        *outputPointer = *targetPointer;
    }
    *refsPointer->velocity = step;
}
#endif

#if SHENMUE_IS_S1
uint32_t MOTI_SelectLookPointAnimation(MotionInformationWork *motion, const Vector3 *target, int32_t upperBody) {
#else
uint32_t MOTI_SelectLookPointAnimation(MotionInformationPrefix *motion, const Vector3 *target, int32_t upperBody) {
#endif
    Vector3 delta;
    int16_t direction;
#if SHENMUE_IS_S1
    float epsilon;
#endif
    int16_t remainder;
    float magnitude;
    int32_t frames;
    uint32_t leftSide;
    uint16_t animation;
    motion->secondaryBlendFrames = 15;
#if SHENMUE_IS_S1
    delta.x = target->x - motion->rootWorldPosition.x;
    delta.y = target->y - motion->rootWorldPosition.y;
    delta.z = target->z - motion->rootWorldPosition.z;
    epsilon = 0.0009999999f;
    if (!(SHEN_FABS(delta.x) < epsilon && SHEN_FABS(delta.z) < epsilon))
        direction = ((int16_t)(Shenmue_Atan2NegatedFixed(delta.x, delta.z) - ((int16_t)(motion->entityEuler.y))));
    else
        direction = 0;
#else
    delta.x = target->x - motion->currentRootPosition.x;
    delta.y = target->y - motion->currentRootPosition.y;
    delta.z = target->z - motion->currentRootPosition.z;
    direction = ((int16_t)(Shenmue_Atan2Fixed(delta.x, delta.z) - motion->rootRotation.y));
#endif
    remainder = ((int16_t)(((uintptr_t)(motion))));
    magnitude = SHEN_FABS(((float)(direction)));
    if (magnitude > 8192.0f) {
        if (direction < 0) {
            if (magnitude < 16384.0f) {
                remainder = ((int16_t)(-0x2000 - direction));
                direction = -0x2000;
            } else {
                remainder = -0x2000;
                direction = ((int16_t)(direction + 0x2000));
            }
        } else if (magnitude < 16384.0f) {
            remainder = ((int16_t)(direction - 0x2000));
            direction = 0x2000;
        } else {
            remainder = 0x2000;
            direction = ((int16_t)(direction - 0x2000));
        }
    }
    motion->headLookAngleCommand = 0x8066;
#if SHENMUE_IS_S1
    motion->targetTurnAngle = remainder;
#else
    motion->headLookFinalAngle = remainder;
#endif
    frames = MOTI_EstimateLookPointFrames(motion) + 5;
    if (frames > 15)
        motion->secondaryBlendFrames = ((uint8_t)(frames));
#if SHENMUE_IS_S1
    if (direction < 0) {
        leftSide = 0;
        direction = ((int16_t)(-direction));
    } else
        leftSide = 1;
#else
    leftSide = direction >= 0 ? 1U : 0U;
    if (direction < 0)
        direction = ((int16_t)(-direction));
#endif
    if (!upperBody) {
        Vector3 local;
        float horizontal;
        int16_t pitch;
#if SHENMUE_IS_S1
        Vector3 shoulder;
        const Matrix4x4 *shoulderFrame;
        const Matrix4x4 *frame;
        bool alternate;
#endif
#if SHENMUE_IS_S1
        alternate = false;
#endif
        Matrix4x4_Push(nullptr);
        local = *target;
#if SHENMUE_IS_S1
        shoulderFrame = MOTN_GetNodeTransform(leftSide ? 11 : 17, ((MotionNodeRuntime *)(motion->activeNodes)));
        shoulder.x = shoulderFrame->rows[3].x;
        shoulder.y = shoulderFrame->rows[3].y;
        shoulder.z = shoulderFrame->rows[3].z;
        frame = MOTN_GetNodeTransform(2, ((MotionNodeRuntime *)(motion->activeNodes)));
        WorldToMatrixLocalPoint(frame, &local);
        WorldToMatrixLocalPoint(frame, &shoulder);
        if (SHEN_FABS(shoulder.x) < 0.049999998f && shoulder.y > 0.099999995f && SHEN_FABS(shoulder.z) < 0.06999999f)
            alternate = true;
        if (!MOTN_GetDataForAnimId(0x615))
            alternate = false;
        if (!(SHEN_FABS(local.x) < epsilon && SHEN_FABS(SHEN_SQRT(SHEN_FMA(local.z, local.z, local.y * local.y))) < epsilon)) {
            horizontal = SHEN_SQRT(SHEN_FMA(local.z, local.z, local.y * local.y));
            pitch = ((int16_t)(0U - ArcTan2Fixed(local.x, horizontal)));
        } else
            pitch = 0;
#else
        WorldToMatrixLocalPoint(MOTN_GetNodeTransform(2, motion->cachedNodes), &local);
        horizontal = SHEN_SQRT(SHEN_FMA(local.z, local.z, local.y * local.y));
        pitch = ((int16_t)(0U - ArcTan2Fixed(local.x, horizontal)));
#endif
        Matrix4x4_Pop(1);
#if SHENMUE_IS_S1
        if (-((int32_t)(pitch)) >= 0xc00)
            animation = direction < 0 ? 0x2dd : direction < 0x1000 ? 0x5a9 : direction < 0x3000 ? 0x2db : 0x2dd;
        else {
            if (alternate)
                animation = direction < 0 ? 0x617 : direction < 0x1000 ? 0x615 : direction < 0x3000 ? 0x616 : 0x617;
            else
                animation = direction < 0 ? 0x2de : direction < 0x1000 ? 0x2da : direction < 0x3000 ? 0x2dc : 0x2de;
        }
#else
        if (-((int32_t)(pitch)) < 0xc00)
            animation = direction < 0 ? 0x2de : direction < 0x1000 ? 0x2da : direction < 0x3000 ? 0x2dc : 0x2de;
        else
            animation = direction < 0 ? 0x2dd : direction < 0x1000 ? 0x5a9 : direction < 0x3000 ? 0x2db : 0x2dd;
#endif
    } else {
        animation = direction < 0 ? 0x5d2 : direction < 0x1000 ? 0x5d0 : direction < 0x3000 ? 0x5d1 : 0x5d2;
    }
    MOTN_TryPlaySecondaryMotion(motion, animation, leftSide ? 7 : 13, 0.0f, leftSide);
#if SHENMUE_IS_DEMO
    motion->headLookModeOverride = 1;
#endif
    return leftSide;
}

#if SHENMUE_IS_DEMO

void MOTI_StopLookPointMotion(MotionInformationPrefix *motion) {
    motion->headLookModeOverride = 0;
    MOTN_RequestSecondaryMotionStop(motion);
    motion->secondaryBlendFrames = 8;
}

#endif

#endif

#include "shenmue_dc.h"
#include "s1/motion_head_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/motion_manager_dc.h"
#include <mathf.h>

uint32_t MOTN_ProcessHeadStopFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    uint32_t mask;
    switch (type) {
    case 0:
        mask = 0x2000U;
        break;
    case 1:
        mask = 1U;
        break;
    case 2:
        mask = 2U;
        break;
    default:
        return 0;
    }
    if (!action)
        motion->rootAngleFlags &= ~mask;
    else if (action == 1)
        motion->rootAngleFlags |= mask;
    else
        return motion->rootAngleFlags & mask;
    return 0;
}

uint32_t MOTN_ProcessHeadAccelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    uint32_t mask;
    switch (type) {
    case 0:
        mask = 0x8000U;
        break;
    case 1:
        mask = 0x200U;
        break;
    case 2:
        mask = 0x400U;
        break;
    default:
        return 0;
    }
    if (!action)
        motion->rootAngleFlags &= ~mask;
    else if (action == 1)
        motion->rootAngleFlags |= mask;
    else
        return motion->rootAngleFlags & mask;
    return 0;
}

uint32_t MOTN_ProcessHeadDecelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    uint32_t mask;
    switch (type) {
    case 0:
        mask = 0x100000U;
        break;
    case 1:
        mask = 0x40000U;
        break;
    case 2:
        mask = 0x80000U;
        break;
    default:
        return 0;
    }
    if (!action)
        motion->rootAngleFlags &= ~mask;
    else if (action == 1)
        motion->rootAngleFlags |= mask;
    else
        return motion->rootAngleFlags & mask;
    return 0;
}

#endif
