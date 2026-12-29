#include "shenmue_dc.h"
#include "s1/player_control_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/collision_dc.h"
#include "s1/hlib_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/vfma_base_dc.h"
#include <mathf.h>

float g_ryoLeftFootHeightAdjustment = 0.0f;
float g_ryoRightFootHeightAdjustment = 0.0f;
float g_ryoLeftFootPreviousRawHeight = 0.0f;
float g_ryoRightFootPreviousRawHeight = 0.0f;
float g_ryoLeftFootSolvedHeight = 0.0f;
float g_ryoRightFootSolvedHeight = 0.0f;

int32_t MOTN_IsFootPlantingExcludedAnimation(MotionInformationWork *motion) {
#if defined(SHENMUE_S1_SHC)
    switch (MOTI_GetCurrentAnimationId(motion)) {
    case 710:
    case 711:
    case 715:
    case 761:
    case 1334:
    case 1335:
        return 1;
    }
    return 0;
#else
    const int32_t animation = MOTI_GetCurrentAnimationId(motion);
    return animation == 710 || animation == 711 || animation == 715 || animation == 761 || animation == 1334 || animation == 1335;
#endif
}

#if defined(SHENMUE_S1_SHC)
#define MOTN_FOOT_BLEND(active, amount, base) SHEN_FMA(active, amount, base)
#define MOTN_PLANT_HEIGHT(y) do { \
    if (previouslyValid && !(reference - (y) < 0.0f) && 0.299999995f > reference - (y)) \
        plantedHeight = reference; \
    else \
        plantedHeight = (y); \
} while (0)
#else
#define MOTN_FOOT_BLEND(active, amount, base) SHEN_FMA(amount, active, base)
#define MOTN_PLANT_HEIGHT(y) do { \
    plantedHeight = (y); \
    if (previouslyValid && !(reference - (y) < 0.0f) && 0.299999995f > reference - (y)) \
        plantedHeight = reference; \
} while (0)
#endif

#define MOTN_READ_BLENDED_FEET(target) do { \
    float amount; \
    float inverse; \
    if (!(activeLeft = MOTN_FindNode(26, motion->activeNodes))) \
        return; \
    if (!(left = MOTN_FindNode(26, (target)))) \
        return; \
    if (!(activeRight = MOTN_FindNode(33, motion->activeNodes))) \
        return; \
    if (!(right = MOTN_FindNode(33, (target)))) \
        return; \
    amount = left->interpolationAmount; \
    inverse = 1.0f - amount; \
    leftTarget.x = MOTN_FOOT_BLEND(activeLeft->effectorPosition.x, amount, left->effectorPosition.x * inverse); \
    leftTarget.y = MOTN_FOOT_BLEND(activeLeft->effectorPosition.y, amount, left->effectorPosition.y * inverse); \
    leftTarget.z = MOTN_FOOT_BLEND(activeLeft->effectorPosition.z, amount, left->effectorPosition.z * inverse); \
    amount = right->interpolationAmount; \
    inverse = 1.0f - amount; \
    rightTarget.x = MOTN_FOOT_BLEND(activeRight->effectorPosition.x, amount, right->effectorPosition.x * inverse); \
    rightTarget.y = MOTN_FOOT_BLEND(activeRight->effectorPosition.y, amount, right->effectorPosition.y * inverse); \
    rightTarget.z = MOTN_FOOT_BLEND(activeRight->effectorPosition.z, amount, right->effectorPosition.z * inverse); \
} while (0)

#define MOTN_WRITE_BLENDED_FEET() do { \
    activeLeft->effectorPosition.y = leftTarget.y; \
    left->effectorPosition.y = leftTarget.y; \
    activeRight->effectorPosition.y = rightTarget.y; \
    right->effectorPosition.y = rightTarget.y; \
} while (0)

void MOTN_FootPlantingCallback(MotionInformationWork *motion) {
    int32_t previouslyValid;
    MotionNodeRuntime *activeLeft;
    MotionNodeRuntime *activeRight;
    MotionNodeRuntime *left;
    MotionNodeRuntime *right;
    Vector3 leftTarget;
    Vector3 rightTarget;
#if !defined(SHENMUE_S1_SHC)
    int8_t mode;
    bool blended;
#endif
    float reference;
    float plantedHeight;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    previouslyValid = g_ryoFootPlantHeightsValid;
    g_ryoFootPlantHeightsValid = 0;
    if (!CPCT_IsFootPlantingEnabled(ryo) || CCOW_CheckStateFlags(ryo, 0x80) || ((int8_t)(VFMA_GetFightState())) == 1 ||
        MOTN_IsFootPlantingExcludedAnimation(motion) || CCOW_IsPositionChanged(ryo)) {
        Vector3 position;
        CHAR_GetPosition(ryo, &position);
        g_ryoLeftFootGroundHeight = g_ryoRightFootGroundHeight = position.y;
        g_ryoRightFootHeightAdjustment = g_ryoLeftFootHeightAdjustment = 0.0f;
        return;
    }

#if defined(SHENMUE_S1_SHC)
    switch (motion->interpolationMode) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        MOTN_READ_BLENDED_FEET(motion->blendTargetNodes);
        break;
    case 4:
        MOTN_READ_BLENDED_FEET(motion->transitionNodes);
        break;
    default:
        if (!(left = MOTN_FindNode(26, motion->activeNodes)))
            return;
        if (!(right = MOTN_FindNode(33, motion->activeNodes)))
            return;
        leftTarget.x = left->effectorPosition.x;
        leftTarget.y = left->effectorPosition.y;
        leftTarget.z = left->effectorPosition.z;
        rightTarget.x = right->effectorPosition.x;
        rightTarget.y = right->effectorPosition.y;
        rightTarget.z = right->effectorPosition.z;
        break;
    }
#else
    mode = motion->interpolationMode;
    blended = mode >= 1 && mode <= 9;
    if (blended) {
        MotionNodeRuntime *const target = mode == 4 ? motion->transitionNodes : motion->blendTargetNodes;
        MOTN_READ_BLENDED_FEET(target);
    } else {
        if (!(left = MOTN_FindNode(26, motion->activeNodes)))
            return;
        if (!(right = MOTN_FindNode(33, motion->activeNodes)))
            return;
        leftTarget = left->effectorPosition;
        rightTarget = right->effectorPosition;
    }
#endif

    FindHighestPointBelow100ForIKMotion(&leftTarget, 0.06f, 0.06f, &(g_ryoLeftFootGroundHeight));
    reference = g_ryoLeftFootGroundHeight + 0.117f;
    if (g_ryoFootVerticalOffset > 0.0f)
        leftTarget.y += g_ryoFootVerticalOffset;
    MOTN_PLANT_HEIGHT(leftTarget.y);
    if (previouslyValid) {
        if (plantedHeight > g_ryoLeftFootSolvedHeight + 0.0499999987f &&
            plantedHeight > leftTarget.y + leftTarget.y - g_ryoLeftFootPreviousRawHeight + 0.0499999987f) {
            plantedHeight = g_ryoLeftFootSolvedHeight + 0.0499999987f;
        } else if (g_ryoLeftFootSolvedHeight + -0.02f > plantedHeight &&
            g_ryoLeftFootSolvedHeight + leftTarget.y - g_ryoLeftFootPreviousRawHeight + -0.02f > plantedHeight) {
            plantedHeight = g_ryoLeftFootSolvedHeight + -0.02f;
        }
        g_ryoLeftFootPreviousRawHeight = leftTarget.y;
        leftTarget.y = plantedHeight;
    } else {
        g_ryoLeftFootPreviousRawHeight = leftTarget.y;
    }
    if (g_ryoFootVerticalOffset > 0.0f)
        leftTarget.y -= g_ryoFootVerticalOffset;
    g_ryoLeftFootSolvedHeight = leftTarget.y;

    FindHighestPointBelow100ForIKMotion(&rightTarget, 0.06f, 0.06f, &(g_ryoRightFootGroundHeight));
    reference = g_ryoRightFootGroundHeight + 0.117f;
    if (g_ryoFootVerticalOffset > 0.0f)
        rightTarget.y += g_ryoFootVerticalOffset;
    MOTN_PLANT_HEIGHT(rightTarget.y);
    if (previouslyValid) {
        if (plantedHeight > g_ryoRightFootSolvedHeight + 0.0499999987f &&
            plantedHeight > rightTarget.y + rightTarget.y - g_ryoRightFootPreviousRawHeight + 0.0499999987f) {
            plantedHeight = g_ryoRightFootSolvedHeight + 0.0499999987f;
        } else if (g_ryoRightFootSolvedHeight + -0.02f > plantedHeight &&
            g_ryoRightFootSolvedHeight + rightTarget.y - g_ryoRightFootPreviousRawHeight + -0.02f > plantedHeight) {
            plantedHeight = g_ryoRightFootSolvedHeight + -0.02f;
        }
        g_ryoRightFootPreviousRawHeight = rightTarget.y;
        rightTarget.y = plantedHeight;
    } else {
        g_ryoRightFootPreviousRawHeight = rightTarget.y;
    }
    if (g_ryoFootVerticalOffset > 0.0f)
        rightTarget.y -= g_ryoFootVerticalOffset;
    g_ryoRightFootSolvedHeight = rightTarget.y;

    g_ryoFootPlantHeightsValid = 1;
#if defined(SHENMUE_S1_SHC)
    switch (motion->interpolationMode) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        MOTN_WRITE_BLENDED_FEET();
        break;
    case 4:
        MOTN_WRITE_BLENDED_FEET();
        break;
    default:
        left->effectorPosition.y = leftTarget.y;
        right->effectorPosition.y = rightTarget.y;
        break;
    }
#else
    if (blended) {
        activeLeft->effectorPosition.y = leftTarget.y;
        left->effectorPosition.y = leftTarget.y;
        activeRight->effectorPosition.y = rightTarget.y;
    } else {
        left->effectorPosition.y = leftTarget.y;
    }
    right->effectorPosition.y = rightTarget.y;
#endif
}

#undef MOTN_READ_BLENDED_FEET
#undef MOTN_WRITE_BLENDED_FEET
#undef MOTN_FOOT_BLEND
#undef MOTN_PLANT_HEIGHT

#endif
