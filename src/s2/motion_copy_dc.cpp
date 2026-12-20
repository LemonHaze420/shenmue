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

const std::uint16_t defaultMotionIds[17][6] = {
    {0xf085U, 0xf005U, 0xf001U, 0xf001U, 0xf006U, 0xf085U},
    {0xf085U, 0xf005U, 0xf001U, 0xf001U, 0xf006U, 0xf085U},
    {0xf03fU, 0xf03eU, 0xf001U, 0xf001U, 0xf006U, 0xf03fU},
    {0xf05fU, 0xf0ffU, 0xf001U, 0xf001U, 0xf006U, 0xf05fU},
    {0xf07fU, 0xf07eU, 0xf001U, 0xf001U, 0xf006U, 0xf07fU},
    {0xf057U, 0xf084U, 0xf001U, 0xf001U, 0xf0e6U, 0xf057U},
    {0xf09fU, 0xf09eU, 0xf001U, 0xf001U, 0xf0e6U, 0xf09fU},
    {0xf0d2U, 0xf0d1U, 0xf001U, 0xf001U, 0xf0e6U, 0xf0d2U},
    {0xf061U, 0xf060U, 0xf001U, 0xf001U, 0xf006U, 0xf061U},
    {0xf087U, 0xf086U, 0xf001U, 0xf001U, 0xf006U, 0xf087U},
    {0xf079U, 0xf078U, 0xf001U, 0xf001U, 0xf006U, 0xf079U},
    {0xf059U, 0xf058U, 0xf001U, 0xf001U, 0xf006U, 0xf059U},
    {0xf0a8U, 0xf058U, 0xf001U, 0xf001U, 0xf006U, 0xf0a8U},
    {0xf085U, 0xf084U, 0xf001U, 0xf001U, 0xf006U, 0xf085U},
    {0xf130U, 0xf0a4U, 0xf001U, 0xf001U, 0xf006U, 0xf130U},
    {0xf0a7U, 0xf0a6U, 0xf001U, 0xf001U, 0xf006U, 0xf0a7U},
    {0xf0eaU, 0xf0f6U, 0xf001U, 0xf001U, 0xf006U, 0xf0eaU},
};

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

std::uint8_t *g_copyTransitionState = 0;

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

std::int32_t g_transitionHadMotion = 0;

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

void InitializeMotionRig(IKRig *rig, MotionOverrideRig *overrides, std::uint32_t rigType);

float mtwkGetFrame(const MotionWork *work, MotionRegion region);

float mtwkGetSpeed(const MotionWork *work, MotionRegion region);

void mtwkSetRegionEvalTime(MotionWork *work, float frame, MotionRegion region);

void mtwkSetSpeed(MotionWork *work, float speed, MotionRegion region);

struct MotionFootstepAttribute {
    std::uint32_t primary, secondary;
};

MotionWork *charFindMotionwork(const Character *character);

void mtwkSetEntityRotation(MotionWork *work, const Vector3i *rotation);

void MotionWorkUpdate(Character *character, void *payload);

void MotFileManageTaskEntry_Callback(void *);

void WriteMotionSnapshotData(MotionSnapshot *snapshot, Character *character, MotionWork *work);

bool charIsMotionworkEnabled(Character *character);

bool charIsMotionworkCulled(Character *character);

namespace {

std::int32_t MotionRootSignedWord(std::uint32_t bits);

} // namespace
void BindMotionControllerMatricesToModelNodes(MotionWork *work, MT7Node *model);

float GetMotionRigScale(std::uint16_t target, std::uint16_t source, std::int32_t dimension);

const Matrix4x4 *mtwkGetBoneTransform(const MotionWork *work, std::int32_t boneIndex);

const Matrix4x4 *mtwkGetBoneTransform(const Character *character, std::int32_t boneIndex);

bool mtwkGetBoneTargetPosition(const MotionWork *work, std::int32_t selector, Vector3 *position);

bool mtwkGetControllerTargetPosition(const MotionWork *work, std::uint32_t controller, Vector3 &position);

bool mtwkLatchControllerTarget(MotionWork *work, std::uint32_t controller, const Vector3 *position);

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

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t mtwkGetClipMode(const MotionWork *work);

void mtwkSetClipMode(MotionWork *work, std::int32_t mode);
#endif

bool mtwkSetRequestedRootMode(MotionWork *work, std::uint32_t mode);

float mtwkGetTransitionFramesRemaining(const MotionWork *work, MotionRegion region);

bool mtwkSetFrameTime(MotionWork *work, std::uint32_t frames, MotionRegion region);

bool mtwkGetParentBoneWrapper(MotionWork *work, std::int32_t selector);

std::uint32_t mtwkSetProjectionAngle(MotionWork *work, std::int32_t angle, std::int32_t slot);

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion);
#endif

bool SampleNativeMotionRoot(std::uint16_t animation, std::int32_t boneId, float frame, Vector3 *output);

std::int32_t charGetMotionRigType(const Character *character);

float mtwkSetRigScale(MotionWork *work, float scale);

namespace {

std::int32_t CopyAbs(std::int32_t value) {
    return value < 0 ? -value : value;
}

Vector3i CopyGetRotation(const Character *character) {
    Vector3i rotation;
    GetCharacterWorldRotation(character, &rotation);
    return rotation;
}

std::int16_t CopyYawDifference(std::int32_t a, std::int32_t b) {
    return static_cast<std::int16_t>(a - b);
}

float CopySine(std::int32_t yaw) {
    return dc::sdk::SinFixed(static_cast<std::int16_t>(yaw));
}

float CopyCosine(std::int32_t yaw) {
    return dc::sdk::CosFixed(static_cast<std::uint16_t>(yaw));
}

float CopyDistance(const Vector3 &a, const Vector3 &b) {
    const Vector3 delta = {a.x - b.x, 0.0f, a.z - b.z};
    return Vector3::CalcMagnitude(delta);
}

} // namespace
std::int16_t CopyHeading(const Vector3 &from, const Vector3 &to);

namespace {

std::int16_t CopyDirection(const Vector3 &from, const Vector3 &to, std::int16_t zeroYaw) {
    return CopyDistance(from, to) <= 0.00000011920929f ? zeroYaw : CopyHeading(from, to);
}

void CopyMoveForward(Vector3 &position, std::int16_t yaw, float distance) {
    position.x -= CopySine(yaw) * distance;
    position.z -= CopyCosine(yaw) * distance;
}

std::uint16_t CopyGaitMotion(const MotionWork &state) {
    return state.defaultAnimations[(state.copyFlags & MCF_AlternateLocomotion) ? 4 : 1];
}

float CopyStride(const MotionWork &work) {
    return GetMotionRigScale(work.rigBoneId, 8, 0) * ((work.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
}

std::uint8_t CopyScaledDelay(const MotionWork &state, float frames) {
    return static_cast<std::uint8_t>(TruncateToInt32(1.0f / state.motionScale * frames));
}

void CopySetState(MotionWork &state, std::uint8_t operation, std::uint8_t phase) {
    state.copyOperationState = operation;
    state.copyPhase = phase;
}

void CopyReleaseLook(MotionWork &work) {
    if (!(work.copyFlags & MCF_LookSuppressed))
        return;
    mtwkUpdateWithPosition(&work, 0, 0);
    mtwkUpdateWithPosition(&work, 0, 0x304);
}

inline std::int32_t CopyStrideFrames() {
    return (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 8 : 16;
}

inline std::int32_t CopyStepFrames() {
    return (SHENMUE_COPY_STATE.copyFlags & (MCF_Running | MCF_AlternateLocomotion)) ? 8 : 16;
}

} // namespace

namespace {

void UpdateCopyMotionTransition();
void UpdateCopyLookTransition(MotionWork *work);

} // namespace

// @verified - d
std::int32_t UpdateMotionTransitionControllers(Character *character) {
    g_transitionCharacter = character;
    g_transitionWork = charFindMotionwork(character);
    if (g_transitionWork->currentMotionId[0])
        g_transitionHadMotion = 1;
    else
        g_transitionHadMotion = 0;
    if (!g_transitionWork)
        return 0;
    if ((g_transitionWork->sequenceFlags & MSF_TargetFacing) && !g_transitionWork->useMatrixOverrides)
        UpdateTargetFacingTransition(g_transitionWork);
    if (g_transitionWork->sequenceFlags & MSF_PositionTransition) {
        g_copyTransitionState = &g_transitionWork->copyOperationState;
        UpdateCopyMotionTransition();
    }
    if (g_transitionWork->sequenceFlags & MSF_LookAt)
        UpdateCopyLookTransition(g_transitionWork);
    return 1;
}

std::uint32_t GetDefaultMotionTableIndex(std::uint32_t rig) {
    switch (rig) {
    case 0:
        return 2;
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 5;
    case 4:
        return 6;
    case 5:
        return 7;
    case 6:
        return 8;
    case 7:
        return 9;
    case 9:
        return 10;
    case 10:
        return 11;
    case 11:
        return 12;
    case 12:
        return 13;
    case 13:
        return 14;
    case 14:
        return 15;
    case 15:
        return 16;
    case 8:
    default:
        return 0;
    }
}

namespace {

// @verified - d
std::int32_t ClassifyCurrentLocomotionPhase(const MotionWork *work) {
    const std::uint16_t motion = work->currentMotionId[0];
    if (motion == work->defaultAnimations[1])
        return 1;
    if (motion == work->defaultAnimations[4])
        return 2;
    for (std::uint8_t index = 0; index < 17; ++index) {
        if (motion == defaultMotionIds[index][1])
            return 1;
        if (motion == defaultMotionIds[index][4])
            return 2;
    }
    return 0;
}

std::uint32_t CopyStepWindowFrames(const MotionWork &work, std::uint16_t motion, std::uint8_t full) {
    if (work.copyFlags & MCF_Running) {
        if (full)
            return static_cast<std::int32_t>(GetMotionFrameCount(motion)) - 2;
        return static_cast<std::int32_t>(GetMotionFrameCount(motion)) / 2 - 2;
    }
    if (full)
        return static_cast<std::int32_t>(GetMotionFrameCount(motion)) - 3;
    return static_cast<std::int32_t>(GetMotionFrameCount(motion)) / 2 - 3;
}

void CopyChooseFinalFoot(MotionWork &state, std::int32_t yaw, std::int32_t mode) {
    const std::int32_t travel = static_cast<std::int16_t>(state.copyTravelYaw - yaw);
    const std::int32_t final = static_cast<std::int16_t>(state.transitionStartFrame - yaw);
    if (mode == 2) {
        if (state.copyFlags & MCF_SampledLeadFoot)
            state.copyFlags |= MCF_LeadFoot;
        else
            state.copyFlags &= ~MCF_LeadFoot;
    } else if (travel > 0) {
        if (mode == 1)
            state.copyFlags &= ~MCF_LeadFoot;
        else if (final > 0) {
            if (travel > 0x3fff)
                state.copyFlags &= ~MCF_LeadFoot;
            else if (travel < final)
                state.copyFlags |= MCF_LeadFoot;
            else
                state.copyFlags &= ~MCF_LeadFoot;
        } else if (travel > 0x6000 && travel + final > 0)
            state.copyFlags |= MCF_LeadFoot;
        else
            state.copyFlags &= ~MCF_LeadFoot;
    } else if (mode == 1)
        state.copyFlags |= MCF_LeadFoot;
    else if (final <= 0) {
        if (travel > -0x4000 && travel > final)
            state.copyFlags &= ~MCF_LeadFoot;
        else
            state.copyFlags |= MCF_LeadFoot;
    } else if (travel < -0x6000 && travel + final < 0)
        state.copyFlags &= ~MCF_LeadFoot;
    else
        state.copyFlags |= MCF_LeadFoot;
}

void CopyToggleLeadFoot(MotionWork &work) {
    if (work.copyFlags & MCF_LeadFoot)
        work.copyFlags &= ~MCF_LeadFoot;
    else
        work.copyFlags |= MCF_LeadFoot;
}

void CopyLocalOffset(std::int32_t yaw, const Vector3 &offset, Vector3 &local) {
    matrix_stack::PushUnitMatrix();
    Matrix4x4::RotateAroundY_Wrapper(-yaw);
    Matrix4x4::TransformPoint(offset, local);
    PopCurrentMatrix(1);
}

bool CopyReachedStepWindow(MotionWork &work, std::uint16_t motion) {
    float frame, speed, window, end, limit;
    bool result = false;
    if (!(work.regionFlags[0] & MRF_Transition)) {
        if ((*reinterpret_cast<const std::uint32_t *>(&work.regionFlags[0]) & (MRF_Unknown02 | MRF_Loop)) == MRF_Unknown02) {
            result = true;
        } else {
            frame = mtwkGetFrame(&work, LowerBody);
            speed = mtwkGetSpeed(&work, LowerBody);
#if defined(SHENMUE_TARGET_S2_DC_EU)
            if (g_renderCallbackState > 0)
                speed *= 1.2f;
            else if (g_renderCallbackState == 0)
                speed = 0.0f;
#endif
            window = static_cast<float>(CopyStepWindowFrames(work, motion, 0));
            end = static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(motion)));
            end -= 1.0f;
            if (!(end * 0.5f * 0.5f > frame) && end * 0.5f * 1.5f > frame) {
                if (work.regionFlags[0] & MRF_Mirrored)
                    work.copyFlags |= MCF_SampledLeadFoot;
                else
                    work.copyFlags &= ~MCF_SampledLeadFoot;
            } else if (work.regionFlags[0] & MRF_Mirrored)
                work.copyFlags &= ~MCF_SampledLeadFoot;
            else
                work.copyFlags |= MCF_SampledLeadFoot;
            if (frame - speed > 0.0f) {
                if (!(window > frame) && window > frame - speed)
                    result = true;
                else {
                    window = static_cast<float>(CopyStepWindowFrames(work, motion, 1));
                    if (!(window > frame) && window > frame - speed)
                        result = true;
                }
            } else if ((!(window > frame) && window > 0.0f) || (!(window > end) && window > frame - speed + end)) {
                result = true;
            } else {
                window = static_cast<float>(CopyStepWindowFrames(work, motion, 1));
                if (!(window > frame) && window > 0.0f)
                    result = true;
                else if (!(window > end) && window > frame - speed + end)
                    result = true;
            }
        }
    } else {
        if (work.motionFlags & 0x8000U) {
            if (work.motionFlags & 0x10000U)
                work.copyFlags |= MCF_SampledLeadFoot;
            else
                work.copyFlags &= ~MCF_SampledLeadFoot;
        } else if (work.copyFlags & MCF_LeadFoot)
            work.copyFlags |= MCF_SampledLeadFoot;
        else
            work.copyFlags &= ~MCF_SampledLeadFoot;
        frame = mtwkGetTransitionFramesRemaining(&work, LowerBody);
        if (work.copyFlags & MCF_Running) {
            if (1.1f > frame)
                result = true;
        } else {
            if (2.0999999f > frame)
                result = true;
        }
    }
    return result;
}

void CopyRequestFootEventEarly(MotionWork &work) {
    if (work.copyFlags & MCF_LeadFoot)
        mtwkGetParentBoneWrapper(&work, 0x4000001e);
    else
        mtwkGetParentBoneWrapper(&work, 0x40000019);
}

void CopyRequestFootEvent(MotionWork &work) {
    if (work.copyFlags & MCF_LeadFoot)
        mtwkGetParentBoneWrapper(&work, 0x6000001e);
    else
        mtwkGetParentBoneWrapper(&work, 0x60000019);
}

void CopySetLeadFoot(MotionWork &work, std::int32_t stepping, std::int32_t motion, std::int32_t reversePhase, std::int32_t splitWindow) {
    std::int32_t halfPhase = -1;
    if (stepping)
        work.motionFlags |= 0x8000U;
    else
        work.motionFlags &= ~0x8000U;
    if (splitWindow)
        work.gaitSplitFraction = 0.64999998f;
    if (work.copyFlags & MCF_LeadFoot) {
        work.motionFlags &= ~0x10000U;
        if (motion)
            halfPhase = stepping != 0;
    } else {
        work.motionFlags |= 0x10000U;
        if (motion)
            halfPhase = stepping == 0;
    }
    if (reversePhase)
        halfPhase ^= 1;
    if (motion && halfPhase)
        mtwkSetRegionEvalTime(&work, static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(motion)) / 2), LowerBody);
}

void CopyPlayAt(MotionWork &work, const Vector3 &position, std::int32_t yaw, std::uint16_t motion, std::uint16_t mode, std::uint32_t frames) {
    Vector3i rotation;
    SetCharacterWorldPosition(g_transitionCharacter, &position);
    rotation.x = 0;
    rotation.y = yaw;
    rotation.z = 0;
    charaSetWorldRot(g_transitionCharacter, rotation);
    mtwkRequestMotion(&work, motion, LowerBody);
    mtwkSetRequestedRootMode(&work, mode);
    frames = static_cast<std::int32_t>(static_cast<float>(frames) * (1.0f / work.motionScale));
    mtwkSetFrameTime(&work, frames, LowerBody);
    mtwkSetSpeed(&work, work.motionScale, LowerBody);
}

void CopyAdvanceScale(MotionWork &work) {
    --work.copyScaleCountdown;
#if defined(SHENMUE_TARGET_S2_DC_EU)
    if (g_renderCallbackState >= 0 && work.copyScaleCountdown % 6 == 4)
        --work.copyScaleCountdown;
#endif
    const float scale = work.insideRectangleScale + (1.0f - work.insideRectangleScale) * (static_cast<float>(work.copyScaleCountdown) * 0.125f);
    if (scale < 1.0f) {
        mtwkSetRigScale(&work, scale);
        mtwkSetSpeed(&work, (1.4f - scale * 0.40000001f) * work.motionScale, LowerBody);
    }
}

int CopyAdjustStride(MotionWork &work, const Vector3 &position, std::int32_t yaw, std::uint16_t motion, float stride) {
    if (work.copyFlags & MCF_Unknown40000)
        return 0;
    if ((work.copyFlags & (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) == (MCF_ExtraStepRequested | MCF_ExtraStepComplete))
        return 0;
    Vector3 rootTravel;
    Vector3 offset;
    offset.x = work.copySourcePosition.x - position.x;
    offset.y = 0.0f;
    offset.z = work.copySourcePosition.z - position.z;
    float distance = Vector3::CalcMagnitude(offset);
    SampleNativeMotionRoot(motion, work.rigBoneId, -1.0f, &rootTravel);
    const float travel = std::fabs(rootTravel.z);
    switch (work.transitionClass) {
    case 0:
    case 2:
        if (work.copyOperationState == 5U) {
            work.copyTravelYaw = static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(-offset.x, -offset.z));
            CopyChooseFinalFoot(work, yaw, 0);
            if (!(travel + travel + stride > distance) || !(distance > travel * 1.5f + stride))
                return 1;
            distance -= stride * 0.5f;
            const int frames = static_cast<int>(GetMotionFrameCount(motion));
            int totalFrames;
            if ((work.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == MCF_LeadFoot ||
                (work.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == MCF_SampledLeadFoot) {
                totalFrames = static_cast<int>(static_cast<float>(frames) * 2.5f);
                work.copyStepsRemaining = 5;
            } else {
                totalFrames = frames * 2;
                work.copyStepsRemaining = 4;
            }
            const float frameTravel = travel / static_cast<float>(frames);
            work.copyScaleCountdown = 8;
            work.insideRectangleScale = (distance / frameTravel - 4.0f) / static_cast<float>(totalFrames - 4);
            work.copyStepState = 1;
            break;
        } else {
            if (stride * 0.80000001f > distance) {
                work.copyStepsRemaining = 0;
                work.copyScaleCountdown = 0;
                work.copyStepState = 0;
                return 1;
            }
            if (!(travel + travel + stride > distance))
                return 1;
            distance -= stride * 0.5f;
            int steps = static_cast<int>(distance / (travel * 0.5f)) + 1;
            int rightFoot;
            if (work.copyFlags & MCF_LeadFoot)
                rightFoot = 0;
            else
                rightFoot = 1;
            int right = rightFoot;
            bool extra;
            work.copyTravelYaw = static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(-offset.x, -offset.z));
            CopyChooseFinalFoot(work, yaw, 0);
            extra = false;
            if (steps & 1) {
                if (((work.copyFlags & MCF_LeadFoot) && right) || (!(work.copyFlags & MCF_LeadFoot) && !right))
                    extra = true;
            } else {
                if (((work.copyFlags & MCF_LeadFoot) && !right) || (!(work.copyFlags & MCF_LeadFoot) && right))
                    extra = true;
            }
            if (extra)
                steps++;
            float scale = distance / (static_cast<float>(steps) * (travel * 0.5f));
            work.copyStepsRemaining = static_cast<std::uint8_t>(steps);
            work.copyScaleCountdown = 0;
            work.copyStepState = 1;
            if (scale < 0.69999999f) {
                steps = static_cast<int>(distance / (travel * 0.5f)) + 1;
                float extraDistance = 0.0f;
                if (stride > extraDistance) {
                    right = !right;
                    extra = false;
                    if (steps & 1) {
                        if (((work.copyFlags & MCF_LeadFoot) && right) || (!(work.copyFlags & MCF_LeadFoot) && !right))
                            extra = true;
                    } else {
                        if (((work.copyFlags & MCF_LeadFoot) && !right) || (!(work.copyFlags & MCF_LeadFoot) && right))
                            extra = true;
                    }
                    if (extra)
                        steps++;
                    const float alternateScale = (distance - extraDistance) / (static_cast<float>(steps) * (travel * 0.5f));
                    if (alternateScale > scale) {
                        scale = alternateScale;
                        work.copyStepsRemaining = static_cast<std::uint8_t>(steps);
                        work.copyExtraStepDistance = extraDistance;
                        work.copyScaleCountdown = 0;
                        work.copyStepState = 2;
                    }
                }
            }
            work.insideRectangleScale = scale;
            if (work.insideRectangleScale < 1.0f) {
                mtwkSetRigScale(&work, work.insideRectangleScale);
                mtwkSetSpeed(&work, (1.4f - work.insideRectangleScale * 0.40000001f) * work.motionScale, LowerBody);
            }
            break;
        }
    case 1:
        if ((work.copyFlags & MCF_Unknown80) && std::fabs(static_cast<float>(static_cast<std::int16_t>(work.transitionStartFrame - yaw))) >= 4096.0f) {
            if (work.copyOperationState == 5U) {
                work.copyTravelYaw = static_cast<std::int16_t>(work.transitionStartFrame);
                CopyChooseFinalFoot(work, yaw, 1);
                float approach = 0.0f;
                if (std::fabs(static_cast<float>(static_cast<std::int16_t>(work.copyTravelYaw - yaw))) >= 8192.0f)
                    approach = stride * 0.60000002f * 0.60000002f;
                if (!(travel + travel + approach > distance) || !(distance > travel * 1.5f + approach))
                    return 1;
                distance -= approach;
                const int frames = static_cast<int>(GetMotionFrameCount(motion));
                int totalFrames;
                if ((work.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == (MCF_LeadFoot | MCF_SampledLeadFoot) ||
                    (work.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == 0) {
                    totalFrames = static_cast<int>(static_cast<float>(frames) * 2.5f);
                    work.copyStepsRemaining = 5;
                } else {
                    totalFrames = frames * 2;
                    work.copyStepsRemaining = 4;
                }
                const float frameTravel = travel / static_cast<float>(frames);
                work.copyScaleCountdown = 8;
                work.insideRectangleScale = (distance / frameTravel - 4.0f) / static_cast<float>(totalFrames - 4);
                work.copyStepState = 1;
                break;
            } else {
                if (stride * 0.80000001f > distance) {
                    work.copyStepsRemaining = 0;
                    work.copyScaleCountdown = 0;
                    work.copyStepState = 0;
                    break;
                }
                float approach = 0.0f;
                if (std::fabs(static_cast<float>(static_cast<std::int16_t>(work.transitionStartFrame - yaw))) >= 8192.0f)
                    approach = stride * 0.25f;
                if (!(travel + travel + approach > distance))
                    return 1;
                distance -= approach;
                int steps = static_cast<int>(distance / (travel * 0.5f)) + 1;
                int rightFoot;
                if (work.copyFlags & MCF_LeadFoot)
                    rightFoot = 0;
                else
                    rightFoot = 1;
                int right = rightFoot;
                bool extra;
                work.copyTravelYaw = static_cast<std::int16_t>(work.transitionStartFrame);
                CopyChooseFinalFoot(work, yaw, 1);
                extra = false;
                if (steps & 1) {
                    if (((work.copyFlags & MCF_LeadFoot) && !right) || (!(work.copyFlags & MCF_LeadFoot) && right))
                        extra = true;
                } else {
                    if (((work.copyFlags & MCF_LeadFoot) && right) || (!(work.copyFlags & MCF_LeadFoot) && !right))
                        extra = true;
                }
                if (extra)
                    steps++;
                float scale = distance / (static_cast<float>(steps) * (travel * 0.5f));
                work.copyStepsRemaining = static_cast<std::uint8_t>(steps);
                work.copyScaleCountdown = 0;
                work.copyStepState = 1;
                if (scale < 0.69999999f) {
                    steps = static_cast<int>(distance / (travel * 0.5f)) + 1;
                    float extraDistance = 0.0f;
                    if (stride > extraDistance) {
                        right = !right;
                        extra = false;
                        if (steps & 1) {
                            if (((work.copyFlags & MCF_LeadFoot) && !right) || (!(work.copyFlags & MCF_LeadFoot) && right))
                                extra = true;
                        } else {
                            if (((work.copyFlags & MCF_LeadFoot) && right) || (!(work.copyFlags & MCF_LeadFoot) && !right))
                                extra = true;
                        }
                        if (extra)
                            steps++;
                        const float alternateScale = (distance - extraDistance) / (static_cast<float>(steps) * (travel * 0.5f));
                        if (alternateScale > scale) {
                            scale = alternateScale;
                            work.copyStepsRemaining = static_cast<std::uint8_t>(steps);
                            work.copyExtraStepDistance = extraDistance;
                            work.copyScaleCountdown = 0;
                            work.copyStepState = 2;
                        }
                    }
                }
                work.insideRectangleScale = scale;
                if (work.insideRectangleScale < 1.0f) {
                    mtwkSetRigScale(&work, work.insideRectangleScale);
                    mtwkSetSpeed(&work, (1.4f - work.insideRectangleScale * 0.40000001f) * work.motionScale, LowerBody);
                }
                break;
            }
        }
        break;
    }
    return 1;
}

std::int32_t CopyAngleDelta(std::int32_t from, std::int32_t to, std::int32_t keepSign) {
    std::int32_t delta = static_cast<std::int16_t>(to - from);
    if (!keepSign)
        delta = static_cast<std::int32_t>(std::fabs(static_cast<float>(delta)));
    return delta;
}

void CopyPrepareSpline(MotionCopyState &state, const Vector3 &position, std::int32_t preserveYaw, float stride) {
    Vector3 delta;
    Vector3 target;
    Vector3 *point;
    std::int32_t heading;
    std::int32_t angle;
    float length;
    float sine, cosine;
    target = state.copySourcePosition;
    delta.x = target.x - position.x;
    delta.z = target.z - position.z;
    if (std::fabs(delta.x) < 0.001f && std::fabs(delta.z) < 0.001f)
        goto fail;
    heading = dc::sdk::ArcTan2Fixed(-delta.x, -delta.z);
    if (!preserveYaw) {
        angle = CopyAngleDelta(state.copyTravelYaw, static_cast<std::int16_t>(state.transitionStartFrame), 0);
        if (angle < 256 || angle > 18200)
            goto fail;
    } else {
        angle = CopyAngleDelta(state.copyTravelYaw, heading, 1);
        const float angleFloat = static_cast<float>(angle);
        if (std::fabs(angleFloat) > 18200.0f || std::fabs(angleFloat) < 256.0f)
            goto fail;
    }
    state.copySplineStatus = 0;
    length = CalculatePlanarDistanceBetweenPoints(&position, &target);
    point = state.copySplinePoints;
    if (!preserveYaw) {
        if (length < 0.5f)
            goto fail;
        do {
            sine = length * dc::sdk::SinFixed(state.copyTravelYaw);
            cosine = length * dc::sdk::CosFixed(state.copyTravelYaw);
        } while (0);
        point->x = position.x + sine;
        point->y = position.y;
        point->z = position.z + cosine;
        ++point;
        *point = position;
        ++point;
        point->x = position.x - sine;
        point->y = position.y;
        point->z = position.z - cosine;
        if (length > 0.89999998f)
            length = 0.89999998f;
        sine = length * dc::sdk::SinFixed(static_cast<std::int16_t>(state.transitionStartFrame));
        cosine = length * dc::sdk::CosFixed(static_cast<std::int16_t>(state.transitionStartFrame));
    } else {
        length *= dc::sdk::CosFixed(angle);
        if (length > 0.89999998f) {
            length = 0.89999998f;
        } else if (length < 0.5f) {
            state.copySplineStatus = 1;
            return;
        }
        sine = length * dc::sdk::SinFixed(state.copyTravelYaw);
        cosine = length * dc::sdk::CosFixed(state.copyTravelYaw);
        point->x = position.x + sine;
        point->y = position.y;
        point->z = position.z + cosine;
        ++point;
        *point = position;
        ++point;
        point->x = position.x - sine;
        point->y = position.y;
        point->z = position.z - cosine;
        delta.x = target.x - point->x;
        delta.z = target.z - point->z;
        if (std::fabs(delta.x) < 0.001f && std::fabs(delta.z) < 0.001f)
            goto fail;
        heading = dc::sdk::ArcTan2Fixed(-delta.x, -delta.z);
        length = CalculatePlanarDistanceBetweenPoints(point, &target) - stride;
        if (length < 0.5f) {
        fail:
            state.copySplineStatus = 1;
            return;
        }
        sine = length * dc::sdk::SinFixed(heading);
        cosine = length * dc::sdk::CosFixed(heading);
    }
    point[1].x = point->x - sine;
    point[1].y = point->y;
    point[1].z = point->z - cosine;
    ++point;
    point[1].x = point->x - sine;
    point[1].y = point->y;
    point[1].z = point->z - cosine;
}

bool CopyBuildSpline(std::uint8_t preserveYaw) {
    Vector3 position;
    Vector3 delta;
    Vector3i rotation;
    if (SHENMUE_COPY_TYPED.copyFlags & MCF_ExtraStepRequested) {
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        GetCharacterWorldRotation(g_transitionCharacter, &rotation);
        if (preserveYaw) {
            SHENMUE_COPY_TYPED.copyTravelYaw = static_cast<std::int16_t>(rotation.y);
        } else {
            delta.x = SHENMUE_COPY_TYPED.copySourcePosition.x - position.x;
            delta.y = 0.0f;
            delta.z = SHENMUE_COPY_TYPED.copySourcePosition.z - position.z;
            const float distance = Vector3::CalcMagnitude(delta);
            SHENMUE_COPY_TYPED.copyTravelYaw =
                (distance > 1.1920929e-07f) ? static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(-delta.x, -delta.z)) : static_cast<std::int16_t>(rotation.y);
        }
        CopyPrepareSpline(SHENMUE_COPY_TYPED, position, preserveYaw,
            mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0) * ((SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 1.2f : 0.55000001f));
        if (SHENMUE_COPY_TYPED.copySplineStatus == 1) {
            SHENMUE_COPY_TYPED.copyFlags &= ~MCF_ExtraStepRequested;
            SHENMUE_COPY_TYPED.copyFlags &= ~MCF_ExtraStepComplete;
        } else {
            SHENMUE_COPY_TYPED.copySplineFrame = 4;
            InterpolateNpcSplineNormalized(SHENMUE_COPY_TYPED.copySplinePoints, 5, SHENMUE_COPY_TYPED.copySplineFrame, &SHENMUE_COPY_TYPED.copySplinePosition);
            SHENMUE_COPY_TYPED.copyFlags |= MCF_ExtraStepComplete;
        }
        return true;
    }
    return false;
}

// @verified - d
void CommitCopyMotionTransition(MotionWork *work) {
    if (work->copyFlags & 1U)
        work->motionFlags |= 0x8000U;
    else
        work->motionFlags &= ~0x8000U;
    if (work->copyFlags & 2U)
        work->motionFlags |= 0x10000U;
    else
        work->motionFlags &= ~0x10000U;
    work->requestedRootMode = work->copyRegionSelector;
    work->defaultRegionStepFrames[0] = work->transitionFrameTime;
    work->copyStepState = 0;
    work->copyScaleCountdown = 0;
    work->copyStepsRemaining = 0;
    work->insideRectangleScale = 1.0f;
    if (work->copyFlags & 0x100000U) {
        mtwkUpdateWithPosition(work, 0, 0);
        mtwkUpdateWithPosition(work, 0, 0x304);
    }
    work->copyFlags &= 0x20U;
    work->copyLayerStartFrame = 0.0f;
    work->copyOperationState = 0;
    work->copyPhase = 0;
    work->copyDelayFrames = 0;
    work->sequenceFlags &= ~0x4000000U;
}

int CopyCanStart() {
    if (SHENMUE_COPY_TYPED.copyFlags & 0x10U) {
        Vector3 position, delta;
        Vector3i rotation;
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        GetCharacterWorldRotation(g_transitionCharacter, &rotation);
        const std::int16_t yaw = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame - static_cast<std::int16_t>(rotation.y));
        delta.x = SHENMUE_COPY_TYPED.copySourcePosition.x - position.x;
        delta.y = 0.0f;
        delta.z = SHENMUE_COPY_TYPED.copySourcePosition.z - position.z;
        const float distance = Vector3::CalcMagnitude(delta);
        switch (SHENMUE_COPY_TYPED.transitionSubstate) {
        case 0:
            if (182.0f > std::fabs(static_cast<float>(yaw)) && 0.0049999999f > distance) {
                CommitCopyMotionTransition(g_transitionWork);
                return false;
            }
            break;
        case 1:
            if (0.0049999999f > distance) {
                CommitCopyMotionTransition(g_transitionWork);
                return false;
            }
            break;
        case 2:
            if (182.0f > std::fabs(static_cast<float>(yaw))) {
                CommitCopyMotionTransition(g_transitionWork);
                return false;
            }
            break;
        }
    }
    return true;
}

std::uint8_t CopyRequestLook(const Vector3 &destination, std::int16_t targetYaw) {
    Vector3 target;
    Vector3 position;
    Vector3 delta;
    Vector3i rotation;
    std::int16_t difference = 0;
    GetCharacterWorldPosition(g_transitionCharacter, &position);
    GetCharacterWorldRotation(g_transitionCharacter, &rotation);
    switch (SHENMUE_COPY_TYPED.transitionSubstate) {
    case 2:
        target = position;
        target.x -= dc::sdk::SinFixed(targetYaw) * 10.0f;
        target.z -= dc::sdk::CosFixed(targetYaw) * 10.0f;
        difference = static_cast<std::int16_t>(targetYaw - static_cast<std::int16_t>(rotation.y));
        break;
    case 1:
        target = destination;
        delta.x = target.x - position.x;
        delta.y = 0.0f;
        delta.z = target.z - position.z;
        if (Vector3::CalcMagnitude(delta) < 0.1f)
            return 0;
        difference = static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(-delta.x, -delta.z) - static_cast<std::int16_t>(rotation.y));
        break;
    case 0: {
        target = destination;
        delta.x = target.x - position.x;
        delta.y = 0.0f;
        delta.z = target.z - position.z;
        const float distance = Vector3::CalcMagnitude(delta);
        if (mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0) * 0.55000001f > distance) {
            if (distance > 0.30000001f) {
                difference = static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(-delta.x, -delta.z));
                if (static_cast<std::int32_t>(std::fabs(static_cast<float>(difference - targetYaw))) > 28672) {
                    difference =
                        std::fabs(static_cast<float>(difference - rotation.y)) < std::fabs(static_cast<float>(targetYaw - rotation.y)) ? difference : targetYaw;
                } else {
                    difference = static_cast<std::int16_t>(targetYaw + (difference - targetYaw) / 2);
                }
            } else {
                difference = targetYaw;
            }
            target = position;
            target.x -= dc::sdk::SinFixed(difference) * 10.0f;
            target.z -= dc::sdk::CosFixed(difference) * 10.0f;
            difference = static_cast<std::int16_t>(difference - static_cast<std::int16_t>(rotation.y));
        } else {
            difference = static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(-delta.x, -delta.z) - static_cast<std::int16_t>(rotation.y));
        }
        break;
    }
    }
    if (difference > 28672 || difference < -28672)
        return 0;
    mtwkUpdateWithPosition(g_transitionWork, &target, 0x501);
    g_transitionWork->motionFlags |= 0x40000U;
    SHENMUE_COPY_TYPED.copyFlags |= MCF_LookSuppressed;
    return static_cast<std::uint8_t>(std::fabs(static_cast<float>(difference)) / 2048.0f);
}

int CopyUpdateLook(std::uint8_t pending) {
    Vector3 destination;
    if (!pending) {
        if (!(g_transitionWork->sequenceFlags & MSF_LookAt) && !SHENMUE_COPY_STATE.copyDelayFrames) {
            SHENMUE_COPY_STATE.copyDelayFrames =
                CopyRequestLook(SHENMUE_COPY_STATE.copySourcePosition, static_cast<std::int16_t>(SHENMUE_COPY_STATE.transitionStartFrame));
            if (SHENMUE_COPY_STATE.copyDelayFrames)
                return 0;
            return 1;
        }
        if (SHENMUE_COPY_STATE.copyDelayFrames) {
            --SHENMUE_COPY_STATE.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
            if (g_renderCallbackState >= 0 && SHENMUE_COPY_STATE.copyDelayFrames % 6 == 4)
                --SHENMUE_COPY_STATE.copyDelayFrames;
#endif
            return false;
        }
        return true;
    }
    if (!(g_transitionWork->sequenceFlags & MSF_LookAt) || (SHENMUE_COPY_STATE.copyFlags & MCF_LookSuppressed)) {
        if (SHENMUE_COPY_STATE.copyFlags & MCF_Unknown20000) {
            GetCharacterWorldPosition(g_transitionCharacter, &destination);
            destination.x += SHENMUE_COPY_STATE.copyDestinationPosition.x;
            destination.y += SHENMUE_COPY_STATE.copyDestinationPosition.y;
            destination.z += SHENMUE_COPY_STATE.copyDestinationPosition.z;
        } else {
            destination = SHENMUE_COPY_STATE.copyDestinationPosition;
        }
        CopyRequestLook(destination, static_cast<std::int16_t>(SHENMUE_COPY_STATE.transitionEndFrame));
    }
    return true;
}

int CopyBeginStep(std::uint8_t directional) {
    Vector3 position;
    Vector3 delta;
    Vector3i rotation;
    std::int16_t moveYaw, faceYaw;
    bool running;
    std::int32_t frames;
    std::uint16_t motion;
    float nearStride, rigScale, stride, distance, scale;
    int result = 0;
    GetCharacterWorldPosition(g_transitionCharacter, &position);
    GetCharacterWorldRotation(g_transitionCharacter, &rotation);
    if (SHENMUE_COPY_STATE.copyFlags & MCF_LookSuppressed) {
        mtwkUpdateWithPosition(g_transitionWork, 0, 0);
        mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
    }
    nearStride = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0) * 0.55000001f;
    if (directional) {
        distance = nearStride + nearStride;
        delta.x = -distance * dc::sdk::SinFixed(SHENMUE_COPY_STATE.copyTravelYaw);
        delta.y = 0.0f;
        delta.z = -distance * dc::sdk::CosFixed(SHENMUE_COPY_STATE.copyTravelYaw);
    } else {
        delta.x = SHENMUE_COPY_STATE.copySourcePosition.x - position.x;
        delta.y = 0.0f;
        delta.z = SHENMUE_COPY_STATE.copySourcePosition.z - position.z;
        distance = Vector3::CalcMagnitude(delta);
        SHENMUE_COPY_STATE.copyTravelYaw = distance > 1.1920929e-07f ? dc::sdk::ArcTan2Fixed(-delta.x, -delta.z) : rotation.y;
    }
    if (distance > nearStride || directional) {
        rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
        stride = rigScale * ((SHENMUE_COPY_STATE.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
        running = (SHENMUE_COPY_STATE.copyFlags & MCF_Running) != 0;
        motion = (SHENMUE_COPY_STATE.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_ANIMATION(4) : SHENMUE_COPY_ANIMATION(1);
        CopyChooseFinalFoot(*g_transitionWork, rotation.y, 1);
        if (std::fabs(static_cast<float>(static_cast<std::int16_t>(SHENMUE_COPY_STATE.copyTravelYaw - rotation.y))) < 20480.0f) {
            CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
            if (g_transitionHadMotion) {
                scale = 1.0f - std::fabs(static_cast<float>(static_cast<std::int16_t>(SHENMUE_COPY_STATE.copyTravelYaw - rotation.y))) * 0.30000001f / 20480.0f;
                position.x += scale * nearStride * (delta.x / distance);
                position.z += scale * nearStride * (delta.z / distance);
            }
            CopyPlayAt(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, 1, (SHENMUE_COPY_STATE.copyFlags & MCF_Running) ? 8 : 16);
            if (!directional)
                CopyAdjustStride(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, stride);
            *g_copyTransitionState = 5;
            SHENMUE_COPY_STATE.copyPhase = 1;
        } else {
            if (SHENMUE_COPY_STATE.copyFlags & MCF_LeadFoot) {
                moveYaw = SHENMUE_COPY_STATE.copyTravelYaw - 0x1000;
                faceYaw = rotation.y - 0x5000;
            } else {
                moveYaw = SHENMUE_COPY_STATE.copyTravelYaw + 0x1000;
                faceYaw = rotation.y + 0x5000;
            }
            if (g_transitionHadMotion) {
                scale = stride * 0.5f;
                position.x -= scale * dc::sdk::SinFixed(moveYaw);
                position.z -= scale * dc::sdk::CosFixed(moveYaw);
            }
            CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
            frames = (SHENMUE_COPY_STATE.copyFlags & MCF_Running) ? 8 : 16;
            CopyPlayAt(*g_transitionWork, position, faceYaw, motion, 1, frames);
            SHENMUE_COPY_STATE.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.60000002f);
            SHENMUE_COPY_STATE.copyDelayFrames = static_cast<std::uint8_t>(SHENMUE_COPY_STATE.copyDelayFrames * (1.0f / SHENMUE_COPY_STATE.motionScale));
            *g_copyTransitionState = 4;
            SHENMUE_COPY_STATE.copyPhase = 5;
        }
    } else {
        CopyChooseFinalFoot(*g_transitionWork, rotation.y, 0);
        SHENMUE_COPY_STATE.copyDelayFrames = 0;
        result = 1;
        *g_copyTransitionState = 2;
        SHENMUE_COPY_STATE.copyPhase = result;
    }
    return result;
}

int CopyFinishStep(std::uint8_t continueWalking) {
    Vector3 position;
    Vector3i rotation;
    std::int16_t difference, destinationYaw;
    std::int32_t frames;
    float scale;
    int finished = 0;
    switch (SHENMUE_COPY_TYPED.copyPhase) {
    case 1:
    default:
        if (SHENMUE_COPY_TYPED.copyDelayFrames) {
            --SHENMUE_COPY_TYPED.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
            if (g_renderCallbackState >= 0 && SHENMUE_COPY_TYPED.copyDelayFrames % 6 == 4)
                --SHENMUE_COPY_TYPED.copyDelayFrames;
#endif
            break;
        }
        SHENMUE_COPY_TYPED.copyStepState = 0;
        SHENMUE_COPY_TYPED.copyScaleCountdown = 0;
        SHENMUE_COPY_TYPED.copyStepsRemaining = 0;
        SHENMUE_COPY_TYPED.insideRectangleScale = 1.0f;
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        GetCharacterWorldRotation(g_transitionCharacter, &rotation);
        if (SHENMUE_COPY_TYPED.copyFlags & MCF_LookSuppressed) {
            mtwkUpdateWithPosition(g_transitionWork, 0, 0);
            mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
        }
        difference = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame - rotation.y);
        scale = ((SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 0.69999999f : 1.0f) * 0.69999999f;
        frames = 16;
        g_transitionWork->motionFlags |= 0x8000U;
        if (SHENMUE_COPY_TYPED.copyFlags & MCF_LeadFoot) {
            g_transitionWork->motionFlags &= ~0x10000U;
            if (difference > 0x2000) {
                destinationYaw = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame) - (difference - 0x2000);
                SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * scale);
            } else if (difference < -0x6000) {
                destinationYaw = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame) - (difference + 0x6000);
                SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * scale);
            } else {
                destinationYaw = SHENMUE_COPY_TYPED.transitionStartFrame;
                SHENMUE_COPY_TYPED.copyDelayFrames = 0;
            }
        } else {
            g_transitionWork->motionFlags |= 0x10000U;
            if (difference > 0x6000) {
                destinationYaw = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame) - (difference - 0x6000);
                SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * scale);
            } else if (difference < -0x2000) {
                destinationYaw = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame) - (difference + 0x2000);
                SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * scale);
            } else {
                destinationYaw = SHENMUE_COPY_TYPED.transitionStartFrame;
                SHENMUE_COPY_TYPED.copyDelayFrames = 0;
            }
        }
        SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(SHENMUE_COPY_TYPED.copyDelayFrames * (1.0f / SHENMUE_COPY_TYPED.motionScale));
        position.x = SHENMUE_COPY_TYPED.copySourcePosition.x;
        position.z = SHENMUE_COPY_TYPED.copySourcePosition.z;
        if (SHENMUE_COPY_TYPED.copyDelayFrames) {
            CopyPlayAt(*g_transitionWork, position, destinationYaw, SHENMUE_COPY_TYPED.defaultAnimations[0], 1, frames);
            SHENMUE_COPY_TYPED.copyPhase = 2;
        } else if (continueWalking) {
            SHENMUE_COPY_TYPED.copyTravelYaw = SHENMUE_COPY_TYPED.transitionStartFrame;
            CopySetLeadFoot(*g_transitionWork, 1,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1], 0,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) != 0);
            CopyPlayAt(*g_transitionWork, position, SHENMUE_COPY_TYPED.copyTravelYaw,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1], 1,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 8 : 16);
            *g_copyTransitionState = 5;
            SHENMUE_COPY_TYPED.copyPhase = 1;
        } else {
            if (SHENMUE_COPY_TYPED.copyFlags & MCF_Unknown1000) {
                if (SHENMUE_COPY_TYPED.copyFlags & MCF_Unknown2000) {
                    if (SHENMUE_COPY_TYPED.copyFlags & MCF_LeadFoot)
                        g_transitionWork->regionFlags[0] |= MRF_LeadFoot;
                    else
                        g_transitionWork->regionFlags[0] &= ~MRF_LeadFoot;
                } else if (SHENMUE_COPY_TYPED.copyFlags & MCF_Unknown80000)
                    g_transitionWork->regionFlags[0] |= MRF_LeadFoot;
                CopyPlayAt(*g_transitionWork, position, destinationYaw, SHENMUE_COPY_TYPED.defaultAnimations[5], 1, frames);
                if (SHENMUE_COPY_TYPED.copyLayerStartFrame > 0.0f)
                    g_transitionWork->pendingLayerStartFrame[0] = SHENMUE_COPY_TYPED.copyLayerStartFrame;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                SHENMUE_COPY_TYPED.copyFlags |= MCF_Unknown400000;
#endif
            } else
                CopyPlayAt(*g_transitionWork, position, destinationYaw, SHENMUE_COPY_TYPED.defaultAnimations[0], 1, frames);
            SHENMUE_COPY_TYPED.copyPhase = 3;
        }
        break;
    case 2:
        if (SHENMUE_COPY_TYPED.copyDelayFrames) {
            --SHENMUE_COPY_TYPED.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
            if (g_renderCallbackState >= 0 && SHENMUE_COPY_TYPED.copyDelayFrames % 6 == 4)
                --SHENMUE_COPY_TYPED.copyDelayFrames;
#endif
            break;
        }
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        GetCharacterWorldRotation(g_transitionCharacter, &rotation);
        CopyToggleLeadFoot(*g_transitionWork);
        position.x = SHENMUE_COPY_TYPED.copySourcePosition.x;
        position.z = SHENMUE_COPY_TYPED.copySourcePosition.z;
        if (continueWalking) {
            SHENMUE_COPY_TYPED.copyTravelYaw = SHENMUE_COPY_TYPED.transitionStartFrame;
            CopySetLeadFoot(*g_transitionWork, 1,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1], 0,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) != 0);
            CopyPlayAt(*g_transitionWork, position, SHENMUE_COPY_TYPED.copyTravelYaw,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1], 1,
                (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 8 : 16);
            *g_copyTransitionState = 5;
            SHENMUE_COPY_TYPED.copyPhase = 1;
        } else {
            CopySetLeadFoot(*g_transitionWork, 1, 0, 0, 0);
            if (SHENMUE_COPY_TYPED.copyFlags & MCF_Unknown1000) {
                if (SHENMUE_COPY_TYPED.copyFlags & MCF_Unknown2000) {
                    if (SHENMUE_COPY_TYPED.copyFlags & MCF_LeadFoot)
                        g_transitionWork->regionFlags[0] |= MRF_LeadFoot;
                    else
                        g_transitionWork->regionFlags[0] &= ~MRF_LeadFoot;
                } else if (SHENMUE_COPY_TYPED.copyFlags & MCF_Unknown80000)
                    g_transitionWork->regionFlags[0] |= MRF_LeadFoot;
                CopyPlayAt(*g_transitionWork, position, static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame),
                    SHENMUE_COPY_TYPED.defaultAnimations[5], 1, 16);
                if (SHENMUE_COPY_TYPED.copyLayerStartFrame > 0.0f)
                    g_transitionWork->pendingLayerStartFrame[0] = SHENMUE_COPY_TYPED.copyLayerStartFrame;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                SHENMUE_COPY_TYPED.copyFlags |= MCF_Unknown400000;
#endif
            } else
                CopyPlayAt(*g_transitionWork, position, static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame),
                    SHENMUE_COPY_TYPED.defaultAnimations[0], 1, 16);
            SHENMUE_COPY_STATE.copyPhase = 3;
        }
        break;
    case 3:
        if (!(g_transitionWork->regionFlags[0] & MRF_Transition)) {
            *g_copyTransitionState = 6;
            finished = 1;
        }
        break;
    }
    return finished;
}

std::int32_t CopyTranslateStep() {
    Vector3 position;
    Vector3 delta;
    Vector3i rotation;
    std::int16_t difference, yaw;
    bool running;
    std::int32_t frames;
    std::uint16_t motion;
    float rigScale, stride, distance;
    switch (SHENMUE_COPY_TYPED.copyPhase) {
    case 1:
    default:
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        GetCharacterWorldRotation(g_transitionCharacter, &rotation);
        SHENMUE_COPY_TYPED.transitionStartFrame = static_cast<std::int16_t>(rotation.y);
        delta.x = SHENMUE_COPY_TYPED.copySourcePosition.x - position.x;
        delta.y = 0.0f;
        delta.z = SHENMUE_COPY_TYPED.copySourcePosition.z - position.z;
        distance = Vector3::CalcMagnitude(delta);
        SHENMUE_COPY_TYPED.copyTravelYaw = distance > 1.1920929e-07f ? dc::sdk::ArcTan2Fixed(-delta.x, -delta.z) : static_cast<std::int16_t>(rotation.y);
        CopyChooseFinalFoot(*g_transitionWork, rotation.y, 1);
        rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
        stride = rigScale * ((SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
        if ((SHENMUE_COPY_TYPED.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == (MCF_LeadFoot | MCF_SampledLeadFoot) ||
            !(SHENMUE_COPY_TYPED.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot))) {
            frames = CopyStrideFrames();
            running = (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) != 0;
            motion =
                (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1];
            CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
            difference = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.copyTravelYaw - static_cast<std::int16_t>(rotation.y));
            if (difference > 0x5000 || difference < -0x5000) {
                if (distance > stride) {
                    position.x += delta.x * (stride / distance);
                    position.z += delta.z * (stride / distance);
                } else {
                    position.x += delta.x;
                    position.z += delta.z;
                }
                yaw = static_cast<std::int16_t>(rotation.y);
                SHENMUE_COPY_TYPED.copyOperationState = 5;
                SHENMUE_COPY_TYPED.copyPhase = 1;
            } else if (distance > stride) {
                if (distance > stride + stride) {
                    position.x += delta.x * (stride / distance);
                    position.z += delta.z * (stride / distance);
                } else {
                    position.x += delta.x * 0.5f;
                    position.z += delta.z * 0.5f;
                }
                yaw = SHENMUE_COPY_TYPED.copyTravelYaw;
                SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.60000002f);
                SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(SHENMUE_COPY_TYPED.copyDelayFrames * (1.0f / SHENMUE_COPY_TYPED.motionScale));
                SHENMUE_COPY_TYPED.copyFlags = SHENMUE_COPY_TYPED.copyFlags | MCF_TurnStepPending;
                motion = SHENMUE_COPY_TYPED.defaultAnimations[1];
                SHENMUE_COPY_TYPED.copyPhase = 3;
            } else {
                position.x += delta.x;
                position.z += delta.z;
                yaw = static_cast<std::int16_t>(rotation.y);
                SHENMUE_COPY_TYPED.copyOperationState = 5;
                SHENMUE_COPY_TYPED.copyPhase = 1;
            }
            CopyPlayAt(*g_transitionWork, position, yaw, motion, 1, frames);
            if (SHENMUE_COPY_TYPED.copyFlags & MCF_LookSuppressed) {
                mtwkUpdateWithPosition(g_transitionWork, 0, 0);
                mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
            }
            return false;
        }
        CopyToggleLeadFoot(*g_transitionWork);
        running = false;
        motion = SHENMUE_COPY_TYPED.defaultAnimations[1];
        frames = 16;
        CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
        difference = static_cast<std::int16_t>(SHENMUE_COPY_TYPED.copyTravelYaw - static_cast<std::int16_t>(rotation.y));
        if (difference > 0x5000 || difference < -0x5000) {
            yaw = static_cast<std::int16_t>(rotation.y);
            SHENMUE_COPY_TYPED.copyPhase = 3;
        } else if (distance > stride) {
            position.x -= 0.2f * dc::sdk::SinFixed(rotation.y);
            position.z -= 0.2f * dc::sdk::CosFixed(rotation.y);
            yaw = SHENMUE_COPY_TYPED.copyTravelYaw;
            SHENMUE_COPY_TYPED.copyPhase = 2;
        } else {
            yaw = static_cast<std::int16_t>(rotation.y);
            SHENMUE_COPY_TYPED.copyPhase = 3;
        }
        CopyPlayAt(*g_transitionWork, position, yaw, motion, 1, frames);
        SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.60000002f);
        SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(SHENMUE_COPY_TYPED.copyDelayFrames * (1.0f / SHENMUE_COPY_TYPED.motionScale));
        break;
    case 2:
        if (SHENMUE_COPY_TYPED.copyDelayFrames) {
            --SHENMUE_COPY_TYPED.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
            if (g_renderCallbackState >= 0 && SHENMUE_COPY_TYPED.copyDelayFrames % 6 == 4)
                --SHENMUE_COPY_TYPED.copyDelayFrames;
#endif
            break;
        }
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        delta.x = SHENMUE_COPY_TYPED.copySourcePosition.x - position.x;
        delta.y = 0.0f;
        delta.z = SHENMUE_COPY_TYPED.copySourcePosition.z - position.z;
        distance = Vector3::CalcMagnitude(delta);
        CopyToggleLeadFoot(*g_transitionWork);
        rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
        stride = rigScale * ((SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
        frames = CopyStrideFrames();
        running = false;
        motion = SHENMUE_COPY_TYPED.defaultAnimations[1];
        CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
        if (distance > stride + stride) {
            position.x += delta.x * (stride / distance);
            position.z += delta.z * (stride / distance);
        } else {
            position.x += delta.x * 0.5f;
            position.z += delta.z * 0.5f;
        }
        SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.60000002f);
        SHENMUE_COPY_TYPED.copyDelayFrames = static_cast<std::uint8_t>(SHENMUE_COPY_TYPED.copyDelayFrames * (1.0f / SHENMUE_COPY_TYPED.motionScale));
        SHENMUE_COPY_TYPED.copyFlags = SHENMUE_COPY_TYPED.copyFlags | MCF_TurnStepPending;
        CopyPlayAt(*g_transitionWork, position, SHENMUE_COPY_TYPED.copyTravelYaw, motion, 1, frames);
        SHENMUE_COPY_TYPED.copyPhase = 3;
        break;
    case 3:
        if (SHENMUE_COPY_TYPED.copyDelayFrames) {
            --SHENMUE_COPY_TYPED.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
            if (g_renderCallbackState >= 0 && SHENMUE_COPY_TYPED.copyDelayFrames % 6 == 4)
                --SHENMUE_COPY_TYPED.copyDelayFrames;
#endif
            break;
        }
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        delta.x = SHENMUE_COPY_TYPED.copySourcePosition.x - position.x;
        delta.y = 0.0f;
        delta.z = SHENMUE_COPY_TYPED.copySourcePosition.z - position.z;
        distance = Vector3::CalcMagnitude(delta);
        CopyToggleLeadFoot(*g_transitionWork);
        rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
        stride = rigScale * ((SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
        running = (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) != 0;
        frames = CopyStrideFrames();
        motion = (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1];
        CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
        if (distance > stride) {
            distance = stride / distance;
            delta.x *= distance;
            delta.z *= distance;
        }
        if (SHENMUE_COPY_TYPED.copyFlags & MCF_TurnStepPending) {
            delta.x -= 0.2f * dc::sdk::SinFixed(static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame));
            delta.z -= 0.2f * dc::sdk::CosFixed(static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame));
        }
        distance = Vector3::CalcMagnitude(delta);
        if (distance > stride) {
            distance = stride / distance;
            position.x += delta.x * distance;
            position.z += delta.z * distance;
        } else {
            position.x += delta.x;
            position.z += delta.z;
        }
        CopyPlayAt(*g_transitionWork, position, static_cast<std::int16_t>(SHENMUE_COPY_TYPED.transitionStartFrame), motion, 1, frames);
        if (SHENMUE_COPY_TYPED.copyFlags & MCF_LookSuppressed) {
            mtwkUpdateWithPosition(g_transitionWork, 0, 0);
            mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
        }
        SHENMUE_COPY_TYPED.copyFlags = SHENMUE_COPY_TYPED.copyFlags & ~MCF_TurnStepPending;
        SHENMUE_COPY_TYPED.copyOperationState = 5;
        SHENMUE_COPY_TYPED.copyPhase = 1;
        break;
    }
    return false;
}

int CopyTurnStep(std::uint8_t towardPosition) {
    Vector3 position;
    Vector3 delta;
    Vector3i rotation;
    std::int16_t difference, moveYaw, faceYaw;
    bool running;
    std::int32_t frames;
    std::uint16_t motion;
    float rigScale, stride, scale, distance;
    std::int32_t loop = 1;
    do {
        switch (SHENMUE_COPY_STATE.copyPhase) {
        case 1:
        default:
            g_transitionWork->copyStepState = 0;
            g_transitionWork->copyScaleCountdown = 0;
            g_transitionWork->copyStepsRemaining = 0;
            GetCharacterWorldPosition(g_transitionCharacter, &position);
            GetCharacterWorldRotation(g_transitionCharacter, &rotation);
            if (towardPosition) {
                delta.x = SHENMUE_COPY_STATE.copySourcePosition.x - position.x;
                delta.y = 0.0f;
                delta.z = SHENMUE_COPY_STATE.copySourcePosition.z - position.z;
                const float magnitude = Vector3::CalcMagnitude(delta);
                SHENMUE_COPY_STATE.copyTravelYaw = magnitude > 1.1920929e-07f ? dc::sdk::ArcTan2Fixed(-delta.x, -delta.z) : rotation.y;
            }
            difference = static_cast<std::int16_t>(SHENMUE_COPY_STATE.copyTravelYaw - rotation.y);
            if (std::fabs(static_cast<float>(difference)) >= 4096.0f)
                SHENMUE_COPY_STATE.copyPhase = 3;
            else if (SHENMUE_COPY_STATE.insideRectangleScale < 1.0f)
                SHENMUE_COPY_STATE.copyPhase = 3;
            else {
                const std::uint8_t gait = ClassifyCurrentLocomotionPhase(g_transitionWork);
                if (!gait || (gait == 2 && !(SHENMUE_COPY_STATE.copyFlags & MCF_AlternateLocomotion)) ||
                    (gait == 1 && (SHENMUE_COPY_STATE.copyFlags & MCF_AlternateLocomotion)))
                    SHENMUE_COPY_STATE.copyPhase = 3;
                else {
                    SHENMUE_COPY_STATE.copyDelayFrames = (SHENMUE_COPY_STATE.copyFlags & MCF_Running) ? 3 : 6;
                    SHENMUE_COPY_STATE.copyDelayFrames =
                        static_cast<std::uint8_t>(SHENMUE_COPY_STATE.copyDelayFrames * (1.0f / SHENMUE_COPY_STATE.motionScale));
                    SHENMUE_COPY_STATE.copyPhase = 2;
                }
            }
            break;
        case 2:
            if (SHENMUE_COPY_STATE.copyFlags & MCF_LookSuppressed) {
                mtwkUpdateWithPosition(g_transitionWork, 0, 0);
                mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
            }
            if (SHENMUE_COPY_STATE.copyDelayFrames) {
                GetCharacterWorldRotation(g_transitionCharacter, &rotation);
                rotation.y += static_cast<std::int16_t>(SHENMUE_COPY_STATE.copyTravelYaw - rotation.y) / SHENMUE_COPY_STATE.copyDelayFrames;
                charaSetWorldRot(g_transitionCharacter, rotation);
                --SHENMUE_COPY_STATE.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
                if (g_renderCallbackState >= 0 && SHENMUE_COPY_STATE.copyDelayFrames % 6 == 4)
                    --SHENMUE_COPY_STATE.copyDelayFrames;
#endif
            } else {
                *g_copyTransitionState = 5;
                SHENMUE_COPY_STATE.copyPhase = 1;
            }
            loop = 0;
            break;
        case 3:
            CopyChooseFinalFoot(*g_transitionWork, rotation.y, 1);
            difference = static_cast<std::int16_t>(SHENMUE_COPY_STATE.copyTravelYaw - rotation.y);
            running = (SHENMUE_COPY_STATE.copyFlags & MCF_Running) != 0;
            frames = CopyStepFrames();
            rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
            stride = rigScale * ((SHENMUE_COPY_STATE.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
            motion = (SHENMUE_COPY_STATE.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_ANIMATION(4) : SHENMUE_COPY_ANIMATION(1);
            if ((SHENMUE_COPY_STATE.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == (MCF_LeadFoot | MCF_SampledLeadFoot) ||
                (SHENMUE_COPY_STATE.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == 0) {
                if (std::fabs(static_cast<float>(difference)) < 20480.0f) {
                    CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
                    if (g_transitionHadMotion) {
                        scale = 1.0f - std::fabs(static_cast<float>(difference)) * 0.30000001f / 20480.0f;
                        position.x -= scale * stride * dc::sdk::SinFixed(SHENMUE_COPY_STATE.copyTravelYaw);
                        position.z -= scale * stride * dc::sdk::CosFixed(SHENMUE_COPY_STATE.copyTravelYaw);
                    }
                    CopyPlayAt(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, 1, frames);
                    if (towardPosition)
                        CopyAdjustStride(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, stride);
                    if (SHENMUE_COPY_STATE.copyFlags & MCF_LookSuppressed) {
                        mtwkUpdateWithPosition(g_transitionWork, 0, 0);
                        mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
                    }
                    *g_copyTransitionState = 5;
                    SHENMUE_COPY_STATE.copyPhase = 1;
                } else {
                    CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
                    if (!running) {
                        if (SHENMUE_COPY_STATE.copyFlags & MCF_LeadFoot) {
                            moveYaw = SHENMUE_COPY_STATE.copyTravelYaw - 0x1000;
                            faceYaw = rotation.y - 0x5000;
                        } else {
                            moveYaw = SHENMUE_COPY_STATE.copyTravelYaw + 0x1000;
                            faceYaw = rotation.y + 0x5000;
                        }
                        if (g_transitionHadMotion) {
                            distance = stride * 0.5f;
                            position.x -= distance * dc::sdk::SinFixed(moveYaw);
                            position.z -= distance * dc::sdk::CosFixed(moveYaw);
                        }
                        CopyPlayAt(*g_transitionWork, position, faceYaw, motion, 1, frames);
                        SHENMUE_COPY_STATE.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.60000002f);
                        SHENMUE_COPY_STATE.copyDelayFrames =
                            static_cast<std::uint8_t>(SHENMUE_COPY_STATE.copyDelayFrames * (1.0f / SHENMUE_COPY_STATE.motionScale));
                        SHENMUE_COPY_STATE.copyPhase = 5;
                    } else {
                        if (g_transitionHadMotion) {
                            distance = stride * 0.5f;
                            position.x -= distance * dc::sdk::SinFixed(rotation.y);
                            position.z -= distance * dc::sdk::CosFixed(rotation.y);
                        }
                        CopyPlayAt(*g_transitionWork, position, rotation.y, motion, 1, frames);
                        SHENMUE_COPY_STATE.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.60000002f);
                        SHENMUE_COPY_STATE.copyDelayFrames =
                            static_cast<std::uint8_t>(SHENMUE_COPY_STATE.copyDelayFrames * (1.0f / SHENMUE_COPY_STATE.motionScale));
                        SHENMUE_COPY_STATE.copyPhase = 4;
                    }
                }
            } else {
                CopyToggleLeadFoot(*g_transitionWork);
                CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
                if (std::fabs(static_cast<float>(difference)) < 8192.0f) {
                    if (g_transitionHadMotion) {
                        scale = 1.0f - std::fabs(static_cast<float>(difference)) * 0.30000001f / 8192.0f;
                        position.x -= scale * stride * dc::sdk::SinFixed(SHENMUE_COPY_STATE.copyTravelYaw);
                        position.z -= scale * stride * dc::sdk::CosFixed(SHENMUE_COPY_STATE.copyTravelYaw);
                    }
                    CopyPlayAt(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, 1, frames);
                    if (towardPosition)
                        CopyAdjustStride(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, stride);
                    if (SHENMUE_COPY_STATE.copyFlags & MCF_LookSuppressed) {
                        mtwkUpdateWithPosition(g_transitionWork, 0, 0);
                        mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
                    }
                    *g_copyTransitionState = 5;
                    SHENMUE_COPY_STATE.copyPhase = 1;
                } else {
                    if (SHENMUE_COPY_STATE.copyFlags & MCF_LeadFoot)
                        faceYaw = rotation.y + 0x2000;
                    else
                        faceYaw = rotation.y - 0x2000;
                    if (g_transitionHadMotion) {
                        distance = stride * 0.60000002f;
                        position.x -= distance * dc::sdk::SinFixed(rotation.y);
                        position.z -= distance * dc::sdk::CosFixed(rotation.y);
                    }
                    CopyPlayAt(*g_transitionWork, position, faceYaw, motion, 1, frames);
                    SHENMUE_COPY_STATE.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.60000002f);
                    SHENMUE_COPY_STATE.copyDelayFrames =
                        static_cast<std::uint8_t>(SHENMUE_COPY_STATE.copyDelayFrames * (1.0f / SHENMUE_COPY_STATE.motionScale));
                    SHENMUE_COPY_STATE.copyPhase = 5;
                }
            }
            loop = 0;
            break;
        case 4:
            if (SHENMUE_COPY_STATE.copyDelayFrames) {
                --SHENMUE_COPY_STATE.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
                if (g_renderCallbackState >= 0 && SHENMUE_COPY_STATE.copyDelayFrames % 6 == 4)
                    --SHENMUE_COPY_STATE.copyDelayFrames;
#endif
            } else {
                CopyToggleLeadFoot(*g_transitionWork);
                GetCharacterWorldPosition(g_transitionCharacter, &position);
                GetCharacterWorldRotation(g_transitionCharacter, &rotation);
                running = (SHENMUE_COPY_STATE.copyFlags & MCF_Running) != 0;
                frames = CopyStepFrames();
                rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
                stride = rigScale * ((SHENMUE_COPY_STATE.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
                motion = (SHENMUE_COPY_STATE.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_ANIMATION(4) : SHENMUE_COPY_ANIMATION(1);
                if (towardPosition) {
                    delta.x = SHENMUE_COPY_STATE.copySourcePosition.x - position.x;
                    delta.y = 0.0f;
                    delta.z = SHENMUE_COPY_STATE.copySourcePosition.z - position.z;
                    const float magnitude = Vector3::CalcMagnitude(delta);
                    SHENMUE_COPY_STATE.copyTravelYaw = magnitude > 1.1920929e-07f ? dc::sdk::ArcTan2Fixed(-delta.x, -delta.z) : rotation.y;
                }
                if (SHENMUE_COPY_STATE.copyFlags & MCF_LeadFoot) {
                    moveYaw = SHENMUE_COPY_STATE.copyTravelYaw + 0x1800;
                    faceYaw = rotation.y + 0x2000;
                } else {
                    moveYaw = SHENMUE_COPY_STATE.copyTravelYaw - 0x1800;
                    faceYaw = rotation.y - 0x2000;
                }
                CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
                if (g_transitionHadMotion) {
                    distance = stride * 0.2f;
                    position.x -= distance * dc::sdk::SinFixed(moveYaw);
                    position.z -= distance * dc::sdk::CosFixed(moveYaw);
                }
                CopyPlayAt(*g_transitionWork, position, faceYaw, motion, 1, frames);
                SHENMUE_COPY_STATE.copyDelayFrames = static_cast<std::uint8_t>(static_cast<float>(frames) * 0.30000001f);
                SHENMUE_COPY_STATE.copyDelayFrames = static_cast<std::uint8_t>(SHENMUE_COPY_STATE.copyDelayFrames * (1.0f / SHENMUE_COPY_STATE.motionScale));
                SHENMUE_COPY_STATE.copyPhase = 5;
            }
            loop = 0;
            break;
        case 5:
            if (SHENMUE_COPY_STATE.copyDelayFrames) {
                --SHENMUE_COPY_STATE.copyDelayFrames;
#if defined(SHENMUE_TARGET_S2_DC_EU)
                if (g_renderCallbackState >= 0 && SHENMUE_COPY_STATE.copyDelayFrames % 6 == 4)
                    --SHENMUE_COPY_STATE.copyDelayFrames;
#endif
            } else {
                CopyToggleLeadFoot(*g_transitionWork);
                GetCharacterWorldPosition(g_transitionCharacter, &position);
                GetCharacterWorldRotation(g_transitionCharacter, &rotation);
                difference = static_cast<std::int16_t>(SHENMUE_COPY_STATE.copyTravelYaw - rotation.y);
                running = (SHENMUE_COPY_STATE.copyFlags & MCF_Running) != 0;
                frames = CopyStepFrames();
                rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
                stride = rigScale * ((SHENMUE_COPY_STATE.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
                motion = (SHENMUE_COPY_STATE.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_ANIMATION(4) : SHENMUE_COPY_ANIMATION(1);
                if (towardPosition) {
                    delta.x = SHENMUE_COPY_STATE.copySourcePosition.x - position.x;
                    delta.y = 0.0f;
                    delta.z = SHENMUE_COPY_STATE.copySourcePosition.z - position.z;
                    const float magnitude = Vector3::CalcMagnitude(delta);
                    SHENMUE_COPY_STATE.copyTravelYaw = magnitude > 1.1920929e-07f ? dc::sdk::ArcTan2Fixed(-delta.x, -delta.z) : rotation.y;
                }
                CopySetLeadFoot(*g_transitionWork, 1, motion, 0, running);
                if (g_transitionHadMotion) {
                    scale = 1.0f - std::fabs(static_cast<float>(difference)) * 0.30000001f / 24576.0f;
                    position.x -= scale * stride * dc::sdk::SinFixed(SHENMUE_COPY_STATE.copyTravelYaw);
                    position.z -= scale * stride * dc::sdk::CosFixed(SHENMUE_COPY_STATE.copyTravelYaw);
                }
                CopyPlayAt(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, 1, frames);
                if (towardPosition)
                    CopyAdjustStride(*g_transitionWork, position, SHENMUE_COPY_STATE.copyTravelYaw, motion, stride);
                if (SHENMUE_COPY_STATE.copyFlags & MCF_LookSuppressed) {
                    mtwkUpdateWithPosition(g_transitionWork, 0, 0);
                    mtwkUpdateWithPosition(g_transitionWork, 0, 0x304);
                }
                *g_copyTransitionState = 5;
                SHENMUE_COPY_STATE.copyPhase = 1;
            }
            loop = 0;
            break;
        }
    } while (loop);
    return false;
}

int CopyContinueStep(std::uint8_t stopAtYaw, std::uint8_t recheck) {
    Vector3 position;
    Vector3 offset;
    Vector3 delta;
    Vector3i rotation;
    float distance, stride, rigScale;
    std::int32_t frames;
    std::int32_t loop = 1;
    bool result = false;
    do {
        switch (SHENMUE_COPY_TYPED.copyPhase) {
        case 1:
        default:
            if (!(g_transitionWork->regionFlags[0] & MRF_Transition)) {
                if ((SHENMUE_COPY_TYPED.copyFlags & (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) == (MCF_ExtraStepRequested | MCF_ExtraStepComplete))
                    SHENMUE_COPY_TYPED.copyPhase = 3;
                else
                    SHENMUE_COPY_TYPED.copyPhase = 2;
                break;
            }
            do {
                if (!(g_transitionWork->motionFlags & 0x8000U))
                    CopyRequestFootEvent(*g_transitionWork);
            } while (0);
            if (CopyReachedStepWindow(*g_transitionWork,
                    (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1])) {
                SHENMUE_COPY_TYPED.copyPhase = 4;
                result = true;
            }
            loop = 0;
            break;
        case 2:
            if (SHENMUE_COPY_TYPED.copyScaleCountdown)
                CopyAdvanceScale(*g_transitionWork);
            if (CopyReachedStepWindow(*g_transitionWork,
                    (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1])) {
                SHENMUE_COPY_TYPED.copyPhase = 4;
                result = true;
            }
            loop = 0;
            break;
        case 3:
            GetCharacterWorldPosition(g_transitionCharacter, &position);
            GetCharacterWorldRotation(g_transitionCharacter, &rotation);
            offset.x = SHENMUE_COPY_TYPED.copySplinePosition.x - position.x;
            offset.y = 0.0f;
            offset.z = SHENMUE_COPY_TYPED.copySplinePosition.z - position.z;
            CopyLocalOffset(rotation.y, offset, delta);
            if (delta.z > 0.050000001f) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
                if (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) {
                    SHENMUE_COPY_TYPED.copySplineFrame += 4;
                    if (g_renderCallbackState == 2 || g_renderCallbackState == 4)
                        SHENMUE_COPY_TYPED.copySplineFrame += 2;
                } else {
                    SHENMUE_COPY_TYPED.copySplineFrame += 2;
                    if (g_renderCallbackState == 3)
                        SHENMUE_COPY_TYPED.copySplineFrame += 2;
                }
#else
                if (SHENMUE_COPY_TYPED.copyFlags & MCF_Running)
                    SHENMUE_COPY_TYPED.copySplineFrame += 4;
                else
                    SHENMUE_COPY_TYPED.copySplineFrame += 2;
#endif
                if (SHENMUE_COPY_TYPED.copySplineFrame > 123) {
                    SHENMUE_COPY_TYPED.copyFlags &= ~MCF_ExtraStepRequested;
                    SHENMUE_COPY_TYPED.copyPhase = 2;
                } else {
                    MotionCopyState *copy;
                    delta = (copy = &SHENMUE_COPY_TYPED)->copySplinePosition;
                    InterpolateNpcSplineNormalized(copy->copySplinePoints, 5, copy->copySplineFrame, &copy->copySplinePosition);
                    delta.x = SHENMUE_COPY_TYPED.copySplinePosition.x - delta.x;
                    delta.z = SHENMUE_COPY_TYPED.copySplinePosition.z - delta.z;
                    if (!(std::fabs(delta.x) < 0.001f) || !(std::fabs(delta.z) < 0.001f)) {
                        rotation.y = dc::sdk::ArcTan2Fixed(-delta.x, -delta.z);
                        charaSetWorldRot(g_transitionCharacter, rotation);
                    }
                }
            }
            if (CopyReachedStepWindow(*g_transitionWork,
                    (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? SHENMUE_COPY_TYPED.defaultAnimations[4] : SHENMUE_COPY_TYPED.defaultAnimations[1])) {
                SHENMUE_COPY_TYPED.copyPhase = 4;
                result = true;
            }
            loop = 0;
            break;
        case 4:
            GetCharacterWorldPosition(g_transitionCharacter, &position);
            GetCharacterWorldRotation(g_transitionCharacter, &rotation);
            offset.x = SHENMUE_COPY_TYPED.copySourcePosition.x - position.x;
            offset.y = 0.0f;
            offset.z = SHENMUE_COPY_TYPED.copySourcePosition.z - position.z;
            distance = Vector3::CalcMagnitude(offset);
            rigScale = mtwkGetScaleFactorFor(g_transitionWork->rigBoneId, 8, 0);
            stride = rigScale * ((SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 1.2f : 0.55000001f);
            SHENMUE_COPY_TYPED.copyPhase = 1;
            if (SHENMUE_COPY_TYPED.copyStepState == 2) {
                CopyChooseFinalFoot(*g_transitionWork, rotation.y, 2);
                CopySetLeadFoot(*g_transitionWork, 1,
                    (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] :
                                                                               SHENMUE_COPY_TYPED.defaultAnimations[1],
                    0, (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) != 0);
                position.x -= dc::sdk::SinFixed(rotation.y) * SHENMUE_COPY_TYPED.copyExtraStepDistance;
                position.z -= dc::sdk::CosFixed(rotation.y) * SHENMUE_COPY_TYPED.copyExtraStepDistance;
                CopyPlayAt(*g_transitionWork, position, rotation.y,
                    (SHENMUE_COPY_TYPED.copyFlags & MCF_AlternateLocomotion) ? SHENMUE_COPY_TYPED.defaultAnimations[4] :
                                                                               SHENMUE_COPY_TYPED.defaultAnimations[1],
                    1, (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 5 : 11);
                if (SHENMUE_COPY_TYPED.insideRectangleScale < 1.0f) {
                    mtwkSetRigScale(g_transitionWork, SHENMUE_COPY_TYPED.insideRectangleScale);
                    mtwkSetSpeed(g_transitionWork, (1.4f - SHENMUE_COPY_TYPED.insideRectangleScale * 0.40000001f) * SHENMUE_COPY_TYPED.motionScale, LowerBody);
                }
                SHENMUE_COPY_TYPED.copyStepState = 1;
                loop = 0;
                break;
            }
            if (!SHENMUE_COPY_TYPED.copyStepState)
                CopyAdjustStride(*g_transitionWork, position, rotation.y, g_transitionWork->currentMotionId[0], stride);
            else if (SHENMUE_COPY_TYPED.copyStepsRemaining && !(g_transitionWork->regionFlags[0] & MRF_Transition)) {
                --SHENMUE_COPY_TYPED.copyStepsRemaining;
#if defined(SHENMUE_TARGET_S2_DC_EU)
                if (g_renderCallbackState >= 0 && SHENMUE_COPY_TYPED.copyStepsRemaining % 6 == 4)
                    --SHENMUE_COPY_TYPED.copyStepsRemaining;
#endif
            }
            if ((SHENMUE_COPY_TYPED.copyFlags & (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) == (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) {
                loop = 0;
                break;
            }
            if (stride > distance && !SHENMUE_COPY_TYPED.copyStepsRemaining) {
                if (!(g_transitionWork->sequenceFlags & MSF_LookAt) && !(SHENMUE_COPY_TYPED.copyFlags & MCF_LookSuppressed))
                    CopyUpdateLook(false);
                if (stopAtYaw) {
                    SHENMUE_COPY_TYPED.copyOperationState = 4;
                    SHENMUE_COPY_TYPED.copyPhase = 1;
                    SHENMUE_COPY_TYPED.copyTravelYaw = SHENMUE_COPY_TYPED.transitionStartFrame;
                    result = true;
                    loop = 0;
                    break;
                }
                SHENMUE_COPY_TYPED.copyTravelYaw = distance > 1.1920929e-07f ? dc::sdk::ArcTan2Fixed(-offset.x, -offset.z) : rotation.y;
                CopyChooseFinalFoot(*g_transitionWork, rotation.y, 0);
                if ((SHENMUE_COPY_TYPED.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot)) == (MCF_LeadFoot | MCF_SampledLeadFoot) ||
                    !(SHENMUE_COPY_TYPED.copyFlags & (MCF_LeadFoot | MCF_SampledLeadFoot))) {
                    SHENMUE_COPY_TYPED.copyDelayFrames = 0;
                    SHENMUE_COPY_TYPED.copyOperationState = 2;
                    SHENMUE_COPY_TYPED.copyPhase = 1;
                } else {
                    CopyToggleLeadFoot(*g_transitionWork);
                    CopySetLeadFoot(*g_transitionWork, 1, 0, 0, 0);
                    position.x = (position.x + SHENMUE_COPY_TYPED.copySourcePosition.x) * 0.5f;
                    position.z = (position.z + SHENMUE_COPY_TYPED.copySourcePosition.z) * 0.5f;
                    frames = (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 8 : 16;
                    CopyPlayAt(*g_transitionWork, position, rotation.y, SHENMUE_COPY_TYPED.defaultAnimations[0], 1, frames);
                    SHENMUE_COPY_TYPED.copyDelayFrames = frames - 1;
                    SHENMUE_COPY_TYPED.copyDelayFrames =
                        static_cast<std::uint8_t>(SHENMUE_COPY_TYPED.copyDelayFrames * (1.0f / SHENMUE_COPY_TYPED.motionScale));
                    CopyToggleLeadFoot(*g_transitionWork);
                    SHENMUE_COPY_TYPED.copyOperationState = 2;
                    SHENMUE_COPY_TYPED.copyPhase = 1;
                }
                result = true;
                loop = 0;
                break;
            }
            if (!recheck) {
                CopyLocalOffset(rotation.y, offset, delta);
                if (delta.z > 0.2f) {
                    if (stopAtYaw) {
                        SHENMUE_COPY_TYPED.copyOperationState = 4;
                        SHENMUE_COPY_TYPED.copyPhase = 1;
                        SHENMUE_COPY_TYPED.copyTravelYaw = SHENMUE_COPY_TYPED.transitionStartFrame;
                        result = true;
                        loop = 0;
                        break;
                    }
                    CopyChooseFinalFoot(*g_transitionWork, rotation.y, 2);
                    CopySetLeadFoot(*g_transitionWork, 1, 0, 0, 0);
                    CopyPlayAt(*g_transitionWork, position, rotation.y, SHENMUE_COPY_TYPED.defaultAnimations[0], 1,
                        (SHENMUE_COPY_TYPED.copyFlags & MCF_Running) ? 8 : 16);
                    SHENMUE_COPY_TYPED.copyDelayFrames = 0;
                    SHENMUE_COPY_TYPED.copyOperationState = 2;
                    SHENMUE_COPY_TYPED.copyPhase = 3;
                    result = true;
                }
            }
            loop = 0;
            break;
        }
    } while (loop);
    return result;
}

// @verified - d
bool CopyRetryUnlessArrived() {
    if (SHENMUE_COPY_STATE.copyFlags & MCF_LookPending) {
        SHENMUE_COPY_STATE.copyOperationState = 1;
        return true;
    }
    Vector3 position;
    GetCharacterWorldPosition(g_transitionCharacter, &position);
    position.x = SHENMUE_COPY_STATE.copySourcePosition.x - position.x;
    position.y = 0.0f;
    position.z = SHENMUE_COPY_STATE.copySourcePosition.z - position.z;
    if (Vector3::CalcMagnitude(position) > 0.1f) {
        SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) |= MCF_Persistent;
        if (!(SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & 0x10U)) {
            SHENMUE_COPY_STATE.copyOperationState = 1;
            return true;
        }
    }
    return false;
}

std::int32_t UpdateCopyToPosition() {
    std::uint8_t next = 1;
    bool result = false;
    Vector3 position;
    Vector3i rotation;
    do {
        switch (SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState)) {
        case 6:
        default:
            if (!CopyRetryUnlessArrived()) {
                CommitCopyMotionTransition(g_transitionWork);
                next = 0;
            }
            break;
        case 0:
        case 1:
            if (SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant) != SHENMUE_COPY_FIELD(std::uint8_t, transitionClass)) {
                SHENMUE_COPY_FIELD(std::uint8_t, transitionClass) = SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant);
                result = true;
                next = 0;
                break;
            }
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) {
                SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_LookPending;
                SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = SHENMUE_COPY_FIELD(std::uint16_t, transitionEndFrame);
                SHENMUE_COPY_VECTOR(copySourcePosition) = SHENMUE_COPY_VECTOR(copyDestinationPosition);
                if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown20000) {
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_VECTOR(copySourcePosition).x += position.x;
                    SHENMUE_COPY_VECTOR(copySourcePosition).y += position.y;
                    SHENMUE_COPY_VECTOR(copySourcePosition).z += position.z;
                }
                SHENMUE_COPY_FIELD(std::uint8_t, copyDelayFrames) = 0;
            }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            next = CopyCanStart();
            if (!next)
                break;
            next = CopyUpdateLook(false);
            if (!next)
                break;
#else
            if (!(SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & (MCF_Unknown400000 | MCF_Unknown1000))) {
                next = CopyCanStart();
                if (!next)
                    break;
                next = CopyUpdateLook(false);
                if (!next)
                    break;
            }
#endif
            switch (SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate)) {
            case 2:
                GetCharacterWorldPosition(g_transitionCharacter, &position);
                SHENMUE_COPY_VECTOR(copySourcePosition) = position;
                break;
            case 1:
                GetCharacterWorldRotation(g_transitionCharacter, &rotation);
                SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = rotation.y;
                break;
            case 0:
                CopyBuildSpline(true);
                break;
            }
            if ((SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) ==
                (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) {
                GetCharacterWorldRotation(g_transitionCharacter, &rotation);
                SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = rotation.y;
                next = CopyBeginStep(true);
            } else {
                next = CopyBeginStep(false);
            }
            break;
        case 2:
            next = CopyFinishStep(false);
            break;
        case 4:
            next = CopyTurnStep(true);
            break;
        case 5:
            if (SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant) != SHENMUE_COPY_FIELD(std::uint8_t, transitionClass)) {
                SHENMUE_COPY_FIELD(std::uint8_t, transitionClass) = SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant);
                result = true;
                next = 0;
                break;
            }
            next = CopyContinueStep(false, false);
            if (!next)
                break;
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) {
                SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = SHENMUE_COPY_FIELD(std::uint16_t, transitionEndFrame);
                SHENMUE_COPY_VECTOR(copySourcePosition) = SHENMUE_COPY_VECTOR(copyDestinationPosition);
                if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown20000) {
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_VECTOR(copySourcePosition).x += position.x;
                    SHENMUE_COPY_VECTOR(copySourcePosition).y += position.y;
                    SHENMUE_COPY_VECTOR(copySourcePosition).z += position.z;
                }
            }
            switch (SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate)) {
            case 2:
                GetCharacterWorldPosition(g_transitionCharacter, &position);
                SHENMUE_COPY_VECTOR(copySourcePosition) = position;
                SHENMUE_COPY_FIELD(std::uint8_t, copyStepsRemaining) = 0;
                break;
            case 1:
                GetCharacterWorldRotation(g_transitionCharacter, &rotation);
                SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = rotation.y;
                break;
            case 0:
                if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending)
                    CopyBuildSpline(true);
                break;
            }
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) {
                SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_LookPending;
                if ((SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) ==
                    (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) {
                    SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                    next = 0;
                    break;
                }
                next = CopyContinueStep(false, true);
                if (next)
                    break;
                GetCharacterWorldPosition(g_transitionCharacter, &position);
                SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = static_cast<std::int16_t>(
                    dc::sdk::ArcTan2Fixed(position.x - SHENMUE_COPY_VECTOR(copySourcePosition).x, position.z - SHENMUE_COPY_VECTOR(copySourcePosition).z));
                SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 4;
                SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                next = 1;
            } else {
                next = CopyContinueStep(false, false);
            }
            break;
        }
    } while (next);
    return result;
}

std::int32_t UpdateCopyAlongHeading() {
    std::uint8_t next = 1;
    bool result = false;
    Vector3 position;
    do {
        switch (SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState)) {
        case 6:
        default:
            CommitCopyMotionTransition(g_transitionWork);
            next = 0;
            break;
        case 0:
        case 1:
            if (SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant) != SHENMUE_COPY_FIELD(std::uint8_t, transitionClass)) {
                SHENMUE_COPY_FIELD(std::uint8_t, transitionClass) = SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant);
                result = true;
                next = 0;
                break;
            }
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) {
                SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_LookPending;
                SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = SHENMUE_COPY_FIELD(std::uint16_t, transitionEndFrame);
                SHENMUE_COPY_VECTOR(copySourcePosition) = SHENMUE_COPY_VECTOR(copyDestinationPosition);
                if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown20000) {
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_VECTOR(copySourcePosition).x += position.x;
                    SHENMUE_COPY_VECTOR(copySourcePosition).y += position.y;
                    SHENMUE_COPY_VECTOR(copySourcePosition).z += position.z;
                }
                if (!SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate))
                    SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) |= MCF_Unknown80;
                else
                    SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_Unknown80;
            }
            next = CopyUpdateLook(false);
            if (!next)
                break;
            switch (SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate)) {
            case 0:
                CopyBuildSpline(false);
                next = CopyBeginStep(false);
                break;
            case 2:
                SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame);
                next = CopyBeginStep(true);
                break;
            case 1:
                GetCharacterWorldPosition(g_transitionCharacter, &position);
                SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = static_cast<std::int16_t>(
                    dc::sdk::ArcTan2Fixed(position.x - SHENMUE_COPY_VECTOR(copySourcePosition).x, position.z - SHENMUE_COPY_VECTOR(copySourcePosition).z));
                next = CopyBeginStep(true);
                break;
            }
            break;
        case 2:
            next = CopyFinishStep(true);
            if (SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) != 2U)
                SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_Unknown80;
            break;
        case 4:
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown80)
                next = CopyTurnStep(1);
            else
                next = CopyTurnStep(0);
            break;
        case 5:
            if (SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant) != SHENMUE_COPY_FIELD(std::uint8_t, transitionClass)) {
                SHENMUE_COPY_FIELD(std::uint8_t, transitionClass) = SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant);
                result = true;
                next = 0;
                break;
            }
            if (!(SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & (MCF_Unknown80 | MCF_LookPending)) && !(g_transitionWork->regionFlags[0] & MRF_Transition)) {
                SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 6;
                break;
            }
            next = CopyContinueStep(true, false);
            if (!next)
                break;
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) {
                SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_LookPending;
                SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = SHENMUE_COPY_FIELD(std::uint16_t, transitionEndFrame);
                SHENMUE_COPY_VECTOR(copySourcePosition) = SHENMUE_COPY_VECTOR(copyDestinationPosition);
                if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown20000) {
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_VECTOR(copySourcePosition).x += position.x;
                    SHENMUE_COPY_VECTOR(copySourcePosition).y += position.y;
                    SHENMUE_COPY_VECTOR(copySourcePosition).z += position.z;
                }
                if (!SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate))
                    SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) |= MCF_Unknown80;
                else
                    SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_Unknown80;
                switch (SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate)) {
                case 2:
                    SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame);
                    SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 4;
                    SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                    break;
                case 1:
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = static_cast<std::int16_t>(
                        dc::sdk::ArcTan2Fixed(position.x - SHENMUE_COPY_VECTOR(copySourcePosition).x, position.z - SHENMUE_COPY_VECTOR(copySourcePosition).z));
                    SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 4;
                    SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                    break;
                case 0:
                    CopyBuildSpline(false);
                    next = CopyContinueStep(false, true);
                    if (next)
                        break;
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = static_cast<std::int16_t>(
                        dc::sdk::ArcTan2Fixed(position.x - SHENMUE_COPY_VECTOR(copySourcePosition).x, position.z - SHENMUE_COPY_VECTOR(copySourcePosition).z));
                    SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 4;
                    SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                    next = 1;
                    break;
                }
                break;
            }
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown80) {
                next = CopyContinueStep(true, false);
                if (next)
                    SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_Unknown80;
                if ((SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & (MCF_ExtraStepRequested | MCF_ExtraStepComplete)) == MCF_ExtraStepComplete) {
                    next = 1;
                    SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_Unknown80;
                }
            } else {
                SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                next = 0;
            }
            break;
        }
    } while (next);
    return result;
}

std::int32_t UpdateCopySideStep() {
    std::uint8_t next = 1;
    bool result = false;
    Vector3 position;
    do {
        switch (SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState)) {
        default:
        case 2:
        case 6:
            CommitCopyMotionTransition(g_transitionWork);
            next = 0;
            break;
        case 0:
        case 1:
            if (SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant) != SHENMUE_COPY_FIELD(std::uint8_t, transitionClass)) {
                SHENMUE_COPY_FIELD(std::uint8_t, transitionClass) = SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant);
                result = true;
                next = 0;
                break;
            }
            if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) {
                SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_LookPending;
                SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = SHENMUE_COPY_FIELD(std::uint16_t, transitionEndFrame);
                SHENMUE_COPY_VECTOR(copySourcePosition) = SHENMUE_COPY_VECTOR(copyDestinationPosition);
                if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown20000) {
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_VECTOR(copySourcePosition).x += position.x;
                    SHENMUE_COPY_VECTOR(copySourcePosition).y += position.y;
                    SHENMUE_COPY_VECTOR(copySourcePosition).z += position.z;
                }
            }
            next = CopyUpdateLook(false);
            if (next) {
                switch (SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate)) {
                case 0:
                    GetCharacterWorldPosition(g_transitionCharacter, &position);
                    SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) =
                        dc::sdk::ArcTan2Fixed(position.x - SHENMUE_COPY_VECTOR(copySourcePosition).x, position.z - SHENMUE_COPY_VECTOR(copySourcePosition).z);
                    next = CopyBeginStep(1);
                    break;
                case 2:
                    SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame);
                    next = CopyBeginStep(1);
                    break;
                case 1:
                    SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 3;
                    SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                    next = 1;
                    break;
                }
            }
            break;
        case 3:
            next = CopyTranslateStep();
            break;
        case 4:
            next = CopyTurnStep(0);
            break;
        case 5:
            if (SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant) != SHENMUE_COPY_FIELD(std::uint8_t, transitionClass)) {
                SHENMUE_COPY_FIELD(std::uint8_t, transitionClass) = SHENMUE_COPY_FIELD(std::uint8_t, transitionVariant);
                result = true;
                next = 0;
            } else if (!(SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) && !(g_transitionWork->regionFlags[0] & MRF_Transition)) {
                SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 6;
            } else {
                next = CopyContinueStep(1, 0);
                if (next) {
                    if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) {
                        SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame) = SHENMUE_COPY_FIELD(std::uint16_t, transitionEndFrame);
                        SHENMUE_COPY_VECTOR(copySourcePosition) = SHENMUE_COPY_VECTOR(copyDestinationPosition);
                        if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_Unknown20000) {
                            GetCharacterWorldPosition(g_transitionCharacter, &position);
                            SHENMUE_COPY_VECTOR(copySourcePosition).x += position.x;
                            SHENMUE_COPY_VECTOR(copySourcePosition).y += position.y;
                            SHENMUE_COPY_VECTOR(copySourcePosition).z += position.z;
                        }
                        SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_LookPending;
                        switch (SHENMUE_COPY_FIELD(std::uint8_t, transitionSubstate)) {
                        case 0:
                            GetCharacterWorldPosition(g_transitionCharacter, &position);
                            SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = dc::sdk::ArcTan2Fixed(
                                position.x - SHENMUE_COPY_VECTOR(copySourcePosition).x, position.z - SHENMUE_COPY_VECTOR(copySourcePosition).z);
                            SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 4;
                            SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                            break;
                        case 2:
                            SHENMUE_COPY_FIELD(std::int16_t, copyTravelYaw) = SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame);
                            SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 4;
                            SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                            break;
                        case 1:
                            SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) = 3;
                            SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                            next = 1;
                            break;
                        }
                    } else {
                        SHENMUE_COPY_FIELD(std::uint8_t, copyPhase) = 1;
                        next = 0;
                    }
                }
            }
            break;
        }
    } while (next);
    return result;
}

void UpdateCopyMotionTransition() {
    if (g_transitionWork->queuedMotionId[0]) {
        CommitCopyMotionTransition(g_transitionWork);
        return;
    }
    if (g_transitionWork->pendingLayerStartFrame[0] > 0.0f)
        SHENMUE_COPY_FIELD(float, copyLayerStartFrame) = g_transitionWork->pendingLayerStartFrame[0];
    g_transitionWork->pendingLayerStartFrame[0] = -1.0f;
    if (g_transitionWork->regionFlags[0] & MRF_LeadFoot) {
        SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) |= MCF_Unknown80000;
        g_transitionWork->regionFlags[0] &= ~MRF_LeadFoot;
    }
    g_transitionWork->layerLoopStartTime[0] = -1.0f;
    g_transitionWork->layerEndFrame[0] = -1.0f;
    g_transitionWork->parentBoneSelector = 9;
    g_transitionWork->requestedRootYawOffset = 0;
    g_transitionWork->latchedConstraintTarget[0] = 0;
    g_transitionWork->latchedConstraintTarget[5] = 0;
    g_transitionWork->latchedConstraintTarget[6] = 0;
    g_transitionWork->activeConstraintTarget[0] = 0;
    g_transitionWork->activeConstraintTarget[5] = 0;
    g_transitionWork->activeConstraintTarget[6] = 0;
    if (ClassifyCurrentLocomotionPhase(g_transitionWork) == 2)
        SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) |= MCF_Running;
    else if (ClassifyCurrentLocomotionPhase(g_transitionWork) == 1)
        SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_Running;
    if (SHENMUE_COPY_FIELD(std::uint8_t, copyOperationState) == 5 && !(SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending) &&
        ((!(SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_AlternateLocomotion) && ClassifyCurrentLocomotionPhase(g_transitionWork) == 2) ||
            ((SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_AlternateLocomotion) && ClassifyCurrentLocomotionPhase(g_transitionWork) == 1))) {
        SHENMUE_COPY_FIELD(std::uint16_t, transitionEndFrame) = SHENMUE_COPY_FIELD(std::uint16_t, transitionStartFrame);
        SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) |= MCF_LookPending;
        SHENMUE_COPY_VECTOR(copyDestinationPosition) = SHENMUE_COPY_VECTOR(copySourcePosition);
    }
    if ((SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & (MCF_Unknown10000 | MCF_Unknown20000)) == MCF_Unknown10000) {
        Vector3 position;
        GetCharacterWorldPosition(g_transitionCharacter, &position);
        SHENMUE_COPY_VECTOR(copyDestinationPosition).x -= position.x;
        SHENMUE_COPY_VECTOR(copyDestinationPosition).y -= position.y;
        SHENMUE_COPY_VECTOR(copyDestinationPosition).z -= position.z;
        SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) |= MCF_Unknown20000;
    }
    SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) &= ~MCF_Persistent;
    if (SHENMUE_COPY_FIELD(std::uint32_t, copyFlags) & MCF_LookPending)
        CopyUpdateLook(true);
    std::uint8_t next = 1;
    do {
        switch (SHENMUE_COPY_FIELD(std::uint8_t, transitionClass)) {
        case 0:
        case 2:
            next = UpdateCopyToPosition();
            break;
        case 1:
            next = UpdateCopyAlongHeading();
            break;
        case 3:
            next = UpdateCopySideStep();
            break;
        }
    } while (next);
}

} // namespace
// @verified - d
bool mtwkCopyTransition(MotionWork *work, const Vector3 *position, std::int32_t yaw, std::int32_t operation, std::int32_t copyType) {
    if (!work)
        return false;
    if (!work->defaultAnimations[0]) {
        const std::uint32_t index = GetDefaultMotionTableIndex(work->rigBoneId);
        const std::uint16_t (*defaults)[6] = defaultMotionIds;
        std::memcpy(work->defaultAnimations, defaults[index], sizeof(work->defaultAnimations));
    }
    switch (operation) {
    case 1:
        if (!(work->sequenceFlags & 0x4000000U))
            return false;
        CommitCopyMotionTransition(work);
        return true;
    case 3:
        if (!(work->copyFlags & 0x20U))
            return false;
        return true;
    case 15:
        if (work->copyFlags & 0x200U)
            return true;
        return false;
    case 8:
        if (!(work->sequenceFlags & 0x4000000U))
            return false;
        work->copyFlags |= 0x8000U;
        return true;
    case 14:
        if (!(work->sequenceFlags & 0x4000000U))
            return false;
        work->copyFlags &= ~0x8000U;
        return true;
    case 12:
        if (!(work->sequenceFlags & 0x4000000U))
            return false;
        work->copyFlags |= 0x2000U;
        return true;
    case 2:
        if (!(work->sequenceFlags & 0x4000000U))
            return false;
        work->copyFlags |= 0x10U;
        return true;
    case 16:
        if (!(work->sequenceFlags & 0x4000000U))
            return false;
        work->copyFlags |= 0x40000U;
        return true;
    case 13:
        work->transitionVariant = 2;
        if (!(work->sequenceFlags & 0x4000000U)) {
            work->transitionClass = 2;
            if (work->motionFlags & 0x8000U)
                work->copyFlags |= 1U;
            if (work->motionFlags & 0x10000U)
                work->copyFlags |= 2U;
            work->copyRegionSelector = work->requestedRootMode;
            work->transitionFrameTime = work->defaultRegionStepFrames[0];
            work->copyFlags &= ~0x10000U;
            work->copyFlags &= ~0x20000U;
            work->copyFlags |= 0x100U;
            work->transitionEndFrame = yaw;
            work->transitionStartFrame = yaw;
            work->copyFlags |= 0x4000U;
            if (ClassifyCurrentLocomotionPhase(work)) {
                work->copyOperationState = 5;
                work->copyPhase = 1;
            } else {
                work->copyOperationState = 1;
            }
            work->transitionSubstate = 2;
            work->motionScale = mtwkGetSpeed(work, LowerBody);
            if (work->motionScale < 0.5f) {
                work->motionScale = 0.5f;
                mtwkSetSpeed(work, 0.5f, LowerBody);
            }
            work->sequenceFlags |= 0x4000000U;
            return true;
        }
        work->copyFlags &= ~0x10000U;
        work->copyFlags &= ~0x20000U;
        work->copyFlags |= 0x4000U;
        work->copyFlags |= 0x100U;
        work->transitionSubstate = 2;
        work->transitionEndFrame = yaw;
        return true;
    case 9:
    case 10:
    case 11:
        if (!(work->sequenceFlags & 0x4000000U))
            return false;
        work->copyFlags |= 0x400U;
        return true;
    case 0:
    case 4:
        work->copyFlags |= 0x80U;
        work->transitionVariant = 0;
        if (!(work->sequenceFlags & 0x4000000U)) {
            work->transitionClass = 0;
            switch (copyType) {
            case 0:
            case 1:
            case 3:
                if (!position)
                    return false;
                work->copySourcePosition = *position;
            case 2:
                break;
            default:
                return false;
            }
            if (work->motionFlags & 0x8000U)
                work->copyFlags |= 1U;
            if (work->motionFlags & 0x10000U)
                work->copyFlags |= 2U;
            work->copyRegionSelector = work->requestedRootMode;
            work->transitionFrameTime = work->defaultRegionStepFrames[0];
            work->copyFlags &= ~0x10000U;
            work->copyFlags &= ~0x20000U;
            work->copyFlags &= ~0x800U;
            work->transitionStartFrame = yaw;
            if (ClassifyCurrentLocomotionPhase(work)) {
                work->copyFlags |= 0x100U;
                work->transitionEndFrame = work->transitionStartFrame;
                work->copyDestinationPosition = work->copySourcePosition;
                work->copyOperationState = 5;
                work->copyPhase = 1;
            } else {
                work->copyOperationState = 1;
            }
            if (copyType == 3)
                copyType = 0;
            work->transitionSubstate = copyType;
            work->motionScale = mtwkGetSpeed(work, LowerBody);
            if (work->motionScale < 0.5f) {
                work->motionScale = 0.5f;
                mtwkSetSpeed(work, 0.5f, LowerBody);
            }
            work->sequenceFlags |= 0x4000000U;
            if (work->queuedMotionId[0])
                work->queuedMotionId[0] = 0;
            return true;
        }
        switch (copyType) {
        case 0:
        case 1:
        case 3:
            if (!position)
                return false;
            work->copyDestinationPosition = *position;
            break;
        case 2:
            work->copyDestinationPosition = work->cachedRootPosition;
            break;
        default:
            return false;
        }
        work->copyFlags |= 0x100U;
        work->copyFlags &= ~0x4000U;
        work->copyFlags &= ~0x10000U;
        work->copyFlags &= ~0x20000U;
        work->transitionEndFrame = yaw;
        if (copyType == 3)
            copyType = 0;
        work->transitionSubstate = copyType;
        return true;
    case 5:
        work->transitionVariant = 1;
        if (!(work->sequenceFlags & 0x4000000U)) {
            work->transitionClass = 1;
            switch (copyType) {
            case 0:
            case 3:
                if (!position)
                    return false;
                work->copySourcePosition = *position;
                work->copyDestinationPosition = *position;
                work->copyFlags |= 0x80U;
                break;
            case 1:
                if (!position)
                    return false;
                work->copySourcePosition = *position;
                work->copyDestinationPosition = *position;
            case 2:
                work->copyFlags &= ~0x80U;
                break;
            default:
                return false;
            }
            if (work->motionFlags & 0x8000U)
                work->copyFlags |= 1U;
            if (work->motionFlags & 0x10000U)
                work->copyFlags |= 2U;
            work->copyRegionSelector = work->requestedRootMode;
            work->transitionFrameTime = work->defaultRegionStepFrames[0];
            work->copyFlags &= ~0x10000U;
            work->copyFlags &= ~0x20000U;
            work->transitionStartFrame = yaw;
            work->transitionEndFrame = yaw;
            if (copyType == 3) {
                copyType = 0;
                work->copyFlags |= 0x10000U;
            }
            work->transitionSubstate = copyType;
            if (ClassifyCurrentLocomotionPhase(work)) {
                work->copyFlags |= 0x100U;
                work->copyOperationState = 5;
                work->copyPhase = 1;
            } else {
                work->copyOperationState = 1;
            }
            work->motionScale = mtwkGetSpeed(work, LowerBody);
            if (work->motionScale < 0.5f) {
                work->motionScale = 0.5f;
                mtwkSetSpeed(work, 0.5f, LowerBody);
            }
            work->sequenceFlags |= 0x4000000U;
            if (work->queuedMotionId[0])
                work->queuedMotionId[0] = 0;
            return true;
        }
        switch (copyType) {
        case 0:
        case 1:
        case 3:
            if (!position)
                return false;
            work->copyDestinationPosition = *position;
        case 2:
            break;
        default:
            return false;
        }
        work->copyFlags |= 0x100U;
        work->copyFlags &= ~0x4000U;
        work->copyFlags &= ~0x10000U;
        work->copyFlags &= ~0x20000U;
        work->transitionEndFrame = yaw;
        if (copyType == 3) {
            copyType = 0;
            work->copyFlags |= 0x10000U;
        }
        work->transitionSubstate = copyType;
        return true;
    case 6:
        work->transitionVariant = 2;
        if (!(work->sequenceFlags & 0x4000000U)) {
            work->transitionClass = 2;
            switch (copyType) {
            case 0:
            case 1:
            case 3:
                if (!position)
                    return false;
                work->copySourcePosition = *position;
                work->copyDestinationPosition = *position;
            case 2:
                break;
            default:
                return false;
            }
            if (work->motionFlags & 0x8000U)
                work->copyFlags |= 1U;
            if (work->motionFlags & 0x10000U)
                work->copyFlags |= 2U;
            work->copyRegionSelector = work->requestedRootMode;
            work->transitionFrameTime = work->defaultRegionStepFrames[0];
            work->copyFlags &= ~0x10000U;
            work->copyFlags &= ~0x20000U;
            work->transitionStartFrame = yaw;
            work->transitionEndFrame = yaw;
            if (copyType == 3) {
                work->copyFlags |= 0x10000U;
                copyType = 0;
            }
            work->transitionSubstate = copyType;
            if (ClassifyCurrentLocomotionPhase(work)) {
                work->copyFlags |= 0x100U;
                work->copyOperationState = 5;
                work->copyPhase = 1;
            } else {
                work->copyFlags |= 0x100U;
                work->copyOperationState = 1;
            }
            work->motionScale = mtwkGetSpeed(work, LowerBody);
            if (work->motionScale < 0.5f) {
                work->motionScale = 0.5f;
                mtwkSetSpeed(work, 0.5f, LowerBody);
            }
            work->sequenceFlags |= 0x4000000U;
            if (work->queuedMotionId[0])
                work->queuedMotionId[0] = 0;
            return true;
        }
        switch (copyType) {
        case 0:
        case 1:
        case 3:
            if (!position)
                return false;
            work->copyDestinationPosition = *position;
            break;
        case 2:
            work->copyDestinationPosition = work->cachedRootPosition;
            break;
        default:
            return false;
        }
        work->copyFlags |= 0x100U;
        work->copyFlags &= ~0x4000U;
        work->copyFlags &= ~0x10000U;
        work->copyFlags &= ~0x20000U;
        work->transitionEndFrame = yaw;
        if (copyType == 3) {
            work->copyFlags |= 0x10000U;
            copyType = 0;
        }
        work->transitionSubstate = copyType;
        return true;
    case 7:
        work->transitionVariant = 3;
        if (!(work->sequenceFlags & 0x4000000U)) {
            work->transitionClass = 3;
            switch (copyType) {
            case 0:
            case 1:
            case 3:
                if (!position)
                    return false;
                work->copySourcePosition = *position;
                work->copyDestinationPosition = *position;
            case 2:
                break;
            default:
                return false;
            }
            if (work->motionFlags & 0x8000U)
                work->copyFlags |= 1U;
            if (work->motionFlags & 0x10000U)
                work->copyFlags |= 2U;
            work->copyRegionSelector = work->requestedRootMode;
            work->transitionFrameTime = work->defaultRegionStepFrames[0];
            work->copyFlags &= ~0x10000U;
            work->copyFlags &= ~0x20000U;
            work->copyFlags &= ~0x800U;
            work->transitionStartFrame = yaw;
            work->transitionEndFrame = yaw;
            if (copyType == 3)
                copyType = 0;
            if (copyType == 1)
                work->copyFlags |= 0x10000U;
            work->transitionSubstate = copyType;
            if (ClassifyCurrentLocomotionPhase(work)) {
                work->copyFlags |= 0x100U;
                work->copyOperationState = 5;
                work->copyPhase = 1;
            } else {
                work->copyFlags |= 0x100U;
                work->copyOperationState = 1;
            }
            work->motionScale = mtwkGetSpeed(work, LowerBody);
            if (work->motionScale < 0.5f) {
                work->motionScale = 0.5f;
                mtwkSetSpeed(work, 0.5f, LowerBody);
            }
            work->sequenceFlags |= 0x4000000U;
            if (work->queuedMotionId[0])
                work->queuedMotionId[0] = 0;
            return true;
        }
        switch (copyType) {
        case 0:
        case 1:
        case 3:
            if (!position)
                return false;
            work->copyDestinationPosition = *position;
        case 2:
            break;
        default:
            return false;
        }
        work->copyFlags |= 0x100U;
        work->copyFlags &= ~0x4000U;
        work->copyFlags &= ~0x10000U;
        work->copyFlags &= ~0x20000U;
        work->transitionEndFrame = yaw;
        if (copyType == 3)
            copyType = 0;
        if (copyType == 1)
            work->copyFlags |= 0x10000U;
        work->transitionSubstate = copyType;
        return true;
    }
    return false;
}

std::uint32_t mtwkSetTimeRelated(MotionWork *work, std::uint32_t mode, std::uint16_t slot, std::uint16_t motionId) {
    if (!work)
        return 0;
    if (!work->defaultAnimations[0])
        std::memcpy(work->defaultAnimations, defaultMotionIds[GetDefaultMotionTableIndex(work->rigBoneId)], sizeof(work->defaultAnimations));
    if (mode == 1) {
        if (slot > 5)
            return 0;
        if (motionId && MOTN_GetDataForAnimId(motionId)) {
            work->defaultAnimations[slot] = motionId;
            if (slot == 5)
                work->copyFlags |= 0x1000U;
            return 1;
        }
        if (slot == 5) {
            work->defaultAnimations[5] = work->defaultAnimations[0];
            work->copyFlags &= ~0x1000U;
            return 1;
        }
    } else if (mode) {
        if (mode > 16)
            return 0;
        std::memcpy(work->defaultAnimations, defaultMotionIds[mode], sizeof(work->defaultAnimations));
        return 1;
    } else
        std::memcpy(work->defaultAnimations, defaultMotionIds[GetDefaultMotionTableIndex(work->rigBoneId)], sizeof(work->defaultAnimations));
    return 0;
}

// @verified - d
bool mtwkRequestPositionTransition(MotionWork *work, const Vector3 *position, std::int32_t yaw, std::uint32_t motion, float startFrame) {
    if (!work)
        return false;
    const std::uint32_t mirrored = (motion >> 16U) & 0xffU;
    const std::uint32_t extra = motion >> 24U;
    if (position) {
        Vector3 target;
        if (!(startFrame < 0.0f)) {
            SampleNativeMotionRoot(static_cast<std::uint16_t>(motion), work->rigBoneId, startFrame, &target);
            target.y = 0.0f;
            if (mirrored)
                target.x = -target.x;
            matrix_stack::PushUnitMatrix();
            Matrix4x4::preTranslate(position->x, position->y, position->z);
            Matrix4x4::RotateAroundY_Wrapper(yaw);
            Matrix4x4::TransformPoint(target, target);
            PopCurrentMatrix(1);
        } else {
            target = *position;
        }
        mtwkCopyTransition(work, &target, yaw, 6, 0);
        if (extra)
            mtwkCopyTransition(work, 0, 0, 11, 0);
    } else {
        mtwkCopyTransition(work, 0, yaw, 13, 0);
    }
    mtwkSetTimeRelated(work, 1, 5, static_cast<std::uint16_t>(motion));
    if (!(startFrame < 0.0f))
        mtwkSetRegionEvalTime(work, startFrame, LowerBody);
    if (mirrored)
        work->regionFlags[0] |= 0x20U;
    return true;
}

namespace {

// @verified - d
float ScaleLookProjection(float cotangent, float scale) {
    const std::int32_t angle = static_cast<std::int32_t>(dc::sdk::ArcTanFixed(std::fabs(cotangent)));
    const std::int32_t expanded = 0x4000 - static_cast<std::int32_t>(static_cast<float>(0x4000 - angle) * scale);
    float result;
    if (cotangent < 0.0f)
        result = -dc::sdk::TanFixed(expanded);
    else
        result = dc::sdk::TanFixed(expanded);
    return result;
}

// @verified - d
void UpdateCopyLookTransition(MotionWork *work) {
    struct LookBitFlags {
        std::uint16_t savedMotionFlag40 : 1;
        std::uint16_t savedSeqFlag800000 : 1;
        std::uint16_t enablePelvisYaw : 1;
        std::uint16_t flag3 : 1;
        std::uint16_t instantLook : 1;
        std::uint16_t leftTargetA : 1;
        std::uint16_t rightTargetA : 1;
        std::uint16_t leftTargetB : 1;
        std::uint16_t rightTargetB : 1;
        std::uint16_t unusedLow : 7;
        std::uint16_t extra0 : 1;
        std::uint16_t extra1 : 1;
        std::uint16_t extra2 : 1;
        std::uint16_t extra3 : 1;
        std::uint16_t unusedHigh : 12;
    };
#define SHENMUE_LOOK_FLAGS (reinterpret_cast<LookBitFlags *>(&work->locomotionMotionSet))
    switch (static_cast<std::uint8_t>(work->transitionState)) {
    case 1:
        if (work->motionFlags & 0x40U)
            work->locomotionMotionSet |= 1U;
        if (work->sequenceFlags & 0x800000U)
            work->locomotionMotionSet |= 2U;
        work->motionFlags |= 0x40U;
        work->extraMotionPosition.x = ScaleLookProjection(work->retainedCollisionValues[0], 0.7f);
        work->extraMotionPosition.y = ScaleLookProjection(work->retainedCollisionValues[1], 0.7f);
        work->extraMotionPosition.z = ScaleLookProjection(work->retainedCollisionValues[2], 0.7f);
        work->extraMotionMask = 0;
        if (work->locomotionMotionSet & 0x10U) {
            work->sequenceFlags &= ~0x800000U;
            work->lookAtBlendTime = 1.0f;
        } else {
            work->sequenceFlags |= 0x800000U;
        }
        mtwkLatchControllerTarget(work, 2, &work->lookAtTarget);
        work->transitionState = 2;
        break;
    case 2:
        if (work->locomotionMotionSet & 0x10U) {
            work->sequenceFlags &= ~0x800000U;
            work->lookAtBlendTime = 1.0f;
        } else {
            work->sequenceFlags |= 0x800000U;
        }
        if (!(work->sequenceFlags & 0x10000000U)) {
            if (SHENMUE_LOOK_FLAGS->enablePelvisYaw) {
                if (work->extraMotionMask & 8U) {
                    work->pelvisYawTarget = static_cast<std::int16_t>(work->pelvisYawCurrent + work->lookAtYawStep);
                    if (work->pelvisYawTarget > static_cast<std::int16_t>(work->pelvisYawClamp))
                        work->pelvisYawTarget = static_cast<std::int16_t>(work->pelvisYawClamp);
                } else if (work->extraMotionMask & 2U) {
                    work->pelvisYawTarget = static_cast<std::int16_t>(work->pelvisYawCurrent + work->lookAtYawStep);
                    if (work->pelvisYawTarget < -static_cast<std::int16_t>(work->pelvisYawClamp))
                        work->pelvisYawTarget = static_cast<std::int16_t>(-static_cast<std::int16_t>(work->pelvisYawClamp));
                } else if (*reinterpret_cast<const std::uint32_t *>(&work->locomotionMotionSet) & 0x000f0000U) {
                    work->pelvisYawTarget = work->pelvisYawCurrent;
                } else {
                    work->pelvisYawTarget = 0;
                }
            } else {
                work->pelvisYawTarget = 0;
            }
        }
        mtwkLatchControllerTarget(work, 2, &work->lookAtTarget);
        break;
    case 3:
        if (work->locomotionMotionSet & 0x10U) {
            work->sequenceFlags &= ~0x800000U;
            work->lookAtBlendTime = 0.0f;
            work->pelvisYawCurrent = 0;
            work->pelvisYawHalf = 0;
        } else {
            work->sequenceFlags |= 0x800000U;
        }
        if (!(work->sequenceFlags & 0x10000000U))
            work->pelvisYawTarget = 0;
        if (!((work->constraintStateBits >> 6) & 7U) && ((work->sequenceFlags & 0x10000000U) || !work->lookAtYaw) && work->extraBlendTime == 0.0f) {
            if (!SHENMUE_LOOK_FLAGS->savedMotionFlag40)
                work->motionFlags &= ~0x40U;
            if (!SHENMUE_LOOK_FLAGS->savedSeqFlag800000)
                work->sequenceFlags &= ~0x800000U;
            else
                work->sequenceFlags |= 0x800000U;
            work->transitionState = 0;
            work->extraMotionSpeed = 0;
            SHENMUE_LOOK_FLAGS->flag3 = 0;
            SHENMUE_LOOK_FLAGS->enablePelvisYaw = 0;
            SHENMUE_LOOK_FLAGS->leftTargetA = 0;
            SHENMUE_LOOK_FLAGS->leftTargetB = 0;
            SHENMUE_LOOK_FLAGS->rightTargetA = 0;
            SHENMUE_LOOK_FLAGS->rightTargetB = 0;
            work->sequenceFlags &= ~0x8000000U;
        }
        break;
    }
    if (*reinterpret_cast<const std::uint32_t *>(&work->locomotionMotionSet) & 0xa0U)
        mtwkLatchControllerTarget(work, 3, &work->leftControllerTarget);
    if (*reinterpret_cast<const std::uint32_t *>(&work->locomotionMotionSet) & 0x140U)
        mtwkLatchControllerTarget(work, 4, &work->rightControllerTarget);
    SHENMUE_LOOK_FLAGS->instantLook = 0;
#undef SHENMUE_LOOK_FLAGS
}

} // namespace

} // namespace s2
} // namespace shenmue

#undef SHENMUE_MOTION_ROOT_SIGNED_WORD
#undef SHENMUE_COPY_STATE
#undef SHENMUE_COPY_ANIMATION
#undef SHENMUE_MOTION_NULL
#undef SHENMUE_MOTION_CONST_CAST

#endif
