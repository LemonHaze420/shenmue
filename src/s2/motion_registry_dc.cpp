#include "s2/motion_work_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/motion_frame_dc.hpp"
#include "s2/fight.hpp"
#include "s2/motion_ground_dc.hpp"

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
#include "s2/hlib.hpp"
#define SHENMUE_MOTION_BANK_ARRAY(type, name, count) type name[count]
#define SHENMUE_MOTION_BANK_INITIALIZER =
#define SHENMUE_MOTION_BANK_NULL 0
#define SHENMUE_MOTION_BANK_DATA(name) name
#define SHENMUE_MOTION_BANK_COUNT(name) (sizeof(name) / sizeof(name[0]))
#define SHENMUE_MOTION_BANK_CONST(type, value) static_cast<type *>(value)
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

static const std::uint32_t motionControllerIndices[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};

} // namespace

#define SHENMUE_MOTION_ROOT_SIGNED_WORD MotionRootSignedWord
extern std::int32_t g_motionUseEnvironment;
void *charFindComp(const Character *character, shen_name token);

extern std::int32_t g_motionDrawOverridesEnabled;

void GetCharacterLocalPosition(const Character *character, Vector3 *position);

void InitializeMotionRig(IKRig *rig, MotionOverrideRig *overrides, std::uint32_t rigType);

float mtwkGetSpeed(const MotionWork *work, MotionRegion region);

struct MotionFootstepAttribute {
    std::uint32_t primary, secondary;
};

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

const Matrix4x4 *mtwkGetBoneTransform(const MotionWork *work, std::int32_t boneIndex);

const Matrix4x4 *mtwkGetBoneTransform(const Character *character, std::int32_t boneIndex);

bool mtwkGetBoneTargetPosition(const MotionWork *work, std::int32_t selector, Vector3 *position);

bool mtwkGetControllerTargetPosition(const MotionWork *work, std::uint32_t controller, Vector3 &position);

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

bool mtwkSetFrameTime(MotionWork *work, std::uint32_t frames, MotionRegion region);

std::uint32_t mtwkSetProjectionAngle(MotionWork *work, std::int32_t angle, std::int32_t slot);

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
bool ApplyCharacterMotionToPose(Character *character, Vector3 *position, Vector3i *rotation, float frame, std::uint16_t motion);
#endif

bool SampleNativeMotionRoot(std::uint16_t animation, std::int32_t boneId, float frame, Vector3 *output);

std::int32_t charGetMotionRigType(const Character *character);

namespace {

Vector3i CopyGetRotation(const Character *character);

} // namespace

std::int32_t UpdateMotionTransitionControllers(Character *character);

std::uint32_t *AllocateStaticMotionFileData(std::uint32_t size);

SHENMUE_MOTION_BANK_ARRAY(MotionRegistryEntry, g_motionRegistry, 32) SHENMUE_MOTION_BANK_INITIALIZER{};
MotionRegistryEntry *g_motionData = SHENMUE_MOTION_BANK_NULL;
MotionRegistryEntry *g_battleMotionData = SHENMUE_MOTION_BANK_NULL;
SHENMUE_MOTION_BANK_ARRAY(MotionPropBank, g_motionPropBanks, kMotionPropBankCount) SHENMUE_MOTION_BANK_INITIALIZER{};
std::int8_t g_motionBankCount = 2;
std::uint32_t g_registeredMotionBytes = 0;
std::byte *g_fallbackMotionTable = SHENMUE_MOTION_BANK_NULL;
std::int32_t *g_fallbackMotionSection3 = SHENMUE_MOTION_BANK_NULL, *g_fallbackMotionSection1 = SHENMUE_MOTION_BANK_NULL;
std::int32_t *g_fallbackMotionSection2 = SHENMUE_MOTION_BANK_NULL, *g_fallbackMotionSection0 = SHENMUE_MOTION_BANK_NULL;
MotionSnapshot *g_motionSnapshots = SHENMUE_MOTION_BANK_NULL;
std::uint32_t g_motionSnapshotState = 0;

SHENMUE_MOTION_BANK_ARRAY(RetiredMotionRange, g_retiredMotionRanges, 32) SHENMUE_MOTION_BANK_INITIALIZER{};
MotionRegistryEntry *FindFreeMotionBankEntry();

// @verified - d
const std::byte *MOTN_FindFrameEvent(std::int8_t eventType, std::uint16_t animationId, float firstFrame, float lastFrame, std::int32_t occurrence) {
    std::int32_t matched = 0;
    const std::byte *record = MOTN_GetMarkerData(animationId);
    if (!record)
        return SHENMUE_MOTION_BANK_NULL;
    record += 12;
    while (static_cast<std::uint8_t>(*record) != 8U) {
        if (!static_cast<std::uint8_t>(*record))
            return SHENMUE_MOTION_BANK_NULL;
        record += motionCommandWidths[static_cast<std::uint8_t>(*record)];
    }
    record += 4;
    while (static_cast<std::uint8_t>(record[2])) {
        if (static_cast<std::uint8_t>(record[2]) == eventType) {
            const float frame = static_cast<float>(static_cast<std::uint8_t>(record[0])) + static_cast<float>(static_cast<std::uint8_t>(record[1])) * 256.0f;
            if (!(firstFrame > frame) && lastFrame > frame && ++matched == occurrence)
                return record;
        }
        record += motionFrameCommandWidths[static_cast<std::uint8_t>(record[2])];
    }
    return SHENMUE_MOTION_BANK_NULL;
}

void mtwkUpdateBoneForTime(MotionWork *work, std::uint16_t motion, float begin, float end) {
    const std::byte *const command = MOTN_FindFrameEvent(4, motion, begin, end, 1);
    if (command) {
        work->materialFlags = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(command[3])));
        work->pendingFootstepCue = reinterpret_cast<const std::uint32_t *>(command)[1];
    } else
        work->pendingFootstepCue = 0;
}

void mtwkSelectRandomFootstepCue(MotionWork *work, std::uint16_t motion, float begin, float end) {
    const std::byte *const command = MOTN_FindFrameEvent(49, motion, begin, end, 1);
    if (command) {
        work->materialFlags = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(command[3])));
        work->pendingFootstepCue = reinterpret_cast<const std::uint32_t *>(command)[1 + static_cast<std::int32_t>(dc::sdk::RandomFloat() * 3.0f)];
    } else
        work->pendingFootstepCue = 0;
}

void mtwkResolveAnimId(MotionWork *work, std::uint16_t motion, std::uint16_t remap, float begin, float end) {
    const std::int32_t walkFrames = static_cast<std::int32_t>(GetMotionFrameCount(0xf005U));
    const std::int32_t frames = static_cast<std::int32_t>(GetMotionFrameCount(motion));
    const float ratio = static_cast<float>(walkFrames - 1) / static_cast<float>(frames - 1);
    begin *= ratio;
    end *= ratio;
    const std::byte *const command = MOTN_FindFrameEvent(4, 0xf005U, begin, end, 1);
    if (command) {
        work->materialFlags = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(command[3])));
        work->pendingFootstepCue = *reinterpret_cast<const std::uint32_t *>(command + 4);
        if (remap) {
            if (work->pendingFootstepCue == 0x800001U)
                work->pendingFootstepCue = 0x800004U;
            else if (work->pendingFootstepCue == 0x800000U)
                work->pendingFootstepCue = 0x800003U;
        }
    } else
        work->pendingFootstepCue = 0;
}

const std::byte *MOTN_FindHandPoseEvent(std::uint16_t animationId, float begin, float end, std::int32_t occurrence) {
    const std::byte *const event = MOTN_FindFrameEvent(18, animationId, begin, end, occurrence);
    if (event)
        return event;
    return 0;
}

std::uint32_t MOTN_GetFrameEvent52Parameter(std::uint16_t animationId, float begin, float end) {
    const std::byte *const event = MOTN_FindFrameEvent(52, animationId, begin, end, 1);
    if (event)
        return *reinterpret_cast<const std::uint32_t *>(event + 4);
    return 0;
}

// @verified - d
const std::byte *mtwkFindFrameEvent(const MotionWork *work, std::int32_t eventType, std::int32_t occurrence) {
    return MOTN_FindFrameEvent(static_cast<std::int8_t>(eventType), work->currentMotionId[0],
        work->lowerBodyClock.ticksTime - work->lowerBodyClock.playbackSpeed, work->lowerBodyClock.ticksTime, occurrence);
}

// @verified - d
const std::byte *mtwkFindHandPoseEvent(const MotionWork *work, std::int32_t occurrence) {
    return mtwkFindFrameEvent(work, 18, occurrence);
}

std::uint32_t mtwkGetFrameEvent52Parameter(const MotionWork *work) {
    const std::byte *const event = mtwkFindFrameEvent(work, 52, 1);
    if (event)
        return *reinterpret_cast<const std::uint32_t *>(event + 4);
    return 0;
}

MotionRegistryEntry *FindFreeMotionBankEntry() {
    std::int32_t index = static_cast<std::uint8_t>(g_motionBankCount);
    while (index < 32 && g_motionRegistry[index].handle != UINT32_MAX)
        ++index;
    if (index == 32)
        return 0;
    return &g_motionRegistry[index];
}

// @verified - d
void ResetMotionBankEntry(MotionRegistryEntry *entry) {
    std::int32_t index = static_cast<std::uint8_t>(g_motionBankCount);
    while (index < static_cast<std::int32_t>(SHENMUE_MOTION_BANK_COUNT(g_motionRegistry)) && entry != &g_motionRegistry[index])
        ++index;
    if (index != SHENMUE_MOTION_BANK_COUNT(g_motionRegistry)) {
        g_motionRegistry[index].handle = UINT32_MAX;
        g_motionRegistry[index].data = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].firstAnimation = 0;
        g_motionRegistry[index].endAnimation = 0;
        g_motionRegistry[index].previous = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].next = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].dataSize = 0;
    }
}

// @verified - d
std::uint32_t *AllocateMotionFileData(std::uint32_t size) {
    std::uint32_t *const data = static_cast<std::uint32_t *>(HLib::AllocateTaskData(size, MOTION_SNAPSHOT_STORAGE));
    std::uint32_t *word = data;
    for (std::uint32_t index = 0; index < (size >> 2U); ++index)
        *word++ = 0;
    return data;
}

std::uint32_t *AllocateStaticMotionFileData(std::uint32_t size) {
    std::uint32_t *const data = static_cast<std::uint32_t *>(HLib::AllocateStaticOrDynamicBlock(size, MOTION_SNAPSHOT_STORAGE));
    std::uint32_t *cursor = data;
    for (std::uint32_t index = 0; index < (size >> 2U); ++index)
        *cursor++ = 0;
    return data;
}

// @verified - d
std::intptr_t FreeMotionFileData(void *data) {
    return HLib::FreeTaskData(data);
}

// @verified - d
void AllocateAndLoadMOTFiles() {
    AllocateAndSetUNFOFlag();
    InitializeUNFO();
    std::int32_t index;
    for (index = 0; index < 32; ++index) {
        g_motionRegistry[index].handle = UINT32_MAX;
        g_motionRegistry[index].data = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].firstAnimation = 0;
        g_motionRegistry[index].endAnimation = 0;
        g_motionRegistry[index].previous = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].next = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].dataSize = 0;
    }
    for (index = 0; index < static_cast<std::int32_t>(SHENMUE_MOTION_BANK_COUNT(g_motionPropBanks)); ++index) {
        g_motionPropBanks[index].handle = -1;
        g_motionPropBanks[index].data = SHENMUE_MOTION_BANK_NULL;
        g_motionPropBanks[index].previous = SHENMUE_MOTION_BANK_NULL;
        g_motionPropBanks[index].next = SHENMUE_MOTION_BANK_NULL;
    }
    g_motionData = &g_motionRegistry[0];
    g_motionData->handle = 0;
    g_motionData->previous = SHENMUE_MOTION_BANK_NULL;
    g_motionData->next = SHENMUE_MOTION_BANK_NULL;
    g_motionPropBanks[0].handle = 0;
    g_motionPropBanks[0].previous = SHENMUE_MOTION_BANK_NULL;
    g_motionPropBanks[0].next = SHENMUE_MOTION_BANK_NULL;
    g_motionData->data = ReadFile("misc", "MOTION.MOT", MOTION_FILE_STORAGE);
    HLib::SetTaskDataMotionFlag(g_motionData->data);
    g_motionData->firstAnimation = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, g_motionData->data)->firstAnimation;
    g_motionData->endAnimation = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, g_motionData->data)->endAnimation;
    g_registeredMotionBytes = g_motionData->dataSize = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, g_motionData->data)->fileSize;
    g_battleMotionData = &g_motionRegistry[1];
    g_battleMotionData->data = SHENMUE_MOTION_BANK_NULL;
    g_battleMotionData->data = ReadFile("misc", "BATTLE.MOT", MOTION_FILE_STORAGE);
    HLib::SetTaskDataMotionFlag(g_battleMotionData->data);
    std::byte *const fallback = static_cast<std::byte *>(ReadFile("misc", "FBMOTTBL.BIN", FALLBACK_MOTION_STORAGE));
    HLib::SetTaskDataMotionFlag(fallback);
    BindFallbackMotionTable(fallback);
    if (g_battleMotionData->data) {
        g_motionData->next = g_battleMotionData;
        g_battleMotionData->handle = g_motionData->handle + 1;
        g_battleMotionData->previous = g_motionData;
        g_battleMotionData->next = SHENMUE_MOTION_BANK_NULL;
        g_battleMotionData->firstAnimation = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, g_battleMotionData->data)->firstAnimation;
        g_battleMotionData->endAnimation = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, g_battleMotionData->data)->endAnimation;
        g_battleMotionData->dataSize = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, g_battleMotionData->data)->fileSize;
        g_registeredMotionBytes += g_battleMotionData->dataSize;
        g_motionBankCount = 2;
    } else {
        g_motionBankCount = 1;
    }
}

// @verified - d
void AllocateMotionBanks(std::int32_t, std::uint32_t) {
    InitializeUNFO();
    std::int32_t index;
    for (index = static_cast<std::uint8_t>(g_motionBankCount); index < 32; ++index) {
        g_motionRegistry[index].handle = UINT32_MAX;
        g_motionRegistry[index].data = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].firstAnimation = 0;
        g_motionRegistry[index].endAnimation = 0;
        g_motionRegistry[index].previous = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].next = SHENMUE_MOTION_BANK_NULL;
        g_motionRegistry[index].dataSize = 0;
    }
    for (index = 1; index < static_cast<std::int32_t>(SHENMUE_MOTION_BANK_COUNT(g_motionPropBanks)); ++index) {
        g_motionPropBanks[index].handle = -1;
        g_motionPropBanks[index].data = SHENMUE_MOTION_BANK_NULL;
        g_motionPropBanks[index].previous = SHENMUE_MOTION_BANK_NULL;
        g_motionPropBanks[index].next = SHENMUE_MOTION_BANK_NULL;
    }
    for (index = 0; index < 32; ++index) {
        g_retiredMotionRanges[index].endAnimation = 0;
        g_retiredMotionRanges[index].firstAnimation = 0;
    }
    g_motionRegistry[static_cast<std::uint8_t>(g_motionBankCount) - 1].next = SHENMUE_MOTION_BANK_NULL;
    g_motionUseEnvironment = 1;
    g_registeredMotionBytes = 0;
    for (const MotionRegistryEntry *bank = g_motionData; bank; bank = bank->next)
        g_registeredMotionBytes += bank->dataSize;
    ResetSearchHandState();
#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    mtwkSetOverridesEnabled(1);
#endif
}

// @verified - d
std::uint32_t RegisterMotionBank(void *data) {
    const MotionBankHeader *const header = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, data);
    if (!header->enabled)
        return UINT32_MAX;
    MotionRegistryEntry *tail = &g_motionRegistry[static_cast<std::uint8_t>(g_motionBankCount) - 1];
    while (tail->next)
        tail = tail->next;
    MotionRegistryEntry *const entry = FindFreeMotionBankEntry();
    tail->next = entry;
    entry->handle = tail->handle + 1;
    entry->previous = tail;
    entry->next = SHENMUE_MOTION_BANK_NULL;
    entry->data = data;
    entry->firstAnimation = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, entry->data)->firstAnimation;
    entry->endAnimation = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, entry->data)->registeredEndAnimation;
    entry->dataSize = SHENMUE_MOTION_BANK_CONST(MotionBankHeader, entry->data)->fileSize;
    g_registeredMotionBytes += entry->dataSize;
    return entry->handle;
}

void ReadMotiCompressed(const char *directory, const char *filename) {
    RegisterMotionBank(shenLoadFile(directory, filename, MOTION_FILE_STORAGE));
}

// @verified - d
std::int32_t ReadMotiFromDirectory(std::int32_t act, shen_name map, const char *filename) {
    char directory[64];
    std::sprintf(directory, "scene/%02d/%c%c%c%c", act, static_cast<std::int8_t>(map), static_cast<std::int8_t>(map >> 8),
        static_cast<std::int8_t>(static_cast<std::int32_t>(map << 8) >> 24), static_cast<std::int8_t>(static_cast<std::int32_t>(map) >> 24));
    return static_cast<std::int32_t>(RegisterMotionBank(shenLoadFile(directory, filename, MOTION_FILE_STORAGE)));
}

// @verified - d
std::uint32_t ReadMoti(const char *directory, const char *filename) {
    return RegisterMotionBank(ReadFile(directory, filename, MOTION_FILE_STORAGE));
}

void ReadMotiFromDirectoryUncompressed(std::int32_t act, shen_name area, const char *filename) {
    char directory[64];
    std::sprintf(directory, "scene/%02d/%c%c%c%c", act, static_cast<std::int8_t>(area), static_cast<std::int8_t>(area >> 8),
        static_cast<std::int8_t>(static_cast<std::int32_t>(area << 8) >> 24), static_cast<std::int8_t>(static_cast<std::int32_t>(area) >> 24));
    RegisterMotionBank(ReadFile(directory, filename, MOTION_FILE_STORAGE));
}

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
std::uint32_t DeleteMotion(std::int32_t handle) {
#else
std::uint32_t DeleteMotionInternal(std::int32_t handle, std::int32_t releaseStorage) {
#endif
    if (static_cast<std::uint8_t>(g_motionBankCount) > handle)
        return 0;
    MotionRegistryEntry *bank = &g_motionRegistry[static_cast<std::uint8_t>(g_motionBankCount) - 1];
    while (bank->handle != static_cast<std::uint32_t>(handle)) {
        if (!bank->next)
            return 0;
        bank = bank->next;
    }
    std::memset(bank->data, 0, bank->dataSize);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FreeMotionFileData(bank->data);
#else
    if (releaseStorage)
        FreeMotionFileData(bank->data);
#endif
    if (bank->next)
        bank->next->previous = bank->previous;
    if (bank->previous)
        bank->previous->next = bank->next;
    g_registeredMotionBytes -= bank->dataSize;
    RetiredMotionRange *range = g_retiredMotionRanges;
    while (range->endAnimation)
        ++range;
    range->endAnimation = bank->endAnimation;
    range->firstAnimation = bank->firstAnimation;
    ResetMotionBankEntry(bank);
    return 1;
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t DeleteMotion(std::int32_t handle) {
    return DeleteMotionInternal(handle, 1);
}

std::uint32_t ReleaseMotionBank(std::uint32_t handle) {
    return DeleteMotionInternal(handle, 0);
}
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
std::uint32_t ReleaseMotionBank(std::uint32_t handle) {
    if (static_cast<std::uint8_t>(g_motionBankCount) > static_cast<std::int32_t>(handle))
        return 0;
    MotionRegistryEntry *entry = &g_motionRegistry[static_cast<std::uint8_t>(g_motionBankCount) - 1];
    while (entry->handle != handle) {
        if (!entry->next)
            return 0;
        entry = entry->next;
    }
    std::memset(entry->data, 0, entry->dataSize);
    if (entry->next)
        entry->next->previous = entry->previous;
    if (entry->previous)
        entry->previous->next = entry->next;
    g_registeredMotionBytes -= entry->dataSize;
    RetiredMotionRange *range = SHENMUE_MOTION_BANK_DATA(g_retiredMotionRanges);
    while (range->endAnimation)
        ++range;
    range->endAnimation = entry->endAnimation;
    range->firstAnimation = entry->firstAnimation;
    ResetMotionBankEntry(entry);
    return 1;
}
#endif

// @verified - d
bool IsMotionAnimationValid(std::uint16_t animation) {
    const RetiredMotionRange *range = SHENMUE_MOTION_BANK_DATA(g_retiredMotionRanges);
    while (range->endAnimation) {
        if (animation <= range->endAnimation && animation >= range->firstAnimation)
            return false;
        ++range;
    }
    return true;
}

// @verified - d
void ClearRetiredMotionRanges() {
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(SHENMUE_MOTION_BANK_COUNT(g_retiredMotionRanges)); ++index) {
        g_retiredMotionRanges[index].endAnimation = 0;
        g_retiredMotionRanges[index].firstAnimation = 0;
    }
}

// @verified - d
std::uint32_t RegisterMotionPropBank(void *data) {
    if (!data)
        return UINT32_MAX;
    MotionPropBank *tail = &g_motionPropBanks[0];
    while (tail->next)
        tail = tail->next;
    std::int32_t index = 1;
    if (g_motionPropBanks[1].handle != -1) {
        do
            ++index;
        while (index < static_cast<std::int32_t>(SHENMUE_MOTION_BANK_COUNT(g_motionPropBanks)) && g_motionPropBanks[index].handle != -1);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (index == 0x20)
        return UINT32_MAX;
#else
    if (index == static_cast<std::int32_t>(SHENMUE_MOTION_BANK_COUNT(g_motionPropBanks)))
        return UINT32_MAX;
#endif
    tail->next = &g_motionPropBanks[index];
    MotionPropBank *const bank = &g_motionPropBanks[index];
    g_motionPropBanks[index].handle = tail->handle + 1;
    bank->previous = tail;
    bank->next = SHENMUE_MOTION_BANK_NULL;
    bank->data = static_cast<std::byte *>(data);
    const std::int32_t count = SHENMUE_MOTION_BANK_CONST(MotionPropHeader, data)->count;
    MotionPropEntry *const entries = reinterpret_cast<MotionPropEntry *>(static_cast<std::byte *>(data) + sizeof(MotionPropHeader));
    for (index = 0; index < count; ++index) {
        MT7Model *const model = InitializeMT7Model(static_cast<std::byte *>(data) + entries[index].model);
        entries[index].model = reinterpret_cast<std::uintptr_t>(model->root);
    }
    return static_cast<std::uint32_t>(bank->handle);
}

// @verified - d
std::int32_t ReadMotionPropsFromDirectory(std::int32_t act, shen_name map, const char *filename) {
    char directory[64];
    std::sprintf(directory, "scene/%02d/%c%c%c%c", act, static_cast<std::int8_t>(map), static_cast<std::int8_t>(map >> 8),
        static_cast<std::int8_t>(static_cast<std::int32_t>(map << 8) >> 24), static_cast<std::int8_t>(static_cast<std::int32_t>(map) >> 24));
    return static_cast<std::int32_t>(RegisterMotionPropBank(shenLoadFile(directory, filename, MOTION_FILE_STORAGE)));
}

// @verified - d
std::uint32_t DeleteMotionProps(std::int32_t handle) {
    if (handle < 1)
        return 0;
    MotionPropBank *bank = SHENMUE_MOTION_DATA(g_motionPropBanks);
    while (bank->handle != handle) {
        MotionPropBank *const next = bank->next;
        if (!next)
            return 0;
        bank = next;
    }
    FreeMotionFileData(bank->data);
    if (bank->next)
        bank->next->previous = bank->previous;
    if (bank->previous)
        bank->previous->next = bank->next;
    bank->handle = -1;
    bank->data = SHENMUE_MOTION_NULL;
    bank->previous = SHENMUE_MOTION_NULL;
    bank->next = SHENMUE_MOTION_NULL;
    return 1;
}

// @verified - d
std::int32_t ReleaseMotionPropBank(std::uint32_t handle) {
    if (static_cast<std::int32_t>(handle) < 1)
        return 0;
    MotionPropBank *bank = &g_motionPropBanks[0];
    while (static_cast<std::uint32_t>(bank->handle) != handle) {
        if (!bank->next)
            return 0;
        bank = bank->next;
    }
    if (bank->next)
        bank->next->previous = bank->previous;
    if (bank->previous)
        bank->previous->next = bank->next;
    bank->handle = -1;
    bank->data = SHENMUE_MOTION_BANK_NULL;
    bank->previous = SHENMUE_MOTION_BANK_NULL;
    bank->next = SHENMUE_MOTION_BANK_NULL;
    return 1;
}

// @verified - d
MT7Node *FindMotionProp(std::uint16_t id, std::int32_t handle) {
    const MotionPropBank *bank;
    std::int32_t count, index;
    const MotionPropEntry *entries;
    if (!g_motionPropBanks[0].next)
        return 0;
    if (handle != -1) {
        for (bank = &g_motionPropBanks[0]; bank; bank = bank->next) {
            if (bank->data && bank->handle == handle) {
                count = reinterpret_cast<const MotionPropHeader *>(bank->data)->count;
                entries = reinterpret_cast<const MotionPropEntry *>(reinterpret_cast<const MotionPropHeader *>(bank->data) + 1);
                for (index = 0; index < count; ++index) {
                    if (entries[index].id == id)
                        return reinterpret_cast<MT7Node *>(entries[index].model);
                }
                break;
            }
        }
    }
    for (bank = &g_motionPropBanks[0]; bank; bank = bank->next) {
        if (bank->data) {
            count = reinterpret_cast<const MotionPropHeader *>(bank->data)->count;
            entries = reinterpret_cast<const MotionPropEntry *>(reinterpret_cast<const MotionPropHeader *>(bank->data) + 1);
            for (index = 0; index < count; ++index) {
                if (entries[index].id == id)
                    return reinterpret_cast<MT7Node *>(entries[index].model);
            }
        }
    }
    return 0;
}

// @verified - d
void BindMotionTargetParameters(MotionTargetParameters *parameters, MotionRigAxis *axes, Vector4 *pva, const std::uint32_t *controller) {
    parameters->channels[0] = reinterpret_cast<MotionRigChannel *>(axes);
    ++axes;
    parameters->channels[1] = reinterpret_cast<MotionRigChannel *>(axes);
    ++axes;
    parameters->channels[2] = reinterpret_cast<MotionRigChannel *>(axes);
    parameters->pva = pva;
    parameters->controller = controller;
    parameters->callback = SHENMUE_MOTION_NULL;
    parameters->user = SHENMUE_MOTION_NULL;
}

// @verified - d
void InitializeMotionTargetOverrides(MotionWork *work) {
    MotionWorkBindings *const bindings = reinterpret_cast<MotionWorkBindings *>(work);
    BindMotionTargetParameters(&bindings->targets[0], bindings->rig.lowerBody.pelvisPosition, bindings->rig.lowerBody.pelvisPva, &motionControllerIndices[0]);
    BindMotionTargetParameters(&bindings->targets[2], bindings->rig.lowerBody.leftFoot.axes, bindings->rig.lowerBody.leftFoot.pva, &motionControllerIndices[5]);
    BindMotionTargetParameters(
        &bindings->targets[3], bindings->rig.lowerBody.rightFoot.axes, bindings->rig.lowerBody.rightFoot.pva, &motionControllerIndices[6]);
    if (bindings->rig.useOverride) {
        BindMotionTargetParameters(&bindings->targets[1], bindings->rig.lowerBody.overridePelvisTarget->axes, bindings->rig.lowerBody.overridePelvisTarget->pva,
            &motionControllerIndices[7]);
    }
    BindMotionTargetParameters(&bindings->targets[4], bindings->rig.chest.target.axes, bindings->rig.chest.target.pva, &motionControllerIndices[1]);
    if (bindings->rig.useOverride) {
        BindMotionTargetParameters(
            &bindings->targets[5], bindings->rig.head.aimTargetNode->axes, bindings->rig.head.aimTargetNode->pva, &motionControllerIndices[8]);
    }
    BindMotionTargetParameters(&bindings->targets[6], bindings->rig.head.target.axes, bindings->rig.head.target.pva, &motionControllerIndices[2]);
    BindMotionTargetParameters(&bindings->targets[7], bindings->rig.rightArm.target.axes, bindings->rig.rightArm.target.pva, &motionControllerIndices[3]);
    BindMotionTargetParameters(&bindings->targets[8], bindings->rig.leftArm.target.axes, bindings->rig.leftArm.target.pva, &motionControllerIndices[4]);
}

// @verified - d
void BindMotionRotationParameters(MotionRotationParameters *parameters, MotionRigAxis *axes, MotionRotationBasis *basis, float *blendAlpha) {
    parameters->channels[0] = reinterpret_cast<MotionRigChannel *>(axes);
    ++axes;
    parameters->channels[1] = reinterpret_cast<MotionRigChannel *>(axes);
    ++axes;
    parameters->channels[2] = reinterpret_cast<MotionRigChannel *>(axes);
    parameters->basis = basis;
    parameters->blendAlpha = blendAlpha;
}

// @verified - d
void BindMotionTwoJointRotationParameters(MotionRotationParameters *parameters, MotionRigAxis *axes, MotionRotationBasis *basis, float *blendAlpha) {
    const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(axes);
    parameters->channels[0] = reinterpret_cast<MotionRigChannel *>(base);
    parameters->channels[1] = reinterpret_cast<MotionRigChannel *>(base + sizeof(MotionRigAxis));
    parameters->basis = basis;
    parameters->blendAlpha = blendAlpha;
}

// @verified - d
void InitializeMotionRotationPointers(MotionWork *work) {
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[0],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisRotation, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisBasis,
        &work->layerBlendAlpha[0]);
    if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride) {
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[1],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.hips.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.hips.basis,
            &work->layerBlendAlpha[0]);
    } else {
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[1],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.overrideHips->axes,
            &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.overrideHips->basis, &work->layerBlendAlpha[0]);
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[2],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftHipNode->axes,
            &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftHipNode->basis, &work->layerBlendAlpha[0]);
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[5],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightHipNode->axes,
            &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightHipNode->basis, &work->layerBlendAlpha[0]);
        BindMotionTwoJointRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[8],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe1Node->axes,
            &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe1Node->basis, &work->layerBlendAlpha[0]);
        BindMotionTwoJointRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[9],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe2Node->axes,
            &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe2Node->basis, &work->layerBlendAlpha[0]);
        BindMotionTwoJointRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[10],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe3Node->axes,
            &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe3Node->basis, &work->layerBlendAlpha[0]);
    }
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[3],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftThigh.axes,
        &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftThigh.basis, &work->layerBlendAlpha[0]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[4],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftAnkleRotation,
        &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftAnkleBasis, &work->layerBlendAlpha[0]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[6],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightThigh.axes,
        &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightThigh.basis, &work->layerBlendAlpha[0]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[7],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightAnkleRotation,
        &reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightAnkleBasis, &work->layerBlendAlpha[0]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[11],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.rotation.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.rotation.basis,
        &work->layerBlendAlpha[1]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[12],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.upperRotation.axes,
        &reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.upperRotation.basis, &work->layerBlendAlpha[1]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[13],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.head.baseRotation.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.baseRotation.basis,
        &work->layerBlendAlpha[2]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[15],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.head.midRotation.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.midRotation.basis,
        &work->layerBlendAlpha[2]);
    if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride) {
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[14],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimSourceNode->axes,
            &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimSourceNode->basis, &work->layerBlendAlpha[2]);
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[16],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeA->axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeA->basis,
            &work->layerBlendAlpha[2]);
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[17],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeB->axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeB->basis,
            &work->layerBlendAlpha[2]);
        BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[18],
            reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeC->axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeC->basis,
            &work->layerBlendAlpha[2]);
    }
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[19],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.shoulder.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.shoulder.basis,
        &work->layerBlendAlpha[3]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[20],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.elbow.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.elbow.basis,
        &work->layerBlendAlpha[3]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[21],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.wristRotation, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.forearmBasis,
        &work->layerBlendAlpha[3]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[22],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.wristRotation, &reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.wristBasis,
        &work->layerBlendAlpha[3]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[23],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.shoulder.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.shoulder.basis,
        &work->layerBlendAlpha[4]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[24],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.elbow.axes, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.elbow.basis,
        &work->layerBlendAlpha[4]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[25],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.wristRotation, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.forearmBasis,
        &work->layerBlendAlpha[4]);
    BindMotionRotationParameters(&reinterpret_cast<MotionWorkBindings *>(work)->rotations[26],
        reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.wristRotation, &reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.wristBasis,
        &work->layerBlendAlpha[4]);
}

// @verified - d
void InitializeMotionClockRates(MotionWork *work) {
    work->lowerBodyClock.playbackSpeed = 1.0f;
    work->chestClock.playbackSpeed = 1.0f;
    work->headClock.playbackSpeed = 1.0f;
    work->rightArmClock.playbackSpeed = 1.0f;
    work->leftArmClock.playbackSpeed = 1.0f;
}

// @verified - d
void InitializeMotionRuntime(MotionWork *work, std::uint32_t rigType) {
    MotionOverrideRig *const overrides = work->overrides;
    InitializeMotionRig(reinterpret_cast<IKRig *>(work), overrides, rigType > 16U ? 8U : rigType);
    InitializeMotionClockRates(work);
    InitializeMotionTargetOverrides(work);
    InitializeMotionRotationPointers(work);
    mtwkSetProjectionAngle(work, DEG_TO_ANG(49.998779296875f), 0);
    mtwkSetProjectionAngle(work, DEG_TO_ANG(29.9981689453125f), 1);
    mtwkSetProjectionAngle(work, DEG_TO_ANG(19.9951171875f), 2);
    work->pelvisYawClamp = DEG_TO_ANG(54.99755859375f);
    work->pelvisYawStep = DEG_TO_ANG(2.109375f);
    work->motionFlags |= 1U;
    work->retainedMotionParameter = 1;
    work->entityYaw = DEG_TO_ANG(180.0f);
    work->overrideBlendTime = -1.0f;
    work->gaitSplitFraction = -1.0f;
    work->transitionTimer = -1.0f;
    work->insideRectangleScale = 1.0f;
    work->parentBoneSelector = 9;
    std::int32_t index;
    for (index = 0; index < 5; ++index) {
        work->layerLoopStartTime[index] = -1.0f;
        work->pendingLayerStartFrame[index] = -1.0f;
        work->layerEndFrame[index] = -1.0f;
        work->layerSampleFrame[index] = -1.0f;
        work->previousMotionId[index] = 0;
        work->currentMotionId[index] = 0;
        work->queuedMotionId[index] = 0;
        work->defaultRegionStepFrames[index] = 8;
        work->layerBlendAlpha[index] = 1.0f;
    }
    for (index = 0; index < 9; ++index) {
        work->constraintStepLimit[index] = 0.05f;
        if (index == 2)
            work->constraintStepLimit[index] = 0.061359234154224396f;
    }
}

// @verified - d
void ReleaseMotionRuntime(MotionWork *work) {
    if (work && work->overrides) {
        FreeMotionFileData(work->overrides);
        work->overrides = SHENMUE_MOTION_NULL;
    }
}

void MotionWorkReleaseNullsub(MotionWork *) {
}

// @verified - d
std::uint32_t mtwkApplyTransforms(const Matrix4x4 *matrix) {
    Matrix4x4 rotation;
    Vector3 axis, direction;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = -1.0f;
    if (!matrix)
        return 0;
    for (std::int32_t index = 0; index < 16; ++index)
        (&rotation.rows[0].x)[index] = (&matrix->rows[0].x)[index];
    do {
        rotation.rows[3].x = rotation.rows[3].y = rotation.rows[3].z = 0.0f;
        matrix_stack::Matrix4x4_Push(&rotation);
        Matrix4x4::TransformPoint(axis, direction);
        matrix_stack::GetMatrix(&rotation);
    } while (0);
    PopCurrentMatrix(1);
    if (std::fabs(direction.y) > 0.6f) {
        axis.x = 0.0f;
        axis.z = 0.0f;
        if (direction.y < 0.0f)
            axis.y = 1.0f;
        else
            axis.y = -1.0f;
        matrix_stack::Matrix4x4_Push(&rotation);
        Matrix4x4::TransformPoint(axis, direction);
        matrix_stack::GetMatrix(&rotation);
        PopCurrentMatrix(1);
    }
    return dc::sdk::ArcTan2Fixed(-direction.x, -direction.z);
}

// @verified - d
void mtwkGetArmHandPoseChanges(MotionWork *work, std::int32_t *shapes, std::int32_t *frames) {
    const std::uint16_t independent = 0x100U, mirroredFlag = 0x40U, transition = 0x10U;
    for (std::int32_t side = 0; side < 2; ++side) {
        std::int32_t table = side;
        frames[side] = 0;
        float time, blend;
        if (side == 0) {
            std::int32_t flags = work->regionFlags[RightArm];
            if (!(flags & independent))
                flags = work->regionFlags[LowerBody];
            if (flags & mirroredFlag)
                table = 1;
            if (work->regionFlags[RightArm] & transition) {
                time = work->layerSampleFrame[RightArm] < 0.0f ? 0.0f : work->layerSampleFrame[RightArm];
            } else {
                time = work->rightArmClock.ticksTime;
            }
            blend = work->rightArmClock.playbackSpeed;
        } else {
            std::int32_t flags = work->regionFlags[LeftArm];
            if (!(flags & independent))
                flags = work->regionFlags[LowerBody];
            if (flags & mirroredFlag)
                table = 0;
            if (work->regionFlags[LeftArm] & transition) {
                time = work->layerSampleFrame[LeftArm] < 0.0f ? 0.0f : work->layerSampleFrame[LeftArm];
            } else {
                time = work->leftArmClock.ticksTime;
            }
            blend = work->leftArmClock.playbackSpeed;
        }
        if (work->armHandTracks[side]) {
            if (blend < 0.00000011920929f)
                blend = 1.0f;
            std::int32_t count = work->armHandTracks[side][0];
            const std::uint16_t *track;
            if (!table) {
                track = work->armHandTracks[side] + 1;
            } else {
                const std::int32_t mirroredCount = work->armHandTracks[side][count * 2 + 1];
                track = work->armHandTracks[side] + count * 2 + 2;
                count = mirroredCount;
            }
            shapes[side] = 0;
            for (std::int32_t entry = 0; entry < count - 1; ++entry) {
                if (time >= track[entry * 2] && track[entry * 2 + 2] > time) {
                    if (track[entry * 2 + 1] != track[entry * 2 + 3]) {
                        shapes[side] = track[entry * 2 + 3];
                        frames[side] = static_cast<std::int32_t>((track[entry * 2 + 2] - time) / blend);
                    } else {
                        shapes[side] = track[entry * 2 + 1];
                    }
                    break;
                }
            }
            if (shapes[side] != work->handPoseIndices[side]) {
                work->handPoseIndices[side] = shapes[side];
                continue;
            }
        } else if (work->handPoseIndices[side]) {
            shapes[side] = 0;
            work->handPoseIndices[side] = 0;
            continue;
        }
        shapes[side] = -1;
    }
}

void mtwkAssignStaticDataForBodyRegion(MotionWork *work, float split, float ticks, float maximum, MotionRegion region) {
    if (split > 0.0f)
        g_motionRegionClocks[region]->current.splitTimeFrames = 0.0f;
    if (ticks > 0.0f)
        g_motionRegionClocks[region]->current.ticksTime = 0.0f;
    if (maximum > 0.0f) {
        g_motionRegionClocks[region]->current.maxTime = static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(work->currentMotionId[region]) - 1));
        if (work->regionFlags[region] & MRF_ExcludeEndFrame)
            g_motionRegionClocks[region]->current.maxTime -= 0.001f;
    }
    switch (region) {
    case 0:
        if (split >= 0.0f)
            FrameRig(work).lowerBody.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).lowerBody.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 1:
        if (split >= 0.0f)
            FrameRig(work).chest.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).chest.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 2:
        if (split >= 0.0f)
            FrameRig(work).head.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).head.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 3:
        if (split >= 0.0f)
            FrameRig(work).rightArm.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).rightArm.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 4:
        if (split >= 0.0f)
            FrameRig(work).leftArm.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).leftArm.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    }
}

float ClampMotionTimePair(MotionTimePair *pair, float split, float ticks, float maximum) {
    if (!(0.0f > maximum) && pair->maxTime > maximum)
        pair->maxTime = maximum;
    if (!(0.0f > split) && pair->maxTime > split)
        pair->splitTimeFrames = split;
    else if (!(pair->maxTime > split))
        pair->splitTimeFrames = pair->maxTime;
    if (!(0.0f > ticks))
        pair->ticksTime = ticks;
    if (!(pair->ticksTime < pair->maxTime))
        pair->ticksTime = pair->maxTime;
    else if (!(pair->ticksTime > pair->splitTimeFrames))
        pair->ticksTime = pair->splitTimeFrames;
    return pair->ticksTime;
}

float mtwkTimePairClampAndPropagate(MotionWork *work, float split, float ticks, float maximum, MotionRegion region) {
    const float current = ClampMotionTimePair(&g_motionRegionClocks[region]->current, split, ticks, maximum);
    switch (region) {
    case 0:
        if (split >= 0.0f)
            FrameRig(work).lowerBody.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).lowerBody.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 1:
        if (split >= 0.0f)
            FrameRig(work).chest.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).chest.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 2:
        if (split >= 0.0f)
            FrameRig(work).head.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).head.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 3:
        if (split >= 0.0f)
            FrameRig(work).rightArm.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).rightArm.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    case 4:
        if (split >= 0.0f)
            FrameRig(work).leftArm.clock.authored.splitTimeFrames = g_motionRegionClocks[region]->current.splitTimeFrames;
        if (maximum >= 0.0f)
            FrameRig(work).leftArm.clock.authored.ticksTime = g_motionRegionClocks[region]->current.maxTime;
        break;
    }
    return current;
}

// @verified - d
void mtwkApplyRootPos(MotionWork *work) {
    Matrix4x4::preTranslate(work->cachedRootPosition.x, work->cachedRootPosition.y, work->cachedRootPosition.z);
    if (work->entityRotationZ)
        Matrix4x4::RotateAroundZ_Wrapper(work->entityRotationZ);
    if (work->entityYaw)
        Matrix4x4::RotateAroundY_Wrapper(work->entityYaw);
    if (work->entityRotationX)
        Matrix4x4::RotateAroundX_Wrapper(work->entityRotationX);
}

void mtwkRigRunOverrideBlendPass(MotionWork *work) {
    std::int32_t region;
    for (region = 0; region < 5; ++region) {
        if ((work->regionFlags[region] & MRF_Transition) && work->currentRootMode != 0 && work->currentRootMode != 2) {
            work->overrideBlendTime = -1.0f;
            return;
        }
    }
    for (region = 0; region < 5; ++region) {
        if (work->regionFlags[region] & MRF_Independent)
            continue;
        const std::int32_t sourceRig = static_cast<std::int8_t>(MOTN_GetDataForAnimId(work->currentMotionId[region])->flags);
        const float scale = mtwkGetScaleFactorFor(FrameRig(work).boneId, sourceRig, region > 3 ? 3 : region);
        if (work->regionFlags[region] & MRF_Mirrored)
            g_motionInitFlags = motionInitMirror;
        else
            g_motionInitFlags = 0;
        char evaluated = 0;
        switch (region) {
        case 0:
            evaluated = EvaluateBase(FrameRig(work).lowerBody, sourceRig, scale, work->overrideBlendTime);
            break;
        case 1:
            evaluated = EvaluateChestBlend(FrameRig(work).chest, sourceRig, scale, work->overrideBlendTime);
            break;
        case 2:
            evaluated = EvaluateHead(FrameRig(work).head, sourceRig, scale, work->overrideBlendTime);
            break;
        case 3:
            evaluated = EvaluateArm(FrameRig(work).rightArm, sourceRig, scale, work->overrideBlendTime);
            break;
        case 4:
            evaluated = EvaluateArm(FrameRig(work).leftArm, sourceRig, scale, work->overrideBlendTime);
            break;
        }
        if (evaluated)
            mtwkRigEvaluateControllers(work, 0, 0.0f, 0.0f, motionInitChannels, static_cast<MotionRegion>(region));
    }
    TranslatePelvisFromChannels(FrameRig(work).lowerBody, MI_Hermite);
    work->overrideBlendTime = -1.0f;
}

std::int32_t MOTN_IsEndlessMotion(std::uint16_t animation);

void mtwkApplyRootTranslation(MotionWork *work) {
    std::int32_t region, retired, mode;
    Vector3 travel;
    g_ikEnabled = 0;
    work->pendingFootstepCue = 0;
    work->accumulatedTranslation.x = 0.0f;
    work->accumulatedTranslation.y = 0.0f;
    work->accumulatedTranslation.z = 0.0f;
    work->previousRootMode = work->currentRootMode;
    if (work->requestedRootMode == 2 && !IsFightActive() && !g_mtwkCurrentIsRyo)
        work->requestedRootMode = 1;
    if (work->motionFlags & 0x20000U) {
        Vector4 *root = &FrameRig(work).lowerBody.rootPrepassTransform.rows[3];
        root->x = work->cachedRootPosition.x;
        root->y = work->cachedRootPosition.y;
        root->z = work->cachedRootPosition.z;
    }
    for (region = 0; region < 5; ++region) {
        work->regionFlags[region] &= ~MRF_Unknown01;
        work->regionFlags[region] &= ~MRF_Unknown02;
        g_motionLayerEvaluated[region] = 0;
        if (work->queuedMotionId[region] && MOTN_IsEndlessMotion(work->queuedMotionId[region]))
            work->queuedMotionId[region] = 0;
        if (!work->currentMotionId[region])
            work->regionFlags[region] |= MRF_Reinitialize;
        retired = 0;
        if (region == 0 || (work->regionFlags[region] & MRF_Independent)) {
            if (!IsMotionAnimationValid(work->currentMotionId[region])) {
                if (region == 0)
                    retired = 1;
                work->regionFlags[region] |= MRF_Reinitialize;
                if (!work->queuedMotionId[region])
                    work->queuedMotionId[region] = 0xf001U;
            }
        }
        if (region == 0) {
            if (!work->currentMotionId[region] && !work->queuedMotionId[region])
                work->queuedMotionId[region] = 0xf085U;
        } else {
            if (work->regionFlags[region] & MRF_Independent) {
                if ((work->regionFlags[region] & MRF_FollowLowerBody) ||
                    ((work->regionFlags[region] & MRF_ReturnToLowerBody) && !(work->regionFlags[region] & MRF_BlendToLowerBody))) {
                    if (!work->queuedMotionId[region] && !retired) {
                        work->queuedMotionId[region] = work->currentMotionId[0];
                        if (mtwkSetRegionFlag(work, 0x46, 1, static_cast<MotionRegion>(0)))
                            work->regionFlags[region] |= MRF_LeadFoot;
                        if (work->regionFlags[region] & MRF_ReturnToLowerBody) {
                            if (!work->defaultRegionStepFrames[region])
                                work->regionStepFrames[region] = 8;
                            else
                                work->regionStepFrames[region] = work->defaultRegionStepFrames[region];
                            work->regionFlags[region] |= MRF_BlendToLowerBody;
                        } else {
                            work->regionStepFrames[region] = 0;
                            work->regionFlags[region] = (work->regionFlags[region] & 0xfeffU) | MRF_Reinitialize;
                        }
                        work->layerLoopStartTime[region] = g_motionRegionClocks[0]->current.splitTimeFrames;
                        work->pendingLayerStartFrame[region] = g_motionRegionClocks[0]->current.ticksTime;
                        if (work->regionStepFrames[region])
                            work->pendingLayerStartFrame[region] = static_cast<float>(work->regionStepFrames[region]) * g_motionRegionClocks[0]->playbackSpeed +
                                work->pendingLayerStartFrame[region];
                        work->layerEndFrame[region] = g_motionRegionClocks[0]->current.maxTime;
                        if (work->pendingLayerStartFrame[region] > work->layerEndFrame[region]) {
                            if (work->regionFlags[region] & MRF_Loop) {
                                while (work->pendingLayerStartFrame[region] > work->layerEndFrame[region])
                                    work->pendingLayerStartFrame[region] = work->pendingLayerStartFrame[region] - work->layerEndFrame[region];
                            } else {
                                work->pendingLayerStartFrame[region] = work->layerEndFrame[region];
                            }
                        }
                        mtwkSetSpeed(work, g_motionRegionClocks[0]->playbackSpeed, static_cast<MotionRegion>(region));
                    } else if (!work->queuedMotionId[region] && retired) {
                        work->regionFlags[region] &= 0xfeffU;
                    }
                }
            } else {
                work->regionFlags[region] &= 0xfdffU;
                work->regionFlags[region] &= 0xfbffU;
            }
            if (!(work->regionFlags[region] & MRF_Independent) || (work->regionFlags[region] & MRF_BlendToLowerBody)) {
                if (!work->queuedMotionId[region] || (work->regionFlags[region] & MRF_BlendToLowerBody) || (work->regionFlags[region] & MRF_FollowLowerBody)) {
                    if (work->queuedMotionId[0]) {
                        work->queuedMotionId[region] = work->queuedMotionId[0];
                        work->layerLoopStartTime[region] = work->layerLoopStartTime[0];
                        work->pendingLayerStartFrame[region] = work->pendingLayerStartFrame[0];
                        work->layerEndFrame[region] = work->layerEndFrame[0];
                        if (work->regionFlags[0] & MRF_LeadFoot)
                            work->regionFlags[region] |= MRF_LeadFoot;
                        else
                            work->regionFlags[region] &= 0xffdfU;
                        if (work->regionFlags[0] & MRF_Reinitialize)
                            work->regionFlags[region] |= MRF_Reinitialize;
                        else
                            work->defaultRegionStepFrames[region] = work->defaultRegionStepFrames[0];
                        work->regionFlags[region] |= MRF_FollowLowerBody;
                        work->regionFlags[region] &= 0xf7ffU;
                    }
                }
                g_motionRegionClocks[region]->playbackSpeed = g_motionRegionClocks[0]->playbackSpeed;
            }
        }
        if (!work->queuedMotionId[region])
            continue;
        if ((work->regionFlags[region] & MRF_BlendToLowerBody) && (work->regionFlags[region] & MRF_Independent)) {
            mode = 1;
        } else {
            mode = work->requestedRootMode;
            work->regionFlags[region] &= 0xf7ffU;
        }
        if (mode == 0 || (work->regionFlags[region] & MRF_Reinitialize)) {
            work->regionStepFrames[region] = 0;
        } else if (mode == 4) {
            MotionRigClock *clock = g_motionRegionClocks[region];
            float frames = clock->current.maxTime - clock->current.ticksTime;
            if (clock->playbackSpeed >= 0.00000011920929f)
                frames = frames / clock->playbackSpeed;
            work->regionStepFrames[region] = static_cast<std::int32_t>(::ceilf(frames));
        } else {
            if (!work->defaultRegionStepFrames[region])
                work->regionStepFrames[region] = 8;
            else
                work->regionStepFrames[region] = work->defaultRegionStepFrames[region];
        }
        work->currentRootMode = work->requestedRootMode;
        if (region == 0) {
            if (mode == 4) {
                const float time = g_motionRegionClocks[region]->current.maxTime;
                if (!(work->regionFlags[region] & MRF_Transition) || work->currentRootMode == 2) {
                    SampleNativeMotionRoot(work->currentMotionId[region], FrameRig(work).boneId, time, &travel);
                } else {
                    travel.x = FrameRig(work).lowerBody.pelvisPosition[0].channel.next.value;
                    travel.z = FrameRig(work).lowerBody.pelvisPosition[2].channel.next.value;
                }
                travel.x = travel.x + FrameRig(work).lowerBody.pelvisTransform.rows[3].x;
                travel.z = travel.z + FrameRig(work).lowerBody.pelvisTransform.rows[3].z;
                if (work->motionFlags & 1U)
                    Matrix4x4::preTranslate(travel.x, 0.0f, travel.z);
            } else if (mode == 5) {
                float time = static_cast<float>(work->regionStepFrames[region]) * g_motionRegionClocks[region]->playbackSpeed +
                    g_motionRegionClocks[region]->current.ticksTime;
                if (time > g_motionRegionClocks[region]->current.maxTime)
                    time = g_motionRegionClocks[region]->current.maxTime;
                if (!(work->regionFlags[region] & MRF_Transition) || work->currentRootMode == 2) {
                    SampleNativeMotionRoot(work->currentMotionId[region], FrameRig(work).boneId, time, &travel);
                } else if (time > g_motionRegionClocks[region]->current.maxTime) {
                    travel.x = FrameRig(work).lowerBody.pelvisPosition[0].channel.next.value;
                    travel.z = FrameRig(work).lowerBody.pelvisPosition[2].channel.next.value;
                } else {
                    g_motionCurrentAnimTime = motionFrameSeconds * time;
                    travel.x = SampleMotionRigChannelAdvance(FrameRig(work).lowerBody.pelvisPosition[0].channel);
                    travel.z = SampleMotionRigChannelAdvance(FrameRig(work).lowerBody.pelvisPosition[2].channel);
                }
                travel.x = travel.x + FrameRig(work).lowerBody.pelvisTransform.rows[3].x;
                travel.z = travel.z + FrameRig(work).lowerBody.pelvisTransform.rows[3].z;
                if (work->motionFlags & 1U)
                    Matrix4x4::preTranslate(travel.x, 0.0f, travel.z);
            }
        }
    }
}

// @verified - d
void UpdatePointersForCurrentFrame(MotionStreamContext *context, const std::uint16_t *header, void **armTrack, void **regionTrack) {
    context->version = motion_detail::F16ToF32(static_cast<std::int16_t>(header[0]));
    context->flags = header[1];
    context->frameCount = header[2];
    const std::int16_t keyData = static_cast<std::int16_t>(header[3]);
    const bool overrideRig = (context->flags & 0xffU) == 16U;
    if (context->flags & motionWideKeyCounts)
        g_motionWideKeyCounts = header + 4;
    else
        g_motionKeyCounts = reinterpret_cast<const std::uint8_t *>(header + 4);
    g_motionKeyData = reinterpret_cast<const std::uint16_t *>(reinterpret_cast<const std::byte *>(header) + keyData);
    context->regions[0].keyCounts =
        !(context->flags & motionWideKeyCounts) ? static_cast<const void *>(g_motionKeyCounts) : static_cast<const void *>(g_motionWideKeyCounts);
    context->regions[0].keyData = g_motionKeyData;
    if (!overrideRig)
        SetMotionStreamFlags(27, motionInitStream, static_cast<std::int16_t>(context->flags));
    else
        SetMotionStreamFlags(42, motionInitStream, static_cast<std::int16_t>(context->flags));
    context->regions[1].keyCounts =
        !(context->flags & motionWideKeyCounts) ? static_cast<const void *>(g_motionKeyCounts) : static_cast<const void *>(g_motionWideKeyCounts);
    context->regions[1].keyData = g_motionKeyData;
    if (!overrideRig)
        SetMotionStreamFlags(9, motionInitStream, static_cast<std::int16_t>(context->flags));
    else
        SetMotionStreamFlags(6, motionInitStream, static_cast<std::int16_t>(context->flags));
    context->regions[2].keyCounts =
        !(context->flags & motionWideKeyCounts) ? static_cast<const void *>(g_motionKeyCounts) : static_cast<const void *>(g_motionWideKeyCounts);
    context->regions[2].keyData = g_motionKeyData;
    if (!overrideRig)
        SetMotionStreamFlags(9, motionInitStream, static_cast<std::int16_t>(context->flags));
    else
        SetMotionStreamFlags(24, motionInitStream, static_cast<std::int16_t>(context->flags));
    context->regions[3].keyCounts =
        !(context->flags & motionWideKeyCounts) ? static_cast<const void *>(g_motionKeyCounts) : static_cast<const void *>(g_motionWideKeyCounts);
    context->regions[3].keyData = g_motionKeyData;
    SetMotionStreamFlags(12, motionInitStream, static_cast<std::int16_t>(context->flags));
    context->regions[4].keyCounts =
        !(context->flags & motionWideKeyCounts) ? static_cast<const void *>(g_motionKeyCounts) : static_cast<const void *>(g_motionWideKeyCounts);
    context->regions[4].keyData = g_motionKeyData;
    if (static_cast<std::int16_t>(context->flags) & 0xc000) {
        SetMotionStreamFlags(12, motionInitStream, static_cast<std::int16_t>(context->flags));
        if (context->flags & 0x4000U) {
            std::uint16_t *const arm = const_cast<std::uint16_t *>(g_motionKeyData);
            if (armTrack)
                *armTrack = arm;
            if (static_cast<std::int16_t>(context->flags) & 0x8000)
                *regionTrack = arm + (arm[0] + arm[1 + arm[0] * 2]) * 2 + 2;
            else
                *regionTrack = 0;
        } else {
            if (!(static_cast<std::int16_t>(context->flags) & 0x8000))
                return;
            if (armTrack)
                *armTrack = 0;
            *regionTrack = const_cast<std::uint16_t *>(g_motionKeyData);
        }
    } else {
        if (armTrack)
            *armTrack = 0;
        *regionTrack = 0;
    }
}

// @verified - d
void BindFallbackMotionTable(std::byte *data) {
    g_fallbackMotionTable = data;
    const std::int32_t *const offsets = reinterpret_cast<const std::int32_t *>(data);
    g_fallbackMotionSection0 = reinterpret_cast<std::int32_t *>(data + offsets[0]);
    g_fallbackMotionSection1 = reinterpret_cast<std::int32_t *>(data + offsets[1]);
    g_fallbackMotionSection2 = reinterpret_cast<std::int32_t *>(data + offsets[2]);
    g_fallbackMotionSection3 = reinterpret_cast<std::int32_t *>(data + offsets[3]);
}

std::byte *GetFallbackMotionTable() {
    return g_fallbackMotionTable;
}

} // namespace s2
} // namespace shenmue

#undef SHENMUE_MOTION_ROOT_SIGNED_WORD
#undef SHENMUE_COPY_STATE
#undef SHENMUE_COPY_ANIMATION
#undef SHENMUE_MOTION_NULL
#undef SHENMUE_MOTION_CONST_CAST

#undef SHENMUE_MOTION_BANK_ARRAY
#undef SHENMUE_MOTION_BANK_INITIALIZER
#undef SHENMUE_MOTION_BANK_NULL
#undef SHENMUE_MOTION_BANK_DATA
#undef SHENMUE_MOTION_BANK_COUNT
#undef SHENMUE_MOTION_BANK_CONST

extern "C" std::int32_t __attribute__((renesas)) shenmue_s2_event_ReadMotiFromDirectory(std::int32_t act, std::uint32_t map, const char *filename) {
    return shenmue::s2::ReadMotiFromDirectory(act, shenmue::shen_name(map), filename);
}
extern "C" std::int32_t __attribute__((renesas)) shenmue_s2_event_ReadMotionPropsFromDirectory(std::int32_t act, std::uint32_t map, const char *filename) {
    return shenmue::s2::ReadMotionPropsFromDirectory(act, shenmue::shen_name(map), filename);
}
extern "C" std::uint32_t __attribute__((renesas)) shenmue_s2_event_DeleteMotion(std::int32_t handle) {
    return shenmue::s2::DeleteMotion(handle);
}
extern "C" std::uint32_t __attribute__((renesas)) shenmue_s2_event_DeleteMotionProps(std::int32_t handle) {
    return shenmue::s2::DeleteMotionProps(handle);
}

#endif
