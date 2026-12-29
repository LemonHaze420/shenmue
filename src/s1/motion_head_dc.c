#include "shenmue_dc.h"
#include "s1/motion_head_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <umachine.h>
#include "platform/dc/matrix_dc.h"

static const int16_t kMotionHeadYawLimits[4] = {9102, 10012, 10922, 11832};
static const float kMotionHeadRigScales[44] = {
    1.19999994f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.84f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    0.59999997f, 1.5f, 0.84f, 1.0f, 0.84f, 1.0f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f};
static const float kMotionHeadAccelerationScales[12] = {
    1.19999994f, 1.28f, 1.19999994f, 1.07999993f, 1.14f, 1.09999991f, 1.06f, 1.09999991f, 1.09999991f, 1.05f, 1.1f, 1.05f};
static const int16_t kMotionHeadAccelerationLimits[12] = {640, 1024, 336, 384, 768, 256, 336, 640, 117, 256, 256, 80};
static const float kMotionHeadCurveBias[3] = {0.089999997f, 0.099999995f, 0.08f};

static int16_t WrapS16(int32_t value) {
    return ((int16_t)(((uint16_t)(value))));
}

void MOTN_ReadHeadAngleAcceleration(
    int32_t type, int32_t direction, int16_t target, int16_t previous, int16_t current, int16_t decelerationOrigin, int16_t *limit, float *scale) {
    int32_t command;
    int32_t tableIndex;
    int16_t remaining;
    int16_t targetFromPrevious;
    int32_t cutoff;
    float positiveCurve;
    float negativeCurve;
    float brakingCurve;
    float bias;
    float baseScale;
    float weighted;
    if (type > 2)
        return;
    command = g_pMotion->headLookAngleCommand & 0x7fffU;
    tableIndex = type + (command == 102 ? 0 : command == 104 ? 3 : 6);
    remaining = WrapS16(current - previous);
    targetFromPrevious = WrapS16(target - previous);
    cutoff = targetFromPrevious - decelerationOrigin / 3;
    positiveCurve = 0.0f;
    negativeCurve = 0.0f;
    brakingCurve = 0.0f;
    bias = kMotionHeadCurveBias[type];
    if (((direction == 1 && remaining >= cutoff) || (direction == -1 && remaining <= cutoff)) && decelerationOrigin != 0) {
        if ((direction == 1 && current >= 0) || (direction == -1 && current < 0))
            negativeCurve = -SHEN_FABS((bias * CosFixed(((uint16_t)(target - current)))) * 0.5f);
    } else if ((direction == 1 && previous >= 0) || (direction == -1 && previous < 0)) {
        positiveCurve = -SHEN_FABS(bias * SinFixed(((uint16_t)(previous))));
    } else {
        brakingCurve = SHEN_FABS((bias * SinFixed(((uint16_t)(previous)))) * 2.0f);
    }
    baseScale = kMotionHeadAccelerationScales[tableIndex];
    (*scale) = baseScale * (((baseScale + positiveCurve) + brakingCurve) + negativeCurve);
    if (!((*scale) > 1.005f))
        (*scale) = 1.005f;
    weighted = SHEN_FMA(2.0f, brakingCurve, negativeCurve * 2.0f);
    (*limit) = WrapS16(((int32_t)(((float)(kMotionHeadAccelerationLimits[tableIndex])) * ((weighted + positiveCurve) + 0.7f))));
}

void MOTN_BindHeadAngleRefs(MotionHeadAngleRefs *refs, int32_t type) {
    MotionInformationPrefix *motion = g_pMotion;
    switch (type) {
    case 0:
        {
    struct MotionHeadAngleRefs initialValue0 = {0};
    initialValue0.acceleration = &motion->headLookScratch[6];
    initialValue0.decelerationOrigin = &motion->headLookScratch[9];
    initialValue0.velocity = &motion->headLookScratch[2];
    initialValue0.previousTarget = &motion->savedHeadLookAngles[2];
    initialValue0.current = &motion->headLookScratch[3];
    *refs = initialValue0;
}
        break;
    case 1:
        {
    struct MotionHeadAngleRefs initialValue1 = {0};
    initialValue1.acceleration = &motion->headLookScratch[4];
    initialValue1.decelerationOrigin = &motion->headLookScratch[7];
    initialValue1.velocity = &motion->headLookScratch[0];
    initialValue1.previousTarget = &motion->savedHeadLookAngles[0];
    initialValue1.current = &motion->headLookAngleBase;
    *refs = initialValue1;
}
        break;
    case 2:
        {
    struct MotionHeadAngleRefs initialValue2 = {0};
    initialValue2.acceleration = &motion->headLookScratch[5];
    initialValue2.decelerationOrigin = &motion->headLookScratch[8];
    initialValue2.velocity = &motion->headLookScratch[1];
    initialValue2.previousTarget = &motion->savedHeadLookAngles[1];
    initialValue2.current = &motion->lookAtMode;
    *refs = initialValue2;
}
        break;
    }
}

void MOTN_UpdateHeadAngle(MotionHeadAngleRefs *refsPointer, SHEN_CONST int16_t *targetPointer, int16_t *outputPointer, int32_t type) {
    bool reset;
    MotionInformationPrefix *motion = g_pMotion;
    MotionHeadAngleRefs refs;
    int16_t *output;
     int32_t targetValue;
     int32_t previousTarget;
     int32_t currentValue;
     int32_t denominator;
     int32_t direction;
     uint32_t stopFlag;
     uint32_t accelFlag;
     uint32_t decelFlag;

    refs = *refsPointer;
    {
const int16_t target = *targetPointer;
    output = outputPointer;
    targetValue = target;
    previousTarget = *refs.previousTarget;
    {
const int16_t total = WrapS16(targetValue - previousTarget);
    currentValue = *refs.current;
    {
const int16_t progressed = WrapS16(currentValue - previousTarget);
    const int16_t remaining = WrapS16(total - progressed);
    denominator = ((int32_t)(motion->headLookAngleCommand & 0x7fffU)) - 100;
    {
int16_t step = WrapS16(4 * ((targetValue - currentValue) / denominator));
    const int16_t stopDistance = type == 2 ? 384 : 3072;
    direction = remaining >= 0 ? 1 : -1;
    stopFlag = type == 0 ? 0x2000U : type == 1 ? 1U : type == 2 ? 2U : 0U;
    accelFlag = type == 0 ? 0x8000U : type == 1 ? 0x200U : type == 2 ? 0x400U : 0U;
    decelFlag = type == 0 ? 0x100000U : type == 1 ? 0x40000U : type == 2 ? 0x80000U : 0U;

    if (total != progressed && (motion->motionStateFlags & stopFlag) == 0) {
        bool secondHalf;
        int16_t accelerationLimit = SHEN_ZERO;
        float accelerationScale = SHEN_ZERO;
        MOTN_ReadHeadAngleAcceleration(
            type, direction, target, ((int16_t)(previousTarget)), ((int16_t)(currentValue)), *refs.decelerationOrigin, &accelerationLimit, &accelerationScale);
        secondHalf = (direction == 1 && progressed >= (total >> 1)) || (direction == -1 && progressed <= (total >> 1));
        if (secondHalf) {
            if ((motion->motionStateFlags & decelFlag) == 0) {
                motion->motionStateFlags |= decelFlag;
                *refs.decelerationOrigin = WrapS16(total >> 1);
            }
            if ((direction == 1 && progressed < total - *refs.decelerationOrigin) || (direction == -1 && progressed > total - *refs.decelerationOrigin)) {
                step = *refs.velocity;
                if (SHEN_FABS(((float)(step))) > ((float)(accelerationLimit))) {
                    step = WrapS16(accelerationLimit * direction);
                    *refs.acceleration = step;
                }
            } else if (SHEN_FABS(((float)(*refs.velocity))) > 0.0f) {
                const float reduced = ((float)(*refs.acceleration)) / accelerationScale;
                if (SHEN_FABS(((float)(*refs.acceleration))) / accelerationScale < 12.0f) {
                    *refs.acceleration = WrapS16(12 * direction);
                } else if (SHEN_FABS(reduced) > ((float)(accelerationLimit))) {
                    *refs.acceleration = WrapS16(accelerationLimit * direction);
                } else {
                    *refs.acceleration = WrapS16(((int32_t)(reduced)));
                }
                step = *refs.acceleration;
            } else {
                step = *refs.acceleration;
            }
            if (SHEN_FABS(((float)(step))) > ((float)(accelerationLimit)))
                step = WrapS16(accelerationLimit * direction);
        } else {
            int16_t velocity = *refs.velocity;
            if (((float)(accelerationLimit)) > SHEN_FABS(((float)(velocity)))) {
                if ((motion->motionStateFlags & accelFlag) == 0) {
                    *refs.acceleration = WrapS16(12 * direction);
                    motion->motionStateFlags |= accelFlag;
                }
                step = WrapS16(((int32_t)(((float)(*refs.acceleration)) * accelerationScale)));
                *refs.acceleration = step;
                if (SHEN_FABS(((float)(step))) > ((float)(accelerationLimit))) {
                    if ((motion->motionStateFlags & decelFlag) == 0) {
                        motion->motionStateFlags |= decelFlag;
                        *refs.decelerationOrigin = progressed;
                    }
                    *refs.acceleration = WrapS16(((int32_t)(((float)(*refs.acceleration)) / accelerationScale)));
                    step = WrapS16(accelerationLimit * direction);
                }
            } else {
                if (SHEN_FABS(((float)(velocity))) > ((float)(accelerationLimit))) {
                    velocity = WrapS16(accelerationLimit * direction);
                    *refs.acceleration = velocity;
                }
                step = velocity;
                if ((motion->motionStateFlags & decelFlag) == 0) {
                    motion->motionStateFlags |= decelFlag;
                    *refs.decelerationOrigin = progressed;
                }
            }
        }
    }

    reset = false;
    if ((motion->motionStateFlags & stopFlag) != 0 && SHEN_FABS(((float)(remaining))) > ((float)(stopDistance))) {
        step = 0;
        *refs.previousTarget = *refs.current;
        motion->motionStateFlags &= ~(accelFlag | decelFlag | stopFlag);
        reset = true;
    }
    if ((motion->motionStateFlags & stopFlag) != 0) {
        (*output) = target;
    } else {
        const int32_t signedVelocity = direction * *refs.velocity;
        if (signedVelocity < 0 && !reset) {
            if (SHEN_FABS(((float)(remaining))) > ((float)(stopDistance))) {
                (*output) = *refs.current;
                *refs.previousTarget = *refs.current;
                motion->motionStateFlags &= ~(accelFlag | decelFlag);
            } else {
                (*output) = target;
                motion->motionStateFlags |= stopFlag;
            }
        } else if (SHEN_FABS(((float)(remaining))) >= 12.0f) {
            bool within;
            const int16_t current = *refs.current;
            const int16_t candidate = WrapS16(step + current);
            (*output) = candidate;
            within = signedVelocity >= 0 && direction == 1 ? candidate <= target : direction != -1 || candidate >= target;
            if (!within) {
                if (reset) {
                    (*output) = current;
                } else if ((motion->motionStateFlags & decelFlag) != 0) {
                    (*output) = target;
                    motion->motionStateFlags |= stopFlag;
                }
            } else if (signedVelocity < 0 && reset) {
                (*output) = current;
                *refs.previousTarget = current;
                motion->motionStateFlags &= ~(accelFlag | decelFlag);
            }
        } else {
            (*output) = target;
            motion->motionStateFlags |= stopFlag;
        }
    }
    *refs.velocity = step;

}
}
}
}
}

void MOTN_ClampHeadAngles(int16_t *yaw, int16_t *pitch) {
    int16_t minimumYaw;
    int16_t maximumYaw;
    int16_t maximumPitch;
    MotionInformationPrefix *motion = g_pMotion;
    if ((motion->headLookAngleCommand & 0x8000U) && (motion->headLookAngleCommand & 0x7fffU) >= 101U) {
        const int32_t pose = motion->activeBasePoseAnimationIndex;
        const int32_t limitIndex = pose < 0 || pose > 7 ? 0 : 3 - (pose >> 1);
        const int32_t scaleIndex = motion->basePoseTemplateIndex * 2;
        const float yawLimit = ((float)(kMotionHeadYawLimits[limitIndex])) * kMotionHeadRigScales[scaleIndex];
        if (SHEN_FABS(((float)(*yaw))) > yawLimit) {
            *yaw = WrapS16(((int32_t)(*yaw < 0 ? -yawLimit : yawLimit)));
            motion->motionStateFlags |= 4U;
        }
        if (*pitch < 0) {
            const float pitchLimit = kMotionHeadRigScales[scaleIndex + 1] * 10922.0f;
            if (SHEN_FABS(((float)(*pitch))) > pitchLimit) {
                *pitch = WrapS16(((int32_t)(-pitchLimit)));
                motion->motionStateFlags |= 8U;
            }
        } else if (*pitch > 3072) {
            *pitch = 3072;
            motion->motionStateFlags |= 8U;
        }
        return;
    }
    {
const int16_t pose = ((int16_t)(motion->activeBasePoseAnimationIndex));
    minimumYaw = WrapS16(pose * 1024 - 14336);
    maximumYaw = WrapS16(-pose * 1024 + 14336);
    maximumPitch = WrapS16(-((int16_t)(motion->nextBasePoseAnimationIndex)) * 512 + 4096);
    if (*yaw > maximumYaw) {
        *yaw = maximumYaw;
        motion->motionStateFlags |= 4U;
    }
    if (*yaw < minimumYaw) {
        *yaw = minimumYaw;
        motion->motionStateFlags |= 4U;
    }
    if (*pitch > maximumPitch) {
        *pitch = maximumPitch;
        motion->motionStateFlags |= 8U;
    }
    if (motion->motionStateFlags & 0x10U) {
        if (motion->lookAtState != maximumYaw && motion->lookAtState != minimumYaw)
            motion->lookAtState = *yaw;
        *yaw = motion->lookAtState;
    } else {
        motion->lookAtState = *yaw;
    }

}
}

void MOTN_UpdateLegacyHeadAngles(const int16_t *targetYaw, const int16_t *targetPitch, int16_t *yaw, int16_t *pitch) {
    int16_t yawStep;
    int16_t pitchStep;
    int32_t yawDirection;
    int32_t pitchDirection;
    int16_t maximumYawStep;
    MotionInformationPrefix *motion = g_pMotion;
    if (!(motion->headLookAngleCommand & 0x8000U)) {
        int32_t yawDifference;
        const int16_t command = ((int16_t)(motion->headLookAngleCommand));
        const int32_t pitchDifference = *targetPitch - motion->lookAtMode;
        if (((float)(command >> 1)) < SHEN_FABS(((float)(pitchDifference)))) {
            int16_t step = ((int16_t)(command >> 1));
            if (pitchDifference < 0)
                step = WrapS16(-step);
            *pitch = WrapS16(motion->lookAtMode + step);
        } else {
            *pitch = *targetPitch;
            motion->motionStateFlags |= 2U;
        }
        yawDifference = *targetYaw - motion->headLookAngleBase;
        if (((float)(command)) < SHEN_FABS(((float)(yawDifference)))) {
            const int16_t step = yawDifference < 0 ? WrapS16(-command) : command;
            *yaw = WrapS16(motion->headLookAngleBase + step);
        } else {
            *yaw = *targetYaw;
            motion->headLookAngleBase = *targetYaw;
            motion->motionStateFlags |= 1U;
        }
        motion->headLookTimer = 0;
        return;
    }
    {
const int32_t command = motion->headLookAngleCommand & 0x7fffU;
    const int16_t yawDifference = WrapS16(*targetYaw - motion->headLookAngleBase);
    yawStep = WrapS16(yawDifference / command);
    pitchStep = WrapS16((*targetPitch - motion->lookAtMode) / command);
    yawDirection = yawStep < 0 ? -1 : 1;
    pitchDirection = pitchStep < 0 ? -1 : 1;
    maximumYawStep = command < 5 ? 2048 : command < 9 ? 1536 : command < 17 ? 1024 : 512;
    if (SHEN_FABS(((float)(yawStep))) > ((float)(maximumYawStep))) {
        if (!(motion->motionStateFlags & 0x200U)) {
            motion->headLookScratch[4] = WrapS16(yawDirection * 12);
            motion->motionStateFlags |= 0x200U;
        }
        motion->headLookScratch[4] = WrapS16(((int32_t)(((float)(motion->headLookScratch[4])) * 1.5f)));
        yawStep = motion->headLookScratch[4];
        if (SHEN_FABS(((float)(yawStep))) > ((float)(maximumYawStep))) {
            motion->headLookScratch[4] = WrapS16(((int32_t)(((float)(motion->headLookScratch[4])) / 1.5f)));
            yawStep = WrapS16(yawDirection * maximumYawStep);
        }
    } else {
        motion->motionStateFlags &= ~0x200U;
    }
    if (SHEN_FABS(((float)(pitchStep))) > 384.0f) {
        if (!(motion->motionStateFlags & 0x400U)) {
            motion->headLookScratch[5] = WrapS16(pitchDirection * 6);
            motion->motionStateFlags |= 0x400U;
        }
        motion->headLookScratch[5] = WrapS16(((int32_t)(((float)(motion->headLookScratch[5])) * 1.5f)));
        pitchStep = motion->headLookScratch[5];
        if (SHEN_FABS(((float)(pitchStep))) > 384.0f) {
            motion->headLookScratch[5] = WrapS16(((int32_t)(((float)(motion->headLookScratch[5])) / 1.5f)));
            pitchStep = WrapS16(pitchDirection * 384);
        }
    } else {
        motion->motionStateFlags &= ~0x400U;
    }
    if (motion->motionStateFlags & 1U) {
        if (SHEN_FABS(((float)(yawDifference))) > 3072.0f) {
            motion->motionStateFlags &= ~1U;
            motion->headLookTimer = 0;
        }
        if (motion->motionStateFlags & 1U)
            *yaw = *targetYaw;
    }
    if (!(motion->motionStateFlags & 1U)) {
        if ((motion->headLookTimer != 0 && ((((uint16_t)(yawStep)) ^ motion->headLookTimer) & 0x8000U)) || SHEN_FABS(((float)(yawStep))) < 8.0f) {
            *yaw = *targetYaw;
            motion->motionStateFlags |= 1U;
        } else {
            *yaw = WrapS16(yawStep + motion->headLookAngleBase);
        }
    }
    motion->headLookTimer = ((uint16_t)(yawDifference));
    if (SHEN_FABS(((float)(pitchStep))) < 2.0f) {
        *pitch = *targetPitch;
        motion->motionStateFlags |= 2U;
    } else {
        *pitch = WrapS16(pitchStep + motion->lookAtMode);
    }

}
}

#include "s1/matrix_xmtrx_dc.inc"

#endif
