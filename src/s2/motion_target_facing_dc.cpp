#include "s2/motion_work_dc.hpp"
#include "s2/motion_ground_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <cstring>
#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/motion_rig.hpp"
#include "s2/model_image_component_dc.hpp"
#include "s2/motion_registry_dc.hpp"
#include "s2/ui_state_dc.hpp"
#include "s2/player_stats_dc.hpp"
#include "s2/motion_stream_dc.hpp"
#include "s2/motion_rig_data_dc.hpp"
#include "s2/model_dc.hpp"
#include "s2/model_transform_dc.hpp"
#include "s2/character_components_dc.hpp"
#include "s2/character_placement_dc.hpp"
#include "s2/npc_data_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/hand_dc.hpp"
#include "s2/hand_pose_dc.hpp"
#include "s2/hand_motion.hpp"
#include "platform/dc/matrix.hpp"
#include "platform/dc/sdk.hpp"
#include <cmath>
#endif

#define SHENMUE_MOTION_NULL 0
#define SHENMUE_MOTION_CONST_CAST(type, value) static_cast<type *>(value)
#include "shenmue.h"
#include "s2/character_pose_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include <cstdio>
#define SHENMUE_MOTION_DATA(name) name
#define SHENMUE_MOTION_NAME(value) shenmue::shen_name(value)
#include "s2/character_yaw_dc.hpp"
#include "s2/math.hpp"
#include "s2/event_matrix_dc.hpp"
#define SHENMUE_CHARACTER_POSE_NULL 0
#include "s2/motion_task_dc.hpp"
#include "s2/motion_snapshot_capture_dc.hpp"
#include "s2/motion_snapshot_control_dc.hpp"
#include "s2/event_character_dc.hpp"
#include "s2/character_dc.hpp"
#include "s2/scenario_character_query_dc.hpp"
#include "s2/character_draw_tasks_dc.hpp"
#include "s2/shadow_dc.hpp"
#include "s2/face_eye_control_dc.hpp"
#include "s2/player_ground_state_dc.hpp"
#include "s2/map_event_character_dc.hpp"
#include "s2/face_controller_dc.hpp"
#include "s2/event_character_model_dc.hpp"
#include "s2/map_region_dc.hpp"
#include "s2/door_state_dc.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/pak_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/world_render.hpp"
#include "s2/field_collision_dc.hpp"
#endif
#include "s2/player_model_dc.hpp"
#include "s2/character_model_dc.hpp"
#include "s2/camera_dc.hpp"
#include "s2/lighting_dc.hpp"
#include "s2/object_light_dc.hpp"
#include "s2/model_render_dc.hpp"
#include "s2/map_models_dc.hpp"
namespace shenmue {
namespace dc {
namespace sdk {
void SetMirroredModelDrawMode(std::int32_t enabled);
}
} // namespace dc
} // namespace shenmue
#include "s2/event_character_state_dc.hpp"
#include "s2/map_visibility_dc.hpp"
#include "s2/character_alpha_dc.hpp"
#include "s2/character_state_flags_dc.hpp"
#include "s2/reflector_board_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/character_transparency_dc.hpp"
#include "s2/pause.hpp"
#endif
#include "s2/pad_control_dc.hpp"
#include "s2/player_state_dc.hpp"
#include "s2/model_image_dc.hpp"
#include "s2/cloth_dc.hpp"
#include "s2/osage_dc.hpp"
#include "s2/motion_node_dc.hpp"
#include "s2/prop_dc.hpp"
#include "s2/motion_yaw_dc.hpp"
#if defined(SHENMUE_TARGET_S2_DC_EU)
#include "s2/frame_dc.hpp"
#endif
namespace shenmue {
namespace s2 {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t mtwkUpdateWithPosition(MotionWork *work, const Vector3 *position, std::uint32_t operation) {
    if (!work)
        return 0;
    work->copyFlags &= ~0x100000U;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    g_transitionWork->motionFlags &= ~0x40000U;
#else
    work->motionFlags &= ~0x40000U;
#endif
    std::uint32_t speedBits = operation & 0xff00U;
    std::uint32_t speed = speedBits >> 8;
    if (!speed)
        speed = 3;
    switch (operation & 0xffU) {
    case 0:
        work->locomotionMotionSet &= ~8U;
        work->locomotionMotionSet &= ~4U;
        if (!work->extraMotionSpeed)
            work->extraMotionSpeed = speed;
        break;
    case 1:
        work->locomotionMotionSet = (work->locomotionMotionSet & ~8U) | 4U;
        if (!work->extraMotionSpeed)
            work->extraMotionSpeed = speed;
        break;
    case 2:
        work->locomotionMotionSet |= 12U;
        if (!work->extraMotionSpeed)
            work->extraMotionSpeed = speed;
        break;
    case 4:
        work->extraMotionSpeed = speed;
        break;
    default:
        if (work->sequenceFlags & 0x8000000U) {
            switch (operation & 0xffU) {
            case 3:
                work->locomotionMotionSet |= 0x10U;
                return 1;
            case 5:
                work->locomotionMotionSet &= ~0x20U;
                work->locomotionMotionSet &= ~0x80U;
                work->locomotionMotionSet &= ~0x40U;
                work->locomotionMotionSet &= ~0x100U;
                return 1;
            case 6:
                work->locomotionMotionSet |= 0x60U;
                mtwkGetControllerTargetPosition(work, 3, work->leftControllerTarget);
                mtwkGetControllerTargetPosition(work, 4, work->rightControllerTarget);
                return 1;
            case 7:
                work->locomotionMotionSet |= 0x180U;
                mtwkGetControllerTargetPosition(work, 3, work->leftControllerTarget);
                mtwkGetControllerTargetPosition(work, 4, work->rightControllerTarget);
                return 1;
            case 8:
                work->locomotionMotionSet &= ~0x20U;
                work->locomotionMotionSet &= ~0x80U;
                return 1;
            case 9:
                work->locomotionMotionSet |= 0x20U;
                mtwkGetControllerTargetPosition(work, 3, work->leftControllerTarget);
                return 1;
            case 10:
                work->locomotionMotionSet |= 0x80U;
                mtwkGetControllerTargetPosition(work, 3, work->leftControllerTarget);
                return 1;
            case 11:
                work->locomotionMotionSet &= ~0x40U;
                work->locomotionMotionSet &= ~0x100U;
                return 1;
            case 12:
                work->locomotionMotionSet |= 0x40U;
                mtwkGetControllerTargetPosition(work, 4, work->rightControllerTarget);
                return 1;
            case 13:
                work->locomotionMotionSet |= 0x100U;
                mtwkGetControllerTargetPosition(work, 4, work->rightControllerTarget);
                return 1;
            }
        }
        return 0;
    }
    float scale;
    switch (work->extraMotionSpeed) {
    case 1:
        scale = 0.5f;
        break;
    case 2:
        scale = 0.75f;
        break;
    case 4:
        scale = 1.5f;
        break;
    case 5:
        scale = 2.0f;
        break;
    default:
        scale = 1.0f;
    }
    work->constraintStepLimit[2] = 0.061359234154224396f * scale;
    work->pelvisYawStep = static_cast<std::uint16_t>(384.0f * scale);
    work->extraBlendScale = 0.05f * scale;
    if ((operation & 0xffU) == 4)
        return 1;
    if (work->sequenceFlags & 0x10000000U) {
        work->locomotionMotionSet &= ~8U;
        work->locomotionMotionSet &= ~4U;
    }
    if (position) {
        if ((work->sequenceFlags & 0x8000000U) && work->transitionState != 1) {
            work->transitionState = 2;
        } else {
            work->sequenceFlags |= 0x8000000U;
            work->transitionState = 1;
        }
        work->lookAtTarget = *position;
        return 1;
    }
    if (!position) {
        if (work->sequenceFlags & 0x8000000U)
            work->transitionState = 3;
        else
            work->extraMotionSpeed = 0;
    }
    return 1;
}
#endif

namespace {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint8_t GetTargetFacingMotionClass(const MotionWork *work) {
    switch (work->rigBoneId) {
    case 0:
    case 1:
    case 2:
    case 13:
    case 14:
        return 2;
    case 3:
    case 4:
    case 5:
        return 4;
    case 15:
    default:
        return 1;
    case 6:
        return 3;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void PlayTargetFacingTurn(MotionWork *work, bool moving, std::int32_t left, std::int16_t yaw) {
    const std::int32_t absolute = static_cast<std::int32_t>(std::fabs(static_cast<float>(yaw)));
    std::int16_t remainder = static_cast<std::int16_t>(absolute);
    std::int32_t index;
    if (work->targetFacingFlags & 0x40U) {
        if (absolute > 0x6000) {
            index = 5;
            remainder = 0;
        } else if (absolute > 0x31c7) {
            index = 9;
            remainder = static_cast<std::int16_t>(remainder - 0x4000);
        } else {
            index = 7;
        }
        if (index != 7 && ((yaw < 0 && !left) || (yaw > 0 && left)))
            --index;
    } else {
        if (absolute > 0x6000) {
            index = 5;
            remainder = 0;
        } else if (absolute > 0x4000) {
            index = 3;
            remainder = static_cast<std::int16_t>(remainder - 0x4000);
        } else if (absolute > 0x2000) {
            index = 1;
            remainder = static_cast<std::int16_t>(remainder - 0x2000);
        } else {
            index = 6;
        }
        if (index <= 5 && ((yaw < 0 && !left) || (yaw > 0 && left)))
            --index;
    }
    if (yaw < 0)
        remainder = static_cast<std::int16_t>(-remainder);
    work->pelvisYawTarget = remainder;
    std::uint8_t motionClass = work->targetFacingMotionClass;
    if (!motionClass)
        motionClass = GetTargetFacingMotionClass(work);
    const std::uint8_t row = static_cast<std::uint8_t>(motionClass - 1);
    const std::uint16_t *motions;
    std::uint16_t motion;
    std::int32_t frames;
    if (moving) {
        motions = targetFacingMotions[row];
        motion = motions[index];
        frames = static_cast<std::int32_t>(GetMotionFrameCount(motion)) / 3;
    } else {
        motions = &targetFacingMotions[row][10];
        motion = motions[index];
        frames = static_cast<std::int32_t>(GetMotionFrameCount(motion)) / 4;
    }
    work->pelvisYawStep = 384;
    frames = static_cast<std::int32_t>(static_cast<float>(frames) + std::fabs(static_cast<float>(work->pelvisYawTarget - work->pelvisYawCurrent)) / 384.0f);
    mtwkRequestMotion(work, motion, Chest);
    mtwkRequestMotion(work, motion, Head);
    mtwkSetFrameTime(work, static_cast<std::uint32_t>(frames), Chest);
    mtwkSetFrameTime(work, static_cast<std::uint32_t>(frames), Head);
    if (left) {
        work->regionFlags[Chest] |= 0x20U;
        work->regionFlags[Head] |= 0x20U;
        mtwkRequestMotion(work, motion, LeftArm);
        mtwkSetFrameTime(work, static_cast<std::uint32_t>(frames), LeftArm);
        work->regionFlags[LeftArm] |= 0x20U;
    } else {
        mtwkRequestMotion(work, motion, RightArm);
        mtwkSetFrameTime(work, static_cast<std::uint32_t>(frames), RightArm);
    }
    mtwkSetRequestedRootMode(work, 3);
    work->chestRotationOverrideBlendTime = 1.0f / static_cast<float>(frames);
}
#endif


} // namespace

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void UpdateTargetFacingTransition(MotionWork *work) {
    Vector3 position;
    Vector3 direction;
    Vector3i rotation;
    float distance;
    const std::int32_t state = work->targetFacingState;
#if SHENMUE_S2_GCC295 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (state < 1 || state > 7)
        return;
#endif
    switch (state) {
    case 1:
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        GetCharacterWorldRotation(g_transitionCharacter, &rotation);
        direction.x = work->targetFacingPosition.x - position.x;
        direction.y = 0.0f;
        direction.z = work->targetFacingPosition.z - position.z;
        Vector3::CalcMagnitude(direction);
        work->targetFacingYaw = dc::sdk::ArcTan2Fixed(-direction.x, -direction.z);
        if (work->targetFacingFlags & 1U) {
            mtwkCopyTransition(work, 0, work->targetFacingYaw, 0, 2);
            mtwkCopyTransition(work, 0, 0, 2, 0);
            work->targetFacingYawDelta = 0;
        } else if (work->sequenceFlags & 0x4000000U) {
            mtwkCopyTransition(work, 0, rotation.y, 0, 2);
        }
        work->targetFacingState = 2;
        return;
    case 2:
        if ((work->sequenceFlags & 0x4000000U) && ((work->entityYaw - work->targetFacingYaw) & 0x7fff) > 0x71b)
            return;
        work->targetFacingState = 3;
    case 3:
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        GetCharacterWorldRotation(g_transitionCharacter, &rotation);
        direction.x = work->targetFacingPosition.x - position.x;
        direction.y = 0.0f;
        direction.z = work->targetFacingPosition.z - position.z;
        distance = Vector3::CalcMagnitude(direction);
        work->targetFacingYaw = dc::sdk::ArcTan2Fixed(-direction.x, -direction.z);
        work->targetFacingYawDelta = work->targetFacingYaw - static_cast<std::int16_t>(rotation.y);
        if (!(work->targetFacingFlags & 2U)) {
            if ((work->targetFacingYawDelta > 0 && distance > 1.0f) || (work->targetFacingYawDelta <= 0 && !(distance > 1.0f)))
                work->targetFacingFlags |= 4U;
            else
                work->targetFacingFlags &= ~4U;
        }
        if (distance > 40.0f)
            work->targetFacingFlags |= 0x40U;
        else
            work->targetFacingFlags &= ~0x40U;
        if ((work->targetFacingFlags & 8U) &&
            ((*reinterpret_cast<const std::uint32_t *>(&work->targetFacingState) & 0x140000U) == 0x100000U ||
                (*reinterpret_cast<const std::uint32_t *>(&work->targetFacingState) & 0x140000U) == 0x40000U))
            work->targetFacingFlags |= 0x20U;
        PlayTargetFacingTurn(work, true, work->targetFacingFlags & 4U, work->targetFacingYawDelta);
        work->targetFacingState = 4;
        return;
    case 4:
        work->chestClock.playbackSpeed = 1.0f;
        work->headClock.playbackSpeed = 1.0f;
        if (work->targetFacingFlags & 4U)
            work->leftArmClock.playbackSpeed = 1.0f;
        else
            work->rightArmClock.playbackSpeed = 1.0f;
        return;
    case 5:
        PlayTargetFacingTurn(work, false, work->targetFacingFlags & 4U, work->targetFacingYawDelta);
        work->pelvisYawTarget = 0;
        work->targetFacingState = 6;
        return;
    case 6: {
        work->chestClock.playbackSpeed = 1.0f;
        work->headClock.playbackSpeed = 1.0f;
        if (work->targetFacingFlags & 4U)
            work->leftArmClock.playbackSpeed = 1.0f;
        else
            work->rightArmClock.playbackSpeed = 1.0f;
        const float frame = mtwkGetFrame(work, Chest);
        const float count = static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(work->currentMotionId[Chest])));
        if (frame > count * 0.5f) {
            mtwkRequestRegionDetach(work, Head);
            mtwkRequestRegionDetach(work, Chest);
            const std::uint32_t frames = static_cast<std::uint32_t>(count - frame);
            mtwkSetFrameTime(work, frames, Chest);
            mtwkSetFrameTime(work, frames, Head);
            if (work->targetFacingFlags & 0x20U) {
                mtwkRequestRegionDetach(work, LeftArm);
                mtwkRequestRegionDetach(work, RightArm);
                mtwkSetFrameTime(work, frames, LeftArm);
                mtwkSetFrameTime(work, frames, RightArm);
            } else if (work->targetFacingFlags & 4U) {
                mtwkRequestRegionDetach(work, LeftArm);
                mtwkSetFrameTime(work, static_cast<std::uint32_t>(count - frame), LeftArm);
            } else {
                mtwkRequestRegionDetach(work, RightArm);
                mtwkSetFrameTime(work, static_cast<std::uint32_t>(count - frame), RightArm);
            }
            work->chestRotationOverrideBlendTime = 1.0f / (count - frame);
            work->targetFacingState = 7;
        }
        return;
    }
    case 7:
        if (!(work->regionFlags[Chest] & 0x800U)) {
            work->chestClock.playbackSpeed = work->lowerBodyClock.playbackSpeed;
            work->headClock.playbackSpeed = work->lowerBodyClock.playbackSpeed;
            if (work->targetFacingFlags & 0x20U) {
                work->leftArmClock.playbackSpeed = work->lowerBodyClock.playbackSpeed;
                work->rightArmClock.playbackSpeed = work->lowerBodyClock.playbackSpeed;
            } else if (work->targetFacingFlags & 4U) {
                work->leftArmClock.playbackSpeed = work->lowerBodyClock.playbackSpeed;
            } else {
                work->rightArmClock.playbackSpeed = work->lowerBodyClock.playbackSpeed;
            }
            work->targetFacingFlags &= ~1U;
            work->targetFacingState = 0;
            work->sequenceFlags &= ~0x10000000U;
        }
        return;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool mtwkRequestTargetFacing(MotionWork *work, const Vector3 *target, std::uint32_t flags) {
    if (!work || work->useMatrixOverrides)
        return false;
    if (target) {
        if ((work->sequenceFlags & 0x10000000U) && work->targetFacingState > 3) {
            if (work->targetFacingState == 4)
                PlayTargetFacingTurn(work, false, work->targetFacingFlags & 4U, work->targetFacingYawDelta);
            work->targetFacingFlags |= 8U;
            if (work->targetFacingFlags & 4U)
                work->targetFacingFlags |= 0x10U;
            else
                work->targetFacingFlags &= ~0x10U;
        }
        if (flags & 1U)
            work->targetFacingFlags |= 1U;
        else
            work->targetFacingFlags &= ~1U;
        if (flags & 6U) {
            work->targetFacingFlags |= 2U;
            if (flags & 2U)
                work->targetFacingFlags |= 4U;
            else
                work->targetFacingFlags &= ~4U;
        } else {
            work->targetFacingFlags &= ~2U;
        }
        work->targetFacingMotionClass = static_cast<std::uint8_t>(static_cast<std::int32_t>(flags) >> 16);
        work->targetFacingPosition = *target;
        work->targetFacingState = 1;
        work->sequenceFlags |= 0x10000000U;
        return true;
    }
    if ((work->sequenceFlags & 0x10000000U) && work->targetFacingState != 7 && work->targetFacingState != 6)
        work->targetFacingState = 5;
    return true;
}
#endif

} // namespace s2
} // namespace shenmue

#endif
