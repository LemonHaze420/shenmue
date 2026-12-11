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
    const int32_t animation = MOTI_GetCurrentAnimationId(motion);
    return animation == 710 || animation == 711 || animation == 715 || animation == 761 || animation == 1334 || animation == 1335;
}

void MOTN_FootPlantingCallback(MotionInformationWork *motion) {
    int32_t previouslyValid;
    MotionNodeRuntime *activeLeft;
    MotionNodeRuntime *activeRight;
    MotionNodeRuntime *left;
    MotionNodeRuntime *right;
    Vector3 leftTarget;
    Vector3 rightTarget;
    int8_t mode;
    bool blended;
    float reference;
    float rawHeight;
    float plantedHeight;
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    previouslyValid = g_ryoFootPlantHeightsValid;
    g_ryoFootPlantHeightsValid = 0;
    if (!CPCT_IsFootPlantingEnabled(ryo) || CCOW_CheckStateFlags(ryo, 0x80) || ((int8_t)(VFMA_GetFightState())) == 1 ||
        MOTN_IsFootPlantingExcludedAnimation(motion) || CCOW_IsPositionChanged(ryo)) {
        Vector3 position;
        CHAR_GetPosition(ryo, &position);
        g_ryoRightFootGroundHeight = position.y;
        g_ryoLeftFootGroundHeight = position.y;
        g_ryoLeftFootHeightAdjustment = 0.0f;
        g_ryoRightFootHeightAdjustment = 0.0f;
        return;
    }

    mode = motion->interpolationMode;
    blended = mode >= 1 && mode <= 9;
    if (blended) {
        float amount;
        float inverse;
        MotionNodeRuntime *const target = ((MotionNodeRuntime *)(mode == 4 ? motion->transitionNodes : motion->blendTargetNodes));
        activeLeft = MOTN_FindNode(26, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (!activeLeft)
            return;
        left = MOTN_FindNode(26, target);
        if (!left)
            return;
        activeRight = MOTN_FindNode(33, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (!activeRight)
            return;
        right = MOTN_FindNode(33, target);
        if (!right)
            return;
        amount = left->interpolationAmount;
        inverse = 1.0f - amount;
        leftTarget.x = SHEN_FMA(amount, activeLeft->effectorPosition.x, left->effectorPosition.x * inverse);
        leftTarget.y = SHEN_FMA(amount, activeLeft->effectorPosition.y, left->effectorPosition.y * inverse);
        leftTarget.z = SHEN_FMA(amount, activeLeft->effectorPosition.z, left->effectorPosition.z * inverse);
        amount = right->interpolationAmount;
        inverse = 1.0f - amount;
        rightTarget.x = SHEN_FMA(amount, activeRight->effectorPosition.x, right->effectorPosition.x * inverse);
        rightTarget.y = SHEN_FMA(amount, activeRight->effectorPosition.y, right->effectorPosition.y * inverse);
        rightTarget.z = SHEN_FMA(amount, activeRight->effectorPosition.z, right->effectorPosition.z * inverse);
    } else {
        left = MOTN_FindNode(26, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (!left)
            return;
        right = MOTN_FindNode(33, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (!right)
            return;
        leftTarget = left->effectorPosition;
        rightTarget = right->effectorPosition;
    }
    FindHighestPointBelow100ForIKMotion(&leftTarget, 0.06f, 0.06f, &(g_ryoLeftFootGroundHeight));
    reference = g_ryoLeftFootGroundHeight + 0.117f;
    if (g_ryoFootVerticalOffset > 0.0f)
        leftTarget.y += g_ryoFootVerticalOffset;
    rawHeight = leftTarget.y;
    plantedHeight = rawHeight;
    if (previouslyValid && !(reference - leftTarget.y < 0.0f) && 0.29999998f > reference - leftTarget.y)
        plantedHeight = reference;
    if (previouslyValid) {
        if (plantedHeight > g_ryoLeftFootSolvedHeight + 0.049999997f && plantedHeight > rawHeight + rawHeight - g_ryoLeftFootPreviousRawHeight + 0.049999997f) {
            plantedHeight = g_ryoLeftFootSolvedHeight + 0.049999997f;
        } else if (g_ryoLeftFootSolvedHeight + -0.02f > plantedHeight &&
            g_ryoLeftFootSolvedHeight + rawHeight - g_ryoLeftFootPreviousRawHeight + -0.02f > plantedHeight) {
            plantedHeight = g_ryoLeftFootSolvedHeight + -0.02f;
        }
        g_ryoLeftFootPreviousRawHeight = rawHeight;
        leftTarget.y = plantedHeight;
    } else {
        g_ryoLeftFootPreviousRawHeight = rawHeight;
    }
    if (g_ryoFootVerticalOffset > 0.0f)
        leftTarget.y -= g_ryoFootVerticalOffset;
    g_ryoLeftFootSolvedHeight = leftTarget.y;
    FindHighestPointBelow100ForIKMotion(&rightTarget, 0.06f, 0.06f, &(g_ryoRightFootGroundHeight));
    reference = g_ryoRightFootGroundHeight + 0.117f;
    if (g_ryoFootVerticalOffset > 0.0f)
        rightTarget.y += g_ryoFootVerticalOffset;
    rawHeight = rightTarget.y;
    plantedHeight = rawHeight;
    if (previouslyValid && !(reference - rightTarget.y < 0.0f) && 0.29999998f > reference - rightTarget.y)
        plantedHeight = reference;
    if (previouslyValid) {
        if (plantedHeight > g_ryoRightFootSolvedHeight + 0.049999997f &&
            plantedHeight > rawHeight + rawHeight - g_ryoRightFootPreviousRawHeight + 0.049999997f) {
            plantedHeight = g_ryoRightFootSolvedHeight + 0.049999997f;
        } else if (g_ryoRightFootSolvedHeight + -0.02f > plantedHeight &&
            g_ryoRightFootSolvedHeight + rawHeight - g_ryoRightFootPreviousRawHeight + -0.02f > plantedHeight) {
            plantedHeight = g_ryoRightFootSolvedHeight + -0.02f;
        }
        g_ryoRightFootPreviousRawHeight = rawHeight;
        rightTarget.y = plantedHeight;
    } else {
        g_ryoRightFootPreviousRawHeight = rawHeight;
    }
    if (g_ryoFootVerticalOffset > 0.0f)
        rightTarget.y -= g_ryoFootVerticalOffset;
    g_ryoRightFootSolvedHeight = rightTarget.y;
    g_ryoFootPlantHeightsValid = 1;
    if (blended) {
        activeLeft->effectorPosition.y = leftTarget.y;
        left->effectorPosition.y = leftTarget.y;
        activeRight->effectorPosition.y = rightTarget.y;
    } else {
        left->effectorPosition.y = leftTarget.y;
    }
    right->effectorPosition.y = rightTarget.y;
}

#endif
