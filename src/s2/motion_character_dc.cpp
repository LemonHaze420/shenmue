#include "s2/motion_work_dc.hpp"
#include "s2/motion_ground_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <cstring>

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
#include "platform/dc/am2_vector.hpp"
#include "platform/dc/matrix.hpp"
#include "platform/dc/sdk.hpp"
#include "common/native_sqrt.hpp"
#include <cmath>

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
#include "s2/face_eye_control_dc.hpp"
#include "s2/player_ground_state_dc.hpp"
#include "s2/map_event_character_dc.hpp"
#include "s2/face_controller_dc.hpp"
#include "s2/event_character_model_dc.hpp"
#include "s2/map_region_dc.hpp"
#include "s2/door_state_dc.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/pak_dc.hpp"
#include "s2/world_render.hpp"
#include "s2/field_collision_dc.hpp"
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
#include "s2/character_transparency_dc.hpp"
#include "s2/pause.hpp"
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

namespace {

enum MotionRegionFlag {
    MRF_Unknown01 = 0x1U,
    MRF_Unknown02 = 0x2U,
    MRF_Loop = 0x4U,
    MRF_ExcludeEndFrame = 0x8U,
    MRF_Transition = 0x10U,
    MRF_LeadFoot = 0x20U,
    MRF_Mirrored = 0x40U,
    MRF_Reinitialize = 0x80U,
    MRF_Independent = 0x100U,
    MRF_FollowLowerBody = 0x200U,
    MRF_ReturnToLowerBody = 0x400U,
    MRF_BlendToLowerBody = 0x800U,
    MRF_Unknown1000 = 0x1000U,
};

enum MotionCopyFlag {
    MCF_Unknown01 = 0x1U,
    MCF_Unknown02 = 0x2U,
    MCF_LeadFoot = 0x4U,
    MCF_SampledLeadFoot = 0x8U,
    MCF_Persistent = 0x20U,
    MCF_Unknown80 = 0x80U,
    MCF_LookPending = 0x100U,
    MCF_Running = 0x200U,
    MCF_ExtraStepRequested = 0x400U,
    MCF_ExtraStepComplete = 0x800U,
    MCF_Unknown1000 = 0x1000U,
    MCF_Unknown2000 = 0x2000U,
    MCF_Unknown4000 = 0x4000U,
    MCF_AlternateLocomotion = 0x8000U,
    MCF_Unknown10000 = 0x10000U,
    MCF_Unknown20000 = 0x20000U,
    MCF_Unknown40000 = 0x40000U,
    MCF_Unknown80000 = 0x80000U,
    MCF_LookSuppressed = 0x100000U,
    MCF_TurnStepPending = 0x200000U,
    MCF_Unknown400000 = 0x400000U,
};

std::int32_t MotionRootSignedWord(std::uint32_t bits);

Vector3i CopyGetRotation(const Character *character);

} // namespace
void InitializeMotionRig(IKRig *rig, MotionOverrideRig *overrides, std::uint32_t rigType);

float mtwkGetSpeed(const MotionWork *work, MotionRegion region);

void mtwkSetEntityRotation(MotionWork *work, const Vector3i *rotation);

void MotionWorkUpdate(Character *character, void *payload);

void MotFileManageTaskEntry_Callback(void *);

void WriteMotionSnapshotData(MotionSnapshot *snapshot, Character *character, MotionWork *work);

bool charIsMotionworkEnabled(Character *character);

void mtwkSetActive(MotionWork *work);

bool charIsMotionworkCulled(Character *character);

void BindMotionControllerMatricesToModelNodes(MotionWork *work, MT7Node *model);

const Matrix4x4 *mtwkGetBoneTransform(const MotionWork *work, std::int32_t boneIndex);

const Matrix4x4 *mtwkGetBoneTransform(const Character *character, std::int32_t boneIndex);

bool mtwkGetBoneTargetPosition(const MotionWork *work, std::int32_t selector, Vector3 *position);

bool mtwkGetControllerTargetPosition(const MotionWork *work, std::uint32_t controller, Vector3 &position);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t mtwkGetClipMode(const MotionWork *work);
void mtwkSetClipMode(MotionWork *work, std::int32_t mode);
#endif

bool mtwkSetRequestedRootMode(MotionWork *work, std::uint32_t mode);

bool mtwkSetFrameTime(MotionWork *work, std::uint32_t frames, MotionRegion region);

std::uint32_t mtwkSetProjectionAngle(MotionWork *work, std::int32_t angle, std::int32_t slot);

bool SampleNativeMotionRoot(std::uint16_t animation, std::int32_t boneId, float frame, Vector3 *output);

std::int32_t charGetMotionRigType(const Character *character);

std::int32_t UpdateMotionTransitionControllers(Character *character);

namespace {

struct CopyMotionContext {
    Character &character;
    MotionWork &work;
    bool hadMotion;
    CopyMotionContext(Character &c, MotionWork &w, bool h) : character(c), work(w), hadMotion(h) {
    }

    MotionWork &state() {
        return work;
    }
    Vector3 position() const {
        Vector3 value;
        GetCharacterWorldPosition(&character, &value);
        return value;
    }
    std::int16_t yaw() const {
        return static_cast<std::int16_t>(CopyGetRotation(&character).y);
    }
};

} // namespace
void TransformPointByCharacterNode(const CharacterNode *node, Vector3 *position);

void InverseTransformPointByCharacterNode(const CharacterNode *node, Vector3 *position);

void Matrix4x4_PushMatrixAndTranslate(const MotionHeadRig &head, Matrix4x4 *output);

void mtwkGetRegionClocks(MotionWork *work, MotionRegionClock **lower, MotionRegionClock **chest, MotionRegionClock **head, MotionRegionClock **rightArm,
    MotionRegionClock **leftArm);

std::uint32_t mtwkSetRegionFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation, MotionRegion region);

void Matrix4x4_PushMatrixAndTranslate(const MotionHeadRig &head, Matrix4x4 *output);

std::uint32_t GetDefaultMotionTableIndex(std::uint32_t rig);

void mtwkGetRegionClocks(MotionWork *work, MotionRegionClock **lower, MotionRegionClock **chest, MotionRegionClock **head, MotionRegionClock **rightArm,
    MotionRegionClock **leftArm);

std::uint32_t mtwkSetRegionFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation, MotionRegion region);

void SetCharacterWorldPosition(Character *character, const Vector3 *position);

void *AllocateModelComponent(Character *character, shen_name token, std::uint32_t payloadSize, void (*update)(Character *, void *));

void *charFindComp(const Character *character, shen_name token);

void SetModelComponentCleanup(Character *character, shen_name token, void (*cleanup)(Character *, void *));

void GetCharacterWorldRotation(const Character *character, Vector3i *rotation);

void charaSetWorldRot(Character *character, const Vector3i &rotation);

CharacterNode *GetCharacterNode(Character *character);

void AssignCharacterChildSpacePosition(Character *character, const Vector3 *delta);

void AddCharacterChildSpacePosition(Character *character, const Vector3 *delta);

void EV_SetCharDisplay(Character *character, CharaVisibilityMode mode, std::int32_t enabled);

void (*charaAssignCoreCallback(Character *character, void (*callback)(Character *)))(Character *);

CharacterUpdateCallback imgmAssignUpdateCallback(Character *character, CharacterUpdateCallback callback);

float GetCharacterDisplayRadius(const Character *character);

std::uint32_t GetDefaultMotionTableIndex(std::uint32_t rig);

void mtwkGetRegionClocks(MotionWork *work, MotionRegionClock **lower, MotionRegionClock **chest, MotionRegionClock **head, MotionRegionClock **rightArm,
    MotionRegionClock **leftArm);

std::uint32_t mtwkSetRegionFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation, MotionRegion region);

void TransformPointByCharacterNode(const CharacterNode *node, Vector3 *position);

std::uint32_t GetDefaultMotionTableIndex(std::uint32_t rig);

void mtwkGetRegionClocks(MotionWork *work, MotionRegionClock **lower, MotionRegionClock **chest, MotionRegionClock **head, MotionRegionClock **rightArm,
    MotionRegionClock **leftArm);

void Matrix4x4_PushMatrixAndTranslate(const MotionHeadRig &head, Matrix4x4 *output);

#include "s2/motion_rig_constants_dc.inc"

extern MotionRigConstantTables g_motionConstData;

extern std::int32_t g_mtwkCurrentIsRyo;

struct MotionCopyState {
    std::uint8_t copyOperationState, copyPhase, transitionSubstate, transitionClass;
    std::uint8_t copyDelayFrames, copyScaleCountdown, copyStepsRemaining, copyStepState;
    std::uint8_t copyRegionSelector, transitionVariant;
    std::uint16_t retainedCopyState;
    std::int16_t copyTravelYaw;
    std::uint16_t transitionStartFrame, transitionEndFrame;
    std::int16_t copySplineFrame;
    std::int16_t copySplineStatus;
    std::uint16_t transitionFrameTime;
    std::uint32_t copyFlags;
    float copyLayerStartFrame, motionScale, insideRectangleScale, copyExtraStepDistance;
    Vector3 copySourcePosition, copyDestinationPosition, copySplinePoints[5], copySplinePosition;
    std::uint16_t defaultAnimations[6];
};

extern Character *g_transitionCharacter;

extern MotionWork *g_transitionWork;

namespace {

#define SHENMUE_COPY_TYPED (*reinterpret_cast<MotionCopyState *>(g_copyTransitionState))

#define SHENMUE_COPY_STATE (*reinterpret_cast<MotionWork *>(g_copyTransitionState - offsetof(MotionWork, copyOperationState)))

struct MotionCopyAnimationView {
    std::byte retained[offsetof(MotionWork, defaultAnimations) - offsetof(MotionWork, copyOperationState)];
    std::uint16_t animations[6];
};

#define SHENMUE_COPY_ANIMATION(index) (reinterpret_cast<MotionCopyAnimationView *>(g_copyTransitionState)->animations[index])

#define SHENMUE_COPY_VECTOR(field)                                                                                                                             \
    (*reinterpret_cast<Vector3 *>(g_copyTransitionState + (offsetof(MotionWork, field) - offsetof(MotionWork, copyOperationState))))

#define SHENMUE_COPY_FIELD(type, field)                                                                                                                        \
    (reinterpret_cast<type *>(g_copyTransitionState)[(offsetof(MotionWork, field) - offsetof(MotionWork, copyOperationState)) / sizeof(type)])

} // namespace
std::int32_t mtwkEvaluateMotionFrame(MotionWork *work);

void figpToggleMotionworkFlag(Character *character, MotionWork *work);

void AddCharacterChildSpacePosition(Character *character, const Vector3 *position);

std::int32_t PlayFootstepForNode(std::uint32_t flags, Character *character);

extern std::int32_t g_motionUseOverride;

extern std::uint32_t g_motionRigError;

namespace {

#include "s2/motion_entity_rigs.inc"

} // namespace
#define SHENMUE_MOTION_ROOT_SIGNED_WORD MotionRootSignedWord

extern std::int32_t g_motionUseEnvironment;

void *charFindComp(const Character *character, shen_name token);

extern std::int32_t g_motionDrawOverridesEnabled;

void GetCharacterLocalPosition(const Character *character, Vector3 *position);

const std::byte *mtwkFindHandPoseEvent(const MotionWork *work, std::int32_t occurrence);

std::uint32_t *AllocateStaticMotionFileData(std::uint32_t size);

void InitializeMotionRuntime(MotionWork *work, std::uint32_t rigType);

void ReleaseMotionRuntime(MotionWork *work);

void MotionWorkReleaseNullsub(MotionWork *);

std::uint32_t mtwkApplyTransforms(const Matrix4x4 *matrix);

void mtwkGetArmHandPoseChanges(MotionWork *work, std::int32_t *shapes, std::int32_t *frames);

void InitializeMotionRig(IKRig *rig, MotionOverrideRig *overrides, std::uint32_t rigType);

float mtwkGetFrame(const MotionWork *work, MotionRegion region);

float mtwkGetSpeed(const MotionWork *work, MotionRegion region);

void mtwkGetRootPosition(const MotionWork *work, Vector3 *position);

void mtwkUpdateRootDeltaVector(const MotionWork *work, Vector3 *delta);

void mtwkSetRootPosition(MotionWork *work, const Vector3 *position);

std::int32_t mtwkGetEntityYaw(const MotionWork *work);

struct MotionFootstepAttribute {
    std::uint32_t primary, secondary;
};

void mtwkSetEntityRotation(MotionWork *work, const Vector3i *rotation);

std::uint32_t mtwkSetExtraFlag(MotionWork *work, std::uint32_t flag, std::int32_t operation);

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void UpdateMotionFootstepAttributes(Character *character);
#endif

namespace {

std::int32_t MotionRootSignedWord(std::uint32_t bits);

} // namespace
void BindMotionControllerMatricesToModelNodes(MotionWork *work, MT7Node *model);

bool SampleNativeMotionRootAndRotation(std::uint16_t animation, std::int32_t boneId, float frame, Vector3 *position, Vector3i *rotation);

const Matrix4x4 *mtwkGetBoneTransform(const MotionWork *work, std::int32_t boneIndex);

const Matrix4x4 *mtwkGetBoneTransform(const Character *character, std::int32_t boneIndex);

bool mtwkGetBonePosition(MotionWork *work, MotionBoneId bone, Vector3 *position);

bool mtwkGetBoneTargetPosition(const MotionWork *work, std::int32_t selector, Vector3 *position);

bool mtwkGetControllerTargetPosition(const MotionWork *work, std::uint32_t controller, Vector3 &position);

bool mtwkSetBoneTarget(MotionWork *work, std::int32_t selector, const Vector3 *position);

bool mtwkLatchBoneTarget(MotionWork *work, std::int32_t selector, const Vector3 *position);

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool mtwkAssignTargetCallback(MotionWork *work, MotionTargetCallback callback, std::int32_t selector);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool mtwkAssignTargetParameter(MotionWork *work, void *parameter, std::int32_t selector);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
MotionTargetCallback mtwkGetTargetCallback(const MotionWork *work, std::int32_t selector);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void *mtwkGetTargetParameter(const MotionWork *work, std::int32_t selector);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM

bool mtwkAssignTargetCallback(MotionWork *work, MotionTargetCallback callback, std::int32_t selector);

bool mtwkAssignTargetParameter(MotionWork *work, void *parameter, std::int32_t selector);

MotionTargetCallback mtwkGetTargetCallback(const MotionWork *work, std::int32_t selector);

void *mtwkGetTargetParameter(const MotionWork *work, std::int32_t selector);
#endif

std::int32_t mtwkGetBonePairHeading(MotionWork *work, MotionBoneId first, MotionBoneId second);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t mtwkGetClipMode(const MotionWork *work);

void mtwkSetClipMode(MotionWork *work, std::int32_t mode);
#endif

std::uint32_t mtwkGetTrackedRootMode(const MotionWork *work);

bool mtwkSetRequestedRootMode(MotionWork *work, std::uint32_t mode);

float mtwkGetTransitionFramesRemaining(const MotionWork *work, MotionRegion region);

bool mtwkSetFrameTime(MotionWork *work, std::uint32_t frames, MotionRegion region);

std::uint32_t mtwkSetProjectionAngle(MotionWork *work, std::int32_t angle, std::int32_t slot);

bool SampleNativeMotionRoot(std::uint16_t animation, std::int32_t boneId, float frame, Vector3 *output);

namespace {

Vector3i CopyGetRotation(const Character *character);

} // namespace
std::int32_t UpdateMotionTransitionControllers(Character *character);

// @verified - d
void Queue_mot_Callback_MotFileManageTaskEntry(std::uint8_t nextFunctionIndex) {
    const std::int8_t parameter = static_cast<std::int8_t>(nextFunctionIndex);
    HLib::EnqueueTaskWithParameter(MotFileManageTaskEntry_Callback, parameter, 2, 4, TASK_MOTF);
}

// @verified - d
void MotFileManageTaskEntry_Callback(void *) {
    ClearRetiredMotionRanges();
}

// @verified - d
void mtwkCreateForChara(Character *character, std::int32_t) {
    MotionWork *const work = static_cast<MotionWork *>(AllocateModelComponent(character, CHARACTER_MOTION, sizeof(MotionWork), MotionWorkUpdate));
    charaAssignCoreCallback(character, mtwkDrawCharacterCore);
    imgmAssignUpdateCallback(character, mtUpdateTransparencyCallback);
    mtwkAssignDrawCallback(character, DrawShenmueEntity);
    SetModelComponentCleanup(character, CHARACTER_MOTION, MotionWorkCleanup);
    std::memset(work, 0, sizeof(*work));
    work->executionFlags = 0;
    if (charGetMotionRigType(character) == 16) {
        work->overrides = reinterpret_cast<MotionOverrideRig *>(AllocateMotionFileData(sizeof(MotionOverrideRig)));
        std::memset(work->overrides, 0, sizeof(MotionOverrideRig));
    } else {
        work->overrides = SHENMUE_MOTION_NULL;
    }
    InitializeMotionRuntime(work, static_cast<std::uint32_t>(charGetMotionRigType(character)));
    work->transformSource = SHENMUE_MOTION_NULL;
    work->transformSourceIndex = 0;
    Vector3i rotation;
    GetCharacterWorldRotation(character, &rotation);
    mtwkSetEntityRotation(work, &rotation);
}

void charReleaseMotionWork(Character *character) {
    MotionWorkReleaseNullsub(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)));
}

// @verified - d
void MotionWorkCleanup(Character *, void *payload) {
    ReleaseMotionRuntime(static_cast<MotionWork *>(payload));
}

// @verified - d
void MotionWorkUpdate(Character *character, void *payload) {
    MotionWork *work;
    Vector3 position;
    Vector3 transformed;
    Vector3i rotation;
    std::int32_t shapes[2], frames[2];
    work = static_cast<MotionWork *>(payload);
#if defined(SHENMUE_TARGET_S2_DC_EU)
    if (g_renderCallbackState) {
#endif
    if (work->drawOverrideData || charIsMotionworkCulled(character))
        return;
    mtwkSetActive(work);
    scenGetCharaName(SHENMUE_MOTION_CONST_CAST(MapControlData, HLib::GetTaskParameter(g_mapControlTask))->scenarioTask, character);
    if (character == SHENMUE_MOTION_CONST_CAST(MapControlData, HLib::GetTaskParameter(g_mapControlTask))->ryo)
        g_mtwkCurrentIsRyo = 1;
    else
        g_mtwkCurrentIsRyo = 0;
    mtwkClearSearchHandRequests(work);
    UpdateMotionTransitionControllers(character);
    GetCharacterWorldPosition(character, &position);
    mtwkSetRootPosition(work, &position);
    GetCharacterWorldRotation(character, &rotation);
    mtwkSetEntityRotation(work, &rotation);
    if (work->transformSource) {
        CopyCharacterSourceTransform(work->transformSource, static_cast<std::uint32_t>(work->transformSourceIndex), &work->overrideViewSpaceTransform);
        matrix_stack::Matrix4x4_Push();
        matrix_stack::LoadMatrix(&work->overrideViewSpaceTransform);
        Matrix4x4::preTranslate(work->transformOffsetPosition.x, work->transformOffsetPosition.y, work->transformOffsetPosition.z);
        Matrix4x4::SetViewMatrixFromEuler(work->transformOffsetRotation.x, work->transformOffsetRotation.y, work->transformOffsetRotation.z);
        matrix_stack::GetMatrix(&work->overrideViewSpaceTransform);
        PopCurrentMatrix(1);
    }
    if (character->model) {
        work->depthScale = GetCharacterDisplayRadius(character);
        EV_SetCharDisplay(character, CVM_MotionworkDisplayCheck, mtwkEvaluateMotionFrame(work));
    } else {
        EV_SetCharDisplay(character, CVM_MotionworkDisplayCheck, 0);
    }
    figpToggleMotionworkFlag(character, work);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    UpdateMotionFootstepAttributes(character);
#endif
    if (charIsMotionworkEnabled(character)) {
        mtwkUpdateRootDeltaVector(work, &position);
        AddCharacterChildSpacePosition(character, &position);
    }
    if (work->pendingFootstepCue) {
        work->pendingFootstepCue = (work->pendingFootstepCue & 0x87ffffU) | ((work->materialFlags & 0x7fU) << 24U) |
            (static_cast<std::uint32_t>(work->environmentFlags & 0xf0U) << 15U);
        if (work->materialFlags & 0x80U)
            PlayFootstepForNode(work->pendingFootstepCue, character);
        else
            PlayFootstepForNode(work->pendingFootstepCue, SHENMUE_MOTION_NULL);
    }
    std::uint8_t occurrence = 1;
    const std::int8_t *command;
    while ((command = reinterpret_cast<const std::int8_t *>(mtwkFindHandPoseEvent(work, occurrence++)))) {
        std::int32_t side;
        if (work->regionFlags[0] & 0x40U)
            side = command[3];
        else
            side = 1 - command[3];
        hmdlSetPoseFor(character, side, motionAuxiliaryHandPoses[static_cast<std::uint8_t>(command[4])][side], command[6] + command[7] * 256);
    }
    mtwkGetArmHandPoseChanges(work, shapes, frames);
    for (std::int32_t side = 0; side < 2; ++side) {
        if (shapes[side] != -1) {
            frames[side] = frames[side] < 0 ? 3 : frames[side];
            hmdlSetPoseFor(character, side, motionArmHandPoses[shapes[side]][side], frames[side]);
        }
    }
    BindMotionControllerMatricesToModelNodes(work, character->model);
    mtwkGetRootPosition(work, &position);
    Matrix4x4::TransformPoint(position, transformed);
    do {
        float *view = &character->viewPosition.x;
        const float *source = &transformed.x;
        *view++ = *source++;
        *view++ = *source++;
        *view = *source;
    } while (0);
    const float distance = Vector3::CalcMagnitude(transformed);
    if (0.0000099999997f > distance)
        character->drawDistance = 0.0f;
    else
        character->drawDistance = distance;
    GetSearchHandWristAngles(*work, g_characterHandWristAngles);
    mtwkSetActive(SHENMUE_MOTION_NULL);
#if defined(SHENMUE_TARGET_S2_DC_EU)
    } else if (!IsMotionAnimationValid(work->currentMotionId[0]))
        work->regionFlags[0] |= 0x80U;
#endif
}

void mtwkDrawCharacterCore(Character *character) {
#if SHENMUE_TARGET_S2_DC_EU
    if (!g_renderCallbackState)
        return;
#endif
    MotionWork *work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    IKRig &rig = reinterpret_cast<MotionWorkBindings *>(work)->rig;
    g_characterSkinBoneSources[0] = &rig.chest.upperChestWorld;
    g_characterSkinBoneSources[1] = &rig.rightArm.shoulderWorld;
    g_characterSkinBoneSources[2] = &rig.rightArm.upperArmWorld;
    g_characterSkinBoneSources[3] = &rig.leftArm.shoulderWorld;
    g_characterSkinBoneSources[4] = &rig.leftArm.upperArmWorld;
    g_characterSkinBoneSources[5] = &rig.rightArm.wristWorld;
    g_characterSkinBoneSources[6] = &rig.leftArm.wristWorld;
    Vector3 root;
    Vector3 position;
    Vector3i rotation;
    if (g_motionDrawOverridesEnabled) {
        mtwkGetBonePosition(work, static_cast<MotionBoneId>(0), &root);
        Matrix4x4::TransformPoint(root, root);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        const float distance = Vector3::CalcMagnitude(root);
#else
        const float distance = am2SquaredMagnitude(&root);
#endif
        if (g_motionVertexLinkDistance > distance && 0.0f > root.z)
            g_characterVertexBlendEnabled = 1;
        else
            g_characterVertexBlendEnabled = 0;
    }
    g_motionDrawOverrideFlags = mtwkGetCustomOverrideFlags(work);
    MT7Node *const model = character->model;
    if (model) {
        const CharacterUpdateCallback callback = GetMotionCallback(character);
        do {
            PrepareClothForDraw(character);
        } while (0);
        UpdateClothNodeTree(model);
        UpdateCharacterOsage(model, character);
        if (IsCharacterMirroredForDraw(character)) {
            if (g_loadingFlag)
                BindMotionControllerMatricesToModelNodes(work, model);
            callback(model, character->alpha);
            DrawMotionParts(character, work);
            mtwkBindMirroredControllerMatricesToModelNodes(work, model);
            work->sequenceFlags &= ~MSF_ModelMatricesBound;
            dc::sdk::SetMirroredModelDrawMode(1);
            callback(model, 1.0f);
            dc::sdk::SetMirroredModelDrawMode(0);
            BindMotionControllerMatricesToModelNodes(work, model);
        } else {
            work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
            if (work->drawOverrideData) {
                GetCharacterWorldPosition(character, &position);
                GetCharacterWorldRotation(character, &rotation);
                matrix_stack::Matrix4x4_Push();
                Matrix4x4::preTranslate(position.x, position.y, position.z);
                Matrix4x4::SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
                const float alpha = character->alpha;
                DrawCharacterMatrixFrames(model, alpha, reinterpret_cast<const Matrix4x4 *>(work->drawOverrideData));
                PopCurrentMatrix(1);
            } else {
                callback(model, character->alpha);
                DrawMotionParts(character, work);
            }
        }
    }
    if (g_motionDrawOverridesEnabled)
        g_characterVertexBlendEnabled = 1;
    g_motionDrawOverrideFlags = 0;
}

// @verified - d
void DrawMotionParts(Character *character, MotionWork *work) {
    const std::uint16_t *track;
    std::int32_t region, entry, count, window;
    const MotionPropDescriptor *descriptor;
    std::uint16_t bone;
    const std::uint16_t *windows;
    float time, alpha;
    const Matrix4x4 *matrix;
    MT7Node *model;
    const float opacity = character->alpha;
    for (region = 0; region < 5; ++region) {
        if (work->regionFlags[region] & 0x40U)
            continue;
        if (work->regionTrack[region]) {
            track = work->regionTrack[region];
            count = track[0];
            for (entry = 0; entry < count; ++entry) {
                descriptor = reinterpret_cast<const MotionPropDescriptor *>(reinterpret_cast<const std::byte *>(track) + track[entry + 1]);
                if ((descriptor->bone & 0xffU) == 44)
                    continue;
                bone = descriptor->bone;
                if (static_cast<std::uint16_t>(region) != (bone >> 8))
                    continue;
                windows = reinterpret_cast<const std::uint16_t *>(descriptor + 1);
                for (window = 0; window < static_cast<std::int32_t>(descriptor->windowCount) - 1; ++window) {
                    if (!(windows[window] & 0x8000U))
                        continue;
                    if (work->regionFlags[region] & 0x10U) {
                        alpha = mtwkGetFrame(work, static_cast<MotionRegion>(region)) / static_cast<float>(work->blendTotalFrames[region]);
                        time = 0.0f > work->layerSampleFrame[region] ? 0.0f : work->layerSampleFrame[region];
                    } else {
                        time = mtwkGetFrame(work, static_cast<MotionRegion>(region));
                        alpha = 1.0f;
                    }
                    if (window && static_cast<float>(windows[window] & 0x7fffU) > time)
                        break;
                    if (time > static_cast<float>(windows[window + 1] & 0x7fffU))
                        continue;
                    matrix = mtwkGetBoneTransform(work, bone & 0xffU);
                    model = FindMotionProp(descriptor->prop, -1);
                    if (!matrix || !model)
                        continue;
                    matrix_stack::Matrix4x4_Push(0);
                    Matrix4x4::MultiplyWithPrePassMatrix(matrix);
                    model->position.x = motion_detail::F16ToF32(static_cast<std::int16_t>(descriptor->position[0]));
                    model->position.y = motion_detail::F16ToF32(static_cast<std::int16_t>(descriptor->position[1]));
                    model->position.z = motion_detail::F16ToF32(static_cast<std::int16_t>(descriptor->position[2]));
                    model->rotation.x = descriptor->rotation[0];
                    model->rotation.y = descriptor->rotation[1];
                    model->rotation.z = descriptor->rotation[2];
                    charaPrepareNodesForDraw(model, opacity * alpha);
                    PopCurrentMatrix(1);
                }
            }
        }
        if (work->previousRegionTrack[region] && (work->regionFlags[region] & 0x10U)) {
            track = work->previousRegionTrack[region];
            count = track[0];
            for (entry = 0; entry < count; ++entry) {
                descriptor = reinterpret_cast<const MotionPropDescriptor *>(reinterpret_cast<const std::byte *>(track) + track[entry + 1]);
                if ((descriptor->bone & 0xffU) == 44)
                    continue;
                bone = descriptor->bone;
                if (static_cast<std::uint16_t>(region) != (bone >> 8))
                    continue;
                windows = reinterpret_cast<const std::uint16_t *>(descriptor + 1);
                for (window = 0; window < static_cast<std::int32_t>(descriptor->windowCount) - 1; ++window) {
                    if (!(windows[window] & 0x8000U))
                        continue;
                    alpha = 1.0f - mtwkGetFrame(work, static_cast<MotionRegion>(region)) / static_cast<float>(work->blendTotalFrames[region]);
                    time = work->previousLayerSampleFrame[region];
                    if (window && static_cast<float>(windows[window] & 0x7fffU) > time)
                        break;
                    if (time > static_cast<float>(windows[window + 1] & 0x7fffU))
                        continue;
                    matrix = mtwkGetBoneTransform(work, bone & 0xffU);
                    model = FindMotionProp(descriptor->prop, -1);
                    if (!matrix || !model)
                        continue;
                    matrix_stack::Matrix4x4_Push(0);
                    Matrix4x4::MultiplyWithPrePassMatrix(matrix);
                    model->position.x = motion_detail::F16ToF32(static_cast<std::int16_t>(descriptor->position[0]));
                    model->position.y = motion_detail::F16ToF32(static_cast<std::int16_t>(descriptor->position[1]));
                    model->position.z = motion_detail::F16ToF32(static_cast<std::int16_t>(descriptor->position[2]));
                    model->rotation.x = descriptor->rotation[0];
                    model->rotation.y = descriptor->rotation[1];
                    model->rotation.z = descriptor->rotation[2];
                    charaPrepareNodesForDraw(model, opacity * alpha);
                    PopCurrentMatrix(1);
                }
            }
        }
    }
}

void DrawShenmueEntity(void *parameter) {
    Character *const character = static_cast<Character *>(parameter);
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    if (!g_renderCallbackState)
        return;
#endif
    MT7Node *const model = character->model;
    if (!model)
        return;
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (work->sequenceFlags & MSF_SearchHand)
        return;
    Vector3 position, offset, scale;
    Vector3i rotation;
    if (work->drawOverrideData)
        GetCharacterWorldPosition(character, &position);
    else
        mtwkGetRootPosition(work, &position);
    float ground;
    if (!IsCharacterStoredShadowYEnabled(character)) {
        Vector3 probe;
        probe.x = position.x;
        probe.y = position.y + 0.5f;
        probe.z = position.z;
        ground = FindFieldIntersectionHeight(&probe);
        if (ground < -1000.0f)
            ground = position.y;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        else if (ground > position.y)
#else
        else if (ground > position.y + 0.1f)
#endif
            ground = position.y;
    } else {
        ground = GetCharacterShadowY(character);
    }
    do {
        if (work->drawOverrideData) {
            DrawCharacterShadowSprite(&position, ground, character);
            return;
        }
    } while (0);
    void *mesh;
    switch (GetCharacterType(character)) {
    case 2:
        mesh = GetFixedShadowMesh(1);
        GetCharacterShadowOffset(character, &offset);
        GetCharacterShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = shenGetRotYFromNode(character) + GetCharacterShadowYaw(character);
        DrawProjectedFixedShadow(&position, &rotation, &scale, ground, mesh, -1.0f, character);
        break;
    case 9:
        mesh = GetFixedShadowMesh(1);
        GetCharacterShadowOffset(character, &offset);
        GetCharacterShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = shenGetRotYFromNode(character) + GetCharacterShadowYaw(character);
        DrawProjectedFixedShadow(&position, &rotation, &scale, ground, mesh, 1.0f, character);
        break;
    case 3:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        mesh = GetFixedShadowMesh(0);
        GetCharacterShadowOffset(character, &offset);
        GetCharacterShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = shenGetRotYFromNode(character) + GetCharacterShadowYaw(character);
        DrawProjectedFixedShadow(&position, &rotation, &scale, ground, mesh, -1.0f, character);
        break;
#else
        DrawMotionCharacterShadow(&position, ground, model, character->shadowModel, -1.0f, character);
        break;
#endif
    case 1:
        DrawMotionCharacterShadow(&position, ground, model, character->shadowModel, 1.0f, character);
        break;
    case 10:
        DrawMotionCharacterShadow(&position, ground, model, character->shadowModel, -1.0f, character);
        break;
    case 4:
        DrawObject_AssignShadow(&position, ground, model, 0, character);
        break;
    case 5:
        DrawObject_AssignShadow(&position, ground, model, 1, character);
        break;
    case 6:
        DrawMotionCharacterShadow(&position, ground, model, character->shadowModel, 0.5f, character);
        break;
    case 7:
        DrawMotionCharacterShadow(&position, ground, model, model, -1.0f, character);
        break;
    case 8:
        DrawMotionCharacterShadow(&position, ground, model, model, 1.0f, character);
        break;
    case 11:
        DrawMotionCharacterShadow(&position, ground, model, model, -2.0f, character);
        break;
    case 0:
    default:
        DrawMotionCharacterShadow(&position, ground, model, character->shadowModel, -1.0f, character);
        break;
    }
}

// @verified - d
void AllocateAndSetUNFOFlag() {
    g_motionSnapshots = reinterpret_cast<MotionSnapshot *>(AllocateStaticMotionFileData(kMotionSnapshotBytes));
    HLib::SetTaskDataMotionFlag(g_motionSnapshots);
}

// @verified - d
void WriteMotionSnapshotData(MotionSnapshot *snapshot, Character *character, MotionWork *work) {
    MotionRegionClock *clocks[5];
    Vector3i rotation;
    std::int32_t index;
    snapshot->rootPosition.x = work->cachedRootPosition.x;
    snapshot->rootPosition.y = work->cachedRootPosition.y;
    snapshot->rootPosition.z = work->cachedRootPosition.z;
    snapshot->entityRotation.x = work->entityRotationX;
    snapshot->entityRotation.y = work->entityYaw;
    snapshot->entityRotation.z = work->entityRotationZ;
    GetCharacterWorldPosition(character, &snapshot->worldPosition);
    GetCharacterWorldRotation(character, &rotation);
    snapshot->worldRotation.x = rotation.x;
    snapshot->worldRotation.y = rotation.y;
    snapshot->worldRotation.z = rotation.z;
    snapshot->requestedRootMode = work->requestedRootMode;
    snapshot->motionFlags = work->motionFlags;
    snapshot->sequenceFlags = work->sequenceFlags;
    snapshot->retainedMotionParameter = work->retainedMotionParameter;
    snapshot->retainedCollisionValues[0] = work->retainedCollisionValues[0];
    snapshot->retainedCollisionValues[1] = work->retainedCollisionValues[1];
    snapshot->retainedCollisionValues[2] = work->retainedCollisionValues[2];
    snapshot->executionFlags = work->executionFlags;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<MotionFootstepAttribute *>(snapshot->retainedExecutionWords)[0] =
        reinterpret_cast<const MotionFootstepAttribute *>(work->footstepAttributes)[0];
    reinterpret_cast<MotionFootstepAttribute *>(snapshot->retainedExecutionWords)[1] =
        reinterpret_cast<const MotionFootstepAttribute *>(work->footstepAttributes)[1];
#endif
    mtwkGetRegionClocks(work, clocks, clocks + 1, clocks + 2, clocks + 3, clocks + 4);
    for (index = 0; index < 5; ++index) {
        snapshot->motionIds[index] = work->currentMotionId[index];
        snapshot->defaultStepFrames[index] = work->defaultRegionStepFrames[index];
        snapshot->regionFlags[index] = work->regionFlags[index];
        snapshot->playbackSpeed[index] = clocks[index]->playbackSpeed;
        if (!(work->regionFlags[index] & 0x10U) || work->currentRootMode == 2) {
            snapshot->splitFrames[index] = clocks[index]->splitTimeFrames;
            snapshot->ticksTime[index] = clocks[index]->ticksTime;
            snapshot->maxTime[index] = clocks[index]->maxTime;
        } else {
            snapshot->splitFrames[index] = work->layerLoopStartTime[index];
            snapshot->ticksTime[index] = work->pendingLayerStartFrame[index];
            snapshot->maxTime[index] = work->layerEndFrame[index];
        }
    }
    for (index = 0; index < 9; ++index)
        snapshot->constraintStepLimit[index] = work->constraintStepLimit[index];
}

// @verified - d
std::int32_t CaptureMotionSnapshot(shen_name subject) {
    std::int32_t index = -1;
    if (g_motionSnapshotState == kMotionSnapshotSlots)
        return index;
    MotionWork *const work = scenFindMotionwork(subject);
    if (!work)
        return index;
    for (index = 0; index < static_cast<std::int32_t>(kMotionSnapshotSlots); ++index) {
        if (g_motionSnapshots[index].slot == -1) {
            g_motionSnapshots[index].slot = index;
            break;
        }
    }
    ++g_motionSnapshotState;
    g_motionSnapshots[index].character = subject;
    const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    Character *const character = scenFindChara(control->scenarioTask, subject);
    WriteMotionSnapshotData(&g_motionSnapshots[index], character, work);
    return index;
}

// @verified - d
std::uint32_t ReleaseMotionSnapshot(std::uint32_t index) {
    if (index > kMotionSnapshotSlots)
        return 0;
    if (g_motionSnapshots[index].slot != -1) {
        std::memset(g_motionSnapshots + index, 0, sizeof(MotionSnapshot));
        g_motionSnapshots[index].slot = -1;
        g_motionSnapshots[index].character = EMPTY_MOTION_SNAPSHOT_CHARACTER;
        --g_motionSnapshotState;
    }
    return 1;
}

// @verified - d
std::uint32_t InitializeUNFO() {
    const std::uint32_t previous = g_motionSnapshotState;
    g_motionSnapshotState = 0;
    std::memset(g_motionSnapshots, 0, kMotionSnapshotBytes);
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(kMotionSnapshotSlots); ++index) {
        g_motionSnapshots[index].slot = -1;
        g_motionSnapshots[index].character = EMPTY_MOTION_SNAPSHOT_CHARACTER;
    }
    return previous;
}

shen_name GetMotionSnapshotCharacter(std::uint32_t index) {
    if (index > 16)
        return SHEN_NAME4('!', '?', '?', '?');
    return g_motionSnapshots[index].character;
}

// @verified - d
void mtwkApplySnapshot(MotionWork *work, const MotionSnapshot *snapshot) {
    MotionRegionClock *clocks[5];
    std::int32_t index;
    mtwkGetRegionClocks(work, clocks, clocks + 1, clocks + 2, clocks + 3, clocks + 4);
    work->requestedRootMode = snapshot->requestedRootMode;
    work->retainedMotionParameter = snapshot->retainedMotionParameter;
    work->retainedCollisionValues[0] = snapshot->retainedCollisionValues[0];
    work->retainedCollisionValues[1] = snapshot->retainedCollisionValues[1];
    work->retainedCollisionValues[2] = snapshot->retainedCollisionValues[2];
    work->executionFlags = snapshot->executionFlags;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<MotionFootstepAttribute *>(work->footstepAttributes)[0] =
        reinterpret_cast<const MotionFootstepAttribute *>(snapshot->retainedExecutionWords)[0];
    reinterpret_cast<MotionFootstepAttribute *>(work->footstepAttributes)[1] =
        reinterpret_cast<const MotionFootstepAttribute *>(snapshot->retainedExecutionWords)[1];
#endif
    if (snapshot->motionFlags & 1U)
        work->motionFlags |= 1U;
    else
        work->motionFlags &= ~1U;
    if (snapshot->motionFlags & 8U)
        work->motionFlags |= 8U;
    else
        work->motionFlags &= ~8U;
    if (snapshot->motionFlags & 0x200U)
        work->motionFlags |= 0x200U;
    else
        work->motionFlags &= ~0x200U;
    if (snapshot->motionFlags & 0x40U)
        work->motionFlags |= 0x40U;
    else
        work->motionFlags &= ~0x40U;
    if (snapshot->motionFlags & 0x8000U)
        work->motionFlags |= 0x8000U;
    else
        work->motionFlags &= ~0x8000U;
    if (snapshot->motionFlags & 0x10000U)
        work->motionFlags |= 0x10000U;
    else
        work->motionFlags &= ~0x10000U;
    if (snapshot->sequenceFlags & 0x800000U)
        work->sequenceFlags |= 0x800000U;
    else
        work->sequenceFlags &= ~0x800000U;
    if (snapshot->sequenceFlags & 0x1000000U)
        work->sequenceFlags |= 0x1000000U;
    else
        work->sequenceFlags &= ~0x1000000U;
    for (index = 0; index < 5; ++index) {
        work->defaultRegionStepFrames[index] = snapshot->defaultStepFrames[index];
        clocks[index]->playbackSpeed = snapshot->playbackSpeed[index];
    }
    for (index = 0; index < 9; ++index)
        work->constraintStepLimit[index] = snapshot->constraintStepLimit[index];
}

// @verified - d
std::uint32_t RestoreMotionSnapshot(shen_name subject, std::uint32_t index) {
    if (index >= kMotionSnapshotSlots || g_motionSnapshots[index].slot == -1)
        return 0;
    MotionWork *const work = scenFindMotionwork(subject);
    if (!work)
        return 0;
    mtwkApplySnapshot(work, &g_motionSnapshots[index]);
    return 1;
}

// @verified - d
std::uint32_t RestoreMotionSnapshotPlacement(shen_name subject, std::uint32_t index) {
    Vector3i rotation;
    if (index >= kMotionSnapshotSlots || g_motionSnapshots[index].slot == -1)
        return 0;
    const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    Character *const character = scenFindChara(control->scenarioTask, subject);
    if (!character)
        return 0;
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (!work)
        return 0;
    const MotionSnapshot *const snapshot = &g_motionSnapshots[index];
    mtwkApplySnapshot(work, snapshot);
    if (snapshot->motionFlags & 0x200U)
        SetCharacterWorldPosition(character, &snapshot->worldPosition);
    else
        SetCharacterWorldPosition(character, &snapshot->rootPosition);
    rotation.x = snapshot->worldRotation.x;
    rotation.y = snapshot->worldRotation.y;
    rotation.z = snapshot->worldRotation.z;
    charaSetWorldRot(character, rotation);
    work->motionFlags |= 0x2000U;
    work->motionFlags &= ~0x4000U;
    work->motionFlags &= ~0x20000U;
    work->regionFlags[0] |= 0x80U;
    work->regionFlags[0] &= ~0x200U;
    work->regionFlags[0] &= ~0x400U;
    work->queuedMotionId[0] = snapshot->motionIds[0];
    work->layerLoopStartTime[0] = snapshot->splitFrames[0];
    work->pendingLayerStartFrame[0] = snapshot->ticksTime[0];
    work->layerEndFrame[0] = snapshot->maxTime[0];
    if (snapshot->regionFlags[0] & 4U)
        work->regionFlags[0] |= 0x1000U;
    if (mtwkSetRegionFlag(work, 70, 1, static_cast<MotionRegion>(0)))
        work->regionFlags[0] |= 0x20U;
    for (std::int32_t region = 1; region < 5; ++region) {
        if (!(snapshot->regionFlags[region] & 0x100U))
            continue;
        work->regionFlags[region] = (work->regionFlags[region] | 0x80U) & ~0x200U;
        work->regionFlags[region] &= ~0x400U;
        work->queuedMotionId[region] = snapshot->motionIds[region];
        work->layerLoopStartTime[region] = snapshot->splitFrames[region];
        work->pendingLayerStartFrame[region] = snapshot->ticksTime[region];
        work->layerEndFrame[region] = snapshot->maxTime[region];
        if (snapshot->regionFlags[region] & 4U)
            work->regionFlags[region] |= 0x1000U;
        if (mtwkSetRegionFlag(work, 70, 1, static_cast<MotionRegion>(region)))
            work->regionFlags[region] |= 0x20U;
    }
    return 1;
}

bool charRequestMotion(Character *character, std::int32_t motion, MotionRegion region) {
    return mtwkRequestMotion(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), motion, region);
}

std::uint16_t charGetAnimationId(Character *character, MotionRegion region) {
    return mtwkGetAnimationId(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), region);
}

std::uint32_t charGetTrackedRootMode(Character *character) {
    return mtwkGetTrackedRootMode(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)));
}

bool charSetRequestedRootMode(Character *character, std::uint32_t mode) {
    return mtwkSetRequestedRootMode(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), mode);
}

float charGetTransitionFramesRemaining(Character *character, MotionRegion region) {
    return mtwkGetTransitionFramesRemaining(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), region);
}

bool charSetFrameTime(Character *character, std::uint32_t frames, MotionRegion region) {
    return mtwkSetFrameTime(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), frames, region);
}

// @verified - d
void charUpdateMotionDisplay(Character *character) {
    MotionWork *work;
    do {
        work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    } while (0);
    mtwkSetActive(work);
    EV_SetCharDisplay(character, CVM_MotionworkDisplayCheck, mtwkEvaluateMotionFrame(work));
    mtwkSetActive(SHENMUE_MOTION_NULL);
}

// @verified - d
MotionWork *charFindMotionwork(const Character *character) {
    return static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
}

// @verified - d
MotionWork *scenFindMotionwork(shen_name name) {
    const MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    Character *const character = scenFindChara(control->scenarioTask, name);
    if (character)
        return static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    return 0;
}

// @verified - d
bool HasCharacterMotionWork(const Character *character) {
    if (charFindComp(character, CHARACTER_MOTION))
        return true;
    return false;
}

// @verified - d
void CopyRecursiveModelNodeTransform(MT7Node *node, std::uint32_t selector, Matrix4x4 *output) {
    if (node->sibling)
        matrix_stack::Matrix4x4_Push();
    Matrix4x4::preTranslate(node->position.x, node->position.y, node->position.z);
    Matrix4x4::SetViewMatrixFromEuler(node->rotation.x, node->rotation.y, node->rotation.z);
    if (static_cast<std::uint32_t>(static_cast<std::int32_t>(node->id)) == selector)
        matrix_stack::GetMatrix(output);
    if (node->child)
        CopyRecursiveModelNodeTransform(node->child, selector, output);
    if (node->sibling) {
        PopCurrentMatrix(1);
        CopyRecursiveModelNodeTransform(node->sibling, selector, output);
    }
}

// @verified - d
void CopyCharacterSourceTransform(const Character *source, std::uint32_t selector, Matrix4x4 *output) {
    matrix_stack::Matrix4x4_Push();
    matrix_stack::UnitCurrentMatrix();
    MT7Node *const model = static_cast<MT7Node *>(source->model);
    if (model) {
        Vector3 position;
        Vector3i rotation;
        GetCharacterWorldPosition(source, &position);
        GetCharacterWorldRotation(source, &rotation);
        Matrix4x4::preTranslate(position.x, position.y, position.z);
        Matrix4x4::SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
        matrix_stack::GetMatrix(output);
        CopyRecursiveModelNodeTransform(model, selector, output);
    } else {
        matrix_stack::GetMatrix(output);
    }
    PopCurrentMatrix(1);
}

void CopyCharacterSourcePosition(const Character *source, std::uint32_t selector, Vector3 *position) {
    Matrix4x4 transform;
    CopyCharacterSourceTransform(source, selector, &transform);
    position->x = transform.rows[3].x;
    position->y = transform.rows[3].y;
    position->z = transform.rows[3].z;
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - d
void UpdateMotionFootstepAttributes(Character *character) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    std::uint8_t attributes[3];
    if (MOTN_GetFootstepAttributes(work->currentMotionId[0], attributes) == 0) {
        work->footstepAttributes[attributes[2]][0] = attributes[0];
        work->footstepAttributes[attributes[2]][1] = attributes[1];
    } else {
        work->footstepAttributes[0][0] = 0;
        work->footstepAttributes[0][1] = 0;
    }
}

// @verified - d
std::uint32_t charGetFootstepAttributes(Character *character, std::int32_t foot, std::uint32_t *secondary) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    *secondary = work->footstepAttributes[foot][1];
    return work->footstepAttributes[foot][0];
}

// @verified - d
void charSetFootstepAttributes(Character *character, std::int32_t foot, std::uint32_t secondary, std::uint32_t primary) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    work->footstepAttributes[foot][1] = secondary;
    work->footstepAttributes[foot][0] = primary;
}

std::int32_t charFindFootstepAttributes(Character *character, std::uint32_t primary, std::uint32_t *secondary) {
    std::int32_t found = 0;
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (work->footstepAttributes[0][0] == primary) {
        if (secondary)
            *secondary = work->footstepAttributes[0][1];
        found = 1;
    } else if (work->footstepAttributes[1][0] == primary) {
        if (secondary)
            *secondary = work->footstepAttributes[1][1];
        found = 1;
    }
    return found;
}

#endif

// @verified - d
void SetCharacterMotionEnabled(Character *character, std::int32_t enabled) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (enabled)
        work->executionFlags |= 1U;
    else
        work->executionFlags &= ~1U;
}

// @verified - d
bool charIsMotionworkEnabled(Character *character) {
    const MotionWork *const work = SHENMUE_MOTION_CONST_CAST(MotionWork, charFindComp(character, CHARACTER_MOTION));
    if (work->executionFlags & 1U)
        return true;
    return false;
}

// @verified - d
void mtwkSetEnabled(MotionWork *work, std::int32_t enabled) {
    if (work) {
        if (enabled)
            work->executionFlags |= 1U;
        else
            work->executionFlags &= ~1U;
    }
}

// @verified - d
std::uint32_t mtwkIsEnabled(const MotionWork *work) {
    if (!work || (work->executionFlags & 1U) == 0)
        return 0U;
    return 1U;
}

// @verified - d
void SetCharacterUnknownFlag(Character *character, std::uint32_t enabled) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (enabled)
        work->executionFlags |= 8U;
    else
        work->executionFlags &= ~8U;
}

// @verified - d
bool charIsMotionworkCulled(Character *character) {
    const MotionWork *const work = SHENMUE_MOTION_CONST_CAST(MotionWork, charFindComp(character, CHARACTER_MOTION));
    if (work->executionFlags & 8U)
        return true;
    return false;
}

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
std::uint32_t GetCharacterMotionCompatibilityResult(const Character *character) {
    std::uint32_t result;
    if (character)
        result = mtwkGetClipMode(SHENMUE_MOTION_CONST_CAST(MotionWork, charFindComp(character, CHARACTER_MOTION)));
    else
        result = 0;
    return result;
}

// @verified - d
void SetCharacterMotionClipMode(Character *character, std::int32_t mode) {
    mtwkSetClipMode(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), mode);
}
#endif

void charSetTransformSource(
    Character *character, std::uint32_t mode, Character *source, std::int32_t index, const Vector3 *position, const Vector3i *rotation) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    work->transformSource = source;
    work->transformSourceIndex = index;
    if (source) {
        CopyCharacterSourceTransform(source, static_cast<std::uint32_t>(index), &work->overrideViewSpaceTransform);
        if (position)
            work->transformOffsetPosition = *position;
        else
            work->transformOffsetPosition.x = work->transformOffsetPosition.y = work->transformOffsetPosition.z = 0.0f;
        if (rotation) {
            work->transformOffsetRotation.x = rotation->x;
            work->transformOffsetRotation.y = rotation->y;
            work->transformOffsetRotation.z = rotation->z;
        } else
            work->transformOffsetRotation.x = work->transformOffsetRotation.y = work->transformOffsetRotation.z = 0;
        work->transformStart = &work->overrideViewSpaceTransform;
        *reinterpret_cast<std::uint32_t *>(work->retainedCollisionState) = mode;
    } else {
        work->transformStart = 0;
        *reinterpret_cast<std::uint32_t *>(work->retainedCollisionState) = 0;
    }
}

std::int32_t charMotionNullsubA() {
    return 0;
}

std::int32_t charMotionNullsubB() {
    return 0;
}

float charMotionNullsubFloat() {
    return 0.0f;
}

// @verified - d
const Matrix4x4 *mtwkGetBoneTransform(const Character *character, std::int32_t boneIndex) {
    return mtwkGetBoneTransform(SHENMUE_MOTION_CONST_CAST(MotionWork, charFindComp(character, CHARACTER_MOTION)), boneIndex);
}

// @verified - d
std::int32_t charGetMotionWorkYaw(const Character *character) {
    const MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (work) {
        std::int16_t yaw = static_cast<std::int16_t>(mtwkGetEntityYaw(work));
        for (const CharacterNode *parent = GetCharacterNode(const_cast<Character *>(character))->parent; parent; parent = parent->parent)
            yaw = static_cast<std::int16_t>(yaw - static_cast<std::int16_t>(parent->rotation.y));
        return yaw;
    }
    return shenGetRotYFromNode(character);
}

// @verified - d
std::int32_t GetCharacterMotionWorldYaw(const Character *character) {
    const MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    return work ? mtwkGetEntityYaw(work) : GetCharacterWorldYaw(character);
}

std::int32_t charGetBonePairHeading(Character *character, MotionBoneId first, MotionBoneId second) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (!work)
        return GetCharacterWorldYaw(character);
    const std::int32_t heading = mtwkGetBonePairHeading(work, first, second);
    if (heading == 0x10000)
        return GetCharacterWorldYaw(character);
    return heading;
}

// @verified - d
void charaGetMotWorldPos(Character *character, std::int32_t bone, Vector3 *position) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (!work || !mtwkGetBonePosition(work, static_cast<MotionBoneId>(bone), position))
        GetCharacterWorldPosition(character, position);
}

// @verified - d
void charaGetMotNodePos(Character *character, std::int32_t bone, Vector3 *position) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (work && mtwkGetBonePosition(work, static_cast<MotionBoneId>(bone), position))
        InverseTransformPointByCharacterNode(GetCharacterNode(character), position);
    else
        GetCharacterLocalPosition(character, position);
}

// @verified - d
void charaGetMotLocalPos(Character *character, std::int32_t bone, Vector3 *position) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (work && mtwkGetBonePosition(work, static_cast<MotionBoneId>(bone), position)) {
        CharacterNode *const parent = GetCharacterNode(character)->parent;
        if (parent)
            InverseTransformPointByCharacterNode(parent, position);
    } else {
        GetCharacterLocalPosition(character, position);
    }
}

// @verified - d
bool charaLatchBoneTarget(Character *character, std::int32_t selector, const Vector3 *position) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    return mtwkLatchBoneTarget(work, selector, position);
}

// @verified - d
bool SetCharacterMotionTarget(Character *character, std::int32_t selector, const Vector3 *position) {
    return mtwkSetBoneTarget(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), selector, position);
}

// @verified - d
bool LatchCharacterMotionTargetInParentSpace(Character *character, std::int32_t selector, const Vector3 *position) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    Vector3 transformed = *position;
    CharacterNode *const parent = GetCharacterNode(character)->parent;
    if (parent)
        TransformPointByCharacterNode(parent, &transformed);
    return mtwkLatchBoneTarget(work, selector, &transformed);
}

std::int32_t charMotionTargetNullsub() {
    return 1;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion) {
    if (character) {
        MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
        if (work) {
            if (!position || !rotation)
                return false;
            if (work->motionFlags & 0x200U) {
                matrix_stack::PushUnitMatrix();
                Matrix4x4::preTranslate(position->x, position->y, position->z);
                Matrix4x4::RotateAroundY_Wrapper(rotation->y);
                SampleNativeMotionRootAndRotation(motion, work->rigBoneId, frame, position, rotation);
                Matrix4x4::preTranslate(position->x, position->y, position->z);
                Matrix4x4::RotateAroundZ_Wrapper(rotation->z);
                Matrix4x4::RotateAroundY_Wrapper(rotation->y);
                Matrix4x4::RotateAroundX_Wrapper(rotation->x);
                Matrix4x4 transform;
                matrix_stack::GetMatrix(&transform);
                PopCurrentMatrix(1);
                position->x = transform.rows[3].x;
                position->y = transform.rows[3].y;
                position->z = transform.rows[3].z;
                rotation->y = static_cast<std::int32_t>(mtwkApplyTransforms(&transform));
                rotation->x = rotation->z = 0;
                return true;
            }
        }
    }
    return false;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion) {
    if (!character)
        return false;
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (!work || !position || !rotation)
        return false;
    matrix_stack::PushUnitMatrix();
    Matrix4x4::preTranslate(position->x, position->y, position->z);
    Matrix4x4::RotateAroundY_Wrapper(rotation->y);
    SampleNativeMotionRootAndRotation(motion, work->rigBoneId, frame, position, rotation);
    Matrix4x4::preTranslate(position->x, 0.0f, position->z);
    Matrix4x4::RotateAroundZ_Wrapper(rotation->z);
    Matrix4x4::RotateAroundY_Wrapper(rotation->y);
    Matrix4x4::RotateAroundX_Wrapper(rotation->x);
    Matrix4x4 transform;
    matrix_stack::GetMatrix(&transform);
    PopCurrentMatrix(1);
    position->x = transform.rows[3].x;
    position->y = transform.rows[3].y;
    position->z = transform.rows[3].z;
    rotation->y = static_cast<std::int32_t>(mtwkApplyTransforms(&transform));
    rotation->x = rotation->z = 0;
    return true;
}
#endif

// @verified - d
std::int32_t charGetMotionRigType(const Character *character) {
    const std::int32_t type = GetCharacterImageSourceType(character);
    if (static_cast<std::uint32_t>(type) > 96U)
        return -1;
    return static_cast<std::int8_t>(entityToRig[type]);
}

std::uint32_t charSetExtraFlag(Character *character, std::uint32_t flag, std::int32_t operation) {
    return mtwkSetExtraFlag(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), flag, operation);
}

std::uint32_t charSetMotionRegionFlag(Character *character, std::uint32_t flag, std::int32_t operation, MotionRegion region) {
    return mtwkSetRegionFlag(static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION)), flag, operation, region);
}

// @verified - d
void SetCharaTargetTransformOffset(shen_name name, const Vector3 *factor, std::int32_t rotation) {
    Vector3 delta;
    Vector3i angles = {0, 0, 0};
    Character *const character = scenFindChara(static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->scenarioTask, name);
    if (!character)
        return;
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (!work)
        return;
    mtwkUpdateRootDeltaVector(work, &delta);
    if (rotation) {
        GetCharacterLocalRotation(character, &angles);
        matrix_stack::PushUnitMatrix();
        Matrix4x4::RotateAroundY_Wrapper(-angles.y);
        Matrix4x4::TransformPoint(delta, delta);
        delta.x *= factor->x;
        delta.y *= factor->y;
        delta.z *= factor->z;
        PopCurrentMatrix(1);
        matrix_stack::PushUnitMatrix();
        Matrix4x4::RotateAroundY_Wrapper(angles.y);
        Matrix4x4::TransformPoint(delta, delta);
        PopCurrentMatrix(1);
        AssignCharacterChildSpacePosition(character, &delta);
    } else {
        delta.x *= factor->x;
        delta.y *= factor->y;
        delta.z *= factor->z;
        AddCharacterChildSpacePosition(character, &delta);
    }
}

// @verified - d
bool mtwkSetSequenceFlags(Character *character) {
    MotionWork *const work = static_cast<MotionWork *>(charFindComp(character, CHARACTER_MOTION));
    if (!work)
        return false;
    work->sequenceFlags &= ~MSF_ModelMatricesBound;
    return true;
}

// @verified - d
std::int32_t mtwkSetOverridesEnabled(std::int32_t enabled) {
    const std::int32_t previous = g_motionDrawOverridesEnabled;
    g_motionDrawOverridesEnabled = enabled;
    return previous;
}

std::int32_t mtwkGetOverridesEnabled() {
    return g_motionDrawOverridesEnabled;
}

std::int32_t mtwkSetLinkedVerticesEnabled(std::int32_t enabled) {
    const std::int32_t previous = g_characterVertexBlendEnabled;
    g_characterVertexBlendEnabled = enabled;
    return previous;
}

std::int32_t mtwkGetLinkedVerticesEnabled() {
    return g_characterVertexBlendEnabled;
}

float mtwkSetVertexLinkDistance(float distance) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const float previous = g_motionVertexLinkDistance;
    g_motionVertexLinkDistance = distance;
#else
    const float previous = NativeSqrt(g_motionVertexLinkDistance);
    g_motionVertexLinkDistance = distance * distance;
#endif
    return previous;
}

float mtwkGetVertexLinkDistance() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return g_motionVertexLinkDistance;
#else
    return NativeSqrt(g_motionVertexLinkDistance);
#endif
}

} // namespace s2
} // namespace shenmue

#undef SHENMUE_MOTION_ROOT_SIGNED_WORD
#undef SHENMUE_COPY_STATE
#undef SHENMUE_COPY_ANIMATION
#undef SHENMUE_MOTION_NULL
#undef SHENMUE_MOTION_CONST_CAST

#endif
