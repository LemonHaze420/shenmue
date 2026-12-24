#include "shenmue_dc.h"
#include "s1/line_walk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "common/math_dc.h"

#if SHENMUE_IS_S1
typedef MotionInformationWork LineWalkMotion;
#else
typedef MotionInformationPrefix LineWalkMotion;
#endif
static LineWalkMotion *FindMotion(Character *character) {
    return MOTM_HasComponent(character) ? MOTN_getMOTM(character) : nullptr;
}

static uint32_t MotionReady(Character *character) {
    LineWalkMotion *const motion = FindMotion(character);
    if (!CHAR_HasMotionFlags(character, 5))
        return 1;
    return MOTI_IsAnimationComplete(motion);
}

static void UpdateMode(Character *character, LineWalkControl *work, int32_t yaw) {
    bool hasTurn;
    int32_t ready;
    uint16_t difference;
    uint16_t sector;
    LineWalkMotion *const motion = FindMotion(character);
    hasTurn = motion && work->turnAnimationTable;
    ready = motion ? MotionReady(character) : 1;
    switch (work->motionMode) {
    case 0:
        work->motionMode = 2;
        return;
    case 2:
        if (ready)
            work->motionMode = 1;
        return;
    case 1:
    case 3:
        break;
    default:
        LNWK_PromoteCharacter(character);
        break;
    }
    difference = ((uint16_t)(CHAR_GetLocalYaw(character) - work->yawBase - yaw));
    sector = ((uint16_t)(0xf000U - difference));
    work->turnAnimationIndex = ((uint8_t)((sector >> 13) & 7U));
    if (work->motionMode != 1 && work->motionMode != 3)
        LNWK_PromoteCharacter(character);
    work->motionMode = work->turnAnimationIndex == 7 || !hasTurn ? 3 : 0;
}

static void ApplyRootMotion(Character *character) {
    Vector3 accumulated;
    Vector3 displacement = SHEN_ZERO;
    LineWalkMotion *const motion = FindMotion(character);
    if (motion)
        MOTI_GetRootDisplacement(motion, &displacement);
    else
        LNWK_PromoteCharacter(character);

    CHAR_GetAccumulatedDisplacement(character, &accumulated);
    accumulated.x = accumulated.x + displacement.x;
    accumulated.y = accumulated.y + displacement.y;
    accumulated.z = accumulated.z + displacement.z;
    CHAR_SetAccumulatedDisplacement(character, &accumulated);
}

static void ApplyTurn(Character *character, LineWalkControl *work, int32_t yaw) {
    LineWalkMotion *const motion = FindMotion(character);
    if (motion)
        MOTI_SetPendingAnimation(motion, work->turnAnimationTable[work->turnAnimationIndex]);
    else
        LNWK_PromoteCharacter(character);
    work->yawOffset = yaw;
}

static void ApplyAnimation(Character *character, LineWalkControl *work) {
    LineWalkMotion *const motion = FindMotion(character);
    if (motion)
        MOTI_SetPendingAnimation(motion, work->animationState);
    if (!(work->flags & 2U))
        CHAR_SetLocalYaw(character, work->yawOffset + work->yawBase);
}

static void ApplySmoothedMotion(Character *character, LineWalkControl *work, int32_t yaw, float step) {
    Vector3 displacement = SHEN_ZERO;
    const float walkSpeed = 5.0f;
    const int32_t relativeYaw = CHAR_GetLocalYaw(character) - work->yawBase;
    const int32_t difference = ((int16_t)(yaw - relativeYaw));
    int32_t heading;
    if (!(work->flags & 2U) && (difference < 0 ? -difference : difference) > work->yawLimit) {
        heading = relativeYaw + (difference < 0 ? -work->yawLimit : work->yawLimit);
    } else {
        heading = yaw;
        if ((work->state == 3 || work->state == 4) && walkSpeed > work->motion.z)
            step = step * (work->motion.y / walkSpeed);
        displacement.x = CalculateFixedSine(((uint32_t)(heading))) * step;
        displacement.z = CalculateFixedCosine(((uint32_t)(heading))) * step;
    }
    CHAR_SetAccumulatedDisplacement(character, &displacement);
    if (!(work->flags & 2U))
        CHAR_SetLocalYaw(character, heading + work->yawBase);
}

void LNWK_ApplyMotion(Character *character, LineWalkControl *work, int32_t yaw, float step) {
    UpdateMode(character, work, yaw);
    switch (work->motionMode) {
    case 0:
        ApplyTurn(character, work, yaw);
        break;
    case 1:
        ApplyAnimation(character, work);
        break;
    case 2:
        ApplyRootMotion(character);
        break;
    case 3:
        ApplySmoothedMotion(character, work, yaw, step);
        break;
    default:
        LNWK_PromoteCharacter(character);
        ApplySmoothedMotion(character, work, yaw, step);
        break;
    }
}

#endif
