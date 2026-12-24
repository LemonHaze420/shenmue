#include "shenmue_dc.h"
#include "s1/party_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include <mathf.h>

float g_partyLateralOffset = -0.59999996f;
float g_partyMinimumWalkDistance = 1.8f;
float g_partyMinimumRunDistance = 2.0f;
float g_partyMaximumWalkDistance = 2.3999999f;
float g_partyMaximumRunDistance = 2.6f;
float g_partyMinimumCameraDistance = 2.1999998f;
float g_partyMaximumCameraDistance = 3.0f;

void PTMV_RequestAnimation(PartyMotionWork *motion, uint16_t animation, PartyWork *work) {
    if (work->animationId != animation) {
        MOTI_SetPendingAnimation(motion, animation);
        work->animationId = animation;
    }
}

bool PTMV_UpdateFollowerMotion(Character *character, PartyWork *work, PartyMotionWork *motion) {
    float distance;
    Vector3 target;
    Vector3 delta;
    int32_t yaw;
    int32_t difference;
    int32_t facing;
    float amount;
    Vector3 position;
    float scale, step;
    CHAR_GetPosition(character, &position);
    distance = CalculatePlanarMagnitude(work->latest.source.x - position.x, work->latest.source.z - position.z);
    if (work->followSpeedScale == 1.0f) {
        if (work->walkDistance - 0.5f > distance && 0.01f > work->averageSourceStep) {
            work->currentStep = 0.0f;
            motion->interpolationAmount = 0.0f;
            PTMV_RequestAnimation(motion, 89, work);
            return true;
        }
        if (work->walkDistance > distance) {
            step = work->averageSourceStep;
            scale = 0.79999995f;
        } else if (work->runDistance > distance) {
            step = work->averageSourceStep;
            scale = 1.0f;
        } else if (work->runDistance + 1.0f > distance) {
            step = work->averageSourceStep;
            scale = 1.1999999f;
        } else if (work->runDistance + 5.0f > distance) {
            step = work->runStep;
            scale = 1.1999999f;
        } else {
            step = work->runStep;
            scale = 2.0f;
        }
    } else {
        if (work->walkDistance > distance && 0.01f > work->averageSourceStep) {
            work->runLatch = 0;
            work->currentStep = 0.0f;
            motion->interpolationAmount = 0.0f;
            PTMV_RequestAnimation(motion, 89, work);
            return true;
        }
        if (work->runDistance > distance && !work->runLatch) {
            step = work->averageSourceStep;
        } else {
            work->runLatch = work->walkDistance > distance ? 0 : 1;
            step = work->runStep;
        }
        scale = work->followSpeedScale;
    }
    if (work->walkStep > step)
        step = work->walkStep;
    step *= scale;
    while (work->trailWriteIndex != work->trailTargetIndex) {
        const Vector3 *point = &(work->trail[((int16_t)(work->trailTargetIndex))].offset);
        if (CalculatePlanarMagnitude(point->x - position.x, point->z - position.z) > 0.19999999f)
            break;
        if (++work->trailTargetIndex >= 50)
            work->trailTargetIndex = 0;
    }
    target = work->trail[((int16_t)(work->trailTargetIndex))].offset;
    delta.x = target.x - position.x;
    delta.y = 0.0f;
    delta.z = target.z - position.z;
    if (step > work->currentStep && step > work->currentStep + 0.02f)
        step = work->currentStep + 0.02f;
    work->currentStep = step;
    yaw = ((int32_t)(ArcTan2Fixed(delta.x, delta.z)));
    difference = ((uint16_t)(yaw - work->followerYaw)) - 0x8000;
    if (difference > 0)
        work->followerYaw += difference > 2730 ? 2730 : difference;
    else
        work->followerYaw += difference < -2730 ? -2730 : difference;
    if (difference < -2730 || difference > 2730) {
        step = work->walkStep;
        work->currentStep = step;
    }
    CHAR_SetLocalYaw(character, work->followerYaw);
    MOTM_SetActive(character, 0);
    facing = CHAR_GetLocalYaw(character) + 0x8000;
    position.x = SHEN_FMA(step, njSin(facing), position.x);
    position.z = SHEN_FMA(step, njCos(facing), position.z);
    CHAR_SetWorldPosition(character, &position);
    amount = (step - work->walkStep) * (1.0f / (work->runStep - work->walkStep));
    if (amount < 0.0f)
        amount = 0.0f;
    if (amount > motion->interpolationAmount) {
        const float next = motion->interpolationAmount + 0.049999997f;
        motion->interpolationAmount = amount > next ? next : amount;
    } else {
        const float next = motion->interpolationAmount + -0.049999997f;
        motion->interpolationAmount = next > amount ? next : amount;
    }
    motion->motionFlags |= 0x100U;
    PTMV_RequestAnimation(motion, 735, work);
    return false;
}

void PTMV_UpdateCameraSpacing(PartyWork *work) {
    float distance;
    float amount;
    if (work->followSpeedScale != 1.0f)
        return;
    distance = CAME_SetPlayerFollowDistance(0.0f);
    CAME_SetPlayerFollowDistance(distance);
    amount = (distance - g_partyMinimumCameraDistance) / (g_partyMaximumCameraDistance - g_partyMinimumCameraDistance);
    work->walkDistance = SHEN_FMA(amount, g_partyMaximumWalkDistance - g_partyMinimumWalkDistance, g_partyMinimumWalkDistance);
    work->runDistance = SHEN_FMA(amount, g_partyMaximumRunDistance - g_partyMinimumRunDistance, g_partyMinimumRunDistance);
}

void PTMV_UpdateOpacity(Character *character, PartyWork *work) {
    int32_t yaw;
    float sourceDepth;
    float sideways;
    float followerDepth;
    float opacity;
    Vector3 eye, source, follower;
    if (work->followSpeedScale != 1.0f)
        return;
    CAME_GetEyePosition(&eye);
    CHAR_GetPosition(work->source, &source);
    CHAR_GetPosition(character, &follower);
    yaw = ((int32_t)(ArcTan2Fixed(source.x - eye.x, source.z - eye.z)));
    source.x -= eye.x;
    source.z -= eye.z;
    sourceDepth = SHEN_FMA(njSin(yaw), source.x, source.z * njCos(yaw));
    follower.x -= eye.x;
    follower.z -= eye.z;
    sideways = follower.x * njCos(yaw) - follower.z * njSin(yaw);
    followerDepth = SHEN_FMA(njSin(yaw), follower.x, follower.z * njCos(yaw));
    opacity = 1.0f;
    if (sourceDepth > followerDepth) {
        const float absolute = sideways < 0.0f ? -sideways : sideways;
        const float width = 0.29999998f;
        if (width > absolute) {
            const float minimum = 0.29999998f;
            opacity = (((1.0f - minimum) * absolute) * absolute) / (width * width) + minimum;
        }
    }
    character->renderOpacity = opacity;
}

#endif
