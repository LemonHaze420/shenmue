#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif
#include "s1/player_control_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/collision_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/input_dc.h"
#include "s1/navigation_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/came_dc.h"
#include <string.h>
#include <mathf.h>
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/boot_dc.h"
#include "s1/collision_dc.h"
#include "s1/input_dc.h"
#include "s1/navigation_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/flags_dc.h"
#include "s1/initialization_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/ui_state_retail_dc.h"
#include <mathf.h>

#if !MATCHING
void ryoTransformWorldToPlayerYawSpace(const Vector3 *point, Vector3 *output);
#endif
float ryoComputeYawOffsProbeWithIntersection(const Vector3 *point, int32_t yaw, float distance);
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#if !MATCHING
void MOTN_ReadRootPositionAtStart(uint16_t animationId, int32_t rig, Vector3 *position);
#endif

void ConfigureBlendAnimation(int32_t slot, int32_t animation, float blendRate, float frameOffset) {
    float frames;
    Vector3 root;
    float value;
    float unwrappedEnd;
    const int16_t offset = ((int16_t)(slot * sizeof(AnimBlendEntry)));
    AnimBlendEntry *entry = ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))));
    entry->animationId = animation;
    frames = ((float)(MOTN_GetFrameCountFromAnimId(((uint16_t)(animation))))) - 1.0f;
    entry->frames = frames;
    entry->blendRate = blendRate;

    MOTN_ReadRootPositionAtStart(((uint32_t)(animation)), g_playerMotion->basePoseTemplateIndex, &root);
    entry->rootMotionZ = -root.z;
    entry->frameOffset = frameOffset;
    value = 0.79999995f * frames + frameOffset;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->startFrame = value;
    value = 0.53599995f * frames + frameOffset;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->blendStartLeft = value;
    value = 0.036f * frames + frameOffset;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->blendStartRight = value;
    value = 0.22222221f * frames + frameOffset;
    unwrappedEnd = value;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->blendEndThreshold = value;
    value = unwrappedEnd;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->end2 = value;
    value = 0.77777773f * frames + frameOffset;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->end3 = value;
    value = 0.5f * frames + frameOffset;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->endBlendCutoff = value;
    value = 1.0f * frames + frameOffset;
    if (!(frames > value)) value -= frames;
    ((AnimBlendEntry *)(offset + ((SHEN_BYTE *)(g_animBlendTable))))->endFrame = value;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#if !MATCHING
void MOTN_ReadRootPositionAtStart(uint16_t animationId, int32_t rig, Vector3 *position);
#endif

void ConfigureBlendAnimation(int32_t slot, int32_t animation, float blendRate, float frameOffset) {
    float frames;
    Vector3 root;
    float value;
    float fraction;
    float unwrappedEnd;
    const int16_t offset = ((int16_t)(slot * sizeof(AnimBlendEntry)));
    AnimBlendEntry *entry = ((AnimBlendEntry *)(((SHEN_BYTE *)(g_animBlendTable)) + offset));
    entry->animationId = animation;
    frames = ((float)(MOTN_GetFrameCountFromAnimId(((uint16_t)(animation))))) - 1.0f;
    entry->frames = frames;
    entry->blendRate = blendRate;

    
    MOTN_ReadRootPositionAtStart(animation, g_playerMotion->basePoseTemplateIndex, &root);
    entry->rootMotionZ = -root.z;
    entry->frameOffset = frameOffset;
    value = frameOffset;
    fraction = 0.79999995f;
    value = __builtin_fmaf(fraction, frames, value);
    if (!(frames > value))
        value -= frames;
    entry->startFrame = value;
    value = frameOffset;
    fraction = 0.53599995f;
    value = __builtin_fmaf(fraction, frames, value);
    if (!(frames > value))
        value -= frames;
    entry->blendStartLeft = value;
    value = frameOffset;
    fraction = 0.036f;
    value = __builtin_fmaf(fraction, frames, value);
    if (!(frames > value))
        value -= frames;
    entry->blendStartRight = value;
    value = frameOffset;
    fraction = 0.22222221f;
    value = __builtin_fmaf(fraction, frames, value);
    unwrappedEnd = value;
    if (!(frames > value))
        value -= frames;
    entry->blendEndThreshold = value;
    value = unwrappedEnd;
    if (!(frames > value))
        value -= frames;
    entry->end2 = value;
    value = frameOffset;
    fraction = 0.77777773f;
    value = __builtin_fmaf(fraction, frames, value);
    if (!(frames > value))
        value -= frames;
    entry->end3 = value;
    value = frameOffset;
    fraction = 0.5f;
    value = __builtin_fmaf(fraction, frames, value);
    if (!(frames > value))
        value -= frames;
    entry->endBlendCutoff = value;
    value = frameOffset;
    fraction = 1.0f;
    value = __builtin_fmaf(fraction, frames, value);
    if (!(frames > value))
        value -= frames;
    entry->endFrame = value;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t getNextAnimState_Internal(int32_t animation) {
    int32_t state = 11;
    switch (animation) {
    case 102:
    case 653:
    case 710:
    case 711:
    case 1194:
    case 1195:
    case 1374:
        state = 2;
        break;
    case 65:
    case 715:
    case 724:
    case 761:
    case 1042:
    case 1418:
        state = 6;
        break;
    case 89:
    case 903:
    case 904:
    case 1193:
        state = 0;
        break;
    case 593:
    case 603:
    case 604:
    case 605:
    case 606:
    case 607:
    case 608:
    case 609:
    case 610:
        state = 1;
        break;
    case 623:
        state = 4;
        break;
    case 1043:
    case 1068:
    case 1069:
    case 1070:
    case 1071:
    case 1072:
    case 1073:
    case 1074:
    case 1075:
    case 1076:
        state = 10;
    }
    return state;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
int32_t getNextAnimState_Internal(int32_t animation) {
    switch (animation) {
    case 39:
    case 1192:
        return 12;
    case 40:
    case 67:
    case 86:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 903:
    case 904:
    case 1193:
        return 0;
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 66:
    case 666:
    case 725:
    case 1307:
    case 1308:
    case 1309:
    case 1310:
        return 5;
    case 97:
    case 98:
    case 99:
    case 100:
    case 555:
    case 556:
    case 557:
    case 1043:
    case 1068:
    case 1069:
    case 1070:
    case 1071:
    case 1072:
    case 1073:
    case 1074:
    case 1075:
    case 1076:
        return 10;
    case 591:
    case 1407:
        return 8;
    case 593:
    case 603:
    case 604:
    case 605:
    case 606:
    case 607:
    case 608:
    case 609:
    case 610:
    case 723:
        return 1;
    case 623:
        return 4;
    case 653:
    case 710:
    case 711:
    case 1194:
    case 1195:
    case 1374:
        return 2;
    case 715:
    case 724:
    case 761:
    case 1042:
        return 6;
    case 1200:
    case 1306:
    case 1311:
    case 1312:
    case 1314:
    case 1342:
    case 1343:
    case 1344:
        return 9;
    default:
        return 11;
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t ComputeNextRyoStateFromAnim(uint32_t animation) {
    const AnimBlendEntry *blend;
    const int32_t requested = getNextAnimState_Internal(g_playerMotion->requestedAnimId);
    if (animation == ((uint32_t)(((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->animationId)) &&
        MOTI_GetInterpolationAmount(g_playerMotion) > 0.9f)
        return 6;
    blend = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))));
    if ((animation == 903 || animation == 904 || animation == 89 || animation == 1193) &&
        ((g_playerMotion->requestedAnimId == ((uint32_t)(blend->animationId)) && g_ryoIdleAnimationIterations >= 0 && g_ryoIdleAnimationIterations <= 6) ||
            ((requested == 1 || requested == 5) && g_ryoIdleAnimationIterations >= 0 && g_ryoIdleAnimationIterations <= 6)))
        return 3;
    if (animation == ((uint32_t)(blend->animationId)))
        return 2;
    return getNextAnimState_Internal(((int32_t)(animation)));
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
int32_t ComputeNextRyoStateFromAnim(uint32_t animation) {
    const int32_t requestedState = getNextAnimState_Internal(g_playerMotion->requestedAnimationId);
    const int16_t offset = ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)));
    const AnimBlendEntry *const blend = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + offset));
    if (animation == ((uint32_t)(blend->animationId)) && MOTI_GetInterpolationAmount(g_playerMotion) > 0.9f)
        return 6;
    if ((animation == 903 || animation == 904 || animation == 89 || animation == 1193) &&
        ((g_playerMotion->requestedAnimationId == ((uint32_t)(blend->animationId)) && g_ryoIdleAnimationIterations >= 0 && g_ryoIdleAnimationIterations < 12) ||
            ((requestedState == 1 || requestedState == 5) && g_ryoIdleAnimationIterations >= 0 && g_ryoIdleAnimationIterations < 7)))
        return 3;
    if (animation == ((uint32_t)(blend->animationId)))
        return 2;
    return getNextAnimState_Internal(((int32_t)(animation)));
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
#if SHENMUE_IS_S1
bool ShouldTransitionToIdleState(LocomotionAnimRequest *request) {
    MotionInformationWork *const motion = g_playerMotion;
    const int32_t animationId = request->animationId;
    const int32_t resolvedAnimationId = request->resolvedAnimationId;
    const int32_t state = request->animationState;
    const float rate = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->blendRate;
    const float frame = request->frame;
    if (motiCheckLocomotionState(motion))
        return true;
    if (animationId == ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->animationId) {
        if (navGetControlSignal()) {
            if (state == 1)
                return true;
            if (g_currentAnimBlendIndex == 2 && (state == 2 || state == 6)) {
                if (motion->motionFlags & 0x20000U)
                    request->blendOutLatched = 1;
            } else if (!(frame < ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->endBlendCutoff - rate * 3.0f || rate * 1.0f + ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->endBlendCutoff < frame || ryoIsIdleRootVariant())) {
                switch (g_currentAnimBlendIndex) {
                case 0:
                    if (!(motion->motionFlags & 0x20000U))
                        request->blendOutLatched = 1;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    if (motion->motionFlags & 0x20000U)
                        request->blendOutLatched = 1;
                    break;
                }
                if (resolvedAnimationId != 623)
                    return false;
                if (request->blendOutLatched && CPCT_IsDirectionInput(0x8000))
                    return true;
                if (request->blendOutLatched)
                    return false;
                if (CPCT_IsDirectionInput(0x4000))
                    return true;
            } else {
                if (frame < ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->endFrame - rate * 3.0f)
                    return true;
                if (rate * 1.0f + ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->endFrame < frame)
                    return true;
                switch (g_currentAnimBlendIndex) {
                case 0:
                    if (motion->motionFlags & 0x20000U)
                        request->blendOutLatched = 1;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    if (!(motion->motionFlags & 0x20000U))
                        request->blendOutLatched = 1;
                    break;
                }
                if (resolvedAnimationId != 623)
                    return false;
                if (ryoIsIdleRootVariant())
                    return false;
                if (request->blendOutLatched && CPCT_IsDirectionInput(0x8000))
                    return true;
                if (request->blendOutLatched)
                    return false;
                if (CPCT_IsDirectionInput(0x4000))
                    return true;
            }
        }
    } else if (!MOTI_IsAnimationComplete(motion)) {
        if (animationId == ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))))->animationId) {
            if (frame < (((float)(request->frameCount)) - rate) * 0.5f || (((float)(request->frameCount)) + rate) * 0.5f < frame)
                return true;
            if (!(motion->motionFlags & 0x20000U))
                request->blendOutLatched = 1;
        } else {
            if (state == 3)
                return true;
            if (state == 1) {
                if (resolvedAnimationId == -2 && frame < ((float)(request->frameCount)) - 6.0f)
                    return true;
                if (resolvedAnimationId == 89) {
                    if (animationId != 593 && frame < ((float)(request->frameCount)) - 3.0f)
                        return true;
                    if (animationId == 593 && frame < ((float)(request->frameCount)) - 6.0f)
                        return true;
                }
            }
            if (state == 5) {
                if (resolvedAnimationId == -2)
                    return true;
                if (resolvedAnimationId == 89)
                    return true;
            }
            if (state == 0 && resolvedAnimationId == 89)
                return true;
            if (animationId == 623)
                return true;
            if (state == 10)
                return true;
        }
    }
    return false;
}
#else
bool ShouldTransitionToIdleState(LocomotionAnimRequest *request) {
    const InputSlot *input;
    int16_t offset;
    const AnimBlendEntry *entry;
    float rate;
    float frame;
    bool force;
    int32_t state;
    MotionInformationPrefix *const motion = g_playerMotion;
    offset = ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)));
    entry = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + offset));
    rate = entry->blendRate;
    frame = request->frame;
    input = navGetInput();
    if (motiCheckLocomotionState(motion))
        return true;
    force = (motion->motionFlags & 0x20000U) != 0;
    if (request->animationId == entry->animationId) {
        if (!g_playerMovementState)
            return false;
        if (request->animationState == 1)
            return true;
        if (g_currentAnimBlendIndex == 2 && (request->animationState == 2 || request->animationState == 6)) {
            if (force)
                request->blendOutLatched = 1;
            return false;
        }
        if (!(frame < entry->endBlendCutoff - rate * 3.0f) && !(entry->endBlendCutoff + rate < frame) && !ryoIsFinalBlockedAnimation()) {
            if (g_currentAnimBlendIndex == 0 ? !force : (g_currentAnimBlendIndex >= 1 && g_currentAnimBlendIndex <= 6 && force))
                request->blendOutLatched = 1;
            if (request->resolvedAnimationId != 623)
                return false;
        } else {
            if (frame < entry->endFrame - rate * 3.0f || entry->endFrame + rate < frame)
                return true;
            if (g_currentAnimBlendIndex == 0 ? force : (g_currentAnimBlendIndex >= 1 && g_currentAnimBlendIndex <= 6 && !force))
                request->blendOutLatched = 1;
            if (request->resolvedAnimationId != 623 || ryoIsFinalBlockedAnimation())
                return false;
        }
        if (request->blendOutLatched)
            return (input->held & 0x8000U) != 0;
        return (input->held & 0x4000U) != 0;
    }
    if (MOTI_IsAnimationComplete(motion))
        return false;
    if (request->animationId == entry->animationId) {
        const float count = ((float)(request->frameCount));
        if (request->frame < (count - rate) * 0.5f || (count + rate) * 0.5f < request->frame)
            return true;
        if (force)
            return false;
        request->blendOutLatched = 1;
        return false;
    }
    state = request->animationState;
    if (state == 3)
        return true;
    if (state == 1) {
        if (request->resolvedAnimationId == -2 && request->frame < ((float)(request->frameCount)) - 6.0f)
            return true;
        if (request->resolvedAnimationId == 89) {
            const float window = request->animationId == 593 ? 6.0f : 3.0f;
            if (request->frame < ((float)(request->frameCount)) - window)
                return true;
        }
    }
    if (state == 5) {
        if (request->resolvedAnimationId == -2)
            return true;
        if (request->resolvedAnimationId == 89 && (request->animationId != 66 || request->frame < ((float)(request->frameCount)) - 3.0f))
            return true;
    }
    if (state == 0 && request->resolvedAnimationId == 89)
        return true;
    return request->animationId == 623 || request->animationId == 591 || request->animationId == 1407 || state == 12 || state == 10 || state == 9;
}
#endif

float motComputeBlendedAnimationFrame(const LocomotionAnimRequest *request) {
    float fraction;
    int16_t targetOffset;
    const AnimBlendEntry *target;
    const int16_t sourceOffset = ((int16_t)(request->blendSlot * sizeof(AnimBlendEntry)));
    const AnimBlendEntry *source = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + sourceOffset));
    float elapsed = request->frame - source->frameOffset;
    if (elapsed < 0.0f)
        elapsed += source->frames;
    fraction = elapsed / source->frames;
#if SHENMUE_IS_S1
    if (g_playerMotion->motionFlags & 0x20000U) {
        fraction += 0.5f;
        if (fraction >= 1.0f)
            fraction -= 1.0f;
    }
#endif
    targetOffset = ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)));
    target = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + targetOffset));
    return SHEN_FMA(fraction, target->frames, target->frameOffset);
}

#if SHENMUE_IS_S1
void navSetStrafeBlocked(int32_t blocked);

void ryoPrimeAnimBlendState(LocomotionAnimRequest *request) {
    uint8_t mode = 1;
    uint16_t frames = 5;
    int32_t tracked = 10;
    const int32_t requested = request->resolvedAnimationId;
    MotionInformationWork *const motion = g_playerMotion;
    const AnimBlendEntry *entry;
    navSetStrafeBlocked(0);
    entry = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)))));
    if (requested == entry->animationId) {
        switch (request->animationId) {
        case 653:
        case 1194:
        case 1195:
        case 1374:
            switch (requested) {
            case 710:
            case 711:
            case 1042:
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
            }
            break;
        case 1042:
            switch (requested) {
            case 653:
            case 710:
            case 711:
            case 724:
            case 1194:
            case 1195:
            case 1374:
            case 1418:
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
            }
            break;
        case 724:
        case 1418:
            switch (requested) {
            case 710:
            case 711:
            case 1042:
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
                break;
            case 1374:
                mode = 3;
                frames = 8;
                if (request->blendSlot == 2)
                    request->blendFrame = motComputeBlendedAnimationFrame(request);
                else {
                    request->blendFrame = 31.0f;
                    if (motion->motionFlags & 0x20000U)
                        request->forceBlendOut = 1;
                }
                MOTI_SetInterpolationAmount(motion, 1.0f);
            }
            break;
        case 710:
        case 711:
            switch (requested) {
            case 653:
            case 724:
            case 1042:
            case 1194:
            case 1195:
            case 1374:
            case 1418:
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
            }
            break;
        case 603:
        case 604:
        case 605:
        case 606:
            frames = 5;
            mode = 3;
            request->blendFrame = entry->blendStartLeft;
            g_blendFrameIterations = 0;
            g_ryoCurrentAnimationState = 1;
            break;
        case 607:
        case 608:
        case 609:
        case 610:
            mode = 3;
            frames = 5;
            request->blendFrame = entry->blendStartRight;
            g_blendFrameIterations = 0;
            g_ryoCurrentAnimationState = 1;
            break;
        case 623:
            request->blendFrame = entry->blendEndThreshold;
            mode = 1;
            frames = 8;
            if (!(motion->motionFlags & 0x20000U))
                request->forceBlendOut = 1;
            break;
        case 89:
        case 903:
        case 904:
        case 1193:
        default:
            mode = 1;
            frames = navGetControlSignal() == 19 ? 4 : 5;
            request->blendFrame = g_animBlendTable[(int16_t)g_currentAnimBlendIndex].startFrame;
            g_blendFrameIterations = 0;
            tracked = request->forceBlendOut ? 7 : 6;
            break;
        }
    } else if (requested == 903 || requested == 1193 || requested == 89) {
        switch (request->animationId) {
        case 603:
        case 604:
        case 605:
        case 606:
            mode = 9;
            request->blendFrame = 0.0f;
            frames = 6;
            g_ryoIdleAnimationIterations = 0;
            g_ryoCurrentAnimationState = 3;
            tracked = 6;
            break;
        case 607:
        case 608:
        case 609:
        case 610:
            mode = 9;
            request->blendFrame = 0.0f;
            frames = 6;
            g_ryoIdleAnimationIterations = 0;
            g_ryoCurrentAnimationState = 3;
            tracked = 7;
            break;
        case 850:
        case 1192:
            mode = 0;
            break;
        default: {
            const int32_t state = getNextAnimState_Internal(request->animationId);
            if (state == 2 || state == 6) {
                mode = 9;
                request->blendFrame = 0.0f;
                frames = 6;
                g_ryoIdleAnimationIterations = 0;
                g_ryoCurrentAnimationState = 3;
            }
        }
        }
    } else if (requested == 623) {
        if (!request->blendOutLatched) {
            request->forceBlendOut = 1;
            navSetStrafeBlocked(navChooseTurnWrapPolicy(0) == 2);
        } else
            navSetStrafeBlocked(navChooseTurnWrapPolicy(0) == 1);
    }
    motion->forcedFrameTime = request->blendFrame;
    motion->blendMode = mode;
    motion->blendFrameCount = frames;
    motion->motionFlags |= 0x40U;
    if (!navHasActivePathTraversal()) {
        if (CPCT_GetMotionMetadataFlags(8) & 0x80U) {
            if (tracked == 6)
                tracked = 7;
            else if (tracked == 7)
                tracked = 6;
        }
        g_locomotionTrackedNode = tracked;
    }
}
#else
void ryoPrimeAnimBlendState(LocomotionAnimRequest *request) {
    uint16_t frames;
    uint8_t mode;
    int32_t tracked;
    int16_t offset;
    const AnimBlendEntry *entry;
    int32_t current;
    int32_t requested;
    MotionInformationPrefix *const motion = g_playerMotion;
    frames = 5;
    mode = 1;
    tracked = 10;
    g_navStrafeBlocked = 0;
    offset = ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)));
    entry = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + offset));
    current = request->animationId;
    requested = request->resolvedAnimationId;
    if (requested == entry->animationId) {
        if (current >= 55 && current <= 62) {
            frames = 15;
            request->blendFrame = current <= 58 ? entry->blendStartLeft : entry->blendStartRight;
            g_blendFrameIterations = 0;
            g_ryoCurrentAnimationState = 5;
            mode = 3;
            MOTI_SetInterpolationAmount(motion, 1.0f);
        } else
            if (current >= 603 && current <= 610) {
            request->blendFrame = current <= 606 ? entry->blendStartLeft : entry->blendStartRight;
            mode = 3;
            g_blendFrameIterations = 0;
            g_ryoCurrentAnimationState = 1;
        } else if (current == 623) {
            request->blendFrame = entry->blendEndThreshold;
            frames = 8;
            if (!(motion->motionFlags & 0x20000U))
                request->forceBlendOut = 1;
        } else if (current == 653 || current == 1194 || current == 1195 || current == 1374) {
            if (requested == 710 || requested == 711 || requested == 1042) {
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
            }
        } else if (current == 710 || current == 711) {
            if (requested == 653 || requested == 724 || requested == 1042 || requested == 1194 || requested == 1195 || requested == 1374
            ) {
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
            }
        } else if (current == 724
        ) {
            if (requested == 710 || requested == 711 || requested == 1042) {
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
            } else if (requested == 1374) {
                frames = 8;
                    request->blendFrame = 31.0f;
                    frames = 8;
                    if (motion->motionFlags & 0x20000U)
                        request->forceBlendOut = 1;
                mode = 3;
                MOTI_SetInterpolationAmount(motion, 1.0f);
            }
        } else if (current == 1042) {
            if (requested == 653 || requested == 710 || requested == 711 || requested == 724 || requested == 1194 || requested == 1195 || requested == 1374
            ) {
                frames = 8;
                mode = 3;
                request->blendFrame = motComputeBlendedAnimationFrame(request);
            }
        } else if (current == 1307 || current == 1308 || current == 1309 || current == 1310) {
            request->blendFrame = current == 1307 || current == 1309 ? 8.0f : 18.0f;
            frames = 5;
            mode = 1;
            g_blendFrameIterations = 0;
            g_ryoCurrentAnimationState = 1;
        } else {
            frames = g_playerMovementState == 20 ? 4 : 5;
            request->blendFrame = entry->startFrame;
            g_blendFrameIterations = 0;
            tracked = request->forceBlendOut ? 7 : 6;
        }
    } else if (requested == 903 || requested == 1193 || requested == 89) {
        if ((current >= 603 && current <= 606)
            || (current >= 55 && current <= 58)
        ) {
            frames = 6;
            mode = 9;
            request->blendFrame = 0.0f;
            g_ryoIdleAnimationIterations = 0;
            g_ryoCurrentAnimationState = 3;
            tracked = 6;
        } else if ((current >= 607 && current <= 610)
            || (current >= 59 && current <= 62)
        ) {
            frames = 6;
            mode = 9;
            request->blendFrame = 0.0f;
            g_ryoIdleAnimationIterations = 0;
            g_ryoCurrentAnimationState = 3;
            tracked = 7;
        } else if (current == 1307 || current == 1309 || current == 1308 || current == 1310) {
            frames = 8;
            mode = 1;
            request->blendFrame = 0.0f;
            g_ryoIdleAnimationIterations = 0;
            g_ryoCurrentAnimationState = 3;
            tracked = current == 1307 || current == 1309 ? 6 : 7;
        } else {
            const int32_t state = getNextAnimState_Internal(current);
            if (state == 2 || state == 6) {
                mode = 9;
                request->blendFrame = 0.0f;
                frames = 11;
                g_ryoIdleAnimationIterations = 0;
                g_ryoCurrentAnimationState = 3;
            }
        }
    } else if (requested == 623) {
        if (!request->blendOutLatched) {
            request->forceBlendOut = 1;
            g_navStrafeBlocked = navChooseTurnWrapPolicy(0) == 2;
        } else
            g_navStrafeBlocked = navChooseTurnWrapPolicy(0) == 1;
    }
    motion->startFrame = request->blendFrame;
    motion->blendMode = mode;
    motion->blendFrameCount = frames;
    motion->motionFlags |= 0x40U;
    if (!navHasActivePathTraversal()) {
        g_locomotionTrackedNode = tracked;
        if (CPCT_GetMotionMetadataFlags(8) & 0x80U) {
            if (tracked == 6)
                g_locomotionTrackedNode = 7;
            else if (tracked == 7)
                g_locomotionTrackedNode = 6;
        }
    }
}
#endif

void SetupRyoBlendAnimations(int32_t primary, int32_t secondary) {
    const int32_t animation = ((int16_t)(primary));
    float frameOffset = 0.0f;
    if (animation == 1194)
        frameOffset = 30.0f;
    else if (animation == 1195)
        frameOffset = 23.0f;
    ConfigureBlendAnimation(0, animation, 1.2857143f, frameOffset);
    ConfigureBlendAnimation(1, 1058, 1.0f, 12.0f);
    ConfigureBlendAnimation(2, ((int16_t)(secondary)), 1.1999999f, 15.0f);
    ConfigureBlendAnimation(3, 710, 1.1999999f, 17.0f);
    ConfigureBlendAnimation(4, 711, 1.1999999f, 24.0f);
    ConfigureBlendAnimation(5, 715, 1.1999999f, 8.0f);
    ConfigureBlendAnimation(6, 761, 1.1999999f, 16.0f);
    g_currentAnimBlendIndex = 0;
}

int32_t ryoResolveYawDrivenAnim(LocomotionAnimRequest *request, int32_t mode, int32_t yaw) {
    ResolvedLocomotion *selected;
    int32_t animation;
    const int32_t movement = g_playerMovementState;
#if SHENMUE_IS_DEMO
    g_navigationHeading = yaw;
#endif
    selected = &(*ryoResolveTurnAnimFromRequestedYaw(mode, yaw));
    request->turnBlendParam = selected->residualYaw;
#if SHENMUE_IS_S1
    g_navigationHeading = ((int16_t)(selected->requestedYawDelta + charaGetWorldYaw(g_playerCharacter)));
#endif
    animation = selected->animationId;
    if (animation == 1374)
        animation = -2;
#if SHENMUE_IS_DEMO
    if (animation == 66)
        animation = -2;
    if (navGetPathState() != 1 && movement != 14 && movement != 5 && movement != 6 && movement != 15 && movement != 21 && !g_playerDiagonalWalkStartsEnabled) {
        if (mode == 0) {
            if (animation == 604 || animation == 605) {
                animation = 603;
                request->turnBlendParam = 0;
            } else if (animation == 608 || animation == 609) {
                animation = 607;
                request->turnBlendParam = 0;
            }
        } else if (mode == 1) {
            if (animation == 55 || animation == 58)
                animation = 57;
            else if (animation == 59 || animation == 62)
                animation = 61;
            else if (animation == 1309)
                animation = 1307;
            else if (animation == 1310)
                animation = 1308;
            else
                return animation == 593 ? -2 : animation;
            request->turnBlendParam = 0;
        }
    }
#endif
    return animation == 593 ? -2 : animation;
}

#if SHENMUE_IS_S1
int32_t ryoGetRequestBlendSlot(const LocomotionAnimRequest *request) {
    int32_t slot;
    if (request->animationId == 724)
        slot = 2;
    else
        slot = 0;
    return slot;
}
#endif

int32_t ryoResolveNextLocomotionAnim(LocomotionAnimRequest *request, int32_t animation, int32_t state, int32_t resolved) {
#if SHENMUE_IS_S1
    int32_t holdingStop;
    int32_t yaw;
    int32_t desiredYaw;
    int32_t requestedYaw;
    int32_t index;
    float walkThreshold;
    float runThreshold;
    float slowThreshold;
    float fastThreshold;
    Character *const character = g_playerCharacter;
    MotionInformationWork *const motion = g_playerMotion;
    if (CPCT_IsDirectionInput(0x2000))
        holdingStop = 0;
    else if (navGetCurrentState() == 2)
        holdingStop = 1;
    else
        holdingStop = 0;
    switch (navGetControlSignal()) {
    case 5:
    case 6:
    case 14:
    case 15:
    case 20:
        yaw = CPCT_GetNewYaw();
        break;
    default:
        yaw = navGetFacingYaw();
    }
    request->blendFrame = 0.0f;
    walkThreshold = 0.099999995f;
    runThreshold = 0.35f;
    slowThreshold = 0.25f;
    fastThreshold = 0.72999996f;
    yaw = ((int16_t)(yaw - 0x8000));
    desiredYaw = yaw;
    requestedYaw = ((int16_t)(desiredYaw - 0x8000));
    if (!cpctGetNavYawRecomputeEnabled() && request->requestAnimationId == 0xffff && g_turnInputLockoutFrames <= 0) {
        const float speed = navGetInputSpeed();
        switch (state) {
        case 0:
        case 10:
            if (!(speed > walkThreshold)) {
                if (state == 10)
                    resolved = 89;
                else if (CPCT_IsLookInputRequested() || (CPCT_GetMovementInputActive() && g_ryoIdleResetCounter < 5))
                    resolved = -3;
                else {
                    resolved = ryoResolveYawDrivenAnim(request, 4, requestedYaw);
                    g_pControlPadController->fightOnly = 1;
                    if (resolved == -2)
                        resolved = -3;
                }
            } else if (!(speed > runThreshold) && state == 0)
                resolved = -2;
            break;
        case 2:
            if (!(speed > slowThreshold))
                resolved = 89;
            break;
        case 6:
            if (!(speed > fastThreshold))
                resolved = 89;
            break;
        }
    } else {
        for (index = 0; kIdleAnimationRules[index].state != 0xffffU; ++index) {
            if (kIdleAnimationRules[index].state == state && kIdleAnimationRules[index].requestAnimationId == request->requestAnimationId) {
                resolved = kIdleAnimationRules[index].animationId;
                request->blendFrame = kIdleAnimationRules[index].blendFrame;
                break;
            }
        }
    }
    if (state == 11 || state == 0 || animation == 1070 || animation == 1075) {
        if (resolved == -2) {
            if (!navGetSpeedConstraintActive() && navGetPathState() != 1 &&
                (!holdingStop || navGetInputSpeed() + -0.59999996f > 0.0f || CPCT_IsDirectionInput(0xc000)) && cpctGetNavYawRecomputeEnabled()) {
                const int32_t movement = navGetControlSignal();
                resolved = ryoResolveYawDrivenAnim(request, movement == 15 || movement == 20 ? 7 : 6, requestedYaw);
            } else if (ryoIsBlockedStartAnimation()) {
                if (!MOTI_IsAnimationComplete(motion))
                    resolved = -1;
                else if (!ryoIsBlockedEndAnimation())
                    resolved = 89;
            } else if (cpctGetNavYawRecomputeEnabled()) {
                desiredYaw = ((int16_t)(CPCT_GetNewYaw() - 0x8000));
                resolved = ryoResolveYawDrivenAnim(request, 0, ((int16_t)(desiredYaw - 0x8000)));
                if (resolved == -2 && !navIsRegionBypassActive() && navGetPathState() == 1) {
                    resolved = ryoResolveYawDrivenAnim(request, 7, ((int16_t)(desiredYaw - 0x8000)));
                    g_pControlPadController->fightOnly = 1;
                }
            } else if (!CPCT_IsLookInputRequested() && navGetControlSignal() == 3 && (!CPCT_GetMovementInputActive() || g_ryoIdleResetCounter >= 5)) {
                int32_t relative = ((int16_t)(yaw - charaGetWorldYaw(g_playerCharacter) - 0x8000));
                if (relative > 0x4000)
                    relative = 0x4000;
                else if (relative < -0x4000)
                    relative = -0x4000;
                desiredYaw = ((int16_t)(charaGetWorldYaw(g_playerCharacter) + relative - 0x8000));
                resolved = ryoResolveYawDrivenAnim(request, 4, ((int16_t)(desiredYaw - 0x8000)));
                g_pControlPadController->fightOnly = 1;
            } else if (CPCT_IsLookInputRequested() || g_turnInputLockoutFrames <= 0)
                resolved = -3;
            else {
                desiredYaw = ((int16_t)(charaGetWorldYaw(character) + navGetRetainedTurnYaw() - 0x8000));
                resolved = ryoResolveYawDrivenAnim(request, 5, ((int16_t)(desiredYaw - 0x8000)));
                g_pControlPadController->fightOnly = 1;
            }
        }
    } else if (resolved == -2) {
        if (!cpctGetNavYawRecomputeEnabled() && !navIsRegionBypassActive() && navGetPathState() == 1)
            resolved = 89;
        else if (!(motion->interpolationAmount > 0.0f))
            resolved = -2;
    }
    switch (state) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
        if (request->shouldTransitionToIdle == 1)
            resolved = -1;
    }
    if ((resolved == -2 || resolved == 89 || resolved == 623) && request->shouldTransitionToIdle == 1)
        resolved = -1;
    if (resolved == 89) {
        resolved = ((int32_t)(cpctGetMotionAnimation(0)));
        if (resolved == 903)
            resolved = navSelectIdleAnimation(&request->forceBlendOut);
        else {
            request->metadataAnimationId = resolved;
            request->metadataFlags = ((int32_t)(CPCT_GetMotionMetadataFlags(0)));
            request->metadataPlaybackRate = CPCT_GetMotionMetadataRate(0);
        }
    }
    g_resolvedAnimationYaw = desiredYaw;
    if (!SCNT_IsTimeLimitComplete()) {
        if (resolved == 903) {
            if (animation == 1072 || animation == 1073 || animation == 1074 || animation == 1075 || animation == 1076)
                request->forceBlendOut = 1;
        } else if (resolved == -2 && animation == 903 && (motion->motionFlags & 0x20000U))
            request->forceBlendOut = 1;
    }
    ryoUpdateLocomotionBlendSlot(motion, state, request);
    if (resolved == -2) {
        int16_t offset;
        if (g_currentAnimBlendIndex == 2)
            g_currentAnimBlendIndex = 0;
        offset = ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)));
        resolved = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + offset))->animationId;
        if (g_currentAnimBlendIndex == 0) {
            request->metadataAnimationId = resolved;
            request->metadataFlags = ((int32_t)(CPCT_GetMotionMetadataFlags(8)));
            request->metadataPlaybackRate = CPCT_GetMotionMetadataRate(8);
        }
        request->turnBlendParam = 0;
    }
    return resolved;
#else

    MotionInformationPrefix *const motion = g_playerMotion;
    Character *const character = g_playerCharacter;
    const InputSlot *const input = navGetInput();
    const bool holdingStop = !(input->held & 0x2000U) && g_navStateCurrent == 2;
    g_playerHoldingStop = holdingStop ? 1 : 0;
    {
const int32_t movement = g_playerMovementState;
    int32_t requestedYaw = movement == 5 || movement == 6 || movement == 14 || movement == 15 || movement == 21 ? CPCT_GetNewYaw() : navGetFacingYaw();
    requestedYaw = ((int16_t)(requestedYaw));
    {
int32_t desiredYaw = ((int16_t)(requestedYaw - 0x8000));
    request->blendFrame = 0.0f;
    if (!cpctGetNavYawRecomputeEnabled() && request->requestAnimationId == 0xffff) {
        const float speed = g_navigationInputSpeed;
        if (state == 0 || state == 10) {
            if (speed > 0.099999994f) {
                if (!(speed > 0.35f) && state == 0)
                    resolved = -2;
            } else if (state == 10)
                resolved = 89;
            else if (cpctGetFlagSetActive() || (CPCT_GetMovementInputActive() && g_ryoIdleResetCounter <= 4))
                resolved = -3;
            else {
                resolved = ryoResolveYawDrivenAnim(request, 4, requestedYaw);
                if (resolved == -2)
                    resolved = -3;
            }
        } else if (state == 2) {
            if (!(speed > 0.25f))
                resolved = 89;
        } else if (state == 6) {
            if (!(speed > 0.72999996f))
                resolved = 89;
        }
    } else {
        int32_t index;
        for (index = 0; kIdleAnimationRules[index].state != 0xffffU; ++index) {
            const IdleAnimationRule *rule = &(kIdleAnimationRules[index]);
            if (rule->state == state && rule->requestAnimationId == request->requestAnimationId) {
                resolved = rule->animationId;
                request->blendFrame = rule->blendFrame;
                break;
            }
        }
    }
    if (state != 11 && state != 0 && animation != 1070 && animation != 1075) {
        if (resolved == -2) {
            if (!cpctGetNavYawRecomputeEnabled() && g_navStateCurrent == 0 && navGetPathState() == 1)
                resolved = 89;
            else if (!(motion->interpolationAmount > 0.0f))
                resolved = -2;
        }
    } else if (resolved == -2) {
        bool alternative = g_playerDiagonalWalkStartsEnabled || navGetSpeedConstraintActive();
        if (!alternative) {
            if (holdingStop && !(g_navigationInputSpeed + -0.59999996f > 0.0f) && !(input->held & 0xc000U))
                alternative = true;
            else if (!cpctGetNavYawRecomputeEnabled())
                alternative = true;
            else if (!g_playerDiagonalWalkStartsEnabled) {
                resolved = ryoResolveYawDrivenAnim(request, 6, requestedYaw);
                if (resolved == 603 || resolved == 607)
                    resolved = ryoResolveYawDrivenAnim(request, 6, charaGetWorldYaw(character));
            } else
                resolved = ryoResolveYawDrivenAnim(request, 0, requestedYaw);
        }
        if (alternative) {
            if (ryoIsBlockedStartAnimation()) {
                if (!MOTI_IsAnimationComplete(motion))
                    resolved = -1;
                else if (!ryoIsBlockedEndAnimation())
                    resolved = 89;
            } else if (cpctGetNavYawRecomputeEnabled()) {
                requestedYaw = ((int16_t)(CPCT_GetNewYaw()));
                desiredYaw = ((int16_t)(requestedYaw - 0x8000));
                resolved = ryoResolveYawDrivenAnim(request, 0, requestedYaw);
                if (resolved == 593 && g_navStateCurrent == 0 && navGetPathState() == 1) {
                    int32_t difference = ((int16_t)(desiredYaw - charaGetWorldYaw(character) - 0x8000));
                    if (difference < 0)
                        difference = -((int16_t)(desiredYaw - charaGetWorldYaw(character) - 0x8000));
                    else
                        difference = ((int16_t)(desiredYaw - charaGetWorldYaw(character) - 0x8000));
                    if (difference > 0xaaa)
                        resolved = MOTI_IsAnimationComplete(motion) ? 89 : -3;
                }
            } else if (cpctGetFlagSetActive() || g_playerMovementState != 3 || (CPCT_GetMovementInputActive() && g_ryoIdleResetCounter < 5))
                resolved = -3;
            else
                resolved = ryoResolveYawDrivenAnim(request, 4, requestedYaw);
        }
    }
    if (state >= 1 && state <= 12 && request->shouldTransitionToIdle == 1)
        resolved = -1;
    if ((resolved == 89 || resolved == 591 || resolved == 623 || resolved == 1407) && request->shouldTransitionToIdle == 1)
        resolved = -1;
    if (resolved == 89) {
        resolved = ((int32_t)(cpctGetMotionAnimation(0)));
        if (resolved == 903)
            resolved = navSelectIdleAnimation(&request->forceBlendOut);
        else {
            request->metadataAnimationId = resolved;
            request->metadataFlags = ((int32_t)(CPCT_GetMotionMetadataFlags(0)));
            request->metadataPlaybackRate = CPCT_GetMotionMetadataRate(0);
        }
    }
    g_resolvedAnimationYaw = desiredYaw;
    if (g_debugAnimationFlag == 0) {
        if (resolved == 903 && animation >= 1072 && animation <= 1076)
            request->forceBlendOut = 1;
        else if (resolved == -2 && animation == 903 && (motion->motionFlags & 0x20000U))
            request->forceBlendOut = 1;
    }
    ryoUpdateLocomotionBlendSlot(motion, state, request);
    if (resolved == -2) {
        const int16_t offset = ((int16_t)(g_currentAnimBlendIndex * sizeof(AnimBlendEntry)));
        resolved = ((const AnimBlendEntry *)(((const SHEN_BYTE *)(g_animBlendTable)) + offset))->animationId;
        if (g_currentAnimBlendIndex == 0) {
            request->metadataAnimationId = resolved;
            request->metadataFlags = ((int32_t)(CPCT_GetMotionMetadataFlags(8)));
            request->metadataPlaybackRate = CPCT_GetMotionMetadataRate(8);
        }
        request->turnBlendParam = 0;
    }
    return resolved;
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void SetPlayerAnimationRate(float rate) {
    g_animPlayRate = rate;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void SetPlayerAnimationRate(float rate) {
    g_animPlayRate = rate;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
#if SHENMUE_IS_S1
void ryoUpdatePlayerClearance(MotionInformationWork *motion) {
#else
void ryoUpdatePlayerClearance(MotionInformationPrefix *motion) {
#endif
#if !SHENMUE_IS_S1
    const Vector3 *ground;
#else
    float (*probe)(const Vector3 *, int32_t, float) = ryoComputeYawOffsProbeWithIntersection;
    float distance = 0.19999999f;
#endif
    MOTN_GetNodePosition(27, ((MotionNodeRuntime *)(motion->previousNodes)), &g_locomotionFeet.leftWorld);
    MOTN_GetNodePosition(34, ((MotionNodeRuntime *)(motion->previousNodes)), &g_locomotionFeet.rightWorld);
    ryoTransformWorldToPlayerYawSpace(&g_locomotionFeet.leftWorld, &g_locomotionFeet.leftLocal);
    ryoTransformWorldToPlayerYawSpace(&g_locomotionFeet.rightWorld, &g_locomotionFeet.rightLocal);
    g_locomotionFeet.leftDelta.x = g_locomotionFeet.leftLocal.x - g_locomotionFeet.previousLeft.x;
    g_locomotionFeet.leftDelta.y = g_locomotionFeet.leftLocal.y - g_locomotionFeet.previousLeft.y;
    g_locomotionFeet.leftDelta.z = g_locomotionFeet.leftLocal.z - g_locomotionFeet.previousLeft.z;
    g_locomotionFeet.rightDelta.x = g_locomotionFeet.rightLocal.x - g_locomotionFeet.previousRight.x;
    g_locomotionFeet.rightDelta.y = g_locomotionFeet.rightLocal.y - g_locomotionFeet.previousRight.y;
    g_locomotionFeet.rightDelta.z = g_locomotionFeet.rightLocal.z - g_locomotionFeet.previousRight.z;
    g_locomotionFeet.previousLeft = g_locomotionFeet.leftLocal;
    g_locomotionFeet.previousRight = g_locomotionFeet.rightLocal;
    if (g_locomotionFeet.rightLocal.y > g_locomotionFeet.leftLocal.y)
        g_locomotionFeet.heightOrdering = 1;
    else if (g_locomotionFeet.rightLocal.y < g_locomotionFeet.leftLocal.y)
        g_locomotionFeet.heightOrdering = 2;
    else
        g_locomotionFeet.heightOrdering = 0;
#if SHENMUE_IS_S1
    if (g_locomotionFeet.leftLocal.z < g_locomotionFeet.rightLocal.z) {
        g_locomotionFeet.depthOrdering = 1;
        g_locomotionFeet.groundHeight = probe(&g_locomotionFeet.leftWorld, motion->extractedYaw, distance);
    } else {
        if (g_locomotionFeet.leftLocal.z > g_locomotionFeet.rightLocal.z)
            g_locomotionFeet.depthOrdering = 2;
        else
            g_locomotionFeet.depthOrdering = 0;
        g_locomotionFeet.groundHeight = probe(&g_locomotionFeet.rightWorld, motion->extractedYaw, distance);
    }
#else
    if (g_locomotionFeet.rightLocal.z > g_locomotionFeet.leftLocal.z) {
        g_locomotionFeet.depthOrdering = 1;
        ground = &g_locomotionFeet.leftWorld;
    } else {
        g_locomotionFeet.depthOrdering = g_locomotionFeet.leftLocal.z > g_locomotionFeet.rightLocal.z ? 2 : 0;
        ground = &g_locomotionFeet.rightWorld;
    }
    g_locomotionFeet.groundHeight = ryoComputeYawOffsProbeWithIntersection(ground, motion->extractedYaw, 0.19999999f);
#endif
}

int32_t ryoUpdateAnimById(int32_t animation) {
    LocomotionAnimRequest request;
    float count;
    int32_t resolved;
    Vector3 position;
#if SHENMUE_IS_S1
    CHAR_GetPosition(g_playerCharacter, &position);
#else
    CHAR_GetLocalPosition(g_playerCharacter, &position);
#endif

    request.animationId = g_currentAnimationId;
    request.animationState = g_ryoCurrentAnimationState;
    count = ((float)(MOTN_GetFrameCountFromAnimId(request.animationId)));
    request.frameCount = ((int32_t)(count));
    request.frame = MOTI_GetCameraPresetMetric(g_playerMotion);
#if SHENMUE_IS_S1
    request.blendSlot = ryoGetRequestBlendSlot(&request);
#else
    request.blendSlot = g_currentAnimBlendIndex;
#endif
    request.blendOutLatched = 0;
#if SHENMUE_IS_S1
    if (animation >= 0) {
        request.requestAnimationId = animation;
        request.forceBlendOut = 0;
    } else {
        animation = -animation;
        request.requestAnimationId = animation;
        request.forceBlendOut = 1;
    }
#else
    request.forceBlendOut = animation < 0 ? 1 : 0;
    if (animation < 0)
        animation = -animation;
    request.requestAnimationId = animation;
#endif
    request.playRateMultiplier = 1.0f;
    request.metadataAnimationId = -1;
    request.metadataFlags = 0;
    request.metadataPlaybackRate = 1.0f;
    request.turnBlendParam = 0;
    request.resolvedAnimationId = animation == 0xfffe ? 89 : animation == 0xffff ? -2 : animation;
#if SHENMUE_IS_DEMO
    g_requestedPlayerAnimation = request.resolvedAnimationId;
#endif
    if (g_blendFrameIterations < 100)
        ++g_blendFrameIterations;
    if (g_ryoIdleAnimationIterations < 100)
        ++g_ryoIdleAnimationIterations;
    if (animation == 0xfffe || animation == 0xffff)
        request.playRateMultiplier = 1.0f;
    request.shouldTransitionToIdle = ShouldTransitionToIdleState(&(request)) ? 1 : 0;
    request.blendOutLatched = g_locomotionFeet.rightLocal.z > g_locomotionFeet.leftLocal.z ? 0 : 1;
    request.resolvedAnimationId = ryoResolveNextLocomotionAnim(&(request), request.animationId, request.animationState, request.resolvedAnimationId);
    if (request.resolvedAnimationId < 0)
        return request.resolvedAnimationId;
#if SHENMUE_IS_S1
    if (request.resolvedAnimationId == request.animationId && g_playerMotion->previousAnimId == 0xffffU)
        return -1;
#else
    if (request.resolvedAnimationId == request.animationId && g_playerMotion->previousAnimationId == 0xffffU)
        return -1;
#endif
    resolved = request.resolvedAnimationId;
#if SHENMUE_IS_DEMO
    if (resolved == 1306 || resolved == 1311 || resolved == 1312 || resolved == 1342 || resolved == 1343 || resolved == 1344)
        request.playRateMultiplier = 1.4f;
#endif
    MOTI_SetPlaybackRate(g_playerMotion, request.playRateMultiplier * g_animPlayRate);
#if SHENMUE_IS_DEMO
    if (resolved == 1306 || resolved == 1311 || resolved == 1342)
        request.forceBlendOut = (g_playerMotion->motionFlags & 0x20000U) ? 1 : 0;
    else if (resolved == 1343) {
        if (g_playerMotion->motionFlags & 0x20000U) {
            request.resolvedAnimationId = 1344;
            request.forceBlendOut = 1;
        } else
            request.forceBlendOut = 0;
    } else if (resolved == 1344) {
        if (g_playerMotion->motionFlags & 0x20000U) {
            request.resolvedAnimationId = 1343;
            request.forceBlendOut = 1;
        } else
            request.forceBlendOut = 0;
    } else
#endif
        if (resolved == 1071) {
        if (navChooseTurnWrapPolicy(0) == 1)
            request.resolvedAnimationId = 1076;
    } else if (resolved == 606) {
        if (navChooseTurnWrapPolicy(0) == 1)
            request.resolvedAnimationId = 610;
    } else if (CPCT_GetMotionMetadataFlags(8) & 0x80U) {
        request.forceBlendOut = (request.metadataFlags & 0x80U) ? 1 : 0;
    }
#if SHENMUE_IS_S1
    g_playerMotion->pendingTurnEulerDelta.y = request.turnBlendParam;
#else
    g_playerMotion->pendingTurnYaw = request.turnBlendParam;
#endif
    if (request.resolvedAnimationId != 89 && request.resolvedAnimationId != 903 && request.resolvedAnimationId != 904 && request.resolvedAnimationId != 1193)
        g_playerMotion->headLookAngleCommand = 0x800;
    MOTI_SetPendingAnimation(g_playerMotion, ((uint16_t)(request.resolvedAnimationId)));
    ryoPrimeAnimBlendState(&(request));
    if (request.forceBlendOut)
        g_playerMotion->motionFlags |= 0x80U;
    return request.resolvedAnimationId;
}

void ryoUpdateAnimPlayRateFromState() {
#if SHENMUE_IS_S1
    MotionInformationWork *const motion = g_playerMotion;
    const int32_t state = g_ryoCurrentAnimationState;
    Vector3 position;
    int32_t publish;
    int32_t blocked;
    float one;
    CHAR_GetPosition(g_playerCharacter, &position);
    ryoUpdatePlayerClearance(motion);
    one = 1.0f;
    switch (state) {
    case 8:
        MOTI_SetPlaybackRate(motion, g_animPlayRate * one);
        break;
    case 3:
        if (ryoGetStateFlags() == 1) {
            float scale = 1.1999999f;
            MOTI_SetPlaybackRate(motion, g_animPlayRate * scale);
        }
        break;
    case 1:
    case 5:
        if (ryoGetStateFlags() == 1 && navGetControlSignal() == 19) {
            float scale = 2.0f;
            MOTI_SetPlaybackRate(motion, g_animPlayRate * scale);
        } else {
            const int32_t animation = MOTI_GetCurrentAnimationId(motion);
            float scale;
            if (animation == 606 || animation == 610)
                scale = 0.7f;
            else
                scale = one;
            MOTI_SetPlaybackRate(motion, g_animPlayRate * scale);
        }
        break;
    case 2:
    case 6:
        if (!navHasActivePathTraversal())
            g_locomotionTrackedNode = 10;
    case 7: {
        const float amount = MOTI_GetInterpolationAmount(motion);
        float primary;
        float rate;
        if (ryoGetStateFlags() == 1)
            primary = g_animBlendTable[0].blendRate * 1.1999999f;
        else
            primary = g_animBlendTable[0].blendRate;
        rate = SHEN_FMA(primary, one - amount, g_animBlendTable[2].blendRate * amount);
        MOTI_SetPlaybackRate(motion, g_animPlayRate * rate);
        break;
    }
    }
    publish = 1;
    blocked = 0;
    if ((CCOW_GetAvoidanceResult(g_playerCharacter) && navGetCurrentState() != 2) || navGetPathState() == 1)
        publish = blocked;
    else if ((motion->blendMode == 5 || motion->blendMode == 9) && !motion->blendFramesRemaining && navHasActivePathTraversal())
        publish = blocked;
    if (publish) {
        g_playerMotion->trackedNodeIndex = g_locomotionTrackedNode;
        if (g_locomotionTrackedNode != 10)
            ryoRequestYawRecalculation();
    }
#else
    int32_t state;
    Vector3 position;
    bool publish;
    MotionInformationPrefix *const motion = g_playerMotion;
    state = g_ryoCurrentAnimationState;

    CHAR_GetLocalPosition(g_playerCharacter, &position);
    ryoUpdatePlayerClearance(motion);
    if (state == 1 || state == 5) {
        float scale = 1.0f;
        if (((int8_t)(g_pControlPadController->stateFlags)) == 1 && g_playerMovementState == 20)
            scale = 2.0f;
        else {
            const int32_t animation = MOTN_GetSignedCurrentAnimationId(motion);
            if (animation == 606 || animation == 610)
                scale = 0.7f;
        }
        MOTI_SetPlaybackRate(motion, g_animPlayRate * scale);
    } else if (state == 2 || state == 6 || state == 7) {
        float amount;
        float inverse;
        float primary;
        float rate;
        if ((state == 2 || state == 6) && !navHasActivePathTraversal())
            g_locomotionTrackedNode = 10;
        amount = MOTI_GetInterpolationAmount(motion);
        inverse = 1.0f - amount;
        primary = g_animBlendTable[0].blendRate;
        if (((int8_t)(g_pControlPadController->stateFlags)) == 1)
            primary *= 1.1999999f;
        rate = g_animBlendTable[2].blendRate * amount;
        rate = SHEN_FMA(inverse, primary, rate);
        MOTI_SetPlaybackRate(motion, g_animPlayRate * rate);
    } else if (state == 3) {
        if (((int8_t)(g_pControlPadController->stateFlags)) == 1)
            MOTI_SetPlaybackRate(motion, g_animPlayRate * 1.1999999f);
    } else if (state == 8) {
        MOTI_SetPlaybackRate(motion, g_animPlayRate * 1.0f);
    }
    publish = true;
    if ((!CCOW_GetAvoidanceResult(g_playerCharacter) || g_navStateCurrent == 2) && navGetPathState() != 1) {
        if ((motion->blendMode == 5 || motion->blendMode == 9) && !motion->blendFramesRemaining && navHasActivePathTraversal())
            publish = false;
    } else
        publish = false;
    if (publish) {
        motion->trackedNodeIndex = g_locomotionTrackedNode;
        if (g_locomotionTrackedNode != 10)
            ryoRequestYawRecalculation();
    }
#endif
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
float ryoUpdateCachedStates() {
    int32_t state;
    float rate;
    if (!g_playerMotion)
        return 0.0f;
    state = g_ryoCurrentAnimationState;

    if (state == 0) {
        switch (((int32_t)(navGetControlSignal()))) {
        case 3:
        case 4:
        case 19:
        case 20:
            rate = 0.01f;
            break;
        default:
            rate = 0.0f;
            break;
        }
    } else if ((state == 3 || state == 7) && state != g_previousPlayerAnimationState) {
        rate = g_playerAnimationRateScale;
    } else {
        Vector3 displacement;
        MOTI_GetRootDisplacement(g_playerMotion, &displacement);
        rate = CalculatePlanarMagnitude(displacement.x, displacement.z);
        if (0.0029999998f > rate)
            rate = 0.0f;
    }
    g_playerAnimationRateScale = rate;
    g_previousPlayerAnimationState = state;
    return rate;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
float ryoUpdateCachedStates() {
    const int32_t state = GetPlayerAnimationState();
    float rate;
    if (!state) {
        switch (((int32_t)(navGetControlSignal()))) {
        case 3:
        case 4:
        case 19:
        case 20:
        case 21:
        case 23:
        case 24:
        case 25:
        case 26:
            rate = 0.01f;
            break;
        default:
            rate = 0.0f;
            break;
        }
    } else if ((state == 3 || state == 7) && state != g_previousPlayerAnimationState) {
        rate = g_playerAnimationRateScale;
    } else {
        Vector3 displacement;
        MOTI_GetRootDisplacement(g_playerMotion, &displacement);
        rate = CalculatePlanarMagnitude(displacement.x, displacement.z);
        if (0.005f > rate)
            rate = 0.0f;
    }
    g_playerAnimationRateScale = rate;
    g_previousPlayerAnimationState = state;
    return rate;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void UpdatePlayerAnimationState() {
    const InputSlot *input;
    int32_t state;
    PlayerStatsPages *stats;
    g_currentAnimationId = MOTI_GetCurrentAnimationId(g_playerMotion);
    state = ComputeNextRyoStateFromAnim(g_currentAnimationId);
    if (state == 1 || state == 2 || state == 3 || state == 5 || state == 6 || state == 7) {
        if (g_ryoIdleTurnInPlaceCounter < 9999)
            ++g_ryoIdleTurnInPlaceCounter;
        g_ryoIdleResetCounter = 0;
    } else {
        g_ryoIdleTurnInPlaceCounter = 0;
        if (g_ryoIdleResetCounter < 9999)
            ++g_ryoIdleResetCounter;
    }
    if (state == 4 || state == 8 || state == 10) {
        if (g_playerAnimationActiveFrames < 9999)
            ++g_playerAnimationActiveFrames;
    } else {
        g_playerAnimationActiveFrames = 0;
    }
    if (ShouldRun()) {
        input = navGetInput();
        stats = &(g_playerStats.pages);
        if (!(input->held & 0xfec6U) && !input->triggers[GetDefaultTriggerLayout() ? 1 : 0] &&
            (((int8_t)(input->leftStickX - 0x80)) < 0 ? -((int8_t)(input->leftStickX - 0x80)) : ((int8_t)(input->leftStickX - 0x80))) < 5 &&
            (((int8_t)(input->leftStickY - 0x80)) < 0 ? -((int8_t)(input->leftStickY - 0x80)) : ((int8_t)(input->leftStickY - 0x80))) < 5 &&
            stats->noInputFrameCount != 0xffffffffU)
            ++stats->noInputFrameCount;
        switch (state) {
        case 0:
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            if (stats->runAnimFrameCount != 0xffffffffU)
                ++stats->runAnimFrameCount;
            break;
        case 11:
            break;
        default:
            if (stats->nonNeutralNonRunAnimFrameCount != 0xffffffffU)
                ++stats->nonNeutralNonRunAnimFrameCount;
        }
        if (g_ryoCurrentAnimationState != 3) {
            g_areaIdleCountBlocked = 0;
        } else if ((input->held & 0x200U) || input->triggers[GetDefaultTriggerLayout() ? 1 : 0] ||
            (!(input->held & 0xf000U) && !input->triggers[GetDefaultTriggerLayout() ? 0 : 1])) {
            g_areaIdleCountBlocked = 1;
        } else if (state == 0 && !g_areaIdleCountBlocked && navGetCurrentState() != 2) {
            const int32_t index = g_areaIdleFrameCounterIndex;
            if (index >= 0 && index < 128 && stats->areaIdleFrameCountSlots[index] < 0xffff)
                ++stats->areaIdleFrameCountSlots[index];
        }
    }
    g_ryoCurrentAnimationState = state;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void UpdatePlayerAnimationState() {
    g_currentAnimationId = MOTI_GetCurrentAnimationId(g_playerMotion);
    g_ryoCurrentAnimationState = ComputeNextRyoStateFromAnim(g_currentAnimationId);
    if (g_ryoCurrentAnimationState == 1 || g_ryoCurrentAnimationState == 2 || g_ryoCurrentAnimationState == 3 || g_ryoCurrentAnimationState == 5 ||
        g_ryoCurrentAnimationState == 6 || g_ryoCurrentAnimationState == 7) {
        if (g_ryoIdleTurnInPlaceCounter < 9999)
            ++g_ryoIdleTurnInPlaceCounter;
        g_ryoIdleResetCounter = 0;
    } else {
        g_ryoIdleTurnInPlaceCounter = 0;
        if (g_ryoIdleResetCounter < 9999)
            ++g_ryoIdleResetCounter;
    }
    if (g_ryoCurrentAnimationState == 4 || g_ryoCurrentAnimationState == 8 || g_ryoCurrentAnimationState == 10) {
        if (g_playerAnimationActiveFrames < 9999)
            ++g_playerAnimationActiveFrames;
    } else {
        g_playerAnimationActiveFrames = 0;
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
int32_t GetPlayerAnimationState() {
    return g_ryoCurrentAnimationState;
}

int32_t ryoGetResolvedAnimationYaw() {
    return g_resolvedAnimationYaw;
}

#if SHENMUE_IS_S1
void ryoSetLocomotionTrackedNode(int32_t value) {
    g_locomotionTrackedNode = value;
}
#endif

#endif
